#include "stdio.h"
#include "newlib_reent.h"
#include "ee_stdarg.h"

extern int vfprintf(struct __sFILE* fp, const char* fmt, va_list ap);

int _sprintf_r(struct _reent* ptr, char* buf, const char* fmt, ...)
{
    int ret;
    va_list ap;
    struct __sFILE f;

    va_start(ap, fmt);
    f._flags = __SWR | __SSTR;
    f._bf._base = f._p = (unsigned char*)buf;
    f._bf._size = f._w = 0x7FFFFFFF;
    f._data = ptr;
    ret = vfprintf(&f, fmt, ap);
    va_end(ap);
    *f._p = 0;
    return ret;
}

int sprintf(char* buf, const char* fmt, ...)
{
    int ret;
    va_list ap;
    struct __sFILE f;

    va_start(ap, fmt);
    f._flags = __SWR | __SSTR;
    f._bf._base = f._p = (unsigned char*)buf;
    f._bf._size = f._w = 0x7FFFFFFF;
    f._data = _impure_ptr;
    ret = vfprintf(&f, fmt, ap);
    va_end(ap);
    *f._p = 0;
    return ret;
}
