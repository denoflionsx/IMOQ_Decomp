#include "types.h"

struct _reent;
typedef int wchar_t;
typedef usize size_t;

int _mbtowc_r(struct _reent* r, wchar_t* pwc, const char* s, size_t n)
{
    wchar_t dummy;

    if (pwc == 0) {
        pwc = &dummy;
    }

    if (s == 0) {
        return 0;
    }

    if (n == 0) {
        return -1;
    }

    *pwc = (unsigned char)*s;
    return (unsigned char)*s != 0;
}
