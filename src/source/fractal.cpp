#include "include_asm.h"
#include "source/fractal.h"
#include "source/world_man.h"

void NSPLINE::PreCalc()
{
    int i;
    int step;
    float* localVal;
    float r2;
    float r3;
    float r0;
    float r1;

    step = size / (keyNum - 1);
    localVal = new float[keyNum + 2];
    nowFrame = 0;
    nowKey = 0;
    for (i = 0; i < keyNum; i++) {
        localVal[i] = path[i].val;
    }
    localVal[keyNum] = path[keyNum - 1].val;
    localVal[keyNum + 1] = path[keyNum - 1].val;
    for (i = 0; i < keyNum; i++) {
        path[i].frameno = step * i;
        if (i == 0) {
            path[i].frameno = 0;
        }
        if (i == keyNum - 1) {
            path[i].frameno = size;
        }
    }
    for (i = 0; i < keyNum; i++) {
        if (i < keyNum - 1) {
            path[i].framespan = path[i + 1].frameno - path[i].frameno;
        }
        else {
            path[i].framespan = 10.0f;
        }
    }
    for (i = 0; i < keyNum; i++) {
        r0 = localVal[i];
        r1 = localVal[i + 1];
        if (i == 0) {
            r2 = r1 - r0;
        }
        else {
            r2 = (path[i].framespan * (r0 - localVal[i - 1]) + path[i - 1].framespan * (r1 - r0)) / (path[i - 1].framespan + path[i].framespan);
        }
        if (i == keyNum - 1) {
            r3 = localVal[i + 2] - r1;
        }
        else {
            r3 = (path[i].framespan * (localVal[i + 2] - r1) + path[i + 1].framespan * (r1 - r0)) / (path[i].framespan + path[i + 1].framespan);
        }
        path[i].a = 2.0f * r0 - 2.0f * r1 + r2 + r3;
        path[i].b = -3.0f * r0 + 3.0f * r1 - 2.0f * r2 - r3;
        path[i].c = r2;
        path[i].d = r0;
    }
    delete[] localVal;
}

INCLUDE_ASM("asm/gcmn/nonmatchings/source/fractal", __ct__7FIREFLYFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/fractal", __dt__7FIREFLYFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/fractal", SetBasePosition__7FIREFLYFPf);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/fractal", Init__7FIREFLYFP8ccStreamPcPci);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/fractal", Init__7FIREFLYFP8ccStreami);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/fractal", lit1454_6F6720);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/fractal", Move__7FIREFLYFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/fractal", Draw__7FIREFLYFv);

FRACTAL2::FRACTAL2(int len)
{
    size = len;
    keyNum = 5;
    min = 128;
    max = 768;
    height = new float[size * size];
    splineData = new tagNSPLINEDATA[keyNum];
}

FRACTAL2::~FRACTAL2()
{
    delete[] height;
    delete[] splineData;
}

float FRACTAL2::getHeight(int x, int y)
{
    return height[x + y * size];
}

void FRACTAL2::InitNaturalSpline(tagNSPLINEDATA* data)
{
    int i;
    int step;
    float* localVal;
    float r2;
    float r3;
    float r0;
    float r1;

    step = size / (keyNum - 1);
    localVal = new float[keyNum + 2];
    nowFrame = 0;
    nowKey = 0;
    for (i = 0; i < keyNum; i++) {
        localVal[i] = data[i].val;
    }
    localVal[keyNum] = data[keyNum - 1].val;
    localVal[keyNum + 1] = data[keyNum - 1].val;
    for (i = 0; i < keyNum; i++) {
        data[i].frameno = step * i;
        if (i == 0) {
            data[i].frameno = 0;
        }
        if (i == keyNum - 1) {
            data[i].frameno = size;
        }
    }
    for (i = 0; i < keyNum; i++) {
        if (i < keyNum - 1) {
            data[i].framespan = data[i + 1].frameno - data[i].frameno;
        }
        else {
            data[i].framespan = 10.0f;
        }
    }
    for (i = 0; i < keyNum; i++) {
        r0 = localVal[i];
        r1 = localVal[i + 1];
        if (i == 0) {
            r2 = r1 - r0;
        }
        else {
            r2 = (data[i].framespan * (r0 - localVal[i - 1]) + data[i - 1].framespan * (r1 - r0)) / (data[i - 1].framespan + data[i].framespan);
        }
        if (i == keyNum - 1) {
            r3 = localVal[i + 2] - r1;
        }
        else {
            r3 = (data[i].framespan * (localVal[i + 2] - r1) + data[i + 1].framespan * (r1 - r0)) / (data[i].framespan + data[i + 1].framespan);
        }
        data[i].a = 2.0f * r0 - 2.0f * r1 + r2 + r3;
        data[i].b = -3.0f * r0 + 3.0f * r1 - 2.0f * r2 - r3;
        data[i].c = r2;
        data[i].d = r0;
    }
    delete[] localVal;
}

// Moves to the next key once the current frame passes the end of its segment.
static inline void UpdateKey(FRACTAL2* f, tagNSPLINEDATA* data)
{
    if (!(f->nowFrame < data[f->nowKey].frameno + data[f->nowKey].framespan)) {
        f->nowKey++;
    }
}

// Advances one frame and returns the spline's value there.
static inline float NextValue(FRACTAL2* f, tagNSPLINEDATA* data)
{
    float t;
    float t2;
    float t3;

    f->nowFrame++;
    UpdateKey(f, data);
    t = (f->nowFrame - data[f->nowKey].frameno) / data[f->nowKey].framespan;
    t2 = t * t;
    t3 = t2 * t;
    return t3 * data[f->nowKey].a + t2 * data[f->nowKey].b + t * data[f->nowKey].c + data[f->nowKey].d;
}

void FRACTAL2::Generate()
{
    int i;
    int j;
    float* val;
    float vv;

    val = new float[size * keyNum];
    // vv records the lowest clamped height but is never read.
    vv = 100.0f;
    for (j = 0; j < keyNum; j++) {
        for (i = 0; i < keyNum; i++) {
            if (i == 0 || i == keyNum - 1 || j == 0 || j == keyNum - 1) {
                splineData[i].val = fieldrand(min);
            }
            else {
                splineData[i].val = fieldrand(max);
            }
        }
        InitNaturalSpline(splineData);
        for (i = 0; i < size; i++) {
            val[i + j * size] = NextValue(this, splineData);
        }
    }
    for (j = 0; j < size; j++) {
        for (i = 0; i < keyNum; i++) {
            splineData[i].val = val[j + i * size];
        }
        InitNaturalSpline(splineData);
        UpdateKey(this, splineData);
        for (i = 0; i < size; i++) {
            height[i + j * size] = NextValue(this, splineData);
            if (height[i + j * size] < 0.0f) {
                if (vv > height[i + j * size]) {
                    vv = height[i + j * size];
                }
                height[i + j * size] = 0.0f;
            }
        }
    }
    delete[] val;
}

INCLUDE_ASM("asm/gcmn/nonmatchings/source/fractal", __ct__8FIREFLY2Fv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/fractal", __dt__8FIREFLY2Fv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/fractal", SetBasePosition__8FIREFLY2FPf);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/fractal", SetBasePosition2__8FIREFLY2FPf);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/fractal", Init__8FIREFLY2FP8ccStreamPc);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/fractal", Init__8FIREFLY2FP8ccStreamPcPfPf);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/fractal", Init__8FIREFLY2FP8ccStreamPcPfPfi);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/fractal", SetDirc__8FIREFLY2FPf);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/fractal", Move__8FIREFLY2Fv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/fractal", Draw__8FIREFLY2Fv);
