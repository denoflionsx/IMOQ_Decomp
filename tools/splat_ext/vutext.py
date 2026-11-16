"""VU microcode: `.dsm` units, assembled by ee-dvp-as."""
from splat.segtypes.common.textbin import CommonSegTextbin
from splat.util import options


class PS2SegVutext(CommonSegTextbin):
    def get_linker_section(self):
        return '.vutext'

    def out_path(self):
        return options.opts.src_path / self.dir / f'{self.name}.dsm'

    def split(self, rom_bytes):
        # Written by hand; nothing to extract.
        pass
