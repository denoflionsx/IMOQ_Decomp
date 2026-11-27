"""Build period libgcc; optionally reproduce its original SDK cwd in a private namespace."""
import json
import os
import shlex
import shutil
import subprocess
import sys
from pathlib import Path

SDK_CWD = Path('/usr/local/sce/ee/gcc/build/gcc')
MOUNT_ROOT = Path('/usr/local')


def compile_module(source, compiler, assembler, flags, directory, kind):
    source, directory = source.resolve(), directory.resolve()
    compiler, assembler = Path(compiler).resolve(), Path(assembler).resolve()
    integer = kind == 'integer'
    if integer:
        staged_cwd = directory / 'build/gcc'
        staged_cwd.mkdir(parents=True)
        shutil.copytree(source.parent, directory / 'src/gcc')
        for name in ('tconfig.h', 'tm.h'):
            shutil.copyfile(source.with_name(name), staged_cwd / name)
        filename = '../../src/gcc/libgcc2.c'
        prefix = ''
    else:
        staged_cwd = directory
        filename = kind + '-bit.c'
        # The source-generation rules in GCC's original mips/t-r5900.
        prefix = '#ifdef __MIPSEL__\n#define FLOAT_BIT_ORDER_MISMATCH\n#endif\n#define US_SOFTWARE_GOFAST\n#define NO_DENORMALS\n'
        if kind == 'fp':
            prefix = '#define FLOAT\n' + prefix + '#define LARGEST_EXPONENT_IS_NORMAL\n'
        (directory / filename).write_bytes(prefix.encode() + source.read_bytes())
        shutil.copyfile(source.with_name('fp-bit.h'), directory / 'fp-bit.h')

    def commands(name, staged=False):
        generated = {'-D' + line.split()[1] for line in prefix.splitlines() if line.startswith('#define ')}
        selected = [flag for flag in flags if not staged or flag.partition('=')[0] not in generated]
        if integer:
            includes = ['-I.', '-I../../src/gcc', '-I../../src/gcc/config'] if staged else ['-I.', '-Iconfig']
            selected += includes
            assembler_flags = ['-EL', '-mcpu=5900', '-mips3', '-G0', '-mabi=eabi', '-g']
        else:
            assembler_flags = ['-G0', '-EL', '-O2', '-g', '-mabi=eabi']
        return [
            [str(compiler), '-quiet', '-D__MIPSEL__', *selected,
             '-MD' if integer else '-MMD', str(directory / 'source.d'), name, '-o', str(directory / 'source.s')],
            [str(assembler), *assembler_flags,
             '-o', str(directory / 'source.o'), str(directory / 'source.s')],
        ]

    namespace, mount = shutil.which('unshare'), shutil.which('mount')
    required = [source, compiler, assembler, directory,
                Path(sys.executable).resolve(), Path(__file__).resolve(),
                Path(sys.prefix).resolve(), Path(sys.base_prefix).resolve()]
    if namespace and mount:
        required += [Path(namespace).resolve(), Path(mount).resolve()]
    # Never hide the checkout, interpreter, compiler, outputs or configured loader paths.
    required += [Path(p).resolve() for p in os.environ.get('LD_LIBRARY_PATH', '').split(':') if p]
    if any(path.is_relative_to(MOUNT_ROOT.resolve()) for path in required):
        namespace = None
    used_namespace = False
    if namespace and mount and all(Path('/proc/self/ns/' + kind).exists() for kind in ('mnt', 'user')):
        config = dict(commands=commands(filename, staged=True), mount=str(Path(mount).resolve()),
                      target=str(SDK_CWD.parent.parent if integer else SDK_CWD),
                      cwd=str(SDK_CWD),
                      namespaces={kind: os.readlink('/proc/self/ns/' + kind) for kind in ('mnt', 'user')},
                      required=[(str(path), path.stat().st_dev, path.stat().st_ino) for path in required if path.exists()])
        (directory / 'commands.json').write_text(json.dumps(config))
        result = subprocess.run([namespace, '-Urm', '--propagation', 'private', sys.executable,
                                 str(Path(__file__).resolve()), str(directory)], capture_output=True, text=True)
        if (directory / 'layout-ready').exists():
            if result.stdout:
                print(result.stdout, end='')
            if result.stderr:
                print(result.stderr, end='', file=sys.stderr)
            result.check_returncode()
            used_namespace = True
    if not used_namespace:
        print('libgcc: original SDK cwd unavailable; using ordinary source compilation '
              '(raw ECOFF records the actual build directory)', file=sys.stderr)
        # Compile the real source beside its header. Only outputs use unique temporary paths.
        # This keeps ordinary raw objects deterministic without a shared writable work directory.
        run_commands(source.parent, commands(source.name))
    inputs = shlex.split((directory / 'source.d').read_text().partition(':')[2].replace('\\\n', ' '))
    if integer:
        dependencies = set()
        for name in inputs:
            path = ((staged_cwd if used_namespace else source.parent) / name).resolve()
            if used_namespace:
                if path.is_relative_to(directory / 'src/gcc'):
                    path = source.parent / path.relative_to(directory / 'src/gcc')
                elif path.parent == staged_cwd and path.name in ('tconfig.h', 'tm.h'):
                    path = source.with_name(path.name)
                else:
                    raise ValueError(f'Unexpected period libgcc dependency: {name}')
            dependencies.add(path)
    else:
        if set(inputs) != {filename if used_namespace else source.name, 'fp-bit.h'}:
            raise ValueError(f'Unexpected period libgcc dependencies: {inputs}')
        dependencies = {source, source.with_name('fp-bit.h')}
    return (directory / 'source.o').read_bytes(), dependencies


def run_commands(directory, commands):
    for command in commands:
        subprocess.run(command, cwd=directory, check=True)


def namespace_main(directory):
    directory = Path(directory).resolve()
    config = json.loads((directory / 'commands.json').read_text())
    # Refuse to mount anything if invoked outside the new private namespaces.
    if any(os.readlink('/proc/self/ns/' + kind) == name for kind, name in config['namespaces'].items()):
        raise RuntimeError('Original libgcc layout requires private user and mount namespaces')
    # All mounts exist only in this unprivileged child's private mount namespace.
    subprocess.run([config['mount'], '-t', 'tmpfs', '-o', 'mode=755', 'tmpfs', str(MOUNT_ROOT)], check=True)
    target = Path(config['target'])
    target.mkdir(parents=True)
    subprocess.run([config['mount'], '--bind', str(directory), str(target)], check=True)
    for name, device, inode in config['required']:
        entry = Path(name)
        info = entry.stat()
        if (info.st_dev, info.st_ino) != (device, inode) or not os.access(entry, os.R_OK):
            raise RuntimeError(f'Original libgcc layout hides required path: {entry}')
    if not os.access(directory, os.W_OK):
        raise RuntimeError('Original libgcc output directory is not writable')
    for command in config['commands']:
        if not os.access(command[0], os.X_OK):
            raise RuntimeError(f'Original libgcc executable is unavailable: {command[0]}')
    (directory / 'layout-ready').touch()
    run_commands(config['cwd'], config['commands'])


if __name__ == '__main__':
    namespace_main(sys.argv[1])
