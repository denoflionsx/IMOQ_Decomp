#!/usr/bin/env python3
"""Build the IMOQ DVD-9 image from the linked program, repacked banks and one retail set."""
from __future__ import annotations

import argparse
import datetime
import re
import struct
import sys
import tempfile
import time
import tomllib
from collections import deque
from contextlib import ExitStack
from dataclasses import dataclass, field
from pathlib import Path
from typing import BinaryIO

if __package__:
    from .discs import GAMES, configured, stream_banks
else:
    from discs import GAMES, configured, stream_banks

SECTOR_SIZE = 2048
COPY_CHUNK_BYTES = 4 * 1024 * 1024  # 4 MiB streaming buffer
DVD9_MAX_SECTORS = 4_173_824        # ~8.54 GB PS2 DVD-9 ceiling

VOICE_DIRS = {"VOICE1J": "VOICE", "VOICE1E": "VOICE_E", "VOICE2J": "VOICE2", "VOICE2E": "VOICE2_E"}

BUILT_FILES = (
    "SYSTEM.CNF", "SLUS_205.64", "DATA/GCMN.PRG", "DATA/DEMO.PRG", "DATA/DESKTOP.PRG",
    "DATA/TOPPAGE.PRG", "DATA/DATA.BIN", "DATA/LANG.BIN",
)


@dataclass
class IsoExtent:
    iso_path: Path
    lba: int
    size: int

    @property
    def offset(self) -> int:
        return self.lba * SECTOR_SIZE

    def read(self, offset: int = 0, size: int | None = None) -> bytes:
        with self.iso_path.open("rb") as source:
            return self.read_from(source, offset, self.size - offset if size is None else size)

    def read_from(self, source: BinaryIO, offset: int, size: int) -> bytes:
        if offset < 0 or size < 0 or offset + size > self.size:
            raise ValueError(f"Read outside ISO extent at LBA {self.lba}")
        source.seek(self.offset + offset)
        data = source.read(size)
        if len(data) != size:
            raise EOFError(f"Short read from {self.iso_path} at LBA {self.lba}")
        return data


def parse_iso9660_files(iso_path: Path) -> dict[str, IsoExtent]:
    """Index files by uppercase path without ISO9660 version suffixes."""
    files: dict[str, IsoExtent] = {}
    with iso_path.open("rb") as f:
        f.seek(16 * SECTOR_SIZE)
        pvd = f.read(SECTOR_SIZE)
        if len(pvd) < SECTOR_SIZE or pvd[0] != 1 or pvd[1:6] != b"CD001":
            raise ValueError(f"{iso_path}: Invalid ISO9660 Primary Volume Descriptor")

        root_lba, root_size = struct.unpack_from("<I4xI", pvd, 158)

        def walk_dir(lba: int, size: int, prefix: str) -> None:
            data = IsoExtent(iso_path, lba, size).read_from(f, 0, size)
            pos = 0
            while pos < size:
                rec_len = data[pos]
                if rec_len == 0:
                    pos += SECTOR_SIZE - pos % SECTOR_SIZE
                    continue
                rec = data[pos : pos + rec_len]
                pos += rec_len
                if len(rec) < 33:
                    continue
                ext_lba, ext_size = struct.unpack_from("<I4xI", rec, 2)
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
                    files[full] = IsoExtent(iso_path, ext_lba, ext_size)

        walk_dir(root_lba, root_size, "")
    return files


def retail_files(root_dir: Path, paths: list[str]) -> dict[str, dict[str, IsoExtent]]:
    files = {}
    for game, path in zip(GAMES, paths, strict=True):
        entries = {}
        for name, extent in parse_iso9660_files(root_dir / path).items():
            folder, slash, filename = name.partition("/")
            if name == "VOICE1E/BGM.BIN":
                name = "VOICE/BGM.BIN"
            elif name == "IOPRP255.IMG":
                name = "IOPRP243.IMG"
            elif folder in VOICE_DIRS:
                name = VOICE_DIRS[folder] + slash + filename
            entries[name] = extent
        files[game] = entries
    return files


def both16(val: int) -> bytes:
    return struct.pack("<H", val) + struct.pack(">H", val)


def both32(val: int) -> bytes:
    return struct.pack("<I", val) + struct.pack(">I", val)


