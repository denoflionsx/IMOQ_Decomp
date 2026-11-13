#line 2 "include/sifdev.h"
#ifndef SIFDEV_H
#define SIFDEV_H

#ifdef __cplusplus
extern "C" {
#endif

#define SCE_RDONLY 0x0001
#define SCE_SEEK_SET 0
#define SCE_SEEK_END 2

int sceOpen(const char* filename, int flag, ...);
int sceClose(int fd);
int sceRead(int fd, void* buf, int nbyte);
int sceLseek(int fd, int offset, int where);
int sceDevctl(const char* devname, int cmd, const void* arg, unsigned int arglen, void* bufp, unsigned int buflen);

#ifdef __cplusplus
}
#endif

#endif
