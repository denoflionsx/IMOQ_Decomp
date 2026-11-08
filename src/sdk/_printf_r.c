#include "stdio.h"
#include "newlib_reent.h"
#include "ee_stdarg.h"

extern int _vfprintf_r(struct _reent* ptr, struct __sFILE* fp, const char* fmt, va_list ap);
extern int vfprintf(struct __sFILE* fp, const char* fmt, va_list ap);

int _printf_r(struct _reent* ptr, const char* fmt, ...)
{
    int ret;
    va_list ap;

    va_start(ap, fmt);
    ret = _vfprintf_r(ptr, ptr->_stdout, fmt, ap);
    va_end(ap);
    return ret;
}

int printf(const char* fmt, ...)
{
    int ret;
    va_list ap;

    va_start(ap, fmt);
    _impure_ptr->_stdout->_data = _impure_ptr;
    ret = vfprintf(_impure_ptr->_stdout, fmt, ap);
    va_end(ap);
    return ret;
}