def sectors_for(size: int) -> int:
    return (size + SECTOR_SIZE - 1) // SECTOR_SIZE if size > 0 else 1


def encode_dir_timestamp(dt: datetime.datetime) -> bytes:
    return struct.pack("7B", dt.year - 1900, dt.month, dt.day, dt.hour, dt.minute, dt.second, 0)


def encode_pvd_timestamp(dt: datetime.datetime) -> bytes:
    s = dt.strftime("%Y%m%d%H%M%S00").encode("ascii")
    return s + b"\x00"


def make_dir_record(file_id: bytes, lba: int, size: int, is_dir: bool, ts7: bytes) -> bytes:
    rec_len = 33 + len(file_id)
    if rec_len & 1:
        rec_len += 1
    rec = bytearray(rec_len)
    rec[0] = rec_len
    rec[2:10] = both32(lba)
    rec[10:18] = both32(size)
    rec[18:25] = ts7
    rec[25] = 0x02 if is_dir else 0x00
    rec[28:32] = both16(1)  # Volume sequence number
    rec[32] = len(file_id)
    rec[33 : 33 + len(file_id)] = file_id
    return bytes(rec)


@dataclass
class FileSource:
    iso_rel_path: str
    size: int
    disk_path: Path | None = None
    iso_extent: IsoExtent | None = None
    source_label: str = ""
    lba: int = 0


@dataclass
class DirNode:
    name: str
    parent: DirNode | None = None
    subdirs: dict[str, DirNode] = field(default_factory=dict)
    files: dict[str, FileSource] = field(default_factory=dict)
    dir_num: int = 0        # 1-based path table index
    lba: int = 0
    extent_size: int = 0    # Unpadded size recorded by CDVDGEN


def layout_directory_bytes(node: DirNode, ts7: bytes) -> tuple[bytes, int]:
    """Return the sector-padded directory and its unpadded length."""
    parent = node.parent or node
    records: list[bytes] = [
        make_dir_record(b"\x00", node.lba, node.extent_size, True, ts7),
        make_dir_record(b"\x01", parent.lba, parent.extent_size, True, ts7),
    ]

    entries = [(name.encode("ascii"), child.lba, child.extent_size, True) for name, child in node.subdirs.items()]
    entries += [((name + ";1").encode("ascii"), src.lba, src.size, False) for name, src in node.files.items()]
    records.extend(make_dir_record(*entry, ts7) for entry in sorted(entries))

    out = bytearray()
    for rec in records:
        pos_in_sec = len(out) % SECTOR_SIZE
        if pos_in_sec + len(rec) > SECTOR_SIZE:
            out.extend(b"\x00" * (SECTOR_SIZE - pos_in_sec))
        out.extend(rec)

    return bytes(out).ljust(sectors_for(len(out)) * SECTOR_SIZE, b"\0"), len(out)


def build_path_table(dirs_bfs: list[DirNode], endian: str) -> bytes:
    """Build Type-L ('<') or Type-M ('>') ISO9660 path table."""
    out = bytearray()
    header = struct.Struct(endian + "BBIH")
    for d in dirs_bfs:
        ident = b"\x00" if d.parent is None else d.name.encode("ascii")
        parent_num = 1 if d.parent is None else d.parent.dir_num
        out.extend(header.pack(len(ident), 0, d.lba, parent_num))
        out.extend(ident)
        if len(ident) & 1:
            out.append(0)
    return bytes(out)


# Keep boot files and programs near the inner edge of the disc.
ROOT_ORDER = {"SYSTEM.CNF": 0, "SLUS_205.64": 1, "IOPRP243.IMG": 2, "OUTSIDE.BIN": 99}
DIRECTORY_ORDER = {"MODULES": 3, "DATA": 5, "PSS": 6, "VOICE": 7, "VOICE_E": 8, "VOICE2": 9, "VOICE2_E": 10, "STREAM": 11}


def file_sort_priority(path: str) -> tuple[int, str]:
    directory, separator, _ = path.partition("/")
    if not separator:
        return ROOT_ORDER.get(path, 50), path
    if directory == "DATA" and path.endswith(".PRG"):
        return 4, path
    return DIRECTORY_ORDER.get(directory, 50), path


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
    pvd[702:813] = b" " * 111                         # Copyright, abstract and bibliographic files
    pvd[813:847] = ts17 * 2                            # Creation and modification
    pvd[847:881] = (b"0" * 16 + b"\x00") * 2           # Expiration and effective dates
    pvd[881] = 1                                       # File Structure Version
    return bytes(pvd)


