// D:\usr\RpgUS\prog\source\sobj.cpp
// Static map models and objects: placed from dummy chunks, drawn when the
// camera is near.

#include "libvu0.h"
#include "math.h"
#include "source/player.h"
#include "source/sobj.h"
#include "system/libcc3d.h"
#include "system/libcc3d_clump.h"
#include "system/libccs.h"
#include "system/libccs2.h"
#include "system/libhit.h"
#include "system/syshelper.h"
#include "system/syslayer.h"
#include "system/sysview.h"
#include "system/system.h"

extern signed short camID;
void cameraGetPos(float* pos, int id);

STATICOBJECT::STATICOBJECT(ccStream* ccs, STATIC_OBJ_INFO* info)
{
    int i;
    ccDummyPosChunk* dmy;
    ccDummyPosRotChunk* dmy2;

    clump = 0;
    anm = 0;
    for (i = 0; i < 3; i++) {
        pos[i] = 0.0f;
        rot[i] = 0.0f;
    }
    if (info->anmname) {
        anm = new ccAnm;
        anm->SetAnm((ccAnmChunk*)ccs->GetChunkAdrsF(info->anmname, 0), 0);
    } else {
        clump = new ccClump((ccClumpChunk*)ccs->GetChunkAdrsF(info->clumpname, 0));
    }
    if (info->posname) {
        switch (info->postype) {
        case 1:
            dmy = (ccDummyPosChunk*)ccs->GetChunkAdrsF(info->posname, 0);
            sceVu0CopyVector(pos, dmy->pos);
            break;
        case 2:
            dmy2 = (ccDummyPosRotChunk*)ccs->GetChunkAdrsF(info->posname, 0);
            sceVu0CopyVector(pos, dmy2->pos);
            sceVu0CopyVector(rot, dmy2->rot);
            break;
        }
    }
    clip = info->clip;
    type = info->type;
    if (anm) {
        anm->SetMatrix_PosRotZYX(pos, rot);
    }
    if (clump) {
        clump->SetMatrix_PosRotZYX(pos, rot);
    }
}

STATICOBJECT::STATICOBJECT(ccStream* ccs, STATIC_OBJ_INFO* info, int)
{
    int i;
    ccDummyPosChunk* dmy;
    ccDummyPosRotChunk* dmy2;

    clump = 0;
    anm = 0;
    for (i = 0; i < 3; i++) {
        pos[i] = 0.0f;
        rot[i] = 0.0f;
    }
    if (info->anmname) {
        anm = new ccAnm;
        anm->SetLightEnv((ccAnmOption)1);
        anm->SetAnm((ccAnmChunk*)ccs->GetChunkAdrsF(info->anmname, 0), 0);
    } else {
        clump = new ccClump((ccClumpChunk*)ccs->GetChunkAdrsF(info->clumpname, 0));
    }
    if (info->posname) {
        switch (info->postype) {
        case 1:
            dmy = (ccDummyPosChunk*)ccs->GetChunkAdrsF(info->posname, 0);
            sceVu0CopyVector(pos, dmy->pos);
            break;
        case 2:
            dmy2 = (ccDummyPosRotChunk*)ccs->GetChunkAdrsF(info->posname, 0);
            sceVu0CopyVector(pos, dmy2->pos);
            sceVu0CopyVector(rot, dmy2->rot);
            break;
        }
    }
    clip = info->clip;
    type = info->type;
    if (anm) {
        anm->SetMatrix_PosRotZYX(pos, rot);
    }
    if (clump) {
        clump->SetMatrix_PosRotZYX(pos, rot);
    }
}

STATICOBJECT::~STATICOBJECT()
{
    if (anm) {
        delete anm;
    }
    if (clump) {
        delete clump;
    }
}

void STATICOBJECT::Draw()
{
    float lp[4];
    float camPos[4];
    float l;

    cameraGetPos(camPos, camID);
    sceVu0SubVector(lp, camPos, pos);
    l = sqrt(lp[0] * lp[0] + lp[1] * lp[1]);
    if (l < clip || clip == 0.0f) {
        if (anm) {
            anm->AnimateForward();
            anm->Draw();
        } else {
            clump->Draw();
        }
    }
}

