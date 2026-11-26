#line 2 "C:\\CodeWarrior\\PS2 Support\\Msl\\MSL_C++\\MSL_Common\\Include\\vector"
// Partial MSL vector; pointer vectors share __vector_pod<unsigned int>
#ifndef MSL_VECTOR_H
#define MSL_VECTOR_H

#include "msl_config.h"
#ifndef _MSL_NO_EXCEPTIONS
#include "msl/stdexcept"
#endif

namespace Metrowerks {
template <bool> class compile_assert;
template <> class compile_assert<true> { };

// The empty T1 is a base, so it takes no space
template <class T1, class T2> class compressed_pair_imp : private T1 {
public:
    /* 0x0 */ T2 second_;

    compressed_pair_imp(T2 y)
        : second_(y)
    {
    }

    T2& second()
    {
        return second_;
    }
}; /* size 0x4 */

template <class T1, class T2> class compressed_pair : private compressed_pair_imp<T1, T2> {
public:
    compressed_pair(T2 y)
        : compressed_pair_imp<T1, T2>(y)
    {
    }

    T2& second()
    {
        return compressed_pair_imp<T1, T2>::second();
    }
}; /* size 0x4 */
}

namespace std {
template <class T> class allocator { };

template <class Container, class T> class __wrap_iterator {
public:
    T* it_;

    __wrap_iterator()
    {
    }

    explicit __wrap_iterator(T* i)
        : it_(i)
    {
    }

    T* base() const
    {
        return it_;
    }

    T& operator*() const
    {
        return *it_;
    }

    __wrap_iterator& operator++()
    {
        ++it_;
        return *this;
    }

    __wrap_iterator operator++(int)
    {
        __wrap_iterator tmp(*this);
        ++it_;
        return tmp;
    }

    __wrap_iterator& operator+=(int n)
    {
        it_ += n;
        return *this;
    }

    __wrap_iterator operator+(int n) const
    {
        return __wrap_iterator(*this) += n;
    }

    int operator-(const __wrap_iterator& rhs) const
    {
        return it_ - rhs.it_;
    }
};

template <class C, class T>
inline bool operator==(const __wrap_iterator<C, T>& x, const __wrap_iterator<C, T>& y)
{
    return x.base() == y.base();
}

template <class C, class T>
inline bool operator!=(const __wrap_iterator<C, T>& x, const __wrap_iterator<C, T>& y)
{
    return !(x == y);
}

template <class T, class Allocator> class __vector_pod {
public:
    /* 0x0 */ Metrowerks::compressed_pair<Allocator, unsigned int> capacity_;
    /* 0x4 */ unsigned int size_;
    /* 0x8 */ T* data_;

    __vector_pod()
        : capacity_(0)
        , size_(0)
        , data_(0)
    {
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
    if (n >= size_)
#ifndef _MSL_NO_EXCEPTIONS
        throw out_of_range("vector::at index out of range");
#else
        __msl_error("vector::at index out of range");
#endif
    return *(data_ + n);
}

template <class T>
class __vector_imp : private __vector_pod<unsigned int, allocator<unsigned int> >, private Metrowerks::compile_assert<sizeof(T) == sizeof(unsigned int)> {
public:
    using __vector_pod<unsigned int, allocator<unsigned int> >::size_;
    using __vector_pod<unsigned int, allocator<unsigned int> >::begin;
    using __vector_pod<unsigned int, allocator<unsigned int> >::end;
    using __vector_pod<unsigned int, allocator<unsigned int> >::operator[];
    using __vector_pod<unsigned int, allocator<unsigned int> >::at;
    using __vector_pod<unsigned int, allocator<unsigned int> >::insert;

    ~__vector_imp()
    {
    }
}; /* size 0xc */

// Only four-byte POD and pointer elements
template <class T> class vector : private __vector_imp<T> {
public:
    typedef __wrap_iterator<vector<T>, T> iterator;

    using __vector_imp<T>::insert;

    iterator insert(iterator position, const T& x)
    {
        unsigned int offset = position.base() - (T*)__vector_imp<T>::begin();

        __vector_imp<T>::insert((unsigned int*)position.base(), 1, (const unsigned int&)x);
        return iterator((T*)__vector_imp<T>::begin() + offset);
    }

    ~vector()
    {
    }

    iterator begin()
    {
        return iterator((T*)__vector_imp<T>::begin());
    }

    iterator end()
    {
        return iterator((T*)__vector_imp<T>::end());
    }

    unsigned int size() const
    {
        return this->size_;
    }

    T& operator[](unsigned int n)
    {
        return reinterpret_cast<T&>(__vector_imp<T>::operator[](n));
    }

    T& at(unsigned int n)
    {
        return (T&)__vector_imp<T>::at(n);
    }

    void push_back(const T& x)
    {
        this->insert(__vector_imp<T>::end(), 1, (const unsigned int&)x);
    }
}; /* size 0xc */
}

#endif
