#include "newlib_stdlib.h"
#include "ExceptionHandler.h"
#include "msl/exception"

enum {
    SKIP = 0,
    APPLY = 1
};

typedef void (*DeleteFunc)(void*);

struct ex_catchblock {
    const char* type;
    unsigned int target;
    int catchOffset;
};

inline void DecodeCatchBlock(char* data, ex_catchblock* block)
{
    data = __DecodeAddress(data + sizeof(exaction_type), (void**)&block->type);
    block->type = block->type ? __Relocate(block->type) : 0;
    data = __DecodeUnsignedNumber(data, &block->target);
    data = __DecodeSignedNumber(data, &block->catchOffset);
}

struct ex_activecatchblock {
    int catchOffset;
};

inline void DecodeActiveCatchBlock(char* data, ex_activecatchblock* block)
{
    data += sizeof(exaction_type);
    data = __DecodeSignedNumber(data, &block->catchOffset);
}

struct ex_specification {
    unsigned int count;
    unsigned int target;
    int catchOffset;
    char* specs;
};

inline void DecodeSpecification(char* data, ex_specification* block)
{
    data = __DecodeUnsignedNumber(data + sizeof(exaction_type), &block->count);
    data = __DecodeUnsignedNumber(data, &block->target);
    data = __DecodeSignedNumber(data, &block->catchOffset);
    block->specs = data;
}

inline void Branch(ExceptionInfo* info, ThrowContext*)
{
    int offset;

    __DecodeSignedNumber(info->action + 1, &offset);
    info->action += offset;
}

inline void DestroyLocal(int apply, ExceptionInfo* info, ThrowContext* context)
{
    char* ap = info->action;
    int local;
    void* dtor;

    ap += sizeof(exaction_type);
    ap = __DecodeSignedNumber(ap, &local);
    ap = __DecodeAddress(ap, &dtor);

    if (apply) {
        DTORCALL_COMPLETE(dtor, (context->frame + local));
    }

    info->action = ap;
}

inline void DestroyLocalCond(int apply, ExceptionInfo* info, ThrowContext* context)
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
    ap = __DecodeAddress(ap, &dtor);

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

inline void DestroyLocalPointer(int apply, ExceptionInfo* info, ThrowContext* context)
{
    char* ap = info->action;
    int regptr;
    int ptr;
    void* dtor;
    void* objectptr;

    regptr = *(exaction_type*)ap & REGPTR;
    ap += sizeof(exaction_type);
    ap = __DecodeSignedNumber(ap, &ptr);
    ap = __DecodeAddress(ap, &dtor);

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

inline void DestroyLocalArray(int apply, ExceptionInfo* info, ThrowContext* context)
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
    ap = __DecodeAddress(ap, &dtor);

    if (apply) {
        arrayptr = (char*)(context->frame + array);
        for (arrayptr += nelements * elemsize, i = nelements; i > 0; i--) {
            arrayptr -= elemsize;
            DTORCALL_COMPLETE(dtor, arrayptr);
        }
    }

    info->action = ap;
}

inline void DestroyBase(int apply, ExceptionInfo* info, ThrowContext* context)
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
    ap = __DecodeAddress(ap, &dtor);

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

inline void DestroyMember(int apply, ExceptionInfo* info, ThrowContext* context)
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
    ap = __DecodeAddress(ap, &dtor);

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

inline void DestroyMemberCond(int apply, ExceptionInfo* info, ThrowContext* context)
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
    ap = __DecodeAddress(ap, &dtor);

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

inline void DestroyMemberArray(int apply, ExceptionInfo* info, ThrowContext* context)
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
    ap = __DecodeAddress(ap, &dtor);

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

