#!/usr/bin/env python3
"""Pack the base set's DATA.BIN and rebuild US Vol. 1 and 2 streams for Japanese audio."""
from __future__ import annotations

import argparse
import ctypes
import gzip
import json
import os
import shutil
import struct
import subprocess
import sys
import time
from concurrent.futures import ThreadPoolExecutor
from contextlib import ExitStack
from pathlib import Path

if __package__:
    from .build_iso import SECTOR_SIZE, IsoExtent, retail_files
    from .discs import GAMES, PROGRAMS, STREAMS, configured, stream_banks
else:
    from build_iso import SECTOR_SIZE, IsoExtent, retail_files
    from discs import GAMES, PROGRAMS, STREAMS, configured, stream_banks

ROOT = Path(__file__).resolve().parent.parent


def align_sector(size: int) -> int:
    return (size + SECTOR_SIZE - 1) & -SECTOR_SIZE


def write_blob(output, data: bytes) -> None:
    output.write(data)
    output.write(bytes(align_sector(len(data)) - len(data)))


def write_if_changed(path: Path, content: str) -> None:
    if path.is_file() and path.read_text(encoding="utf-8") == content:
        return
    path.write_text(content, encoding="utf-8")


def load_lz4_lib(build_dir: Path) -> ctypes.CDLL:
    src = ROOT / "tools/lz4_hc.c"
    ext = ".dll" if sys.platform == "win32" else ".so"
    out = build_dir / "tools" / f"lz4_hc{ext}"
    out.parent.mkdir(parents=True, exist_ok=True)

    if not out.is_file() or src.stat().st_mtime_ns > out.stat().st_mtime_ns:
        cc = shutil.which("clang") or shutil.which("gcc")
        if not cc:
            raise RuntimeError("Need clang or gcc on PATH to build tools/lz4_hc.c")
        cmd = [cc, "-O3", "-shared"]
        if sys.platform != "win32":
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

    ver_buf = ctypes.create_string_buffer(n_raw)
    n_dec = lib.lz4_frame_decompress(comp, n_comp, ver_buf, n_raw)
    if n_dec != n_raw or ver_buf.raw != raw:
        raise RuntimeError(f"LZ4 round-trip mismatch! got {n_dec}, expected {n_raw}")
    return comp


def parse_stream_ccs(dec: bytes, legacy_pcm: bool = False) -> dict:
    """Vol. 1 and 2 use a 12-byte 0x2201 header. Later volumes add a voice selector and widen dataNum."""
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
            voice, dnum, dsz = struct.unpack_from("<7xBII", chunk, 8)
            assert wc == 4 + dnum * dsz, f"0x2200 size mismatch: wc={wc}, 4+{dnum}*{dsz}"
            setup_pcms.append((voice, chunk))
            pos += 8 + wc * 4
        else:
            break

    setup_rest_start = pos

    # Find the stream marker immediately preceding the first frame.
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
                    dnum, dsz = struct.unpack_from("<4xHxxI", chunk, 8)
                    assert wc == 3 + dnum * dsz
                else:
                    dnum, dsz = struct.unpack_from("<8xII", chunk, 8)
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
    buf = bytearray(chunk)
    buf[15] = 0  # CCSTRM_PCM::voice for Japanese audio
    return bytes(buf)


def upgrade_legacy_pcm_frame(chunk: bytes) -> bytes:
    """Convert legacy PCM frames to Quarantine format with voice 0."""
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
    """Keep Quarantine animation and replace the PCM chunks with one Japanese voice track."""
    ep = parse_stream_ccs(en_dec)
    jp = parse_stream_ccs(jp_dec, legacy_pcm=True)

    jp_frame_pcms: dict[int, list[bytes]] = {}
    for fnum, _fhdr, clist in jp["frames"]:
        pcms = [upgrade_legacy_pcm_frame(ch) for t, ch in clist if t == 0x2201]
        if pcms:
            jp_frame_pcms[fnum] = pcms

    parts: list[bytes] = [ep["hdr"], ep["idx"], ep["setup_mk"]]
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
    vp = parse_stream_ccs(out)
    assert all(v == 0 for v, _ in vp["setup_pcms"]), "English setup PCM left in a Japanese stream"
    for _f, _h, clist in vp["frames"]:
        for t, ch in clist:
            if t == 0x2201:
                assert ch[12] == 0, "English frame PCM left in a Japanese stream"
    return out


