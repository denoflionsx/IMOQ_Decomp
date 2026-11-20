#include "newlib_string.h"

char* strstr(const char* s, const char* needle)
{
    int i;

    if (!*s) {
        return *needle ? 0 : (char*)s;
    }

    while (*s) {
        i = 0;
        for (;;) {
            if (!needle[i]) {
                return (char*)s;
            }

            if (needle[i] != s[i]) {
                break;
            }

            i++;
        }

        s++;
    }

    return 0;
}
