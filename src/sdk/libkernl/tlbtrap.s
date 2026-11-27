.include "macro.inc"

.set noat
.set noreorder
.section .text, "ax"
.balign 64

.equ SYSCALL_EXIT_TLB_HANDLER, -0x54

# Exception entry cannot use the interrupted stack or clobber unsaved GPRs.
# k0/k1 are reserved. Use numbers for GPRs 8 through 15 because ABI aliases differ.
.macro SAVE_EXCEPTION_CONTEXT
    lui        $k0, %hi(EEREG)
    addiu      $k0, $k0, %lo(EEREG)
    sq         $at, 0x10($k0)
    sq         $v0, 0x20($k0)
    sq         $v1, 0x30($k0)
    sq         $a0, 0x40($k0)
    sq         $a1, 0x50($k0)
    sq         $a2, 0x60($k0)
    sq         $a3, 0x70($k0)
    sq         $8, 0x80($k0)
    sq         $9, 0x90($k0)
    sq         $10, 0xA0($k0)
    sq         $11, 0xB0($k0)
    sq         $12, 0xC0($k0)
    sq         $13, 0xD0($k0)
    sq         $14, 0xE0($k0)
    sq         $15, 0xF0($k0)
    sq         $s0, 0x100($k0)
    sq         $s1, 0x110($k0)
    sq         $s2, 0x120($k0)
    sq         $s3, 0x130($k0)
    sq         $s4, 0x140($k0)
    sq         $s5, 0x150($k0)
    sq         $s6, 0x160($k0)
    sq         $s7, 0x170($k0)
    sq         $t8, 0x180($k0)
    sq         $t9, 0x190($k0)
    sq         $gp, 0x1C0($k0)
    sq         $sp, 0x1D0($k0)
    sq         $fp, 0x1E0($k0)
    sq         $ra, 0x1F0($k0)
    mfhi       $v0
    lui        $at, %hi(EERH0)
    sd         $v0, %lo(EERH0)($at)
    mfhi1      $v0
    lui        $at, %hi(EERH1)
    sd         $v0, %lo(EERH1)($at)
    mflo       $v0
    lui        $at, %hi(EERL0)
    sd         $v0, %lo(EERL0)($at)
    mflo1      $v0
    lui        $at, %hi(EERL1)
    sd         $v0, %lo(EERL1)($at)
    mfsa       $v0
    lui        $at, %hi(EERSA)
    sd         $v0, %lo(EERSA)($at)
.endm

glabel _kTLBException
    SAVE_EXCEPTION_CONTEXT
    mfc0       $a0, $12
    mfc0       $a1, $13
    mfc0       $a2, $14
    mfc0       $a3, $8
    lui        $8, %hi(EEREG)
    addiu      $8, $8, %lo(EEREG)
    lui        $at, %hi(EEEPC)
    sw         $a2, %lo(EEEPC)($at)
    lui        $at, %hi(.Ltlb_dispatch)
    addiu      $at, $at, %lo(.Ltlb_dispatch)
    mtc0       $at, $14
    sync.p
    mfc0       $at, $12
    addiu      $v0, $zero, -0x2
    and        $at, $at, $v0
    mtc0       $at, $12
    sync.p
    eret
dlabel _xlaunch
.Ltlb_dispatch:
    lui        $at, %hi(_kTLBRefillHandler)
    lw         $at, %lo(_kTLBRefillHandler)($at)
    lui        $sp, %hi(hstack)
    jalr       $at
    addiu     $sp, $sp, %lo(hstack)
    addiu      $v1, $zero, SYSCALL_EXIT_TLB_HANDLER
    syscall    0
endlabel _kTLBException
.balign 64