void STATICOBJECT::SetPos(float* p)
{
    sceVu0CopyVector(pos, p);
    if (anm) {
        anm->SetMatrix_PosRotZYX(pos, rot);
    } else {
        clump->SetMatrix_PosRotZYX(pos, rot);
    }
}

STATICMODEL::STATICMODEL(ccStream* ccs, STATIC_MODEL_INFO* info)
{
    int i;
    ccDummyPosChunk* dmy;
    ccDummyPosRotChunk* dmy2;

    model = 0;
    for (i = 0; i < 3; i++) {
        pos[i] = 0.0f;
        rot[i] = 0.0f;
    }
    model = new ccModel((ccModelChunk*)ccs->GetChunkAdrsF(info->modelname, 0));
    if (model->hit) {
        if (model->hit) {
            model->hit->HitEnable(0);
        }
    }
    if (info->posname) {
        switch (info->postype) {
        case 1:
            dmy = (ccDummyPosChunk*)ccs->GetChunkAdrsF(info->posname, 0);
            sceVu0CopyVector(pos, dmy->pos);
            break;
        case 2:
            dmy2 = (ccDummyPosRotChunk*)ccs->GetChunkAdrsF(info->posname, 0);
            sceVu0CopyVector(pos, dmy2->pos);
            sceVu0CopyVector(rot, dmy2->rot);
            break;
        }
    }
    clip = info->clip;
    type = info->type;
}

STATICMODEL::~STATICMODEL()
{
    if (model) {
        delete model;
    }
}

void STATICMODEL::Draw()
{
    struct S {
        sceVu0FMATRIX local_world;
        ccDrawModelParam param;
    };
    float lp[4];
    float camPos[4];
    float l;
    S* s;

    cameraGetPos(camPos, camID);
    sceVu0SubVector(lp, camPos, pos);
    l = sqrt(lp[0] * lp[0] + lp[1] * lp[1]);
    s = (S*)ccSys->spadAdrs;
    ccSys->spadAdrs += sizeof(S);
    sceVu0UnitMatrix(s->local_world);
    sceVu0TransMatrix(s->local_world, s->local_world, pos);
    s->param.modifier = 0;
    s->param.local_world = (float (*)[4][4])s->local_world;
    s->param.layer = ccLayer::active;
    s->param.view = s->param.layer->view;
    s->param.env = ccDrawEnv::active;
    s->param.transparency = 1.0f;
    s->param.tex1 = *(unsigned long*)&s->param.env->tex1;
    s->param.prim = 0x2C;
    model->Draw(&s->param);
    ccSys->spadAdrs = (unsigned int)s;
}

void STATICMODEL::DrawWithOutFog()
{
    struct S {
        sceVu0FMATRIX local_world;
        ccDrawModelParam param;
    };
    float lp[4];
    float l;
    S* s;

    ccTransPosW2P(lp, pos);
    l = sqrt(lp[0] * lp[0] + lp[1] * lp[1]);
    if (l < clip || clip == 0.0f) {
        s = (S*)ccSys->spadAdrs;
        ccSys->spadAdrs += sizeof(S);
        sceVu0UnitMatrix(s->local_world);
        sceVu0TransMatrix(s->local_world, s->local_world, pos);
        s->param.modifier = 0;
        s->param.local_world = (float (*)[4][4])s->local_world;
        s->param.layer = ccLayer::active;
        s->param.view = s->param.layer->view;
        s->param.env = ccDrawEnv::active;
        s->param.transparency = 1.0f;
        s->param.tex1 = *(unsigned long*)&s->param.env->tex1;
        s->param.prim = 0xC;
        model->Draw(&s->param);
        ccSys->spadAdrs = (unsigned int)s;
    }
}

void STATICMODEL::SetPos(float* p)
{
    float hm[4][4];

    sceVu0CopyVector(pos, p);
    if (model->hit) {
        sceVu0UnitMatrix(hm);
        sceVu0TransMatrix(hm, hm, pos);
        model->SetHitMatrix(hm);
    }
}

void STATICMODEL::GetPos(float* p)
{
    sceVu0CopyVector(p, pos);
}
