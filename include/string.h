/* The C library's string functions (MSL), only what the game uses so far. */
#ifndef STRING_H
#define STRING_H

#ifdef __cplusplus
extern "C" {
#endif

void* memset(void* dst, int c, unsigned int n);
char* strcpy(char* dst, const char* src);
char* strcat(char* dst, const char* src);
char* strupr(char* s);

#ifdef __cplusplus
}
#endif

#endif
