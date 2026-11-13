#line 2 "include/stdio.h"
#ifndef STDIO_H
#define STDIO_H

#define BUFSIZ 1024
#define EOF (-1)
#define SEEK_SET 0
#define SEEK_CUR 1
#define SEEK_END 2

struct __sFILE;

#ifdef __cplusplus
extern "C" {
#endif

int fflush(struct __sFILE* fp);
int sprintf(char* buf, const char* fmt, ...);
int printf(const char* fmt, ...);

#ifdef __cplusplus
}
#endif

#endif
