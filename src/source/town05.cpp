#line 2 "D:\\usr\\RpgUS\\prog\\source\\town05.cpp"
#include "libvu0.h"
#include "math.h"
#include "stdio.h"
#include "string.h"
#include "source/camera.h"
#include "source/ccSaveData.h"
#include "source/player.h"
#include "source/sobj.h"
#include "source/pgrace.h"
#include "source/world_man.h"
#include "system/font.h"
#include "system/libcc3d.h"
#include "system/libccs.h"
#include "system/libccs2.h"
#include "system/sprite.h"
#include "system/syshelper.h"
#include "system/syslayer.h"
#include "system/sysview.h"
#include "system/fade.h"
#include "system/system.h"

#include "source/town05.h"
#include "include_asm.h"

STATIC_MODEL_INFO RT_MODELTABLE05[7] = {
    { 1, "MDL_sr5flo1", 1, "DMY_sr5flo1pos", 100000.0f }, { 2, "MDL_sr5obj1", 1, "DMY_sr5obj1pos", 100000.0f }, { 2, "MDL_sr5obj2", 1, "DMY_sr5obj2pos", 100000.0f },
    { 2, "MDL_sr5obj3", 1, "DMY_sr5obj3pos", 100000.0f }, { 3, "MDL_sr5oba1", 1, "DMY_sr5oba1pos", 100000.0f }, { 3, "MDL_sr5oba2", 1, "DMY_sr5oba2pos", 100000.0f },
    { 3, "MDL_sr5oba3", 1, "DMY_sr5oba3pos", 100000.0f },
};

LIGHT_INFO town05Light[20] = {
    { 0, "LGT_fdirect01" }, { 1, "LGT_omni01" }, { 1, "LGT_omni02" }, { 1, "LGT_omni03" }, { 1, "LGT_omni04" }, { 1, "LGT_omni05" }, { 1, "LGT_omni06" },
    { 1, "LGT_omni07" },    { 1, "LGT_omni08" }, { 1, "LGT_omni09" }, { 1, "LGT_omni10" }, { 1, "LGT_omni11" }, { 1, "LGT_omni12" }, { 1, "LGT_omni13" },
    { 1, "LGT_omni14" },    { 1, "LGT_omni15" }, { 1, "LGT_omni16" }, { 1, "LGT_omni17" }, { 1, "LGT_omni18" }, { 1, "LGT_omni19" },
};

// Town map window origin on screen
static const float mapX = 340.0f;
static const float mapY = 36.0f;

// FAKEMATCH
static double DroppedDouble(double a, double b)
{
    return a + b;
}

// A world coordinate in map steps
static inline int MapStep(float v, float step)
{
    int t = v / 100.0f;
    return t * step;
}

// Whether a map y lies below the top edge of the map window
static inline unsigned char InMapY(float y)
{
    return y > mapY;
}

// Mirrors a facility icon left of the map center, except during a
// Grunty race
static inline void FlipIcon(ccMask*& icon)
{
    if (!ccCheckGusoRace()) {
        icon->ctrl |= 0x20;
    }
}

// Player marker x, in screen pixels
static inline void IconX(int& px, float x)
{
    px = (int)(87.0f + (mapX + x));
}

inline void SetMapFrame(ccLayer* l)
{
#pragma stale_hascall(0, 0, 0, 0, 0, 0, 0, 1)
    l->view->SetFrame(340.0f, 36.0f, 160.0f, 160.0f, 80.0f, 80.0f, 1.0f, 1.0f);
}

// The enlarged map covers the whole screen.
inline void SetFullMapFrame(ccLayer* l)
{
l->view->SetFrame(0.0f, 0.0f, SCREEN_W, SCREEN_H);
}

