#!/usr/bin/env python3
"""
Repack DATA.BIN and build the Japanese cutscene banks for the .hack//IMOQ 4-in-1 Super-ROM:
  1. Recompress all 1,072 DATA.BIN entries from retail gzip into Standard LZ4 Frame
     (32 KiB independent LZ4-HC blocks, magic 0x184D2204).
  2. Build the Japanese Vol. 1 and Vol. 2 cutscene banks (build/STREAM/STR1.BIN and
     STR2.BIN): each stream is the English stream from Quarantine with its voice chunks
     replaced by Infection's/Mutation's Japanese ones (legacy 12-byte 0x2201 PCM headers
     upgraded to the 16-byte voice=0 format), gzipped like retail. The English and native
     dual-audio banks ship as the retail files, so every cutscene streams at its retail
     data rate (real hardware reading over USB cannot sustain more).
  3. Write the matching catalogs to <build-dir>/include/source/{datatbl_offsets,datatbl_files,
     strtbl_files}.inc. The bank offsets depend on the host's zlib, so these are build outputs;
     the copies checked in under include/source serve ELF-only builds without the discs.
"""

from __future__ import annotations

import argparse
import ctypes
import gzip
import json
import os
import platform
import shutil
import struct
import subprocess
import sys
import time
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
from typing import Dict, List, Optional, Tuple

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
from build_iso import DEFAULT_ISOS, IsoExtent, parse_iso9660_files  # noqa: E402

SECTOR = 2048


def align_sector(n: int) -> int:
    return (n + SECTOR - 1) & ~(SECTOR - 1)


def write_if_changed(path: Path, content: str) -> None:
    if path.is_file() and path.read_text(encoding="utf-8") == content:
        return
    path.write_text(content, encoding="utf-8")


# ---------------------------------------------------------------------------
# Native LZ4-HC shared library loader (auto-compiles tools/lz4_hc.c)
# ---------------------------------------------------------------------------

def load_lz4_lib(build_dir: Path) -> ctypes.CDLL:
    src = ROOT / "tools/lz4_hc.c"
    ext = ".dll" if platform.system() == "Windows" else ".so"
    out = build_dir / "tools" / f"lz4_hc{ext}"
    out.parent.mkdir(parents=True, exist_ok=True)

    need_build = (not out.is_file()) or (src.stat().st_mtime > out.stat().st_mtime)
    if need_build:
        cc = shutil.which("clang") or shutil.which("gcc")
        if not cc:
            raise RuntimeError("Need clang or gcc on PATH to build tools/lz4_hc.c")
        cmd = [cc, "-O3", "-shared"]
        if platform.system() != "Windows":
            cmd.append("-fPIC")
        cmd.extend([str(src), "-o", str(out)])
        print(f"Building native LZ4-HC compressor: {' '.join(cmd)}")
        subprocess.run(cmd, check=True)

    lib = ctypes.CDLL(str(out))
    lib.lz4_frame_compress.argtypes = [ctypes.c_char_p, ctypes.c_int, ctypes.c_char_p, ctypes.c_int, ctypes.c_int]
    lib.lz4_frame_compress.restype = ctypes.c_int
    lib.lz4_frame_decompress.argtypes = [ctypes.c_char_p, ctypes.c_int, ctypes.c_char_p, ctypes.c_int]
    lib.lz4_frame_decompress.restype = ctypes.c_int
    return lib


