// Modern C++20 freestanding std::vector<T> for PS2 Emotion Engine (no exceptions/RTTI).
// Preserves 12-byte (0xC) layout: capacity_, size_, data_.
#ifndef MSL_VECTOR_H
#define MSL_VECTOR_H

#include <new>
#include <type_traits>
#include <utility>
#include "stdio.h"
#include "stdlib.h"
#include "string.h"

namespace std {

inline void __vector_fatal(const char* message)
{
    fprintf(_impure_ptr->_stderr, "%s\n", message);
    abort();
}

template <class T>
class vector {
public:
    using value_type = T;
    using size_type = unsigned int;
    using difference_type = int;
    using reference = T&;
    using const_reference = const T&;
    using pointer = T*;
    using const_pointer = const T*;
    using iterator = T*;
    using const_iterator = const T*;

    /* 0x0 */ unsigned int capacity_ = 0;
    /* 0x4 */ unsigned int size_ = 0;
    /* 0x8 */ T* data_ = nullptr;

    constexpr vector() noexcept = default;

    explicit vector(size_type count)
    {
        resize(count);
    }

    vector(size_type count, const T& value)
    {
        resize(count, value);
    }

    vector(const vector& other)
    {
        if (other.size_ > 0) {
            reserve(other.size_);
            if constexpr (std::is_trivially_copyable_v<T>) {
                memcpy(data_, other.data_, other.size_ * sizeof(T));
            }
            else {
                for (size_type i = 0; i < other.size_; ++i) {
                    ::new (static_cast<void*>(data_ + i)) T(other.data_[i]);
                }
            }
            size_ = other.size_;
        }
    }

    vector(vector&& other) noexcept
        : capacity_(other.capacity_)
        , size_(other.size_)
        , data_(other.data_)
    {
        other.capacity_ = 0;
        other.size_ = 0;
        other.data_ = nullptr;
    }

    vector& operator=(const vector& other)
    {
        if (this != &other) {
            vector tmp(other);
            swap(tmp);
        }
        return *this;
    }

    vector& operator=(vector&& other) noexcept
    {
        if (this != &other) {
            clear();
            if (data_) {
                ::operator delete(data_);
            }
            capacity_ = other.capacity_;
            size_ = other.size_;
            data_ = other.data_;
            other.capacity_ = 0;
            other.size_ = 0;
            other.data_ = nullptr;
        }
        return *this;
    }

    ~vector()
    {
        clear();
        if (data_) {
            ::operator delete(data_);
            data_ = nullptr;
        }
        capacity_ = 0;
    }

    constexpr size_type size() const noexcept { return size_; }
    constexpr size_type capacity() const noexcept { return capacity_; }
    constexpr bool empty() const noexcept { return size_ == 0; }
    constexpr size_type max_size() const noexcept { return static_cast<size_type>(-1) / sizeof(T); }

    pointer data() noexcept { return data_; }
    const_pointer data() const noexcept { return data_; }

    iterator begin() noexcept { return data_; }
    const_iterator begin() const noexcept { return data_; }
    const_iterator cbegin() const noexcept { return data_; }

    iterator end() noexcept { return data_ + size_; }
    const_iterator end() const noexcept { return data_ + size_; }
    const_iterator cend() const noexcept { return data_ + size_; }

    reference operator[](size_type n) noexcept { return data_[n]; }
    const_reference operator[](size_type n) const noexcept { return data_[n]; }

    reference at(size_type n)
    {
        if (n >= size_) {
            __vector_fatal("vector::at index out of range");
        }
        return data_[n];
    }

    const_reference at(size_type n) const
    {
        if (n >= size_) {
            __vector_fatal("vector::at index out of range");
        }
        return data_[n];
    }

    reference front() noexcept { return data_[0]; }
    const_reference front() const noexcept { return data_[0]; }
    reference back() noexcept { return data_[size_ - 1]; }
    const_reference back() const noexcept { return data_[size_ - 1]; }

    void swap(vector& other) noexcept
    {
        if (this != &other) {
            std::swap(capacity_, other.capacity_);
            std::swap(size_, other.size_);
            std::swap(data_, other.data_);
        }
    }

    void clear() noexcept
    {
        if constexpr (!std::is_trivially_destructible_v<T>) {
            for (size_type i = size_; i > 0; --i) {
                data_[i - 1].~T();
            }
        }
        size_ = 0;
    }

    void reserve(size_type new_cap)
    {
        if (new_cap <= capacity_) {
            return;
        }
        if (new_cap > max_size()) {
            __vector_fatal("vector::reserve length error");
        }
        T* new_data = static_cast<T*>(::operator new(new_cap * sizeof(T)));
        if (!new_data) {
            __vector_fatal("vector::reserve allocation failure");
        }
        if (data_) {
            if (size_ > 0) {
                if constexpr (std::is_trivially_copyable_v<T>) {
                    memcpy(new_data, data_, size_ * sizeof(T));
                }
                else {
                    for (size_type i = 0; i < size_; ++i) {
                        ::new (static_cast<void*>(new_data + i)) T(std::move(data_[i]));
                        data_[i].~T();
                    }
                }
            }
            ::operator delete(data_);
        }
        data_ = new_data;
        capacity_ = new_cap;
    }

