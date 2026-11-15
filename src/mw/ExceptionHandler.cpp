#include "ExceptionHandler.h"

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
    upointer address = ReadUnalignedWord(p);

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

    pc = (char*)((slong)(spointer)pc & ~1);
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

// Thrown type is in the exception specification
static inline int IsSpecifiedType(const char* type, char* specs, unsigned int* count)
{
    unsigned int i;

    for (i = 0; i < *count; specs += 4, i++) {
        const char* spectype;
        slong unused;

        DecodeAddress(specs, (void**)&spectype);
        if (__throw_catch_compare(type, spectype, &unused)) {
            return 1;
        }
    }

    return 0;
}

static char* FindExceptionHandler(ThrowContext* context, ExceptionInfo* info, slong* offset)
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

void __ThrowHandler(ThrowContext* context)
{
    ExceptionInfo info;

    struct {
        const char* type;
        unsigned int target;
        int catchOffset;
    } catchblock;
    slong offset;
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
    caught = (CatchInfo*)(context->frame + (slong)catchblock.catchOffset);

    // Here long is 64-bit; pointers are 32-bit
    slong adj = offset;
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

void __end__catch(CatchInfo* info)
{
    void* object = info->object;

    if (object) {
        ObjectCallback destructor = info->destructor;

        if (destructor) {
            destructor(object, -1);
        }
    }
}