def lz4_compress_and_verify(lib: ctypes.CDLL, raw: bytes, max_chain: int = 64) -> bytes:
    n_raw = len(raw)
    cap = n_raw + (n_raw // 32768 + 2) * 8 + 64
    out_buf = ctypes.create_string_buffer(cap)
    n_comp = lib.lz4_frame_compress(raw, n_raw, out_buf, cap, max_chain)
    if n_comp <= 0:
        raise RuntimeError(f"lz4_frame_compress failed on {n_raw} bytes")
    comp = out_buf.raw[:n_comp]

    # Round-trip verification on every single asset
    ver_buf = ctypes.create_string_buffer(n_raw)
    n_dec = lib.lz4_frame_decompress(comp, n_comp, ver_buf, n_raw)
    if n_dec != n_raw or ver_buf.raw != raw:
        raise RuntimeError(f"LZ4 round-trip mismatch! got {n_dec}, expected {n_raw}")
    return comp


# ---------------------------------------------------------------------------
# CCS Dual-Audio Stream Parser & Muxer (Vol 1/2 JP + EN -> Quarantine Dual)
# ---------------------------------------------------------------------------

def parse_stream_ccs(dec: bytes, legacy_pcm: bool = False) -> dict:
    """
    Parse a streaming animation+PCM CCS file (flag & 64).
    legacy_pcm=True for Infection (STR1.BIN) and Mutation (STR2.BIN), where 0x2201
    uses the 12-byte CCSTRM_FSET_PCM header (myID, u16 dataNum, pad2, u32 dataSize)
    instead of Outbreak/Quarantine's 16-byte header (myID, u8 voice, pad3, u32 dataNum, u32 dataSize).
    """
    n = len(dec)
    pos = 0

    t0, h0, w0 = struct.unpack_from("<HHI", dec, pos)
    assert t0 == 0x0001 and h0 == 0xCCCC
    c_hdr = dec[pos : pos + 8 + w0 * 4]
    pos += 8 + w0 * 4

    t1, h1, w1 = struct.unpack_from("<HHI", dec, pos)
    assert t1 == 0x0002 and h1 == 0xCCCC
    c_idx = dec[pos : pos + 8 + w1 * 4]
    pos += 8 + w1 * 4

    t2, _h2, w2 = struct.unpack_from("<HHI", dec, pos)
    assert t2 == 0x0003 and w2 == 0
    c_setup_mk = dec[pos : pos + 8]
    pos += 8

    setup_pcms = []
    while pos + 8 <= n:
        t, hi, wc = struct.unpack_from("<HHI", dec, pos)
        if t == 0x2200 and hi in (0x0000, 0xCCCC):
            chunk = dec[pos : pos + 8 + wc * 4]
            my_id, ptype, bnum, ttype, voice, dnum, dsz = struct.unpack_from("<IBBBBII", chunk, 8)
            assert wc == 4 + dnum * dsz, f"0x2200 size mismatch: wc={wc}, 4+{dnum}*{dsz}"
            setup_pcms.append((voice, chunk))
            pos += 8 + wc * 4
        else:
            break

    setup_rest_start = pos

    # Locate 0x0005 (wcnt=1) immediately followed by 0xFF01_CCCC (wcnt=1)
    frame_start = -1
    search_pos = setup_rest_start
    while True:
        idx = dec.find(b"\x01\xff\xcc\xcc\x01\x00\x00\x00", search_pos)
        if idx < 0:
            break
        if idx >= 12:
            ft, fhi, fwc = struct.unpack_from("<HHI", dec, idx - 12)
            if ft == 0x0005 and fhi in (0x0000, 0xCCCC) and fwc == 1:
                frame_start = idx - 12
                break
        search_pos = idx + 4

    assert frame_start >= setup_rest_start, "Failed to locate 0x0005+0xFF01 frame start"
    setup_rest = dec[setup_rest_start:frame_start]

    pos = frame_start
    ft, _fhi, fwc = struct.unpack_from("<HHI", dec, pos)
    assert ft == 0x0005 and fwc == 1
    frame_mk = dec[pos : pos + 12]
    pos += 12

    frames = []
    cur = None
    while pos + 8 <= n:
        t, hi, wc = struct.unpack_from("<HHI", dec, pos)
        if hi not in (0xCCCC, 0x0000):
            raise ValueError(f"Unexpected frame chunk hi=0x{hi:04X} tag=0x{t:04X} at 0x{pos:X}")
        clen = 8 + wc * 4
        chunk = dec[pos : pos + clen]
        pos += clen
        if t == 0xFF01:
            assert wc == 1
            fnum = struct.unpack_from("<I", chunk, 8)[0]
            cur = [fnum, chunk, []]
            frames.append(cur)
        else:
            assert cur is not None
            if t == 0x2201:
                if legacy_pcm:
                    my_id, dnum, dsz = struct.unpack_from("<IHxxI", chunk, 8)
                    assert wc == 3 + dnum * dsz
                else:
                    my_id, voice, dnum, dsz = struct.unpack_from("<IBxxxII", chunk, 8)
                    assert wc == 4 + dnum * dsz
            cur[2].append((t, chunk))

    assert pos == n, f"Unparsed tail: pos=0x{pos:X} != len=0x{n:X}"
    return {
        "hdr": c_hdr,
        "idx": c_idx,
        "setup_mk": c_setup_mk,
        "setup_pcms": setup_pcms,
        "setup_rest": setup_rest,
        "frame_mk": frame_mk,
        "frames": frames,
    }


def upgrade_legacy_pcm_setup(chunk: bytes) -> bytes:
    """Ensure 0x2200 setup PCM chunk has voice=0 (Japanese)."""
    buf = bytearray(chunk)
    buf[8 + 7] = 0  # CCSTRM_PCM::voice = 0
    return bytes(buf)


def upgrade_legacy_pcm_frame(chunk: bytes) -> bytes:
    """Upgrade Vol 1/2 12-byte 0x2201 CCSTRM_FSET_PCM chunk to Quarantine 16-byte format (voice=0)."""
    tag, hi, wc = struct.unpack_from("<HHI", chunk, 0)
    assert tag == 0x2201
    my_id, dnum, dsz = struct.unpack_from("<IHxxI", chunk, 8)
    assert wc == 3 + dnum * dsz
    pcm_payload = chunk[8 + 12 :]
    assert len(pcm_payload) == dnum * dsz * 4
    new_wc = 4 + dnum * dsz
    new_hdr = struct.pack("<HHII Bxxx II", 0x2201, hi, new_wc, my_id, 0, dnum, dsz)
    return new_hdr + pcm_payload


def japanese_voice_ccs(en_dec: bytes, jp_dec: bytes) -> bytes:
    """
    The English (Quarantine, voice=1) stream with its voice replaced by the Japanese
    (Infection/Mutation) one: setup and per-frame PCM chunks come from the Japanese stream,
    upgraded to the 16-byte voice=0 format; everything else is the English stream's.
    Only one language's audio is in the result, keeping the retail data rate.
    """
    ep = parse_stream_ccs(en_dec, legacy_pcm=False)
    jp = parse_stream_ccs(jp_dec, legacy_pcm=True)

    jp_frame_pcms: Dict[int, List[bytes]] = {}
    for fnum, _fhdr, clist in jp["frames"]:
        pcms = [upgrade_legacy_pcm_frame(ch) for t, ch in clist if t == 0x2201]
        if pcms:
            jp_frame_pcms[fnum] = pcms

    parts: List[bytes] = [ep["hdr"], ep["idx"], ep["setup_mk"]]
    parts += [upgrade_legacy_pcm_setup(ch) for _v, ch in jp["setup_pcms"]]
    parts.append(ep["setup_rest"])
    parts.append(ep["frame_mk"])

    used_jp_frames = set()
    for fnum, fhdr, clist in ep["frames"]:
        parts.append(fhdr)
        if fnum in jp_frame_pcms:
            parts += jp_frame_pcms[fnum]
            used_jp_frames.add(fnum)
        parts += [ch for t, ch in clist if t != 0x2201]

    assert used_jp_frames == set(jp_frame_pcms), f"Dropped JP PCM frames: {set(jp_frame_pcms) - used_jp_frames}"

    out = b"".join(parts)
    vp = parse_stream_ccs(out, legacy_pcm=False)
    assert all(v == 0 for v, _ in vp["setup_pcms"]), "English setup PCM left in a Japanese stream"
    for _f, _h, clist in vp["frames"]:
        for t, ch in clist:
            if t == 0x2201:
                assert ch[12] == 0, "English frame PCM left in a Japanese stream"
    return out


# ---------------------------------------------------------------------------
# Repack DATA/DATA.BIN
# ---------------------------------------------------------------------------

def repack_data_bin(
    manifest: dict,
    q_iso: Path,
    q_map: Dict[str, IsoExtent],
    build_dir: Path,
    lib: ctypes.CDLL,
    workers: int,
    table_dir: Path,
) -> None:
    t0 = time.monotonic()
    data_ext = q_map["DATA/DATA.BIN"]
    db = manifest["data_bin"]
    retail_offsets: List[int] = db["category_offsets"]
    cats: List[dict] = db["categories"]

    # Read all raw retail entries first (sequential disk reads)
    tasks: List[Tuple[int, int, str, bytes, bool]] = []
    orig_total = 0
    with q_iso.open("rb") as f:
        for ci, cat in enumerate(cats):
            base = retail_offsets[ci]
            for ri, row in enumerate(cat["rows"]):
                name, ofs, sz, uncomp = row
                if not name:
                    continue
                orig_total += sz
                f.seek(data_ext.lba * SECTOR + base + ofs)
                raw_disk = f.read(sz)
                is_gz = raw_disk[:2] == b"\x1f\x8b" and uncomp > 0
                tasks.append((ci, ri, name, raw_disk, is_gz))

    def process_one(item: Tuple[int, int, str, bytes, bool]) -> Tuple[int, int, bytes, int]:
        ci, ri, _name, raw_disk, is_gz = item
        if not is_gz:
            return ci, ri, raw_disk, 0
        dec = gzip.decompress(raw_disk)
        comp = lz4_compress_and_verify(lib, dec, max_chain=64)
        return ci, ri, comp, len(dec)

    print(f"[1/2] Repacking DATA/DATA.BIN ({len(tasks)} entries -> LZ4-HC 32 KiB) using {workers} threads...")
    results: Dict[Tuple[int, int], Tuple[bytes, int]] = {}
    with ThreadPoolExecutor(max_workers=workers) as ex:
        for ci, ri, comp, dec_len in ex.map(process_one, tasks):
            results[(ci, ri)] = (comp, dec_len)

    # Write build/DATA/DATA.BIN + generate datatbl_offsets.inc & datatbl_files.inc
    out_bin = build_dir / "DATA/DATA.BIN"
    out_bin.parent.mkdir(parents=True, exist_ok=True)
    new_cat_offsets: List[int] = []
    new_cats_rows: List[Tuple[str, List[Tuple[str, int, int, int]]]] = []
    cur_pos = 0

    with out_bin.open("wb") as out:
        for ci, cat in enumerate(cats):
            cur_pos = align_sector(cur_pos)
            if out.tell() < cur_pos:
                out.write(b"\x00" * (cur_pos - out.tell()))
            cat_base = cur_pos
            new_cat_offsets.append(cat_base)
            out_rows: List[Tuple[str, int, int, int]] = []
            for ri, row in enumerate(cat["rows"]):
                name, _ofs, _sz, orig_uncomp = row
                if not name:
                    out_rows.append(("", 0, 0, 0))
                    continue
                comp, dec_len = results[(ci, ri)]
                rel_ofs = cur_pos - cat_base
                out.write(comp)
                cur_pos += len(comp)
                padded = align_sector(cur_pos)
                if padded > cur_pos:
                    out.write(b"\x00" * (padded - cur_pos))
                    cur_pos = padded
                out_rows.append((name, rel_ofs, len(comp), dec_len if dec_len else orig_uncomp))
            new_cats_rows.append((cat["name"], out_rows))
    new_cat_offsets.append(0)  # category 19 = direct files

    # Write <build-dir>/include/source/datatbl_offsets.inc
    ofs_lines = ["// DATA.BIN category offsets (LZ4-HC 32 KiB repacked)\n"]
    for i in range(0, len(new_cat_offsets), 10):
        chunk = ", ".join(f"0x{x:08X}" for x in new_cat_offsets[i : i + 10])
        ofs_lines.append(chunk + ",\n")
    write_if_changed(table_dir / "datatbl_offsets.inc", "".join(ofs_lines))

    # Write <build-dir>/include/source/datatbl_files.inc
    f_lines = ["// DATA.BIN files per category: name, offset, packed (LZ4-HC) and unpacked size\n\n"]
    for cname, rows in new_cats_rows:
        f_lines.append(f"FILEDATA {cname}[{len(rows)}] = {{\n")
        for name, rel_ofs, sz, uncomp in rows:
            f_lines.append(f'    {{ "{name}", 0x{rel_ofs:X}, {sz}, {uncomp} }},\n')
        f_lines.append("};\n\n")
    write_if_changed(table_dir / "datatbl_files.inc", "".join(f_lines))

    elapsed = time.monotonic() - t0
    print(
        f"  Wrote {out_bin.relative_to(ROOT)}: {out_bin.stat().st_size / 1048576:.2f} MiB "
        f"(was {data_ext.size / 1048576:.2f} MiB gzip, delta {(out_bin.stat().st_size - data_ext.size) / 1048576:+.2f} MiB) in {elapsed:.1f}s"
    )


# ---------------------------------------------------------------------------
# Cutscene banks: retail English/dual-audio banks + built Japanese Vol 1/2 banks
# ---------------------------------------------------------------------------

# Bank number (STREAMDATA header type, ccCd->fpStreamP index) -> retail source of that bank.
# Banks 0-5 ship as the retail files (tools/build_iso.py); the catalog keeps their retail offsets.
RETAIL_BANKS = {
    0: ("quarantine", "STREAM/STRCMNE.BIN"),
    1: ("quarantine", "STREAM/STR1E.BIN"),
    2: ("quarantine", "STREAM/STR2E.BIN"),
    3: ("outbreak", "STREAM/STR3E.BIN"),
    4: ("quarantine", "STREAM/STR4E.BIN"),
    5: ("quarantine", "STREAM/STRSUBE.BIN"),
}

# Japanese Vol 1/2 banks built here: bank -> (English bank, stream IDs, Japanese source, output)
JAPANESE_BANKS = {
    6: (1, range(0, 21), "infection", "STREAM/STR1.BIN", "STR1.BIN"),
    7: (2, range(21, 50), "mutation", "STREAM/STR2.BIN", "STR2.BIN"),
}

STR7000_CHILDREN = {"str7000TblPre", "str7000TblTown", "str7000TblTownC", "str7000TblAfter"}


def stream_rows(arr: dict) -> List[Tuple[int, list]]:
    """(row index, row) for the sub-stream rows of a table that hold data."""
    return [(ri, r) for ri, r in enumerate(arr["rows"]) if ri > 0 and r[0] and r[2] > 0]


def table_base(arr: dict) -> int:
    return (arr["rows"][0][1] + 0x7FF) // 0x800 * SECTOR


def sub_offset(arr: dict, row: list) -> int:
    return table_base(arr) + (row[1] + 0x7FF) // 0x800 * SECTOR


def check_retail_banks(arrs: Dict[str, dict], iso_paths, iso_maps) -> int:
    """Every compressed sub-stream row of a retail-bank table must start a gzip member."""
    checked = 0
    handles = {}
    try:
        for arr in arrs.values():
            if arr["name"].startswith(("jpV1_", "jpV2_")) or arr["name"] in STR7000_CHILDREN:
                continue
            bank = arr["rows"][0][3]
            if bank not in RETAIL_BANKS:
                continue
            iso_k, rel = RETAIL_BANKS[bank]
            ext = iso_maps[iso_k][rel]
            f = handles.setdefault(iso_k, iso_paths[iso_k].open("rb"))
            for _ri, r in stream_rows(arr):
                if r[5] <= 0:
                    continue
                ofs = sub_offset(arr, r)
                assert ofs + r[2] <= ext.size, f"{arr['name']} row {r[0]} past the end of {rel}"
                f.seek(ext.lba * SECTOR + ofs)
                assert f.read(2) == b"\x1f\x8b", f"{arr['name']} row {r[0]} is not a gzip member in {rel}"
                checked += 1
    finally:
        for f in handles.values():
            f.close()
    return checked


def repack_stream_bins(
    manifest: dict,
    iso_paths: Dict[str, Path],
    iso_maps: Dict[str, Dict[str, IsoExtent]],
    build_dir: Path,
    workers: int,
    table_dir: Path,
) -> None:
    t0 = time.monotonic()
    sb = manifest["stream_bins"]
    en_tbl: List[str] = sb["streamTbl"]
    jp_tbl: List[str] = sb["streamTblJp"]
    arrs: Dict[str, dict] = {a["name"]: a for a in sb["arrays"]}

    checked = check_retail_banks(arrs, iso_paths, iso_maps)
    print(f"[2/2] Retail cutscene banks: {checked} sub-streams start gzip members at their catalog offsets")

    out_dir = build_dir / "STREAM"
    out_dir.mkdir(parents=True, exist_ok=True)
    jp_arrays: Dict[str, List[tuple]] = {}  # Japanese table name -> rebuilt rows

    for bank, (en_bank, ids, jp_iso_k, jp_rel, out_name) in JAPANESE_BANKS.items():
        bt0 = time.monotonic()
        en_iso_k, en_rel = RETAIL_BANKS[en_bank]
        en_ext = iso_maps[en_iso_k][en_rel]
        jp_ext = iso_maps[jp_iso_k][jp_rel]

        # Sub-streams to write, deduplicated by their English source (tables share title parts)
        jobs: Dict[Tuple[int, int], Optional[Tuple[int, int, int]]] = {}  # (en_ofs, en_size) -> JP (ofs, size, gz) or None
        tables = []
        for idx in ids:
            en_arr, jp_name = arrs[en_tbl[idx]], jp_tbl[idx]
            if en_tbl[idx] == jp_name:
                continue
            jp_arr = arrs[jp_name]
            en_subs, jp_subs = stream_rows(en_arr), stream_rows(jp_arr)
            assert len(en_subs) == len(jp_subs), f"Sub count mismatch at {en_arr['name']} vs {jp_name}"
            for (_ei, er), (_ji, jr) in zip(en_subs, jp_subs):
                key = (sub_offset(en_arr, er), er[2])
                voiced = (er[4] & 64) != 0 and er[5] > 0
                jobs.setdefault(key, (sub_offset(jp_arr, jr), jr[2], jr[5]) if voiced else None)
            tables.append((jp_name, en_arr))

        def build(item):
            (en_ofs, en_size), jp = item
            with iso_paths[en_iso_k].open("rb") as f:
                f.seek(en_ext.lba * SECTOR + en_ofs)
                en_raw = f.read(en_size)
            if jp is None:
                return en_raw, None  # no voice: the English sub-stream as is
            with iso_paths[jp_iso_k].open("rb") as f:
                f.seek(jp_ext.lba * SECTOR + jp[0])
                jp_raw = f.read(jp[1])
            dec = japanese_voice_ccs(gzip.decompress(en_raw), gzip.decompress(jp_raw))
            return gzip.compress(dec, compresslevel=9, mtime=0), len(dec)

        new_loc: Dict[Tuple[int, int], Tuple[int, int, Optional[int]]] = {}
        items = sorted(jobs.items())
        with (out_dir / out_name).open("wb") as out, ThreadPoolExecutor(max_workers=workers) as ex:
            for (key, _jp), (blob, dec_len) in zip(items, ex.map(build, items)):
                ofs = out.tell()
                out.write(blob)
                out.write(b"\0" * (align_sector(len(blob)) - len(blob)))
                new_loc[key] = (ofs, len(blob), dec_len)

        for jp_name, en_arr in tables:
            rows = en_arr["rows"]
            offsets = [new_loc[(sub_offset(en_arr, r), r[2])][0] for _ri, r in stream_rows(en_arr)]
            base = min(offsets)
            hdr = rows[0]
            new_rows = [(hdr[0], base, hdr[2], bank, hdr[4], hdr[5])]
            for ri in range(1, len(rows)):
                r = rows[ri]
                if r[0] and r[2] > 0:
                    ofs, size, dec_len = new_loc[(sub_offset(en_arr, r), r[2])]
                    new_rows.append((r[0], ofs - base, size, r[3], r[4], r[5] if dec_len is None else dec_len))
                else:
                    new_rows.append(tuple(r))
            jp_arrays[jp_name] = new_rows

        size = (out_dir / out_name).stat().st_size
        print(f"  STREAM/{out_name:9s}: {len(items):3d} subs -> {size / 1048576:6.1f} MiB (retail {jp_rel} {jp_ext.size / 1048576:.1f} MiB) [{time.monotonic() - bt0:.1f}s]")

    out_lines: List[str] = [
        "// Cutscene stream tables: banks 0-5 are the retail files (retail offsets), banks 6-7 the\n",
        "// Japanese Vol 1/2 banks built by tools/repack_assets.py\n",
        sb["str7000Out_src"],
        "\n\n",
    ]
    for arr in sb["arrays"]:
        aname = arr["name"]
        if aname.startswith(("jpV1_", "jpV2_")):
            if aname not in jp_arrays:
                continue
            rows = jp_arrays[aname]
        else:
            rows = [tuple(r) for r in arr["rows"]]
        qual = "static " if arr["static"] else ""
        out_lines.append(f"{qual}STREAMDATA {aname}[{len(rows)}] = {{\n")
        for r in rows:
            name_tok = f'"{r[0]}"' if r[0] is not None else "0"
            out_lines.append(f"    {{ {name_tok}, 0x{r[1]:x}, {r[2]}, {r[3]}, {r[4]}, {r[5]} }},\n")
        out_lines.append("};\n\n")

    write_if_changed(table_dir / "strtbl_files.inc", "".join(out_lines))
    print(f"  Japanese cutscene banks built in {time.monotonic() - t0:.1f}s")


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--root", type=Path, default=ROOT)
    parser.add_argument("--build-dir", type=Path, default=ROOT / "build")
    parser.add_argument("--workers", type=int, default=min(os.cpu_count() or 4, 12))
    args = parser.parse_args()

    root_dir = args.root.resolve()
    build_dir = args.build_dir.resolve()
    manifest = json.loads((root_dir / "config/retail_tables.json").read_text(encoding="utf-8"))
    iso_paths = {k: root_dir / v for k, v in DEFAULT_ISOS.items()}
    for name, p in iso_paths.items():
        if not p.is_file():
            raise FileNotFoundError(f"Missing retail {name} ISO: {p}")
    iso_maps = {k: parse_iso9660_files(p) for k, p in iso_paths.items()}

    lib = load_lz4_lib(build_dir)
    table_dir = build_dir / "include/source"
    table_dir.mkdir(parents=True, exist_ok=True)
    repack_data_bin(manifest, iso_paths["quarantine"], iso_maps["quarantine"], build_dir, lib, args.workers, table_dir)
    repack_stream_bins(manifest, iso_paths, iso_maps, build_dir, args.workers, table_dir)
    print("Asset repacking complete! Now run `ninja` and `ninja iso`.")
    return 0


if __name__ == "__main__":
    sys.exit(main())