def build_terminator() -> bytes:
    return b"\xffCD001\x01".ljust(SECTOR_SIZE, b"\0")


def standalone_ccs(root_dir: Path) -> dict[str, Path]:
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


def collect_sources(root_dir: Path, build_dir: Path) -> list[FileSource]:
    region, paths = configured(root_dir, build_dir)
    print(f"Scanning the four {region.upper()} base discs...")
    discs = retail_files(root_dir, paths)
    merged = {}

    def add(game, name, target=None):
        entry = discs[game][name]
        target = target or name
        merged[target] = FileSource(target, entry.size, iso_extent=entry, source_label=game.title())

    for name in discs["quarantine"]:
        if name in ("IOPRP243.IMG", "OUTSIDE.BIN") or name.startswith(("MODULES/", "PSS/", "VOICE", "DATA/")):
            add("quarantine", name)
    for volume, game in enumerate(GAMES[:3], 1):
        add(game, f"PSS/OPENING{volume if volume > 1 else ''}.PSS")
        add(game, f"VOICE/EVVOL{volume}.BIN")
        if region == "jp":
            add(game, f"VOICE/EVVOL{volume}P.BIN")
        else:
            add(game, f"VOICE_E/EVVOL{volume}_E.BIN")

    boss_game = "mutation" if region == "pal" else "outbreak"
    add(boss_game, "VOICE/BOSSTALK.BIN")
    if region != "jp":
        add(boss_game, "VOICE_E/BSTALK_E.BIN")
        add(boss_game, "VOICE_E/MIAE.BIN")

    targets = [name for _, name in stream_banks("us")] + ["STREAM/STRKR.BIN"]
    for index, (game, name) in enumerate(stream_banks(region)):
        add(game, name, targets[index])

    rebuilt = ("STREAM/STR1.BIN", "STREAM/STR2.BIN") if region == "us" else ()
    for name in (*BUILT_FILES, *rebuilt):
        path = build_dir / name
        if not path.is_file():
            raise FileNotFoundError(f"Missing build output {path}. Run ninja first.")
        merged[name] = FileSource(name, path.stat().st_size, disk_path=path, source_label="Built:IMOQ")
    for name, path in standalone_ccs(root_dir).items():
        merged[name] = FileSource(name, path.stat().st_size, disk_path=path, source_label="Standalone CCS")

    return sorted(merged.values(), key=lambda src: file_sort_priority(src.iso_rel_path))


def build_tree(sources: list[FileSource]) -> tuple[DirNode, list[DirNode]]:
    root = DirNode(name="")
    for src in sources:
        parts = src.iso_rel_path.split("/")
        cur = root
        for d in parts[:-1]:
            if d not in cur.subdirs:
                cur.subdirs[d] = DirNode(name=d, parent=cur)
            cur = cur.subdirs[d]
        cur.files[parts[-1]] = src

    # The path table lists directories breadth-first, sorted within each parent.
    dirs_bfs: list[DirNode] = []
    queue = deque([root])
    while queue:
        node = queue.popleft()
        dirs_bfs.append(node)
        node.dir_num = len(dirs_bfs)
        for child_name in sorted(node.subdirs):
            queue.append(node.subdirs[child_name])

    return root, dirs_bfs


def copy_payload(source: BinaryIO, output: BinaryIO, size: int) -> None:
    while size:
        data = source.read(min(COPY_CHUNK_BYTES, size))
        if not data:
            raise EOFError(f"Unexpected EOF reading {source.name}")
        output.write(data)
        size -= len(data)


