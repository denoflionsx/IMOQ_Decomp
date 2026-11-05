/* The C library's stdio functions, only what the game uses so far. */
#ifndef STDIO_H
#define STDIO_H

#ifdef __cplusplus
extern "C" {
#endif

int sprintf(char* buf, const char* fmt, ...);

#ifdef __cplusplus
}
#endif

#endif
