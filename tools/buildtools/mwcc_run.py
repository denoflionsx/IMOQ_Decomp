"""Run MWCC with the same guest path lengths in every checkout."""
import subprocess
import sys
import tempfile
from pathlib import Path, PureWindowsPath


def run(arguments, depfile=None):
    # MWCC allocates names for its working directory even when #line supplies the debug filenames.
    # The directory name's length changes its heap layout and the order of DWARF types.
    with tempfile.TemporaryDirectory(prefix='mwcc-', dir='/tmp') as temporary:
        for name in ('tools', 'include', 'src', 'build'):
            (Path(temporary) / name).symlink_to(Path(name).resolve(), target_is_directory=True)
        subprocess.run(arguments, cwd=temporary, env={'MWCIncludes': 'include'}, check=True)
        if depfile is not None:
            # MWCC writes the input on the first line and one absolute guest path per header.
            guest = PureWindowsPath('Z:' + temporary)
            headers = [PureWindowsPath(line.strip().removesuffix(' \\')) for line in depfile.read_text().splitlines()[1:]]
            return {Path(header.relative_to(guest).as_posix()) for header in headers}


if __name__ == '__main__':
    run(sys.argv[1:])
