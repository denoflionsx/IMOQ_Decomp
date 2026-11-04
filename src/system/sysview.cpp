// D:\usr\RpgUS\prog\system\sysview.cpp
// Views: window, clip box, and the camera, projection and layer matrices.

#include "include_asm.h"
#include "libvu0.h"
#include "math.h"
#include "system/libcc3d.h"
#include "system/sysview.h"
#include "system/system.h"

void ccView::GetWindowPos(int* pos)
{
    pos[0] = scissor.SCAX0 << 4;
    pos[1] = scissor.SCAY0 << 4;
    pos[2] = (scissor.SCAX1 + 1) << 4;
    pos[3] = (scissor.SCAY1 + 1) << 4;
}

void ccView::GetScreenClip(float* pos)
{
    pos[0] = bboxClipMin[0];
    pos[1] = bboxClipMin[1];
    pos[2] = bboxClipMax[0];
    pos[3] = bboxClipMax[1];
}

void ccView::GetScreenClip(int* pos)
{
    float vec[4];

    vec[0] = bboxClipMin[0];
    vec[1] = bboxClipMin[1];
    vec[2] = bboxClipMax[0];
    vec[3] = bboxClipMax[1];
    sceVu0FTOI4Vector(pos, vec);
}

// ivec = (int)(m * fvec) with VU0 macro instructions. Inline (the game's debug
// info has no locals for ApplyLayerScreenMatrix); the name is ours.
inline void ccApplyMatrixFTOI0(int* ivec, float (*m)[4], float* fvec)
{
    asm {
        lqc2 vf8, 0(fvec)
        lqc2 vf4, 0x0(m)
        lqc2 vf5, 0x10(m)
        lqc2 vf6, 0x20(m)
        lqc2 vf7, 0x30(m)
        vmulax.xyzw ACC, vf4, vf8x
        vmadday.xyzw ACC, vf5, vf8y
        vmaddaz.xyzw ACC, vf6, vf8z
        vmaddw.xyzw vf9, vf7, vf8w
        vftoi0.xyzw vf9, vf9
        sqc2 vf9, 0(ivec)
    }
}

void ccView::ApplyLayerScreenMatrix(int* ivec, float* fvec)
{
    ccApplyMatrixFTOI0(ivec, layer_screen, fvec);
}

// Packs a GS SCISSOR value. Inline: the game computes the last part first,
// as inline arguments are bound right to left. The name is ours.
inline unsigned long ccScissor(unsigned long x0, unsigned long x1, unsigned long y0, unsigned long y1)
{
    return x0 | (x1 << 16) | (y0 << 32) | (y1 << 48);
}

void ccView::SetFrame(float x, float y, float w, float h, float cx, float cy, float ax, float ay)
{
    this->cx = cx;
    this->cy = cy;
    this->x = x;
    this->y = y;
    this->w = w;
    this->h = h;
    x *= (float)ccSys->screenW / 512.0f;
    w *= (float)ccSys->screenW / 512.0f;
    cx *= (float)ccSys->screenW / 512.0f;
    y *= (float)ccSys->screenH / 384.0f;
    h *= (float)ccSys->screenH / 384.0f;
    cy *= (float)ccSys->screenH / 384.0f;
    *(unsigned long*)&scissor = ccScissor((unsigned long)(0.5f + x), (unsigned long)(0.5f + x + w) - 1,
                                          (unsigned long)(0.5f + y), (unsigned long)(0.5f + y + h) - 1);
    x += 2048.0f - ccSys->screenW / 2;
    y += 2048.0f - ccSys->screenH / 2;
    scx = x + cx;
    scy = y + cy;
    bboxClipMin[0] = (unsigned int)(0.5f + x);
    bboxClipMin[1] = (unsigned int)(0.5f + y);
    bboxClipMax[0] = (unsigned int)(0.5f + (x + w));
    bboxClipMax[1] = (unsigned int)(0.5f + (y + h));
    SetAspect(ax, ay);
}

#ifdef NON_MATCHING
/* NONMATCHING: 10 instructions differ, all float register numbers and the
   operand order that follows from them. SetAspect and SetLayerCenter share
   the layer matrix calculation (written out in each here). */
