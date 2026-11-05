/* The C library's string functions (MSL), only what the game uses so far. */
#ifndef STRING_H
#define STRING_H

#ifdef __cplusplus
extern "C" {
#endif

void* memset(void* dst, int c, unsigned int n);
void* memcpy(void* dst, const void* src, unsigned int n);
char* strcpy(char* dst, const char* src);
char* strcat(char* dst, const char* src);
char* strchr(const char* s, int c);
char* strupr(char* s);
int strcmp(const char* a, const char* b);
int strncmp(const char* a, const char* b, unsigned int n);
unsigned int strlen(const char* s);

#ifdef __cplusplus
}
#endif

#endif
