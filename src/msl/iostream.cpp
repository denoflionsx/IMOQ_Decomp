#include "msl_exception.h"
#include "msl_vector.h"
#include "string.h"

#pragma inline_depth(4)
#pragma wchar_type on

#pragma exceptions on

// Partial MSL exception types
namespace std {
template <class T> class _RefCountedPtr {
public:
    /* 0x0 */ T* ptr_;
    /* 0x4 */ int* refCount_;

    explicit _RefCountedPtr(T* p)
        : ptr_(p)
        , refCount_(0)
    {
        try {
            if (ptr_) {
                refCount_ = new int(1);
            }
        }
        catch (...) {
            delete[] ptr_;
            throw;
        }
    }

    ~_RefCountedPtr()
    {
        if (refCount_ && --*refCount_ == 0) {
            delete[] ptr_;
            delete refCount_;
        }
    }
}; /* size 0x8 */

class _MSLstring {
public:
    /* 0x0 */ _RefCountedPtr<char> data_;

    explicit _MSLstring(const char* s)
        : data_(new char[strlen(s) + 1])
    {
        strcpy(data_.ptr_, s);
    }
}; /* size 0x8 */

class logic_error : public exception {
public:
    /* 0x4 */ _MSLstring what_;

    explicit logic_error(const char* s)
        : what_(s)
    {
    }
    virtual const char* what() const
    {
        return what_.data_.ptr_;
    }
}; /* size 0xC */

class length_error : public logic_error {
public:
    explicit length_error(const char* s)
        : logic_error(s)
    {
    }
}; /* size 0xC */

// Partial MSL ios_base
class ios_base {
public:
    class failure : public exception {
    public:
        virtual const char* what() const;

        /* 0x4 */ _MSLstring what_;
    }; /* size 0xC */
};

// Not linked. It is the key function: retail's type records start with this class's, ahead of exception's
const char* ios_base::failure::what() const
{
    return what_.data_.ptr_;
}

// Partial MSL locale; the empty id() leaves a static initializer that only sets its guard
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

template <class InputIterator, class OutputIterator> inline OutputIterator copy(InputIterator first, InputIterator last, OutputIterator result)
{
    for (; first < last; ++first, ++result) {
        *result = *first;
    }

    return result;
}

template <class BidirectionalIterator1, class BidirectionalIterator2>
inline BidirectionalIterator2 copy_backward(BidirectionalIterator1 first, BidirectionalIterator1 last, BidirectionalIterator2 result)
{
    while (last > first) {
        *--result = *--last;
    }

    return result;
}

template <class OutputIterator, class Size, class T> inline OutputIterator fill_n(OutputIterator first, Size n, const T& value)
{
    for (; n > 0; --n, ++first) {
        *first = value;
    }

    return first;
}

template <class T, class Allocator> void __vector_pod<T, Allocator>::insert(T* position, unsigned int n, const T& x)
{
    unsigned int newcap;
    unsigned int newsize;
    T* olddata;
    unsigned int pos;
    const T* xp;
    unsigned int t1;

    if (n == 0) {
        return;
    }

    if (n > 0x3FFFFFFF || size_ > 0x3FFFFFFF - n) {
        throw length_error("vector::insert length error");
    }

    newcap = capacity_.second();
    newsize = size_ + n;
    if (newsize <= newcap) {
        xp = &x;
        t1 = end() - position;

        // May alias an element being shifted
        if (end() - (t1 - n) <= xp && xp < end()) {
            xp += n;
        }

        if (t1) {
            copy_backward(position, end(), end() + n);
        }

        fill_n(position, n, *xp);
        size_ += n;
    }
    else {
        olddata = data_;
        pos = position - olddata;

        // FAKEMATCH: branch-likely
#ifdef __MWERKS__
        asm {
            .set noreorder
            beqzl newcap, nonzero
            addiu newcap, zero, 1
        nonzero:
            .set reorder
        }
#else
        if (newcap == 0) {
            newcap = 1;
        }
#endif
        while (newsize > newcap) {
            newcap = newcap < 0x1FFFFFFF ? 2 * newcap : 0x3FFFFFFF;

            // FAKEMATCH: join nop
#ifdef __MWERKS__
            asm { nop }
#endif
        }

        data_ = (T*)::operator new(newcap * sizeof(T));
        fill_n(data_ + pos, n, x);
        if (olddata) {
            copy(olddata, olddata + pos, data_);
            {
                T* first = olddata + pos;
                T* last = olddata + size_;
                T* d = data_ + pos + n;

                while (first < last) {
                    *d++ = *first++;
                }
            }

            ::operator delete(olddata);
        }

        size_ = newsize;
        capacity_.second() = newcap;
    }
}

template class __vector_pod<unsigned int, allocator<unsigned int> >;
}
