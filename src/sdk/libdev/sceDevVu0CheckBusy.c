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
    __asm__ volatile("vcallmsr $vi27");
}

unsigned short sceDevVu0GetTpc(void)
{
    return READ_VI(26);
}

int sceDevVu0GetCnd(Vu0Condition* cnd)
{
    unsigned int value;

    if (sceDevVu0CheckBusy()) {
        return 0;
    }

    // Retail leaves cnd->vf unwritten
    __asm__("cfc2 %0,$16" : "=r"(value));
    cnd->status = value;
    __asm__("cfc2 %0,$17" : "=r"(value));
    cnd->mac = value;
    __asm__("cfc2 %0,$18" : "=r"(value));
    cnd->clip = value;
    __asm__("cfc2 %0,$20" : "=r"(value));
    cnd->r = value;
    __asm__("cfc2 %0,$21" : "=r"(value));
    cnd->i = value;
    __asm__("cfc2 %0,$22" : "=r"(value));
    cnd->q = value;
    __asm__("cfc2 %0,$0" : "=r"(value));
    cnd->vi[0] = value;
    __asm__("cfc2 %0,$1" : "=r"(value));
    cnd->vi[1] = value;
    __asm__("cfc2 %0,$2" : "=r"(value));
    cnd->vi[2] = value;
    __asm__("cfc2 %0,$3" : "=r"(value));
    cnd->vi[3] = value;
    __asm__("cfc2 %0,$4" : "=r"(value));
    cnd->vi[4] = value;
    __asm__("cfc2 %0,$5" : "=r"(value));
    cnd->vi[5] = value;
    __asm__("cfc2 %0,$6" : "=r"(value));
    cnd->vi[6] = value;
    __asm__("cfc2 %0,$7" : "=r"(value));
    cnd->vi[7] = value;
    __asm__("cfc2 %0,$8" : "=r"(value));
    cnd->vi[8] = value;
    __asm__("cfc2 %0,$9" : "=r"(value));
    cnd->vi[9] = value;
    __asm__("cfc2 %0,$10" : "=r"(value));
    cnd->vi[10] = value;
    __asm__("cfc2 %0,$11" : "=r"(value));
    cnd->vi[11] = value;
    __asm__("cfc2 %0,$12" : "=r"(value));
    cnd->vi[12] = value;
    __asm__("cfc2 %0,$13" : "=r"(value));
    cnd->vi[13] = value;
    __asm__("cfc2 %0,$14" : "=r"(value));
    cnd->vi[14] = value;
    __asm__("cfc2 %0,$15" : "=r"(value));
    cnd->vi[15] = value;
    return 1;
}

