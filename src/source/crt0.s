# R5900 process entry and thread exit for the EE kernel.

.set noat
.set noreorder

.equ SYSCALL_SETUP_THREAD, 0x3C
.equ SYSCALL_SETUP_HEAP, 0x3D
.equ SYSCALL_EXIT_THREAD, 0x23

.extern _fbss
.extern _end
.extern _gp
.extern _stack_size
.extern _args

.text
.balign 16
.global ENTRYPOINT
.global _start
.extern _InitSys
.extern FlushCache

# Process entry and exit services.
.extern main
.extern Exit

# The ELF entry point is eight bytes into the text section.
# ENTRYPOINT is the link name and _start is the SDK name.

    nop
    nop

.balign 8
ENTRYPOINT:
_start:
    # Clear every register; the loader leaves its own values in them.

    padduw $1, zero, zero
    padduw v0, zero, zero
    padduw v1, zero, zero
    padduw a0, zero, zero
    padduw a1, zero, zero
    padduw a2, zero, zero
    padduw a3, zero, zero
    padduw t0, zero, zero
    padduw t1, zero, zero
    padduw t2, zero, zero
    padduw t3, zero, zero
    padduw t4, zero, zero
    padduw t5, zero, zero
    padduw t6, zero, zero
    padduw t7, zero, zero
    padduw s0, zero, zero
    padduw s1, zero, zero
    padduw s2, zero, zero
    padduw s3, zero, zero
    padduw s4, zero, zero
    padduw s5, zero, zero
    padduw s6, zero, zero
    padduw s7, zero, zero
    padduw t8, zero, zero
    padduw t9, zero, zero
    padduw gp, zero, zero
    padduw sp, zero, zero
    padduw $30, zero, zero
    padduw ra, zero, zero
    mthi zero
    mthi1 zero
    mtlo zero
    mtlo1 zero
    mtsah zero, 0
    mtc1 zero, $f0
    mtc1 zero, $f1
    mtc1 zero, $f2
    mtc1 zero, $f3
    mtc1 zero, $f4
    mtc1 zero, $f5
    mtc1 zero, $f6
    mtc1 zero, $f7
    mtc1 zero, $f8
    mtc1 zero, $f9
    mtc1 zero, $f10
    mtc1 zero, $f11
    mtc1 zero, $f12
    mtc1 zero, $f13
    mtc1 zero, $f14
    mtc1 zero, $f15
    mtc1 zero, $f16
    mtc1 zero, $f17
    mtc1 zero, $f18
    mtc1 zero, $f19
    mtc1 zero, $f20
    mtc1 zero, $f21
    mtc1 zero, $f22
    mtc1 zero, $f23
    mtc1 zero, $f24
    mtc1 zero, $f25
    mtc1 zero, $f26
    mtc1 zero, $f27
    mtc1 zero, $f28
    mtc1 zero, $f29
    mtc1 zero, $f30
    mtc1 zero, $f31
    adda.s $f0, $f1
    sync.p
    ctc1 zero, $31

    # Clear BSS a quadword at a time. _end is the linker's heap origin.

    lui v0, %hi(_fbss)
    lui v1, %hi(_end)
    addiu v0, v0, %lo(_fbss)
    addiu v1, v1, %lo(_end)
.Lclear_bss:
    sq zero, 0(v0)
    nop
    sltu $1, v0, v1
    nop
    nop
    bnez $1, .Lclear_bss
    addiu v0, v0, 16

    # SetupThread(gp, stack, stack_size, args, root) returns the initial sp.
    # The fifth argument is in t0 under the EE ABI.

    lui a0, %hi(_gp)
    lui a1, %hi(_stack)
    lui a2, %hi(_stack_size)
    lui a3, %hi(_args)
    lui t0, %hi(_root)
    addiu a0, a0, %lo(_gp)
    addiu a1, a1, %lo(_stack)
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
    lui a1, %hi(_heap_size)
    addiu a0, a0, %lo(_end)
    addiu a1, a1, %lo(_heap_size)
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

# _exit discards its argument and exits with status zero.

.balign 8
.global _exit

_exit:
    j Exit
    or a0, zero, zero

# The kernel enters this callback when the initial thread returns.
.balign 8

_root:
    addiu v1, zero, SYSCALL_EXIT_THREAD
    syscall
