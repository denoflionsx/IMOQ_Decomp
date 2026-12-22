"""Run MWCC with the same guest path lengths in every checkout."""
import argparse
import subprocess
import tempfile
from pathlib import Path, PureWindowsPath

from tools.setup import MWCC_TOOLCHAINS, compiler_matches


def run(arguments, sources, output_dir):
    # Even with #line, the working directory length affects MWCC's heap and DWARF type order.
    with tempfile.TemporaryDirectory(prefix='mwcc-', dir='/tmp') as temporary:
        for name in ('tools', 'include', 'src', 'build'):
            path = Path('build/mwcc', name) if name in ('include', 'src') else Path(name)
            (Path(temporary) / name).symlink_to(path.resolve(), target_is_directory=True)
        environment = {'MWCIncludes': 'include'}
        subprocess.run([*arguments, *map(str, sources)], cwd=temporary, env=environment, check=True)
        guest = PureWindowsPath('Z:' + temporary)
        headers = set()
        for source in sources:
            depfile = Path(temporary) / output_dir / (source.stem + '.d')
            if not depfile.exists():
                # MWCC 3.0b38 writes the depfile beside the source.
                depfile = Path(temporary) / source.with_suffix('.d')
            # The first line names the source. Each subsequent line names one header.
            for line in depfile.read_text().splitlines()[1:]:
                header = PureWindowsPath(line.strip().removesuffix(' \\'))
                headers.add(Path(header.relative_to(guest).as_posix()))
            depfile.unlink()
        return headers


def write_depfile(output, dependencies):
    paths = [str(path).replace('$', '$$').replace('#', r'\#').replace(' ', r'\ ') for path in [output, *sorted(dependencies)]]
    Path(str(output) + '.d').write_text(paths[0] + ': ' + ' '.join(paths[1:]) + '\n')


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--precompile', action='store_true')
    parser.add_argument('wibo')
    parser.add_argument('compiler')
    parser.add_argument('sources', type=Path, nargs='+')
    parser.add_argument('-o', dest='outputs', type=Path, nargs='+', required=True)
    args, flags = parser.parse_known_args()
    if not flags or flags[0] != '--':
        parser.error('expected -- followed by compiler flags')
    if len(args.sources) != len(args.outputs) or (args.precompile and len(args.sources) != 1):
        parser.error('expected one output per input and a single input when precompiling')
    profile = next((p for p in MWCC_TOOLCHAINS.values() if args.compiler in (p['compiler'], p.get('recomp'), p.get('patched'))), None)
    if profile is None or not compiler_matches(Path(args.compiler), profile):
        parser.exit(1, 'MWCC checksum mismatch; run tools/setup.py\n')
    command = [args.wibo, args.compiler, *flags[1:]]
    first = args.outputs[0]
    for output in args.outputs:
        output.parent.mkdir(parents=True, exist_ok=True)
    if args.precompile:
        headers = run([*command, '-MD', '-precompile', str(first)], args.sources, Path('.'))
    else:
        if args.sources[0].suffix.lower() == '.cpp':
            command += ['-lang', 'c++']
        with tempfile.TemporaryDirectory(dir=first.parent.resolve()) as temporary:
            directory = Path(temporary).relative_to(Path.cwd())
            headers = run([*command, '-MD', '-o', str(directory)], args.sources, directory)
            for source, output in zip(args.sources, args.outputs, strict=True):
                (directory / (source.stem + '.o')).replace(output)
    write_depfile(first, headers | set(args.sources))


if __name__ == '__main__':
    main()
