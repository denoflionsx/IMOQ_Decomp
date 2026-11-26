#line 2 "D:\\usr\\RpgUS\\prog\\source\\town04.cpp"
#include "libvu0.h"
#include "math.h"
#include "source/camera.h"
#include "source/ccSaveData.h"
#include "source/dungeon.h"
#include "source/player.h"
#include "source/roottown.h"
#include "source/snow.h"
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

#include "source/town04.h"
#include "include_asm.h"
#include "source/vector.h"

STATIC_MODEL_INFO RT_MODELTABLE04[16] = {
    { 1, "MDL_sr4flo1", 2, "DMY_sr4flo1pos", 100000.0f },     { 1, "MDL_sr4flo2", 2, "DMY_sr4flo2pos", 100000.0f },
    { 1, "MDL_sr4flo3", 2, "DMY_sr4flo3pos", 100000.0f },     { 2, "MDL_sr4obj1_1", 2, "DMY_sr4obj1_1pos", 100000.0f },
    { 2, "MDL_sr4obj1_2", 2, "DMY_sr4obj1_2pos", 100000.0f }, { 2, "MDL_sr4obj1_3", 2, "DMY_sr4obj1_3pos", 100000.0f },
    { 2, "MDL_sr4wep1", 2, "DMY_sr4wep1pos", 100000.0f },     { 2, "MDL_sr4mag1", 2, "DMY_sr4mag1pos", 100000.0f },
    { 2, "MDL_sr4fai1", 2, "DMY_sr4fai1pos", 100000.0f },     { 2, "MDL_sr4ite1", 2, "DMY_sr4ite1pos", 100000.0f },
    { 2, "MDL_sr4sav1", 2, "DMY_sr4sav1pos", 100000.0f },     { 3, "MDL_sr4obj2_1", 2, "DMY_sr4obj2_1pos", 100000.0f },
    { 3, "MDL_sr4obj2_2", 2, "DMY_sr4obj2_2pos", 100000.0f }, { 3, "MDL_sr4obj2_3", 2, "DMY_sr4obj2_3pos", 100000.0f },
    { 3, "MDL_sr4obj2_2", 2, "DMY_sr4obj2_2pos", 100000.0f }, { 3, "MDL_sr4obj2_2", 2, "DMY_sr4obj2_2pos", 100000.0f },
};

STATIC_OBJ_INFO RT_OBJTABLE04[1] = {
    { 2, 0, "ANM_sr4tre1a", 0, 0, 100000.0f },
};

