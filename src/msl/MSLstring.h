#line 2 "C:\\CodeWarrior\\2.4_FE_Based_4.2.5\\PS2 Support\\Msl\\MSL_C++\\MSL_Common\\Include\\MSLstring.h"
#ifndef MSL_LIB_MSL_STRING
#define MSL_LIB_MSL_STRING

#include "msl/RefCountedPtrArray.h"
#include "string.h"

namespace std {
class _MSLstring {
public:
    /* 0x0 */ _RefCountedPtr<char, _Array<char> > data_;

    explicit _MSLstring(const char* s)
        : data_(new char[strlen(s) + 1])
    {
        strcpy(data_.ptr_, s);
    }

    const char* c_str() const
    {
        return data_.ptr_;
    }
}; /* size 0x8 */
}

#endif
