"""Run MWCC with the same guest path lengths in every checkout."""
import argparse
import re
import shutil
import subprocess
import tempfile
from pathlib import Path, PureWindowsPath


from tools.setup import MWCC_TOOLCHAINS, compiler_matches


def escape(data):
    """Sources are UTF-8, the game's text is Windows-1252: spell its accented letters as octal escapes."""
    return re.sub(r'[^\x00-\x7f]', lambda match: f'\\{match[0].encode("cp1252")[0]:03o}', data.decode()).encode()


def mirror(source, target, escaped):
    """Link the contents of a directory, except for the files below it that need their text escaped."""
    target.mkdir()
    for path in source.iterdir():
        if path in escaped:
            (target / path.name).write_bytes(escape(path.read_bytes()))
        elif any(path in file.parents for file in escaped):
            mirror(path, target / path.name, escaped)
        else:
            (target / path.name).symlink_to(path)


def run(arguments, depfile):
    # MWCC allocates names for its working directory even when #line supplies the debug filenames.
    # The directory name's length changes its heap layout and the order of DWARF types.
    texts = (path for flag in arguments if flag.startswith('-Iinclude') for path in Path(flag[2:]).glob('source/*'))
    files = [Path(arguments[-1]), *(path for path in texts if path.is_file())]
    candidates = {path.resolve() for path in files if not path.read_bytes().isascii()}
    with tempfile.TemporaryDirectory(prefix='mwcc-', dir='/tmp') as temporary:
        for name in ('tools', 'include', 'src', 'build'):
            directory = Path(name).resolve()
            escaped = {path for path in candidates if directory in path.parents}
            if escaped:
                mirror(directory, Path(temporary) / name, escaped)
            else:
                (Path(temporary) / name).symlink_to(directory, target_is_directory=True)
        environment = {'MWCIncludes': 'include'}
        subprocess.run(arguments, cwd=temporary, env=environment, check=True)
        beside = Path(temporary) / Path(arguments[-1]).with_suffix('.d')
        if not (Path(temporary) / depfile).exists() and beside.exists():
            # MWCC 3.0b38 writes the depfile beside the source.
            shutil.move(beside, Path(temporary) / depfile)
        # MWCC writes the input on the first line and one absolute guest path per header.
        guest = PureWindowsPath('Z:' + temporary)
        headers = [PureWindowsPath(line.strip().removesuffix(' \\')) for line in (Path(temporary) / depfile).read_text().splitlines()[1:]]
        return {Path(header.relative_to(guest).as_posix()) for header in headers}


def write_depfile(output, dependencies):
    paths = [str(path).replace('$', '$$').replace('#', r'\#').replace(' ', r'\ ') for path in [output, *sorted(dependencies)]]
    Path(str(output) + '.d').write_text(paths[0] + ': ' + ' '.join(paths[1:]) + '\n')


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--precompile', action='store_true')
    parser.add_argument('wibo')
    parser.add_argument('compiler')
    parser.add_argument('source', type=Path)
    parser.add_argument('output', type=Path)
    parser.add_argument('flags', nargs=argparse.REMAINDER)
    args = parser.parse_args()
    profile = next((p for p in MWCC_TOOLCHAINS.values() if args.compiler in (p['compiler'], p.get('recomp'), p.get('patched'))), None)
    if profile is None or not compiler_matches(Path(args.compiler), profile):
        parser.exit(1, 'MWCC checksum mismatch; run tools/setup.py\n')
    source = args.source
    output = args.output
    command = [args.wibo, args.compiler, *args.flags]
    output.parent.mkdir(parents=True, exist_ok=True)
    if args.precompile:
        headers = run([*command, '-MD', '-precompile', str(output), str(source)], Path(source.stem + '.d'))
    else:
        if source.suffix.lower() == '.cpp':
            command += ['-lang', 'c++']
        with tempfile.TemporaryDirectory(dir=output.parent.resolve()) as temporary:
            directory = Path(temporary).relative_to(Path.cwd())
            headers = run([*command, '-MD', '-o', str(directory), str(source)], directory / (source.stem + '.d'))
            (directory / (source.stem + '.o')).replace(output)
    write_depfile(output, headers | {source})


if __name__ == '__main__':
    main()
