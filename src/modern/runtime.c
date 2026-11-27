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
