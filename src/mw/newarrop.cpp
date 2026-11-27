#include <new>
#include "system/sysmem.h"

void* operator new[](usize size)
{
    return ::operator new(size);
}

void* operator new(usize size, std::align_val_t align)
{
    return ccMemalign(static_cast<unsigned int>(align), size);
}

void* operator new[](usize size, std::align_val_t align)
{
    return ccMemalign(static_cast<unsigned int>(align), size);
}