def write_iso(sources: list[FileSource], output_iso: Path, dry_run: bool = False) -> None:
    now = datetime.datetime(2026, 1, 1, 0, 0, 0)
    ts7 = encode_dir_timestamp(now)
    ts17 = encode_pvd_timestamp(now)

    root, dirs_bfs = build_tree(sources)

    # Record sizes do not depend on the final sector addresses.
    for d in dirs_bfs:
        _, d.extent_size = layout_directory_bytes(d, ts7)

    # CDVDGEN places two little-endian and two big-endian path tables at sector 257.
    pt_size = len(build_path_table(dirs_bfs, "<"))
    pt_sectors = sectors_for(pt_size)
    path_tables = [257 + index * pt_sectors for index in range(4)]
    next_lba = path_tables[-1] + pt_sectors
    for d in dirs_bfs:
        d.lba = next_lba
        next_lba += sectors_for(d.extent_size)

    # Start files on a DVD ECC block boundary.
    next_lba = max(272, (next_lba + 15) // 16 * 16)
    for src in sources:
        src.lba = next_lba
        next_lba += sectors_for(src.size)

    total_sectors = next_lba + 150  # Post-gap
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
        by_src: dict[str, tuple[int, int]] = {}
        for s in sources:
            c, b = by_src.get(s.source_label, (0, 0))
            by_src[s.source_label] = (c + 1, b + s.size)
        for label, (c, b) in sorted(by_src.items()):
            print(f"  {label:18s}: {c:3d} files, {b / (1024**2):8.2f} MiB")
        return

    little = build_path_table(dirs_bfs, "<")
    big = build_path_table(dirs_bfs, ">")
    assert len(little) == pt_size and len(big) == pt_size
    pvd = build_pvd("DOT_HACK_IMOQ", total_sectors, pt_size, *path_tables, root, ts7, ts17)

    output_iso.parent.mkdir(parents=True, exist_ok=True)
    temp = tempfile.NamedTemporaryFile(dir=output_iso.parent, prefix=output_iso.name + ".", suffix=".tmp",
                                       mode="wb", buffering=COPY_CHUNK_BYTES, delete=False)
    tmp_iso = Path(temp.name)
    t0 = time.monotonic()

    iso_handles: dict[Path, BinaryIO] = {}
    try:
        with ExitStack() as stack, temp as out:
            out.write(bytes(16 * SECTOR_SIZE))
            out.write(pvd)
            out.write(build_terminator())
            out.write(bytes((path_tables[0] - 18) * SECTOR_SIZE))
            for table in (little, little, big, big):
                out.write(table.ljust(pt_sectors * SECTOR_SIZE, b"\0"))
            for d in dirs_bfs:
                dir_bytes, actual_size = layout_directory_bytes(d, ts7)
                assert actual_size == d.extent_size
                out.write(dir_bytes)
            first_file_pos = sources[0].lba * SECTOR_SIZE
            out.write(bytes(first_file_pos - out.tell()))

            written_bytes = 0
            total_data_bytes = sum(s.size for s in sources)
            last_report = t0

            for idx, src in enumerate(sources, 1):
                expected_pos = src.lba * SECTOR_SIZE
                assert out.tell() == expected_pos, f"LBA mismatch at {src.iso_rel_path}: {out.tell()} != {expected_pos}"

                if src.disk_path is not None:
                    with src.disk_path.open("rb") as source:
                        copy_payload(source, out, src.size)
                else:
                    ext = src.iso_extent
                    assert ext is not None and ext.size == src.size
                    if ext.iso_path not in iso_handles:
                        iso_handles[ext.iso_path] = stack.enter_context(ext.iso_path.open("rb"))
                    source = iso_handles[ext.iso_path]
                    source.seek(ext.offset)
                    copy_payload(source, out, ext.size)
                out.write(bytes(sectors_for(src.size) * SECTOR_SIZE - src.size))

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

            end_pad = total_bytes - out.tell()
            assert end_pad >= 0
            out.write(bytes(end_pad))
        tmp_iso.replace(output_iso)
    finally:
        tmp_iso.unlink(missing_ok=True)

    elapsed = time.monotonic() - t0
    print(f"Wrote {output_iso} ({total_bytes:,} bytes / {total_gib:.2f} GiB) in {elapsed:.1f}s")


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--root", type=Path, default=Path("."), help="Project root containing the selected disc sets")
    parser.add_argument("--build-dir", type=Path, default=Path("build"), help="Directory containing built SLUS_205.64 and DATA/*.PRG")
    parser.add_argument("--output", type=Path, default=Path("build/IMOQ.iso"), help="Output ISO path")
    parser.add_argument("--dry-run", action="store_true", help="Validate inputs and print ISO plan without writing")
    args = parser.parse_args()

    sources = collect_sources(args.root.resolve(), args.build_dir.resolve())
    write_iso(sources, args.output.resolve(), dry_run=args.dry_run)
    return 0


if __name__ == "__main__":
    sys.exit(main())
