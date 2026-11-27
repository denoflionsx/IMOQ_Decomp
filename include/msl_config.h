#ifndef MSL_CONFIG_H
#define MSL_CONFIG_H

#if !defined(_MSL_NO_EXCEPTIONS) && !defined(__EXCEPTIONS)
#define _MSL_NO_EXCEPTIONS
#endif

#ifdef _MSL_NO_EXCEPTIONS
#include "stdio.h"
#include "stdlib.h"

namespace std {
inline void __msl_error(const char* message)
{
    fprintf(_impure_ptr->_stderr, message);
    abort();
}
}
#endif

#endif
