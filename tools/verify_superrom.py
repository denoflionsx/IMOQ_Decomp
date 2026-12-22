#!/usr/bin/env python3
"""Verify the IMOQ program, overlays, disc layout, asset banks and source tree."""
from __future__ import annotations

import ctypes
import gzip
import hashlib
import json
import re
import struct
import subprocess
import sys
from pathlib import Path

if __package__:
    from .build_iso import DVD9_MAX_SECTORS, SECTOR_SIZE, IsoExtent, collect_sources, parse_iso9660_files
    from .discs import PROGRAMS, STREAMS, configured
    from .repack_assets import load_lz4_lib, parse_stream_ccs
    from .setup import EE_TARGET, toolchain_exe
else:
    from build_iso import DVD9_MAX_SECTORS, SECTOR_SIZE, IsoExtent, collect_sources, parse_iso9660_files
    from discs import PROGRAMS, STREAMS, configured
    from repack_assets import load_lz4_lib, parse_stream_ccs
    from setup import EE_TARGET, toolchain_exe

ROOT = Path(__file__).resolve().parent.parent
BUILD = ROOT / "build"
ISO_PATH = BUILD / "IMOQ.iso"
LZ4_MAGIC = b"\x04\x22\x4d\x18"
MAX_STREAM_KBPS = 880  # Retail peaks near 864 KiB/s.


class CheckRunner:
    def __init__(self) -> None:
        self.region, self.discs = configured(ROOT, BUILD)
        self.passed = 0
        self.failed = 0

    def check(self, cond: bool, msg: str) -> None:
        if cond:
            self.passed += 1
            print(f"  [PASS] {msg}")
        else:
            self.failed += 1
            print(f"  [FAIL] {msg}")

    def summary(self) -> int:
        print(f"\n=== VERIFICATION SUMMARY: {self.passed} passed, {self.failed} failed ===")
        return int(self.failed != 0)


def sha256_file(path: Path) -> str:
    with path.open("rb") as source:
        return hashlib.file_digest(source, "sha256").hexdigest()


def sha256_extent(ext: IsoExtent) -> str:
    h = hashlib.sha256()
    with ext.iso_path.open("rb") as f:
        chunk = 1024 * 1024
        for offset in range(0, ext.size, chunk):
            h.update(ext.read_from(f, offset, min(chunk, ext.size - offset)))
    return h.hexdigest()


def lz4_decompress(lib: ctypes.CDLL, comp: bytes, expected_len: int) -> bytes:
    buf = ctypes.create_string_buffer(expected_len)
    n = lib.lz4_frame_decompress(comp, len(comp), buf, expected_len)
    if n != expected_len:
        raise ValueError(f"LZ4 decompress returned {n}, expected {expected_len}")
    return buf.raw


def symbols(path: Path) -> dict[str, tuple[int, str, int]]:
    nm = ROOT / toolchain_exe(EE_TARGET + "-nm")
    result = {}
    for line in subprocess.check_output([nm, "-S", path], text=True).splitlines():
        fields = line.split()
        if len(fields) in (3, 4):
            address, *size, section, name = fields
            result[name] = int(address, 16), section, int(size[0], 16) if size else 0
    return result


