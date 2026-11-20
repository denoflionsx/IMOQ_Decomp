#include "NMWException.h"
#include "mwUtils_PS2.h"

GlobalDestructorChain* __global_destructor_chain;
PTMF __ptmf_null = { 0, 0, { 0 } };

static void __call_static_initializers(StaticInitializer* begin, StaticInitializer* end)
{
    while (begin < end) {
        (*begin)();
        begin++;
    }
}

void __initialize_cpp_rts(StaticInitializer* si_start, StaticInitializer* si_end, ExceptionTableIndex* et_start, ExceptionTableIndex* et_end)
{
    __call_static_initializers(si_start, si_end);
}

extern "C" void __initialize_cpp_rts_overlay(StaticInitializer* si_start, StaticInitializer* si_end, void* et_start, void* et_end)
{
    __call_static_initializers(si_start, si_end);
}

void* __register_global_object(void* object, ConstructorDestructor destructor, GlobalDestructorChain* regmem)
{
    regmem->next = __global_destructor_chain;
    regmem->destructor = destructor;
    regmem->object = object;
    __global_destructor_chain = regmem;
    return object;
}

extern "C" void __destroy_global_chain(void)
{
    GlobalDestructorChain* current;

    while ((current = __global_destructor_chain) != 0) {
        __global_destructor_chain = current->next;
        DTORCALL_COMPLETE(current->destructor, current->object);
    }
}
