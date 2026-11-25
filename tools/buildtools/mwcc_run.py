"""Run MWCC with the same guest path lengths in every checkout."""
import argparse
import subprocess
import tempfile
from pathlib import Path, PureWindowsPath


def run(arguments, depfile=None):
    # MWCC allocates names for its working directory even when #line supplies the debug filenames.
    # The directory name's length changes its heap layout and the order of DWARF types.
    with tempfile.TemporaryDirectory(prefix='mwcc-', dir='/tmp') as temporary:
        for name in ('tools', 'include', 'src', 'build'):
            (Path(temporary) / name).symlink_to(Path(name).resolve(), target_is_directory=True)
        environment = {'MWCIncludes': 'include'}
        subprocess.run(arguments, cwd=temporary, env=environment, check=True)
        if depfile is not None:
            if not (Path(temporary) / depfile).exists():
                # MWCC 3.0b38 accepts -MD without writing the file; -M prints the same list.
                listing = subprocess.run(['-M' if a == '-MD' else a for a in arguments], cwd=temporary, env=environment,
                                         check=True, capture_output=True, text=True).stdout
                (Path(temporary) / depfile).write_text(listing)
            # MWCC writes the input on the first line and one absolute guest path per header.
            guest = PureWindowsPath('Z:' + temporary)
            headers = [PureWindowsPath(line.strip().removesuffix(' \\')) for line in (Path(temporary) / depfile).read_text().splitlines()[1:]]
            return {Path(header.relative_to(guest).as_posix()) for header in headers}


def write_depfile(output, dependencies):
    paths = [str(path).replace('$', '$$').replace('#', r'\#').replace(' ', r'\ ') for path in [output, *sorted(dependencies)]]
    Path(str(output) + '.d').write_text(paths[0] + ': ' + ' '.join(paths[1:]) + '\n')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--precompile', type=Path, nargs=2, metavar=('OUTPUT', 'SOURCE'))
    parser.add_argument('command', nargs=argparse.REMAINDER)
    args = parser.parse_args()
    if args.precompile:
        output, source = args.precompile
        headers = run([*args.command, '-MD', '-precompile', str(output), str(source)], Path(source.stem + '.d'))
        write_depfile(output, headers | {source})
    else:
        run(args.command)