def verify_languages(r, raw, syms):
    def table(name, layout, image=raw, base=0x00100000 - 0x80):
        address, _, size = syms[name]
        offset = address - base
        return list(struct.iter_unpack(layout, image[offset:offset + size]))

    def string(address):
        offset = address - 0x100000 + 0x80
        return raw[offset:raw.index(0, offset)]

    folder = BUILD / "languages"
    sets = json.loads((folder / "discs.json").read_text(encoding="utf-8"))
    regions = ("us", "pal", "pal", "pal", "pal", "pal", "jp", "kr")
    expected = {index for index, region in enumerate(regions) if region in sets}
    languages = table("_ZN4imoqL10sLanguagesE", "<4I")
    ids = [row[0] for row in languages]
    labels = [string(row[1]) for row in languages]
    r.check(len(ids) == len(expected) and set(ids) == expected and regions[ids[0]] == r.region,
            f"Language menu matches the selected disc sets (IDs {ids})")
    valid = all((len(string(keys)) if keys else 0) == (pages - 1) * 180 for _, _, keys, pages in languages)
    r.check(valid and all(labels) and len(set(labels)) == len(ids), "Each language has a distinct label and complete keyboard pages")

    overlay = (BUILD / "DATA/GCMN.PRG").read_bytes()
    address = struct.unpack_from("<I", overlay, 8)[0]
    pages = table("gCreditPages", "<3I")
    scroll = table("gClosingCredits", "<2I", overlay, address)
    valid = len(pages) == len(scroll) == len(regions)
    for language, (early, final) in enumerate(zip(pages, scroll)):
        if language in expected:
            valid &= all(0x100000 <= pointer < 0x100000 + len(raw) - 0x80 for pointer in early)
            valid &= all(address + 0x40 <= pointer < address + len(overlay) for pointer in final)
        else:
            valid &= not any(early + final)
    r.check(valid, "All four credit sequences are linked for each selected language")

    config = (folder / "languages.inc").read_text(encoding="utf-8")
    constants = {name: int(value) for name, value in re.findall(r"constexpr int (\w+) = (\d+);", config)}
    size = constants["kBankSize"]
    text = constants["kTextBytes"]
    count = constants["kGlyphCount"]
    start = syms["gText"][0]
    offset = start - 0x00100000 + 0x80
    path = BUILD / "DATA/LANG.BIN"
    with path.open("rb") as source:
        banks = [source.read(size) for _ in ids]
        keyboard = source.read(constants["kKeyboardSectors"] * SECTOR_SIZE)
    r.check(path.stat().st_size == constants["kLanguageBytes"] and len(ids) * size == constants["kKeyboardSector"] * SECTOR_SIZE
            and start % 64 == 0 and banks[0] == raw[offset:offset + size], "Boot text and fonts match the first language bank")

    extents = []
    valid = len(keyboard) == (count * 166 + SECTOR_SIZE - 1) // SECTOR_SIZE * SECTOR_SIZE
    for name, length, *versions in table("_ZN4imoqL8sArtworkE", "<18I"):
        if name and length:
            extents.extend((offset, length) for offset in set(versions[:2 * len(ids):2]))
    races = set()
    if "pal" in sets:
        with path.open("rb") as source:
            for name, index, offset, length in table("_ZN4imoqL6sFilesE", "<4I"):
                if not name:
                    continue
                filename = string(name)
                source.seek(offset * SECTOR_SIZE + 8)
                header = source.read(36).rstrip(b"\0")
                valid &= header == b"CCSF" + filename[:-4].lower()
                races.add((ids[index], filename))
                extents.append((offset, (length + SECTOR_SIZE - 1) // SECTOR_SIZE))
    r.check(races == {(lang, file) for lang in expected & {2, 3, 4, 5} for file in (b"XP_TEXT.CCS", b"XP_CUP.CCS")},
            "Localized race countdowns and results match the selected languages")
    sector = constants["kKeyboardSector"] + constants["kKeyboardSectors"]
    for offset, length in sorted(extents):
        valid &= offset == sector
        sector += length
    r.check(valid and sector * SECTOR_SIZE == path.stat().st_size, "Keyboard and localized artwork cover the rest of LANG.BIN")

    events = table("eventAreaInfo", "<4xIII68x")
    for part, letter in enumerate("abc"):
        words = [word for volume in range(1, 5) for word, in table(f"word_{letter}{volume}", "<I44x")]
        valid = all(start <= word < start + text for word in words) and all(not row[part] or row[part] in words for row in events)
        for bank in banks:
            names = {bank[word - start:bank.index(0, word - start, text)] for word in words}
            valid &= len(names) == len(words) and b"" not in names
        r.check(valid, f"All languages resolve the {len(words)} gate keywords in part {letter.upper()} and their event destinations")

    for language, bank in zip(ids, banks, strict=True):
        positions = struct.unpack_from(f"<{count}I", bank, text)
        codes = re.findall(rb"[\x81\x83-\x9f][\x28-\xff]", bank[:text] + b"\0".join(labels))
        used = {(high - 0x84) * 216 + low - 0x28 for high, low in codes if high >= 0x84}
        valid = all(slot < count and positions[slot] for slot in used)
        for slot, position in enumerate(positions):
            if not position:
                continue
            mask = int.from_bytes(bank[text + position:text + position + 21], "little")
            pixels = iter(bank[text + position + 21:text + position + 21 + 164])
            glyph = bytes(next(pixels) if mask & (1 << byte) else 0 for byte in range(164))
            valid &= glyph == keyboard[slot * 166 + 2:(slot + 1) * 166]
        r.check(valid, f"Script and menu glyphs are resident and match the keyboard font for language {language}")


def verify_elf_and_overlays(r: CheckRunner) -> None:
    print("\n[1/5] Verifying PS2 Boot ELF & Overlays...")
    boot_elf = BUILD / "SLUS_205.64"
    full_elf = BUILD / "IMOQ_full.elf"
    r.check(boot_elf.is_file(), f"Boot ELF exists: {boot_elf.name}")
    r.check(full_elf.is_file(), f"Full ELF exists: {full_elf.name}")

    raw = boot_elf.read_bytes()
    r.check(len(raw) >= 52 and raw[:6] == b"\x7fELF\x01\x01", "ELF32 little-endian header valid")
    e_type, e_machine, _ver, e_entry, e_phoff, _shoff, _flags, _ehsz, e_phentsize, e_phnum = struct.unpack_from(
        "<HHIIIIIHHH", raw, 16
    )
    r.check(e_type == 2 and e_machine == 8, f"ET_EXEC MIPS ELF (type={e_type}, machine={e_machine})")
    r.check(e_entry == 0x00100008, f"Entry point is 0x{e_entry:08X} (expected 0x00100008)")

    loads = []
    for i in range(e_phnum):
        p_type, p_off, p_vaddr, _paddr, p_filesz, p_memsz, p_flags, p_align = struct.unpack_from(
            "<IIIIIIII", raw, e_phoff + i * e_phentsize
        )
        if p_type == 1:
            loads.append((p_off, p_vaddr, p_filesz, p_memsz, p_flags, p_align))
    r.check(len(loads) == 1, f"Single PT_LOAD segment (count={len(loads)})")
    if loads:
        p_off, p_vaddr, p_filesz, p_memsz, p_flags, p_align = loads[0]
        r.check(
            p_vaddr == 0x00100000 and p_off == 0x80 and p_align == 0x80 and (p_flags & 2) != 0
            and 0 < p_filesz <= p_memsz and p_off + p_filesz <= len(raw),
            f"PT_LOAD vaddr=0x{p_vaddr:08X} off=0x{p_off:X} filesz=0x{p_filesz:X} memsz=0x{p_memsz:X} flags=0x{p_flags:X}",
        )

    syms = symbols(full_elf)
    verify_languages(r, raw, syms)
    end_addr = syms.get("_end", (0, ""))[0]
    free_mib = (0x02000000 - end_addr) / (1024 * 1024)
    r.check(0 < end_addr < 0x00800000, f"Static _end=0x{end_addr:08X} ({free_mib:.2f} MiB left before stack and heap reservations)")

    mother = symbols(BUILD / "obj/src/source/mother.cpp.o")
    vol_sec = mother.get("volumeNum", (0, "?"))[1]
    r.check("volumeNum" in syms and vol_sec in ("D", "G", "B", "S"), f"volumeNum is writable (mother.cpp.o sec='{vol_sec}')")

    for req_sym in [
        "ccInitDL_dsmS",
        "ccInitDL_dsmE",
        "mc03m_DrawModel0",
        "mc_DrawShadow1",
        "streamTblE",
        "_ZN8ccUngzip14DecodeLz4FrameEv",
        "charTblVol",
        "evMsgTblM1",
        "evMsgTblM2",
        "evMsgTblM3",
        "evMsgTblM4",
        "evVoiceDataVol1M",
        "evVoiceDataVol2M",
        "evVoiceDataVol3M",
        "evVoiceDataVol4M",
        "evStrMsgTbl",
    ]:
        r.check(req_sym in syms, f"Symbol present: {req_sym}")

    if "ccInitDL_dsmS" in syms and "ccInitDL_dsmE" in syms:
        vu_start = syms["ccInitDL_dsmS"][0]
        vu_end = syms["ccInitDL_dsmE"][0]
        vu_len = vu_end - vu_start
        built_vu = raw[0x80 + (vu_start - 0x00100000) : 0x80 + (vu_end - 0x00100000)]
        q_files = parse_iso9660_files(ROOT / r.discs[-1])
        q_elf = q_files[PROGRAMS[r.region][-1]["path"]].read()
        r.check(len(built_vu) == vu_len == 15120 and built_vu in q_elf, f"VU1 microcode bit-exact match vs retail ({vu_len} bytes)")

    ovl_addr = None
    for idx, name in enumerate(["GCMN.PRG", "DEMO.PRG", "DESKTOP.PRG", "TOPPAGE.PRG"], 1):
        p = BUILD / "DATA" / name
        r.check(p.is_file(), f"Overlay exists: DATA/{name}")
        with p.open("rb") as overlay:
            hdr = overlay.read(0x40)
        ov_id, addr, sz_text, sz_data, sz_bss, init_start, init_end = struct.unpack_from("<7I", hdr, 4)
        if ovl_addr is None:
            ovl_addr = addr
        r.check(
            len(hdr) == 0x40 and hdr[:4] == b"MWo3" and ov_id == idx and addr == ovl_addr and 0x40 + sz_text + sz_data == p.stat().st_size,
            f"DATA/{name}: MWo3 valid (id={ov_id}, addr=0x{addr:08X}, text=0x{sz_text:X}, data=0x{sz_data:X}, bss=0x{sz_bss:X}, ctors={(init_end - init_start)//4})",
        )


def verify_iso_structure(r: CheckRunner) -> dict[str, IsoExtent]:
    print("\n[2/5] Verifying ISO9660 Structure & Boot/Built Files...")
    r.check(ISO_PATH.is_file(), f"Super-ROM ISO exists: {ISO_PATH.name}")
    iso_size = ISO_PATH.stat().st_size
    r.check(iso_size % SECTOR_SIZE == 0, f"ISO size is sector-aligned ({iso_size:,} bytes = {iso_size // SECTOR_SIZE:,} sectors)")
    r.check(iso_size // SECTOR_SIZE <= DVD9_MAX_SECTORS, f"Fits on PS2 DVD-9 ({iso_size / 1e9:.2f} GB / {iso_size / (1024**3):.2f} GiB <= 8.54 GB)")

    with ISO_PATH.open("rb") as f:
        f.seek(16 * SECTOR_SIZE)
        pvd = f.read(SECTOR_SIZE)
        term = f.read(SECTOR_SIZE)
        r.check(pvd[0] == 1 and pvd[1:6] == b"CD001", "PVD header valid (CD001)")
        r.check(term[0] == 255 and term[1:6] == b"CD001", "Volume Descriptor Terminator valid at LBA 17")
        vol_spaces_le = struct.unpack_from("<I", pvd, 80)[0]
        vol_spaces_be = struct.unpack_from(">I", pvd, 84)[0]
        r.check(
            vol_spaces_le == vol_spaces_be == iso_size // SECTOR_SIZE,
            f"PVD volume space size matches actual ISO ({vol_spaces_le:,} sectors)",
        )

        root_rec = pvd[156:190]
        root_lba = struct.unpack_from("<I", root_rec, 2)[0]
        root_sz = struct.unpack_from("<I", root_rec, 10)[0]
        sorted_ok = True
        boundary_ok = True
        version_ok = True

        def check_dir(lba: int, sz: int) -> None:
            nonlocal sorted_ok, boundary_ok, version_ok
            data = IsoExtent(ISO_PATH, lba, sz).read_from(f, 0, sz)
            pos = 0
            names: list[bytes] = []
            while pos < sz:
                rec_len = data[pos]
                if rec_len == 0:
                    pos = ((pos // SECTOR_SIZE) + 1) * SECTOR_SIZE
                    continue
                if (pos % SECTOR_SIZE) + rec_len > SECTOR_SIZE:
                    boundary_ok = False
                rec = data[pos : pos + rec_len]
                pos += rec_len
                ext_lba = struct.unpack_from("<I", rec, 2)[0]
                ext_sz = struct.unpack_from("<I", rec, 10)[0]
                flags = rec[25]
                fid = rec[33 : 33 + rec[32]]
                if fid in (b"\x00", b"\x01"):
                    continue
                names.append(fid)
                if flags & 0x02:
                    check_dir(ext_lba, ext_sz)
                elif not fid.endswith(b";1"):
                    version_ok = False
            if names != sorted(set(names)):
                sorted_ok = False

        check_dir(root_lba, root_sz)
        r.check(sorted_ok, "All ISO9660 directory entries are strictly ASCII-sorted (ECMA-119)")
        r.check(boundary_ok, "No directory record crosses a 2048-byte sector boundary")
        r.check(version_ok, "All file identifiers include ';1' version suffix")

    iso_files = parse_iso9660_files(ISO_PATH)
    sources = collect_sources(ROOT, BUILD)
    r.check(set(iso_files) == {src.iso_rel_path for src in sources}, f"ISO contains the {len(sources)} files in the disc manifest")
    retail_streams = [src for src in sources if src.iso_rel_path.startswith("STREAM/") and src.iso_extent]
    stream_mismatch = [src.iso_rel_path for src in retail_streams if sha256_extent(iso_files[src.iso_rel_path]) != sha256_extent(src.iso_extent)]
    r.check(
        len(retail_streams) == len(STREAMS[r.region]) and not stream_mismatch,
        f"{len(retail_streams)} retail cutscene banks are byte-identical to the retail discs (mismatch={stream_mismatch})",
    )

    syscnf = iso_files["SYSTEM.CNF"].read().decode("ascii", errors="replace")
    r.check("BOOT2 = cdrom0:\\SLUS_205.64;1" in syscnf, "SYSTEM.CNF boots cdrom0:\\SLUS_205.64;1")

    for src in sources:
        if src.disk_path:
            extent = iso_files.get(src.iso_rel_path)
            matches = extent and sha256_file(src.disk_path) == sha256_extent(extent)
            r.check(bool(matches), f"ISO {src.iso_rel_path} matches {src.disk_path.name} byte-for-byte")

    required_assets = [
        "IOPRP243.IMG", "DATA/DATA.BIN", "DATA/LANG.BIN", "DATA/SNDDATA.BIN", "DATA/ICON.BIN",
        "PSS/LOGO_B.PSS", "PSS/LOGO_C.PSS", "PSS/LOGO_H.PSS",
        "PSS/OPENING.PSS", "PSS/OPENING2.PSS", "PSS/OPENING3.PSS", "PSS/OPENING4.PSS",
        "STREAM/STRCMNE.BIN", "STREAM/STRSUBE.BIN", "STREAM/STR1E.BIN", "STREAM/STR2E.BIN",
        "STREAM/STR3E.BIN", "STREAM/STR4E.BIN", "VOICE/BGM.BIN", "VOICE/BOSSTALK.BIN",
    ]
    if r.region in ("us", "jp"):
        required_assets.append("OUTSIDE.BIN")
    if r.region != "kr":
        required_assets += ["DATA/KFED.BIN", "DATA/KFAED.BIN"]
    if r.region == "us":
        required_assets += ["STREAM/STR1.BIN", "STREAM/STR2.BIN"]
    if r.region == "kr":
        required_assets.append("STREAM/STRKR.BIN")
    if r.region != "jp":
        required_assets += ["VOICE_E/BSTALK_E.BIN", "VOICE_E/MIAE.BIN"]
    for volume in range(1, 5):
        required_assets += [f"VOICE/EVVOL{volume}.BIN", f"VOICE/EVVOL{volume}S.BIN"]
        if r.region == "jp":
            required_assets.append(f"VOICE/EVVOL{volume}P.BIN")
        else:
            required_assets += [f"VOICE_E/EVVOL{volume}_E.BIN", f"VOICE_E/EVVOL{volume}SE.BIN"]
    missing = [a for a in required_assets if a not in iso_files]
    r.check(len(missing) == 0, f"All {len(required_assets)} critical 4-volume assets present (missing={missing})")
    return iso_files


def verify_data_and_streams(r: CheckRunner, iso_files: dict[str, IsoExtent]) -> None:
    print("\n[3/5] Verifying LZ4-HC DATA.BIN & the cutscene STREAM/*.BIN banks...")
    lib = load_lz4_lib(BUILD)

    with ISO_PATH.open("rb") as f:
        dt_src = (BUILD / "include/source/datatbl_files.inc").read_text(encoding="utf-8")
        dt_ofs_src = (BUILD / "include/source/datatbl_offsets.inc").read_text(encoding="utf-8")
        cat_offsets = [int(x, 0) for x in re.findall(r"0x[0-9A-Fa-f]+", dt_ofs_src)]
        cat_blocks = re.findall(r"FILEDATA\s+(\w+)\s*\[\d+\]\s*=\s*\{(.*?)\n\};", dt_src, re.S)
        data_ext = iso_files["DATA/DATA.BIN"]
        dt_total = 0
        dt_oob = 0
        dt_bad_lz4 = 0
        key_ccs = {"TITLE1.CCS", "TITLE2.CCS", "TITLE3.CCS", "TITLE4.CCS", "STFROLL1.CCS", "STFROLL2.CCS", "STFROLL3.CCS", "ENDING.CCS"}
        key_ccs_ok = set()
        for cat_idx, (_tbl_name, body) in enumerate(cat_blocks):
            base_ofs = cat_offsets[cat_idx]
            for name, ofs_s, sz_s, u_s in re.findall(r'\{\s*"([^"]+)"\s*,\s*(0x[0-9A-Fa-f]+|\d+)\s*,\s*(\d+)\s*,\s*(\d+)\s*\}', body):
                dt_total += 1
                abs_ofs = base_ofs + int(ofs_s, 0)
                sz = int(sz_s, 0)
                uncomp = int(u_s, 0)
                if abs_ofs + sz > data_ext.size:
                    dt_oob += 1
                    continue
                if uncomp > 0:
                    hdr = data_ext.read_from(f, abs_ofs, 4)
                    if hdr != LZ4_MAGIC:
                        dt_bad_lz4 += 1
                    elif name.upper() in key_ccs:
                        dec = lz4_decompress(lib, data_ext.read_from(f, abs_ofs, sz), uncomp)
                        if struct.unpack_from("<I", dec, 0)[0] == 0xCCCC0001:
                            key_ccs_ok.add(name.upper())
        r.check(
            dt_total == (1032 if r.region == "jp" else 1072) and dt_oob == 0 and dt_bad_lz4 == 0,
            f"DATA.BIN: all {dt_total} entries across {len(cat_blocks)} categories in-bounds with valid LZ4 Frame magic (oob={dt_oob}, bad_lz4={dt_bad_lz4})",
        )
        r.check(key_ccs_ok == key_ccs, f"All 8 Vol 1-4 title/credits CCS archives LZ4-decompressed with valid 0xCCCC0001 magic ({len(key_ccs_ok)}/8)")

        st_inc = (BUILD / "include/source/strtbl_files.inc").read_text(encoding="utf-8")
        st_cpp = (ROOT / "src/source/strtbl.cpp").read_text(encoding="utf-8")
        sd_pat = re.compile(r"^(?:static\s+)?STREAMDATA\s+(\w+)\s*\[[^\]]*\]\s*=\s*\{(.*?)\n\};", re.M | re.S)
        row_pat = re.compile(
            r'\{\s*(?:"([^"]*)"|0)\s*,\s*(-?0x[0-9A-Fa-f]+|-?\d+)\s*,\s*(-?0x[0-9A-Fa-f]+|-?\d+)\s*,\s*(-?\d+)\s*,\s*(-?0x[0-9A-Fa-f]+|-?\d+)\s*,\s*(0x[0-9A-Fa-f]+|\d+)\s*\}'
        )
        arrs: dict[str, list[tuple[str, int, int, int, int, int]]] = {}
        for m in sd_pat.finditer(st_inc):
            arrs[m.group(1)] = [
                (rm.group(1) or "", *(int(value, 0) for value in rm.groups()[1:]))
                for rm in row_pat.finditer(m.group(2))
            ]

        def table_names(var: str) -> list[str]:
            m_tbl = re.search(var + r"\[\d*\]\s*=\s*\{(.*?)\};", st_cpp, re.S)
            assert m_tbl, var
            return [x.strip() for x in m_tbl.group(1).split(",") if x.strip()]

        en_tbl = table_names(r"STREAMDATA\*\s+streamTblE")
        jp_tbl = table_names(r"STREAMDATA\*\s+streamTbl") if r.region == "us" else []
        jp_names = [n for n in jp_tbl if n != "0"]
        r.check(len(en_tbl) >= 140 and all(name in arrs for name in en_tbl), f"All retail stream IDs present and all {len(en_tbl)} stream records defined")
        if r.region == "us":
            r.check(
                len(jp_tbl) == len(en_tbl) and len(jp_names) == 48 and all(name in arrs and arrs[name][0][3] in (6, 7) for name in jp_names),
                f"Japanese-voice table covers the {len(jp_names)} Vol 1/2 streams, all in banks 6-7",
            )

        fp_map = {
            0: iso_files["STREAM/STRCMNE.BIN"],
            1: iso_files["STREAM/STR1E.BIN"],
            2: iso_files["STREAM/STR2E.BIN"],
            3: iso_files["STREAM/STR3E.BIN"],
            4: iso_files["STREAM/STR4E.BIN"],
            5: iso_files["STREAM/STRSUBE.BIN"],
        }
        if r.region == "us":
            fp_map[6] = iso_files["STREAM/STR1.BIN"]
            fp_map[7] = iso_files["STREAM/STR2.BIN"]
        elif r.region == "kr":
            fp_map[6] = iso_files["STREAM/STRKR.BIN"]

        def sub_location(table: str, sub) -> tuple[IsoExtent, int]:
            hdr = arrs[table][0]
            return fp_map[hdr[3]], ((hdr[1] + 0x7FF) // 0x800 + (sub[1] + 0x7FF) // 0x800) * SECTOR_SIZE

        def read_sub(table: str, sub) -> bytes:
            ext, byte_ofs = sub_location(table, sub)
            return gzip.decompress(ext.read_from(f, byte_ofs, sub[2]))

        oob = bad_gz = 0

        def check_rows(table, rows):
            nonlocal oob, bad_gz
            checked = 0
            for row in rows:
                if not row[0] or row[2] <= 0:
                    continue
                checked += 1
                ext, offset = sub_location(table, row)
                if offset < 0 or offset + row[2] > ext.size:
                    oob += 1
                elif row[5] > 0 and ext.read_from(f, offset, 2) != b"\x1f\x8b":
                    bad_gz += 1
            return checked

        checked = 0
        for name in en_tbl + jp_names:
            rows = arrs[name]
            if not rows or rows[0][3] not in fp_map:
                oob += 1
                continue
            checked += check_rows(name, rows[1:])

        # Gate Hacking subtables share the base of str7000TblE in STRCMNE.BIN.
        assert arrs["str7000TblE"][0][3] == 0
        children = ("str7000TblPreE", "str7000TblTownE", "str7000TblTownCE", "str7000TblAfterE")
        gh_checked = sum(check_rows("str7000TblE", arrs[name]) for name in children)
        r.check(
            oob == 0 and bad_gz == 0 and checked == (370 if jp_tbl else 276) and gh_checked == 75,
            f"All {len(fp_map)} STREAM/*.BIN banks: {checked} cutscene + {gh_checked} Gate Hacking sub-streams in-bounds gzip members (oob={oob}, bad={bad_gz})",
        )

        # Voice 0 is Japanese, 1 is English. Dual-audio streams carry both.
        def voices(table: str, row_i: int) -> tuple[set, set, int]:
            parsed = parse_stream_ccs(read_sub(table, arrs[table][row_i]), legacy_pcm=r.region == "jp")
            setup_v = {v for v, _ in parsed["setup_pcms"]}
            frame_v = {0 if r.region == "jp" else ch[12] for _, _, cl in parsed["frames"] for t, ch in cl if t == 0x2201}
            return setup_v, frame_v, len(parsed["frames"])

        if r.region == "us":
            lang_checks = [(name, {1}) for name in (en_tbl[3], en_tbl[25])]
            lang_checks += [(jp_tbl[index], {0}) for index in (3, 15, 25, 37)]
            lang_checks += [(name, {0, 1}) for name in (en_tbl[54], en_tbl[78])]
        else:
            expected = {0} if r.region == "jp" else {0, 1}
            lang_checks = [(en_tbl[index], expected) for index in (2, 3, 15, 23, 25, 37, 52, 54, 77, 78)]
        for sname, want in lang_checks:
            row_i = next(i for i, sub in enumerate(arrs[sname]) if i > 0 and sub[4] & 64)
            setup_v, frame_v, frames = voices(sname, row_i)
            r.check(setup_v == want and frame_v == want, f"{sname}: voice {sorted(want)} only (setup={sorted(setup_v)}, frames={sorted(frame_v)}, {frames} frames)")

        if not jp_names:
            return

        # Check the rebuilt banks against the retail peak with a small margin.
        worst = (0.0, "")
        for name in jp_names:
            for sub in arrs[name][1:]:
                if not sub[0] or sub[2] <= 0 or not sub[4] & 64:
                    continue
                parsed = parse_stream_ccs(read_sub(name, sub))
                frames = max((fr[0] for fr in parsed["frames"] if fr[0] != 0xFFFFFFFF), default=0) + 1
                if frames >= 60:
                    rate = sub[2] / (frames / 60) / 1024
                    worst = max(worst, (rate, f"{name}/{sub[0]}"))
        r.check(worst[0] <= MAX_STREAM_KBPS, f"Japanese cutscene banks stream at retail rates (peak {worst[0]:.0f} KB/s in {worst[1]}, limit {MAX_STREAM_KBPS})")


def verify_voice_banks_and_dialogue(r: CheckRunner, iso_files: dict[str, IsoExtent]) -> None:
    print("\n[4/5] Verifying All 4 Volumes' Voice Banks, Dialogue, & Subtitles...")
    vd_pat = re.compile(r"VOICE_DATA\s+(\w+)\s*\[[^\]]*\]\s*=\s*\{(.*?)\};", re.S)
    pair_pat = re.compile(r"\{\s*(-?\d+)\s*,\s*(-?\d+)\s*\}")

    for vol in (1, 2, 3, 4):
        src = (ROOT / f"src/source/evWav{vol}.cpp").read_text(encoding="utf-8")
        arrs = {m.group(1): [(int(a), int(b)) for a, b in pair_pat.findall(m.group(2))] for m in vd_pat.finditer(src)}

        bank_map = [
            (f"evVoiceDataVol{vol}M", f"VOICE/EVVOL{vol}.BIN"),
            (f"evVoiceDataVol{vol}S", f"VOICE/EVVOL{vol}S.BIN"),
        ]
        if r.region != "jp":
            bank_map += [
                (f"evVoiceDataVol{vol}ME", f"VOICE_E/EVVOL{vol}_E.BIN"),
                (f"evVoiceDataVol{vol}SE", f"VOICE_E/EVVOL{vol}SE.BIN"),
            ]
        for ptr_tbl, iso_rel in bank_map:
            m = re.search(rf"VOICE_DATA\*\s+{ptr_tbl}\[[^\]]*\]\s*=\s*\{{(.*?)\}};", src, re.S)
            assert m, f"Missing {ptr_tbl}"
            names = [x.strip() for x in m.group(1).split(",") if x.strip() and x.strip() != "0"]
            fsize = iso_files[iso_rel].size
            bank_lines = 0
            bank_oob = 0
            for nm in names:
                for ofs, siz in arrs[nm]:
                    if ofs < 0 or siz < 0:
                        continue
                    bank_lines += 1
                    if ofs + siz > fsize:
                        bank_oob += 1
            r.check(bank_lines > 0 and bank_oob == 0, f"{ptr_tbl} -> {iso_rel}: {bank_lines} voice lines in-bounds (oob={bank_oob})")

    evmsg_src = (ROOT / "include/source/evmsg_text.inc").read_text(encoding="utf-8")
    for tbl in ["evMsgTblM1", "evMsgTblS1", "evMsgTblM2", "evMsgTblS2", "evMsgTblM3", "evMsgTblS3", "evMsgTblM4", "evMsgTblS4"]:
        m = re.search(rf"ccEvMsgData\*\s+{tbl}\[\d+\]\s*=\s*\{{(.*?)\}};", evmsg_src, re.S)
        nz = sum(1 for x in m.group(1).split(",") if x.strip() and x.strip() != "0") if m else 0
        r.check(nz >= 11, f"{tbl}: {nz} dialogue scripts populated")

    strmsg_src = (ROOT / "src/source/strmsg.cpp").read_text(encoding="utf-8")
    m = re.search(r"evStrMsgTbl\[\d*\]\s*=\s*\{(.*?)\};", strmsg_src, re.S)
    entries = [x.strip() for x in m.group(1).split(",") if x.strip()]
    for label, lo, hi in [("Vol 1", 0, 21), ("Vol 2", 21, 50), ("Vol 3", 50, 75), ("Vol 4", 75, 112)]:
        nz = sum(1 for x in entries[lo:hi] if x != "0")
        r.check(nz >= 10, f"evStrMsgTbl {label} subtitles populated ({nz} cutscenes)")


def function_local_types(text: str):
    # Only executable scopes make a type local. Nested types retain their class scope.
    ignored = r"""//[^\n]*|/\*.*?\*/|"(?:\\.|[^"\\])*"|'(?:\\.|[^'\\])*'"""
    code = re.sub(ignored, lambda m: "\n" * m[0].count("\n"), text, flags=re.S)
    tokens = re.compile(r"\b(?:struct|class|union)\s+\w+\s*(?:final\s*)?(?::[^;{}]*)?\{|\bnamespace\s*[\w:]*\s*\{|[{}]")
    scopes = []
    for token in tokens.finditer(code):
        if token[0] == "}":
            if scopes:
                scopes.pop()
            continue
        if token[0].startswith(("struct", "class", "union")) and any(scopes):
            yield code.count("\n", 0, token.start()) + 1
        scopes.append(token[0] == "{")


def verify_codebase_cleanliness(r: CheckRunner) -> None:
    print("\n[5/5] Checking game sources and headers...")
    checks = {
        "#line ": "#line directives",
        "__MWERKS__": "__MWERKS__ guards",
        "DroppedDouble": "DroppedDouble stubs",
        "#pragma ": "obsolete MWCC pragmas",
        "FAKEMATCH": "legacy FAKEMATCH comments",
    }
    matches = {pattern: [] for pattern in checks}
    local_defs = []
    for directory in ("src/source", "src/system", "include"):
        for path in sorted((ROOT / directory).rglob("*")):
            if not path.is_file():
                continue
            text = path.read_text(encoding="utf-8", errors="replace")
            relative = path.relative_to(ROOT)
            for pattern in checks:
                if pattern in text:
                    matches[pattern].append(str(relative))
            if directory != "include" and path.suffix == ".cpp":
                lines = text.splitlines()
                for number in function_local_types(text):
                    local_defs.append(f"{relative}:{number}: {lines[number - 1].strip()}")

    for pattern, label in checks.items():
        found = matches[pattern]
        r.check(not found, f"Zero {label} in game sources and headers (found {len(found)}: {found[:3]})")
    r.check(not local_defs, f"Zero function-local types in game sources (found {len(local_defs)}: {local_defs[:5]})")


def main() -> int:
    r = CheckRunner()
    verify_elf_and_overlays(r)
    iso_files = verify_iso_structure(r)
    verify_data_and_streams(r, iso_files)
    verify_voice_banks_and_dialogue(r, iso_files)
    verify_codebase_cleanliness(r)
    return r.summary()


if __name__ == "__main__":
    try:
        sys.exit(main())
    except (OSError, EOFError, ValueError, struct.error) as error:
        sys.exit(f"Verification failed: {error}")
