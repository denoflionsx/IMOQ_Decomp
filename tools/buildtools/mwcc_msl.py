"""Compile MSL where its archive records the CodeWarrior SDK source and headers."""
import os
import shutil
import subprocess
from pathlib import Path, PureWindowsPath


MSL_COMMON = PureWindowsPath(r'C:\CodeWarrior\2.4_FE_Based_4.2.5\PS2 Support\Msl\MSL_C++\MSL_Common')
PUBLIC_INCLUDE = PureWindowsPath('C:/include')


def compile_msl(compiler, flags, source, output):
    wine = shutil.which('wine')
    wineserver = shutil.which('wineserver')
    if not wine or not wineserver:
        raise RuntimeError('The November MSL compiler needs 32-bit Wine and wineserver. '
                           'Reconfigure with --msl-profile january to use Wibo.')

    prefix = output.resolve() / 'prefix'
    home = output.resolve() / 'home'
    home.mkdir()
    drive = prefix / 'drive_c'

    def on_drive(path):
        return drive.joinpath(*path.parts[1:])

    headers = MSL_COMMON / 'Include'
    source_path = MSL_COMMON / 'Src' / source.name
    on_drive(source_path).parent.mkdir(parents=True)
    shutil.copy2(source, on_drive(source_path))
    shutil.copytree(source.parent, on_drive(headers), ignore=shutil.ignore_patterns('*.cpp'))
    shutil.copytree('include', on_drive(PUBLIC_INCLUDE))
    compiler = Path(compiler)
    executable = PureWindowsPath('C:/tools/3.0') / compiler.name
    on_drive(executable).parent.mkdir(parents=True)
    shutil.copy2(compiler, on_drive(executable))
    shutil.copy2(compiler.with_name('LMGR326B.dll'), on_drive(executable).parent)

    # MWCC's type order depends on its process layout, including the guest environment.
    search_path = os.defpath.split(os.pathsep)
    for tool in (wine, wineserver):
        directory = str(Path(tool).parent)
        if directory not in search_path:
            search_path.append(directory)
    environment = dict(PATH=os.pathsep.join(search_path), WINEPREFIX=str(prefix), WINEARCH='win32', WINEDEBUG='-all',
                       WINEDLLOVERRIDES='winemenubuilder.exe=d', HOME=str(home),
                       XDG_CACHE_HOME=str(home / '.cache'), MWCIncludes=str(PUBLIC_INCLUDE))
    flags = [flag for flag in flags if flag not in ('-Iinclude', '-Isrc', '-Isrc/msl')]
    try:
        subprocess.run([wine, str(executable), *flags, '-MD', f'-I{headers}', f'-I{PUBLIC_INCLUDE}', str(source_path)],
                       cwd=on_drive(source_path).parent, env=environment, check=True)
        dependencies = {source}
        for line in on_drive(source_path.with_suffix('.d')).read_text().splitlines()[1:]:
            header = PureWindowsPath(line.strip().removesuffix(' \\').replace('\\ ', ' '))
            for guest, directory in ((headers, source.parent), (PUBLIC_INCLUDE, Path('include')), (MSL_COMMON / 'Src', source.parent)):
                if header.is_relative_to(guest):
                    dependency = directory / header.relative_to(guest).as_posix()
                    if dependency.is_file():
                        dependencies.add(dependency)
                        break
            else:
                raise ValueError(f'Unknown MSL header in compiler dependencies: {header}')
        shutil.copy2(on_drive(source_path.with_suffix('.o')), output / source.with_suffix('.o').name)
        return dependencies
    finally:
        # The compiler can exit before Wine finishes writing the per-invocation prefix.
        for option in ('-k', '-w'):
            subprocess.run([wineserver, option], env=environment, check=False, timeout=30,
                           stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
