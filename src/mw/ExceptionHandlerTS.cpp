#include "ExceptionHandler.h"

char* __PopStackFrame(ThrowContext* context, ExceptionInfo* info)
{
    ulong regOffset = context->registers.regOffset;
    int hasFloats = *info->unwind & 0x40;
    ulong frameSize = context->registers.frameSize;
    ulong regCount = context->registers.regCount;
    u_long128* registers;
    int i;
    ulong fpCount;
    unsigned int* floats;
    char* pc;

    if (hasFloats) {
        fpCount = context->registers.fpCount;
        floats = (unsigned int*)(context->frame + (int)regOffset + (int)((fpCount * 4 + 15) & ~(ulong)15));
        registers = (u_long128*)((ulong)floats + regCount * 16);
    }
    else {
        registers = (u_long128*)(context->frame + (int)regOffset + (int)(regCount * 16));
    }

    if (context->registers.usesFp) {
        registers++;
    }

    pc = *(char**)registers;
    if (context->registers.usesFp) {
        context->registers.regs[30] = *--registers;
    }
    else if (regCount == 9) {
        context->registers.regs[30] = *--registers;
        regCount--;
    }

    registers -= regCount;
    for (i = 0; i < regCount; i++) {
        context->registers.regs[16 + i] = *registers++;
    }

    context->sp = context->frame + (int)frameSize;
    if (hasFloats) {
        floats -= fpCount;
        for (i = 0; i < fpCount; i++) {
            context->registers.fpregs[20 + i] = *floats++;
        }
    }

    return pc;
}

void __SetupFrameInfo(ThrowContext* context, ExceptionInfo* info)
{
    char* data = info->unwind;
    int hasFloats = *data & 0x40;

    context->registers.usesFp = *data & 0x20;
    context->registers.flags10 = *data & 0x10;
    context->registers.regCount = *data & 15;
    data = __DecodeUnsignedNumber(data + 1, &context->registers.frameSize);
    data = __DecodeUnsignedNumber(data, &context->registers.regOffset);
    if (context->registers.usesFp) {
        context->frame = (char*)context->registers.regs[30];
    }
    else {
        context->frame = context->sp;
    }

    if (hasFloats) {
        __DecodeUnsignedNumber(data, &context->registers.fpCount);
    }
    else {
        context->registers.fpCount = 0;
    }
}

int __FindExceptionTable(ExceptionInfo* info, char* pc)
{
    info->begin = __exception_table_start__;
    info->end = __exception_table_end__;
    return 1;
}

char* __SkipUnwindInfo(char* data)
{
    unsigned int value;
    int hasFloats = *data & 0x40;

    data = __DecodeUnsignedNumber(data + 1, &value);
    data = __DecodeUnsignedNumber(data, &value);
    if (hasFloats) {
        data = __DecodeUnsignedNumber(data, &value);
    }

    return data;
}

// Restores the saved registers, then jumps to the handler
asm void __TransferControl(ThrowContext* context, ExceptionInfo* info, char* address)
{
    .set noreorder
    lq s0, 0x120(a0)
    lq s1, 0x130(a0)
    lq s2, 0x140(a0)
    lq s3, 0x150(a0)
    lq s4, 0x160(a0)
    lq s5, 0x170(a0)
    lq s6, 0x180(a0)
    lq s7, 0x190(a0)
    lq fp, 0x200(a0)
    lwc1 f20, 0x288(a0)
    lwc1 f21, 0x28C(a0)
    lwc1 f22, 0x290(a0)
    lwc1 f23, 0x294(a0)
    lwc1 f24, 0x298(a0)
    lwc1 f25, 0x29C(a0)
    lwc1 f26, 0x2A0(a0)
    lwc1 f27, 0x2A4(a0)
    lwc1 f28, 0x2A8(a0)
    lwc1 f29, 0x2AC(a0)
    lwc1 f30, 0x2B0(a0)
    lwc1 f31, 0x2B4(a0)
    lw sp, 0x1C(a0)
    lw v0, 0x224(a0)
    jr a2
    sub sp, sp, v0
}

// Builds a ThrowContext on its frame; never returns
asm void __throw(char* throwtype, void* location, void* dtor)
{
    .set noreorder
    paddub v0, sp, zero
    addiu sp, sp, -0x2C0
    sq s0, 0x120(sp)
    sq s1, 0x130(sp)
    sq s2, 0x140(sp)
    sq s3, 0x150(sp)
    sq s4, 0x160(sp)
    sq s5, 0x170(sp)
    sq s6, 0x180(sp)
    sq s7, 0x190(sp)
    sq fp, 0x200(sp)
    swc1 f20, 0x288(sp)
    swc1 f21, 0x28C(sp)
    swc1 f22, 0x290(sp)
    swc1 f23, 0x294(sp)
    swc1 f24, 0x298(sp)
    swc1 f25, 0x29C(sp)
    swc1 f26, 0x2A0(sp)
    swc1 f27, 0x2A4(sp)
    swc1 f28, 0x2A8(sp)
    swc1 f29, 0x2AC(sp)
    swc1 f30, 0x2B0(sp)
    swc1 f31, 0x2B4(sp)
    sw v0, 0x14(sp)
    sw v0, 0x1C(sp)
    sw ra, 0x10(sp)
    sw a0, 0x0(sp)
    sw a1, 0x4(sp)
    sw a2, 0x8(sp)
    jal __ThrowHandler
    paddub a0, sp, zero
}
