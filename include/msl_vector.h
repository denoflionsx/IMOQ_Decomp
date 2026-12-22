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

#ifndef VERSION_JP
template <class T> struct is_POD {
    static const bool value = false;
};
template <class T> struct is_POD<T*> {
    static const bool value = true;
};
template <> struct is_POD<int> {
    static const bool value = true;
};
template <> struct is_POD<unsigned int> {
    static const bool value = true;
};
#endif

// The empty T1 is a base, so it takes no space
template <class T1, class T2> class compressed_pair_imp : private T1 {
public:
    /* 0x0 */ T2 second_;

    compressed_pair_imp(T2 y)
        : second_(y)
    {
    }

#ifndef VERSION_JP
    T1& first()
    {
        return *this;
    }
#endif

    T2& second()
#ifndef VERSION_JP
    {
        return second_;
    }

    const T2& second() const
#endif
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

#ifndef VERSION_JP
    T1& first()
    {
        return compressed_pair_imp<T1, T2>::first();
    }
#endif

    T2& second()
#ifndef VERSION_JP
    {
        return compressed_pair_imp<T1, T2>::second();
    }

    const T2& second() const
#endif
    {
        return compressed_pair_imp<T1, T2>::second();
    }
}; /* size 0x4 */
}

#ifndef VERSION_JP
inline void* operator new(unsigned int, void* p)
{
    return p;
}
#endif

namespace std {
#ifdef VERSION_JP
template <class T> class allocator { };

template <class T> inline T* copy(const T* first, const T* last, T* result)
#else
template <class T> class allocator {
public:
    T* allocate(unsigned int n, const void* = 0)
    {
        T* p = static_cast<T*>(::operator new(n * sizeof(T)));
        if (!p) {
            __msl_error("Memory allocation failure");
        }
        return p;
    }

    void deallocate(T* p, unsigned int)
    {
        ::operator delete(p);
    }

    unsigned int max_size() const
    {
        return static_cast<unsigned int>(-1) / sizeof(T);
    }

    void construct(T* pointer, const T& x)
    {
        ::new (static_cast<void*>(pointer)) T(x);
    }

    void destroy(T* pointer)
    {
        pointer->~T();
    }
};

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

template <class C, class T> inline bool operator==(const __wrap_iterator<C, T>& x, const __wrap_iterator<C, T>& y)
#endif
{
#ifdef VERSION_JP
    for (; first < last; ++first, ++result) {
        *result = *first;
    }
    return result;
#else
    return x.base() == y.base();
#endif
}

#ifndef VERSION_JP
template <class C, class T> inline bool operator!=(const __wrap_iterator<C, T>& x, const __wrap_iterator<C, T>& y)
{
    return !(x == y);
}
#endif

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
#ifdef VERSION_JP
        if (begin()) {
            ::operator delete(begin());
        }
#else
        if (data_) {
            ::operator delete(data_);
        }
#endif
    }

    T*& begin()
    {
        return data_;
    }

    T* end()
    {
#ifdef VERSION_JP
        return begin() + size_;
#else
        return data() + size_;
#endif
    }

    unsigned int size() const
    {
        return size_;
    }

    T& operator[](unsigned int n)
    {
#ifdef VERSION_JP
        return data_[n];
#else
        return *(data() + n);
#endif
    }

#ifndef VERSION_JP
    Allocator& alloc()
    {
        return capacity_.first();
    }

    unsigned int& cap()
    {
        return capacity_.second();
    }

    unsigned int capacity() const
    {
        return capacity_.second();
    }

    T*& data()
    {
        return data_;
    }

    unsigned int max_size() const
    {
        return static_cast<unsigned int>(-1) / sizeof(T);
    }

    T& back()
    {
        return *(end() - 1);
    }
#endif

    void clear()
    {
        size_ = 0;
    }

    T& at(unsigned int n);
    void insert(T* position, unsigned int n, const T& x);
    T* erase(T* position);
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

#ifndef VERSION_JP
template <class T> struct __msl_copy_imp {
    static T* copy(T* first, T* last, T* result)
    {
        for (; first < last; ++first, ++result) {
            *result = *first;
        }
        return result;
    }
};

