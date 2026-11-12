#include "newlib_reent.h"

typedef unsigned int size_t;

extern int errno;
extern int write(int fd, const void* buf, size_t cnt);

long _write_r(struct _reent* ptr, int fd, const void* buf, size_t cnt)
{
    long ret;

    errno = 0;
    if ((ret = write(fd, buf, cnt)) == -1 && errno != 0) {
        ptr->_errno = errno;
    }

    return ret;
}
