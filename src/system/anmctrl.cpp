void ccSetColor(float* vec, unsigned int col, float rate);
void ccSetBlendColor(float* vec, unsigned int col0, unsigned int col1, float rate);

unsigned int ccAnmCtrlColor_GetSize(unsigned int flag)
{
    switch (flag) {
    case 1:
        return sizeof(ccAnmCtrlColorFixWork);
    case 2:
        return sizeof(ccAnmCtrlColorLinerWork);
    }
    return 0;
}
void ccAnmCtrlColor_Init(char*& work, void* ctrl, unsigned int flag)
{
    switch (flag) {
    case 1:
        ((ccAnmCtrlColorFixWork*)work)->val = ((ccAnmCtrlColorFix*)ctrl)->val;
        work += sizeof(ccAnmCtrlColorFixWork);
        break;
    case 2: {
        ccAnmCtrlColorLinerWork* w = (ccAnmCtrlColorLinerWork*)work;
        ccAnmCtrlColorLiner* liner = (ccAnmCtrlColorLiner*)ctrl;

        w->val = liner->keyTbl[0].val;
        w->key = &liner->keyTbl[1];
        w->fcnt = 0;
        work += sizeof(ccAnmCtrlColorLinerWork);
        break;
    }
    }
}
#ifdef NON_MATCHING
// The fixed-color path swaps the work pointer and 1.0f registers.
void ccAnmCtrlColor_Set(float* val, char*& work, unsigned int time, unsigned int flag)
{
    switch (flag) {
    case 0:
        break;
    case 1: {
        ccAnmCtrlColorFixWork* w = (ccAnmCtrlColorFixWork*)work;

        ccSetColor(val, w->val, 1.0f);
        work += sizeof(ccAnmCtrlColorFixWork);
        break;
    }
    case 2: {
        ccAnmCtrlColorLinerKey* key;
        ccAnmCtrlColorLinerWork* w = (ccAnmCtrlColorLinerWork*)work;

        time += w->fcnt;
        key = w->key;
        while (time > key->time) {
            w->val = key->val;
            time -= key->time;
            key++;
            w->key = key;
        }
        w->fcnt = time;
        ccSetBlendColor(val, w->val, key->val, (float)time / (float)key->time);
        work += sizeof(ccAnmCtrlColorLinerWork);
        break;
    }
    }
}
#else
INCLUDE_ASM("asm/main/nonmatchings/system/libccs", ccAnmCtrlColor_Set__FPfRPcUiUi);
#endif
// Color keys hold absolute values; the rest keys repeat the neighboring color.
void* ccAnmCtrlColor_SetCtrl(ccStreamReader* readPtr, unsigned char*& dataPtr, unsigned int flag, unsigned int frameMax)
{
    unsigned int i;
    void* fix;
    unsigned int time;
    unsigned int tf;
    ccAnmCtrlColorLiner* liner;
    ccAnmCtrlColorLinerKey* key;
    unsigned int num;
    unsigned int val;

    switch (flag & 7) {
    case 1:
        fix = dataPtr;
        *((unsigned int*&)dataPtr)++ = readPtr->ReadU32();
        return fix;
    case 2: {
        unsigned int keyNum;

        num = readPtr->ReadU32();
        time = readPtr->ReadU32() << 8;
        val = readPtr->ReadU32();
        tf = time ? 1 : 0;
        keyNum = num + tf;
        liner = (ccAnmCtrlColorLiner*)ccMalloc((keyNum + 1) * sizeof(ccAnmCtrlColorLinerKey) + sizeof(unsigned int));
        key = liner->keyTbl;
        liner->keyTbl[0].time = 0;
        liner->keyTbl[0].val = val;
        key++;
        if (tf) {
            key->time = time;
            key->val = val;
            key++;
        }
        for (i = 1; i < num; i++) {
            time += key->time = (readPtr->ReadU32() << 8) - time;
            key->val = val = readPtr->ReadU32();
            key++;
        }
        liner->keyNum = keyNum + (time < frameMax << 8 ? 1 : 0);
        key->time = (frameMax << 8) - time;
        key->val = val;
        return liner;
    }
    }
    return 0;
}
unsigned int ccAnmCtrlFloat_GetSize(unsigned int flag)
{
    switch (flag) {
    case 1:
        return sizeof(ccAnmCtrlFloatFixWork);
    case 2:
        return sizeof(ccAnmCtrlFloatLinerWork);
    }
    return 0;
}
void ccAnmCtrlFloat_Init(char*& work, void* ctrl, unsigned int flag)
{
    switch (flag) {
    case 1:
        ((ccAnmCtrlFloatFixWork*)work)->val = ((ccAnmCtrlFloatFix*)ctrl)->val;
        work += sizeof(ccAnmCtrlFloatFixWork);
        break;
    case 2: {
        ccAnmCtrlFloatLinerWork* w = (ccAnmCtrlFloatLinerWork*)work;
        ccAnmCtrlFloatLiner* liner = (ccAnmCtrlFloatLiner*)ctrl;

        w->val = liner->keyTbl[0].val;
        w->key = &liner->keyTbl[1];
        w->fcnt = 0;
        work += sizeof(ccAnmCtrlFloatLinerWork);
        break;
    }
    }
}
// Linear controls advance through keys until time falls inside the current key.
void ccAnmCtrlFloat_Set(float& val, char*& work, unsigned int time, unsigned int flag, float defval)
{
    switch (flag) {
    case 0:
        val = defval;
        break;
    case 1:
        val = ((ccAnmCtrlFloatFixWork*)work)->val;
        work += sizeof(ccAnmCtrlFloatFixWork);
        break;
    case 2: {
        ccAnmCtrlFloatLinerKey* key;
        ccAnmCtrlFloatLinerWork* w = (ccAnmCtrlFloatLinerWork*)work;

        time += w->fcnt;
        key = w->key;
        while (time > key->time) {
            w->val += key->val;
            time -= key->time;
            key++;
            w->key = key;
        }
        w->fcnt = time;
        val = w->val + key->val * ((float)time / (float)key->time);
        work += sizeof(ccAnmCtrlFloatLinerWork);
        break;
    }
    }
}
// Builds a control from stream data: fixed values are stored inline, keyed ones
// become deltas in 24.8 fixed-point frames, padded with rest keys at either end.
void* ccAnmCtrlFloat_SetCtrl(ccStreamReader* readPtr, unsigned char*& dataPtr, unsigned int flag, unsigned int frameMax)
{
    unsigned int i;
    void* fix;
    ccAnmCtrlFloatLiner* liner;
    unsigned int time;
    unsigned int tf;
    float val;
    ccAnmCtrlFloatLinerKey* key;

    switch (flag & 7) {
    case 1:
        fix = dataPtr;
        *((float*&)dataPtr)++ = readPtr->ReadFloat();
        return fix;
    case 2: {
        unsigned int num = readPtr->ReadU32();
        unsigned int keyNum;

        time = readPtr->ReadU32() << 8;
        val = readPtr->ReadFloat();
        tf = time ? 1 : 0;
        keyNum = num + tf;
        liner = (ccAnmCtrlFloatLiner*)ccMalloc((keyNum + 1) * sizeof(ccAnmCtrlFloatLinerKey) + sizeof(unsigned int));
        key = liner->keyTbl;
        liner->keyTbl[0].time = 0;
        liner->keyTbl[0].val = val;
        key++;
        if (tf) {
            key->time = time;
            key->val = 0.0f;
            key++;
        }
        for (i = 1; i < num; i++) {
            time += key->time = (readPtr->ReadU32() << 8) - time;
            val += key->val = readPtr->ReadFloat() - val;
            key++;
        }
        liner->keyNum = keyNum + (time < frameMax << 8 ? 1 : 0);
        key->time = (frameMax << 8) - time;
        key->val = 0.0f;
        return liner;
    }
    }
    return 0;
}
unsigned int ccAnmCtrlFVec3_GetSize(unsigned int flag)
{
    switch (flag) {
    case 1:
        return sizeof(ccAnmCtrlFVec3FixWork);
    case 2:
        return sizeof(ccAnmCtrlFVec3LinerWork);
    }
    return 0;
}
void ccAnmCtrlFVec3_Init(char*& work, void* ctrl, unsigned int flag)
{
    switch (flag) {
    case 1:
        ((ccAnmCtrlFVec3FixWork*)work)->fix = (ccAnmCtrlFVec3Fix*)ctrl;
        work += sizeof(ccAnmCtrlFVec3FixWork);
        break;
    case 2: {
        ccAnmCtrlFVec3LinerWork* w = (ccAnmCtrlFVec3LinerWork*)work;
        ccAnmCtrlFVec3Liner* liner = (ccAnmCtrlFVec3Liner*)ctrl;

        w->x = liner->keyTbl[0].x;
        w->y = liner->keyTbl[0].y;
        w->z = liner->keyTbl[0].z;
        w->key = &liner->keyTbl[1];
        w->fcnt = 0;
        work += sizeof(ccAnmCtrlFVec3LinerWork);
        break;
    }
    }
}
void ccAnmCtrlFVec3_Set(float* vec, char*& work, unsigned int time, unsigned int flag)
{
    switch (flag) {
    case 0:
        vec[0] = vec[1] = vec[2] = 0.0f;
        break;
    case 1: {
        ccAnmCtrlFVec3Fix* fix = ((ccAnmCtrlFVec3FixWork*)work)->fix;

        vec[0] = fix->x;
        vec[1] = fix->y;
        vec[2] = fix->z;
        work += sizeof(ccAnmCtrlFVec3FixWork);
        break;
    }
    case 2: {
        ccAnmCtrlFVec3LinerKey* key;
        ccAnmCtrlFVec3LinerWork* w = (ccAnmCtrlFVec3LinerWork*)work;
        float t;

        time += w->fcnt;
        key = w->key;
        while (time > key->time) {
            w->x += key->x;
            w->y += key->y;
            w->z += key->z;
            time -= key->time;
            key++;
            w->key = key;
        }
        w->fcnt = time;
        t = (float)time / (float)key->time;
        vec[0] = w->x + key->x * t;
        vec[1] = w->y + key->y * t;
        vec[2] = w->z + key->z * t;
        work += sizeof(ccAnmCtrlFVec3LinerWork);
        break;
    }
    }
}
INCLUDE_ASM("asm/main/nonmatchings/system/libccs", ccAnmCtrlFVec3_Set__FPA4_fRPcUiUi);
void* ccAnmCtrlFVec3_SetCtrl(ccStreamReader* readPtr, unsigned char*& dataPtr, unsigned int flag, unsigned int frameMax)
{
    unsigned int i;
    void* fix;
    ccAnmCtrlFVec3Liner* liner;
    unsigned int time;
    unsigned int tf;
    float x;
    float y;
    float z;
    ccAnmCtrlFVec3LinerKey* key;

    switch (flag & 7) {
    case 1:
        fix = dataPtr;
        *((float*&)dataPtr)++ = readPtr->ReadFloat();
        *((float*&)dataPtr)++ = readPtr->ReadFloat();
        *((float*&)dataPtr)++ = readPtr->ReadFloat();
        return fix;
    case 2: {
        unsigned int num = readPtr->ReadU32();
        unsigned int keyNum;

        time = readPtr->ReadU32() << 8;
        x = readPtr->ReadFloat();
        y = readPtr->ReadFloat();
        z = readPtr->ReadFloat();
        tf = time ? 1 : 0;
        keyNum = num + tf;
        liner = (ccAnmCtrlFVec3Liner*)ccMalloc((keyNum + 1) * sizeof(ccAnmCtrlFVec3LinerKey) + sizeof(unsigned int));
        key = liner->keyTbl;
        liner->keyTbl[0].time = 0;
        liner->keyTbl[0].x = x;
        liner->keyTbl[0].y = y;
        liner->keyTbl[0].z = z;
        key++;
        if (tf) {
            key->time = time;
            key->x = key->y = key->z = 0.0f;
            key++;
        }
        for (i = 1; i < num; i++) {
            time += key->time = (readPtr->ReadU32() << 8) - time;
            x += key->x = readPtr->ReadFloat() - x;
            y += key->y = readPtr->ReadFloat() - y;
            z += key->z = readPtr->ReadFloat() - z;
            key++;
        }
        liner->keyNum = keyNum + (time < frameMax << 8 ? 1 : 0);
        key->time = (frameMax << 8) - time;
        key->x = key->y = key->z = 0.0f;
        return liner;
    }
    }
    return 0;
}
unsigned int ccAnmCtrlRot_GetSize(unsigned int flag)
{
    switch (flag) {
    case 1:
        return sizeof(ccAnmCtrlRotFixWork);
    case 2:
        return sizeof(ccAnmCtrlRotLinerWork);
    }
    return 0;
}
void ccAnmCtrlRot_Init(char*& work, void* ctrl, unsigned int flag)
{
    switch (flag) {
    case 1: {
        ccAnmCtrlRotFixWork* w = (ccAnmCtrlRotFixWork*)work;
        sceVu0FVECTOR rot;

        rot[0] = 3.1415927f * ((ccAnmCtrlRotFix*)ctrl)->vec[0] / 180.0f;
        rot[1] = 3.1415927f * ((ccAnmCtrlRotFix*)ctrl)->vec[1] / 180.0f;
        rot[2] = 3.1415927f * ((ccAnmCtrlRotFix*)ctrl)->vec[2] / 180.0f;
        rot[3] = 1.0f;
        sceVu0UnitMatrix(w->mat);
        sceVu0RotMatrix(w->mat, w->mat, rot);
        work += sizeof(ccAnmCtrlRotFixWork);
        break;
    }
    case 2: {
        ccAnmCtrlRotLinerWork* w = (ccAnmCtrlRotLinerWork*)work;

        sceVu0CopyMatrix(w->mat, ((ccAnmCtrlRotLiner*)ctrl)->mat);
        w->key = ((ccAnmCtrlRotLiner*)ctrl)->keyTbl;
        w->fcnt = 0;
        work += sizeof(ccAnmCtrlRotLinerWork);
        break;
    }
    }
}
INCLUDE_ASM("asm/main/nonmatchings/system/libccs", ccAnmCtrlRot_Set__FPA4_fRPcUiUi);
INCLUDE_ASM("asm/main/nonmatchings/system/libccs", ccAnmCtrlRot_SetCtrl__FP14ccStreamReaderRPUcUiUi);