    void resize(size_type new_size)
    {
        if (new_size < size_) {
            if constexpr (!std::is_trivially_destructible_v<T>) {
                for (size_type i = size_; i > new_size; --i) {
                    data_[i - 1].~T();
                }
            }
            size_ = new_size;
        }
        else if (new_size > size_) {
            reserve(new_size);
            if constexpr (std::is_trivially_default_constructible_v<T>) {
                memset(data_ + size_, 0, (new_size - size_) * sizeof(T));
            }
            else {
                for (size_type i = size_; i < new_size; ++i) {
                    ::new (static_cast<void*>(data_ + i)) T();
                }
            }
            size_ = new_size;
        }
    }

    void resize(size_type new_size, const T& value)
    {
        if (new_size < size_) {
            if constexpr (!std::is_trivially_destructible_v<T>) {
                for (size_type i = size_; i > new_size; --i) {
                    data_[i - 1].~T();
                }
            }
            size_ = new_size;
        }
        else if (new_size > size_) {
            reserve(new_size);
            for (size_type i = size_; i < new_size; ++i) {
                ::new (static_cast<void*>(data_ + i)) T(value);
            }
            size_ = new_size;
        }
    }

    template <class... Args>
    reference emplace_back(Args&&... args)
    {
        if (size_ == capacity_) {
            grow_for(1);
        }
        T* slot = data_ + size_;
        ::new (static_cast<void*>(slot)) T(std::forward<Args>(args)...);
        ++size_;
        return *slot;
    }

    void push_back(const T& x)
    {
        if (size_ == capacity_) {
            // Preserve value if x aliases an element inside data_
            const T copy(x);
            grow_for(1);
            ::new (static_cast<void*>(data_ + size_)) T(copy);
            ++size_;
            return;
        }
        ::new (static_cast<void*>(data_ + size_)) T(x);
        ++size_;
    }

    void push_back(T&& x)
    {
        if (size_ == capacity_) {
            T moved(std::move(x));
            grow_for(1);
            ::new (static_cast<void*>(data_ + size_)) T(std::move(moved));
            ++size_;
            return;
        }
        ::new (static_cast<void*>(data_ + size_)) T(std::move(x));
        ++size_;
    }

    void pop_back() noexcept
    {
        if (size_ > 0) {
            --size_;
            if constexpr (!std::is_trivially_destructible_v<T>) {
                data_[size_].~T();
            }
        }
    }

    iterator insert(iterator position, const T& x)
    {
        const size_type idx = static_cast<size_type>(position - data_);
        insert_n(idx, 1, x);
        return data_ + idx;
    }

    void insert(iterator position, size_type count, const T& x)
    {
        const size_type idx = static_cast<size_type>(position - data_);
        insert_n(idx, count, x);
    }

    iterator erase(iterator position)
    {
        const size_type idx = static_cast<size_type>(position - data_);
        const size_type tail = size_ - idx - 1;
        if constexpr (std::is_trivially_copyable_v<T>) {
            if (tail > 0) {
                memmove(data_ + idx, data_ + idx + 1, tail * sizeof(T));
            }
        }
        else {
            for (size_type i = idx; i + 1 < size_; ++i) {
                data_[i] = std::move(data_[i + 1]);
            }
            data_[size_ - 1].~T();
        }
        --size_;
        return data_ + idx;
    }

    iterator erase(iterator first, iterator last)
    {
        const size_type idx = static_cast<size_type>(first - data_);
        const size_type count = static_cast<size_type>(last - first);
        if (count == 0) {
            return data_ + idx;
        }
        const size_type tail = size_ - (idx + count);
        if constexpr (std::is_trivially_copyable_v<T>) {
            if (tail > 0) {
                memmove(data_ + idx, data_ + idx + count, tail * sizeof(T));
            }
        }
        else {
            for (size_type i = 0; i < tail; ++i) {
                data_[idx + i] = std::move(data_[idx + count + i]);
            }
            for (size_type i = size_ - count; i < size_; ++i) {
                data_[i].~T();
            }
        }
        size_ -= count;
        return data_ + idx;
    }

private:
    void grow_for(size_type extra)
    {
        const size_type m = max_size();
        if (extra > m || size_ > m - extra) {
            __vector_fatal("vector length error");
        }
        const size_type needed = size_ + extra;
        size_type new_cap = capacity_ ? capacity_ : 1;
        while (new_cap < needed) {
            new_cap = (new_cap <= m / 2) ? (new_cap * 2) : m;
        }
        reserve(new_cap);
    }

    void insert_n(size_type idx, size_type count, const T& x)
    {
        if (count == 0) {
            return;
        }
        const T copy(x);
        if (size_ + count > capacity_) {
            grow_for(count);
        }
        const size_type tail = size_ - idx;
        if constexpr (std::is_trivially_copyable_v<T>) {
            if (tail > 0) {
                memmove(data_ + idx + count, data_ + idx, tail * sizeof(T));
            }
            for (size_type i = 0; i < count; ++i) {
                data_[idx + i] = copy;
            }
        }
        else {
            for (size_type i = tail; i > 0; --i) {
                const size_type dst = idx + count + i - 1;
                const size_type src = idx + i - 1;
                if (dst >= size_) {
                    ::new (static_cast<void*>(data_ + dst)) T(std::move(data_[src]));
                }
                else {
                    data_[dst] = std::move(data_[src]);
                }
            }
            for (size_type i = 0; i < count; ++i) {
                const size_type dst = idx + i;
                if (dst >= size_) {
                    ::new (static_cast<void*>(data_ + dst)) T(copy);
                }
                else {
                    data_[dst] = copy;
                }
            }
        }
        size_ += count;
    }
}; /* size 0xc */

static_assert(sizeof(vector<int>) == 0xC);
static_assert(sizeof(vector<void*>) == 0xC);

} // namespace std

#endif
