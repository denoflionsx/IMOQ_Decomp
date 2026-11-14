#include "eekernel.h"
#include "eeregs.h"
#include "newlib_stat.h"

#define INTC_STAT ((volatile unsigned int*)0x1000F000)

char __ps2_klibinfo__[16] = "PsIIlibkernl2430";
static int ttyinit __attribute__((section(".data"))) = 0;
extern char _end;

int* __errno(void);
int sceTtyInit(void);
int sceTtyWrite(const void* buf, unsigned int size);
int sceTtyRead(void* buf, unsigned int size);
void SetVSyncFlag(volatile int* flag, volatile ulong* count);
void* EndOfHeap(void);

void sceResetttyinit(void)
{
    ttyinit = 0;
}

void VSync(void)
{
    int enabled = DIntr();

    *INTC_STAT = 4;
    __asm__ volatile("sync" : : : "memory");
    if (enabled) {
        EIntr();
    }

    while (!(*INTC_STAT & 4)) {
    }

    enabled = DIntr();
    *INTC_STAT = 4;
    __asm__ volatile("sync" : : : "memory");
    if (enabled) {
        EIntr();
    }
}

ulong VSync2(void)
{
    // Both are written by the kernel's VSync interrupt
    volatile int flag = 0;
    volatile ulong count;
    int enabled;

    SetVSyncFlag(&flag, &count);
    enabled = DIntr();
    *INTC_STAT = 4;
    __asm__ volatile("sync" : : : "memory");
    if (enabled) {
        EIntr();
    }

    while (!(*INTC_STAT & 4) && !flag) {
    }

    enabled = DIntr();
    *INTC_STAT = 4;
    __asm__ volatile("sync" : : : "memory");
    if (enabled) {
        EIntr();
    }

    return count;
}

int write(int fd, const void* buf, unsigned int size)
{
    if (fd == 1 || fd == 2) {
        if (!ttyinit) {
            if (!sceTtyInit()) {
                return -1;
            }

            ttyinit = 1;
        }

        return sceTtyWrite(buf, size);
    }

    return -1;
}

int read(int fd, void* buf, unsigned int size)
{
    if (fd == 0) {
        if (!ttyinit) {
            if (!sceTtyInit()) {
                return -1;
            }

            ttyinit = 1;
        }

        return sceTtyRead(buf, size);
    }

    return -1;
}

int open(const char* name, int flags, int mode)
{
    *__errno() = 5;
    return -1;
}

int close(int fd)
{
    return -1;
}

int ioctl(int fd, int request, void* arg)
{
    return -1;
}

slong lseek(int fd, slong offset, int whence)
{
    return -1;
}

void* sbrk(int incr)
{
    static char* heap_ptr = &_end;
    char* next;
    char* limit;
    char* previous;
    int enabled;
    int status;

    __asm__ volatile("mfc0 %0,$12" : "=r"(enabled));
    enabled &= 0x10000;

    // Repeat di until EIE reads clear
    if (enabled) {
        do {
            __asm__ volatile("di" : : : "memory");
            __asm__ volatile("sync.p" : : : "memory");
            __asm__ volatile("mfc0 %0,$12" : "=r"(status));
        } while (status & 0x10000);
    }

    next = heap_ptr + incr;
    limit = EndOfHeap();
    if (next > limit) {
        *__errno() = 12;
        if (enabled) {
            __asm__ volatile("ei" : : : "memory");
        }

        previous = (void*)-1;
    }
    else {
        previous = heap_ptr;
        heap_ptr = next;
        if (enabled) {
            __asm__ volatile("ei" : : : "memory");
        }
    }

    return previous;
}

int isatty(int fd)
{
    return 1;
}

int fstat(int fd, struct stat* buf)
{
    buf->st_blksize = 0;
    buf->st_mode = S_IFCHR;
    return 0;
}

int getpid(void)
{
    return 1;
}

int kill(int pid, int sig)
{
    if (pid == 1) {
        Exit(sig);
    }

    return 0;
}

int stat(const char* name, struct stat* buf)
{
    *__errno() = 5;
    return -1;
}

int unlink(const char* name)
{
    *__errno() = 5;
    return -1;
}
