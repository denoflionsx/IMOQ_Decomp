#include "eetypes.h"
#include "include_asm.h"

// Preserve ordinary call frames in the runtime entry points.
#pragma tailcall off
#pragma sdata off

typedef unsigned int size_t;
typedef void* ConstructorDestructor;
typedef void (*ObjectCallback)(void*, int);
#define CTORCALL_COMPLETE(ctor, objptr) (((ObjectCallback)ctor)(objptr, 1))
#define DTORCALL_COMPLETE(dtor, objptr) (((ObjectCallback)dtor)(objptr, -1))

struct ArrayHeader {
    unsigned int size;
    unsigned int count;
    char reserved[8];
}; /* size 0x10 */
struct GlobalDestructorChain {
    GlobalDestructorChain* next;
    ConstructorDestructor destructor;
    void* object;
}; /* size 0xC */
struct CatchInfo {
    void* object;
    const char* type;
    ObjectCallback destructor;
    void* adjusted;
    void* pointerValue;
    char* action;
}; /* size 0x18 */
struct RegisterContext {
    /* 0x000 */ u_long128 regs[32];
    /* 0x200 */ unsigned int frameSize;
    /* 0x204 */ unsigned int regOffset;
    /* 0x208 */ unsigned int regCount;
    /* 0x20C */ int flags10;
    /* 0x210 */ int usesFp;
    /* 0x214 */ unsigned int fpCount;
    /* 0x218 */ unsigned int fpregs[32];
}; /* size 0x2A0 */
struct ThrowContext {
    /* 0x000 */ const char* type;
    /* 0x004 */ void* object;
    /* 0x008 */ ObjectCallback destructor;
    /* 0x00C */ CatchInfo* recent;
    /* 0x010 */ char* pc;
    /* 0x014 */ char* sp;
    /* 0x018 */ char* frame;
    /* 0x01C */ char* originalSp;
    /* 0x020 */ RegisterContext registers;
}; /* size 0x2C0 */

struct ExceptionRecord {
    char* start;
    unsigned int length;
    char* unwind;
}; /* size 0xC */
struct ExceptionInfo {
    char* function;
    char* unwind;
    char* action;
    ExceptionRecord* begin;
    ExceptionRecord* end;
    float field14[1];
}; /* size 0x18 */
struct ActionIterator {
    ExceptionInfo info;
    ThrowContext context;
}; /* size 0x2E0 */

extern "C" GlobalDestructorChain* __global_destructor_chain;
extern "C" ExceptionRecord __exception_table_start__[];
extern "C" ExceptionRecord __exception_table_end__[];
extern "C" void abort(void);
void* operator new(unsigned int);
void operator delete(void*);
void operator delete[](void*);

namespace std {
class exception {
public:
    virtual ~exception();
    virtual const char* what() const;
};
static void dthandler();
static void (*thandler)() = dthandler;
void terminate();
}

char* __DecodeUnsignedNumber(char*, unsigned int*);
char* __DecodeSignedNumber(char*, int*);
char* __SkipUnwindInfo(char*);
int __FindExceptionTable(ExceptionInfo*, char*);
void __SetupFrameInfo(ThrowContext*, ExceptionInfo*);
char* __PopStackFrame(ThrowContext*, ExceptionInfo*);
void __ThrowHandler(ThrowContext*);
static char* FindExceptionHandler(ThrowContext*, ExceptionInfo*, long*);
static CatchInfo* FindMostRecentException(ThrowContext*, ExceptionInfo*);
static void UnwindStack(ThrowContext*, ExceptionInfo*, char*);
static unsigned char NextAction(ActionIterator*);
static void FindExceptionRecord(char*, ExceptionInfo*);
void __TransferControl(ThrowContext*, ExceptionInfo*, char*);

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

extern "C" void __destroy_new_array(void* block, ConstructorDestructor dtor)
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

extern "C" void __destroy_arr(void* block, ConstructorDestructor dtor, size_t size, size_t n)
{
    char* p;
    for (p = (char*)block + size * n; n > 0; n--) {
        p -= size;
        DTORCALL_COMPLETE(dtor, p);
    }
}

extern "C" void __construct_array(void* ptr, ConstructorDestructor ctor, ConstructorDestructor dtor, size_t size, size_t n)
{
    __partial_array_destructor pad(ptr, size, n, dtor);
    char* p;

    for (pad.i = 0, p = (char*)ptr; pad.i < n; pad.i++, p += size) {
        CTORCALL_COMPLETE(ctor, p);
    }
}

