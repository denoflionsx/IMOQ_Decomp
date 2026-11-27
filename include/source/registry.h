#ifndef IMOQ_REGISTRY_H
#define IMOQ_REGISTRY_H

#include <cstddef>
#include <iterator>
#include "msl_vector.h"

namespace imoq {

// Lightweight C++20 non-owning contiguous view (zero overhead, freestanding safe).
template <class T>
class Span {
public:
    using value_type = T;
    using size_type = std::size_t;
    using iterator = T*;
    using const_iterator = const T*;

    constexpr Span() noexcept = default;
    constexpr Span(T* ptr, size_type count) noexcept
        : data_(ptr)
        , size_(count)
    {
    }

    template <std::size_t N>
    constexpr Span(T (&arr)[N]) noexcept
        : data_(arr)
        , size_(N)
    {
    }

    template <class U>
    Span(std::vector<U>& vec) noexcept
        : data_(vec.data())
        , size_(vec.size())
    {
    }

    constexpr T* data() const noexcept { return data_; }
    constexpr size_type size() const noexcept { return size_; }
    constexpr bool empty() const noexcept { return size_ == 0; }
    constexpr iterator begin() const noexcept { return data_; }
    constexpr iterator end() const noexcept { return data_ + size_; }

    constexpr T& operator[](size_type index) const noexcept { return data_[index]; }

    constexpr T* at(int index) const noexcept
    {
        return (index >= 0 && static_cast<size_type>(index) < size_) ? &data_[index] : nullptr;
    }

private:
    T* data_ = nullptr;
    size_type size_ = 0;
};

template <class T>
constexpr T Clamp(T value, T lo, T hi) noexcept
{
    if (value < lo) {
        return lo;
    }
    if (value > hi) {
        return hi;
    }
    return value;
}

template <class T>
constexpr T Min(T a, T b) noexcept
{
    return (a < b) ? a : b;
}

template <class T>
constexpr T Max(T a, T b) noexcept
{
    return (a > b) ? a : b;
}

template <class Word, std::size_t N>
constexpr bool BitTest(const Word (&words)[N], int bit) noexcept
{
    constexpr int kBits = static_cast<int>(sizeof(Word) * 8);
    if (bit < 0) {
        return false;
    }
    const std::size_t wordIndex = static_cast<std::size_t>(bit / kBits);
    if (wordIndex >= N) {
        return false;
    }
    return (words[wordIndex] & (static_cast<Word>(1) << (bit % kBits))) != 0;
}

template <class Word, std::size_t N>
constexpr void BitSet(Word (&words)[N], int bit) noexcept
{
    constexpr int kBits = static_cast<int>(sizeof(Word) * 8);
    if (bit < 0) {
        return;
    }
    const std::size_t wordIndex = static_cast<std::size_t>(bit / kBits);
    if (wordIndex < N) {
        words[wordIndex] |= (static_cast<Word>(1) << (bit % kBits));
    }
}

template <class Word, std::size_t N>
constexpr void BitClear(Word (&words)[N], int bit) noexcept
{
    constexpr int kBits = static_cast<int>(sizeof(Word) * 8);
    if (bit < 0) {
        return;
    }
    const std::size_t wordIndex = static_cast<std::size_t>(bit / kBits);
    if (wordIndex < N) {
        words[wordIndex] &= ~(static_cast<Word>(1) << (bit % kBits));
    }
}

} // namespace imoq

#endif
