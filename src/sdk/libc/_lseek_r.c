#include "newlib_reent.h"

typedef slong _off_t;

extern int errno;
extern _off_t lseek(int fd, _off_t pos, int whence);

_off_t _lseek_r(struct _reent* ptr, int fd, _off_t pos, int whence)
{
    _off_t ret;

    errno = 0;
    if ((ret = lseek(fd, pos, whence)) == (_off_t)-1 && errno != 0) {
        ptr->_errno = errno;
    }

    return ret;
}