template <class T> inline T* __msl_copy(T* first, T* last, T* result)
{
    return __msl_copy_imp<T>::copy(first, last, result);
}

template <class T> inline T* __msl_copy_backward(T* first, T* last, T* result)
{
    while (last > first) {
        *--result = *--last;
    }
    return result;
}

template <class T> inline void __msl_fill_n(T* first, unsigned int n, const T& value)
{
    for (; n > 0; ++first, --n) {
        *first = value;
    }
}
#endif

template <class T, class Allocator> T* __vector_pod<T, Allocator>::erase(T* position)
{
#ifdef VERSION_JP
    T* last = end();

    if (last - position - 1) {
        copy(position + 1, last, position);
    }
#else
    T* e = end();
    unsigned int n = static_cast<unsigned int>(e - position) - 1;
    if (n > 0) {
        __msl_copy(position + 1, e, position);
    }
#endif
    --size_;
    return position;
}

#ifndef VERSION_JP
template <class T, class Allocator> void __vector_pod<T, Allocator>::insert(T* position, unsigned int n, const T& x)
{
    if (n == 0) {
        return;
    }
    const unsigned int m = max_size();
    if (n > m || size_ > m - n)
#ifndef _MSL_NO_EXCEPTIONS
        throw length_error("vector::insert length error");
#else
        __msl_error("vector::insert length error\n");
#endif
    if (size_ + n <= capacity()) {
        T* e = end();
        unsigned int t1 = static_cast<unsigned int>(e - position);
        const T* xp = &x;
        if (e - (t1 - n) <= xp && xp < e) {
            xp += n;
        }
        if (t1 > 0) {
            __msl_copy_backward(position, e, e + n);
        }
        __msl_fill_n(position, n, *xp);
        size_ += n;
    }
    else {
        unsigned int pos = static_cast<unsigned int>(position - begin());
        T* olddata = data();
        unsigned int newsize = size_ + n;
        unsigned int newcap = cap();
        newcap = newcap ? newcap : 1;
        while (newsize > newcap) {
            if (newcap < m / 2) {
                newcap *= 2;
            }
            else {
                newcap = m;
            }
        }
        data() = alloc().allocate(newcap);
        __msl_fill_n(data() + pos, n, x);
        if (olddata != 0) {
            __msl_copy(olddata, olddata + pos, data());
            __msl_copy(olddata + pos, olddata + size_, data() + pos + n);
            alloc().deallocate(olddata, cap());
        }
        size_ = newsize;
        cap() = newcap;
    }
}

template <class T, class Allocator> class __vector_deleter {
public:
    /* 0x0 */ Metrowerks::compressed_pair<Allocator, unsigned int> capacity_;
    /* 0x4 */ unsigned int size_;
    /* 0x8 */ T* data_;

    __vector_deleter()
        : capacity_(0)
        , size_(0)
        , data_(0)
    {
    }

    ~__vector_deleter();

    T*& begin()
    {
        return data_;
    }

    T* end()
    {
        return data() + size_;
    }

    unsigned int size() const
    {
        return size_;
    }

    T& operator[](unsigned int n)
    {
        return *(data() + n);
    }

    T& back()
    {
        return *(end() - 1);
    }

    Allocator& alloc()
    {
        return capacity_.first();
    }

    unsigned int& cap()
    {
        return capacity_.second();
    }

    unsigned int capacity() const
    {
        return capacity_.second();
    }

    T*& data()
    {
        return data_;
    }

    unsigned int max_size() const
    {
        return static_cast<unsigned int>(-1) / sizeof(T);
    }

    void swap(__vector_deleter& x)
    {
        if (this != &x) {
            unsigned int tmp_cap = cap();
            cap() = x.cap();
            x.cap() = tmp_cap;
            T* tmp_data = data();
            data() = x.data();
            x.data() = tmp_data;
            unsigned int tmp_size = size_;
            size_ = x.size_;
            x.size_ = tmp_size;
        }
    }

    void clear();
    void insert(T* position, unsigned int n, const T& x);
    T* erase(T* position);
}; /* size 0xc */

