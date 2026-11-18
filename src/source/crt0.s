# R5900 process entry and thread exit for the EE kernel.

.set noat
.set noreorder

.equ SYSCALL_SETUP_THREAD, 0x3C
.equ SYSCALL_SETUP_HEAP, 0x3D
.equ SYSCALL_EXIT_THREAD, 0x23

# SetupThread supplies argc followed by the argv pointers in this block.
.bss
.balign 128
.global _args
.type _args, @object
_args:
    .space 0x150
.size _args, . - _args

.text
.balign 16
.global ENTRYPOINT
.global _start
.extern _InitSys
.extern FlushCache

.type ENTRYPOINT, @function
.extern main
.extern Exit

# The ELF entry point is eight bytes into the text section.
# ENTRYPOINT is the link name and _start is the SDK name.

    nop
    nop

.balign 8
ENTRYPOINT:
_start:
    # Clear BSS a quadword at a time. _end is the linker's heap origin.

    lui v0, %hi(heapTop__6ccHeap)
    lui v1, %hi(_end)
    addiu v0, v0, %lo(heapTop__6ccHeap)
    addiu v1, v1, %lo(_end)
.Lclear_bss:
    sq zero, 0(v0)
    nop
    sltu $1, v0, v1
    nop
    nop
    bnez $1, .Lclear_bss
    addiu v0, v0, 16

    # SetupThread(gp, -1, stack_size, args, root) returns the initial sp.
    # The fifth argument is in t0 under the EE ABI.

    lui a0, %hi(_gp)
    lui a1, 0
    lui a2, %hi(_stack_size)
    lui a3, %hi(_args)
    lui t0, %hi(_root)
    addiu a0, a0, %lo(_gp)
    addiu a1, a1, -1
    addiu a2, a2, %lo(_stack_size)
    addiu a3, a3, %lo(_args)
    addiu t0, t0, %lo(_root)
    or gp, a0, zero
    addiu v1, zero, SYSCALL_SETUP_THREAD
    syscall
    or sp, v0, zero

    # SetupHeap starts at the end of the loaded program.
    # A size of -1 lets the kernel select the upper bound.

    lui a0, %hi(_end)
    lui a1, 0
    addiu a0, a0, %lo(_end)
    addiu a1, a1, -1
    addiu v1, zero, SYSCALL_SETUP_HEAP
    syscall

    # Initialize the SDK before enabling interrupts.
    # _InitSys installs the kernel services used by the runtime.

    jal _InitSys
    nop

    # FlushCache(0) writes back the data cache.
    # Interrupts are enabled after it returns.

    jal FlushCache
    or a0, zero, zero

    # The loader's argument block is live once SetupThread returns.
    # main takes argc in a0 and the address of argv in a1.

    ei
    lui v0, %hi(_args)
    addiu v0, v0, %lo(_args)
    lw a0, 0(v0)
    jal main
    addiu a1, v0, 4

    j Exit
    or a0, v0, zero
.size ENTRYPOINT, . - ENTRYPOINT

# _exit discards its argument and exits with status zero.
.balign 8
.global _exit
.type _exit, @function
_exit:
    j Exit
    or a0, zero, zero
.size _exit, . - _exit

.global _root
.type _root, @function
_root:
    addiu v1, zero, SYSCALL_EXIT_THREAD
    syscall
.size _root, . - _root
