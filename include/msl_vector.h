#line 2 "C:\\CodeWarrior\\PS2 Support\\Msl\\MSL_C++\\MSL_Common\\Include\\vector"
// Partial MSL vector; pointer vectors share the unsigned-int __vector_pod
#ifndef MSL_VECTOR_H
#define MSL_VECTOR_H

#include "stdlib.h"

struct __sFILE;
// Minimal newlib _reent: standard streams only
struct _reent {
    int _errno;
    __sFILE* _stdin;
    __sFILE* _stdout;
    __sFILE* _stderr;
};
extern "C" _reent* _impure_ptr __attribute__((section(".data")));
extern "C" int fprintf(__sFILE* fp, const char* fmt, ...);

namespace std {
template <class T> class allocator { };

template <class T, class Allocator> class __vector_pod {
public:
    /* 0x0 */ unsigned int capacity_; // compressed_pair<Allocator, size_type>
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
    T*& begin()
    {
        return data_;
    }
    T* end()
    {
        return begin() + size();
    }
    unsigned int size() const
    {
        return size_;
    }
    T& operator[](unsigned int n)
    {
        return data_[n];
    }
    T& at(unsigned int n);
    void insert(T* position, unsigned int n, const T& x);
}; /* size 0xc */

template <class T, class Allocator> T& __vector_pod<T, Allocator>::at(unsigned int n)
{
    if (n >= size_) {
        fprintf(_impure_ptr->_stderr, "vector::at index out of range");
        abort();
    }

    return data_[n];
}

template <class T> class __vector_imp : public __vector_pod<unsigned int, allocator<unsigned int> > {
public:
    ~__vector_imp()
    {
    }
};

// Only four-byte POD and pointer elements
template <class T> class vector : public __vector_imp<T> {
public:
    using __vector_imp<T>::insert;

    T* insert(T* position, const T& x)
    {
        unsigned int offset = position - begin();

        __vector_pod<unsigned int, allocator<unsigned int> >::insert((unsigned int*)position, 1, (const unsigned int&)x);
        return begin() + offset;
    }
    ~vector()
    {
    }
    T* begin()
    {
        return (T*)__vector_pod<unsigned int, allocator<unsigned int> >::begin();
    }
    T* end()
    {
        return (T*)__vector_pod<unsigned int, allocator<unsigned int> >::end();
    }
    unsigned int size() const
    {
        return this->size_;
    }
    T& operator[](unsigned int n)
    {
        return reinterpret_cast<T&>(__vector_pod<unsigned int, allocator<unsigned int> >::operator[](n));
    }
    T& at(unsigned int n)
    {
        return (T&)__vector_pod<unsigned int, allocator<unsigned int> >::at(n);
    }
    void push_back(const T& x)
    {
        this->insert(__vector_pod<unsigned int, allocator<unsigned int> >::end(), 1, (const unsigned int&)x);
    }
};
}

#endif