ROOTTOWN05::ROOTTOWN05()
{
    int i;
    int r;
    int g;
    int b;
    sceVu0FVECTOR amb;
    ccDistantLight* dist;
    ccOmniLight* omni;
    sceVu0FVECTOR pos = { 0.0f, 4200.0f, 0.0f, 1.0f };
    sceVu0FVECTOR rot = { 0.0f, 0.0f, 0.0f, 1.0f };
    unsigned int fogcolor;
    char name[32];
    townCode = 4;

    cloudFlag = 0;

    worldman->mapLayer = new ccLayer(50, 0);
    SetMapFrame(worldman->mapLayer);
    mapBaseLayer = new ccLayer(40, 0);
    SetMapFrame(mapBaseLayer);
    fullMapLayer = new ccLayer(45, 0);
    SetFullMapFrame(fullMapLayer);

    mapw = 140;
    maph = 256;
    stepw = 2.0f;
    steph = 2.0f;

    if (saveData->crisis) {
        ccs = ccStream::GetCCSAdrs("town05");
    }
    else {
        ccs = ccStream::GetCCSAdrs("town05");
    }

    r = 0x80;
    g = 0xC0;
    b = 0xF0;
#pragma stale_hascall(0, 0, 0, 0, 1, 1)

    fogcolor = r | (g << 8) | (b << 16);
    cc3d->SetFog(1500.0f, 10000.0f, 0.0f, 75.0f, fogcolor);
    ccSys->SetClearColor(fogcolor);

    for (i = 0; i < 50; i++) {
        modelArray[i] = 0;
    }
    for (i = 0; i < 15; i++) {
        anmArray[i] = 0;
    }

    for (i = 0; i < sizeof(RT_MODELTABLE05) / sizeof(STATIC_MODEL_INFO); i++) {
        modelArray[i] = new STATICMODEL(ccs, &RT_MODELTABLE05[i]);
    }

    bg = 0;
    cbg[0] = 0;
    cbg[1] = 0;
    cbg[2] = 0;

    bg2[0] = new ccClump((ccClumpChunk*)GetChunk(ccs, "CMP_sr5bac1"));
    bg2[0]->SetFogSw(0);
    bg2[1] = 0;
    bg2[2] = 0;
    bg2[3] = 0;

    map[0] = 0;
    map[1] = 0;
    map[2] = 0;
    map[3] = 0;

    map[0] = new ccMask(0x80, 0x20);
    map[0]->layer = mapBaseLayer;
    map[0]->SetTex("town05", "TEX_sr5map1", 1);
    map[1] = new ccMask(0x80, 0x20);
    map[1]->layer = fontLayer;
    map[1]->SetTex("town05", "TEX_sr5map1", 1);
    map[2] = new ccMask(6, 6);
    map[2]->layer = worldman->mapLayer;
    map[2]->SetTex("xallow0", "TEX_xallow0", 1);
    map[3] = new ccMask(6, 6);
    map[3]->layer = fullMapLayer;
    map[3]->SetTex("town05", "TEX_sr5map1", 1);

    lgtAnm = new ccAnm;
    lgtAnm->SetLightEnv(LIGHT_ENV_GLOBAL);

    lgtAnm->SetAnm((ccAnmChunk*)ccs->GetChunkAdrsF("ANM_sr5bac1a", 0), 0);
    GetSubst(lgtAnm, town05Light[0].lightName);
    lgtAnm->AnimateForward();

    lightNum = 0;

    lgtAnm->GetAmbient(amb);
    cc3d->SetAmbient(amb);

    for (i = 0; i < sizeof(town05Light) / sizeof(LIGHT_INFO); i++) {
        switch (town05Light[i].type) {
        case 0:
            dist = (ccDistantLight*)GetSubst(lgtAnm, town05Light[i].lightName);
            cc3d->lightGrp.AddGrp(dist);
            worldman->SetLightDirection(dist);
            lightList[lightNum] = dist;
            lightNum++;
            break;
        case 1:
            omni = (ccOmniLight*)GetSubst(lgtAnm, town05Light[i].lightName);
            cc3d->lightGrp.AddGrp(omni);
            lightList[lightNum] = omni;
            lightNum++;
            break;
        }
    }

    bgTexGrp = (ccBltGrpChunk*)ccs->GetChunkAdrsF("BLT_bg", 0);
    objTexGrp = (ccBltGrpChunk*)ccs->GetChunkAdrsF("BLT_obj", 0);
    objTexGrp2 = (ccBltGrpChunk*)ccs->GetChunkAdrsF("BLT_obj2", 0);
    floorTexGrp = (ccBltGrpChunk*)ccs->GetChunkAdrsF("BLT_floor", 0);

    effccs = ccStream::GetCCSAdrs("town_z");

    LensFlare[0] = new ccEff((ccEffChunk*)effccs->GetChunkAdrsF("EFF_sflenz_2", 0), 1);
    LensFlare[1] = new ccEff((ccEffChunk*)effccs->GetChunkAdrsF("EFF_sflenz_3", 0), 1);
    LensFlare[2] = new ccEff((ccEffChunk*)effccs->GetChunkAdrsF("EFF_sflenz_4", 0), 1);
    LensFlare[3] = new ccEff((ccEffChunk*)effccs->GetChunkAdrsF("EFF_sflenz_5", 0), 1);
    LensFlare[4] = new ccEff((ccEffChunk*)effccs->GetChunkAdrsF("EFF_sflenz_6", 0), 1);
    LensFlare[5] = new ccEff((ccEffChunk*)effccs->GetChunkAdrsF("EFF_sflenz_1", 0), 1);

    // Each omni light point flickers on its own timer.
    for (i = 0; i < 19; i++) {
        omniEff[i] = new ccEff((ccEffChunk*)ccs->GetChunkAdrsF("EFF_se1_1ef1", 0), 1);
        omniEff[i]->prim = omniEff[i]->GetPrim() & ~(ulong)0x20;
        omniFrame[i] = fieldrand(omniEff[i]->patNum);
        omniWait[i] = fieldrand(100) + 30;
        omniCnt[i] = fieldrand(15) + 1;
    }
    for (i = 0; i < 19; i++) {
        memset(name, 0, sizeof(name));
        sprintf(name, "DMY_omnpoint%.2d", i + 1);
        sceVu0CopyVector(omniPos[i], ((ccDummyPosChunk*)ccs->GetChunkAdrsF(name, 0))->pos);
    }
}

