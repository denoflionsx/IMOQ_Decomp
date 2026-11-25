#line 2 "D:\\usr\\RpgUS\\prog\\source\\pgrace.cpp"
#include "libvu0.h"
#include "source/calc.h"
#include "source/camera.h"
#include "source/effect.h"
#include "source/entctrl.h"
#include "source/gimmick.h"
#include "source/menu.h"
#include "source/mother.h"
#include "source/player.h"
#include "source/sndlib.h"
#include "source/world_man.h"
#include "system/libcc3d.h"
#include "system/libccs.h"
#include "system/libccs2.h"
#include "system/syshelper.h"
#include "system/thread.h"
#include "source/pgrace.h"
#include "include_asm.h"

// Flag markers of the race course in each root town.
char* raceFlagMarker1[3] = { "DMY_marker39", "DMY_marker20", "DMY_marker02" };
char* raceFlagMarker2[3] = { "DMY_marker57", "DMY_marker12", "DMY_marker39" };
char* raceFlagMarker3[3] = { "DMY_marker12", "DMY_marker34", "DMY_marker72" };
char* raceFlagMarker4[3] = { "DMY_marker10", "DMY_marker44", "DMY_marker40" };
char** raceFlagMarkerTbl[5] = { 0, raceFlagMarker1, raceFlagMarker2, raceFlagMarker3, raceFlagMarker4 };

inline ccDummyPosChunk* GetMarker(char* name)
{
    return (ccDummyPosChunk*)worldman->roottown->ccs->GetChunkAdrsF(name, 0);
}

void ccSetRaceFlag(int no)
{
    ccEntryParam ep;
    ccDummyPosChunk* dmy;
    sceVu0FVECTOR rot;
    char** marker;

    ccEntryParamClear(&ep);
    marker = raceFlagMarkerTbl[game->town];
    dmy = GetMarker(marker[no]);
    rot[0] = 0.0f;
    rot[1] = 0.0f;
    rot[2] = DEG2RAD(-0x8000);
    sceVu0CopyVector(ep.pos, dmy->pos);
    sceVu0CopyVector(ep.dirc, rot);
    ep.id = 0x2D;
    ep.type = 1;
    ep.area = 0;
    ep.areaNum = game->town;
    ep.floor = game->floor;
    ep.block = game->block;
    ep.entRoot = -1;
    ep.param[0] = no;
    g_entCtrl->entryObject(&ep);
}

ccRaceFlag* raceFlag[3];

ccChar* ccEntryPgFlag(ccEntry* ent)
{
    ccRaceFlag* flag;

    flag = new ccRaceFlag(ent);
    raceFlag[flag->no] = flag;
    return flag;
}

// Flags 1 and 2 recolor the flag model.
static void SetFlagClut(ccEntry* ent, ccClump* clump, int no)
{
    char* clutName[3] = { 0, "CLT_xpflag01c1", "CLT_xpflag01c2" };
    ccMaterialChunk* mater;
    ccClutChunk* clut;
    char* cp;
    ccStream* ccsc;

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

ccRaceFlag::ccRaceFlag(ccEntry* ent)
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
    clump = new ccClump((ccClumpChunk*)ccsc->GetChunkAdrsF("CMP_trall", 0));
    SetFlagClut(ent, clump, no);
    anm = new ccAnm;
    anm->SetLightEnv(LIGHT_ENV_GLOBAL);
    anm->ApplyClump(clump, ccsc);
    anm->SetAnm((ccAnmChunk*)ccsc->GetChunkAdrsF("ANM_xpflnut0", 0), 0);
    anm->SetFogSw(0);
    deleteCmnd(1);
    actNum = 2;
    unk1E4 = 0;
    passFlag = 0;
    cnt = 0;
    fadeAlpha = 1.0f;
}

unsigned char ccRaceFlag::main()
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
            ccPassGusoRaceFlag(no);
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
        effect();
    }
    return 0;
}

float ccRaceFlag::GetAlpha()
{
    return fadeAlpha;
}

void ccRaceFlag::effect()
{
}

