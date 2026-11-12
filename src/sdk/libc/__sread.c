#include "stdio.h"
#include "newlib_reent.h"

extern slong _read_r(struct _reent* ptr, int fd, void* buf, unsigned int n);
extern slong _write_r(struct _reent* ptr, int fd, const void* buf, unsigned int n);
extern slong _lseek_r(struct _reent* ptr, int fd, slong offset, int whence);
extern int _close_r(struct _reent* ptr, int fd);

int __sread(void* cookie, char* buf, int n)
{
    struct __sFILE* fp = cookie;
    int ret;

    ret = _read_r(fp->_data, fp->_file, buf, n);
    if (ret >= 0) {
        fp->_offset += ret;
    }
    else {
        fp->_flags &= ~__SOFF;
    }

    return ret;
}

int __swrite(void* cookie, const char* buf, int n)
{
    struct __sFILE* fp = cookie;

    if (fp->_flags & __SAPP) {
        _lseek_r(fp->_data, fp->_file, 0, SEEK_END);
    }

    fp->_flags &= ~__SOFF;
    return _write_r(fp->_data, fp->_file, buf, n);
}

slong __sseek(void* cookie, slong offset, int whence)
{
    struct __sFILE* fp = cookie;
    slong ret;

    ret = _lseek_r(fp->_data, fp->_file, offset, whence);
    if (ret == -1) {
        fp->_flags &= ~__SOFF;
    }
    else {
        fp->_flags |= __SOFF;
        fp->_offset = ret;
    }

    return ret;
}

int __sclose(void* cookie)
{
    struct __sFILE* fp = cookie;

    return _close_r(fp->_data, fp->_file);
}