LIGHT_INFO town04Light[6] = {
    { 0, "LGT_sr4lig1" }, { 1, "LGT_sr4omn1" }, { 1, "LGT_sr4omn2" }, { 1, "LGT_sr4omn3" }, { 1, "LGT_sr4omn4" }, { 1, "LGT_sr4omn5" },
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

// Player marker x, in screen pixels
static inline void IconX(int& px, float x)
{
    px = (int)(70.0f + (mapX + x));
}

inline void SetMapFrame(ccLayer* l)
{
#pragma stale_hascall(1, 0, 0, 0, 0, 0, 0, 1)
    l->view->SetFrame(340.0f, 36.0f, 160.0f, 160.0f, 80.0f, 80.0f, 1.0f, 1.0f);
}

// The enlarged map covers the whole screen.
inline void SetFullMapFrame(ccLayer* l)
{
    l->view->SetFrame(0.0f, 0.0f, SCREEN_W, SCREEN_H);
}

ROOTTOWN04::ROOTTOWN04()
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
    townCode = 3;
    cloudFlag = 0;

    worldman->mapLayer = new ccLayer(50, 0);
    SetMapFrame(worldman->mapLayer);
    mapBaseLayer = new ccLayer(40, 0);
    SetMapFrame(mapBaseLayer);
    fullMapLayer = new ccLayer(45, 0);
    SetFullMapFrame(fullMapLayer);

    mapw = 140;
    maph = 256;
    stepw = 0.8f;
    steph = 0.8f;

    if (saveData->crisis) {
        ccs = ccStream::GetCCSAdrs("town04d");
    }
    else {
        ccs = ccStream::GetCCSAdrs("town04");
    }

    r = 0xFB;
    g = 0xF0;
    b = 0xC8;
#pragma stale_hascall(0, 0, 0, 0, 1, 1)

    fogcolor = r | (g << 8) | (b << 16);
    cc3d->SetFog(1500.0f, 10000.0f, 0.0f, 30.0f, fogcolor);
    ccSys->SetClearColor(fogcolor);

    for (i = 0; i < 50; i++) {
        modelArray[i] = 0;
    }
    for (i = 0; i < 15; i++) {
        anmArray[i] = 0;
    }

    for (i = 0; i < sizeof(RT_MODELTABLE04) / sizeof(STATIC_MODEL_INFO); i++) {
        modelArray[i] = new STATICMODEL(ccs, &RT_MODELTABLE04[i]);
    }
    for (i = 0; i < sizeof(RT_OBJTABLE04) / sizeof(STATIC_OBJ_INFO); i++) {
        anmArray[i] = new STATICOBJECT(ccs, &RT_OBJTABLE04[i]);
    }

    bg = 0;
    cbg[0] = 0;
    cbg[1] = 0;
    cbg[2] = 0;

    bg2[0] = new ccClump((ccClumpChunk*)GetChunk(ccs, "CMP_sr4bac1"));
    bg2[1] = new ccClump((ccClumpChunk*)GetChunk(ccs, "CMP_sr4clo1_1"));
    bg2[2] = new ccClump((ccClumpChunk*)GetChunk(ccs, "CMP_sr4clo1_2"));
    bg2[3] = new ccClump((ccClumpChunk*)GetChunk(ccs, "CMP_sr4clo2"));
    bg2[4] = new ccClump((ccClumpChunk*)GetChunk(ccs, "CMP_sr4sun1"));
    bg2[0]->SetFogSw(0);
    bg2[1]->SetFogSw(0);
    bg2[2]->SetFogSw(0);
    bg2[3]->SetFogSw(0);
    bg2[4]->SetFogSw(0);

    map[3] = 0;
    if (saveData->crisis) {
        cbg[0] = new ccClump((ccClumpChunk*)GetChunk(ccs, "CMP_sr4dat1_1"));
        cbg[1] = new ccClump((ccClumpChunk*)GetChunk(ccs, "CMP_sr4dat1_2"));
        cbg[2] = new ccClump((ccClumpChunk*)GetChunk(ccs, "CMP_sr4dat1_3"));
        cbg[0]->SetFogSw(0);
        cbg[1]->SetFogSw(0);
        cbg[2]->SetFogSw(0);

        map[0] = new ccMask(0x80, 0x20);
        map[0]->layer = mapBaseLayer;
        map[0]->SetTex("town04d", "TEX_sr4map1", 1);
        map[1] = new ccMask(0x80, 0x20);
        map[1]->layer = fontLayer;
        map[1]->SetTex("town04d", "TEX_sr4map1", 1);
        map[3] = new ccMask(0x80, 0x20);
        map[3]->layer = fullMapLayer;
        map[3]->SetTex("town04d", "TEX_sr4map1", 1);
    }
    else {
        map[0] = new ccMask(0x80, 0x20);
        map[0]->layer = mapBaseLayer;
        map[0]->SetTex("town04", "TEX_sr4map1", 1);
        map[1] = new ccMask(0x80, 0x20);
        map[1]->layer = fontLayer;
        map[1]->SetTex("town04", "TEX_sr4map1", 1);
        map[3] = new ccMask(0x80, 0x20);
        map[3]->layer = fullMapLayer;
        map[3]->SetTex("town04", "TEX_sr4map1", 1);
    }
    map[2] = new ccMask(6, 6);
    map[2]->layer = worldman->mapLayer;
    map[2]->SetTex("xallow0", "TEX_xallow0", 1);

    lgtAnm = new ccAnm;
    lgtAnm->SetLightEnv(LIGHT_ENV_GLOBAL);

    lgtAnm->SetAnm((ccAnmChunk*)ccs->GetChunkAdrsF("ANM_sr4bac1a", 0), 0);
    GetSubst(lgtAnm, town04Light[0].lightName);
    lgtAnm->AnimateForward();

    lightNum = 0;

    lgtAnm->GetAmbient(amb);
    cc3d->SetAmbient(amb);

    for (i = 0; i < sizeof(town04Light) / sizeof(LIGHT_INFO); i++) {
        switch (town04Light[i].type) {
        case 0:
            dist = (ccDistantLight*)GetSubst(lgtAnm, town04Light[i].lightName);
            cc3d->lightGrp.AddGrp(dist);
            worldman->SetLightDirection(dist);
            lightList[lightNum] = dist;
            lightNum++;
            break;
        case 1:
            omni = (ccOmniLight*)GetSubst(lgtAnm, town04Light[i].lightName);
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
    for (i = 0; i < 25; i++) {
        cloud[i] = new CLOUD;
    }

    lensflare = new LENSFLARE(effccs);
}

ROOTTOWN04::~ROOTTOWN04()
{
    int i;

    delete bg2[0];
    delete bg2[1];
    delete bg2[2];
    delete bg2[3];
    delete bg2[4];

    delete lensflare;
    delete mapBaseLayer;
    delete fullMapLayer;

    for (i = 0; i < 25; i++) {
        delete cloud[i];
    }
}

void ROOTTOWN04::DrawBG()
{
    static float v[2] = { 0.0f, 0.0f };
    sceVu0FVECTOR pos = { 0.0f, 0.0f, 0.0f, 1.0f };
    sceVu0FVECTOR rot = { 0.0f, 0.0f, 0.0f, 1.0f };
    ccMaterial* mat;
    ccDummyPosChunk* dmy;

    v[0] += 0.01f;
    v[1] += 0.002f;

    if (v[0] > 1.0f) {
        v[0] = 0.0f;
    }
    if (v[1] > 1.0f) {
        v[1] = 0.0f;
    }
    mat = (ccMaterial*)ccs->GetSubstAdrsF("MAT_sr4clo1", 0);
    mat->u = Ftoi12(v[0]) - mat->chunk->cropU;
    mat = (ccMaterial*)ccs->GetSubstAdrsF("MAT_sr4clo2", 0);
    mat->u = Ftoi12(v[0]) - mat->chunk->cropU;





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

    dmy = (ccDummyPosChunk*)ccs->GetChunkAdrsF("DMY_sr4lig1point", 0);
    bg2[4]->SetMatrix_PosRotZYX(dmy->pos, rot);

    bg2[4]->Draw();

    pos[0] = 0.0f;
    pos[1] = 0.0f;
    pos[2] = 0.0f;

    if (saveData->crisis) {
        mat = (ccMaterial*)ccs->GetSubstAdrsF("MAT_sr4dat1_2", 0);
        mat->u = Ftoi12(v[1]) - mat->chunk->cropU;
        mat = (ccMaterial*)ccs->GetSubstAdrsF("MAT_sr4dat1_3", 0);
        mat->u = Ftoi12(v[1]) - mat->chunk->cropU;
        mat->v = Ftoi12(v[1]) - mat->chunk->cropV;

        ccLayer::active = worldman->bgLayer[2];
        cbg[0]->SetMatrix_PosRotZYX(pos, rot);
        cbg[0]->Draw();
        ccLayer::active = worldman->bgLayer[3];
        cbg[1]->SetMatrix_PosRotZYX(pos, rot);
        cbg[1]->Draw();
        ccLayer::active = worldman->bgLayer[4];
        cbg[2]->SetMatrix_PosRotZYX(pos, rot);
        cbg[2]->Draw();
    }

    ccLayer::active = worldman->bgLayer[5];
    bg2[1]->SetMatrix_PosRotZYX(pos, rot);

    bg2[1]->Draw();
    bg2[2]->SetMatrix_PosRotZYX(pos, rot);

    bg2[2]->Draw();
    bg2[3]->SetMatrix_PosRotZYX(pos, rot);

    bg2[3]->Draw();
}

ICONPOS RT04ICONPOS[6] = {
    { 70, 74, 231, 120, -1, -1, -1, -1, 128 }, { 70, 121, 231, 96, -1, -1, -1, -1, 128 }, { 28, 50, 231, 48, -1, -1, -1, -1, 128 },
    { 17, 128, 231, 24, -1, -1, -1, -1, 128 }, { 112, 50, 231, 72, -1, -1, -1, -1, 128 }, { 121, 128, 231, 0, -1, -1, -1, -1, 128 },
};

void ROOTTOWN04::DrawObj()
{
    int i;

    objTexGrp->LockBlt();

    for (i = 0; i < sizeof(RT_MODELTABLE04) / sizeof(STATIC_MODEL_INFO); i++) {
        if (modelArray[i]->type == 2) {
            modelArray[i]->Draw();
        }
    }
    for (i = 0; i < sizeof(RT_OBJTABLE04) / sizeof(STATIC_OBJ_INFO); i++) {
        if (anmArray[i]->type == 2) {
            anmArray[i]->Draw();
        }
    }

    objTexGrp->UnlockBlt();
    objTexGrp->MakePacketLoadData(ccLayer::active);
}

void ROOTTOWN04::DrawObj2()
{
    int i;

    objTexGrp2->LockBlt();

    for (i = 0; i < sizeof(RT_MODELTABLE04) / sizeof(STATIC_MODEL_INFO); i++) {
        if (modelArray[i]->type == 3) {
            modelArray[i]->Draw();
        }
    }

    for (i = 0; i < sizeof(RT_OBJTABLE04) / sizeof(STATIC_OBJ_INFO); i++) {
        if (anmArray[i]->type == 3) {
            anmArray[i]->Draw();
        }
    }

    objTexGrp2->UnlockBlt();
    objTexGrp2->MakePacketLoadData(ccLayer::active);
}

void ROOTTOWN04::DrawFloor()
{
    int i;

    floorTexGrp->LockBlt();
    for (i = 0; i < sizeof(RT_MODELTABLE04) / sizeof(STATIC_MODEL_INFO); i++) {
        if (modelArray[i]->type == 1) {
            modelArray[i]->Draw();
        }
    }

    floorTexGrp->UnlockBlt();
    floorTexGrp->MakePacketLoadData(ccLayer::active);
}

extern "C" float D_00386ED8;
float D_00386ED8 = 0.0f;

INCLUDE_ASM("asm/gcmn/nonmatchings/source/town04", DrawMap__10ROOTTOWN04Fv);

void ROOTTOWN04::Draw()
{
    int i;
    static float u = 0.0f;
    sceVu0FVECTOR camPos;

    if (!cloudFlag) {
        cloudFlag = 1;
        for (i = 0; i < 25; i++) {
            cloud[i]->Init(effccs, 0);
        }
    }

    cameraGetPos(camPos, camID);
    worldman->SetActiveLayer(1);

    DrawBG();
    worldman->SetActiveLayer(1);
    DrawObj2();
    DrawObj();
    DrawFloor();

    DrawMap();

    worldman->SetActiveLayer(3);
    lensflare->Draw(ccs, "DMY_sr4lig1point", 0);

    if (cloudFlag) {
        for (i = 0; i < 25; i++) {
            cloud[i]->Move();
            cloud[i]->Draw();
        }
    }
    worldman->SetActiveLayer(0);
}