template <class T, class Allocator> T* __vector_deleter<T, Allocator>::erase(T* position)
{
    T* e = end();
    unsigned int n = static_cast<unsigned int>(e - position) - 1;
    if (n > 0) {
        __msl_copy(position + 1, e, position);
    }
    --size_;
    return position;
}

template <class T, class Allocator> void __vector_deleter<T, Allocator>::insert(T* position, unsigned int n, const T& x)
{
    if (n == 0) {
        return;
    }
    const unsigned int m = max_size();
    if (n > m || size_ > m - n)
#ifndef _MSL_NO_EXCEPTIONS
        throw length_error("vector::insert length error");
#else
        __msl_error("vector::insert length error\n");
#endif
    if (size_ + n <= capacity()) {
        T* e = end();
        unsigned int t1 = static_cast<unsigned int>(e - position);
        const T* xp = &x;
        if (n > t1) {
            T* j;
            for (j = e; n > t1; ++j, --n, ++size_) {
                alloc().construct(j, x);
            }
            for (T* k = position; k < e; ++k, ++j, ++size_) {
                alloc().construct(j, *k);
            }
        }
        else {
            T* i = e - n;
            for (T* j = e; i < e; ++i, ++j, ++size_) {
                alloc().construct(j, *i);
            }
            if (e - (t1 - n) <= xp && xp < e) {
                xp += n;
            }
            __msl_copy_backward(position, position + (t1 - n), e);
        }
        __msl_fill_n(position, n, *xp);
    }
    else {
        __vector_deleter tmp;
        unsigned int newsize = size_ + n;
        unsigned int newcap = cap();
        newcap = newcap ? newcap : 1;
        while (newsize > newcap) {
            if (newcap < m / 2) {
                newcap *= 2;
            }
            else {
                newcap = m;
            }
        }
        tmp.data() = tmp.alloc().allocate(newcap);
        tmp.cap() = newcap;
        T* p = tmp.data();
        T* i = data_;
        T* e = end();
        for (; i < position; ++i, ++p, ++tmp.size_) {
            ::new (p) T(*i);
        }
        for (; n > 0; ++p, --n, ++tmp.size_) {
            ::new (p) T(x);
        }
        for (; i < e; ++i, ++p, ++tmp.size_) {
            ::new (p) T(*i);
        }
        tmp.swap(*this);
    }
}

template <class T, class Allocator> void __vector_deleter<T, Allocator>::clear()
{
    T* b = data_;
    T* e = b + size_;
    while (e > b) {
        alloc().destroy(--e);
    }
    size_ = 0;
}

template <class T, class Allocator> __vector_deleter<T, Allocator>::~__vector_deleter()
{
    clear();
    if (data_) {
        alloc().deallocate(data_, cap());
    }
}

template <class T, bool is_pod = Metrowerks::is_POD<T>::value> class __vector_imp;
#endif

template <class T>
#ifdef VERSION_JP
class __vector_imp : private __vector_pod<unsigned int, allocator<unsigned int> >, private Metrowerks::compile_assert<sizeof(T) == sizeof(unsigned int)> {
public:
    using __vector_pod<unsigned int, allocator<unsigned int> >::size_;
    using __vector_pod<unsigned int, allocator<unsigned int> >::begin;
    using __vector_pod<unsigned int, allocator<unsigned int> >::end;
    using __vector_pod<unsigned int, allocator<unsigned int> >::operator[];
    using __vector_pod<unsigned int, allocator<unsigned int> >::at;
    using __vector_pod<unsigned int, allocator<unsigned int> >::insert;
    using __vector_pod<unsigned int, allocator<unsigned int> >::clear;
    using __vector_pod<unsigned int, allocator<unsigned int> >::erase;

    ~__vector_imp()
    {
    }
}; /* size 0xc */

// Only four-byte POD and pointer elements

