#line 2 "C:\\CodeWarrior\\2.4_FE_Based_4.2.5\\PS2 Support\\Msl\\MSL_C++\\MSL_Common\\Include\\RefCountedPtrArray.h"
#ifndef MSL_LIB_REF_COUNTED_PTR_ARRAY
#define MSL_LIB_REF_COUNTED_PTR_ARRAY

namespace std {
template <class T> struct _Single {
    static void destroy(T* pointer)
    {
        delete pointer;
    }
};
template <class T> struct _Array {
    static void destroy(T* pointer)
    {
        delete[] pointer;
    }
};
template <class T, class Traits = _Single<T> > class _RefCountedPtr {
public:
    /* 0x0 */ T* ptr_;
    /* 0x4 */ int* refCount_;

    explicit _RefCountedPtr(T* p = 0);
    _RefCountedPtr(const _RefCountedPtr& other) throw();
    ~_RefCountedPtr() throw();
    _RefCountedPtr& operator=(const _RefCountedPtr& other) throw();
};

template <class T, class Traits> _RefCountedPtr<T, Traits>::_RefCountedPtr(T* p)
    : ptr_(p)
    , refCount_(0)
{
    try {
        if (ptr_) {
            refCount_ = new int(1);
        }
    }
    catch (...) {
        Traits::destroy(ptr_);
        throw;
    }
}

template <class T, class Traits> _RefCountedPtr<T, Traits>::_RefCountedPtr(const _RefCountedPtr& other) throw()
    : ptr_(other.ptr_)
    , refCount_(other.refCount_)
{
    if (refCount_ != 0) {
        ++*refCount_;
    }
}

template <class T, class Traits> _RefCountedPtr<T, Traits>::~_RefCountedPtr() throw()
{
    if (refCount_ && --*refCount_ == 0) {
        Traits::destroy(ptr_);
        delete refCount_;
    }
}

template <class T, class Traits>
_RefCountedPtr<T, Traits>& _RefCountedPtr<T, Traits>::operator=(const _RefCountedPtr& other) throw()
{
    if (ptr_ != other.ptr_) {
        if (refCount_ != 0 && --*refCount_ == 0) {
            Traits::destroy(ptr_);
            delete refCount_;
        }
        ptr_ = other.ptr_;
        refCount_ = other.refCount_;
        if (refCount_ != 0) {
            ++*refCount_;
        }
    }
    return *this;
}
}

#endif