extern "C" void* __construct_new_array(void* block, ConstructorDestructor ctor, ConstructorDestructor dtor, size_t size, size_t n)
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

void operator delete[](void* p)
{
    ::operator delete(p);
}

INCLUDE_RODATA("asm/main/nonmatchings/mw/runtime", lit196);
INCLUDE_RODATA("asm/main/nonmatchings/mw/runtime", __RTTI__Q23std9exception_3485F0);

std::exception::~exception()
{
}

const char* std::exception::what() const
{
    return "exception";
}

void* operator new[](unsigned int size)
{
    return ::operator new(size);
}

extern "C" char __throw_catch_compare(const char* throwtype, const char* catchtype, long* offset_result)
{
    const char* cptr1;
    const char* cptr2;

    *offset_result = 0;

    if ((cptr2 = catchtype) == 0) {
        return true;
    }

    cptr1 = throwtype;

    if (*cptr2 == 'P') {
        cptr2++;
        if (*cptr2 == 'C') {
            cptr2++;
        }
        if (*cptr2 == 'V') {
            cptr2++;
        }
        if (*cptr2 == 'v') {
            if (*cptr1 == 'P' || *cptr1 == '*') {
                return true;
            }
        }
        cptr2 = catchtype;
    }

    switch (*cptr1) {
    case '*':
    case '!':
        if (*cptr1++ != *cptr2++) {
            return false;
        }
        for (;;) {
            if (*cptr1 == *cptr2++) {
                if (*cptr1++ == '!') {
                    long offset;

                    for (offset = 0; *cptr1 != '!';) {
                        offset = offset * 10 + *cptr1++ - '0';
                    }
                    *offset_result = offset;
                    return true;
                }
            }
            else {
                while (*cptr1++ != '!') {
                }
                while (*cptr1++ != '!') {
                }
                if (*cptr1 == 0) {
                    return false;
                }

                cptr2 = catchtype + 1;
            }
        }
        return false;
    }

    while ((*cptr1 == 'P' || *cptr1 == 'R') && *cptr1 == *cptr2) {
        cptr1++;
        cptr2++;

        if (*cptr2 == 'C') {
            if (*cptr1 == 'C') {
                cptr1++;
            }
            cptr2++;
        }
        if (*cptr1 == 'C') {
            return false;
        }

        if (*cptr2 == 'V') {
            if (*cptr1 == 'V') {
                cptr1++;
            }
            cptr2++;
        }
        if (*cptr1 == 'V') {
            return false;
        }
    }

    for (; *cptr1 == *cptr2; cptr1++, cptr2++) {
        if (*cptr1 == 0) {
            return true;
        }
    }

    return false;
}

#pragma dont_inline on

void std::terminate()
{
    thandler();
}

#pragma dont_inline off

static void std::dthandler()
{
    abort();
}

extern "C" void* __register_global_object(void* object, ConstructorDestructor destructor, GlobalDestructorChain* regmem)
{
    regmem->next = __global_destructor_chain;
    regmem->destructor = destructor;
    regmem->object = object;
    __global_destructor_chain = regmem;
    return object;
}

extern "C" void __initialize_cpp_rts(void (**begin)(), void (**end)())
{
    void (**current)() = begin;
    while (current < end) {
        (*current)();
        current++;
    }
}

#pragma dont_inline on

char* __DecodeUnsignedNumber(char* stream, unsigned int* result)
{
    // Low prefix bits select a one-, two-, three-, or four-byte encoding.
    unsigned int first = (unsigned char)stream[0];
    if (!(first & 1)) {
        *result = first >> 1;
        return stream + 1;
    }
    unsigned int second = (unsigned char)stream[1];
    if (!(first & 2)) {
        *result = ((first >> 2) << 8) | second;
        return stream + 2;
    }
    unsigned int third = (unsigned char)stream[2];
    if (!(first & 4)) {
        *result = ((first >> 3) << 16) | (second << 8) | third;
        return stream + 3;
    }
    *result = ((first >> 3) << 24) | (second << 16) | (third << 8) | (unsigned char)stream[3];
    return stream + 4;
}

