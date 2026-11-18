"""Bitmap assets carried by the VU assembler's text section."""
from splat.segtypes.common.databin import CommonSegDatabin


class PS2SegVubin(CommonSegDatabin):
    def get_linker_section(self):
        return '.vutext'

    def write_asm_contents(self, rom_bytes, file):
        symbol = self.get_symbol(self.vram_start, in_segment=True)
        if symbol is None:
            raise ValueError(f'{self.name}: missing VU asset symbol')
        symbol.defined = True
        # The DVP objects export unsized labels and also carry an empty VU BSS.
        file.write(f'.section .vutext, "ax"\n.balign 16\n.globl {symbol.name}\n{symbol.name}:\n'
                   f'.incbin "{self.bin_path().as_posix()}"\n.section .vubss, "aw", @nobits\n')
