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
INCLUDE_ASM("asm/main/nonmatchings/system/libccs", ccAnmCtrlColor_Set__FPfRPcUiUi);
INCLUDE_ASM("asm/main/nonmatchings/system/libccs", ccAnmCtrlColor_SetCtrl__FP14ccStreamReaderRPUcUiUi);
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
INCLUDE_ASM("asm/main/nonmatchings/system/libccs", ccAnmCtrlFloat_Set__FRfRPcUiUif);
INCLUDE_ASM("asm/main/nonmatchings/system/libccs", ccAnmCtrlFloat_SetCtrl__FP14ccStreamReaderRPUcUiUi);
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
INCLUDE_ASM("asm/main/nonmatchings/system/libccs", ccAnmCtrlFVec3_Set__FPfRPcUiUi);
INCLUDE_ASM("asm/main/nonmatchings/system/libccs", ccAnmCtrlFVec3_Set__FPA4_fRPcUiUi);
INCLUDE_ASM("asm/main/nonmatchings/system/libccs", ccAnmCtrlFVec3_SetCtrl__FP14ccStreamReaderRPUcUiUi);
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
