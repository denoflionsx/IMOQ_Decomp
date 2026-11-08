#ifndef STDIO_H
#define STDIO_H

#define SEEK_SET 0
#define SEEK_CUR 1
#define SEEK_END 2

#ifdef __cplusplus
extern "C" {
#endif

int sprintf(char* buf, const char* fmt, ...);
int printf(const char* fmt, ...);

#ifdef __cplusplus
}
#endif

#endif