// Race data still read only by assembly.
sceVu0FVECTOR D_006D80E0[5] = {
    { 0.0f, 0.0f, 0.0f, 1.0f },
    { -1053.387f, -6024.298f, 0.0f, 1.0f },
    { -2902.544f, -3602.701f, 1.0f, 1.0f },
    { 0.0f, -6612.764f, -400.0f, 1.0f },
    { 1000.0f, -3363.56f, 0.0f, 1.0f },
};
short D_006D8130[5] = { 0x0, 0x4000, 0x4000, -0x8000, -0x5C00 };
sceVu0FVECTOR D_006D8140[5] = {
    { 0.0f, 0.0f, 0.0f, 1.0f },
    { -1586.93f, -5505.16f, 0.0f, 1.0f },
    { -3486.2f, -3325.04f, 2.0f, 1.0f },
    { -25.91f, -7438.29f, -337.99f, 1.0f },
    { 702.72f, -2614.17f, 1.0f, 1.0f },
};
sceVu0FVECTOR D_006D8190[5] = {
    { 0.0f, 0.0f, 0.0f, 1.0f },
    { 0.0f, 0.0f, 0.72f, 0.0f },
    { 0.0f, 0.0f, 1.5f, 0.0f },
    { 0.0f, 0.0f, 1.5f, 0.0f },
    { 0.0f, 0.0f, 1.65f, 0.0f },
};
sceVu0FVECTOR D_006D81E0[5] = {
    { 0.0f, 0.0f, 0.0f, 1.0f },
    { -832.81f, -5619.31f, 124.21f, 1.0f },
    { -2745.63f, -3667.81f, 206.7f, 1.0f },
    { 307.17f, -6652.03f, -54.47f, 1.0f },
    { 941.0f, -3552.84f, 263.0f, 1.0f },
};
sceVu0FVECTOR D_006D8230[5] = {
    { 0.0f, 0.0f, 0.0f, 1.0f },
    { -1331.98f, -5639.66f, 144.52f, 1.0f },
    { -3226.85f, -3545.01f, 148.03f, 1.0f },
    { 141.76f, -7121.28f, -103.86f, 1.0f },
    { 899.29f, -3057.95f, 205.17f, 1.0f },
};
float D_006D8280[5] = { 0.0f, 250.0f, 250.0f, -200.0f, 250.0f };
float D_006D82A0[5] = { 0.0f, 150.0f, 150.0f, -100.0f, 200.0f };
sceVu0FVECTOR D_006D82C0[5] = {
    { 0.0f, 0.0f, 0.0f, 1.0f },
    { -1883.66f, -5645.44f, 0.0f, 1.0f },
    { -3510.78f, -3525.42f, 2.0f, 1.0f },
    { -73.68f, -7601.63f, -338.0f, 1.0f },
    { 924.32f, -2549.96f, 1.0f, 1.0f },
};
char* D_006D8310[4] = { "", "ANM_xp_cup1_a", "ANM_xp_cup2_a", "ANM_xp_cup3_a" };
char* D_006D8320[4] = { "", "ANM_xp_1st_a", "ANM_xp_2nd_a", "ANM_xp_3rd_a" };

INCLUDE_ASM("asm/gcmn/nonmatchings/source/pgrace", __ct__10ccGusoRaceFv);

ccGusoRace::~ccGusoRace()
{
    delete modelLayer;
    delete hudLayer;
    delete countAnm;
    delete chnutAnm;
    delete timeMask;
    delete flagMask[0];
    delete flagMask[1];
    delete flagMask[2];
    delete timeMask2[0];
    delete timeMask2[1];
    delete timeMask2[2];
    if (cupAnm) {
        delete cupAnm;
    }

    if (rankAnm) {
        delete rankAnm;
    }

    // Retail tests outAnm and unk2C but deletes cupAnm and rankAnm again.
    if (outAnm) {
        delete cupAnm;
    }

    if (unk2C) {
        delete rankAnm;
    }
}

INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgrace", D_006D8330);

INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgrace", D_006D83C0);

INCLUDE_ASM("asm/gcmn/nonmatchings/source/pgrace", func_005FD820);

INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgrace", D_006D8410);

INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgrace", D_006D84A0);

INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgrace", D_006D8530);

INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgrace", D_006D8580);

INCLUDE_ASM("asm/gcmn/nonmatchings/source/pgrace", func_005FDAF0);

