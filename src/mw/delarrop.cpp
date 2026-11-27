#include <new>
#include "types.h"

void operator delete(void* p, usize) noexcept
{
    ::operator delete(p);
}

void operator delete(void* p, std::align_val_t) noexcept
{
    ::operator delete(p);
}

void operator delete(void* p, usize, std::align_val_t) noexcept
{
    ::operator delete(p);
}

void operator delete[](void* p) noexcept
{
    ::operator delete(p);
}

void operator delete[](void* p, usize) noexcept
{
    ::operator delete(p);
}

void operator delete[](void* p, std::align_val_t) noexcept
{
    ::operator delete(p);
}

void operator delete[](void* p, usize, std::align_val_t) noexcept
{
    ::operator delete(p);
}
