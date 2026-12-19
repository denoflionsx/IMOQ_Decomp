#include "eekernel.h"

extern int _DisableIntc(int cause);
extern int _EnableIntc(int cause);
extern int _DisableDmac(int channel);
extern int _EnableDmac(int channel);
extern int _iEnableIntc(int cause);
extern int _iDisableIntc(int cause);
extern int _iEnableDmac(int channel);
extern int _iDisableDmac(int channel);

int QueryIntrContext(void)
{
    int status;

    __asm__ volatile("mfc0 %0,$12" : "=r"(status));
    return (status ^ 1) & 1;
}

int DisableIntc(int cause)
{
    int enabled;
    int result;

    __asm__ volatile("mfc0 %0,$12" : "=r"(enabled));
    enabled &= 0x10000;
    if (enabled) {
        DIntr();
    }

    result = _DisableIntc(cause);
    __asm__ volatile("sync" : : : "memory");
    if (enabled) {
        EIntr();
    }

    return result;
}

int EnableIntc(int cause)
{
    int enabled;
    int result;

    __asm__ volatile("mfc0 %0,$12" : "=r"(enabled));
    enabled &= 0x10000;
    if (enabled) {
        DIntr();
    }

    result = _EnableIntc(cause);
    __asm__ volatile("sync" : : : "memory");
    if (enabled) {
        EIntr();
    }

    return result;
}

int DisableDmac(int channel)
{
    int enabled;
    int result;

    __asm__ volatile("mfc0 %0,$12" : "=r"(enabled));
    enabled &= 0x10000;
    if (enabled) {
        DIntr();
    }

    result = _DisableDmac(channel);
    __asm__ volatile("sync" : : : "memory");
    if (enabled) {
        EIntr();
    }

    return result;
}

int EnableDmac(int channel)
{
    int enabled;
    int result;

    __asm__ volatile("mfc0 %0,$12" : "=r"(enabled));
    enabled &= 0x10000;
    if (enabled) {
        DIntr();
    }

    result = _EnableDmac(channel);
    __asm__ volatile("sync" : : : "memory");
    if (enabled) {
        EIntr();
    }

    return result;
}

int iEnableIntc(int cause)
{
    int result = _iEnableIntc(cause);

    __asm__ volatile("sync" : : : "memory");
    return result;
}

int iDisableIntc(int cause)
{
    int result = _iDisableIntc(cause);

    __asm__ volatile("sync" : : : "memory");
    return result;
}

int iEnableDmac(int channel)
{
    int result = _iEnableDmac(channel);

    __asm__ volatile("sync" : : : "memory");
    return result;
}

int iDisableDmac(int channel)
{
    int result = _iDisableDmac(channel);

    __asm__ volatile("sync" : : : "memory");
    return result;
}