glabel _kExitTLBHandler
    mfc0       $at, $12
    addiu      $k0, $zero, -0x1C
    and        $at, $at, $k0
    mtc0       $at, $12
    sync.p
    lui        $v0, %hi(EEEPC)
    lw         $v0, %lo(EEEPC)($v0)
    mtc0       $v0, $14
    sync.p
    lui        $v0, %hi(EERH0)
    ld         $v0, %lo(EERH0)($v0)
    mthi       $v0
    lui        $v0, %hi(EERH1)
    ld         $v0, %lo(EERH1)($v0)
    mthi1      $v0
    lui        $v0, %hi(EERL0)
    ld         $v0, %lo(EERL0)($v0)
    mtlo       $v0
    lui        $v0, %hi(EERL1)
    ld         $v0, %lo(EERL1)($v0)
    mtlo1      $v0
    lui        $v0, %hi(EERSA)
    ld         $v0, %lo(EERSA)($v0)
    mtsa       $v0
    sync.p
    lui        $k0, %hi(EEREG)
    addiu      $k0, $k0, %lo(EEREG)
    lq         $at, 0x10($k0)
    lq         $v0, 0x20($k0)
    lq         $v1, 0x30($k0)
    lq         $a0, 0x40($k0)
    lq         $a1, 0x50($k0)
    lq         $a2, 0x60($k0)
    lq         $a3, 0x70($k0)
    lq         $8, 0x80($k0)
    lq         $9, 0x90($k0)
    lq         $10, 0xA0($k0)
    lq         $11, 0xB0($k0)
    lq         $12, 0xC0($k0)
    lq         $13, 0xD0($k0)
    lq         $14, 0xE0($k0)
    lq         $15, 0xF0($k0)
    lq         $s0, 0x100($k0)
    lq         $s1, 0x110($k0)
    lq         $s2, 0x120($k0)
    lq         $s3, 0x130($k0)
    lq         $s4, 0x140($k0)
    lq         $s5, 0x150($k0)
    lq         $s6, 0x160($k0)
    lq         $s7, 0x170($k0)
    lq         $t8, 0x180($k0)
    lq         $t9, 0x190($k0)
    lq         $gp, 0x1C0($k0)
    lq         $sp, 0x1D0($k0)
    lq         $fp, 0x1E0($k0)
    lq         $ra, 0x1F0($k0)
    mfc0       $k0, $12
    ori        $k0, $k0, 0x13
    mtc0       $k0, $12
    sync.p
    eret
endlabel _kExitTLBHandler
.balign 64

glabel _kDebugException
    SAVE_EXCEPTION_CONTEXT
    mfc0       $a0, $12
    mfc0       $a1, $13
    mfc0       $a2, $14
    mfc0       $a3, $8
    mfc0       $8, $23
    lui        $9, %hi(EEREG)
    addiu      $9, $9, %lo(EEREG)
    lui        $at, %hi(.Ldebug_dispatch)
    addiu      $at, $at, %lo(.Ldebug_dispatch)
    mtc0       $at, $14
    sync.p
    mfc0       $at, $12
    addiu      $v0, $zero, -0x2
    and        $at, $at, $v0
    mtc0       $at, $12
    sync.p
    eret
.Ldebug_dispatch:
    andi       $v0, $a1, 0x7C
    lui        $at, %hi(_kDebugHandler)
    addu       $at, $at, $v0
    lw         $at, %lo(_kDebugHandler)($at)
    lui        $sp, %hi(hstack)
    jalr       $at
    addiu     $sp, $sp, %lo(hstack)
    break      1023, 1023
endlabel _kDebugException

.section .bss
.balign 64

# The handlers run on their own stack, below the saved context.
    .space 0x1000
hstack:
EEREG:
EER00:
    .space 0x10
EERAT:
    .space 0x10
EERV0:
    .space 0x10
EERV1:
    .space 0x10
EER04:
    .space 0x10
EER05:
    .space 0x10
EER06:
    .space 0x10
EER07:
    .space 0x10
EER08:
    .space 0x10
EER09:
    .space 0x10
EER10:
    .space 0x10
EER11:
    .space 0x10
EER12:
    .space 0x10
EER13:
    .space 0x10
EER14:
    .space 0x10
EER15:
    .space 0x10
EER16:
    .space 0x10
EER17:
    .space 0x10
EER18:
    .space 0x10
EER19:
    .space 0x10
EER20:
    .space 0x10
EER21:
    .space 0x10
EER22:
    .space 0x10
EER23:
    .space 0x10
EER24:
    .space 0x10
EER25:
    .space 0x10
EER26:
    .space 0x10
EER27:
    .space 0x10
EERGP:
    .space 0x10
EERSP:
    .space 0x10
EERFP:
    .space 0x10
EERRA:
    .space 0x10
EERH0:
    .space 0x8
EERH1:
    .space 0x8
EERL0:
    .space 0x8
EERL1:
    .space 0x8
EERSA:
    .space 0x8
EEEPC:
    .space 0x4