INCLUDE_ASM("asm/gcmn/nonmatchings/source/pgrace", func_005FDD10);

INCLUDE_ASM("asm/gcmn/nonmatchings/source/pgrace", Main__10ccGusoRaceFv);

INCLUDE_ASM("asm/gcmn/nonmatchings/source/pgrace", func_005FE290);

INCLUDE_ASM("asm/gcmn/nonmatchings/source/pgrace", func_005FE830);

INCLUDE_ASM("asm/gcmn/nonmatchings/source/pgrace", func_005FEAB0);

INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgrace", D_006D85D0);

INCLUDE_ASM("asm/gcmn/nonmatchings/source/pgrace", func_005FEE10);

INCLUDE_ASM("asm/gcmn/nonmatchings/source/pgrace", func_005FF3D0);

INCLUDE_ASM("asm/gcmn/nonmatchings/source/pgrace", func_005FF520);

// pgrider: whether a Grunty ride (pcgs) is still running.
bool ccCheckPucciguso();

static ccTscb* gusoRaceThread;
ccGusoRace* gusoRace;

void ccThGusoRace(ccTscb* tsm)
{
    tsm->name = "PG_RACE";
    tsm->param[2] = 0;

    gusoRace = new ccGusoRace;
    gusoRace->course = tsm->param[0];
    gusoRace->Main();
    do {
        tsm->Breath(1);
    } while (ccCheckPucciguso());

    ccMenu->forbid = 0;
    delete gusoRace;
    gusoRaceThread = 0;
    gusoRace = 0;
    ccDeleteThread(tsm);
}

void ccPassGusoRaceFlag(int no)
{
    if (gusoRace) {
        gusoRace->flagOrder[gusoRace->flagNum] = no;
    }
}

unsigned char ccCheckGusoRaceEnd()
{
    if (gusoRace) {
        return gusoRace->endFlag;
    }
    return 0;
}

unsigned char ccCheckGusoRace()
{
    if (game->area) {
        return 0;
    }
    return !(gusoRace == 0);
}

void ccInitGusoRace()
{
    int i;

    gusoRaceThread = 0;
    gusoRace = 0;
    for (i = 0; i < 3; i++) {
        raceFlag[i] = 0;
    }
}

void ccStartGusoRace(int course)
{
    if (game->area == 0 && gusoRaceThread == 0) {
        gusoRaceThread = ccStartThread(ccThGusoRace, 0x3F, 0x1000);
        gusoRaceThread->param[0] = course;
    }
}

INCLUDE_ASM("asm/gcmn/nonmatchings/source/pgrace", func_005FF880);

ccGusoRaceRecord gusoRaceRecord[4][3] = {
    { { "Balmung", 0x258, 0x92 }, { "Gardenia", 0x272, 0x92 }, { "Cima", 0x286, 0x93 } },
    { { "Balmung", 0x22F, 0x94 }, { "Moonstone", 0x241, 0x95 }, { "Edajima", 0x259, 0x91 } },
    { { "Balmung", 0x1F4, 0x91 }, { "Nuke Usagimaru", 0x216, 0x96 }, { "Hayate", 0x21D, 0x97 } },
    { { "Balmung", 0xFF, 0x98 }, { "Crim", 0x116, 0x98 }, { "Culhwh", 0x123, 0x99 } },
};
ccGusoRaceRival gusoRaceRival[4][3] = {
    { { 0x92, { 3, 1, 1 } }, { 0x93, { 1, 3, 3 } }, { 0x91, { 2, 2, 2 } } },
    { { 0x94, { 3, 0, 0 } }, { 0x95, { 1, 3, 3 } }, { 0x91, { 2, 1, 2 } } },
    { { 0x96, { 1, 3, 3 } }, { 0x97, { 3, 0, 0 } }, { 0x91, { 2, 2, 1 } } },
    { { 0x98, { 3, 2, 0 } }, { 0x99, { 1, 3, 3 } }, { 0x91, { 2, 1, 3 } } },
};

ccGusoRaceRecord* ccGetGusoRaceRecord(int course)
{
    return gusoRaceRecord[course - 1];
}

ccGusoRaceRival* ccGetGusoRaceRival(int course)
{
    return gusoRaceRival[course - 1];
}
