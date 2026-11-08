#include "ee_stdarg.h"

struct __sFILE;
extern int vfprintf(struct __sFILE* fp, const char* fmt, va_list ap);

int fprintf(struct __sFILE* fp, const char* fmt, ...)
{
    int ret;
    va_list ap;

    va_start(ap, fmt);
    ret = vfprintf(fp, fmt, ap);
    va_end(ap);
    return ret;
}