ROOTTOWN05::~ROOTTOWN05()
{
    int i;

    delete bg2[0];
    delete bg2[1];
    delete bg2[2];
    delete bg2[3];

    for (i = 0; i < 6; i++) {
        delete LensFlare[i];
    }

    delete mapBaseLayer;
    delete fullMapLayer;
    for (i = 0; i < 19; i++) {
        delete omniEff[i];
    }
}

void ROOTTOWN05::DrawBG()
{
    static float v[2] = { 0.0f, 0.0f };
    sceVu0FVECTOR pos = { 0.0f, 0.0f, 0.0f, 1.0f };
    sceVu0FVECTOR rot = { 0.0f, 0.0f, 0.0f, 1.0f };

    static float v2 = 0.0f;

    v[0] += 0.01f;
    v[1] += 0.02f;
    v2 += 0.001f;

    if (v[0] > 1.0f) {
        v[0] = 0.0f;
    }
    if (v[1] > 1.0f) {
        v[1] = 0.0f;
    }
    if (v2 > 1.0f) {
        v2 = 0.0f;
    }

    pos[0] = cx;
    pos[1] = cy;
    pos[2] = 0.0f;

    pos[0] = 0.0f;
    pos[1] = 0.0f;
    pos[2] = 0.0f;

    ccLayer::active = worldman->bgLayer[0];
    bg2[0]->SetMatrix_PosRotZYX(pos, rot);

    bg2[0]->Draw();
    ccLayer::active = worldman->bgLayer[1];
}

ICONPOS RT05ICONPOS[6] = {
    { 92, 215, 231, 120, -1, -1, -1, -1, 128 }, { 62, 82, 231, 96, -1, -1, -1, -1, 128 }, { 14, 66, 231, 48, -1, -1, -1, -1, 128 },
    { 76, 130, 231, 24, -1, -1, -1, -1, 128 },  { 48, 23, 231, 72, -1, -1, -1, -1, 128 }, { 111, 67, 231, 0, -1, -1, -1, -1, 128 },
};

void ROOTTOWN05::DrawObj()
{
    int i;

    objTexGrp->LockBlt();

    for (i = 0; i < sizeof(RT_MODELTABLE05) / sizeof(STATIC_MODEL_INFO); i++) {
        if (modelArray[i]->type == 2) {
            modelArray[i]->Draw();
        }
    }

    objTexGrp->UnlockBlt();
    objTexGrp->MakePacketLoadData(ccLayer::active);
}

void ROOTTOWN05::DrawObj2()
{
    int i;

    objTexGrp2->LockBlt();

    for (i = 0; i < sizeof(RT_MODELTABLE05) / sizeof(STATIC_MODEL_INFO); i++) {
        if (modelArray[i]->type == 3) {
            modelArray[i]->Draw();
        }
    }

    objTexGrp2->UnlockBlt();
    objTexGrp2->MakePacketLoadData(ccLayer::active);
}

void ROOTTOWN05::DrawFloor()
{
    int i;

    floorTexGrp->LockBlt();
    for (i = 0; i < sizeof(RT_MODELTABLE05) / sizeof(STATIC_MODEL_INFO); i++) {
        if (modelArray[i]->type == 1) {
            modelArray[i]->Draw();
        }
    }

    floorTexGrp->UnlockBlt();
    floorTexGrp->MakePacketLoadData(ccLayer::active);
}

extern "C" float D_00386EEC;
float D_00386EEC = 0.0f;

INCLUDE_ASM("asm/gcmn/nonmatchings/source/town05", DrawMap__10ROOTTOWN05Fv);

void ROOTTOWN05::Draw()
{
    int i;

    DrawBG();
    worldman->SetActiveLayer(1);

    DrawObj2();
    DrawObj();
    DrawFloor();

    DrawMap();

    for (i = 0; i < sizeof(RT_MODELTABLE05) / sizeof(STATIC_MODEL_INFO); i++) {
        if (modelArray[i]->type == 0) {
            modelArray[i]->Draw();
        }
    }

    worldman->SetActiveLayer(3);
    for (i = 0; i < 19; i++) {
        if (omniWait[i] == 0) {
            omniEff[i]->Draw(omniPos[i], fieldrand(omniEff[i]->patNum));
            omniCnt[i]--;
            if (omniCnt[i] == 0) {
                omniWait[i] = fieldrand(100) + 30;
                omniCnt[i] = fieldrand(15) + 1;
            }
        }
        else {
            omniWait[i]--;
            omniEff[i]->Draw(omniPos[i], omniFrame[i]);
            omniFrame[i]++;
            if (omniFrame[i] == omniEff[i]->patNum) {
                omniFrame[i] = 0;
            }
        }
    }

    worldman->SetActiveLayer(0);
}