char* __DecodeSignedNumber(char* stream, int* result)
{
    int first = stream[0];
    if (!(first & 1)) {
        *result = first >> 1;
        return stream + 1;
    }
    unsigned int second = (unsigned char)stream[1];
    if (!(first & 2)) {
        *result = ((first >> 2) << 8) | second;
        return stream + 2;
    }
    unsigned int third = (unsigned char)stream[2];
    if (!(first & 4)) {
        *result = ((first >> 3) << 16) | (second << 8) | third;
        return stream + 3;
    }
    *result = ((first >> 3) << 24) | (second << 16) | (third << 8) | (unsigned char)stream[3];
    return stream + 4;
}

#pragma dont_inline off

extern "C" void __end__catch(CatchInfo* info)
{
    void* object = info->object;
    if (object) {
        ObjectCallback destructor = info->destructor;
        if (destructor) {
            destructor(object, -1);
        }
    }
}

// Unwind records encode pointers as four little-endian bytes without alignment.
static inline unsigned int ReadUnalignedWord(const char* p)
{
    const unsigned char* bytes = (const unsigned char*)p;
    return bytes[0] | (bytes[1] << 8) | (bytes[2] << 16) | (bytes[3] << 24);
}

static inline unsigned char CurrentAction(ActionIterator* iterator)
{
    return iterator->info.action ? *(unsigned char*)iterator->info.action & 31 : 0;
}

#ifdef NON_MATCHING
void __ThrowHandler(ThrowContext* context)
{
    ExceptionInfo info;
    unsigned int target;
    int catchOffset;
    long offset;

    FindExceptionRecord(context->pc, &info);
    if (!info.unwind) {
        std::terminate();
    }
    __SetupFrameInfo(context, &info);
    if (!context->type) {
        context->recent = FindMostRecentException(context, &info);
    }
    else {
        context->recent = 0;
    }
    char* handler = FindExceptionHandler(context, &info, &offset);
    const char* catchType = (const char*)ReadUnalignedWord(handler + 1);
    char* data = __DecodeUnsignedNumber(handler + 5, &target);
    __DecodeSignedNumber(data, &catchOffset);
    UnwindStack(context, &info, handler);
    CatchInfo* caught = (CatchInfo*)(context->frame + catchOffset);
    caught->object = context->object;
    caught->type = context->type;
    caught->destructor = context->destructor;
    if (*context->type == '*') {
        caught->adjusted = &caught->pointerValue;
        caught->pointerValue = (char*)*(void**)context->object + offset;
    }
    else {
        caught->adjusted = (char*)context->object + offset;
    }
    __TransferControl(context, &info, info.function + target);
}
#else
INCLUDE_ASM("asm/main/nonmatchings/mw/runtime", __ThrowHandler__FP12ThrowContext);
#endif

#ifdef NON_MATCHING
static char* FindExceptionHandler(ThrowContext* context, ExceptionInfo* info, long* offset)
{
    ActionIterator iterator;
    iterator.info = *info;
    iterator.context = *context;
    unsigned char action = CurrentAction(&iterator);
    for (;;) {
        switch (action) {
        case 12: {
            char* data = iterator.info.action;
            const char* type = (const char*)ReadUnalignedWord(data + 1);
            unsigned int target;
            int catchOffset;
            data = __DecodeUnsignedNumber(data + 5, &target);
            __DecodeSignedNumber(data, &catchOffset);
            if (__throw_catch_compare(context->type, type, offset)) {
                return iterator.info.action;
            }
            break;
        }
        case 15: {
            unsigned int count;
            unsigned int target;
            int catchOffset;
            char* data = __DecodeUnsignedNumber(iterator.info.action + 1, &count);
            data = __DecodeUnsignedNumber(data, &target);
            data = __DecodeSignedNumber(data, &catchOffset);
            const char* type = context->type;
            unsigned int i;
            long unusedOffset;
            for (i = 0; i < count; i++, data += 4) {
                if (__throw_catch_compare(type, (const char*)ReadUnalignedWord(data), &unusedOffset)) {
                    break;
                }
            }
            if (i == count) {
                char* handler = iterator.info.action;
                UnwindStack(context, info, handler);
                CatchInfo* caught = (CatchInfo*)(context->frame + catchOffset);
                caught->object = context->object;
                caught->type = context->type;
                caught->destructor = context->destructor;
                caught->action = handler;
                __TransferControl(context, info, info->function + target);
            }
            break;
        }
        case 0:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        case 13:
            break;
        default:
            std::terminate();
            return iterator.info.action;
        }
        action = NextAction(&iterator);
    }
}
#else
INCLUDE_ASM("asm/main/nonmatchings/mw/runtime", FindExceptionHandler__FP12ThrowContextP13ExceptionInfoPl);
#endif

