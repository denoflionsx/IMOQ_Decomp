#!/usr/bin/env python3
"""
Repack DATA.BIN and all 6 STREAM/*.BIN banks for the .hack//IMOQ 4-in-1 Super-ROM:
  1. Mux Vol. 1 (STR1.BIN + STR1E.BIN -> build/STREAM/STR1E.BIN) and
     Vol. 2 (STR2.BIN + STR2E.BIN -> build/STREAM/STR2E.BIN) into single native
     dual-audio Quarantine CCS containers (upgrading legacy 12-byte 0x2201 PCM
     headers from Infection/Mutation to Quarantine's 16-byte voice-tagged format),
     eliminating ~745 MiB of duplicated STR1.BIN/STR2.BIN files from the disc.
  2. Recompress all 1,072 DATA.BIN entries and all 6 STREAM/*.BIN banks from
     retail gzip into Standard LZ4 Frame (32 KiB independent LZ4-HC blocks,
     magic 0x184D2204) for ~25x-40x faster zero-copy decompression on PS2 R5900.
  3. Regenerate include/source/{datatbl_offsets,datatbl_files,strtbl_files}.inc
     deterministically from config/retail_tables.json.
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


def mux_dual_audio_ccs(en_dec: bytes, jp_dec: bytes) -> bytes:
    """
    Merge Quarantine EN CCS (voice=1) + Infection/Mutation JP CCS (legacy PCM -> voice=0)
    into a single native Quarantine dual-audio CCS matching STR3E.BIN / STR4E.BIN layout.
    """
    ep = parse_stream_ccs(en_dec, legacy_pcm=False)
    jp = parse_stream_ccs(jp_dec, legacy_pcm=True)

    # Map JP 0x2201 frame PCM chunks by frame number
    jp_frame_pcms: Dict[int, List[bytes]] = {}
    for fnum, _fhdr, clist in jp["frames"]:
        pcms = [upgrade_legacy_pcm_frame(ch) for t, ch in clist if t == 0x2201]
        if pcms:
            jp_frame_pcms[fnum] = pcms

    # If JP has no PCM at all, EN needs no muxing
    if not jp["setup_pcms"] and not jp_frame_pcms:
        return en_dec

    parts: List[bytes] = [ep["hdr"], ep["idx"], ep["setup_mk"]]
    # Setup PCM: EN (voice=1) followed by JP (voice=0), matching native STR3E/STR4E
    for _v, ch in ep["setup_pcms"]:
        parts.append(ch)
    for _v, ch in jp["setup_pcms"]:
        parts.append(upgrade_legacy_pcm_setup(ch))
    parts.append(ep["setup_rest"])
    parts.append(ep["frame_mk"])

    # Frame section: emit each EN frame's 0x2201(voice=1), then JP's 0x2201(voice=0), then non-PCM chunks
    used_jp_frames = set()
    for fnum, fhdr, clist in ep["frames"]:
        parts.append(fhdr)
        en_pcms = [ch for t, ch in clist if t == 0x2201]
        non_pcms = [ch for t, ch in clist if t != 0x2201]
        for ch in en_pcms:
            parts.append(ch)
        if fnum in jp_frame_pcms:
            for ch in jp_frame_pcms[fnum]:
                parts.append(ch)
            used_jp_frames.add(fnum)
        for ch in non_pcms:
            parts.append(ch)

    assert len(used_jp_frames) == len(jp_frame_pcms), (
        f"Dropped JP PCM frames: {set(jp_frame_pcms) - used_jp_frames}"
    )

    muxed = b"".join(parts)

    # Sanity-verify the muxed CCS re-parses cleanly with BOTH voice=1 and voice=0
    vp = parse_stream_ccs(muxed, legacy_pcm=False)
    v_setup = [v for v, _ in vp["setup_pcms"]]
    if ep["setup_pcms"] and jp["setup_pcms"]:
        assert 1 in v_setup and 0 in v_setup, f"Expected voices 1 & 0 in setup, got {v_setup}"
    return muxed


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

    # Write include/source/datatbl_offsets.inc
    ofs_lines = ["// DATA.BIN category offsets (LZ4-HC 32 KiB repacked)\n"]
    for i in range(0, len(new_cat_offsets), 10):
        chunk = ", ".join(f"0x{x:08X}" for x in new_cat_offsets[i : i + 10])
        ofs_lines.append(chunk + ",\n")
    write_if_changed(table_dir / "datatbl_offsets.inc", "".join(ofs_lines))

    # Write include/source/datatbl_files.inc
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
# Repack all 6 STREAM/*.BIN banks (mux Vol 1/2 dual-audio + LZ4-HC all 6)
# ---------------------------------------------------------------------------

BANK_INFO = {
    0: ("STRCMNE.BIN", "quarantine", "STREAM/STRCMNE.BIN"),
    1: ("STR1E.BIN", "quarantine", "STREAM/STR1E.BIN"),
    2: ("STR2E.BIN", "quarantine", "STREAM/STR2E.BIN"),
    3: ("STR3E.BIN", "outbreak", "STREAM/STR3E.BIN"),
    4: ("STR4E.BIN", "quarantine", "STREAM/STR4E.BIN"),
    5: ("STRSUBE.BIN", "quarantine", "STREAM/STRSUBE.BIN"),
}

STR7000_CHILDREN = {"str7000TblPre", "str7000TblTown", "str7000TblTownC", "str7000TblAfter"}


def repack_stream_bins(
    manifest: dict,
    iso_paths: Dict[str, Path],
    iso_maps: Dict[str, Dict[str, IsoExtent]],
    build_dir: Path,
    lib: ctypes.CDLL,
    workers: int,
    table_dir: Path,
) -> None:
    t0 = time.monotonic()
    sb = manifest["stream_bins"]
    en_tbl: List[str] = sb["streamTbl"]
    jp_tbl: List[str] = sb["streamTblJp"]
    all_arrays: List[dict] = sb["arrays"]
    arr_by_name: Dict[str, dict] = {a["name"]: a for a in all_arrays}

    # Build map of Vol 1 (bank 1) and Vol 2 (bank 2) EN unique substreams -> matching JP substreams
    # Key: (bank, en_abs_ofs, en_size) -> (jp_iso_key, jp_bin_path, jp_abs_ofs, jp_size, jp_gz)
    jp_match: Dict[Tuple[int, int, int], Tuple[str, str, int, int, int]] = {}
    for vol, lo, hi, jp_iso, jp_bin in [
        (1, 0, 21, "infection", "STREAM/STR1.BIN"),
        (2, 21, 50, "mutation", "STREAM/STR2.BIN"),
    ]:
        for idx in range(lo, hi):
            en_name = en_tbl[idx]
            jp_name = jp_tbl[idx]
            if en_name == jp_name:
                continue
            en_rows = arr_by_name[en_name]["rows"]
            jp_rows = arr_by_name[jp_name]["rows"]
            en_base_sec = (en_rows[0][1] + 0x7FF) // 0x800
            jp_base_sec = (jp_rows[0][1] + 0x7FF) // 0x800
            en_subs = [r for r in en_rows[1:] if r[0] and r[2] > 0]
            jp_subs = [r for r in jp_rows[1:] if r[0] and r[2] > 0]
            assert len(en_subs) == len(jp_subs), f"Sub count mismatch at {en_name} vs {jp_name}"
            for er, jr in zip(en_subs, jp_subs):
                if (er[4] & 64) == 0:
                    continue  # Static environment/model CCS — no PCM audio
                en_abs = (en_base_sec + (er[1] + 0x7FF) // 0x800) * SECTOR
                jp_abs = (jp_base_sec + (jr[1] + 0x7FF) // 0x800) * SECTOR
                jp_match[(vol, en_abs, er[2])] = (jp_iso, jp_bin, jp_abs, jr[2], jr[5])

    # Collect all non-jpV1/jpV2 arrays in their original declaration order
    kept_arrays = [a for a in all_arrays if not a["name"].startswith(("jpV1_", "jpV2_"))]

    # Determine the bank_type and base_ofs for every kept array
    str7000_base_sec = (arr_by_name["str_str7000E_319C40"]["rows"][0][1] + 0x7FF) // 0x800

    # Gather unique substreams per bank in deterministic order of original absolute offset
    # Key: (bank, orig_abs_ofs, orig_size) -> (orig_gz, is_mux_target)
    bank_unique: Dict[int, Dict[Tuple[int, int], Tuple[int, bool]]] = {b: {} for b in BANK_INFO}
    row_ref: Dict[Tuple[str, int], Tuple[int, int, int]] = {}  # (arr_name, row_idx) -> (bank, orig_abs, orig_sz)

    for arr in kept_arrays:
        aname = arr["name"]
        rows = arr["rows"]
        if aname in STR7000_CHILDREN:
            bank = 0
            base_sec = str7000_base_sec
            start_i = 0
        else:
            bank = rows[0][3]
            if bank not in BANK_INFO:
                continue  # dummy (-1)
            base_sec = (rows[0][1] + 0x7FF) // 0x800
            start_i = 1

        for ri in range(start_i, len(rows)):
            r = rows[ri]
            if not r[0] or r[2] <= 0:
                continue
            abs_ofs = (base_sec + (r[1] + 0x7FF) // 0x800) * SECTOR
            key2 = (abs_ofs, r[2])
            row_ref[(aname, ri)] = (bank, abs_ofs, r[2])
            if key2 not in bank_unique[bank]:
                bank_unique[bank][key2] = (r[5], (bank, abs_ofs, r[2]) in jp_match)

    print(f"[2/2] Repacking all 6 STREAM/*.BIN banks (dual-audio mux Vol 1/2 + LZ4-HC 32 KiB)...")
    out_stream_dir = build_dir / "STREAM"
    out_stream_dir.mkdir(parents=True, exist_ok=True)

    # Map (bank, orig_abs_ofs, orig_size) -> (new_abs_ofs, new_comp_size, new_uncomp_size)
    new_loc: Dict[Tuple[int, int, int], Tuple[int, int, int]] = {}
    total_old_bytes = (
        iso_maps["infection"]["STREAM/STR1.BIN"].size
        + iso_maps["mutation"]["STREAM/STR2.BIN"].size
    )
    total_new_bytes = 0

    for bank in (0, 1, 2, 3, 4, 5):
        bt0 = time.monotonic()
        out_name, src_iso_k, src_bin_p = BANK_INFO[bank]
        src_iso = iso_paths[src_iso_k]
        src_ext = iso_maps[src_iso_k][src_bin_p]
        total_old_bytes += src_ext.size

        items = sorted(bank_unique[bank].items(), key=lambda kv: kv[0][0])
        out_path = out_stream_dir / out_name
        cur_ofs = 0
        mux_cnt = 0

        # Process in bounded batches so RAM stays modest (each streaming CCS can be ~50-80 MiB uncompressed)
        batch_size = max(2, min(workers, 6))
        with out_path.open("wb") as out_f, src_iso.open("rb") as en_f:
            jp_f_cache: Dict[str, object] = {}
            try:
                def handle_sub(job):
                    abs_ofs, orig_sz, orig_gz, en_raw, jp_raw, jp_gz = job
                    if orig_gz > 0 and en_raw[:2] == b"\x1f\x8b":
                        en_dec = gzip.decompress(en_raw)
                        if jp_raw is not None:
                            jp_dec = gzip.decompress(jp_raw) if (jp_gz > 0 and jp_raw[:2] == b"\x1f\x8b") else jp_raw
                            final_dec = mux_dual_audio_ccs(en_dec, jp_dec)
                        else:
                            final_dec = en_dec
                        comp = lz4_compress_and_verify(lib, final_dec, max_chain=64)
                        return abs_ofs, orig_sz, comp, len(final_dec)
                    return abs_ofs, orig_sz, en_raw, orig_gz

                for bi in range(0, len(items), batch_size):
                    batch = items[bi : bi + batch_size]
                    jobs = []
                    for (abs_ofs, orig_sz), (orig_gz, is_mux) in batch:
                        en_f.seek(src_ext.lba * SECTOR + abs_ofs)
                        en_raw = en_f.read(orig_sz)
                        jp_raw = None
                        jp_gz = 0
                        if is_mux:
                            mux_cnt += 1
                            jp_iso_k, jp_bin_p, jp_abs, jp_sz, jp_gz = jp_match[(bank, abs_ofs, orig_sz)]
                            if jp_iso_k not in jp_f_cache:
                                jp_f_cache[jp_iso_k] = iso_paths[jp_iso_k].open("rb")
                            jf = jp_f_cache[jp_iso_k]
                            jext = iso_maps[jp_iso_k][jp_bin_p]
                            jf.seek(jext.lba * SECTOR + jp_abs)
                            jp_raw = jf.read(jp_sz)
                        jobs.append((abs_ofs, orig_sz, orig_gz, en_raw, jp_raw, jp_gz))

                    with ThreadPoolExecutor(max_workers=len(jobs)) as ex:
                        for abs_ofs, orig_sz, comp, dec_len in ex.map(handle_sub, jobs):
                            cur_ofs = align_sector(cur_ofs)
                            if out_f.tell() < cur_ofs:
                                out_f.write(b"\x00" * (cur_ofs - out_f.tell()))
                            new_loc[(bank, abs_ofs, orig_sz)] = (cur_ofs, len(comp), dec_len)
                            out_f.write(comp)
                            cur_ofs += len(comp)
                            padded = align_sector(cur_ofs)
                            if padded > cur_ofs:
                                out_f.write(b"\x00" * (padded - cur_ofs))
                                cur_ofs = padded
            finally:
                for fh in jp_f_cache.values():
                    fh.close()

        new_sz = out_path.stat().st_size
        total_new_bytes += new_sz
        extra_note = ""
        if bank == 1:
            old_pair = src_ext.size + iso_maps["infection"]["STREAM/STR1.BIN"].size
            extra_note = f" (merged STR1+STR1E was {old_pair/1048576:.1f} MiB, saved {(old_pair-new_sz)/1048576:+.1f} MiB, muxed {mux_cnt} dual-audio streams)"
        elif bank == 2:
            old_pair = src_ext.size + iso_maps["mutation"]["STREAM/STR2.BIN"].size
            extra_note = f" (merged STR2+STR2E was {old_pair/1048576:.1f} MiB, saved {(old_pair-new_sz)/1048576:+.1f} MiB, muxed {mux_cnt} dual-audio streams)"
        else:
            extra_note = f" (was {src_ext.size/1048576:.1f} MiB gzip, delta {(new_sz-src_ext.size)/1048576:+.1f} MiB)"
        print(f"  STREAM/{out_name:11s}: {len(items):3d} subs -> {new_sz/1048576:6.1f} MiB{extra_note} [{time.monotonic()-bt0:.1f}s]")

    # Recompute exact header bin_ofs & relative sub_ofs for every kept array
    # Group str_str7000E_319C40 with its 4 STR7000_CHILDREN tables
    str7000_min_ofs = min(
        new_loc[row_ref[(an, ri)]][0]
        for an in ({"str_str7000E_319C40"} | STR7000_CHILDREN)
        for ri in range(len(arr_by_name[an]["rows"]))
        if (an, ri) in row_ref
    )

    out_lines: List[str] = [
        "// Unified 4-volume STREAM/*.BIN offset tables (dual-audio Vol 1-4, LZ4-HC 32 KiB)\n",
        sb["str7000Out_src"],
        "\n\n",
    ]

    for arr in kept_arrays:
        aname = arr["name"]
        rows = arr["rows"]
        qual = "static " if arr["static"] else ""
        new_rows: List[Tuple[Optional[str], int, int, int, int, int]] = []

        if aname in STR7000_CHILDREN:
            bin_base = str7000_min_ofs
            for ri, r in enumerate(rows):
                if (aname, ri) in row_ref:
                    n_abs, n_sz, n_gz = new_loc[row_ref[(aname, ri)]]
                    new_rows.append((r[0], n_abs - bin_base, n_sz, r[3], r[4], n_gz))
                else:
                    new_rows.append(tuple(r))
        else:
            bank = rows[0][3]
            if bank not in BANK_INFO:
                new_rows = [tuple(r) for r in rows]
            else:
                if aname == "str_str7000E_319C40":
                    bin_base = str7000_min_ofs
                else:
                    sub_offsets = [new_loc[row_ref[(aname, ri)]][0] for ri in range(1, len(rows)) if (aname, ri) in row_ref]
                    bin_base = min(sub_offsets) if sub_offsets else 0
                hdr = rows[0]
                new_rows.append((hdr[0], bin_base, hdr[2], hdr[3], hdr[4], hdr[5]))
                for ri in range(1, len(rows)):
                    r = rows[ri]
                    if (aname, ri) in row_ref:
                        n_abs, n_sz, n_gz = new_loc[row_ref[(aname, ri)]]
                        new_rows.append((r[0], n_abs - bin_base, n_sz, r[3], r[4], n_gz))
                    else:
                        new_rows.append(tuple(r))

        out_lines.append(f"{qual}STREAMDATA {aname}[{len(new_rows)}] = {{\n")
        for r in new_rows:
            name_tok = f'"{r[0]}"' if r[0] is not None else "0"
            out_lines.append(f"    {{ {name_tok}, 0x{r[1]:x}, {r[2]}, {r[3]}, {r[4]}, {r[5]} }},\n")
        out_lines.append("};\n\n")

    write_if_changed(table_dir / "strtbl_files.inc", "".join(out_lines))
    print(
        f"  ALL 6 STREAM/*.BIN TOTAL: {total_new_bytes/1048576:.1f} MiB "
        f"(was {total_old_bytes/1048576:.1f} MiB across 8 files, net {(total_new_bytes-total_old_bytes)/1048576:+.1f} MiB) in {time.monotonic()-t0:.1f}s"
    )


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
    table_dir = root_dir / "include/source"
    table_dir.mkdir(parents=True, exist_ok=True)
    repack_data_bin(manifest, iso_paths["quarantine"], iso_maps["quarantine"], build_dir, lib, args.workers, table_dir)
    repack_stream_bins(manifest, iso_paths, iso_maps, build_dir, lib, args.workers, table_dir)
    print("Asset repacking complete! Now run `ninja` and `ninja iso`.")
    return 0


if __name__ == "__main__":
    sys.exit(main())
