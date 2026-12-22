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

#ifdef VERSION_US
inline ccDummyPosChunk* GetMarker(char* name)
{
    return (ccDummyPosChunk*)worldman->roottown->ccs->GetChunkAdrsF(name, 0);
}
#endif

void ccSetPgFlag(int num)
{
    ccEntryParam ep;
    ccDummyPosChunk* dmy;
    sceVu0FVECTOR ldirc;
#ifdef VERSION_US
    char** markPos;
#endif

    ccEntryParamClear(&ep);
#ifdef VERSION_US
    markPos = markPosTbl[game->town];
    dmy = GetMarker(markPos[num]);
#else
    dmy = (ccDummyPosChunk*)worldman->roottown->ccs->GetChunkAdrsF(markPosTbl[game->GetTown()][num], 0);
#endif
    ldirc[0] = 0.0f;
    ldirc[1] = 0.0f;
    ldirc[2] = DEG2RAD(-0x8000);
    sceVu0CopyVector(ep.pos, dmy->pos);
    sceVu0CopyVector(ep.dirc, ldirc);
    ep.id = 0x2D;
    ep.type = 1;
    ep.area = 0;
#ifdef VERSION_US
    ep.areaNum = game->town;
    ep.floor = game->floor;
    ep.block = game->block;
#else
    ep.areaNum = game->GetTown();
    ep.floor = game->GetFloor();
    ep.block = game->GetBlock();
#endif
    ep.entRoot = -1;
    ep.param[0] = num;
    g_entCtrl->entryObject(&ep);
}

ccPgflag* pgflag[3];

ccChar* ccEntryGimPgflag(ccEntry* ent)
{
    ccPgflag* pfPtr;

    pfPtr = new ccPgflag(ent);
    pgflag[pfPtr->pfNum] = pfPtr;
    return pfPtr;
}

// Flags 1 and 2 recolor the flag model.
static void SetFlagClut(ccEntry* ent, ccClump* clump, int no)
{
    char* clutName[3] = { 0, "CLT_xpflag01c1", "CLT_xpflag01c2" };
#ifndef VERSION_US
    ccStream* ccsc;
    char* cp;
#endif
    ccMaterialChunk* mater;
    ccClutChunk* clut;
#ifdef VERSION_US
    char* cp;
    ccStream* ccsc;
#endif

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
    pfNum = lep->param[0];
    ccsc = ent->ccsc;
#ifdef VERSION_US
    clump = new ccClump((ccClumpChunk*)ccsc->GetChunkAdrsF("CMP_trall", 0));
#else
    clump = new ccClump((ccClumpChunk*)GetChunk(ccsc, "CMP_trall"));
#endif
    SetFlagClut(ent, clump, pfNum);
    anm = new ccAnm;
    anm->SetLightEnv(LIGHT_ENV_GLOBAL);
    anm->ApplyClump(clump, ccsc);
    anm->SetAnm((ccAnmChunk*)ccsc->GetChunkAdrsF("ANM_xpflnut0", 0), 0);
    anm->SetFogSw(0);
    deleteCmnd(1);
    actNum = 2;
    actProcess = 0;
    touch = 0;
    actCnt = 0;
    transrate = 1.0f;
}

unsigned char ccPgflag::main()
{
    float rate;
    float limit;

    ccTransPosW2P(posP, pos);
    switch (actNum) {
    case 0:
        if (plDist < 200.0f) {
            fadeFlag = 2;
            fadeCnt = 15;
            actNum = 1;
            ccSeOn3D(0xF0, pos);
            touch = 1;
            ccPgRaceGetFlag(pfNum);
            actCnt = 0;
            effOpenBox(pos);
        }
        transrate = 1.0f;
        break;
    case 1:
        if (actCnt++ > 15) {
            actNum = 2;
            actCnt = 0;
        }
        transrate -= 1.0f / 15.0f;
        if (transrate < 0.0f) {
            transrate = 0.0f;
        }
        break;
    case 2:
        transrate = 0.0f;
        break;
    }

    if (plDist < 8500.0f && actNum != 2) {
        anm->AnimateForward();
        anm->SetMatrix_PosRotZYX(pos, dirc);
        rate = ccGetCameraTransparency(pos, 0.0f, 0.0f, 7000.0f, 600.0f);
        rate *= setTransparency;
        (ccDrawEnv::active)->SetShadowAlpha(rate);
        limit = base->height + 2.0f * base->height;
        ccDrawEnv::active->shadowLength = limit;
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
    return transrate;
}

void ccPgflag::test()
{
}