static CatchInfo* FindMostRecentException(ThrowContext* context, ExceptionInfo* info)
{
    ActionIterator iterator;
    iterator.info = *info;
    iterator.context = *context;
    unsigned char action = CurrentAction(&iterator);
    for (;;) {
        switch (action) {
        default:
            std::terminate();
            break;
        case 0:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
        case 15:
            action = NextAction(&iterator);
            continue;
        case 13:
            break;
        }
        break;
    }
    int offset;
    __DecodeSignedNumber(iterator.info.action + 1, &offset);
    CatchInfo* caught = (CatchInfo*)(iterator.context.frame + offset);
    context->type = caught->type;
    context->object = caught->object;
    context->destructor = 0;
    context->recent = caught;
    return caught;
}

#ifdef NON_MATCHING
// Low five bits select the action; 0x20/0x40 select saved-register operands.
// Bit 0x80 ends the action list after this cleanup.
static void UnwindStack(ThrowContext* context, ExceptionInfo* info, char* handler)
{
    for (;;) {
        while (!info->action) {
            FindExceptionRecord(__PopStackFrame(context, info), info);
            if (!info->unwind) {
                std::terminate();
            }
            __SetupFrameInfo(context, info);
        }
        char* action = info->action;
        unsigned char flags = *action;
        switch (flags & 31) {
        case 1: {
            int offset;
            __DecodeSignedNumber(action + 1, &offset);
            info->action += offset;
            break;
        }
        case 2: {
            int offset;
            char* data = __DecodeSignedNumber(action + 1, &offset);
            ConstructorDestructor dtor = (ConstructorDestructor)ReadUnalignedWord(data);
            DTORCALL_COMPLETE(dtor, context->frame + offset);
            info->action = data + 4;
            break;
        }
        case 3: {
            int condition;
            int offset;
            char* data = __DecodeSignedNumber(action + 1, &condition);
            data = __DecodeSignedNumber(data, &offset);
            ConstructorDestructor dtor = (ConstructorDestructor)ReadUnalignedWord(data);
            char* next = data + 4;
            char value;
            if (flags & 0x40) {
                value = (char)context->registers.regs[condition];
            }
            else {
                value = *(char*)(context->frame + condition);
            }
            if (value) {
                DTORCALL_COMPLETE(dtor, context->frame + offset);
            }
            info->action = next;
            break;
        }
        case 4: {
            int offset;
            char* data = __DecodeSignedNumber(action + 1, &offset);
            ConstructorDestructor dtor = (ConstructorDestructor)ReadUnalignedWord(data);
            char* next = data + 4;
            void* object;
            if (flags & 0x20) {
                object = (void*)context->registers.regs[offset];
            }
            else {
                object = *(void**)(context->frame + offset);
            }
            DTORCALL_COMPLETE(dtor, object);
            info->action = next;
            break;
        }
        case 5: {
            int offset;
            unsigned int count;
            unsigned int size;
            char* data = __DecodeSignedNumber(action + 1, &offset);
            data = __DecodeUnsignedNumber(data, &count);
            data = __DecodeUnsignedNumber(data, &size);
            ConstructorDestructor dtor = (ConstructorDestructor)ReadUnalignedWord(data);
            char* object = context->frame + offset + count * size;
            while (count) {
                object -= size;
                DTORCALL_COMPLETE(dtor, object);
                count--;
            }
            info->action = data + 4;
            break;
        }
        case 6:
        case 7: {
            int pointerOffset;
            int objectOffset;
            char* data = __DecodeSignedNumber(action + 1, &pointerOffset);
            data = __DecodeSignedNumber(data, &objectOffset);
            ConstructorDestructor dtor = (ConstructorDestructor)ReadUnalignedWord(data);
            char* next = data + 4;
            char* object;
            if (flags & 0x20) {
                object = (char*)context->registers.regs[pointerOffset];
            }
            else {
                object = *(char**)(context->frame + pointerOffset);
            }
            ((ObjectCallback)dtor)(object + objectOffset, (flags & 31) == 6 ? 0 : -1);
            info->action = next;
            break;
        }
        case 8: {
            int condition;
            int pointerOffset;
            int objectOffset;
            char* data = __DecodeSignedNumber(action + 1, &condition);
            data = __DecodeSignedNumber(data, &pointerOffset);
            data = __DecodeSignedNumber(data, &objectOffset);
            ConstructorDestructor dtor = (ConstructorDestructor)ReadUnalignedWord(data);
            char* next = data + 4;
            char value;
            if (flags & 0x40) {
                value = (char)context->registers.regs[condition];
            }
            else {
                value = *(char*)(context->frame + condition);
            }
            if (value) {
                char* object;
                if (flags & 0x20) {
                    object = (char*)context->registers.regs[pointerOffset];
                }
                else {
                    object = *(char**)(context->frame + pointerOffset);
                }
                DTORCALL_COMPLETE(dtor, object + objectOffset);
            }
            info->action = next;
            break;
        }
        case 9: {
            int pointerOffset;
            int objectOffset;
            unsigned int count;
            unsigned int size;
            char* data = __DecodeSignedNumber(action + 1, &pointerOffset);
            data = __DecodeSignedNumber(data, &objectOffset);
            data = __DecodeUnsignedNumber(data, &count);
            data = __DecodeUnsignedNumber(data, &size);
            ConstructorDestructor dtor = (ConstructorDestructor)ReadUnalignedWord(data);
            char* next = data + 4;
            char* object;
            if (flags & 0x20) {
                object = (char*)context->registers.regs[pointerOffset];
            }
            else {
                object = *(char**)(context->frame + pointerOffset);
            }
            object += objectOffset + count * size;
            while (count) {
                object -= size;
                DTORCALL_COMPLETE(dtor, object);
                count--;
            }
            info->action = next;
            break;
        }
        case 10: {
            int offset;
            char* data = __DecodeSignedNumber(action + 1, &offset);
            void (*cleanup)(void*) = (void (*)(void*))ReadUnalignedWord(data);
            char* next = data + 4;
            void* object;
            if (flags & 0x20) {
                object = (void*)context->registers.regs[offset];
            }
            else {
                object = *(void**)(context->frame + offset);
            }
            cleanup(object);
            info->action = next;
            break;
        }
        case 11: {
            int condition;
            int pointerOffset;
            char* data = __DecodeSignedNumber(action + 1, &condition);
            data = __DecodeSignedNumber(data, &pointerOffset);
            void (*cleanup)(void*) = (void (*)(void*))ReadUnalignedWord(data);
            char value;
            if (flags & 0x40) {
                value = (char)context->registers.regs[condition];
            }
            else {
                value = *(char*)(context->frame + condition);
            }
            if (value) {
                void* object;
                if (flags & 0x20) {
                    object = (void*)context->registers.regs[pointerOffset];
                }
                else {
                    object = *(void**)(context->frame + pointerOffset);
                }
                cleanup(object);
            }
            info->action = data + 4;
            break;
        }
        case 12: {
            if (handler == action) {
                return;
            }
            const char* type = (const char*)ReadUnalignedWord(action + 1);
            unsigned int target;
            int offset;
            char* data = __DecodeUnsignedNumber(action + 5, &target);
            info->action = __DecodeSignedNumber(data, &offset);
            break;
        }
        case 13: {
            int offset;
            char* next = __DecodeSignedNumber(action + 1, &offset);
            CatchInfo* caught = (CatchInfo*)(context->frame + offset);
            if (caught->destructor) {
                if (context->object == caught->object) {
                    context->destructor = caught->destructor;
                }
                else {
                    DTORCALL_COMPLETE(caught->destructor, caught->object);
                }
            }
            info->action = next;
            break;
        }
        case 15: {
            if (handler == action) {
                return;
            }
            unsigned int count;
            unsigned int target;
            int offset;
            char* data = __DecodeUnsignedNumber(action + 1, &count);
            data = __DecodeUnsignedNumber(data, &target);
            info->action = __DecodeSignedNumber(data, &offset) + count * 4;
            break;
        }
        default:
            std::terminate();
            break;
        }
        if (flags & 0x80) {
            info->action = 0;
        }
    }
}
#else
INCLUDE_ASM("asm/main/nonmatchings/mw/runtime", UnwindStack__FP12ThrowContextP13ExceptionInfoPc);
#endif

