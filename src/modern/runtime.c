// Minimal freestanding C/C++ runtime shims for modern ps2dev GCC 15.2 (N32).
// Integer/double helper routines come directly from GCC's R5900 libgcc.a.

// Hardware single-precision sqrt.s on the R5900 FPU.
float sqrtf(float x)
{
    return __builtin_sqrtf(x);
}

// The PS2 game never exits to an OS, so static destructors never run.
void* __dso_handle = 0;

int __cxa_atexit(void (*func)(void*), void* arg, void* dso)
{
    (void)func;
    (void)arg;
    (void)dso;
    return 0;
}

int __cxa_guard_acquire(long long* guard)
{
    return !*(char*)guard;
}

void __cxa_guard_release(long long* guard)
{
    *(char*)guard = 1;
}

void __cxa_guard_abort(long long* guard)
{
    (void)guard;
}

void __cxa_pure_virtual(void)
{
    __builtin_trap();
}

void __cxa_deleted_virtual(void)
{
    __builtin_trap();
}

#include "stdio.h"
#include "newlib_reent.h"
#include "ee_stdarg.h"

extern int vfprintf(struct __sFILE* fp, const char* fmt, va_list ap);

// Bounded sprintf on the SDK's string FILE: output past size - 1 bytes is dropped.
int snprintf(char* buf, unsigned int size, const char* fmt, ...)
{
    int ret;
    va_list ap;
    struct __sFILE f;
    char dummy;

    if (size == 0) {
        buf = &dummy;
        size = 1;
    }
    va_start(ap, fmt);
    f._flags = __SWR | __SSTR;
    f._bf._base = f._p = (unsigned char*)buf;
    f._bf._size = f._w = (int)size - 1;
    f._data = _impure_ptr;
    ret = vfprintf(&f, fmt, ap);
    va_end(ap);
    *f._p = 0;
    return ret;
}