template <class T> class vector : private __vector_imp<T> {
public:
    typedef T* iterator;

    using __vector_imp<T>::insert;
    using __vector_imp<T>::clear;

    T* erase(T* position)
    {
        return (T*)__vector_imp<T>::erase((unsigned int*)position);
    }

    T* insert(T* position, const T& x)
    {
        unsigned int offset = position - begin();

        __vector_imp<T>::insert((unsigned int*)position, 1, (const unsigned int&)x);
        return begin() + offset;
    }

    ~vector()
    {
    }

    T* begin()
    {
        return (T*)__vector_imp<T>::begin();
    }

    T* end()
    {
        return (T*)__vector_imp<T>::end();
    }

    unsigned int size() const
    {
        return this->size_;
    }

    T& back()
    {
        return end()[-1];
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
#else
class __vector_imp<T, true> : private __vector_pod<unsigned int, allocator<unsigned int> >, private Metrowerks::compile_assert<sizeof(T) == sizeof(unsigned int)> {
public:
    using __vector_pod<unsigned int, allocator<unsigned int> >::size_;
    using __vector_pod<unsigned int, allocator<unsigned int> >::data;
    using __vector_pod<unsigned int, allocator<unsigned int> >::begin;
    using __vector_pod<unsigned int, allocator<unsigned int> >::end;
    using __vector_pod<unsigned int, allocator<unsigned int> >::operator[];
    using __vector_pod<unsigned int, allocator<unsigned int> >::at;
    using __vector_pod<unsigned int, allocator<unsigned int> >::back;
    using __vector_pod<unsigned int, allocator<unsigned int> >::clear;
    using __vector_pod<unsigned int, allocator<unsigned int> >::erase;
    using __vector_pod<unsigned int, allocator<unsigned int> >::insert;

    T*& begin_ptr()
    {
        return reinterpret_cast<T*&>(begin());
    }

    T* end_ptr()
    {
        return reinterpret_cast<T*&>(data()) + size_;
    }

    T* insert_one(T* pos, const T& x)
    {
        unsigned int* p = (unsigned int*)pos;
        unsigned int offset = p - begin();
        insert(p, 1, (const unsigned int&)x);
        return (T*)begin() + offset;
    }

    void push_back_imp(const T& x)
    {
        insert(end(), 1, (const unsigned int&)x);
    }

    T* erase(T* pos)
    {
        return (T*)__vector_pod<unsigned int, allocator<unsigned int> >::erase((unsigned int*)pos);
    }
}; /* size 0xc */

template <class T> class __vector_imp<T, false> : private __vector_deleter<T, allocator<T> > {
public:
    using __vector_deleter<T, allocator<T> >::size_;
    using __vector_deleter<T, allocator<T> >::begin;
    using __vector_deleter<T, allocator<T> >::end;
    using __vector_deleter<T, allocator<T> >::operator[];
    using __vector_deleter<T, allocator<T> >::back;
    using __vector_deleter<T, allocator<T> >::clear;
    using __vector_deleter<T, allocator<T> >::erase;
    using __vector_deleter<T, allocator<T> >::insert;

    T* begin_ptr()
    {
        return begin();
    }

    T* end_ptr()
    {
        return end();
    }

    T* insert_one(T* pos, const T& x)
    {
        unsigned int offset = pos - begin();
        insert(pos, 1, x);
        return begin() + offset;
    }

    void push_back_imp(const T& x)
    {
        insert(end(), 1, x);
    }
}; /* size 0xc */

template <class T> class vector : private __vector_imp<T> {
public:
    typedef __wrap_iterator<vector<T>, T> iterator;

    using __vector_imp<T>::insert;

    void clear()
    {
        __vector_imp<T>::clear();
    }

    iterator insert(iterator position, const T& x)
    {
        return iterator(__vector_imp<T>::insert_one(position.base(), x));
    }

    iterator erase(iterator position)
    {
        return iterator(__vector_imp<T>::erase(position.base()));
    }

    iterator begin()
    {
        return iterator(__vector_imp<T>::begin_ptr());
    }

    iterator end()
    {
        return iterator(__vector_imp<T>::end_ptr());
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

    T& back()
    {
        return reinterpret_cast<T&>(__vector_imp<T>::back());
    }

    void push_back(const T& x)
    {
        __vector_imp<T>::push_back_imp(x);
    }
}; /* size 0xc */
#endif
}

#endif
