#ifndef STDIO_H
#define STDIO_H

#ifdef __cplusplus
extern "C" {
#endif

int sprintf(char* buf, const char* fmt, ...);
int printf(const char* fmt, ...);

#ifdef __cplusplus
}
#endif

#endif