def repack_data_bin(manifest: dict, data_ext: IsoExtent, build_dir: Path, lib: ctypes.CDLL, workers: int, table_dir: Path) -> None:
    t0 = time.monotonic()
    db = manifest["data_bin"]
    categories = db["categories"]
    count = sum(1 for cat in categories for row in cat["rows"] if row[0])
    print(f"[1/2] Repacking DATA/DATA.BIN ({count} entries -> LZ4-HC 32 KiB) using {workers} threads...")

    def read_rows(source, base, rows):
        for name, offset, size, unpacked in rows:
            if not name:
                yield "", b"", 0
                continue
            yield name, data_ext.read_from(source, base + offset, size), unpacked

    def compress(row):
        name, data, unpacked = row
        if unpacked > 0 and data.startswith(b"\x1f\x8b"):
            raw = gzip.decompress(data)
            return name, lz4_compress_and_verify(lib, raw), len(raw) or unpacked
        return row

    out_bin = build_dir / "DATA/DATA.BIN"
    out_bin.parent.mkdir(parents=True, exist_ok=True)
    new_cat_offsets = []
    files = ["// DATA.BIN files per category: name, offset, packed (LZ4-HC) and unpacked size\n\n"]

    # Read sequentially and compress one category at a time. map keeps catalog order.
    with data_ext.iso_path.open("rb") as source, out_bin.open("wb") as out, ThreadPoolExecutor(max_workers=workers) as pool:
        for index, category in enumerate(categories):
            base = out.tell()
            new_cat_offsets.append(base)
            rows = category["rows"]
            files.append(f"FILEDATA {category['name']}[{len(rows)}] = {{\n")
            entries = read_rows(source, db["category_offsets"][index], rows)
            for name, blob, unpacked in pool.map(compress, entries):
                offset = out.tell() - base if name else 0
                files.append(f'    {{ "{name}", 0x{offset:X}, {len(blob)}, {unpacked} }},\n')
                write_blob(out, blob)
            files.append("};\n\n")
    new_cat_offsets.append(0)  # Category 19 loads standalone files.

    ofs_lines = ["// DATA.BIN category offsets (LZ4-HC 32 KiB repacked)\n"]
    for i in range(0, len(new_cat_offsets), 10):
        chunk = ", ".join(f"0x{x:08X}" for x in new_cat_offsets[i : i + 10])
        ofs_lines.append(chunk + ",\n")
    write_if_changed(table_dir / "datatbl_offsets.inc", "".join(ofs_lines))

    write_if_changed(table_dir / "datatbl_files.inc", "".join(files))

    size = out_bin.stat().st_size
    print(f"  Wrote {out_bin} ({size / 1048576:.2f} MiB, delta {(size - data_ext.size) / 1048576:+.2f} MiB) in {time.monotonic() - t0:.1f}s")


# File offsets of streamTblE (streamTbl in Japan) in each executable.
STREAM_TABLES = {
    "pal": (0x108E80, 0x1132C0, 0x11B490, 0x122F10),
    "kr": (0x204F40, 0x20E540, 0x216450, 0x21E1E0),
    "jp": (None, None, None, 0x241710),
}
STR7000_CHILDREN = ("str7000TblPreE", "str7000TblTownE", "str7000TblTownCE", "str7000TblAfterE")


def regional_tables(region, iso_maps, manifest):
    programs = [iso_maps[game][row["path"]].read() for game, row in zip(GAMES, PROGRAMS[region], strict=True)]
    executable = programs[-1]
    position = executable.index(b"FRAMEBUF.CCS" + bytes(20))
    base = 0
    entry = struct.Struct("<32sIII")
    data = manifest["data_bin"]
    for index, category in enumerate(data["categories"]):
        data["category_offsets"][index] = base
        files = {}
        while True:
            filename, offset, size, unpacked = entry.unpack_from(executable, position)
            position += entry.size
            name = filename.partition(b"\0")[0].decode("ascii")
            if not name:
                break
            files[name] = [name, offset, size, unpacked]
        position = (position + 15) & -16
        base += max(align_sector(row[1] + row[2]) for row in files.values())
        # Alternate PAL assets are stored in LANG.BIN. Japan has 40 fewer wallpapers.
        rows = category["rows"]
        if region == "jp" and category["name"] == "desktopCCSTbl":
            rows = [row for row in rows if not ("XDDWAL56.CCS" <= row[0] <= "XDDWAL95.CCS")]
        category["rows"] = [files[row[0]] for row in rows[:-1]] + [rows[-1]]
    if base != iso_maps["quarantine"]["DATA/DATA.BIN"].size:
        raise ValueError("DATA.BIN does not match the regional file catalog")

    streams = manifest["stream_bins"]
    arrays = {array["name"]: array for array in streams["arrays"]}
    entry = struct.Struct("<IIIhhI")
    load_bias = 0xFFF00

    def read_stream(name, position):
        rows = []
        for _ in arrays[name]["rows"]:
            pointer, offset, size, kind, flags, gzip_size = entry.unpack_from(executable, position)
            position += entry.size
            start = pointer - load_bias
            label = executable[start:executable.index(0, start)].decode("ascii") if pointer else None
            rows.append([label, offset, size, kind, flags, gzip_size])
        if not rows[0][0] or rows[-1][0]:
            raise ValueError(f"Invalid {region} stream table {name}")
        arrays[name]["rows"] = rows
        return (position + 15) & -16

    for index, name in enumerate(streams["streamTblE"]):
        bank = arrays[name]["rows"][0][3]
        if region == "kr" and (name.startswith("strTitle") or index in (2, 23, 52, 77)):
            bank = 6
        volume, _ = STREAMS[region][bank]
        executable = programs[volume - 1]
        position = STREAM_TABLES[region][volume - 1] + index * 4
        pointer, = struct.unpack_from("<I", executable, position)
        position = read_stream(name, pointer - load_bias)
        if name == "str7000TblE":
            for child in STR7000_CHILDREN:
                position = read_stream(child, position)


