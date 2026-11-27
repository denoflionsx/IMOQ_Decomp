#!/usr/bin/env python3
"""
Build the unified 4-in-1 .hack//IMOQ Super-ROM PlayStation 2 DVD-9 ISO image.

Combines:
  - Newly compiled boot ELF (build/SLUS_205.64) and MWo3 overlays (build/DATA/*.PRG)
  - Repacked LZ4-HC DATA/DATA.BIN and all 6 unified dual-audio STREAM/*.BIN banks from tools/repack_assets.py
  - quarantine.iso as the base disc (SNDDATA.BIN, ICON.BIN, BGM.BIN, MODULES/*.IRX,
    IOPRP243.IMG, VOICE2/VOICE2_E all 21 PCs, Vol 4 assets, etc.)
  - infection.iso: PSS/OPENING.PSS, VOICE/EVVOL1.BIN, VOICE_E/EVVOL1_E.BIN
  - mutation.iso:  PSS/OPENING2.PSS, VOICE/EVVOL2.BIN, VOICE_E/EVVOL2_E.BIN
  - outbreak.iso:  PSS/OPENING3.PSS, VOICE/EVVOL3.BIN, VOICE_E/EVVOL3_E.BIN,
                   VOICE/BOSSTALK.BIN, VOICE_E/BSTALK_E.BIN, VOICE_E/MIAE.BIN

Produces a strictly ECMA-119 ISO9660-compliant PS2 DVD-9 image by streaming files in
4 MiB chunks directly from the 4 retail ISOs (minimal RAM usage, no temp extraction).
"""

from __future__ import annotations

import argparse
import datetime
import os
import re
import struct
import sys
import time
import tomllib
from dataclasses import dataclass, field
from pathlib import Path
from typing import BinaryIO, Dict, List, Optional, Tuple

SECTOR_SIZE = 2048
COPY_CHUNK_BYTES = 4 * 1024 * 1024  # 4 MiB streaming buffer
DVD9_MAX_SECTORS = 4_173_824        # ~8.54 GB PS2 DVD-9 ceiling

DEFAULT_ISOS = {
    "infection": "infection.iso",
    "mutation": "mutation.iso",
    "outbreak": "outbreak.iso",
    "quarantine": "quarantine.iso",
}

# Files pulled from Infection, Mutation, and Outbreak ISOs (overriding or supplementing Quarantine)
# Note: STR1/STR1E and STR2/STR2E are merged into single dual-audio LZ4-HC banks by tools/repack_assets.py
# (along with DATA.BIN and STR{CMNE,3E,4E,SUBE}.BIN), eliminating all duplicated cutscene geometry on disc.
INFECTION_OVERRIDES = [
    "PSS/OPENING.PSS",
    "VOICE/EVVOL1.BIN",
    "VOICE_E/EVVOL1_E.BIN",
]

MUTATION_OVERRIDES = [
    "PSS/OPENING2.PSS",
    "VOICE/EVVOL2.BIN",
    "VOICE_E/EVVOL2_E.BIN",
]

OUTBREAK_OVERRIDES = [
    "PSS/OPENING3.PSS",
    "VOICE/EVVOL3.BIN",
    "VOICE_E/EVVOL3_E.BIN",
    "VOICE/BOSSTALK.BIN",
    "VOICE_E/BSTALK_E.BIN",
    "VOICE_E/MIAE.BIN",
]

BUILT_FILES = {
    "SLUS_205.64": "SLUS_205.64",
    "DATA/GCMN.PRG": "DATA/GCMN.PRG",
    "DATA/DEMO.PRG": "DATA/DEMO.PRG",
    "DATA/DESKTOP.PRG": "DATA/DESKTOP.PRG",
    "DATA/TOPPAGE.PRG": "DATA/TOPPAGE.PRG",
    "DATA/DATA.BIN": "DATA/DATA.BIN",
    "STREAM/STRCMNE.BIN": "STREAM/STRCMNE.BIN",
    "STREAM/STR1E.BIN": "STREAM/STR1E.BIN",
    "STREAM/STR2E.BIN": "STREAM/STR2E.BIN",
    "STREAM/STR3E.BIN": "STREAM/STR3E.BIN",
    "STREAM/STR4E.BIN": "STREAM/STR4E.BIN",
    "STREAM/STRSUBE.BIN": "STREAM/STRSUBE.BIN",
}


