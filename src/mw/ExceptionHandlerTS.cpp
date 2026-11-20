#include "ExceptionHandler.h"

struct ImageExceptionTable {
    ExceptionTableIndex* ets;
    ExceptionTableIndex* ete;
};

static const int MAX_IMAGE = 10;
ImageExceptionTable imgtable[MAX_IMAGE] = { 0 };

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

int _RegisterExceptionTables(void* ets, void* ete)
{
    int index;

    for (index = 0; index < MAX_IMAGE; index++) {
        if (imgtable[index].ets == 0) {
            imgtable[index].ets = static_cast<ExceptionTableIndex*>(ets);
            imgtable[index].ete = static_cast<ExceptionTableIndex*>(ete);
            imgtable[index].ete--;
            return index;
        }
    }

    return -1;
}

void _UnRegisterExceptionTables(int exix)
{
    imgtable[exix].ets = imgtable[exix].ete = 0;
}

int __FindExceptionTable(ExceptionInfo* info, char* pc)
{
    info->begin = reinterpret_cast<ExceptionTableIndex*>(__exception_table_start__);
    info->end = reinterpret_cast<ExceptionTableIndex*>(__exception_table_end__);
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
#ifdef __MWERKS__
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
#else
// The arguments are still in a0-a2: nothing precedes the assembly
void __TransferControl(ThrowContext* context, ExceptionInfo* info, char* address)
{
    __asm__ volatile(
        ".set push\n\t"
        ".set noreorder\n\t"
        "lq $16, 0x120($4)\n\t"
        "lq $17, 0x130($4)\n\t"
        "lq $18, 0x140($4)\n\t"
        "lq $19, 0x150($4)\n\t"
        "lq $20, 0x160($4)\n\t"
        "lq $21, 0x170($4)\n\t"
        "lq $22, 0x180($4)\n\t"
        "lq $23, 0x190($4)\n\t"
        "lq $30, 0x200($4)\n\t"
        "lwc1 $f20, 0x288($4)\n\t"
        "lwc1 $f21, 0x28C($4)\n\t"
        "lwc1 $f22, 0x290($4)\n\t"
        "lwc1 $f23, 0x294($4)\n\t"
        "lwc1 $f24, 0x298($4)\n\t"
        "lwc1 $f25, 0x29C($4)\n\t"
        "lwc1 $f26, 0x2A0($4)\n\t"
        "lwc1 $f27, 0x2A4($4)\n\t"
        "lwc1 $f28, 0x2A8($4)\n\t"
        "lwc1 $f29, 0x2AC($4)\n\t"
        "lwc1 $f30, 0x2B0($4)\n\t"
        "lwc1 $f31, 0x2B4($4)\n\t"
        "lw $29, 0x1C($4)\n\t"
        "lw $2, 0x224($4)\n\t"
        "jr $6\n\t"
        "sub $29, $29, $2\n\t"
        ".set pop"
    );
}
#endif

// Builds a ThrowContext on its frame; never returns
#ifdef __MWERKS__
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
#else
// The arguments are still in a0-a2: nothing precedes the assembly
void __throw(char* throwtype, void* location, void* dtor)
{
    __asm__ volatile(
        ".set push\n\t"
        ".set noreorder\n\t"
        "paddub $2, $29, $0\n\t"
        "addiu $29, $29, -0x2C0\n\t"
        "sq $16, 0x120($29)\n\t"
        "sq $17, 0x130($29)\n\t"
        "sq $18, 0x140($29)\n\t"
        "sq $19, 0x150($29)\n\t"
        "sq $20, 0x160($29)\n\t"
        "sq $21, 0x170($29)\n\t"
        "sq $22, 0x180($29)\n\t"
        "sq $23, 0x190($29)\n\t"
        "sq $30, 0x200($29)\n\t"
        "swc1 $f20, 0x288($29)\n\t"
        "swc1 $f21, 0x28C($29)\n\t"
        "swc1 $f22, 0x290($29)\n\t"
        "swc1 $f23, 0x294($29)\n\t"
        "swc1 $f24, 0x298($29)\n\t"
        "swc1 $f25, 0x29C($29)\n\t"
        "swc1 $f26, 0x2A0($29)\n\t"
        "swc1 $f27, 0x2A4($29)\n\t"
        "swc1 $f28, 0x2A8($29)\n\t"
        "swc1 $f29, 0x2AC($29)\n\t"
        "swc1 $f30, 0x2B0($29)\n\t"
        "swc1 $f31, 0x2B4($29)\n\t"
        "sw $2, 0x14($29)\n\t"
        "sw $2, 0x1C($29)\n\t"
        "sw $31, 0x10($29)\n\t"
        "sw $4, 0x0($29)\n\t"
        "sw $5, 0x4($29)\n\t"
        "sw $6, 0x8($29)\n\t"
        "jal %0\n\t"
        "paddub $4, $29, $0\n\t"
        ".set pop"
        :
        : "i"(__ThrowHandler)
    );
}
#endif
