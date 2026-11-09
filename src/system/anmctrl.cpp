void ccSetColor(float* vec, unsigned int col, float rate);
void a2m(float (*m)[4], float* axis);
void m2a(float* a, float (*m)[4]);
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
// Matrix form: the vector becomes a scale on the diagonal.
void ccAnmCtrlFVec3_Set(float (*m1)[4], char*& work, unsigned int time, unsigned int flag)
{
    sceVu0UnitMatrix(m1);
    switch (flag) {
    case 0:
        break;
    case 1: {
        ccAnmCtrlFVec3Fix* fix = ((ccAnmCtrlFVec3FixWork*)work)->fix;

        m1[0][0] = fix->x;
        m1[1][1] = fix->y;
        m1[2][2] = fix->z;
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
        m1[0][0] = w->x + key->x * t;
        m1[1][1] = w->y + key->y * t;
        m1[2][2] = w->z + key->z * t;
        work += sizeof(ccAnmCtrlFVec3LinerWork);
        break;
    }
    }
}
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
// Linear rotation keys are axis-angle steps accumulated into the work matrix.
void ccAnmCtrlRot_Set(float (*m0)[4], char*& work, unsigned int time, unsigned int flag)
{
    sceVu0UnitMatrix(m0);
    switch (flag) {
    case 1:
        sceVu0CopyMatrix(m0, ((ccAnmCtrlRotFixWork*)work)->mat);
        work += sizeof(ccAnmCtrlRotFixWork);
        break;
    case 2: {
        ccAnmCtrlRotLinerKey* key;
        ccAnmCtrlRotLinerWork* w = (ccAnmCtrlRotLinerWork*)work;
        sceVu0FVECTOR axis;
        float rate;

        time += w->fcnt;
        key = w->key;
        while (time > key->time) {
            a2m(m0, key->axis);
            sceVu0MulMatrix(w->mat, m0, w->mat);
            time -= key->time;
            key++;
            w->key = key;
        }
        w->fcnt = time;
        rate = (float)time / (float)key->time;
        axis[0] = key->axis[0];
        axis[1] = key->axis[1];
        axis[2] = key->axis[2];
        axis[3] = key->axis[3] * rate;
        a2m(m0, axis);
        sceVu0MulMatrix(m0, m0, w->mat);
        work += sizeof(ccAnmCtrlRotLinerWork);
        break;
    }
    }
}
#ifdef NON_MATCHING
// Retail spills frameMax and keeps &rot[1] and &rot[2] in saved registers.
// Converts degrees through the 16-bit angle representation. The angle is stored and
// reloaded as a short; the pointer keeps it in memory.
static inline float AngleRad(float deg)
{
    signed short t;
    signed short* p;

    p = &t;
    *p = 182.04445f * deg;
    return 9.58738e-05f * *p;
}

// Keyed rotations are stored as the axis-angle step from each key to the next.
void* ccAnmCtrlRot_SetCtrl(ccStreamReader* readPtr, unsigned char*& dataPtr, unsigned int flag, unsigned int frameMax)
{
    unsigned int i;
    unsigned int keyNum;
    void* fix;
    unsigned int t0;
    unsigned int t1;
    unsigned int tf;
    ccAnmCtrlRotLiner* liner;
    sceVu0FVECTOR rot;
    sceVu0FMATRIX m0;
    sceVu0FMATRIX m1;
    sceVu0FMATRIX md;
    sceVu0FVECTOR a;

    switch (flag & 7) {
    case 1:
        fix = dataPtr;
        *((float*&)dataPtr)++ = readPtr->ReadFloat();
        *((float*&)dataPtr)++ = readPtr->ReadFloat();
        *((float*&)dataPtr)++ = readPtr->ReadFloat();
        return fix;
    case 2: {
        unsigned int total;

        keyNum = readPtr->ReadU32() - 1;
        t1 = readPtr->ReadU32() << 8;
        tf = t1 ? 1 : 0;
        total = keyNum + tf;
        liner = (ccAnmCtrlRotLiner*)ccMalloc((total + 1) * sizeof(ccAnmCtrlRotLinerKey) + 0x50);
        if (tf) {
            liner->keyTbl[0].time = t1;
            liner->keyTbl[0].axis[0] = 0.0f;
            liner->keyTbl[0].axis[1] = 0.0f;
            liner->keyTbl[0].axis[2] = 0.0f;
            liner->keyTbl[0].axis[3] = 0.0f;
        }
        rot[0] = AngleRad(readPtr->ReadFloat());
        rot[1] = AngleRad(readPtr->ReadFloat());
        rot[2] = AngleRad(readPtr->ReadFloat());
        rot[3] = 0.0f;
        sceVu0UnitMatrix(m0);
        sceVu0RotMatrix(m0, m0, rot);
        liner->keyNum = keyNum;
        sceVu0CopyMatrix(liner->mat, m0);
        for (i = tf; i < total; i++) {
            t0 = t1;
            t1 = readPtr->ReadU32() << 8;
            rot[0] = AngleRad(readPtr->ReadFloat());
            rot[1] = AngleRad(readPtr->ReadFloat());
            rot[2] = AngleRad(readPtr->ReadFloat());
            sceVu0UnitMatrix(m1);
            sceVu0RotMatrix(m1, m1, rot);
            sceVu0TransposeMatrix(md, m0);
            sceVu0MulMatrix(md, m1, md);
            m2a(a, md);
            liner->keyTbl[i].time = t1 - t0;
            liner->keyTbl[i].axis[0] = a[0];
            liner->keyTbl[i].axis[1] = a[1];
            liner->keyTbl[i].axis[2] = a[2];
            liner->keyTbl[i].axis[3] = a[3];
            sceVu0CopyMatrix(m0, m1);
        }
        if (t1 < frameMax << 8) {
            liner->keyNum++;
            liner->keyTbl[i].time = t1 - (frameMax << 8);
            liner->keyTbl[i].axis[0] = a[0];
            liner->keyTbl[i].axis[1] = a[1];
            liner->keyTbl[i].axis[2] = a[2];
            liner->keyTbl[i].axis[3] = a[3];
        }
        return liner;
    }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/main/nonmatchings/system/libccs", ccAnmCtrlRot_SetCtrl__FP14ccStreamReaderRPUcUiUi);
#endif
