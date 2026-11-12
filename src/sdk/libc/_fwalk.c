#include "newlib_reent.h"

int _fwalk(struct _reent* ptr, int (*function)(struct __sFILE*))
{
    struct _glue* g;
    struct __sFILE* fp;
    int n;
    int ret = 0;

    for (g = &ptr->__sglue; g; g = g->_next) {
        for (fp = g->_iobs, n = g->_niobs; --n >= 0; fp++) {
            if (fp->_flags) {
                ret |= function(fp);
            }
        }
    }

    return ret;
}
