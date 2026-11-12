#include "newlib_reent.h"

struct stat;

extern int errno;
extern int fstat(int fd, struct stat* pstat);

int _fstat_r(struct _reent* ptr, int fd, struct stat* pstat)
{
    int ret;

    errno = 0;
    if ((ret = fstat(fd, pstat)) == -1 && errno != 0) {
        ptr->_errno = errno;
    }

    return ret;
}