#ifdef NON_MATCHING
static unsigned char NextAction(ActionIterator* iterator)
{
    char* action;
    for (;;) {
        action = iterator->info.action;
        if (action && !(*action & 0x80)) {
            break;
        }
        FindExceptionRecord(__PopStackFrame(&iterator->context, &iterator->info), &iterator->info);
        if (!iterator->info.unwind) {
            std::terminate();
        }
        __SetupFrameInfo(&iterator->context, &iterator->info);
        if (iterator->info.action) {
            goto follow_jumps;
        }
    }
    switch (*action & 31) {
    case 2: {
        int offset;
        iterator->info.action = __DecodeSignedNumber(action + 1, &offset) + 4;
        break;
    }
    case 3: {
        int condition, offset;
        char* data = __DecodeSignedNumber(action + 1, &condition);
        iterator->info.action = __DecodeSignedNumber(data, &offset) + 4;
        break;
    }
    case 4: {
        int offset;
        iterator->info.action = __DecodeSignedNumber(action + 1, &offset) + 4;
        break;
    }
    case 5: {
        int offset;
        unsigned int count, size;
        char* data = __DecodeSignedNumber(action + 1, &offset);
        data = __DecodeUnsignedNumber(data, &count);
        iterator->info.action = __DecodeUnsignedNumber(data, &size) + 4;
        break;
    }
    case 6:
    case 7: {
        int pointerOffset, objectOffset;
        char* data = __DecodeSignedNumber(action + 1, &pointerOffset);
        iterator->info.action = __DecodeSignedNumber(data, &objectOffset) + 4;
        break;
    }
    case 8: {
        int condition, pointerOffset, objectOffset;
        char* data = __DecodeSignedNumber(action + 1, &condition);
        data = __DecodeSignedNumber(data, &pointerOffset);
        iterator->info.action = __DecodeSignedNumber(data, &objectOffset) + 4;
        break;
    }
    case 9: {
        int pointerOffset, objectOffset;
        unsigned int count, size;
        char* data = __DecodeSignedNumber(action + 1, &pointerOffset);
        data = __DecodeSignedNumber(data, &objectOffset);
        data = __DecodeUnsignedNumber(data, &count);
        iterator->info.action = __DecodeUnsignedNumber(data, &size) + 4;
        break;
    }
    case 10: {
        int offset;
        iterator->info.action = __DecodeSignedNumber(action + 1, &offset) + 4;
        break;
    }
    case 11: {
        int condition, pointerOffset;
        char* data = __DecodeSignedNumber(action + 1, &condition);
        iterator->info.action = __DecodeSignedNumber(data, &pointerOffset) + 4;
        break;
    }
    case 12: {
        const char* type = (const char*)ReadUnalignedWord(action + 1);
        unsigned int target;
        int offset;
        char* data = __DecodeUnsignedNumber(action + 5, &target);
        iterator->info.action = __DecodeSignedNumber(data, &offset);
        break;
    }
    case 13: {
        int offset;
        iterator->info.action = __DecodeSignedNumber(action + 1, &offset);
        break;
    }
    case 15: {
        unsigned int count, target;
        int offset;
        char* data = __DecodeUnsignedNumber(action + 1, &count);
        data = __DecodeUnsignedNumber(data, &target);
        iterator->info.action = __DecodeSignedNumber(data, &offset) + count * 4;
        break;
    }
    default:
        std::terminate();
        break;
    }
follow_jumps:
    while ((*(unsigned char*)iterator->info.action & 31) == 1) {
        int offset;
        __DecodeSignedNumber(iterator->info.action + 1, &offset);
        iterator->info.action += offset;
    }
    return *(unsigned char*)iterator->info.action & 31;
}
#else
INCLUDE_ASM("asm/main/nonmatchings/mw/runtime", NextAction__FP14ActionIterator);
#endif

