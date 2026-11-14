#include "NMWException.h"

void* __register_global_object(void* object, ConstructorDestructor destructor, GlobalDestructorChain* regmem)
{
    regmem->next = __global_destructor_chain;
    regmem->destructor = destructor;
    regmem->object = object;
    __global_destructor_chain = regmem;
    return object;
}

GlobalDestructorChain* __global_destructor_chain;
