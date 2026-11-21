# Period integer libgcc source

EE GCC compiles this source ten times, selecting one runtime module each time.
When Linux user and mount namespaces are available, the native build stages the
source under the recorded SDK path `/usr/local/sce/ee/gcc` in a private mount.
The fallback compiles in this directory. ECOFF records that working directory.

## Sources and license

`libgcc2.c`, `libgcc2.h` and `longlong.h` come from the October 3, 2000 GCC
tree, before the October 6 extraction of `__clz_tab` into a separate module.
The November 6 compiler headers supply the `BImode` and `V16QImode`
definitions that appear in the SDK's ECOFF records.
[October 3 runtime](https://github.com/gcc-mirror/gcc/tree/7e51098e709b1248a2334b7a19b6d27e6ce88cfc/gcc)
and [November 6 headers](https://github.com/gcc-mirror/gcc/tree/f34c06e547edb048d9c5be8a2c019027da03da5f/gcc).

Sony target configuration headers are from the original
`SCE Tool-Libs 2.4.2 - DTL-S2324_broken.zip`, member prefix
`tool_chain/tool_chain-2.96-ee-001003-1.src/sce/ee/gcc/src/gcc/config/`.
The SDK's configure script identifies the ordinary `--target=ee` build and
`/usr/local/sce/ee/gcc` prefix. `tconfig.h` and `tm.h` express the generated
configuration's header includes. The imported sources retain their notices
and the runtime's linking exception. [GPL version 2](../../../../../licenses/GPL-2.0.txt).

## Current-compiler adaptations

`libgcc2.h` has an earlier conditional static
`__clz_tab` declaration for the modules that actually define it. This makes the
existing later extern declaration inherit the correct internal linkage under
current GCC. `longlong.h` escapes a literal newline/tab in an inactive legacy
platform assembler string so current GCC can lex the original header cleanly.
The runtime implementation in `libgcc2.c` is the original file.

For the current GNU build, `ee-libgcc-target.h` states the actual little-endian
R5900 EABI sizes without importing compiler-backend structures. The native
archival profile uses the historical target headers, whose declarations are
also recorded in original ECOFF. The current compiler uses the period header's
published `NO_ASM` generic arithmetic path, avoiding obsolete LO/HI constraints.
Both profiles expose the same SI/DI/SF/DF runtime ABI and external dependencies.

The DTL-S13010 assembler preserves the floating-point comparison hazard NOP
and branch-target alignment in `__fixsfdi`. With the SDK working directory,
all 68 text bytes and 7,440 ECOFF bytes match the archive. The empty
`.rela.text` section in the SDK accounts for the 52-byte packaging difference.
The other nine native objects match their archive members in full.
