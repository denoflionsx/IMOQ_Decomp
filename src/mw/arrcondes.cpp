#include "MWCPlusLib.h"

struct ArrayHeader {
    unsigned int size;
    unsigned int count;
    char reserved[8];
}; /* size 0x10 */

class __partial_array_destructor {
private:
    void* p;
    size_t size;
    size_t n;
    ConstructorDestructor dtor;

public:
    size_t i;

    __partial_array_destructor(void* array, size_t elementsize, size_t nelements, ConstructorDestructor destructor)
    {
        p = array;
        size = elementsize;
        n = nelements;
        dtor = destructor;
        i = n;
    }

    ~__partial_array_destructor()
    {
        char* ptr;

        if (i < n && dtor) {
            for (ptr = (char*)p + size * i; i > 0; i--) {
                ptr -= size;
                DTORCALL_COMPLETE(dtor, ptr);
            }
        }
    }
};

void* __construct_new_array(void* block, ConstructorDestructor ctor, ConstructorDestructor dtor, size_t size, size_t n)
{
    char* ptr;

    if ((ptr = (char*)block) != 0L) {
        ArrayHeader* p = (ArrayHeader*)ptr;

        p->size = size;
        p->count = n;
        ptr += sizeof(ArrayHeader);

        if (ctor) {
            __partial_array_destructor pad(ptr, size, n, dtor);
            char* p;

            for (pad.i = 0, p = (char*)ptr; pad.i < n; pad.i++, p += size) {
                CTORCALL_COMPLETE(ctor, p);
            }
        }
    }

    return ptr;
}

void __construct_array(void* ptr, ConstructorDestructor ctor, ConstructorDestructor dtor, size_t size, size_t n)
{
    __partial_array_destructor pad(ptr, size, n, dtor);
    char* p;

    for (pad.i = 0, p = (char*)ptr; pad.i < n; pad.i++, p += size) {
        CTORCALL_COMPLETE(ctor, p);
    }
}

void __destroy_arr(void* block, ConstructorDestructor dtor, size_t size, size_t n)
{
    char* p;

    for (p = (char*)block + size * n; n > 0; n--) {
        p -= size;
        DTORCALL_COMPLETE(dtor, p);
    }
}

void __destroy_new_array(void* block, ConstructorDestructor dtor)
{
    if (block) {
        if (dtor) {
            size_t i, objects, objectsize;
            char* p;
            ArrayHeader* header = (ArrayHeader*)block - 1;

            objectsize = header->size;
            objects = header->count;
            p = (char*)block + objectsize * objects;
            for (i = 0; i < objects; i++) {
                p -= objectsize;
                DTORCALL_COMPLETE(dtor, p);
            }
        }

        ::operator delete[]((ArrayHeader*)block - 1);
    }
}

void* __destroy_new_array2(void* block, ConstructorDestructor dtor)
{
    if (block == 0) {
        return 0;
    }

    if (dtor) {
        size_t index, objects, objectsize;
        char* element;
        ArrayHeader* header = static_cast<ArrayHeader*>(block) - 1;

        objectsize = header->size;
        objects = header->count;
        element = static_cast<char*>(block) + objectsize * objects;
        for (index = 0; index < objects; index++) {
            element -= objectsize;
            DTORCALL_COMPLETE(dtor, element);
        }
    }

    return static_cast<ArrayHeader*>(block) - 1;
}

void __destroy_new_array3(void* block, ConstructorDestructor dtor, void* dealloc_func, short has_size_t_param)
{
    size_t index, objects, objectsize;
    char* element;
    ArrayHeader* header;

    if (block) {
        header = static_cast<ArrayHeader*>(block) - 1;
        objectsize = header->size;
        objects = header->count;
        if (dtor) {
            for (index = 0, element = static_cast<char*>(block) + objects * objectsize; index < objects; index++) {
                element -= objectsize;
                DTORCALL_COMPLETE(dtor, element);
            }
        }

        if (dealloc_func) {
            if (has_size_t_param) {
                reinterpret_cast<void (*)(void*, size_t)>(dealloc_func)(header, objects * objectsize + static_cast<long>(sizeof(ArrayHeader)));
            }
            else {
                reinterpret_cast<void (*)(void*)>(dealloc_func)(header);
            }
        }
    }
}
