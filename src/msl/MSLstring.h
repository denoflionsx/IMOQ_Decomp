#ifdef VERSION_JP
#line 2 "J:\\CW-2.7\\PS2 Support\\Msl\\MSL_C++\\MSL_Common\\Include\\MSLstring.h"
#else
#line 2 "C:\\CodeWarrior\\2.4_FE_Based_4.2.5\\PS2 Support\\Msl\\MSL_C++\\MSL_Common\\Include\\MSLstring.h"
#endif
#ifndef MSL_LIB_MSL_STRING
#define MSL_LIB_MSL_STRING

#include "RefCountedPtrArray.h"
#include "stringfwd"
#include "string.h"

namespace std {
class _MSLstring {
public:
    _MSLstring(const char* value);
    _MSLstring(const string& value);
    const char* c_str() const;

private:
    /* 0x0 */ _RefCountedPtr<char, _Array<char> > data_;
}; /* size 0x8 */

inline _MSLstring::_MSLstring(const char* value)
    : data_(new char[strlen(value) + 1])
{
    strcpy(const_cast<char*>(static_cast<const char*>(data_)), value);
}

inline const char* _MSLstring::c_str() const
{
    return data_;
}

}

#endif
