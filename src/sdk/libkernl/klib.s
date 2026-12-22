.include "macro.inc"

.section .data, "wa"
dlabel __ps2_klibinfo__
.ifdef VERSION_PAL
    .ascii "PsIIlibkernl2550"
.else
.ifdef VERSION_KR
    .ascii "PsIIlibkernl2550"
.else
    .ascii "PsIIlibkernl2430"
.endif
.endif

.set noat
.set noreorder
.section .text, "ax"
.balign 64

# The signed syscall number goes in v1; argument/result registers pass through.
.macro EE_SYSCALL name, number
    glabel \name
    addiu $v1, $zero, \number
    syscall
    jr $ra
    nop
    endlabel \name
.endm

EE_SYSCALL RFU000_FullReset, 0x0
EE_SYSCALL ResetEE, 0x1
EE_SYSCALL SetGsCrt, 0x2
EE_SYSCALL RFU003, 0x3
EE_SYSCALL _Exit, 0x4
EE_SYSCALL RFU005, 0x5
EE_SYSCALL _LoadExecPS2, 0x6
EE_SYSCALL _ExecPS2, 0x7
EE_SYSCALL RFU008, 0x8
EE_SYSCALL RFU009, 0x9
EE_SYSCALL AddSbusIntcHandler, 0xA
EE_SYSCALL RemoveSbusIntcHandler, 0xB
EE_SYSCALL Interrupt2Iop, 0xC
EE_SYSCALL SetVTLBRefillHandler, 0xD
EE_SYSCALL SetVCommonHandler, 0xE
EE_SYSCALL SetVInterruptHandler, 0xF
EE_SYSCALL AddIntcHandler, 0x10
EE_SYSCALL AddIntcHandler2, 0x10
EE_SYSCALL RemoveIntcHandler, 0x11
EE_SYSCALL AddDmacHandler, 0x12
EE_SYSCALL AddDmacHandler2, 0x12
EE_SYSCALL RemoveDmacHandler, 0x13
EE_SYSCALL _EnableIntc, 0x14
EE_SYSCALL _DisableIntc, 0x15
EE_SYSCALL _EnableDmac, 0x16
EE_SYSCALL _DisableDmac, 0x17
# This library uses patched alarm syscall IDs.
EE_SYSCALL SetAlarm, 0xFC
EE_SYSCALL ReleaseAlarm, 0xFD
EE_SYSCALL _iEnableIntc, -0x1A
EE_SYSCALL _iDisableIntc, -0x1B
EE_SYSCALL _iEnableDmac, -0x1C
EE_SYSCALL _iDisableDmac, -0x1D
EE_SYSCALL iSetAlarm, -0xFE
EE_SYSCALL iReleaseAlarm, -0xFF
EE_SYSCALL CreateThread, 0x20
EE_SYSCALL DeleteThread, 0x21
EE_SYSCALL StartThread, 0x22
EE_SYSCALL ExitThread, 0x23
EE_SYSCALL ExitDeleteThread, 0x24
EE_SYSCALL TerminateThread, 0x25
EE_SYSCALL iTerminateThread, -0x26
EE_SYSCALL DisableDispatchThread, 0x27
EE_SYSCALL EnableDispatchThread, 0x28
EE_SYSCALL ChangeThreadPriority, 0x29
EE_SYSCALL iChangeThreadPriority, -0x2A
EE_SYSCALL RotateThreadReadyQueue, 0x2B
EE_SYSCALL _iRotateThreadReadyQueue, -0x2C
EE_SYSCALL ReleaseWaitThread, 0x2D
EE_SYSCALL iReleaseWaitThread, -0x2E
EE_SYSCALL GetThreadId, 0x2F
EE_SYSCALL ReferThreadStatus, 0x30
EE_SYSCALL iReferThreadStatus, -0x31
EE_SYSCALL SleepThread, 0x32
EE_SYSCALL WakeupThread, 0x33
EE_SYSCALL _iWakeupThread, -0x34
EE_SYSCALL CancelWakeupThread, 0x35
EE_SYSCALL iCancelWakeupThread, -0x36
EE_SYSCALL SuspendThread, 0x37
EE_SYSCALL _iSuspendThread, -0x38
EE_SYSCALL ResumeThread, 0x39
EE_SYSCALL iResumeThread, -0x3A
EE_SYSCALL JoinThread, 0x3B
EE_SYSCALL RFU060, 0x3C
EE_SYSCALL RFU061, 0x3D
EE_SYSCALL EndOfHeap, 0x3E
EE_SYSCALL RFU063, 0x3F
EE_SYSCALL CreateSema, 0x40
EE_SYSCALL DeleteSema, 0x41
EE_SYSCALL SignalSema, 0x42
EE_SYSCALL iSignalSema, -0x43
EE_SYSCALL WaitSema, 0x44
EE_SYSCALL PollSema, 0x45
EE_SYSCALL iPollSema, -0x46
EE_SYSCALL ReferSemaStatus, 0x47
EE_SYSCALL iReferSemaStatus, -0x48
EE_SYSCALL RFU073, 0x49
EE_SYSCALL SetOsdConfigParam, 0x4A
EE_SYSCALL GetOsdConfigParam, 0x4B
EE_SYSCALL GetGsHParam, 0x4C
EE_SYSCALL GetGsVParam, 0x4D
EE_SYSCALL SetGsHParam, 0x4E
EE_SYSCALL SetGsVParam, 0x4F
EE_SYSCALL RFU080_CreateEventFlag, 0x50
EE_SYSCALL RFU081_DeleteEventFlag, 0x51
EE_SYSCALL RFU082_SetEventFlag, 0x52
EE_SYSCALL RFU083_iSetEventFlag, -0x53
EE_SYSCALL RFU084_ClearEventFlag, 0x54
EE_SYSCALL RFU085_iClearEventFlag, -0x55
EE_SYSCALL RFU086_WaitEvnetFlag, 0x56
EE_SYSCALL RFU087_PollEvnetFlag, 0x57
EE_SYSCALL RFU088_iPollEvnetFlag, -0x58
EE_SYSCALL RFU089_ReferEventFlagStatus, 0x59
EE_SYSCALL RFU090_iReferEventFlagStatus, -0x5A
EE_SYSCALL RFU091, 0x5B
EE_SYSCALL EnableIntcHandler, 0x5C
EE_SYSCALL iEnableIntcHandler, -0x5C
EE_SYSCALL DisableIntcHandler, 0x5D
EE_SYSCALL iDisableIntcHandler, -0x5D
EE_SYSCALL EnableDmacHandler, 0x5E
EE_SYSCALL iEnableDmacHandler, -0x5E
EE_SYSCALL DisableDmacHandler, 0x5F
EE_SYSCALL iDisableDmacHandler, -0x5F
EE_SYSCALL KSeg0, 0x60
EE_SYSCALL EnableCache, 0x61
EE_SYSCALL DisableCache, 0x62
EE_SYSCALL GetCop0, 0x63
EE_SYSCALL FlushCache, 0x64
EE_SYSCALL CpuConfig, 0x66
EE_SYSCALL iGetCop0, -0x67
EE_SYSCALL iFlushCache, -0x68
EE_SYSCALL iCpuConfig, -0x6A
EE_SYSCALL sceSifStopDma, 0x6B
EE_SYSCALL SetCPUTimerHandler, 0x6C
EE_SYSCALL SetCPUTimer, 0x6D
EE_SYSCALL SetOsdConfigParam2, 0x6E
EE_SYSCALL GetOsdConfigParam2, 0x6F
EE_SYSCALL GsGetIMR, 0x70
EE_SYSCALL iGsGetIMR, -0x70
EE_SYSCALL GsPutIMR, 0x71
EE_SYSCALL iGsPutIMR, -0x71
EE_SYSCALL SetPgifHandler, 0x72
EE_SYSCALL SetVSyncFlag, 0x73
EE_SYSCALL RFU116, 0x74
EE_SYSCALL _print, 0x75
EE_SYSCALL sceSifDmaStat, 0x76
EE_SYSCALL isceSifDmaStat, -0x76
EE_SYSCALL sceSifSetDma, 0x77
EE_SYSCALL isceSifSetDma, -0x77
EE_SYSCALL sceSifSetDChain, 0x78
EE_SYSCALL isceSifSetDChain, -0x78
EE_SYSCALL sceSifSetReg, 0x79
EE_SYSCALL sceSifGetReg, 0x7A
EE_SYSCALL _ExecOSD, 0x7B
EE_SYSCALL Deci2Call, 0x7C
EE_SYSCALL PSMode, 0x7D
EE_SYSCALL MachineType, 0x7E
EE_SYSCALL GetMemorySize, 0x7F
EE_SYSCALL _InitTLB, 0x82
