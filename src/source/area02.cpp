// D:\usr\RpgUS\prog\source\area02.cpp
// Event area 2: an area in two blocks. Block 0 is a valley with clouds and a
// waterfall background; block 1 is a lit interior with a rotating ring and a
// lens flare.

#include "include_asm.h"
#include "eetypes.h"
#include "libvu0.h"
#include "source/area.h"
#include "source/camera.h"
#include "source/event.h"
#include "source/mother.h"
#include "source/sobj.h"
#include "source/world_man.h"
#include "system/libcc3d.h"
#include "system/libcc3d_blt.h"
#include "system/libcc3d_clump.h"
#include "system/libcc3d_eff.h"
#include "system/libccs.h"
#include "system/libccs2.h"
#include "system/syshelper.h"
#include "system/syslayer.h"
#include "system/system.h"

extern signed short camID;

class EVENTAREA02 : public EVENTAREA {  // size 0x1e8
public:
    /* 0x1C4 */ ccEff* LensFlare[6];
    /* 0x1DC */ ccStream* effccs;
    /* 0x1E0 */ int blk;
    /* 0x1E4 */ ccAnm* revAnm;

    EVENTAREA02();
    ~EVENTAREA02();
    void ChangeBlock(int block);
    void DrawLensFlare();
    void DrawBG();
    void DrawObj();
    void DrawObj2();
    void DrawFloor();
    void Draw();
};
typedef char check_size_EVENTAREA02[sizeof(EVENTAREA02) == 0x1e8 ? 1 : -1];

class LIGHT_INFO {  // size 0x8
public:
    /* 0x00 */ int type;
    /* 0x04 */ char* lightName;
};
typedef char check_size_LIGHT_INFO[sizeof(LIGHT_INFO) == 0x8 ? 1 : -1];

// Inline helpers: the game evaluates their arguments before the pointer
// they act on. The names are ours.
inline void* GetSubst(ccAnm* anm, char* name)
{
    return anm->GetSubstAdrsF(name, 0);
}

inline void SetBgColor(ccSystem* sys, unsigned int color)
{
    sys->bgColor = color;
    *(unsigned long*)&sys->db.clear0.rgbaq = *(unsigned long*)&sys->db.clear1.rgbaq =
        (unsigned long)(sys->bgColor | 0x80000000) | ((unsigned long)0x3F800000 << 32);
}

// The game loads the light before cc3d; an inline with its own copy of the
// light gives that order. The name is ours.
inline void RemoveLight(ccLight* l)
{
    ccLight* p = l;
    cc3d->lightGrp.DelGrp(p);
}

STATIC_MODEL_INFO EA_MODELTABLE02[4] = {
    { 1, "MDL_se1_2fl1_1", 0, 0, 100000.0f },
    { 2, "MDL_se1_2ob1_1", 0, 0, 100000.0f },
    { 3, "MDL_se1_2mou1", 0, 0, 100000.0f },
    { 3, "MDL_se1_2ob2_1", 0, 0, 100000.0f },
};

STATIC_OBJ_INFO EA_OBJTABLE02[1] = {
    { 2, "MDL_", 0, 0, 0, 100000.0f },
};

LIGHT_INFO eventarea02Light[1] = {
    { 0, "LGT_se1_2lig1" },
};

STATIC_MODEL_INFO EA_MODELTABLE0202[7] = {
    { 1, "MDL_se1_2fl1_2", 0, 0, 100000.0f },
    { 2, "MDL_se1_2ob1_2", 0, 0, 100000.0f },
    { 2, "MDL_se1_2ob1_3", 0, 0, 100000.0f },
    { 2, "MDL_se1_2do2_1", 0, 0, 100000.0f },
    { 2, "MDL_se1_2do2_2", 0, 0, 100000.0f },
    { 2, "MDL_se1_2ob1_4", 1, "DMY_marker04_2", 100000.0f },
    { 2, "MDL_se1_2ob1_5", 1, "DMY_marker04_2", 100000.0f },
};

STATIC_OBJ_INFO EA_OBJTABLE0202[1] = {
    { 2, 0, "ANM_se1_2la1a", 0, 0, 100000.0f },
};

LIGHT_INFO eventarea0202Light[5] = {
    { 0, "LGT_se1_2lig2" },
    { 1, "LGT_omni01" },
    { 1, "LGT_omni02" },
    { 1, "LGT_omni03" },
    { 1, "LGT_omni13" },
};

MOVETEX EA_moveTex02[2] = {
    { 0.0f, 0.0f, 0.0f, 0.01f, "MAT_se1_2cl1" },
    { 0.0f, 0.0f, 0.0f, 0.01f, "MAT_se1_2wa1" },
};

