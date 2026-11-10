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
    /* 0x208 */ int regCount;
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
struct TargetExceptionInfo {
    /* 0x00 */ float field0;
}; /* size 0x4 */

struct ExceptionInfo {
    char* function;
    char* unwind;
    char* action;
    ExceptionRecord* begin;
    ExceptionRecord* end;
    /* 0x14 */ TargetExceptionInfo target;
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

enum {
    SKIP = 0,
    APPLY = 1,
    REGPTR = 0x20,
    REGCOND = 0x40,
    EXACTION_MASK = 31,
    EXACTION_ENDBIT = 0x80
};

typedef void (*DeleteFunc)(void*);
typedef unsigned char exaction_type;
typedef char local_cond_type;
typedef char vbase_ctor_arg_type;

static inline char* DecodeAddress(char* p, void** result)
{
    unsigned int address = ReadUnalignedWord(p);
    *result = (void*)address;
    return p + 4;
}

static inline void Branch(ExceptionInfo* info)
{
    int offset;
    __DecodeSignedNumber(info->action + 1, &offset);
    info->action += offset;
}

static inline void DestroyLocal(int apply, ExceptionInfo* info, ThrowContext* context)
{
    char* ap = info->action;
    int local;
    void* dtor;

    ap += sizeof(exaction_type);
    ap = __DecodeSignedNumber(ap, &local);
    dtor = (void*)(((unsigned char*)ap)[0] | (((unsigned char*)ap)[1] << 8) | (((unsigned char*)ap)[2] << 16) | (((unsigned char*)ap)[3] << 24));

    if (apply) {
        DTORCALL_COMPLETE(dtor, (context->frame + local));
    }

    info->action = ap + 4;
}

static inline void DestroyLocalCond(int apply, ExceptionInfo* info, ThrowContext* context)
{
    char* ap = info->action;
    int regcond;
    int cond, local;
    void* dtor;
    local_cond_type destroyIt;

    regcond = *(exaction_type*)ap & REGCOND;
    ap += sizeof(exaction_type);
    ap = __DecodeSignedNumber(ap, &cond);
    ap = __DecodeSignedNumber(ap, &local);
    ap = DecodeAddress(ap, &dtor);

    if (apply) {
        if (regcond) {
            destroyIt = (local_cond_type)context->registers.regs[cond];
        }
        else {
            destroyIt = *(local_cond_type*)(context->frame + cond);
        }

        if (destroyIt) {
            DTORCALL_COMPLETE(dtor, (context->frame + local));
        }
    }

    info->action = ap;
}

static inline void DestroyLocalPointer(int apply, ExceptionInfo* info, ThrowContext* context)
{
    char* ap = info->action;
    int regptr;
    int ptr;
    void* dtor;
    void* objectptr;

    regptr = *(exaction_type*)ap & REGPTR;
    ap += sizeof(exaction_type);
    ap = __DecodeSignedNumber(ap, &ptr);
    ap = DecodeAddress(ap, &dtor);

    if (apply) {
        if (regptr) {
            objectptr = (void*)context->registers.regs[ptr];
        }
        else {
            objectptr = *(void**)(context->frame + ptr);
        }

        DTORCALL_COMPLETE(dtor, objectptr);
    }

    info->action = ap;
}

static inline void DestroyLocalArray(int apply, ExceptionInfo* info, ThrowContext* context)
{
    char* ap = info->action;
    int array;
    unsigned int nelements, elemsize, i;
    void* dtor;
    char* arrayptr;

    ap += sizeof(exaction_type);
    ap = __DecodeSignedNumber(ap, &array);
    ap = __DecodeUnsignedNumber(ap, &nelements);
    ap = __DecodeUnsignedNumber(ap, &elemsize);
    ap = DecodeAddress(ap, &dtor);

    if (apply) {
        arrayptr = (char*)(context->frame + array);
        for (arrayptr += nelements * elemsize, i = nelements; i > 0; i--) {
            arrayptr -= elemsize;
            DTORCALL_COMPLETE(dtor, arrayptr);
        }
    }

    info->action = ap;
}

static inline void DestroyBase(int apply, ExceptionInfo* info, ThrowContext* context)
{
    char* ap = info->action;
    int regptr;
    int ptr, offset;
    void* dtor;
    char* objectptr;

    regptr = *(exaction_type*)ap & REGPTR;
    ap += sizeof(exaction_type);
    ap = __DecodeSignedNumber(ap, &ptr);
    ap = __DecodeSignedNumber(ap, &offset);
    ap = DecodeAddress(ap, &dtor);

    if (apply) {
        if (regptr) {
            objectptr = (char*)context->registers.regs[ptr];
        }
        else {
            objectptr = *(char**)(context->frame + ptr);
        }

        ((ObjectCallback)dtor)(objectptr + offset, 0);
    }

    info->action = ap;
}

static inline void DestroyMember(int apply, ExceptionInfo* info, ThrowContext* context)
{
    char* ap = info->action;
    int regptr;
    int ptr, offset;
    void* dtor;
    char* objectptr;

    regptr = *(exaction_type*)ap & REGPTR;
    ap += sizeof(exaction_type);
    ap = __DecodeSignedNumber(ap, &ptr);
    ap = __DecodeSignedNumber(ap, &offset);
    ap = DecodeAddress(ap, &dtor);

    if (apply) {
        if (regptr) {
            objectptr = (char*)context->registers.regs[ptr];
        }
        else {
            objectptr = *(char**)(context->frame + ptr);
        }

        DTORCALL_COMPLETE(dtor, objectptr + offset);
    }

    info->action = ap;
}

static inline void DestroyMemberCond(int apply, ExceptionInfo* info, ThrowContext* context)
{
    char* ap = info->action;
    int regptr, regcond;
    int cond, ptr, offset;
    void* dtor;
    char* objectptr;
    vbase_ctor_arg_type destroyIt;

    regcond = *(exaction_type*)ap & REGCOND;
    regptr = *(exaction_type*)ap & REGPTR;
    ap += sizeof(exaction_type);
    ap = __DecodeSignedNumber(ap, &cond);
    ap = __DecodeSignedNumber(ap, &ptr);
    ap = __DecodeSignedNumber(ap, &offset);
    ap = DecodeAddress(ap, &dtor);

    if (apply) {
        if (regcond) {
            destroyIt = (vbase_ctor_arg_type)context->registers.regs[cond];
        }
        else {
            destroyIt = *(vbase_ctor_arg_type*)(context->frame + cond);
        }

        if (destroyIt) {
            if (regptr) {
                objectptr = (char*)context->registers.regs[ptr];
            }
            else {
                objectptr = *(char**)(context->frame + ptr);
            }

            DTORCALL_COMPLETE(dtor, objectptr + offset);
        }
    }

    info->action = ap;
}

static inline void DestroyMemberArray(int apply, ExceptionInfo* info, ThrowContext* context)
{
    char* ap = info->action;
    int regptr;
    int ptr, offset;
    unsigned int nelements, elemsize, i;
    void* dtor;
    char* arrayptr;

    regptr = *(exaction_type*)ap & REGPTR;
    ap += sizeof(exaction_type);
    ap = __DecodeSignedNumber(ap, &ptr);
    ap = __DecodeSignedNumber(ap, &offset);
    ap = __DecodeUnsignedNumber(ap, &nelements);
    ap = __DecodeUnsignedNumber(ap, &elemsize);
    ap = DecodeAddress(ap, &dtor);

    if (apply) {
        if (regptr) {
            arrayptr = (char*)context->registers.regs[ptr] + offset;
        }
        else {
            arrayptr = *(char**)(context->frame + ptr) + offset;
        }

        for (arrayptr += nelements * elemsize, i = nelements; i > 0; i--) {
            arrayptr -= elemsize;
            DTORCALL_COMPLETE(dtor, arrayptr);
        }
    }

    info->action = ap;
}

static inline void DeletePointer(int apply, ExceptionInfo* info, ThrowContext* context)
{
    char* ap = info->action;
    int ptr;
    void* deletefunc;
    char* objectptr;
    int regptr;

    regptr = *(exaction_type*)ap & REGPTR;
    ap += sizeof(exaction_type);
    ap = __DecodeSignedNumber(ap, &ptr);
    ap = DecodeAddress(ap, &deletefunc);

    if (apply) {
        if (regptr) {
            objectptr = (char*)context->registers.regs[ptr];
        }
        else {
            objectptr = *(char**)(context->frame + ptr);
        }

        ((DeleteFunc)deletefunc)(objectptr);
    }

    info->action = ap;
}

static inline void DeletePointerCond(int apply, ExceptionInfo* info, ThrowContext* context)
{
    char* ap = info->action;
    int cond, ptr;
    void* deletefunc;
    char* objectptr;
    int regptr, regcond;
    local_cond_type deleteIt;

    regcond = *(exaction_type*)ap & REGCOND;
    regptr = *(exaction_type*)ap & REGPTR;
    ap += sizeof(exaction_type);
    ap = __DecodeSignedNumber(ap, &cond);
    ap = __DecodeSignedNumber(ap, &ptr);
    ap = DecodeAddress(ap, &deletefunc);

    if (apply) {
        if (regcond) {
            deleteIt = (local_cond_type)context->registers.regs[cond];
        }
        else {
            deleteIt = *(local_cond_type*)(context->frame + cond);
        }

        if (deleteIt) {
            if (regptr) {
                objectptr = (char*)context->registers.regs[ptr];
            }
            else {
                objectptr = *(char**)(context->frame + ptr);
            }

            ((DeleteFunc)deletefunc)(objectptr);
        }
    }

    info->action = ap;
}

static inline void ActiveCatchBlock(int apply, ExceptionInfo* info, ThrowContext* context)
{
    char* ap = info->action;
    int cinfo_ref;
    CatchInfo* catchinfo;

    ap += sizeof(exaction_type);
    ap = __DecodeSignedNumber(ap, &cinfo_ref);

    if (apply) {
        catchinfo = (CatchInfo*)(context->frame + cinfo_ref);
        if (catchinfo->destructor) {
            if (context->object == catchinfo->object) {
                context->destructor = catchinfo->destructor;
            }
            else {
                DTORCALL_COMPLETE(catchinfo->destructor, catchinfo->object);
            }
        }
    }

    info->action = ap;
}

static inline void SkipCatchBlock(ExceptionInfo* info)
{
    char* p = info->action;
    char* type;
    unsigned int target;
    int offset;
    p += 1;
    p = DecodeAddress(p, (void**)&type);
    p = __DecodeUnsignedNumber(p, &target);
    p = __DecodeSignedNumber(p, &offset);
    info->action = p;
}

static inline void SkipSpecification(ExceptionInfo* info)
{
    char* p = info->action;
    unsigned int count, target;
    int offset;
    p = __DecodeUnsignedNumber(p + 1, &count);
    p = __DecodeUnsignedNumber(p, &target);
    p = __DecodeSignedNumber(p, &offset);
    info->action = p + count * 4;
}

void __ThrowHandler(ThrowContext* context)
{
    ExceptionInfo info;
    struct {
        const char* type;
        unsigned int target;
        int catchOffset;
    } catchblock;
    long offset;
    char* handler;
    char* data;
    CatchInfo* caught;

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
    handler = FindExceptionHandler(context, &info, &offset);
    data = handler;
    data = DecodeAddress(data + 1, (void**)&catchblock.type);
    catchblock.type = catchblock.type ? catchblock.type : 0;
    data = __DecodeUnsignedNumber(data, &catchblock.target);
    __DecodeSignedNumber(data, &catchblock.catchOffset);
    UnwindStack(context, &info, handler);
    caught = (CatchInfo*)(context->frame + (long)catchblock.catchOffset);
    // long is 64-bit here; the adjustment is applied to 32-bit pointer words.
    long adj = offset;
    caught->object = context->object;
    caught->type = context->type;
    caught->destructor = context->destructor;
    if (*context->type == '*') {
        caught->adjusted = &caught->pointerValue;
        *(int*)&caught->pointerValue = *(int*)context->object + adj;
    }
    else {
        caught->adjusted = (char*)context->object + adj;
    }
    __TransferControl(context, &info, info.function + catchblock.target);
}

// Whether the thrown type appears in an exception specification's type list. The name is ours.
static inline int IsSpecifiedType(const char* type, char* specs, unsigned int* count)
{
    unsigned int i;

    for (i = 0; i < *count; specs += 4, i++) {
        const char* spectype;
        long unused;

        DecodeAddress(specs, (void**)&spectype);
        if (__throw_catch_compare(type, spectype, &unused)) {
            return 1;
        }
    }
    return 0;
}

static char* FindExceptionHandler(ThrowContext* context, ExceptionInfo* info, long* offset)
{
    ActionIterator iterator;
    iterator.info = *info;
    iterator.context = *context;
    unsigned char action = CurrentAction(&iterator);
    for (;;) {
        switch (action) {
        case 12: {
            struct {
                const char* type;
                unsigned int target;
                int catchOffset;
            } catchblock;
            char* data = iterator.info.action;
            data = DecodeAddress(data + 1, (void**)&catchblock.type);
            catchblock.type = catchblock.type ? catchblock.type : 0;
            data = __DecodeUnsignedNumber(data, &catchblock.target);
            __DecodeSignedNumber(data, &catchblock.catchOffset);
            if (!__throw_catch_compare(context->type, catchblock.type, offset)) {
                break;
            }
            goto found;
        }
        case 15: {
            struct {
                unsigned int count;
                unsigned int target;
                int catchOffset;
                char* specs;
            } spec;
            char* data = __DecodeUnsignedNumber(iterator.info.action + 1, &spec.count);
            data = __DecodeUnsignedNumber(data, &spec.target);
            spec.specs = __DecodeSignedNumber(data, &spec.catchOffset);
            if (!IsSpecifiedType(context->type, spec.specs, &spec.count)) {
                char* handler = iterator.info.action;
                UnwindStack(context, info, handler);
                CatchInfo* caught = (CatchInfo*)(context->frame + spec.catchOffset);
                caught->object = context->object;
                caught->type = context->type;
                caught->destructor = context->destructor;
                caught->action = handler;
                __TransferControl(context, info, info->function + spec.target);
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
            goto found;
        }
        action = NextAction(&iterator);
    }
found:
    return iterator.info.action;
}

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

static void UnwindStack(ThrowContext* context, ExceptionInfo* info, char* handler)
{
    unsigned char action;
    for (;;) {
        if (!info->action) {
            FindExceptionRecord(__PopStackFrame(context, info), info);
            if (!info->unwind) {
                std::terminate();
            }
            __SetupFrameInfo(context, info);
            if (!info->action) {
                continue;
            }
        }
        action = *(unsigned char*)info->action;
        switch (action & EXACTION_MASK) {
        case 1:
            Branch(info);
            break;
        case 2:
            DestroyLocal(APPLY, info, context);
            break;
        case 3:
            DestroyLocalCond(APPLY, info, context);
            break;
        case 4:
            DestroyLocalPointer(APPLY, info, context);
            break;
        case 5:
            DestroyLocalArray(APPLY, info, context);
            break;
        case 6:
            DestroyBase(APPLY, info, context);
            break;
        case 7:
            DestroyMember(APPLY, info, context);
            break;
        case 8:
            DestroyMemberCond(APPLY, info, context);
            break;
        case 9:
            DestroyMemberArray(APPLY, info, context);
            break;
        case 10:
            DeletePointer(APPLY, info, context);
            break;
        case 11:
            DeletePointerCond(APPLY, info, context);
            break;
        case 12:
            if (handler == info->action) {
                return;
            }
            SkipCatchBlock(info);
            break;
        case 13:
            ActiveCatchBlock(APPLY, info, context);
            break;
        case 15:
            if (handler == info->action) {
                return;
            }
            SkipSpecification(info);
            break;
        default:
            std::terminate();
            break;
        }
        if (action & EXACTION_ENDBIT) {
            info->action = 0;
        }
    }
}

static unsigned char NextAction(ActionIterator* iterator)
{
    ExceptionInfo* info = &iterator->info;
    ThrowContext* context = &iterator->context;
    unsigned char action;
    for (;;) {
        if (!info->action || (*(unsigned char*)info->action & EXACTION_ENDBIT)) {
            FindExceptionRecord(__PopStackFrame(context, info), info);
            if (!info->unwind) {
                std::terminate();
            }
            __SetupFrameInfo(context, info);
            if (!info->action) {
                continue;
            }
        }
        else {
            switch (*(unsigned char*)info->action & EXACTION_MASK) {
            case 2:
                DestroyLocal(SKIP, info, context);
                break;
            case 3:
                DestroyLocalCond(SKIP, info, context);
                break;
            case 4:
                DestroyLocalPointer(SKIP, info, context);
                break;
            case 5:
                DestroyLocalArray(SKIP, info, context);
                break;
            case 6:
                DestroyBase(SKIP, info, context);
                break;
            case 7:
                DestroyMember(SKIP, info, context);
                break;
            case 8:
                DestroyMemberCond(SKIP, info, context);
                break;
            case 9:
                DestroyMemberArray(SKIP, info, context);
                break;
            case 10:
                DeletePointer(SKIP, info, context);
                break;
            case 11:
                DeletePointerCond(SKIP, info, context);
                break;
            case 12:
                SkipCatchBlock(info);
                break;
            case 13:
                ActiveCatchBlock(SKIP, info, context);
                break;
            case 15:
                SkipSpecification(info);
                break;
            default:
                std::terminate();
                break;
            }
        }
        while ((action = *(unsigned char*)info->action & EXACTION_MASK) == 1) {
            Branch(info);
        }
        return action;
    }
}

static inline ExceptionRecord* BinarySearch(ExceptionRecord* table, unsigned int count, char* pc)
{
    int low = 0;
    int middle;
    int high = count - 1;
    while (low <= high) {
        middle = (low + high) >> 1;
        ExceptionRecord* record = &table[middle];
        if (pc < record->start) {
            high = middle - 1;
        }
        else if (pc > record->start + (record->length & ~1)) {
            low = middle + 1;
        }
        else {
            return record;
        }
    }
    return 0;
}

static void FindExceptionRecord(char* pc, ExceptionInfo* info)
{
    ExceptionRecord* record;
    char* data;
    unsigned int position, currentPC, gap, size, offset;

    info->unwind = 0;
    info->action = 0;
    if (!__FindExceptionTable(info, pc)) {
        return;
    }
    pc = (char*)((long)(int)pc & ~1);
    if (!(record = BinarySearch(info->begin, info->end - info->begin, pc))) {
        return;
    }
    if (record->length & 1) {
        info->unwind = (char*)&record->unwind;
    }
    else {
        info->unwind = record->unwind;
    }
    info->function = record->start;
    position = pc - record->start;
    data = __SkipUnwindInfo(info->unwind);
    for (currentPC = 0;;) {
        data = __DecodeUnsignedNumber(data, &gap);
        if (!gap) {
            return;
        }
        data = __DecodeUnsignedNumber(data, &size);
        data = __DecodeUnsignedNumber(data, &offset);
        currentPC += gap;
        if (position < currentPC) {
            return;
        }
        currentPC += size;
        if (position <= currentPC) {
            break;
        }
    }
    info->action = info->unwind + offset;
}

// Restores the callee-saved registers the throw saved, then jumps to the handler.
asm void __TransferControl(ThrowContext* context, ExceptionInfo* info, char* address)
{
    .set noreorder
    lq s0, 0x120(a0)
    lq s1, 0x130(a0)
    lq s2, 0x140(a0)
    lq s3, 0x150(a0)
    lq s4, 0x160(a0)
    lq s5, 0x170(a0)
    lq s6, 0x180(a0)
    lq s7, 0x190(a0)
    lq fp, 0x200(a0)
    lwc1 f20, 0x288(a0)
    lwc1 f21, 0x28C(a0)
    lwc1 f22, 0x290(a0)
    lwc1 f23, 0x294(a0)
    lwc1 f24, 0x298(a0)
    lwc1 f25, 0x29C(a0)
    lwc1 f26, 0x2A0(a0)
    lwc1 f27, 0x2A4(a0)
    lwc1 f28, 0x2A8(a0)
    lwc1 f29, 0x2AC(a0)
    lwc1 f30, 0x2B0(a0)
    lwc1 f31, 0x2B4(a0)
    lw sp, 0x1C(a0)
    lw v0, 0x224(a0)
    jr a2
    sub sp, sp, v0
}

// Captures the thrower's callee-saved registers and stack in a ThrowContext on its own
// frame, then dispatches. The context does not return here.
extern "C" asm void __throw(char* throwtype, void* location, void* dtor)
{
    .set noreorder
    paddub v0, sp, zero
    addiu sp, sp, -0x2C0
    sq s0, 0x120(sp)
    sq s1, 0x130(sp)
    sq s2, 0x140(sp)
    sq s3, 0x150(sp)
    sq s4, 0x160(sp)
    sq s5, 0x170(sp)
    sq s6, 0x180(sp)
    sq s7, 0x190(sp)
    sq fp, 0x200(sp)
    swc1 f20, 0x288(sp)
    swc1 f21, 0x28C(sp)
    swc1 f22, 0x290(sp)
    swc1 f23, 0x294(sp)
    swc1 f24, 0x298(sp)
    swc1 f25, 0x29C(sp)
    swc1 f26, 0x2A0(sp)
    swc1 f27, 0x2A4(sp)
    swc1 f28, 0x2A8(sp)
    swc1 f29, 0x2AC(sp)
    swc1 f30, 0x2B0(sp)
    swc1 f31, 0x2B4(sp)
    sw v0, 0x14(sp)
    sw v0, 0x1C(sp)
    sw ra, 0x10(sp)
    sw a0, 0x0(sp)
    sw a1, 0x4(sp)
    sw a2, 0x8(sp)
    jal __ThrowHandler
    paddub a0, sp, zero
}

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

char* __PopStackFrame(ThrowContext* context, ExceptionInfo* info)
{
    unsigned long regOffset = context->registers.regOffset;
    int hasFloats = *info->unwind & 0x40;
    unsigned long frameSize = context->registers.frameSize;
    unsigned long regCount = context->registers.regCount;
    u_long128* registers;
    int i;
    unsigned long fpCount;
    unsigned int* floats;
    char* pc;

    if (hasFloats) {
        fpCount = context->registers.fpCount;
        floats = (unsigned int*)(context->frame + (int)regOffset + (int)((fpCount * 4 + 15) & ~15UL));
        registers = (u_long128*)((unsigned long)floats + regCount * 16);
    }
    else {
        registers = (u_long128*)(context->frame + (int)regOffset + (int)(regCount * 16));
    }
    if (context->registers.usesFp) {
        registers++;
    }
    pc = *(char**)registers;
    if (context->registers.usesFp) {
        context->registers.regs[30] = *--registers;
    }
    else if (regCount == 9) {
        context->registers.regs[30] = *--registers;
        regCount--;
    }
    registers -= regCount;
    for (i = 0; i < regCount; i++) {
        context->registers.regs[16 + i] = *registers++;
    }
    context->sp = context->frame + (int)frameSize;
    if (hasFloats) {
        floats -= fpCount;
        for (i = 0; i < fpCount; i++) {
            context->registers.fpregs[20 + i] = *floats++;
        }
    }
    return pc;
}
