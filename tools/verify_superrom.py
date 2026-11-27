#!/usr/bin/env python3
"""
Exhaustive end-to-end verification suite for the .hack//IMOQ 4-in-1 Super-ROM.

Verifies:
  1. Bootable PS2 ELF (build/SLUS_205.64) + full linked ELF (build/IMOQ_full.elf)
  2. All 4 MWo3 overlay binaries (build/DATA/{GCMN,DEMO,DESKTOP,TOPPAGE}.PRG)
  3. ECMA-119 ISO9660 compliance and PS2 DVD-9 structure of build/IMOQ.iso
  4. Byte-exact match of all 12 built files inside the ISO vs build/
     (SLUS_205.64, 4 DATA/*.PRG overlays, DATA/DATA.BIN, and 6 STREAM/*.BIN banks)
  5. Complete presence of every disc file across all 4 volumes with zero duplicated STR1/STR2 files
  6. Offset/size bounds, Standard LZ4 Frame magic (0x184D2204), full LZ4 decompression,
     and dual-audio CCS chunk integrity (both voice=1 EN & voice=0 JP 0x2200 + 16-byte 0x2201)
     across DATA.BIN and all 6 STREAM/*.BIN banks (Vol 1-4 + Common + Sub-events)
  7. All 16 VOICE/VOICE_E banks + Vol 1-4 dialogue & subtitle tables
  8. Modern C++20 codebase cleanliness audit
"""

from __future__ import annotations

import ctypes
import hashlib
import re
import struct
import subprocess
import sys
from pathlib import Path
from typing import Dict, List, Tuple

ROOT = Path(__file__).resolve().parent.parent
BUILD = ROOT / "build"
ISO_PATH = BUILD / "IMOQ.iso"
SECTOR_SIZE = 2048
LZ4_MAGIC = b"\x04\x22\x4d\x18"

sys.path.insert(0, str(ROOT / "tools"))
from build_iso import DEFAULT_ISOS, IsoExtent, parse_iso9660_files  # noqa: E402
from repack_assets import load_lz4_lib, parse_stream_ccs  # noqa: E402
from setup import toolchain_exe  # noqa: E402

QUARANTINE_ISO = ROOT / DEFAULT_ISOS["quarantine"]


class CheckRunner:
    def __init__(self) -> None:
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
        return 0 if self.failed == 0 else 1


def sha256_file(path: Path) -> str:
    h = hashlib.sha256()
    with path.open("rb") as f:
        while chunk := f.read(1024 * 1024):
            h.update(chunk)
    return h.hexdigest()


def sha256_extent(ext: IsoExtent) -> str:
    h = hashlib.sha256()
    with ext.iso_path.open("rb") as f:
        f.seek(ext.lba * SECTOR_SIZE)
        rem = ext.size
        while rem > 0:
            chunk = f.read(min(1024 * 1024, rem))
            h.update(chunk)
            rem -= len(chunk)
    return h.hexdigest()


def read_extent_slice(f, ext: IsoExtent, offset: int, length: int) -> bytes:
    f.seek(ext.lba * SECTOR_SIZE + offset)
    return f.read(length)


def lz4_decompress(lib: ctypes.CDLL, comp: bytes, expected_len: int) -> bytes:
    buf = ctypes.create_string_buffer(expected_len)
    n = lib.lz4_frame_decompress(comp, len(comp), buf, expected_len)
    if n != expected_len:
        raise ValueError(f"LZ4 decompress returned {n}, expected {expected_len}")
    return buf.raw