int sceDevVu0PutCnd(const Vu0Condition* cnd)
{
    unsigned int value;

    const float (*vf)[4] = cnd->vf;

    if (sceDevVu0CheckBusy()) {
        return 0;
    }

    __asm__ volatile("lqc2 $vf0,0x0(%0)" : : "r"(vf) : "memory");
    __asm__ volatile("lqc2 $vf1,0x10(%0)" : : "r"(vf) : "memory");
    __asm__ volatile("lqc2 $vf2,0x20(%0)" : : "r"(vf) : "memory");
    __asm__ volatile("lqc2 $vf3,0x30(%0)" : : "r"(vf) : "memory");
    __asm__ volatile("lqc2 $vf4,0x40(%0)" : : "r"(vf) : "memory");
    __asm__ volatile("lqc2 $vf5,0x50(%0)" : : "r"(vf) : "memory");
    __asm__ volatile("lqc2 $vf6,0x60(%0)" : : "r"(vf) : "memory");
    __asm__ volatile("lqc2 $vf7,0x70(%0)" : : "r"(vf) : "memory");
    __asm__ volatile("lqc2 $vf8,0x80(%0)" : : "r"(vf) : "memory");
    __asm__ volatile("lqc2 $vf9,0x90(%0)" : : "r"(vf) : "memory");
    __asm__ volatile("lqc2 $vf10,0xA0(%0)" : : "r"(vf) : "memory");
    __asm__ volatile("lqc2 $vf11,0xB0(%0)" : : "r"(vf) : "memory");
    __asm__ volatile("lqc2 $vf12,0xC0(%0)" : : "r"(vf) : "memory");
    __asm__ volatile("lqc2 $vf13,0xD0(%0)" : : "r"(vf) : "memory");
    __asm__ volatile("lqc2 $vf14,0xE0(%0)" : : "r"(vf) : "memory");
    __asm__ volatile("lqc2 $vf15,0xF0(%0)" : : "r"(vf) : "memory");
    __asm__ volatile("lqc2 $vf16,0x100(%0)" : : "r"(vf) : "memory");
    __asm__ volatile("lqc2 $vf17,0x110(%0)" : : "r"(vf) : "memory");
    __asm__ volatile("lqc2 $vf18,0x120(%0)" : : "r"(vf) : "memory");
    __asm__ volatile("lqc2 $vf19,0x130(%0)" : : "r"(vf) : "memory");
    __asm__ volatile("lqc2 $vf20,0x140(%0)" : : "r"(vf) : "memory");
    __asm__ volatile("lqc2 $vf21,0x150(%0)" : : "r"(vf) : "memory");
    __asm__ volatile("lqc2 $vf22,0x160(%0)" : : "r"(vf) : "memory");
    __asm__ volatile("lqc2 $vf23,0x170(%0)" : : "r"(vf) : "memory");
    __asm__ volatile("lqc2 $vf24,0x180(%0)" : : "r"(vf) : "memory");
    __asm__ volatile("lqc2 $vf25,0x190(%0)" : : "r"(vf) : "memory");
    __asm__ volatile("lqc2 $vf26,0x1A0(%0)" : : "r"(vf) : "memory");
    __asm__ volatile("lqc2 $vf27,0x1B0(%0)" : : "r"(vf) : "memory");
    __asm__ volatile("lqc2 $vf28,0x1C0(%0)" : : "r"(vf) : "memory");
    __asm__ volatile("lqc2 $vf29,0x1D0(%0)" : : "r"(vf) : "memory");
    __asm__ volatile("lqc2 $vf30,0x1E0(%0)" : : "r"(vf) : "memory");
    __asm__ volatile("lqc2 $vf31,0x1F0(%0)" : : "r"(vf) : "memory");
    value = cnd->status;
    __asm__ volatile("ctc2 %0,$16" : : "r"(value));
    value = cnd->mac;
    __asm__ volatile("ctc2 %0,$17" : : "r"(value));
    value = cnd->clip;
    __asm__ volatile("ctc2 %0,$18" : : "r"(value));
    value = cnd->r;
    __asm__ volatile("ctc2 %0,$20" : : "r"(value));
    value = cnd->i;
    __asm__ volatile("ctc2 %0,$21" : : "r"(value));
    value = cnd->q;
    __asm__ volatile("ctc2 %0,$22" : : "r"(value));
    value = cnd->vi[0];
    __asm__ volatile("ctc2 %0,$0" : : "r"(value));
    value = cnd->vi[1];
    __asm__ volatile("ctc2 %0,$1" : : "r"(value));
    value = cnd->vi[2];
    __asm__ volatile("ctc2 %0,$2" : : "r"(value));
    value = cnd->vi[3];
    __asm__ volatile("ctc2 %0,$3" : : "r"(value));
    value = cnd->vi[4];
    __asm__ volatile("ctc2 %0,$4" : : "r"(value));
    value = cnd->vi[5];
    __asm__ volatile("ctc2 %0,$5" : : "r"(value));
    value = cnd->vi[6];
    __asm__ volatile("ctc2 %0,$6" : : "r"(value));
    value = cnd->vi[7];
    __asm__ volatile("ctc2 %0,$7" : : "r"(value));
    value = cnd->vi[8];
    __asm__ volatile("ctc2 %0,$8" : : "r"(value));
    value = cnd->vi[9];
    __asm__ volatile("ctc2 %0,$9" : : "r"(value));
    value = cnd->vi[10];
    __asm__ volatile("ctc2 %0,$10" : : "r"(value));
    value = cnd->vi[11];
    __asm__ volatile("ctc2 %0,$11" : : "r"(value));
    value = cnd->vi[12];
    __asm__ volatile("ctc2 %0,$12" : : "r"(value));
    value = cnd->vi[13];
    __asm__ volatile("ctc2 %0,$13" : : "r"(value));
    value = cnd->vi[14];
    __asm__ volatile("ctc2 %0,$14" : : "r"(value));
    value = cnd->vi[15];
    __asm__ volatile("ctc2 %0,$15" : : "r"(value));
    return 1;
}