#ifdef NON_MATCHING
static void FindExceptionRecord(char* pc, ExceptionInfo* info)
{
    info->unwind = 0;
    info->action = 0;
    if (__FindExceptionTable(info, pc)) {
        pc = (char*)((unsigned int)pc & ~1);
        int low = 0;
        int high = info->end - info->begin - 1;
        ExceptionRecord* record = 0;
        while (low <= high) {
            int middle = (low + high) >> 1;
            ExceptionRecord* current = &info->begin[middle];
            if (pc < current->start) {
                high = middle - 1;
            }
            else if (pc > current->start + (current->length & ~1)) {
                low = middle + 1;
            }
            else {
                record = current;
                break;
            }
        }
        if (record) {
            char* unwind;
            if (record->length & 1) {
                unwind = (char*)&record->unwind;
            }
            else {
                unwind = record->unwind;
            }
            info->unwind = unwind;
            info->function = record->start;
            unsigned int position = pc - record->start;
            char* data = __SkipUnwindInfo(info->unwind);
            unsigned int end = 0;
            for (;;) {
                unsigned int gap, size, offset;
                data = __DecodeUnsignedNumber(data, &gap);
                if (!gap) {
                    break;
                }
                unsigned int start = end + gap;
                data = __DecodeUnsignedNumber(data, &size);
                data = __DecodeUnsignedNumber(data, &offset);
                if (position < start) {
                    break;
                }
                end = start + size;
                if (position <= end) {
                    info->action = info->unwind + offset;
                    break;
                }
            }
        }
    }
}
#else
INCLUDE_ASM("asm/main/nonmatchings/mw/runtime", FindExceptionRecord__FPcP13ExceptionInfo);
#endif