# ---------------------------------------------------------------------------
# Minimal ISO9660 reader (for reading file extents out of retail PS2 ISOs)
# ---------------------------------------------------------------------------

@dataclass
class IsoExtent:
    iso_path: Path
    lba: int
    size: int


def parse_iso9660_files(iso_path: Path) -> Dict[str, IsoExtent]:
    """Return { 'UPPER/PATH.EXT': IsoExtent } for every file in an ISO9660 image."""
    files: Dict[str, IsoExtent] = {}
    with iso_path.open("rb") as f:
        f.seek(16 * SECTOR_SIZE)
        pvd = f.read(SECTOR_SIZE)
        if len(pvd) < SECTOR_SIZE or pvd[0] != 1 or pvd[1:6] != b"CD001":
            raise ValueError(f"{iso_path}: Invalid ISO9660 Primary Volume Descriptor")

        root_rec = pvd[156:190]
        root_lba = struct.unpack_from("<I", root_rec, 2)[0]
        root_size = struct.unpack_from("<I", root_rec, 10)[0]

        def walk_dir(lba: int, size: int, prefix: str) -> None:
            f.seek(lba * SECTOR_SIZE)
            data = f.read(size)
            pos = 0
            while pos < size:
                rec_len = data[pos]
                if rec_len == 0:
                    # Advance to next 2048-byte sector boundary
                    next_sec = ((pos // SECTOR_SIZE) + 1) * SECTOR_SIZE
                    if next_sec >= size:
                        break
                    pos = next_sec
                    continue
                rec = data[pos : pos + rec_len]
                pos += rec_len
                if len(rec) < 33:
                    continue
                ext_lba = struct.unpack_from("<I", rec, 2)[0]
                ext_size = struct.unpack_from("<I", rec, 10)[0]
                flags = rec[25]
                id_len = rec[32]
                raw_id = rec[33 : 33 + id_len]
                if raw_id in (b"\x00", b"\x01"):
                    continue
                name = raw_id.decode("ascii", errors="replace").split(";")[0].upper()
                full = f"{prefix}/{name}" if prefix else name
                if flags & 0x02:
                    walk_dir(ext_lba, ext_size, full)
                else:
                    files[full] = IsoExtent(iso_path=iso_path, lba=ext_lba, size=ext_size)

        walk_dir(root_lba, root_size, "")
    return files


# ---------------------------------------------------------------------------
# Pure-Python ECMA-119 ISO9660 Writer (PS2 DVD-9 compatible)
# ---------------------------------------------------------------------------

def both16(val: int) -> bytes:
    return struct.pack("<H", val) + struct.pack(">H", val)


def both32(val: int) -> bytes:
    return struct.pack("<I", val) + struct.pack(">I", val)


def sectors_for(size: int) -> int:
    return (size + SECTOR_SIZE - 1) // SECTOR_SIZE if size > 0 else 1


def encode_dir_timestamp(dt: datetime.datetime) -> bytes:
    return struct.pack(
        "7B",
        dt.year - 1900,
        dt.month,
        dt.day,
        dt.hour,
        dt.minute,
        dt.second,
        0,
    )


def encode_pvd_timestamp(dt: datetime.datetime) -> bytes:
    s = dt.strftime("%Y%m%d%H%M%S00").encode("ascii")
    return s + b"\x00"


def make_dir_record(
    file_id: bytes,
    lba: int,
    size: int,
    is_dir: bool,
    ts7: bytes,
) -> bytes:
    rec_len = 33 + len(file_id)
    if rec_len & 1:
        rec_len += 1
    rec = bytearray(rec_len)
    rec[0] = rec_len
    rec[1] = 0  # Extended attribute length
    rec[2:10] = both32(lba)
    rec[10:18] = both32(size)
    rec[18:25] = ts7
    rec[25] = 0x02 if is_dir else 0x00
    rec[26] = 0  # File unit size
    rec[27] = 0  # Interleave gap
    rec[28:32] = both16(1)  # Volume sequence number
    rec[32] = len(file_id)
    rec[33 : 33 + len(file_id)] = file_id
    return bytes(rec)


@dataclass
class FileSource:
    iso_rel_path: str       # e.g., "DATA/DATA.BIN"
    size: int
    disk_path: Optional[Path] = None
    iso_extent: Optional[IsoExtent] = None
    source_label: str = ""
    lba: int = 0


@dataclass
class DirNode:
    name: str               # "" for root, else uppercase e.g. "DATA"
    parent: Optional["DirNode"] = None
    subdirs: Dict[str, "DirNode"] = field(default_factory=dict)
    files: Dict[str, FileSource] = field(default_factory=dict)
    dir_num: int = 0        # 1-based path table index
    lba: int = 0
    extent_size: int = 0    # Actual unpadded byte length of directory records (matches PS2 CDVDGEN / DVD detection)


def layout_directory_bytes(node: DirNode, ts7: bytes) -> Tuple[bytes, int]:
    """Serialize a directory's ISO9660 extent (returns (sector-padded bytes, actual record byte length))."""
    parent = node.parent if node.parent is not None else node
    records: List[bytes] = [
        make_dir_record(b"\x00", node.lba, node.extent_size, True, ts7),
        make_dir_record(b"\x01", parent.lba, parent.extent_size, True, ts7),
    ]

    # ECMA-119 requires entries sorted strictly ascending by File Identifier
    entries: List[Tuple[bytes, int, int, bool]] = []
    for dname, child in node.subdirs.items():
        entries.append((dname.encode("ascii"), child.lba, child.extent_size, True))
    for fname, fsrc in node.files.items():
        entries.append(((fname + ";1").encode("ascii"), fsrc.lba, fsrc.size, False))
    entries.sort(key=lambda e: e[0])

    for fid, lba, size, is_dir in entries:
        records.append(make_dir_record(fid, lba, size, is_dir, ts7))

    out = bytearray()
    for rec in records:
        pos_in_sec = len(out) % SECTOR_SIZE
        if pos_in_sec + len(rec) > SECTOR_SIZE:
            out.extend(b"\x00" * (SECTOR_SIZE - pos_in_sec))
        out.extend(rec)

    actual_size = len(out)
    rem = len(out) % SECTOR_SIZE
    if rem:
        out.extend(b"\x00" * (SECTOR_SIZE - rem))
    if not out:
        out.extend(b"\x00" * SECTOR_SIZE)
    return bytes(out), actual_size


def build_path_table(dirs_bfs: List[DirNode], endian: str) -> bytes:
    """Build Type-L ('<') or Type-M ('>') ISO9660 path table."""
    out = bytearray()
    fmt_lba = endian + "I"
    fmt_par = endian + "H"
    for d in dirs_bfs:
        ident = b"\x00" if d.parent is None else d.name.encode("ascii")
        parent_num = 1 if d.parent is None else d.parent.dir_num
        out.append(len(ident))
        out.append(0)
        out.extend(struct.pack(fmt_lba, d.lba))
        out.extend(struct.pack(fmt_par, parent_num))
        out.extend(ident)
        if len(ident) & 1:
            out.append(0)
    return bytes(out)


def file_sort_priority(iso_rel_path: str) -> Tuple[int, str]:
    """
    Order files on disc for optimal PS2 DVD seek performance:
    boot/kernel/overlays/core data inner-most, large streams/voices middle, OUTSIDE.BIN outer-most.
    """
    if iso_rel_path == "SYSTEM.CNF":
        return (0, iso_rel_path)
    if iso_rel_path == "SLUS_205.64":
        return (1, iso_rel_path)
    if iso_rel_path == "IOPRP243.IMG":
        return (2, iso_rel_path)
    if iso_rel_path.startswith("MODULES/"):
        return (3, iso_rel_path)
    if iso_rel_path.startswith("DATA/") and iso_rel_path.endswith(".PRG"):
        return (4, iso_rel_path)
    if iso_rel_path.startswith("DATA/"):
        return (5, iso_rel_path)
    if iso_rel_path.startswith("PSS/"):
        return (6, iso_rel_path)
    if iso_rel_path.startswith("VOICE/"):
        return (7, iso_rel_path)
    if iso_rel_path.startswith("VOICE_E/"):
        return (8, iso_rel_path)
    if iso_rel_path.startswith("VOICE2/"):
        return (9, iso_rel_path)
    if iso_rel_path.startswith("VOICE2_E/"):
        return (10, iso_rel_path)
    if iso_rel_path.startswith("STREAM/"):
        return (11, iso_rel_path)
    if iso_rel_path == "OUTSIDE.BIN":
        return (99, iso_rel_path)
    return (50, iso_rel_path)


def build_pvd(
    volume_id: str,
    total_sectors: int,
    pt_size: int,
    pt_l_lba: int,
    opt_pt_l_lba: int,
    pt_m_lba: int,
    opt_pt_m_lba: int,
    root: DirNode,
    ts7: bytes,
    ts17: bytes,
) -> bytes:
    pvd = bytearray(SECTOR_SIZE)
    pvd[0] = 1
    pvd[1:6] = b"CD001"
    pvd[6] = 1
    pvd[8:40] = b"PLAYSTATION".ljust(32, b" ")
    pvd[40:72] = volume_id.encode("ascii")[:32].ljust(32, b" ")
    pvd[80:88] = both32(total_sectors)
    pvd[120:124] = both16(1)  # Volume Set Size
    pvd[124:128] = both16(1)  # Volume Sequence Number
    pvd[128:132] = both16(SECTOR_SIZE)
    pvd[132:140] = both32(pt_size)
    struct.pack_into("<I", pvd, 140, pt_l_lba)
    struct.pack_into("<I", pvd, 144, opt_pt_l_lba)
    struct.pack_into(">I", pvd, 148, pt_m_lba)
    struct.pack_into(">I", pvd, 152, opt_pt_m_lba)
    root_rec = make_dir_record(b"\x00", root.lba, root.extent_size, True, ts7)
    assert len(root_rec) == 34
    pvd[156:190] = root_rec
    pvd[190:318] = b"DOT_HACK_IMOQ".ljust(128, b" ")   # Volume Set Identifier
    pvd[318:446] = b"BANDAI".ljust(128, b" ")          # Publisher Identifier
    pvd[446:574] = b"IMOQ_SUPERROM".ljust(128, b" ")   # Data Preparer Identifier
    pvd[574:702] = b"PLAYSTATION".ljust(128, b" ")     # Application Identifier
    pvd[702:739] = b" " * 37                           # Copyright File
    pvd[739:776] = b" " * 37                           # Abstract File
    pvd[776:813] = b" " * 37                           # Bibliographic File
    pvd[813:830] = ts17                                # Creation Date
    pvd[830:847] = ts17                                # Modification Date
    pvd[847:864] = b"0" * 16 + b"\x00"                 # Expiration Date
    pvd[864:881] = b"0" * 16 + b"\x00"                 # Effective Date
    pvd[881] = 1                                       # File Structure Version
    return bytes(pvd)


def build_terminator() -> bytes:
    term = bytearray(SECTOR_SIZE)
    term[0] = 255
    term[1:6] = b"CD001"
    term[6] = 1
    return bytes(term)


def standalone_ccs(root_dir: Path) -> Dict[str, Path]:
    layout = tomllib.loads((root_dir / "config/layout.toml").read_text(encoding="utf-8"))
    result = {}
    for source in layout["game"].get("standalone_ccs", []):
        path = root_dir / source
        name = path.name.upper()
        if not re.fullmatch(r"[A-Z0-9_]+\.CCS", name, re.ASCII) or len(name) > 31:
            raise ValueError(f"Invalid ISO9660 CCS filename: {path.name}")
        rel = f"DATA/{name}"
        if rel in result:
            raise ValueError(f"Duplicate standalone CCS filename: {name}")
        with path.open("rb") as src:
            if src.read(4) != struct.pack("<I", 0xCCCC0001):
                raise ValueError(f"Expected uncompressed CCS: {path}")
        result[rel] = path
    return result


def collect_sources(root_dir: Path, build_dir: Path) -> List[FileSource]:
    iso_paths = {k: root_dir / v for k, v in DEFAULT_ISOS.items()}
    for name, path in iso_paths.items():
        if not path.is_file():
            raise FileNotFoundError(f"Missing retail {name} ISO: {path}")

    print("Scanning 4 retail PS2 ISO images...")
    iso_maps = {name: parse_iso9660_files(path) for name, path in iso_maps_iter(iso_paths)}

    merged: Dict[str, FileSource] = {}

    # 1. Start with all files from Quarantine retail ISO
    for rel, ext in iso_maps["quarantine"].items():
        merged[rel] = FileSource(
            iso_rel_path=rel,
            size=ext.size,
            iso_extent=ext,
            source_label="Vol4:Quarantine",
        )

    # 2. Layer Vol 1, Vol 2, and Vol 3 exclusive/superior assets
    for label, iso_key, rel_list in [
        ("Vol1:Infection", "infection", INFECTION_OVERRIDES),
        ("Vol2:Mutation", "mutation", MUTATION_OVERRIDES),
        ("Vol3:Outbreak", "outbreak", OUTBREAK_OVERRIDES),
    ]:
        imap = iso_maps[iso_key]
        for rel in rel_list:
            if rel not in imap:
                raise KeyError(f"Expected {rel} in {iso_paths[iso_key]}, not found!")
            ext = imap[rel]
            merged[rel] = FileSource(
                iso_rel_path=rel,
                size=ext.size,
                iso_extent=ext,
                source_label=label,
            )

    # 3. Override boot ELF and all 4 overlays with our freshly built binaries
    for iso_rel, build_rel in BUILT_FILES.items():
        bp = build_dir / build_rel
        if not bp.is_file():
            raise FileNotFoundError(f"Missing built binary: {bp} (run `ninja` first)")
        merged[iso_rel] = FileSource(
            iso_rel_path=iso_rel,
            size=bp.stat().st_size,
            disk_path=bp,
            source_label="Built:IMOQ",
        )

    for rel, path in standalone_ccs(root_dir).items():
        merged[rel] = FileSource(rel, path.stat().st_size, disk_path=path, source_label="Standalone CCS")

    sources = sorted(merged.values(), key=lambda s: file_sort_priority(s.iso_rel_path))
    return sources


def iso_maps_iter(iso_paths: Dict[str, Path]):
    return iso_paths.items()


def build_tree(sources: List[FileSource]) -> Tuple[DirNode, List[DirNode]]:
    root = DirNode(name="")
    for src in sources:
        parts = src.iso_rel_path.split("/")
        cur = root
        for d in parts[:-1]:
            if d not in cur.subdirs:
                cur.subdirs[d] = DirNode(name=d, parent=cur)
            cur = cur.subdirs[d]
        cur.files[parts[-1]] = src

    # Breadth-first traversal with sorted children (required by ECMA-119 Path Table)
    dirs_bfs: List[DirNode] = []
    queue: List[DirNode] = [root]
    while queue:
        node = queue.pop(0)
        dirs_bfs.append(node)
        node.dir_num = len(dirs_bfs)
        for child_name in sorted(node.subdirs.keys()):
            queue.append(node.subdirs[child_name])

    return root, dirs_bfs


def write_iso(
    sources: List[FileSource],
    output_iso: Path,
    dry_run: bool = False,
) -> None:
    now = datetime.datetime(2026, 1, 1, 0, 0, 0)
    ts7 = encode_dir_timestamp(now)
    ts17 = encode_pvd_timestamp(now)

    root, dirs_bfs = build_tree(sources)

    # Pass 1: Compute directory actual byte lengths (independent of actual LBAs)
    for d in dirs_bfs:
        _, actual_size = layout_directory_bytes(d, ts7)
        d.extent_size = actual_size

    # Assign metadata LBAs matching PS2 DVD mastering convention (CDVDGEN):
    #   Sectors 0..15   : System Area (zero)
    #   Sector 16       : Primary Volume Descriptor
    #   Sector 17       : Volume Descriptor Set Terminator
    #   Sectors 18..256 : Zero padding (PS2 BIOS cdvdman reads Path Table L at LBA 257 on DVD!)
    #   Sector 257..    : Type-L Path Table, Optional Type-L, Type-M Path Table, Optional Type-M, Directories
    pt_dummy = build_path_table(dirs_bfs, "<")
    pt_size = len(pt_dummy)
    pt_sectors = sectors_for(pt_size)

    next_lba = 257
    pt_l_lba = next_lba
    next_lba += pt_sectors
    opt_pt_l_lba = next_lba
    next_lba += pt_sectors
    pt_m_lba = next_lba
    next_lba += pt_sectors
    opt_pt_m_lba = next_lba
    next_lba += pt_sectors

    for d in dirs_bfs:
        d.lba = next_lba
        next_lba += sectors_for(d.extent_size)

    # Align first file extent to 16-sector DVD ECC block boundary (minimum sector 272)
    next_lba = ((next_lba + 15) // 16) * 16
    if next_lba < 272:
        next_lba = 272

    # Pass 2: Assign file LBAs
    for src in sources:
        src.lba = next_lba
        next_lba += sectors_for(src.size)

    # Add standard 150-sector post-gap (matches PS2 DVD mastering convention)
    total_sectors = next_lba + 150
    total_bytes = total_sectors * SECTOR_SIZE
    total_gb = total_bytes / (1000 ** 3)
    total_gib = total_bytes / (1024 ** 3)

    if total_sectors > DVD9_MAX_SECTORS:
        raise RuntimeError(
            f"ISO exceeds PS2 DVD-9 limit ({total_sectors} > {DVD9_MAX_SECTORS} sectors)"
        )

    print(
        f"ISO Plan: {len(sources)} files across {len(dirs_bfs)} directories, "
        f"{total_sectors:,} sectors ({total_gb:.2f} GB / {total_gib:.2f} GiB, DVD-9 OK)"
    )

    if dry_run:
        by_src: Dict[str, Tuple[int, int]] = {}
        for s in sources:
            c, b = by_src.get(s.source_label, (0, 0))
            by_src[s.source_label] = (c + 1, b + s.size)
        for label, (c, b) in sorted(by_src.items()):
            print(f"  {label:18s}: {c:3d} files, {b / (1024**2):8.2f} MiB")
        return

    # Finalize metadata blocks with real LBAs
    pt_l_bytes = build_path_table(dirs_bfs, "<")
    pt_m_bytes = build_path_table(dirs_bfs, ">")
    assert len(pt_l_bytes) == pt_size and len(pt_m_bytes) == pt_size
    pvd_bytes = build_pvd(
        "DOT_HACK_IMOQ",
        total_sectors,
        pt_size,
        pt_l_lba,
        opt_pt_l_lba,
        pt_m_lba,
        opt_pt_m_lba,
        root,
        ts7,
        ts17,
    )
    term_bytes = build_terminator()

    output_iso.parent.mkdir(parents=True, exist_ok=True)
    tmp_iso = output_iso.with_suffix(".iso.tmp")
    t0 = time.monotonic()

    # Keep open read handles to each retail ISO to avoid repeated open/close overhead
    iso_handles: Dict[Path, BinaryIO] = {}
    try:
        with tmp_iso.open("wb", buffering=COPY_CHUNK_BYTES) as out:
            # 1. System Area (16 zero sectors)
            out.write(b"\x00" * (16 * SECTOR_SIZE))
            # 2. PVD (sector 16) + Terminator (sector 17)
            out.write(pvd_bytes)
            out.write(term_bytes)
            # 2b. Zero padding from sector 18 up to pt_l_lba (sector 257)
            out.write(b"\x00" * ((pt_l_lba - 18) * SECTOR_SIZE))
            # 3. Path Tables (L, opt-L, M, opt-M)
            pt_l_padded = pt_l_bytes.ljust(pt_sectors * SECTOR_SIZE, b"\x00")
            pt_m_padded = pt_m_bytes.ljust(pt_sectors * SECTOR_SIZE, b"\x00")
            out.write(pt_l_padded)
            out.write(pt_l_padded)
            out.write(pt_m_padded)
            out.write(pt_m_padded)
            # 4. Directory Extents
            for d in dirs_bfs:
                dir_bytes, actual_size = layout_directory_bytes(d, ts7)
                assert actual_size == d.extent_size
                out.write(dir_bytes)
            # Pad to first file LBA
            cur_pos = out.tell()
            first_file_pos = sources[0].lba * SECTOR_SIZE
            if cur_pos < first_file_pos:
                out.write(b"\x00" * (first_file_pos - cur_pos))

            # 5. Stream all file data
            written_bytes = 0
            total_data_bytes = sum(s.size for s in sources)
            last_report = t0

            for idx, src in enumerate(sources, 1):
                expected_pos = src.lba * SECTOR_SIZE
                assert out.tell() == expected_pos, f"LBA mismatch at {src.iso_rel_path}: {out.tell()} != {expected_pos}"

                if src.disk_path is not None:
                    with src.disk_path.open("rb") as sf:
                        rem = src.size
                        while rem > 0:
                            buf = sf.read(min(COPY_CHUNK_BYTES, rem))
                            if not buf:
                                raise EOFError(f"Unexpected EOF reading {src.disk_path}")
                            out.write(buf)
                            rem -= len(buf)
                else:
                    assert src.iso_extent is not None
                    ext = src.iso_extent
                    if ext.iso_path not in iso_handles:
                        iso_handles[ext.iso_path] = ext.iso_path.open("rb")
                    sf = iso_handles[ext.iso_path]
                    sf.seek(ext.lba * SECTOR_SIZE)
                    rem = ext.size
                    while rem > 0:
                        buf = sf.read(min(COPY_CHUNK_BYTES, rem))
                        if not buf:
                            raise EOFError(f"Unexpected EOF reading {src.iso_rel_path} from {ext.iso_path}")
                        out.write(buf)
                        rem -= len(buf)

                # Pad file to sector boundary
                pad = (sectors_for(src.size) * SECTOR_SIZE) - src.size
                if pad:
                    out.write(b"\x00" * pad)

                written_bytes += src.size
                now_t = time.monotonic()
                if now_t - last_report >= 3.0 or idx == len(sources):
                    pct = 100.0 * written_bytes / total_data_bytes if total_data_bytes else 100.0
                    mb_s = (written_bytes / (1024 ** 2)) / max(now_t - t0, 0.001)
                    print(
                        f"  [{idx:3d}/{len(sources)}] {pct:5.1f}%  ({mb_s:6.1f} MiB/s)  {src.iso_rel_path}",
                        flush=True,
                    )
                    last_report = now_t

            # 6. Post-gap padding to exact total_sectors
            end_pad = total_bytes - out.tell()
            assert end_pad >= 0
            if end_pad:
                out.write(b"\x00" * end_pad)
    finally:
        for h in iso_handles.values():
            h.close()

    if output_iso.exists():
        output_iso.unlink()
    tmp_iso.rename(output_iso)

    elapsed = time.monotonic() - t0
    print(f"Wrote {output_iso} ({total_bytes:,} bytes / {total_gib:.2f} GiB) in {elapsed:.1f}s")


def main() -> int:
    parser = argparse.ArgumentParser(description="Build the unified 4-in-1 .hack//IMOQ Super-ROM PS2 ISO.")
    parser.add_argument("--root", type=Path, default=Path("."), help="Workspace root containing the 4 retail ISOs")
    parser.add_argument("--build-dir", type=Path, default=Path("build"), help="Directory containing built SLUS_205.64 and DATA/*.PRG")
    parser.add_argument("--output", type=Path, default=Path("build/IMOQ.iso"), help="Output ISO path")
    parser.add_argument("--dry-run", action="store_true", help="Validate inputs and print ISO plan without writing")
    args = parser.parse_args()

    sources = collect_sources(args.root.resolve(), args.build_dir.resolve())
    write_iso(sources, args.output.resolve(), dry_run=args.dry_run)
    return 0


if __name__ == "__main__":
    sys.exit(main())
