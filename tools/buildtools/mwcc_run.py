"""Run MWCC with the same guest path lengths in every checkout."""
import subprocess
import sys
import tempfile
from pathlib import Path


def run(arguments):
    # MWCC allocates names for its working directory even when #line supplies the debug filenames.
    # The directory name's length changes its heap layout and the order of DWARF types.
    with tempfile.TemporaryDirectory(prefix='mwcc-', dir='/tmp') as temporary:
        for name in ('tools', 'include', 'src', 'build'):
            (Path(temporary) / name).symlink_to(Path(name).resolve(), target_is_directory=True)
        subprocess.run(arguments, cwd=temporary, env={'MWCIncludes': 'include'}, check=True)


if __name__ == '__main__':
    run(sys.argv[1:])
