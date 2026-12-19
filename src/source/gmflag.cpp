#line 2 "D:\\usr\\RpgUS\\prog\\source\\gmflag.cpp"
#include "libvu0.h"
#include "source/calc.h"
#include "source/effect.h"
#include "source/entctrl.h"
#include "source/gimmick.h"
#include "source/mother.h"
#include "source/player.h"
#include "source/sndlib.h"
#include "source/vector.h"
#include "source/world_man.h"
#include "system/libcc3d.h"
#include "system/libccs.h"
#include "system/libccs2.h"
#include "system/syshelper.h"
#include "source/pgrace.h"

// Flag markers of the race course in each root town.
static char* flagPosTbl1[3] = { "DMY_marker39", "DMY_marker20", "DMY_marker02" };
static char* flagPosTbl2[3] = { "DMY_marker57", "DMY_marker12", "DMY_marker39" };
static char* flagPosTbl3[3] = { "DMY_marker12", "DMY_marker34", "DMY_marker72" };
static char* flagPosTbl4[3] = { "DMY_marker10", "DMY_marker44", "DMY_marker40" };
static char** markPosTbl[5] = { 0, flagPosTbl1, flagPosTbl2, flagPosTbl3, flagPosTbl4 };

inline ccDummyPosChunk* GetMarker(char* name)
{
    return (ccDummyPosChunk*)worldman->roottown->ccs->GetChunkAdrsF(name, 0);
}

void ccSetPgFlag(int no)
{
    ccEntryParam ep;
    char** posTbl;
    ccDummyPosChunk* dmy;
    sceVu0FVECTOR rot;

    ccEntryParamClear(&ep);
    posTbl = markPosTbl[game->GetTown()];
    dmy = GetMarker(posTbl[no]);
    rot[0] = 0.0f;
    rot[1] = 0.0f;
    rot[2] = DEG2RAD(-0x8000);
    sceVu0CopyVector(ep.pos, dmy->pos);
    sceVu0CopyVector(ep.dirc, rot);
    ep.id = 0x2D;
    ep.type = 1;
    ep.area = 0;
    ep.areaNum = game->GetTown();
    ep.floor = game->GetFloor();
    ep.block = game->GetBlock();
    ep.entRoot = -1;
    ep.param[0] = no;
    g_entCtrl->entryObject(&ep);
}

ccPgflag* pgflag[3];

ccChar* ccEntryGimPgflag(ccEntry* ent)
{
    ccPgflag* flag;

    flag = new ccPgflag(ent);
    pgflag[flag->no] = flag;
    return flag;
}

// Flags 1 and 2 recolor the flag model.
static void SetFlagClut(ccEntry* ent, ccClump* clump, int no)
{
    char* clutName[3] = { 0, "CLT_xpflag01c1", "CLT_xpflag01c2" };
    ccMaterialChunk* mater;
    char* cp;
    ccStream* ccsc;
    ccClutChunk* clut;

    if (no) {
        ccsc = ent->ccsc;
        cp = clutName[no];
        if (*cp) {
            mater = (ccMaterialChunk*)ccsc->GetChunkAdrsF("MAT_clut", 0);
            clut = (ccClutChunk*)ccsc->GetChunkAdrsF(cp, 0);
            clump->Duplicate(0x2000);
            clump->ChangeClut(clut, mater);
        }
    }
}

ccPgflag::ccPgflag(ccEntry* ent)
{
    ccEntryParam* lep;

    lep = ent->ep;
    ccEntryParamCopy(&entParam, lep);
    sceVu0CopyVector(pos, lep->pos);
    sceVu0CopyVector(dirc, lep->dirc);
    gimId = lep->id;
    SetBaseParam(ccGetGimmickParam(0x2D));
    no = lep->param[0];
    ccsc = ent->ccsc;
    clump = new ccClump((ccClumpChunk*)GetChunk(ccsc, "CMP_trall"));
    SetFlagClut(ent, clump, no);
    anm = new ccAnm;
    anm->SetLightEnv(LIGHT_ENV_GLOBAL);
    anm->ApplyClump(clump, ccsc);
    anm->SetAnm((ccAnmChunk*)ccsc->GetChunkAdrsF("ANM_xpflnut0", 0), 0);
    anm->SetFogSw(0);
    deleteCmnd(1);
    actNum = 2;
    actProcess = 0;
    passFlag = 0;
    cnt = 0;
    fadeAlpha = 1.0f;
}

unsigned char ccPgflag::main()
{
    float rate;

    ccTransPosW2P(posP, pos);
    switch (actNum) {
    case 0:
        if (plDist < 200.0f) {
            fadeFlag = 2;
            fadeCnt = 15;
            actNum = 1;
            ccSeOn3D(0xF0, pos);
            passFlag = 1;
            ccPgRaceGetFlag(no);
            cnt = 0;
            effOpenBox(pos);
        }
        fadeAlpha = 1.0f;
        break;
    case 1:
        if (cnt++ > 15) {
            actNum = 2;
            cnt = 0;
        }
        fadeAlpha -= 1.0f / 15.0f;
        if (fadeAlpha < 0.0f) {
            fadeAlpha = 0.0f;
        }
        break;
    case 2:
        fadeAlpha = 0.0f;
        break;
    }

    if (plDist < 8500.0f && actNum != 2) {
        anm->AnimateForward();
        anm->SetMatrix_PosRotZYX(pos, dirc);
        rate = ccGetCameraTransparency(pos, 0.0f, 0.0f, 7000.0f, 600.0f);
        rate *= setTransparency;
        (ccDrawEnv::active)->SetShadowAlpha(rate);
        ccDrawEnv::active->shadowLength = base->height + 2.0f * base->height;
        anm->localtp = rate;
        worldman->SetActiveLayer(5);
        anm->SetMatrix_PosRotZYX(pos, dirc);
        anm->Draw();
        worldman->SetActiveLayer(0);
        (ccDrawEnv::active)->ResetShadowAlpha(0x80);
        test();
    }
    return 0;
}

float ccPgflag::getTransrate()
{
    return fadeAlpha;
}

void ccPgflag::test()
{
}
