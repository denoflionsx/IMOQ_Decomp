#line 2 "C:\\CodeWarrior\\PS2 Support\\Msl\\MSL_C++\\MSL_Common\\Include\\mslconfig"
#ifndef MSL_CONFIG_H
#define MSL_CONFIG_H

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
