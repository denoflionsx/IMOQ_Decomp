#!/usr/bin/env python3
"""Create a private MWCC PS2 3.0.1 copy with frontend IRO logging enabled.

Run from the repository root: python tools/mwcc_ir.py
Optional: --compiler <original.exe> --output <instrumented.exe>
Relative paths use the current directory. This tool does not run the compiler.
The instrumented compiler writes source-basename .log files when compiling.
"""
import argparse
import hashlib
from pathlib import Path

from pe_strings import sections


ORIGINAL_SHA256 = '488675890770ef9940a0db12ae2181e729bad55bccd8991e0d370754e4a021b8'
PATCHES = (
    (0x43AE19, bytes.fromhex('c6 05 6c e1 57 00 00'),
     bytes.fromhex('c6 05 6c e1 57 00 01')),
    (0x4C6525, bytes.fromhex('74 41'), bytes.fromhex('90 90')),
)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--compiler', type=Path, default=Path(
        'tools/bin/compilers/mwcps2-3.0.1-020123/mwccps2.exe'))
    parser.add_argument('--output', type=Path,
                        default=Path('build/mwcc/mwccps2-ir.exe'))
    arguments = parser.parse_args()
    try:
        compiler = arguments.compiler.resolve()
        output = arguments.output.resolve()
        if output == compiler or (output.exists() and output.samefile(compiler)):
            parser.error('output must differ from the original compiler')
        data = bytearray(compiler.read_bytes())
        digest = hashlib.sha256(data).hexdigest()
        if digest != ORIGINAL_SHA256:
            parser.error(f'unsupported compiler SHA256: {digest}')
        image_sections = sections(data)
        for address, expected, replacement in PATCHES:
            offset = None
            for _, section_address, raw_offset, raw_size in image_sections:
                if section_address <= address and address + len(expected) <= section_address + raw_size:
                    offset = raw_offset + address - section_address
                    break
            if offset is None or data[offset:offset + len(expected)] != expected:
                parser.error(f'instruction mismatch at 0x{address:08X}')
            data[offset:offset + len(expected)] = replacement
        output.parent.mkdir(parents=True, exist_ok=True)
        output.write_bytes(data)
    except OSError as error:
        parser.error(str(error))
    print(f'{output}: enabled frontend IRO logging (2 patches)')
    print(f'SHA256 {hashlib.sha256(data).hexdigest()}')


if __name__ == '__main__':
    main()
