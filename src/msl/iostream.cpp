#include "include_asm.h"
#include "msl_vector.h"
#include "string.h"

#pragma inline_depth(4)

#ifdef NON_MATCHING
#pragma exceptions on
#endif

// Partial MSL exception types used by vector insertion.
namespace std {

class exception {
public:
    exception()
    {
    }
    virtual ~exception()
    {
    }
    virtual const char* what() const;
};

template <class T> class _RefCountedPtr {
public:
    /* 0x0 */ T* ptr_;
    /* 0x4 */ int* refCount_;

#ifdef NON_MATCHING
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
#else
    explicit _RefCountedPtr(T* p);
#endif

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
    virtual ~logic_error()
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
    virtual ~length_error();
}; /* size 0xC */

#ifdef NON_MATCHING
// Inlined MSL algorithm forms used by insertion.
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
    newcap = capacity_;
    newsize = size_ + n;
    if (newsize <= newcap) {
        xp = &x;
        t1 = end() - position;
        // Preserve a value that the backward shift would overwrite.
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
        if (newcap == 0) {
            newcap = 1;
        }
        while (newsize > newcap) {
            newcap = newcap < 0x1FFFFFFF ? 2 * newcap : 0x3FFFFFFF;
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
        capacity_ = newcap;
    }
}

template class __vector_pod<unsigned int, allocator<unsigned int> >;
#else
INCLUDE_ASM("asm/main/nonmatchings/msl/iostream", insert__Q23std38__vector_pod_Ui_Q23std13allocator_Ui__FPUiUiRCUi);
#endif

length_error::~length_error()
{
}

}
