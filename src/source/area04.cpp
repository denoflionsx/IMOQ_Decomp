// D:\usr\RpgUS\prog\source\area04.cpp
// Event area 4: an outdoor area with drifting clouds, a lens flare, an animated
// object and a scrolling cloud texture.

#include "eetypes.h"
#include "source/area.h"
#include "source/mother.h"
#include "source/snow.h"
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

class EVENTAREA04 : public EVENTAREA {  // size 0x260
public:
    /* 0x1C4 */ int dirc;
    /* 0x1D0 */ sceVu0FVECTOR pos;
    /* 0x1E0 */ int anmFlag;
    /* 0x1E4 */ int cloudFlag;
    /* 0x1E8 */ int blk;
    /* 0x1EC */ LENSFLARE* lensflare;
    /* 0x1F0 */ CLOUD* cloud[25];
    /* 0x254 */ ccStream* effccs;

    EVENTAREA04();
    ~EVENTAREA04();
    void DrawBG();
    void DrawObj();
    void DrawObj2();
    void DrawFloor();
    void Draw();
};
typedef char check_size_EVENTAREA04[sizeof(EVENTAREA04) == 0x260 ? 1 : -1];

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

inline void* GetChunk(ccStream* s, char* name)
{
    return s->GetChunkAdrsF(name, 0);
}

inline void SetBgColor(ccSystem* sys, unsigned int color)
{
    sys->bgColor = color;
    *(unsigned long*)&sys->db.clear0.rgbaq = *(unsigned long*)&sys->db.clear1.rgbaq =
        (unsigned long)(sys->bgColor | 0x80000000) | ((unsigned long)0x3F800000 << 32);
}

// Not in the debug info.
static STATIC_MODEL_INFO EA_MODELTABLE04[11] = {
    { 0, "MDL_se2_6f01", 0, 0, 100000.0f },
    { 0, "MDL_se2_6f01b", 0, 0, 100000.0f },
    { 0, "MDL_se2_6f04", 0, 0, 100000.0f },
    { 0, "MDL_se2_6f05", 0, 0, 100000.0f },
    { 0, "MDL_se2_6f06", 0, 0, 100000.0f },
    { 0, "MDL_se2_6f07", 0, 0, 100000.0f },
    { 0, "MDL_se2_6f09", 0, 0, 100000.0f },
    { 0, "MDL_se2_6o01", 0, 0, 100000.0f },
    { 0, "MDL_se2_6o02", 0, 0, 100000.0f },
    { 0, "MDL_se2_6o03", 0, 0, 100000.0f },
    { 0, "MDL_se2_6o04", 0, 0, 100000.0f },
};

STATIC_OBJ_INFO EA_OBJTABLE04[1] = {
    { 0, 0, "ANM_se2_6f02", 0, 0, 100000.0f },
};

// Not in the debug info.
static char* EA_BGNAME04[6] = {
    "CMP_se2_6bg2", "CMP_se2_6bg1", "CMP_se2_6cl3", "CMP_se2_6cl2", "CMP_se2_6cl1", "CMP_se2_6su1",
};

MOVETEX EA_moveTex04[1] = {
    { 0.0f, 0.0f, 0.0f, 0.005f, "MAT_se1_7clo1" },
};

LIGHT_INFO eventarea04Light[1] = {
    { 0, "LGT_se2_6lig1" },
};

