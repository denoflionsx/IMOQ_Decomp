// Prefix of the modern build's C++ units. The EE ABI pairs a 64-bit `long` with 32-bit pointers, a data
// model that current compilers lack: GCC's `long` is 32-bit whenever its pointers are. This retypes
// declarations and casts only: `L`-suffixed literals stay 32-bit, and `long long` cannot be spelled after it.
#include "types.h"

#define long long long