INCLUDE_ASM("asm/main/nonmatchings/mw/runtime", __TransferControl__FP12ThrowContextP13ExceptionInfoPc);

INCLUDE_ASM("asm/main/nonmatchings/mw/runtime", __throw);

char* __SkipUnwindInfo(char* data)
{
    unsigned int value;
    int hasFloats = *data & 0x40;
    data = __DecodeUnsignedNumber(data + 1, &value);
    data = __DecodeUnsignedNumber(data, &value);
    if (hasFloats) {
        data = __DecodeUnsignedNumber(data, &value);
    }
    return data;
}

int __FindExceptionTable(ExceptionInfo* info, char* pc)
{
    info->begin = __exception_table_start__;
    info->end = __exception_table_end__;
    return 1;
}

void __SetupFrameInfo(ThrowContext* context, ExceptionInfo* info)
{
    char* data = info->unwind;
    int hasFloats = *data & 0x40;
    context->registers.usesFp = *data & 0x20;
    context->registers.flags10 = *data & 0x10;
    context->registers.regCount = *data & 15;
    data = __DecodeUnsignedNumber(data + 1, &context->registers.frameSize);
    data = __DecodeUnsignedNumber(data, &context->registers.regOffset);
    if (context->registers.usesFp) {
        context->frame = (char*)context->registers.regs[30];
    }
    else {
        context->frame = context->sp;
    }
    if (hasFloats) {
        __DecodeUnsignedNumber(data, &context->registers.fpCount);
    }
    else {
        context->registers.fpCount = 0;
    }
}

#ifdef NON_MATCHING
char* __PopStackFrame(ThrowContext* context, ExceptionInfo* info)
{
    unsigned long regCount = context->registers.regCount;
    int hasFloats = *info->unwind & 0x40;
    unsigned long frameSize = context->registers.frameSize;
    unsigned long regOffset = context->registers.regOffset;
    unsigned long fpCount;
    char* floatEnd;
    char* savedEnd;
    if (hasFloats) {
        fpCount = context->registers.fpCount;
        floatEnd = context->frame + (int)regOffset + (int)((fpCount * 4 + 15) & ~15UL);
        savedEnd = (char*)((unsigned long)floatEnd + regCount * 16);
    }
    else {
        savedEnd = context->frame + (int)regOffset + (int)(regCount * 16);
    }
    if (context->registers.usesFp) {
        savedEnd += 16;
    }
    char* pc = *(char**)savedEnd;
    if (context->registers.usesFp) {
        savedEnd -= 16;
        context->registers.regs[30] = *(u_long128*)savedEnd;
    }
    else if (regCount == 9) {
        savedEnd -= 16;
        regCount--;
        context->registers.regs[30] = *(u_long128*)savedEnd;
    }
    u_long128* registers = (u_long128*)(savedEnd - (int)regCount * 16);
    int i;
    for (i = 0; i < regCount; i++) {
        context->registers.regs[16 + i] = registers[i];
    }
    context->sp = context->frame + (int)frameSize;
    if (hasFloats) {
        unsigned int* floats = (unsigned int*)(floatEnd - (int)fpCount * 4);
        for (i = 0; i < fpCount; i++) {
            context->registers.fpregs[20 + i] = floats[i];
        }
    }
    return pc;
}
#else
INCLUDE_ASM("asm/main/nonmatchings/mw/runtime", __PopStackFrame__FP12ThrowContextP13ExceptionInfo);
#endif
