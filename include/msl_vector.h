// A minimal stand-in for the MSL C++ vector, with only what the game's code
// uses. Vectors of pointers share one implementation over unsigned int (MSL's
// __vector_pod), which is what the game's symbols name. Layout from the
// game's DWARF info (docs/dwarf/source/acces.h).
#ifndef MSL_VECTOR_H
#define MSL_VECTOR_H

#include "stdlib.h"

struct __sFILE;
// newlib's per-thread state: only the standard streams.
struct _reent {
    int _errno;
    __sFILE* _stdin;
    __sFILE* _stdout;
    __sFILE* _stderr;
};
// Declared without a size, so it is addressed in full rather than through gp,
// as in the game.
extern "C" _reent* _impure_ptr[];
extern "C" int fprintf(__sFILE* fp, const char* fmt, ...);

namespace std {

template <class T> class allocator {
};

template <class T, class Allocator> class __vector_pod {  // size 0xc
public:
    /* 0x0 */ unsigned int capacity_;  // compressed_pair<Allocator, size_type>
    /* 0x4 */ unsigned int size_;
    /* 0x8 */ T* data_;

    __vector_pod()
    {
        capacity_ = 0;
        size_ = 0;
        data_ = 0;
    }
    ~__vector_pod()
    {
        if (data_) {
            ::operator delete(data_);
        }
    }
    T* begin() { return data_; }
    T* end() { return data_ + size_; }
    unsigned int size() const { return size_; }
    T& at(unsigned int n);
    void insert(T* position, unsigned int n, const T& x);
};

template <class T, class Allocator>
T& __vector_pod<T, Allocator>::at(unsigned int n)
{
    if (n >= size_) {
        fprintf(_impure_ptr[0]->_stderr, "vector::at index out of range");
        abort();
    }
    return data_[n];
}

template <class T> class __vector_imp : public __vector_pod<unsigned int, allocator<unsigned int> > {
public:
    ~__vector_imp() {}
};

// vector<T*> only.
template <class T> class vector : public __vector_imp<T> {
public:
    ~vector() {}
    T* begin() { return (T*)this->data_; }
    // Through the base: the game computes the size's offset before loading
    // the data pointer.
    T* end() { return (T*)__vector_pod<unsigned int, allocator<unsigned int> >::end(); }
    unsigned int size() const { return this->size_; }
    T& at(unsigned int n) { return (T&)__vector_pod<unsigned int, allocator<unsigned int> >::at(n); }
    void push_back(const T& x)
    {
        this->insert(__vector_pod<unsigned int, allocator<unsigned int> >::end(), 1, (const unsigned int&)x);
    }
};

}  // namespace std

#endif