EVENTAREA04::EVENTAREA04()
{
    int i;
    float amb[4];
    ccDistantLight* dist;
    ccOmniLight* omni;
    float rot[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    ccDummyPosRotChunk* dmy;
    int r;
    int g;
    int b;

    anmFlag = 0;
    cloudFlag = 0;
    ccs = ccStream::GetCCSAdrs("se2_6");
    effccs = ccStream::GetCCSAdrs("town_z");
    for (i = 0; i < 25; i++) {
        cloud[i] = 0;
    }
    for (i = 0; i < 50; i++) {
        modelArray[i] = 0;
    }
    for (i = 0; i < 25; i++) {
        anmArray[i] = 0;
    }
    for (i = 0; i < 5; i++) {
        bg[i] = 0;
    }
    lgtAnm = 0;
    pos[0] = 0.0f;
    pos[1] = 0.0f;
    pos[2] = 0.0f;
    dirc = 0;
    lightNum = 0;
    r = 0xBD;
    g = 0xB9;
    b = 0xC8;
    unsigned int fogcolor = r | (g << 8) | (b << 16);
    cc3d->SetFog(9000.0f, 14000.0f, 0.0f, 70.0f, fogcolor);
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
    modelNum = 11;
    anmNum = 1;
    for (i = 0; i < modelNum; i++) {
        modelArray[i] = new STATICMODEL(ccs, &EA_MODELTABLE04[i]);
    }
    for (i = 0; i < anmNum; i++) {
        anmArray[i] = new STATICOBJECT(ccs, &EA_OBJTABLE04[i]);
    }
    for (i = 0; i < sizeof(EA_BGNAME04) / sizeof(char*); i++) {
        bg[i] = new ccClump((ccClumpChunk*)GetChunk(ccs, EA_BGNAME04[i]));
        bg[i]->SetFogSw(0);
    }
    bg[2]->SetFogSw(1);
    bg[3]->SetFogSw(1);
    bg[4]->SetFogSw(1);
    lgtAnm = new ccAnm;
    lgtAnm->SetLightEnv((ccAnmOption)1);
    lgtAnm->SetAnm((ccAnmChunk*)ccs->GetChunkAdrsF("ANM_se2_6a", 0), 0);
    GetSubst(lgtAnm, eventarea04Light[0].lightName);
    lgtAnm->AnimateForward();
    lightNum = 0;
    lgtAnm->GetAmbient(amb);
    cc3d->SetAmbient(amb);
    for (i = 0; i < sizeof(eventarea04Light) / sizeof(LIGHT_INFO); i++) {
        switch (eventarea04Light[i].type) {
        case 0:
            dist = (ccDistantLight*)GetSubst(lgtAnm, eventarea04Light[i].lightName);
            cc3d->lightGrp.AddGrp(dist);
            worldman->SetLightDirection(dist);
            lightList[lightNum] = dist;
            lightNum++;
            break;
        case 1:
            omni = (ccOmniLight*)GetSubst(lgtAnm, eventarea04Light[i].lightName);
            cc3d->lightGrp.AddGrp(omni);
            lightList[lightNum] = omni;
            lightNum++;
            break;
        }
    }
    if (game->areaPrev == 2) {
        dmy = (ccDummyPosRotChunk*)ccs->GetChunkAdrsF("DMY_dummy2", 0);
        dmy->pos[0] = -8000.0f;
        dmy->pos[1] = 5800.0f;
        dmy->pos[2] = 920.0f;
        dmy->pos[3] = 0.0f;
    } else {
        dmy = (ccDummyPosRotChunk*)ccs->GetChunkAdrsF("DMY_dummy1", 0);
        dmy->pos[0] = 4600.0f;
        dmy->pos[1] = -4700.0f;
        dmy->pos[2] = 910.0f;
        dmy->pos[3] = 3.1415927f;
    }
    worldman->SetStartPos(dmy->pos);
    for (i = 0; i < 25; i++) {
        cloud[i] = new CLOUD;
    }
    lensflare = new LENSFLARE(effccs);
}

EVENTAREA04::~EVENTAREA04()
{
    int i;

    delete lensflare;
    for (i = 0; i < 25; i++) {
        delete cloud[i];
    }
}

void EVENTAREA04::DrawBG()
{
    int i;
    float rot[4] = { 0.0f, 0.0f, 0.0f, 1.0f };

    for (i = 0; i < sizeof(EA_moveTex04) / sizeof(MOVETEX); i++) {
        MoveTexture(&EA_moveTex04[i], ccs);
    }
    for (i = 0; i < 6; i++) {
        ccLayer::active = worldman->bgLayer[i];
        bg[i]->SetMatrix_PosRotZYX(pos, rot);
        bg[i]->Draw();
    }
}

void EVENTAREA04::DrawObj()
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

void EVENTAREA04::DrawObj2()
{
    int i;

    objTexGrp2->LockBlt();
    for (i = 0; i < modelNum; i++) {
        if (modelArray[i]->type == 3) {
            modelArray[i]->Draw();
        }
    }
    for (i = 0; i < anmNum; i++) {
        if (anmArray[i]->type == 3) {
            anmArray[i]->Draw();
        }
    }
    objTexGrp2->UnlockBlt();
    objTexGrp2->MakePacketLoadData(ccLayer::active);
}

void EVENTAREA04::DrawFloor()
{
    int i;

    floorTexGrp->LockBlt();
    for (i = 0; i < modelNum; i++) {
        if (modelArray[i]->type == 1) {
            modelArray[i]->Draw();
        }
    }
    for (i = 0; i < anmNum; i++) {
        if (anmArray[i]->type == 1) {
            anmArray[i]->Draw();
        }
    }
    floorTexGrp->UnlockBlt();
    floorTexGrp->MakePacketLoadData(ccLayer::active);
}

void EVENTAREA04::Draw()
{
    int i;

    if (!cloudFlag) {
        cloudFlag = 1;
        for (i = 0; i < 25; i++) {
            cloud[i]->Init(effccs, 0);
        }
    }
    DrawBG();
    worldman->SetActiveLayer(1);
    for (i = 0; i < modelNum; i++) {
        if (modelArray[i]->type == 0) {
            modelArray[i]->Draw();
        }
    }
    for (i = 0; i < anmNum; i++) {
        if (anmArray[i]->type == 0) {
            anmArray[i]->Draw();
        }
    }
    worldman->SetActiveLayer(3);
    lensflare->Draw(ccs, "DMY_dummy5", 0);
    for (i = 0; i < 25; i++) {
        cloud[i]->Move();
        cloud[i]->Draw();
    }
}
