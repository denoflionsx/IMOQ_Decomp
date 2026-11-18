"""Assemble crt0 with the Metrowerks R5900 assembler that emits its DWARF 1 records."""
import subprocess
import sys
import tempfile
from pathlib import Path, PureWindowsPath


def assemble(wibo, assembler, source, output):
    guest = PureWindowsPath('D:/usr/RpgUS/prog', source.relative_to('src'))
    output.parent.mkdir(parents=True, exist_ok=True)
    with tempfile.TemporaryDirectory(dir=output.parent) as temporary:
        # Wibo resolves D: relative to its working directory. MWAS records the input argument verbatim.
        alias = Path(temporary, guest.as_posix())
        alias.parent.mkdir(parents=True)
        alias.symlink_to(source.resolve())
        subprocess.run([wibo.resolve(), assembler.resolve(), '-gnu', '-debug', '-64', '-endian', 'little',
                        '-o', output.resolve(), str(guest)], cwd=temporary, check=True)


if __name__ == '__main__':
    assemble(*(Path(arg) for arg in sys.argv[1:]))
