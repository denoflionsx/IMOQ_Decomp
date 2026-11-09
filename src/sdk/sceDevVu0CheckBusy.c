#include "libdev.h"

typedef struct {
    /* 0x000 */ float vf[32][4] __attribute__((aligned(16)));
    /* 0x200 */ unsigned int status;
    /* 0x204 */ unsigned int mac;
    /* 0x208 */ unsigned int clip;
    /* 0x20C */ unsigned int r;
    /* 0x210 */ unsigned int i;
    /* 0x214 */ unsigned int q;
    /* 0x218 */ unsigned short vi[16];
} Vu0Condition; /* size 0x240 */

#define READ_VI(reg) read_vi##reg()
#define WRITE_VI(reg, value) write_vi##reg(value)
#define VI_ACCESS(reg) \
    static __inline__ unsigned int read_vi##reg(void) \
    { \
        unsigned int value; \
        __asm__ volatile("cfc2 %0,$" #reg : "=r"(value)); \
        return value; \
    } \
    static __inline__ void write_vi##reg(unsigned int value) \
    { \
        __asm__ volatile("ctc2 %0,$" #reg : : "r"(value)); \
    }

VI_ACCESS(0)
VI_ACCESS(1)
VI_ACCESS(2)
VI_ACCESS(3)
VI_ACCESS(4)
VI_ACCESS(5)
VI_ACCESS(6)
VI_ACCESS(7)
VI_ACCESS(8)
VI_ACCESS(9)
VI_ACCESS(10)
VI_ACCESS(11)
VI_ACCESS(12)
VI_ACCESS(13)
VI_ACCESS(14)
VI_ACCESS(15)
VI_ACCESS(16)
VI_ACCESS(17)
VI_ACCESS(18)
VI_ACCESS(20)
VI_ACCESS(21)
VI_ACCESS(22)
VI_ACCESS(26)
VI_ACCESS(27)
VI_ACCESS(28)
VI_ACCESS(29)

int sceDevVu0Sync(void);
unsigned short sceDevVu0GetTpc(void);
void sceDevVu0Exec(unsigned short tpc);

int sceDevVu0CheckBusy(void)
{
    return (READ_VI(29) & 15) == 1;
}

void sceDevVu0Reset(void)
{
    WRITE_VI(28, READ_VI(28) | 2);
}

int sceDevVu0Pause(void)
{
    int result = 0;

    switch (sceDevVu0Sync()) {
    case 1:
    case 2:
        break;
    case 4:
        WRITE_VI(28, READ_VI(28) | 1);
        // fallthrough
    case 0:
    case 3:
        result = 1;
        break;
    }
    return result;
}

int sceDevVu0Continue(void)
{
    int result = 0;
    int status = sceDevVu0Sync();

    if (status < 4) {
        if (status > 0) {
            sceDevVu0Exec(sceDevVu0GetTpc());
            result = 1;
        }
    }
    return result;
}

void sceDevVu0PutDBit(int value)
{
    unsigned int control = READ_VI(28);

    if (value == 1) {
        control |= 4;
    }
    else {
        control &= ~4;
    }
    WRITE_VI(28, control);
}

void sceDevVu0PutTBit(int value)
{
    unsigned int control = READ_VI(28);

    if (value == 1) {
        control |= 8;
    }
    else {
        control &= ~8;
    }
    WRITE_VI(28, control);
}

int sceDevVu0GetDBit(void)
{
    return (READ_VI(28) >> 2) & 1;
}

int sceDevVu0GetTBit(void)
{
    return (READ_VI(28) >> 3) & 1;
}

int sceDevVu0Sync(void)
{
    unsigned int status = READ_VI(29);

    if (status & 2) {
        return 1;
    }
    if (status & 4) {
        return 2;
    }
    if (status & 8) {
        return 3;
    }
    return (status & 1) * 4;
}

void sceDevVu0Exec(unsigned short tpc)
{
    WRITE_VI(27, tpc);
    __asm__ volatile("vcallmsr vi27");
}

unsigned short sceDevVu0GetTpc(void)
{
    return READ_VI(26);
}

int sceDevVu0GetCnd(Vu0Condition* cnd)
{
    if (sceDevVu0CheckBusy()) {
        return 0;
    }
    // The retail getter leaves the vector-register area unchanged.
    cnd->status = READ_VI(16);
    cnd->mac = READ_VI(17);
    cnd->clip = READ_VI(18);
    cnd->r = READ_VI(20);
    cnd->i = READ_VI(21);
    cnd->q = READ_VI(22);
    cnd->vi[0] = READ_VI(0);
    cnd->vi[1] = READ_VI(1);
    cnd->vi[2] = READ_VI(2);
    cnd->vi[3] = READ_VI(3);
    cnd->vi[4] = READ_VI(4);
    cnd->vi[5] = READ_VI(5);
    cnd->vi[6] = READ_VI(6);
    cnd->vi[7] = READ_VI(7);
    cnd->vi[8] = READ_VI(8);
    cnd->vi[9] = READ_VI(9);
    cnd->vi[10] = READ_VI(10);
    cnd->vi[11] = READ_VI(11);
    cnd->vi[12] = READ_VI(12);
    cnd->vi[13] = READ_VI(13);
    cnd->vi[14] = READ_VI(14);
    cnd->vi[15] = READ_VI(15);
    return 1;
}

int sceDevVu0PutCnd(const Vu0Condition* cnd)
{
    if (sceDevVu0CheckBusy()) {
        return 0;
    }
    __asm__ volatile(
        "lqc2 vf0,0x0(%0)\n\t"
        "lqc2 vf1,0x10(%0)\n\t"
        "lqc2 vf2,0x20(%0)\n\t"
        "lqc2 vf3,0x30(%0)\n\t"
        "lqc2 vf4,0x40(%0)\n\t"
        "lqc2 vf5,0x50(%0)\n\t"
        "lqc2 vf6,0x60(%0)\n\t"
        "lqc2 vf7,0x70(%0)\n\t"
        "lqc2 vf8,0x80(%0)\n\t"
        "lqc2 vf9,0x90(%0)\n\t"
        "lqc2 vf10,0xA0(%0)\n\t"
        "lqc2 vf11,0xB0(%0)\n\t"
        "lqc2 vf12,0xC0(%0)\n\t"
        "lqc2 vf13,0xD0(%0)\n\t"
        "lqc2 vf14,0xE0(%0)\n\t"
        "lqc2 vf15,0xF0(%0)\n\t"
        "lqc2 vf16,0x100(%0)\n\t"
        "lqc2 vf17,0x110(%0)\n\t"
        "lqc2 vf18,0x120(%0)\n\t"
        "lqc2 vf19,0x130(%0)\n\t"
        "lqc2 vf20,0x140(%0)\n\t"
        "lqc2 vf21,0x150(%0)\n\t"
        "lqc2 vf22,0x160(%0)\n\t"
        "lqc2 vf23,0x170(%0)\n\t"
        "lqc2 vf24,0x180(%0)\n\t"
        "lqc2 vf25,0x190(%0)\n\t"
        "lqc2 vf26,0x1A0(%0)\n\t"
        "lqc2 vf27,0x1B0(%0)\n\t"
        "lqc2 vf28,0x1C0(%0)\n\t"
        "lqc2 vf29,0x1D0(%0)\n\t"
        "lqc2 vf30,0x1E0(%0)\n\t"
        "lqc2 vf31,0x1F0(%0)\n\t"
        :
        : "r"(cnd->vf)
        : "memory"
    );
    WRITE_VI(16, cnd->status);
    WRITE_VI(17, cnd->mac);
    WRITE_VI(18, cnd->clip);
    WRITE_VI(20, cnd->r);
    WRITE_VI(21, cnd->i);
    WRITE_VI(22, cnd->q);
    WRITE_VI(0, cnd->vi[0]);
    WRITE_VI(1, cnd->vi[1]);
    WRITE_VI(2, cnd->vi[2]);
    WRITE_VI(3, cnd->vi[3]);
    WRITE_VI(4, cnd->vi[4]);
    WRITE_VI(5, cnd->vi[5]);
    WRITE_VI(6, cnd->vi[6]);
    WRITE_VI(7, cnd->vi[7]);
    WRITE_VI(8, cnd->vi[8]);
    WRITE_VI(9, cnd->vi[9]);
    WRITE_VI(10, cnd->vi[10]);
    WRITE_VI(11, cnd->vi[11]);
    WRITE_VI(12, cnd->vi[12]);
    WRITE_VI(13, cnd->vi[13]);
    WRITE_VI(14, cnd->vi[14]);
    WRITE_VI(15, cnd->vi[15]);
    return 1;
}