void ccView::SetAspect(float _ax, float _ay)
{
    float (*s)[4][4];

    ax = _ax;
    ay = _ay;
    s = (float (*)[4][4])ccSys->spadAdrs;
    ccSys->spadAdrs += 0x80;
    sceVu0UnitMatrix(s[0]);
    if (frot != 0.0f) {
        sceVu0RotMatrixZ(s[0], s[0], frot);
    }
    sceVu0UnitMatrix(s[1]);
    s[1][0][0] = (float)(ccSys->screenW * 16) * ax / 512.0f;
    s[1][1][1] = (float)(ccSys->screenH * 16) * ay / 384.0f;
    s[1][3][0] = (float)((0x1000 - ccSys->screenW + scissor.SCAX0 * 2) * 16 + 1) / 2.0f +
                 16.0f * fcx * (unsigned int)ccSys->screenW / 512.0f;
    s[1][3][1] = (float)((0x1000 - ccSys->screenH + scissor.SCAY0 * 2) * 16 + 1) / 2.0f +
                 16.0f * fcy * (unsigned int)ccSys->screenH / 384.0f;
    sceVu0MulMatrix(layer_screen, s[1], s[0]);
    ccSys->spadAdrs = (unsigned int)s;
}
#else
INCLUDE_ASM("asm/nonmatchings/system/sysview/SetAspect__6ccViewFff.s")
#endif

#ifdef NON_MATCHING
/* NONMATCHING (attempt): see SetAspect. */
void ccView::SetLayerCenter(float _fcx, float _fcy)
{
    float (*s)[4][4];

    fcx = _fcx;
    fcy = _fcy;
    s = (float (*)[4][4])ccSys->spadAdrs;
    ccSys->spadAdrs += 0x80;
    sceVu0UnitMatrix(s[0]);
    if (frot != 0.0f) {
        sceVu0RotMatrixZ(s[0], s[0], frot);
    }
    sceVu0UnitMatrix(s[1]);
    s[1][0][0] = (float)(ccSys->screenW * 16) * ax / 512.0f;
    s[1][1][1] = (float)(ccSys->screenH * 16) * ay / 384.0f;
    s[1][3][0] = (float)((0x1000 - ccSys->screenW + scissor.SCAX0 * 2) * 16 + 1) / 2.0f +
                 16.0f * fcx * (unsigned int)ccSys->screenW / 512.0f;
    s[1][3][1] = (float)((0x1000 - ccSys->screenH + scissor.SCAY0 * 2) * 16 + 1) / 2.0f +
                 16.0f * fcy * (unsigned int)ccSys->screenH / 384.0f;
    sceVu0MulMatrix(layer_screen, s[1], s[0]);
    ccSys->spadAdrs = (unsigned int)s;
}
#else
INCLUDE_ASM("asm/nonmatchings/system/sysview/SetLayerCenter__6ccViewFff.s")
#endif

#ifdef NON_MATCHING
/* NONMATCHING (attempt): 66 instructions differ from the projection on. */
void ccView::SetView(const ccCam& cam, float (*mat)[4])
{
    struct S {
        sceVu0FMATRIX m0;
        sceVu0FMATRIX m1;
        sceVu0FMATRIX m2;
    };
    float proj;
    S* s;

    s = (S*)ccSys->spadAdrs;
    ccSys->spadAdrs += sizeof(S);
    if (mat) {
        sceVu0MulMatrix(s->m0, mat, (float (*)[4])cam.matrix);
    } else {
        sceVu0CopyMatrix(s->m0, (float (*)[4])cam.matrix);
    }
    sceVu0CopyMatrix(world_view, s->m0);
    sceVu0UnitMatrix(s->m1);
    sceVu0RotMatrixX(s->m1, s->m1, -3.1415927f);
    sceVu0InversMatrix(s->m2, s->m0);
    sceVu0MulMatrix(fview, s->m2, s->m1);
    fview[3][0] = 0.0f;
    fview[3][1] = 0.0f;
    fview[3][2] = 0.0f;
    fview[3][3] = 1.0f;
    sceVu0ApplyMatrix(viewVector, s->m2, lightVector);
    proj = (unsigned int)ccSys->screenW / (2.0f * tanf(0.017453292f * cam.viewRange / 2.0f));
    screenZ = proj;
    ccSetViewScreenClipMatrix(s->m1, s->m2, clip_screen, proj, ax, ay * ccSys->screenAspect, scx, scy, zmin, zmax,
                              bboxClipMin[3], bboxClipMax[3]);
    sceVu0CopyMatrix(view_screen, s->m1);
    sceVu0MulMatrix(world_clip, s->m2, s->m0);
    sceVu0MulMatrix(world_screen, s->m1, s->m0);
    ccSys->spadAdrs = (unsigned int)s;
}
#else
INCLUDE_ASM("asm/nonmatchings/system/sysview/SetView__6ccViewFRC5ccCamPA4_f.s")
#endif
