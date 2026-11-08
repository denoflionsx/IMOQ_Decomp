#ifndef NEWLIB_STAT_H
#define NEWLIB_STAT_H

struct _reent;

// Newlib's non-SVR4 stat layout with the EE's 64-bit long and time_t.
struct stat {
    /* 0x00 */ short st_dev;
    /* 0x02 */ unsigned short st_ino;
    /* 0x04 */ unsigned int st_mode;
    /* 0x08 */ unsigned short st_nlink;
    /* 0x0A */ unsigned short st_uid;
    /* 0x0C */ unsigned short st_gid;
    /* 0x0E */ short st_rdev;
    /* 0x10 */ long st_size;
    /* 0x18 */ long st_atime;
    /* 0x20 */ long st_spare1;
    /* 0x28 */ long st_mtime;
    /* 0x30 */ long st_spare2;
    /* 0x38 */ long st_ctime;
    /* 0x40 */ long st_spare3;
    /* 0x48 */ long st_blksize;
    /* 0x50 */ long st_blocks;
    /* 0x58 */ long st_spare4[2];
}; /* size 0x68 */

#define S_IFMT 0170000
#define S_IFCHR 0020000
#define S_IFREG 0100000

int _fstat_r(struct _reent* ptr, int fd, struct stat* pstat);
int isatty(int fd);

#endif
