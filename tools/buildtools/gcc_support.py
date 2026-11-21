"""Stage the pinned GNU runtime as an ordinary, separately retained fallback library."""
import re
import subprocess
import tempfile
from pathlib import Path

from tools.setup import GCC_SUPPORT_LIBRARY_HASH, file_matches
from .elf_patcher import CROSS

SECTIONS = ('.text', '.data', '.rodata', '.bss')
PREFIX = '.libgcc'


def prepare_library(source, directory, read_symbols):
    source = Path(source).resolve()
    if not file_matches(source, GCC_SUPPORT_LIBRARY_HASH):
        raise ValueError('GNU support library checksum mismatch; run tools/setup.py')
    destination = directory / 'libgcc.a'
    ar = str(Path(CROSS + 'ar').resolve())
    objcopy = str(Path(CROSS + 'objcopy').resolve())
    listing = subprocess.run([ar, 't', str(source)], check=True, capture_output=True, text=True)
    members = listing.stdout.splitlines()
    if not members or len(members) != len(set(members)) or any(Path(name).name != name for name in members):
        raise ValueError('Invalid GNU support archive members')
    # Keep all real code/data available, outside the project's unconditional KEEP_SECTION names.
    # Work per member: objcopy's archive writer rejects legacy empty MIPS RELA sections.
    definitions = {}
    with tempfile.TemporaryDirectory(dir=directory) as temporary:
        temporary = Path(temporary)
        subprocess.run([ar, 'x', str(source)], cwd=temporary, check=True)
        options = [argument for section in SECTIONS
                   for argument in ('--rename-section', section + '=' + PREFIX + section)]
        for name in members:
            for symbol in read_symbols(temporary / name)[0]:
                definitions.setdefault(symbol, set()).add(name)
            subprocess.run([objcopy, *options, name], cwd=temporary, check=True)
        subprocess.run([ar, 'rcsD', str(destination.resolve()), *members], cwd=temporary, check=True)
    # MWLD reports GNU long-name table tokens (for example /19), not resolved names.
    # Bind those exact header tokens to the members whose exports we just checked.
    listing = subprocess.run([ar, 't', str(destination)], check=True, capture_output=True, text=True)
    if listing.stdout.splitlines() != members:
        raise ValueError('GNU support archive changed member order')
    data = destination.read_bytes()
    offset, tokens = 8, []
    while offset < len(data):
        header = data[offset:offset + 60]
        token = header[:16].decode('ascii').strip()
        size = int(header[48:58])
        if token not in ('/', '//'):
            tokens.append(token.removesuffix('/'))
        offset += 60 + size + (size & 1)
    if len(tokens) != len(members):
        raise ValueError('GNU support archive member table mismatch')
    reported = dict(zip(members, tokens))
    definitions = {symbol: {reported[name] for name in names} for symbol, names in definitions.items()}
    return destination, definitions


def duplicate_winners(manifest, directory, read_symbols):
    winners = {}
    for obj in manifest['objects']:
        name = obj['name']
        if name.startswith('src.sdk.libgcc.'):
            winners.update((symbol, name) for symbol in read_symbols(directory / name)[0])
        elif name == 'src.mw.ExceptionHandlerTS.cpp.o':
            if '__throw' in read_symbols(directory / name)[0]:
                winners['__throw'] = name
    return winners


def expected_duplicates(messages, winners, definitions):
    """Accept only MWLD's explicit rejection of this fallback's duplicate definitions."""
    if not messages.strip():
        return True
    blocks = messages.strip().split('### mwldps2.exe Linker Warning:')
    if blocks[0].strip() or len(blocks) == 1:
        return False
    pattern = re.compile(
        r'Symbol (\S+) multiply defined in (\S+)\(\) and libgcc\.a\(([^)]*)\) '
        r'Ignoring the definition in libgcc\.a\(([^)]*)\)')
    for block in blocks[1:]:
        text = ' '.join(line.lstrip('#').strip() for line in block.splitlines())
        match = pattern.fullmatch(text.strip())
        if (match is None or winners.get(match[1]) != match[2]
                or match[3].strip() != match[4].strip()
                or match[3].strip().removesuffix('/') not in definitions.get(match[1], ())):
            return False
    return True
