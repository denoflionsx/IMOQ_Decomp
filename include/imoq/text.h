#ifndef IMOQ_TEXT_H
#define IMOQ_TEXT_H

#include <string.h>

namespace imoq {

// Copies a NUL-terminated string into a fixed buffer, truncating text that does not fit.
template <unsigned int N>
inline void CopyText(char (&dst)[N], const char* src)
{
    strncpy(dst, src, N - 1);
    dst[N - 1] = '\0';
}

} // namespace imoq

#endif
