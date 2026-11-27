#include <new>
#include "system/sysmem.h"

void* operator new[](usize size)
{
    return ccAllocateFrom(0, size, 0, __builtin_return_address(0));
}

void* operator new(usize size, std::align_val_t align)
{
    return ccAllocateFrom(static_cast<unsigned int>(align), size, 0, __builtin_return_address(0));
}

void* operator new[](usize size, std::align_val_t align)
{
    return ccAllocateFrom(static_cast<unsigned int>(align), size, 0, __builtin_return_address(0));
}