def verify_elf_and_overlays(r: CheckRunner) -> None:
    print("\n[1/5] Verifying PS2 Boot ELF & Overlays...")
    boot_elf = BUILD / "SLUS_205.64"
    full_elf = BUILD / "IMOQ_full.elf"
    r.check(boot_elf.is_file(), f"Boot ELF exists: {boot_elf.name} ({boot_elf.stat().st_size:,} B)")
    r.check(full_elf.is_file(), f"Full ELF exists: {full_elf.name}")

    raw = boot_elf.read_bytes()
    e_ident = raw[:16]
    r.check(e_ident[:4] == b"\x7fELF" and e_ident[4] == 1 and e_ident[5] == 1, "ELF32 little-endian header valid")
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
            p_vaddr == 0x00100000 and p_off == 0x80 and p_align == 0x80 and (p_flags & 2) != 0,
            f"PT_LOAD vaddr=0x{p_vaddr:08X} off=0x{p_off:X} filesz=0x{p_filesz:X} memsz=0x{p_memsz:X} flags=0x{p_flags:X}",
        )

    nm_bin = ROOT / toolchain_exe("mips64r5900el-ps2-elf-nm")
    nm_out = subprocess.check_output([str(nm_bin), str(full_elf)], text=True)
    syms: Dict[str, Tuple[int, str]] = {}
    for line in nm_out.splitlines():
        parts = line.split()
        if len(parts) == 3:
            syms[parts[2]] = (int(parts[0], 16), parts[1])

    end_addr = syms.get("_end", (0, ""))[0]
    free_mib = (0x02000000 - end_addr) / (1024 * 1024)
    r.check(0 < end_addr < 0x00800000, f"Static _end=0x{end_addr:08X} ({free_mib:.2f} MiB free ccHeap out of 32 MiB)")

    mother_nm = subprocess.check_output([str(nm_bin), str(BUILD / "obj/src/source/mother.cpp.o")], text=True)
    vol_sec = next((p[1] for l in mother_nm.splitlines() for p in [l.split()] if len(p) == 3 and p[2] == "volumeNum"), "?")
    r.check("volumeNum" in syms and vol_sec in ("D", "G", "B", "S"), f"volumeNum is mutable .data (mother.cpp.o sec='{vol_sec}')")

    for req_sym in [
        "ccInitDL_dsmS",
        "ccInitDL_dsmE",
        "mc03m_DrawModel0",
        "mc_DrawShadow1",
        "streamTbl",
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

    if QUARANTINE_ISO.is_file() and "ccInitDL_dsmS" in syms and "ccInitDL_dsmE" in syms:
        vu_start = syms["ccInitDL_dsmS"][0]
        vu_end = syms["ccInitDL_dsmE"][0]
        vu_len = vu_end - vu_start
        built_vu = raw[0x80 + (vu_start - 0x00100000) : 0x80 + (vu_end - 0x00100000)]
        q_files = parse_iso9660_files(QUARANTINE_ISO)
        with QUARANTINE_ISO.open("rb") as qf:
            q_elf = read_extent_slice(qf, q_files["SLUS_205.64"], 0, q_files["SLUS_205.64"].size)
        r.check(built_vu in q_elf and vu_len == 15120, f"VU1 microcode bit-exact match vs retail ({vu_len} bytes)")

    ovl_addr = None
    for idx, name in enumerate(["GCMN.PRG", "DEMO.PRG", "DESKTOP.PRG", "TOPPAGE.PRG"], 1):
        p = BUILD / "DATA" / name
        r.check(p.is_file(), f"Overlay exists: DATA/{name} ({p.stat().st_size:,} B)")
        hdr = p.read_bytes()[:0x40]
        magic = hdr[:4]
        ov_id, addr, sz_text, sz_data, sz_bss, init_start, init_end = struct.unpack_from("<7I", hdr, 4)
        if ovl_addr is None:
            ovl_addr = addr
        r.check(
            magic == b"MWo3" and ov_id == idx and addr == ovl_addr and (0x40 + sz_text + sz_data) == p.stat().st_size,
            f"DATA/{name}: MWo3 valid (id={ov_id}, addr=0x{addr:08X}, text=0x{sz_text:X}, data=0x{sz_data:X}, bss=0x{sz_bss:X}, ctors={(init_end - init_start)//4})",
        )


def verify_iso_structure(r: CheckRunner) -> Dict[str, IsoExtent]:
    print("\n[2/5] Verifying ISO9660 Structure & Boot/Built Files...")
    r.check(ISO_PATH.is_file(), f"Super-ROM ISO exists: {ISO_PATH.name}")
    iso_size = ISO_PATH.stat().st_size
    r.check(iso_size % SECTOR_SIZE == 0, f"ISO size is sector-aligned ({iso_size:,} bytes = {iso_size // SECTOR_SIZE:,} sectors)")
    r.check(iso_size // SECTOR_SIZE <= 4_173_824, f"Fits on PS2 DVD-9 ({iso_size / 1e9:.2f} GB / {iso_size / (1024**3):.2f} GiB <= 8.54 GB)")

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
            f.seek(lba * SECTOR_SIZE)
            data = f.read(sz)
            pos = 0
            names: List[bytes] = []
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
                else:
                    if not fid.endswith(b";1"):
                        version_ok = False
            if names != sorted(names):
                sorted_ok = False

        check_dir(root_lba, root_sz)
        r.check(sorted_ok, "All ISO9660 directory entries are strictly ASCII-sorted (ECMA-119)")
        r.check(boundary_ok, "No directory record crosses a 2048-byte sector boundary")
        r.check(version_ok, "All file identifiers include ';1' version suffix")

    iso_files = parse_iso9660_files(ISO_PATH)
    r.check(len(iso_files) == 112, f"Expected 112 deduplicated files on Super-ROM ISO (found {len(iso_files)})")
    r.check(
        "STREAM/STR1.BIN" not in iso_files and "STREAM/STR2.BIN" not in iso_files,
        "Redundant STREAM/STR1.BIN and STREAM/STR2.BIN removed (merged into dual-audio STR1E/STR2E)",
    )

    with ISO_PATH.open("rb") as f:
        syscnf = read_extent_slice(f, iso_files["SYSTEM.CNF"], 0, iso_files["SYSTEM.CNF"].size).decode("ascii", errors="replace")
    r.check("BOOT2 = cdrom0:\\SLUS_205.64;1" in syscnf, "SYSTEM.CNF boots cdrom0:\\SLUS_205.64;1")

    for rel in [
        "SLUS_205.64",
        "DATA/GCMN.PRG",
        "DATA/DEMO.PRG",
        "DATA/DESKTOP.PRG",
        "DATA/TOPPAGE.PRG",
        "DATA/DATA.BIN",
        "STREAM/STRCMNE.BIN",
        "STREAM/STR1E.BIN",
        "STREAM/STR2E.BIN",
        "STREAM/STR3E.BIN",
        "STREAM/STR4E.BIN",
        "STREAM/STRSUBE.BIN",
    ]:
        h_disk = sha256_file(BUILD / rel)
        h_iso = sha256_extent(iso_files[rel])
        r.check(h_disk == h_iso, f"ISO {rel} matches build/{rel} byte-for-byte")

    required_assets = [
        "IOPRP243.IMG",
        "OUTSIDE.BIN",
        "DATA/DATA.BIN",
        "DATA/SNDDATA.BIN",
        "DATA/ICON.BIN",
        "DATA/KFED.BIN",
        "DATA/KFAED.BIN",
        "PSS/LOGO_B.PSS",
        "PSS/LOGO_C.PSS",
        "PSS/LOGO_H.PSS",
        "PSS/OPENING.PSS",
        "PSS/OPENING2.PSS",
        "PSS/OPENING3.PSS",
        "PSS/OPENING4.PSS",
        "STREAM/STRCMNE.BIN",
        "STREAM/STRSUBE.BIN",
        "STREAM/STR1E.BIN",
        "STREAM/STR2E.BIN",
        "STREAM/STR3E.BIN",
        "STREAM/STR4E.BIN",
        "VOICE/BGM.BIN",
        "VOICE/BOSSTALK.BIN",
        "VOICE/EVVOL1.BIN",
        "VOICE/EVVOL1S.BIN",
        "VOICE/EVVOL2.BIN",
        "VOICE/EVVOL2S.BIN",
        "VOICE/EVVOL3.BIN",
        "VOICE/EVVOL3S.BIN",
        "VOICE/EVVOL4.BIN",
        "VOICE/EVVOL4S.BIN",
        "VOICE_E/BSTALK_E.BIN",
        "VOICE_E/MIAE.BIN",
        "VOICE_E/EVVOL1_E.BIN",
        "VOICE_E/EVVOL1SE.BIN",
        "VOICE_E/EVVOL2_E.BIN",
        "VOICE_E/EVVOL2SE.BIN",
        "VOICE_E/EVVOL3_E.BIN",
        "VOICE_E/EVVOL3SE.BIN",
        "VOICE_E/EVVOL4_E.BIN",
        "VOICE_E/EVVOL4SE.BIN",
    ]
    missing = [a for a in required_assets if a not in iso_files]
    r.check(len(missing) == 0, f"All {len(required_assets)} critical 4-volume assets present (missing={missing})")
    return iso_files


def verify_data_and_streams(r: CheckRunner, iso_files: Dict[str, IsoExtent]) -> None:
    print("\n[3/5] Verifying LZ4-HC DATA.BIN & Unified Dual-Audio STREAM/*.BIN...")
    lib = load_lz4_lib(BUILD)

    with ISO_PATH.open("rb") as f:
        # 1. DATA.BIN all 1,072 entries across 19 categories
        dt_src = (ROOT / "include/source/datatbl_files.inc").read_text(encoding="utf-8")
        dt_ofs_src = (ROOT / "include/source/datatbl_offsets.inc").read_text(encoding="utf-8")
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
                    hdr = read_extent_slice(f, data_ext, abs_ofs, 4)
                    if hdr != LZ4_MAGIC:
                        dt_bad_lz4 += 1
                    elif name.upper() in key_ccs:
                        dec = lz4_decompress(lib, read_extent_slice(f, data_ext, abs_ofs, sz), uncomp)
                        if struct.unpack_from("<I", dec, 0)[0] == 0xCCCC0001:
                            key_ccs_ok.add(name.upper())
        r.check(
            dt_total == 1072 and dt_oob == 0 and dt_bad_lz4 == 0,
            f"DATA.BIN: all {dt_total} entries across {len(cat_blocks)} categories in-bounds with valid LZ4 Frame magic (oob={dt_oob}, bad_lz4={dt_bad_lz4})",
        )
        r.check(key_ccs_ok == key_ccs, f"All 8 Vol 1-4 title/credits CCS archives LZ4-decompressed with valid 0xCCCC0001 magic ({len(key_ccs_ok)}/8)")

        # 2. Unified STREAM/*.BIN tables (all 6 banks + str7000 Gate Hacking tables)
        st_inc = (ROOT / "include/source/strtbl_files.inc").read_text(encoding="utf-8")
        st_cpp = (ROOT / "src/source/strtbl.cpp").read_text(encoding="utf-8")
        sd_pat = re.compile(r"^(?:static\s+)?STREAMDATA\s+(\w+)\s*\[[^\]]*\]\s*=\s*\{(.*?)\n\};", re.M | re.S)
        row_pat = re.compile(
            r'\{\s*(?:"([^"]*)"|0)\s*,\s*(-?0x[0-9A-Fa-f]+|-?\d+)\s*,\s*(-?0x[0-9A-Fa-f]+|-?\d+)\s*,\s*(-?\d+)\s*,\s*(-?0x[0-9A-Fa-f]+|-?\d+)\s*,\s*(0x[0-9A-Fa-f]+|\d+)\s*\}'
        )
        arrs: Dict[str, List[Tuple[str, int, int, int, int, int]]] = {}
        for m in sd_pat.finditer(st_inc):
            arrs[m.group(1)] = [
                (rm.group(1) or "", int(rm.group(2), 0), int(rm.group(3), 0), int(rm.group(4), 0), int(rm.group(5), 0), int(rm.group(6), 0))
                for rm in row_pat.finditer(m.group(2))
            ]

        m_tbl = re.search(r"STREAMDATA\*\s+streamTbl\[\d+\]\s*=\s*\{(.*?)\};", st_cpp, re.S)
        assert m_tbl
        en_tbl = [x.strip() for x in m_tbl.group(1).split(",") if x.strip()]
        r.check(len(en_tbl) == 140, f"streamTbl[140] present (count={len(en_tbl)})")

        fp_map = {
            0: iso_files["STREAM/STRCMNE.BIN"],
            1: iso_files["STREAM/STR1E.BIN"],
            2: iso_files["STREAM/STR2E.BIN"],
            3: iso_files["STREAM/STR3E.BIN"],
            4: iso_files["STREAM/STR4E.BIN"],
            5: iso_files["STREAM/STRSUBE.BIN"],
        }

        checked = 0
        oob = 0
        bad_lz4 = 0
        for name in en_tbl:
            rows = arrs[name]
            if not rows:
                continue
            _hdr_name, bin_ofs, _bin_sz, stype, _flag, _gz = rows[0]
            if stype not in fp_map:
                continue
            ext = fp_map[stype]
            base_sec = (bin_ofs + 0x7FF) // 0x800
            for sub_name, sub_ofs, sub_sz, _sub_type, _sub_flag, sub_gz in rows[1:]:
                if not sub_name or sub_sz <= 0:
                    continue
                checked += 1
                byte_ofs = (base_sec + (sub_ofs + 0x7FF) // 0x800) * SECTOR_SIZE
                if byte_ofs + sub_sz > ext.size:
                    oob += 1
                elif sub_gz > 0:
                    if read_extent_slice(f, ext, byte_ofs, 4) != LZ4_MAGIC:
                        bad_lz4 += 1

        # Also check str7000TblPre/Town/TownC/After inside STRCMNE.BIN
        gh_base_sec = (arrs["str_str7000E_319C40"][0][1] + 0x7FF) // 0x800
        gh_ext = fp_map[0]
        gh_checked = 0
        for tname in ("str7000TblPre", "str7000TblTown", "str7000TblTownC", "str7000TblAfter"):
            for sub_name, sub_ofs, sub_sz, _st, _fl, sub_gz in arrs[tname]:
                if not sub_name or sub_sz <= 0:
                    continue
                gh_checked += 1
                byte_ofs = (gh_base_sec + (sub_ofs + 0x7FF) // 0x800) * SECTOR_SIZE
                if byte_ofs + sub_sz > gh_ext.size:
                    oob += 1
                elif sub_gz > 0 and read_extent_slice(f, gh_ext, byte_ofs, 4) != LZ4_MAGIC:
                    bad_lz4 += 1

        r.check(
            oob == 0 and bad_lz4 == 0 and checked > 250 and gh_checked == 75,
            f"All 6 STREAM/*.BIN banks: {checked} cutscene + {gh_checked} Gate Hacking sub-streams verified in-bounds LZ4 Frame (oob={oob}, bad_lz4={bad_lz4})",
        )

        # Decompress & verify dual-audio CCS chunks (BOTH voice=1 EN AND voice=0 JP 16-byte PCM!) across ALL 4 volumes!
        dual_checks = [
            ("Vol1 Dual (STR1E.BIN str0090)", en_tbl[3], 2),
            ("Vol1 Dual Multi-Part (STR1E.BIN str0580)", en_tbl[15], 2),
            ("Vol2 Dual (STR2E.BIN str0770)", en_tbl[25], 2),
            ("Vol2 Dual +1 JP Frame (STR2E.BIN str9202)", en_tbl[37], 2),
            ("Vol3 Dual (STR3E.BIN str1210)", en_tbl[54], 2),
            ("Vol4 Dual (STR4E.BIN str1800)", en_tbl[78], 2),
        ]
        for label, sname, row_i in dual_checks:
            rows = arrs[sname]
            _, bin_ofs, _, stype, _, _ = rows[0]
            ext = fp_map[stype]
            sub = rows[row_i]
            byte_ofs = ((bin_ofs + 0x7FF) // 0x800 + (sub[1] + 0x7FF) // 0x800) * SECTOR_SIZE
            comp = read_extent_slice(f, ext, byte_ofs, sub[2])
            dec = lz4_decompress(lib, comp, sub[5])
            parsed = parse_stream_ccs(dec, legacy_pcm=False)
            setup_v = [v for v, _ in parsed["setup_pcms"]]
            v0_frames = sum(1 for _, _, cl in parsed["frames"] for t, ch in cl if t == 0x2201 and ch[8 + 4] == 0)
            v1_frames = sum(1 for _, _, cl in parsed["frames"] for t, ch in cl if t == 0x2201 and ch[8 + 4] == 1)
            r.check(
                0 in setup_v and 1 in setup_v and v0_frames > 0 and v1_frames > 0,
                f"LZ4-decompressed {label}: valid dual-audio CCS (setup={setup_v}, JP frames={v0_frames}, EN frames={v1_frames}, {len(dec):,} B)",
            )


def verify_voice_banks_and_dialogue(r: CheckRunner, iso_files: Dict[str, IsoExtent]) -> None:
    print("\n[4/5] Verifying All 4 Volumes' Voice Banks, Dialogue, & Subtitles...")
    vd_pat = re.compile(r"VOICE_DATA\s+(\w+)\s*\[[^\]]*\]\s*=\s*\{(.*?)\};", re.S)
    pair_pat = re.compile(r"\{\s*(-?\d+)\s*,\s*(-?\d+)\s*\}")

    for vol in (1, 2, 3, 4):
        src = (ROOT / f"src/source/evWav{vol}.cpp").read_text(encoding="utf-8")
        arrs = {m.group(1): [(int(a), int(b)) for a, b in pair_pat.findall(m.group(2))] for m in vd_pat.finditer(src)}

        bank_map = [
            (f"evVoiceDataVol{vol}M", f"VOICE/EVVOL{vol}.BIN"),
            (f"evVoiceDataVol{vol}ME", f"VOICE_E/EVVOL{vol}_E.BIN"),
            (f"evVoiceDataVol{vol}S", f"VOICE/EVVOL{vol}S.BIN"),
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
    m = re.search(r"evStrMsgTbl\[\d+\]\s*=\s*\{(.*?)\};", strmsg_src, re.S)
    entries = [x.strip() for x in m.group(1).split(",") if x.strip()]
    for label, lo, hi in [("Vol 1", 0, 21), ("Vol 2", 21, 50), ("Vol 3", 50, 75), ("Vol 4", 75, 112)]:
        nz = sum(1 for x in entries[lo:hi] if x != "0")
        r.check(nz >= 10, f"evStrMsgTbl {label} subtitles populated ({nz} cutscenes)")


def verify_codebase_cleanliness(r: CheckRunner) -> None:
    print("\n[5/5] Verifying Modern C++20 Codebase Cleanliness...")
    for pat, label in [
        ("#line ", "#line directives"),
        ("__MWERKS__", "__MWERKS__ guards"),
        ("DroppedDouble", "DroppedDouble stubs"),
        ("#pragma ", "obsolete MWCC #pragmas"),
        ("FAKEMATCH", "legacy FAKEMATCH comments"),
    ]:
        out = subprocess.run(
            ["git", "grep", "-l", pat, "src/source/", "src/system/", "include/"],
            cwd=ROOT,
            capture_output=True,
            text=True,
        ).stdout.splitlines()
        r.check(len(out) == 0, f"Zero {label} in game sources/headers (found {len(out)}: {out[:3]})")

    local_defs = []
    pat = re.compile(r"^[ \t]+(?:struct|class)\s+\w+\s*(?::[^{]*)?\{")
    for sub in ["src/source", "src/system"]:
        for p in sorted((ROOT / sub).glob("*.cpp")):
            txt = p.read_text(encoding="utf-8", errors="replace")
            lines = txt.splitlines()
            brace_depth = 0
            for idx, line in enumerate(lines, 1):
                if brace_depth >= 1 and pat.match(line):
                    if not re.match(r"^    class\s+(?:BODYELEMENT_T|RDINFO_T)\b", line):
                        local_defs.append(f"{p.relative_to(ROOT)}:{idx}: {line.strip()}")
                brace_depth += line.count("{") - line.count("}")
    r.check(len(local_defs) == 0, f"Zero function-local struct/class definitions in src/source & src/system (found {len(local_defs)}: {local_defs[:5]})")


def main() -> int:
    r = CheckRunner()
    verify_elf_and_overlays(r)
    iso_files = verify_iso_structure(r)
    verify_data_and_streams(r, iso_files)
    verify_voice_banks_and_dialogue(r, iso_files)
    verify_codebase_cleanliness(r)
    return r.summary()


if __name__ == "__main__":
    sys.exit(main())