inline void DeletePointer(int apply, ExceptionInfo* info, ThrowContext* context)
{
    char* ap = info->action;
    int ptr;
    void* deletefunc;
    char* objectptr;
    int regptr;

    regptr = *(exaction_type*)ap & REGPTR;
    ap += sizeof(exaction_type);
    ap = __DecodeSignedNumber(ap, &ptr);
    ap = __DecodeAddress(ap, &deletefunc);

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

inline void DeletePointerCond(int apply, ExceptionInfo* info, ThrowContext* context)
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
    ap = __DecodeAddress(ap, &deletefunc);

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

inline void ActiveCatchBlock(int apply, ExceptionInfo* info, ThrowContext* context)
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

inline void CatchBlock(int apply, ExceptionInfo* info, ThrowContext*)
{
    char* p = info->action;
    char* type;
    unsigned int target;
    int offset;

    p += 1;
    p = __DecodeAddress(p, (void**)&type);
    p = __DecodeUnsignedNumber(p, &target);
    p = __DecodeSignedNumber(p, &offset);
    if (apply) {
        // __ThrowHandler establishes the catch. This action only advances the cursor.
    }

    info->action = p;
}

inline void Specification(int apply, ExceptionInfo* info, ThrowContext*)
{
    char* p = info->action;
    unsigned int count, target;
    int offset;

    p = __DecodeUnsignedNumber(p + 1, &count);
    p = __DecodeUnsignedNumber(p, &target);
    p = __DecodeSignedNumber(p, &offset);
    p += count * sizeof(char*);
    if (apply) {
        // Handler selection checks the specification. This action only advances the cursor.
    }

    info->action = p;
}

static ExceptionTableIndex* BinarySearch(ExceptionTableIndex* table, unsigned int count, char* pc)
{
    int low = 0;
    int middle;
    int high = count - 1;

    while (low <= high) {
        ExceptionTableIndex* record = &table[middle = (low + high) >> 1];
        if (pc < record->function_address) {
            high = middle - 1;
        }
        else if (pc > record->function_address + (record->function_size & ~1)) {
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
    ExceptionTableIndex* record;
    char* data;
    unsigned int position, currentPC, gap, size, offset;

    info->unwind = 0;
    info->action = 0;
    if (!__FindExceptionTable(info, pc)) {
        return;
    }

    pc = (char*)((slong)(spointer)pc & ~1);
    if (!(record = BinarySearch(info->begin, info->end - info->begin, pc))) {
        return;
    }

    if (record->function_size & 1) {
        info->unwind = (char*)&record->exception_table;
    }
    else {
        info->unwind = __Relocate(record->exception_table);
    }

    info->function = record->function_address;
    position = pc - record->function_address;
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

static unsigned char CurrentAction(const ActionIterator* iterator)
{
    return iterator->info.action ? *(unsigned char*)iterator->info.action & EXACTION_MASK : EXACTION_ENDOFLIST;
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
            case EXACTION_DESTROYLOCAL:
                DestroyLocal(SKIP, info, context);
                break;
            case EXACTION_DESTROYLOCALCOND:
                DestroyLocalCond(SKIP, info, context);
                break;
            case EXACTION_DESTROYLOCALPOINTER:
                DestroyLocalPointer(SKIP, info, context);
                break;
            case EXACTION_DESTROYLOCALARRAY:
                DestroyLocalArray(SKIP, info, context);
                break;
            case EXACTION_DESTROYBASE:
                DestroyBase(SKIP, info, context);
                break;
            case EXACTION_DESTROYMEMBER:
                DestroyMember(SKIP, info, context);
                break;
            case EXACTION_DESTROYMEMBERCOND:
                DestroyMemberCond(SKIP, info, context);
                break;
            case EXACTION_DESTROYMEMBERARRAY:
                DestroyMemberArray(SKIP, info, context);
                break;
            case EXACTION_DELETEPOINTER:
                DeletePointer(SKIP, info, context);
                break;
            case EXACTION_DELETEPOINTERCOND:
                DeletePointerCond(SKIP, info, context);
                break;
            case EXACTION_CATCHBLOCK:
                CatchBlock(SKIP, info, context);
                break;
            case EXACTION_ACTIVECATCHBLOCK:
                ActiveCatchBlock(SKIP, info, context);
                break;
            case EXACTION_SPECIFICATION:
                Specification(SKIP, info, context);
                break;
            default:
                std::terminate();
                break;
            }
        }

        while ((action = *(unsigned char*)info->action & EXACTION_MASK) == EXACTION_BRANCH) {
            Branch(info, context);
        }

        return action;
    }
}

static void UnwindStack(ThrowContext* context, ExceptionInfo* info, char* handler)
{
#ifdef __MWERKS__
#pragma exception_terminate
#endif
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
        case EXACTION_BRANCH:
            Branch(info, context);
            break;
        case EXACTION_DESTROYLOCAL:
            DestroyLocal(APPLY, info, context);
            break;
        case EXACTION_DESTROYLOCALCOND:
            DestroyLocalCond(APPLY, info, context);
            break;
        case EXACTION_DESTROYLOCALPOINTER:
            DestroyLocalPointer(APPLY, info, context);
            break;
        case EXACTION_DESTROYLOCALARRAY:
            DestroyLocalArray(APPLY, info, context);
            break;
        case EXACTION_DESTROYBASE:
            DestroyBase(APPLY, info, context);
            break;
        case EXACTION_DESTROYMEMBER:
            DestroyMember(APPLY, info, context);
            break;
        case EXACTION_DESTROYMEMBERCOND:
            DestroyMemberCond(APPLY, info, context);
            break;
        case EXACTION_DESTROYMEMBERARRAY:
            DestroyMemberArray(APPLY, info, context);
            break;
        case EXACTION_DELETEPOINTER:
            DeletePointer(APPLY, info, context);
            break;
        case EXACTION_DELETEPOINTERCOND:
            DeletePointerCond(APPLY, info, context);
            break;
        case EXACTION_CATCHBLOCK:
            if (handler == info->action) {
                return;
            }

            CatchBlock(SKIP, info, context);
            break;
        case EXACTION_ACTIVECATCHBLOCK:
            ActiveCatchBlock(APPLY, info, context);
            break;
        case EXACTION_SPECIFICATION:
            if (handler == info->action) {
                return;
            }

            Specification(SKIP, info, context);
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

static CatchInfo* FindMostRecentException(ThrowContext* context, ExceptionInfo* info)
{
    ActionIterator iterator;
    ex_activecatchblock active;
    CatchInfo* caught;

    iterator.info = *info;
    iterator.context = *context;
    unsigned char action;
    for (action = CurrentAction(&iterator);; action = NextAction(&iterator)) {
        switch (action) {
        case EXACTION_TERMINATE:
        default:
            std::terminate();
            break;
        case EXACTION_ENDOFLIST:
        case EXACTION_DESTROYLOCAL:
        case EXACTION_DESTROYLOCALCOND:
        case EXACTION_DESTROYLOCALPOINTER:
        case EXACTION_DESTROYLOCALARRAY:
        case EXACTION_DESTROYBASE:
        case EXACTION_DESTROYMEMBER:
        case EXACTION_DESTROYMEMBERCOND:
        case EXACTION_DESTROYMEMBERARRAY:
        case EXACTION_DELETEPOINTER:
        case EXACTION_DELETEPOINTERCOND:
        case EXACTION_CATCHBLOCK:
        case EXACTION_SPECIFICATION:
            continue;
        case EXACTION_ACTIVECATCHBLOCK:
            break;
        }
        break;
    }

    DecodeActiveCatchBlock(iterator.info.action, &active);
    caught = (CatchInfo*)(iterator.context.frame + active.catchOffset);
    context->type = (char*)caught->type;
    context->object = caught->object;
    context->destructor = 0;
    context->recent = caught;
    return caught;
}

// Thrown type is in the exception specification
static int IsInSpecification(char* type, ex_specification* spec)
{
    char* specs = spec->specs;
    const char* spectype;
    slong unused;
    int i;

    for (i = 0; i < spec->count; i++) {
        __DecodeAddress(specs, (void**)&spectype);
        if (__throw_catch_compare(type, __Relocate(spectype), &unused)) {
            return 1;
        }

        specs += 4;
    }

    return 0;
}

extern "C" void __unexpected(CatchInfo* previous)
{
#ifdef VERSION_JP
#ifdef __MWERKS__
    char* savedAction = (char*)previous->action;
    ex_specification specification;

#pragma exception_magic
    try {
        std::unexpected();
    }
    catch (...) {
        DecodeSpecification(savedAction, &specification);
        if (IsInSpecification((char*)((CatchInfo*)&__exception_magic)->type, &specification)) {
            throw;
        }

        if (IsInSpecification("!std::bad_exception!!", &specification)) {
            throw std::bad_exception();
        }
    }

    std::terminate();
#else
    // The modern runtime halts on throws and provides no MW catch-frame intrinsic.
    std::terminate();
#endif
#else
#ifdef __MWERKS__
    char* savedAction = (char*)previous->action;
    ex_specification specification;

#pragma exception_magic
    try {
        std::unexpected();
    }
    catch (...) {
        DecodeSpecification(savedAction, &specification);
        if (IsInSpecification((char*)((CatchInfo*)&__exception_magic)->type, &specification)) {
            throw;
        }

        if (IsInSpecification("!std::bad_exception!!", &specification)) {
            throw std::bad_exception();
        }
    }

    std::terminate();
#else
    std::terminate();
#endif
#endif
}

static void HandleUnexpected(ThrowContext* context, ExceptionInfo* info, ex_specification* spec, char* handler)
{
#ifdef __MWERKS__
#pragma exception_terminate
#endif
    UnwindStack(context, info, handler);
    CatchInfo* caught = (CatchInfo*)(context->frame + spec->catchOffset);
    caught->object = context->object;
    caught->type = context->type;
    caught->destructor = context->destructor;
    caught->action = handler;
    __TransferControl(context, info, info->function + spec->target);
}

static char* FindExceptionHandler(ThrowContext* context, ExceptionInfo* info, slong* offset)
{
    ActionIterator iterator;
    ex_catchblock catchblock;
    ex_specification spec;

    iterator.info = *info;
    iterator.context = *context;
    unsigned char action;
    for (action = CurrentAction(&iterator);; action = NextAction(&iterator)) {
        switch (action) {
        case EXACTION_CATCHBLOCK: {
            DecodeCatchBlock(iterator.info.action, &catchblock);
            if (!__throw_catch_compare(context->type, catchblock.type, offset)) {
                continue;
            }

            break;
        }
        case EXACTION_SPECIFICATION: {
            DecodeSpecification(iterator.info.action, &spec);
            if (!IsInSpecification(context->type, &spec)) {
                HandleUnexpected(context, info, &spec, iterator.info.action);
            }
            continue;
        }
        case EXACTION_ENDOFLIST:
        case EXACTION_DESTROYLOCAL:
        case EXACTION_DESTROYLOCALCOND:
        case EXACTION_DESTROYLOCALPOINTER:
        case EXACTION_DESTROYLOCALARRAY:
        case EXACTION_DESTROYBASE:
        case EXACTION_DESTROYMEMBER:
        case EXACTION_DESTROYMEMBERCOND:
        case EXACTION_DESTROYMEMBERARRAY:
        case EXACTION_DELETEPOINTER:
        case EXACTION_DELETEPOINTERCOND:
        case EXACTION_ACTIVECATCHBLOCK:
            continue;
        case EXACTION_TERMINATE:
        default:
            std::terminate();
            break;
        }

        break;
    }
    return iterator.info.action;
}

static void SetupCatchInfo(ThrowContext* context, slong catchOffset, slong offset)
{
    CatchInfo* caught = (CatchInfo*)(context->frame + catchOffset);
    caught->object = context->object;
    caught->type = context->type;
    caught->destructor = context->destructor;
    if (*context->type == '*') {
        caught->adjusted = &caught->pointerValue;
        *(int*)&caught->pointerValue = *(int*)context->object + offset;
    }
    else {
        caught->adjusted = (char*)context->object + offset;
    }
}

void __ThrowHandler(ThrowContext* context)
{
    ExceptionInfo info;

    ex_catchblock catchblock;
    slong offset;
    char* handler;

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
    DecodeCatchBlock(handler, &catchblock);
    UnwindStack(context, &info, handler);
    SetupCatchInfo(context, catchblock.catchOffset, offset);

    __TransferControl(context, &info, info.function + catchblock.target);
}

void __end__catch(CatchInfo* info)
{
    void* object = info->object;

    if (object) {
        ObjectCallback destructor = (ObjectCallback)info->destructor;

        if (destructor) {
            destructor(object, -1);
        }
    }
}
