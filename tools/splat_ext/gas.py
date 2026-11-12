"""Original GNU assembly units, preprocessed and assembled by a pinned EE GCC toolchain."""
from splat.segtypes.common.asm import CommonSegAsm
from splat.util import options


class PS2SegGas(CommonSegAsm):
    def out_path(self):
        # Link the object built from src/<name>.S; Splat writes only the reference disassembly.
        return options.opts.src_path / self.dir / f'{self.name}.S'

    def split(self, rom_bytes):
        if self.rom_start != self.rom_end:
            self.split_as_asm_file(self.asm_out_path())