# Slots 6 and 7 combine English animation with Japanese audio.
JAPANESE_BANKS = {
    6: (1, range(0, 21), "infection", "STREAM/STR1.BIN"),
    7: (2, range(21, 50), "mutation", "STREAM/STR2.BIN"),
}


def stream_rows(arr: dict) -> list[list]:
    return [row for row in arr["rows"][1:] if row[0] and row[2] > 0]


def sub_offset(arr: dict, row: list) -> int:
    return align_sector(arr["rows"][0][1]) + align_sector(row[1])


def check_retail_banks(arrs: dict[str, dict], iso_maps, banks) -> int:
    """Check gzip signatures at the catalog offsets of unchanged retail banks."""
    checked = 0
    handles = {}
    with ExitStack() as stack:
        for name, arr in arrs.items():
            if name.startswith(("jpV1_", "jpV2_")) or name in STR7000_CHILDREN:
                continue
            bank = arr["rows"][0][3]
            game, rel = banks[bank]
            ext = iso_maps[game][rel]
            if game not in handles:
                handles[game] = stack.enter_context(ext.iso_path.open("rb"))
            source = handles[game]
            for row in stream_rows(arr):
                if row[5] <= 0:
                    continue
                offset = sub_offset(arr, row)
                assert offset + row[2] <= ext.size, f"{name} row {row[0]} past the end of {rel}"
                assert ext.read_from(source, offset, 2) == b"\x1f\x8b", f"{name} row {row[0]} is not a gzip member in {rel}"
                checked += 1
    return checked


