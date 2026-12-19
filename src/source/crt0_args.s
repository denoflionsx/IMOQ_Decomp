# The program's argument block, apart from the rest of crt0 because it is linked after the game's own .bss.
# SetupThread writes the argument count, pointers and string data to it.

.equ MAX_ARGS, 16
.equ MAX_ARGLEN, 256

.bss
.balign 128
.global _args
_args:
    .space 4
    .space MAX_ARGS * 4
    .space MAX_ARGLEN
