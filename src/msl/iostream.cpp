#include "msl/stdexcept"
#include "msl/vector"

namespace std {
// Partial MSL ios_base
class ios_base {
public:
    class failure : public exception {
    public:
        virtual const char* what() const;

        /* 0x4 */ _MSLstring what_;
    }; /* size 0xC */
};

// Unlinked key function; retail's type records start here
const char* ios_base::failure::what() const
{
    return what_.data_.ptr_;
}

// Partial MSL locale; empty id() leaves a guard-only initializer
class locale {
public:
    class id {
    public:
        id()
        {
        }

        /* 0x0 */ unsigned int id_;
    }; /* size 0x4 */
};

template <class charT> class ctype {
public:
    static locale::id id;
};

template <class charT> locale::id ctype<charT>::id;

template class ctype<wchar_t>;

template class __vector_pod<unsigned int, allocator<unsigned int> >;
}