def repack_stream_bins(
    region: str,
    manifest: dict,
    iso_maps: dict[str, dict[str, IsoExtent]],
    build_dir: Path,
    workers: int,
    table_dir: Path,
) -> None:
    t0 = time.monotonic()
    sb = manifest["stream_bins"]
    en_tbl: list[str] = sb["streamTblE"]
    jp_tbl: list[str] = sb["streamTbl"]
    arrs: dict[str, dict] = {a["name"]: a for a in sb["arrays"]}

    banks = stream_banks(region)
    checked = check_retail_banks(arrs, iso_maps, banks)
    print(f"[2/2] Retail cutscene banks: {checked} sub-streams start gzip members at their catalog offsets")

    out_dir = build_dir / "STREAM"
    out_dir.mkdir(parents=True, exist_ok=True)
    jp_arrays: dict[str, list[tuple]] = {}  # Japanese table name -> rebuilt rows

    rebuild = JAPANESE_BANKS if region == "us" else {}
    for bank, (en_bank, ids, jp_iso_k, jp_rel) in rebuild.items():
        out_name = Path(jp_rel).name
        bt0 = time.monotonic()
        en_iso_k, en_rel = banks[en_bank]
        en_ext = iso_maps[en_iso_k][en_rel]
        jp_ext = iso_maps[jp_iso_k][jp_rel]

        # Several titles share a sub-stream. Copy each English extent once.
        jobs: dict[tuple[int, int], tuple[int, int] | None] = {}
        tables = []
        for idx in ids:
            en_arr, jp_name = arrs[en_tbl[idx]], jp_tbl[idx]
            if en_tbl[idx] == jp_name:
                continue
            jp_arr = arrs[jp_name]
            en_subs, jp_subs = stream_rows(en_arr), stream_rows(jp_arr)
            assert len(en_subs) == len(jp_subs), f"Sub count mismatch at {en_arr['name']} vs {jp_name}"
            for er, jr in zip(en_subs, jp_subs, strict=True):
                key = (sub_offset(en_arr, er), er[2])
                voiced = (er[4] & 64) != 0 and er[5] > 0
                jobs.setdefault(key, (sub_offset(jp_arr, jr), jr[2]) if voiced else None)
            tables.append((jp_name, en_arr))

        def build(item):
            english, japanese = item
            en_raw = en_ext.read(*english)
            if japanese is None:
                return en_raw, None
            jp_raw = jp_ext.read(*japanese)
            dec = japanese_voice_ccs(gzip.decompress(en_raw), gzip.decompress(jp_raw))
            return gzip.compress(dec, compresslevel=9, mtime=0), len(dec)

        new_loc: dict[tuple[int, int], tuple[int, int, int | None]] = {}
        items = sorted(jobs.items())
        with (out_dir / out_name).open("wb") as out, ThreadPoolExecutor(max_workers=workers) as ex:
            for (key, _jp), (blob, dec_len) in zip(items, ex.map(build, items), strict=True):
                ofs = out.tell()
                write_blob(out, blob)
                new_loc[key] = (ofs, len(blob), dec_len)

        for jp_name, en_arr in tables:
            rows = en_arr["rows"]
            base = min(new_loc[sub_offset(en_arr, row), row[2]][0] for row in stream_rows(en_arr))
            hdr = rows[0]
            new_rows = [(hdr[0], base, hdr[2], bank, hdr[4], hdr[5])]
            for r in rows[1:]:
                if r[0] and r[2] > 0:
                    ofs, size, dec_len = new_loc[(sub_offset(en_arr, r), r[2])]
                    new_rows.append((r[0], ofs - base, size, r[3], r[4], r[5] if dec_len is None else dec_len))
                else:
                    new_rows.append(tuple(r))
            jp_arrays[jp_name] = new_rows

        size = (out_dir / out_name).stat().st_size
        print(f"  STREAM/{out_name:9s}: {len(items):3d} subs -> {size / 1048576:6.1f} MiB (retail {jp_rel} {jp_ext.size / 1048576:.1f} MiB) [{time.monotonic() - bt0:.1f}s]")

    out_lines = [sb["str7000Out_src"], "\n\n"]
    for arr in sb["arrays"]:
        aname = arr["name"]
        if aname.startswith(("jpV1_", "jpV2_")):
            if aname not in jp_arrays:
                continue
            rows = jp_arrays[aname]
        else:
            rows = arr["rows"]
        qual = "static " if arr["static"] else ""
        out_lines.append(f"{qual}STREAMDATA {aname}[{len(rows)}] = {{\n")
        for r in rows:
            name_tok = f'"{r[0]}"' if r[0] is not None else "0"
            out_lines.append(f"    {{ {name_tok}, 0x{r[1]:x}, {r[2]}, {r[3]}, {r[4]}, {r[5]} }},\n")
        out_lines.append("};\n\n")

    write_if_changed(table_dir / "strtbl_files.inc", "".join(out_lines))
    print(f"  Cutscene tables built in {time.monotonic() - t0:.1f}s")


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--root", type=Path, default=ROOT)
    parser.add_argument("--build-dir", type=Path, default=ROOT / "build")
    parser.add_argument("--workers", type=int, default=min(os.cpu_count() or 4, 12))
    args = parser.parse_args()

    root_dir = args.root.resolve()
    build_dir = args.build_dir.resolve()
    manifest = json.loads((root_dir / "config/retail_tables.json").read_text(encoding="utf-8"))
    region, paths = configured(root_dir, build_dir)
    iso_maps = retail_files(root_dir, paths)
    if region != "us":
        regional_tables(region, iso_maps, manifest)
    write_if_changed(build_dir / "SYSTEM.CNF", "BOOT2 = cdrom0:\\SLUS_205.64;1\nVER = 1.00\nVMODE = NTSC\n")
    lib = load_lz4_lib(build_dir)
    table_dir = build_dir / "include/source"
    table_dir.mkdir(parents=True, exist_ok=True)
    repack_data_bin(manifest, iso_maps["quarantine"]["DATA/DATA.BIN"], build_dir, lib, args.workers, table_dir)
    repack_stream_bins(region, manifest, iso_maps, build_dir, args.workers, table_dir)
    return 0


if __name__ == "__main__":
    sys.exit(main())
