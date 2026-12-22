#ifdef VERSION_JP
#line 2 "J:\\CW-2.7\\PS2 Support\\Msl\\MSL_C++\\MSL_Common\\Include\\RefCountedPtrArray.h"
#else
#line 2 "C:\\CodeWarrior\\2.4_FE_Based_4.2.5\\PS2 Support\\Msl\\MSL_C++\\MSL_Common\\Include\\RefCountedPtrArray.h"
#endif
#ifndef MSL_LIB_REF_COUNTED_PTR_ARRAY
#define MSL_LIB_REF_COUNTED_PTR_ARRAY

#ifdef __MWERKS__
#if defined(_MSL_NO_EXCEPTIONS) || !__option(exceptions)
#include "msl_config.h"
#endif
#else
#include "msl_config.h"
#endif

namespace std {
template <class T> struct _Single {
    static void destroy(T* ptr) throw()
    {
        delete ptr;
    }

    template <class U> struct rebind {
        typedef _Single<U> other;
    };
};
template <class T> struct _Array {
    static void destroy(T* ptr) throw()
    {
        delete[] ptr;
    }

    template <class U> struct rebind {
        typedef _Array<T> other;
    };
};
template <class T, class Traits = _Single<T> > class _RefCountedPtr {
public:
    _RefCountedPtr(T* ptr = 0);
    _RefCountedPtr(const _RefCountedPtr& other) throw();
    ~_RefCountedPtr() throw();
    _RefCountedPtr& operator=(const _RefCountedPtr& rhs) throw();
    T* operator->() throw();
    const T* operator->() const throw();
    T& operator*() throw();
    const T& operator*() const throw();
    operator const T*() const throw();
    bool isNonUnique() const throw();

private:
    /* 0x0 */ T* ptr_;
    /* 0x4 */ int* refCount_;
};

template <class T, class Traits> _RefCountedPtr<T, Traits>::_RefCountedPtr(T* ptr)
    : ptr_(ptr)
    , refCount_(0)
{
#ifndef _MSL_NO_EXCEPTIONS
    try
    {
        if (ptr_ != 0)
            refCount_ = new int(1);
    }
    catch (...)
    {
        Traits::destroy(ptr_);
        throw;
    }
#else
    if (ptr_ != 0)
    {
        refCount_ = new int(1);
        if (refCount_ == 0)
        {
            Traits::destroy(ptr_);
            __msl_error("_RefCountedPtr out of memory");
        }
    }
#endif
}

template <class T, class Traits>
_RefCountedPtr<T, Traits>::_RefCountedPtr(const _RefCountedPtr& other) throw()
    : ptr_(other.ptr_)
    , refCount_(other.refCount_)
{
    if (refCount_ != 0)
        ++(*refCount_);
}

template <class T, class Traits>
_RefCountedPtr<T, Traits>::~_RefCountedPtr() throw()
{
    if (refCount_ != 0 && --(*refCount_) == 0)
    {
        Traits::destroy(ptr_);
        delete refCount_;
    }
}

template <class T, class Traits>
_RefCountedPtr<T, Traits>&
_RefCountedPtr<T, Traits>::operator=(const _RefCountedPtr& rhs) throw()
{
    if (ptr_ != rhs.ptr_)
    {
        if (refCount_ != 0 && --(*refCount_) == 0)
        {
            Traits::destroy(ptr_);
            delete refCount_;
        }
        ptr_ = rhs.ptr_;
        refCount_ = rhs.refCount_;
        if (refCount_ != 0)
            ++(*refCount_);
    }
    return *this;
}

template <class T, class Traits> inline T* _RefCountedPtr<T, Traits>::operator->() throw()
{
    return ptr_;
}

template <class T, class Traits> inline const T* _RefCountedPtr<T, Traits>::operator->() const throw()
{
    return ptr_;
}

template <class T, class Traits> inline T& _RefCountedPtr<T, Traits>::operator*() throw()
{
    return *ptr_;
}

template <class T, class Traits> inline const T& _RefCountedPtr<T, Traits>::operator*() const throw()
{
    return *ptr_;
}

template <class T, class Traits> inline _RefCountedPtr<T, Traits>::operator const T*() const throw()
{
    return ptr_;
}

template <class T, class Traits> inline bool _RefCountedPtr<T, Traits>::isNonUnique() const throw()
{
    return refCount_ && *refCount_ != 1;
}
}

#endif