EVENTAREA02::EVENTAREA02()
{
    int i;
    int r;
    int g;
    int b;
    float pos[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    float rot[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    unsigned int fogcolor;
    ccDummyPosRotChunk* dmy;

    ccs = ccStream::GetCCSAdrs("se1_2");
    r = 0x1E;
    g = 0x1E;
    b = 0x1E;
    fogcolor = r | (g << 8) | (b << 16);
    cc3d->SetFog(1500.0f, 12000.0f, 0.0f, 70.0f, fogcolor);
    SetBgColor(ccSys, fogcolor);
    for (i = 0; i < 50; i++) {
        modelArray[i] = 0;
    }
    for (i = 0; i < 25; i++) {
        anmArray[i] = 0;
    }
    for (i = 0; i < 5; i++) {
        bg[i] = 0;
    }
    lightNum = 0;
    lgtAnm = 0;
    revAnm = 0;
    ChangeBlock(0);
    dmy = (ccDummyPosRotChunk*)ccs->GetChunkAdrsF("DMY_marker01", 0);
    dmy->pos[3] = dmy->rot[2];
    worldman->SetStartPos(dmy->pos);
    effccs = ccStream::GetCCSAdrs("town_z");
    LensFlare[0] = new ccEff((ccEffChunk*)effccs->GetChunkAdrsF("EFF_sflenz_2", 0), 1);
    LensFlare[1] = new ccEff((ccEffChunk*)effccs->GetChunkAdrsF("EFF_sflenz_3", 0), 1);
    LensFlare[2] = new ccEff((ccEffChunk*)effccs->GetChunkAdrsF("EFF_sflenz_4", 0), 1);
    LensFlare[3] = new ccEff((ccEffChunk*)effccs->GetChunkAdrsF("EFF_sflenz_5", 0), 1);
    LensFlare[4] = new ccEff((ccEffChunk*)effccs->GetChunkAdrsF("EFF_sflenz_6", 0), 1);
    LensFlare[5] = new ccEff((ccEffChunk*)effccs->GetChunkAdrsF("EFF_sflenz_1", 0), 1);
    for (i = 0; i < 6; i++) {
        LensFlare[i]->SetRenderState((CC_RENDER_STATE_TYPE)0, 0);
        LensFlare[i]->prim = LensFlare[i]->prim & ~0x20U;
    }
}

EVENTAREA02::~EVENTAREA02()
{
    int i;

    delete revAnm;
    for (i = 0; i < 6; i++) {
        delete LensFlare[i];
    }
}

#ifdef NON_MATCHING
// Matches except for the float-argument load order of block 0's SetFog
// (90.0f is loaded before 7800.0f; the stale "contains a call" bytes).
void EVENTAREA02::ChangeBlock(int block)
{
    int i;
    ccDistantLight* dist;
    ccOmniLight* omni;
    float amb[4];

    blk = block;
    for (i = 0; i < 50; i++) {
        delete modelArray[i];
        modelArray[i] = 0;
    }
    for (i = 0; i < 25; i++) {
        delete anmArray[i];
        anmArray[i] = 0;
    }
    for (i = 0; i < 5; i++) {
        delete bg[i];
        bg[i] = 0;
    }
    if (lightNum) {
        for (i = lightNum - 1; i > 0; i--) {
            RemoveLight(lightList[i]);
        }
    }
    delete lgtAnm;
    lgtAnm = 0;
    delete revAnm;
    revAnm = 0;
    if (block == 0) {
        cc3d->SetFog(250.0f, 7800.0f, 0.0f, 90.0f, 0x323232);
        modelNum = 4;
        anmNum = 0;
        for (i = 0; i < modelNum; i++) {
            modelArray[i] = new STATICMODEL(ccs, &EA_MODELTABLE02[i]);
        }
        for (i = 0; i < anmNum; i++) {
            anmArray[i] = new STATICOBJECT(ccs, &EA_OBJTABLE02[i]);
        }
        bg[3] = new ccClump((ccClumpChunk*)ccs->GetChunkAdrsF("CMP_se1_2bg1_1", 0));
        bg[3]->SetFogSw(0);
        bg[2] = new ccClump((ccClumpChunk*)ccs->GetChunkAdrsF("CMP_se1_2wa1_1", 0));
        bg[2]->SetFogSw(0);
        bg[1] = new ccClump((ccClumpChunk*)ccs->GetChunkAdrsF("CMP_se1_2cl1_1", 0));
        bg[1]->SetFogSw(0);
        bg[0] = new ccClump((ccClumpChunk*)ccs->GetChunkAdrsF("CMP_se1_2cl2_1", 0));
        bg[0]->SetFogSw(0);
        lgtAnm = new ccAnm;
        lgtAnm->SetLightEnv((ccAnmOption)1);
        lgtAnm->SetAnm((ccAnmChunk*)ccs->GetChunkAdrsF("ANM_se1_2bac1a", 0), 0);
        GetSubst(lgtAnm, eventarea02Light[0].lightName);
        lgtAnm->AnimateForward();
        lightNum = 0;
        lgtAnm->GetAmbient(amb);
        cc3d->SetAmbient(amb);
        for (i = 0; i < sizeof(eventarea02Light) / sizeof(LIGHT_INFO); i++) {
            switch (eventarea02Light[i].type) {
            case 0:
                dist = (ccDistantLight*)GetSubst(lgtAnm, eventarea02Light[i].lightName);
                cc3d->lightGrp.AddGrp(dist);
                worldman->SetLightDirection(dist);
                lightList[lightNum] = dist;
                lightNum++;
                break;
            case 1:
                omni = (ccOmniLight*)GetSubst(lgtAnm, eventarea02Light[i].lightName);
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
        ccDummyPosRotChunk* dmy = (ccDummyPosRotChunk*)ccs->GetChunkAdrsF("DMY_marker02", 0);
        dmy->pos[3] = dmy->rot[2];
        worldman->SetStartPos(dmy->pos);
    } else {
        cc3d->SetFog(10000.0f, 15000.0f, 0.0f, 90.0f, 0x323232);
        modelNum = 7;
        anmNum = 1;
        for (i = 0; i < modelNum; i++) {
            modelArray[i] = new STATICMODEL(ccs, &EA_MODELTABLE0202[i]);
        }
        for (i = 0; i < anmNum; i++) {
            anmArray[i] = new STATICOBJECT(ccs, &EA_OBJTABLE0202[i]);
        }
        bg[0] = new ccClump((ccClumpChunk*)ccs->GetChunkAdrsF("CMP_se1_2bg1_2", 0));
        bg[0]->SetFogSw(0);
        lgtAnm = new ccAnm;
        lgtAnm->SetLightEnv((ccAnmOption)1);
        lgtAnm->SetAnm((ccAnmChunk*)ccs->GetChunkAdrsF("ANM_se1_2bac2a", 0), 0);
        GetSubst(lgtAnm, eventarea0202Light[0].lightName);
        lgtAnm->AnimateForward();
        lightNum = 0;
        lgtAnm->GetAmbient(amb);
        cc3d->SetAmbient(amb);
        for (i = 0; i < sizeof(eventarea0202Light) / sizeof(LIGHT_INFO); i++) {
            switch (eventarea0202Light[i].type) {
            case 0:
                dist = (ccDistantLight*)GetSubst(lgtAnm, eventarea0202Light[i].lightName);
                cc3d->lightGrp.AddGrp(dist);
                worldman->SetLightDirection(dist);
                lightList[lightNum] = dist;
                lightNum++;
                break;
            case 1:
                omni = (ccOmniLight*)GetSubst(lgtAnm, eventarea0202Light[i].lightName);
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
        ccDummyPosRotChunk* dmy = (ccDummyPosRotChunk*)ccs->GetChunkAdrsF("DMY_marker01_2", 0);
        dmy->pos[3] = dmy->rot[2];
        worldman->SetStartPos(dmy->pos);
        revAnm = new ccAnm;
        revAnm->SetAnm((ccAnmChunk*)ccs->GetChunkAdrsF("ANM_se1_2la1a", 0), 0);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/source/area02/ChangeBlock__11EVENTAREA02Fi.s")
#endif

void EVENTAREA02::DrawLensFlare()
{
    int i;
    float cpos[4];
    float crot[4];
    float lpos[4];
    ccDummyPosChunk* dmy;
    float m[4][4];
    float viewPos[4];
    float targetPos[4];
    float dist[6] = { 0.2f, 0.3f, 0.5f, 0.55f, 0.75f, 0.8f };

    dmy = (ccDummyPosChunk*)ccs->GetChunkAdrsF("DMY_se1_2lig1point", 0);
    for (i = 0; i < 6; i++) {
        sceVu0CopyVector(lpos, dmy->pos);
        cameraGetPos(cpos, camID);
        if (checkCameraType() == 1) {
            cameraGetRot2(crot, 1);
        } else {
            cameraGetRot(crot, 1);
        }
        cameraGetView(viewPos, camID);
        viewPos[0] = 0.0f;
        viewPos[1] = -2500.0f;
        viewPos[2] = 0.0f;
        sceVu0UnitMatrix(m);
        sceVu0RotMatrix(m, m, crot);
        sceVu0ApplyMatrix(viewPos, m, viewPos);
        sceVu0AddVector(viewPos, viewPos, cpos);
        viewPos[2] += 500.0f;
        sceVu0SubVector(targetPos, lpos, viewPos);
        targetPos[0] *= -0.2f;
        targetPos[1] *= -0.2f;
        targetPos[2] = 0.0f;
        sceVu0AddVector(targetPos, targetPos, viewPos);
        targetPos[2] = -200.0f;
        sceVu0SubVector(cpos, targetPos, lpos);
        sceVu0ScaleVector(cpos, cpos, dist[i]);
        sceVu0AddVector(cpos, cpos, lpos);
        LensFlare[i]->Draw(cpos, 0);
    }
}

void EVENTAREA02::DrawBG()
{
    int i;
    float pos[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    float rot[4] = { 0.0f, 0.0f, 0.0f, 1.0f };

    pos[0] = 0.0f;
    pos[1] = 0.0f;
    pos[2] = 0.0f;
    switch (blk) {
    case 0:
        for (i = 0; i < sizeof(EA_moveTex02) / sizeof(MOVETEX); i++) {
            MoveTexture(&EA_moveTex02[i], ccs);
        }
        ccLayer::active = worldman->bgLayer[3];
        bg[3]->SetMatrix_PosRotZYX(pos, rot);
        bg[3]->Draw();
        ccLayer::active = worldman->bgLayer[2];
        bg[2]->SetMatrix_PosRotZYX(pos, rot);
        bg[2]->Draw();
        worldman->SetActiveLayer(3);
        bg[1]->SetMatrix_PosRotZYX(pos, rot);
        bg[1]->Draw();
        bg[0]->SetMatrix_PosRotZYX(pos, rot);
        bg[0]->Draw();
        break;
    case 1:
        ccLayer::active = worldman->bgLayer[0];
        bg[0]->SetMatrix_PosRotZYX(pos, rot);
        bg[0]->Draw();
        break;
    }
}

void EVENTAREA02::DrawObj()
{
    int i;

    objTexGrp->LockBlt();
    for (i = 0; i < modelNum; i++) {
        if (modelArray[i]->type == 2) {
            modelArray[i]->Draw();
        }
    }
    for (i = 0; i < anmNum; i++) {
        if (anmArray[i]->type == 2) {
            anmArray[i]->Draw();
        }
    }
    objTexGrp->UnlockBlt();
    objTexGrp->MakePacketLoadData(ccLayer::active);
}

void EVENTAREA02::DrawObj2()
{
    int i;

    objTexGrp2->LockBlt();
    for (i = 0; i < modelNum; i++) {
        if (modelArray[i]->type == 3) {
            if (i == 2) {
                modelArray[i]->DrawWithOutFog();
            } else {
                modelArray[i]->Draw();
            }
        }
    }
    objTexGrp2->UnlockBlt();
    objTexGrp2->MakePacketLoadData(ccLayer::active);
}

void EVENTAREA02::DrawFloor()
{
    int i;

    floorTexGrp->LockBlt();
    for (i = 0; i < modelNum; i++) {
        if (modelArray[i]->type == 1) {
            modelArray[i]->Draw();
        }
    }
    floorTexGrp->UnlockBlt();
    floorTexGrp->MakePacketLoadData(ccLayer::active);
}

void EVENTAREA02::Draw()
{
    int i;

    DrawBG();
    worldman->SetActiveLayer(2);
    DrawObj2();
    worldman->SetActiveLayer(2);
    DrawObj();
    float rot[4] = { 0.0f, 3.14f, -3.14f, 0.0f };
    float pos[4] = { 0.0f, 5400.0f, 0.0f, 0.0f };
    if (revAnm) {
        revAnm->AnimateForward();
        revAnm->SetMatrix_PosRotZYX(pos, rot);
        revAnm->Draw();
    }
    worldman->SetActiveLayer(1);
    DrawFloor();
    worldman->SetActiveLayer(1);
    for (i = 0; i < modelNum; i++) {
        if (modelArray[i]->type == 0) {
            modelArray[i]->Draw();
        }
    }
    worldman->SetActiveLayer(3);
    if (blk == 1 && !eventMng->puppetShow) {
        DrawLensFlare();
    }
}
