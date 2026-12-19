#include "stdlib.h"

extern long strtol(const char* s, char** ptr, int base);

int atoi(const char* s)
{
    return (int)strtol(s, 0, 10);
}
