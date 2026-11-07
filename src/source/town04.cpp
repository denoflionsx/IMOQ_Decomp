#include "include_asm.h"
#include "libvu0.h"
#include "math.h"
#include "source/camera.h"
#include "source/ccSaveData.h"
#include "source/dungeon.h"
#include "source/player.h"
#include "source/roottown.h"
#include "source/snow.h"
#include "source/sobj.h"
#include "source/world_man.h"
#include "system/font.h"
#include "system/libcc3d.h"
#include "system/libcc3d_blt.h"
#include "system/libcc3d_clump.h"
#include "system/libcc3d_eff.h"
#include "system/libccs.h"
#include "system/libccs2.h"
#include "system/sprite.h"
#include "system/syshelper.h"
#include "system/syslayer.h"
#include "system/syslayer_ctor.h"
#include "system/sysview.h"
#include "system/system.h"

class ROOTTOWN04 : public ROOTTOWN {
public:
    /* 0x1B0 */ LENSFLARE* lensflare;
    /* 0x1B4 */ ccStream* effccs;
    /* 0x1B8 */ CLOUD* cloud[25];
    /* 0x21C */ ccClump* bg2[5];

    ROOTTOWN04();
    ~ROOTTOWN04();
    void Draw();
    void DrawBG();
    void DrawObj();
    void DrawObj2();
    void DrawFloor();
    void DrawMap();
}; /* size 0x230 */
typedef char check_size_ROOTTOWN04[sizeof(ROOTTOWN04) == 0x230 ? 1 : -1];

extern ccLayer* fontLayer;

class LIGHT_INFO {
public:
    /* 0x00 */ int type;
    /* 0x04 */ char* lightName;
}; /* size 0x8 */
typedef char check_size_LIGHT_INFO[sizeof(LIGHT_INFO) == 0x8 ? 1 : -1];

class ICONPOS {
public:
    /* 0x00 */ int x;
    /* 0x04 */ int y;
    /* 0x08 */ int u;
    /* 0x0C */ int v;
    /* 0x10 */ int tmpx;
    /* 0x14 */ int tmpy;
    /* 0x18 */ int tmpx2;
    /* 0x1C */ int tmpy2;
    /* 0x20 */ int alpha;
}; /* size 0x24 */
typedef char check_size_ICONPOS[sizeof(ICONPOS) == 0x24 ? 1 : -1];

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

inline void* GetSubst(ccAnm* anm, char* name)
{
    return anm->GetSubstAdrsF(name, 0);
}

inline void SetBgColor(ccSystem* sys, unsigned int color)
{
    sys->bgColor = color;
    *(unsigned long*)&sys->db.clear0.rgbaq = *(unsigned long*)&sys->db.clear1.rgbaq = (unsigned long)(sys->bgColor | 0x80000000) | ((unsigned long)0x3F800000 << 32);
}

inline void SetFrameOf(ccLayer* l, float x, float y, float w, float h, float cx, float cy, float sx, float sy)
{
    l->view->SetFrame(x, y, w, h, cx, cy, sx, sy);
}

inline void SetScale(ccSprite* s, float w, float h)
{
    s->sx = w;
    s->sy = h;
}

inline void SetTexSize(ccSprite* s, int u, int v)
{
    s->su = u;
    s->sv = v;
}

inline void SetRot(ccSprite* s, float r)
{
    s->rot = r;
}

inline void SetPosI(ccSprite* s, int x, int y)
{
    s->dx = x;
    s->dy = y;
}

// VU0 conversion to signed 12-bit fixed point.
inline long Ftoi12(float f)
{
    long fixed_point;

    __asm__ volatile("qmtc2.ni %1, $vf1; vftoi12.x $vf1, $vf1; qmfc2.ni %0, $vf1" : "=r"(fixed_point) : "r"(f));
    return static_cast<int>(fixed_point);
}

#ifdef NON_MATCHING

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
    SetFrameOf(worldman->mapLayer, 340.0f, 36.0f, 160.0f, 160.0f, 80.0f, 80.0f, 1.0f, 1.0f);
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
    fogcolor = r | (g << 8) | (b << 16);
    cc3d->SetFog(1500.0f, 10000.0f, 0.0f, 30.0f, fogcolor);
    SetBgColor(ccSys, fogcolor);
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
    bg2[0] = new ccClump((ccClumpChunk*)ccs->GetChunkAdrsF("CMP_sr4bac1", 0));
    bg2[1] = new ccClump((ccClumpChunk*)ccs->GetChunkAdrsF("CMP_sr4clo1_1", 0));
    bg2[2] = new ccClump((ccClumpChunk*)ccs->GetChunkAdrsF("CMP_sr4clo1_2", 0));
    bg2[3] = new ccClump((ccClumpChunk*)ccs->GetChunkAdrsF("CMP_sr4clo2", 0));
    bg2[4] = new ccClump((ccClumpChunk*)ccs->GetChunkAdrsF("CMP_sr4sun1", 0));
    bg2[0]->SetFogSw(0);
    bg2[1]->SetFogSw(0);
    bg2[2]->SetFogSw(0);
    bg2[3]->SetFogSw(0);
    bg2[4]->SetFogSw(0);
    if (saveData->crisis) {
        cbg[0] = new ccClump((ccClumpChunk*)ccs->GetChunkAdrsF("CMP_sr4dat1_1", 0));
        cbg[1] = new ccClump((ccClumpChunk*)ccs->GetChunkAdrsF("CMP_sr4dat1_2", 0));
        cbg[2] = new ccClump((ccClumpChunk*)ccs->GetChunkAdrsF("CMP_sr4dat1_3", 0));
        cbg[0]->SetFogSw(0);
        cbg[1]->SetFogSw(0);
        cbg[2]->SetFogSw(0);
        map[0] = new ccMask(0x80, 0x20);
        map[0]->layer = worldman->mapLayer;
        map[0]->SetTex("town04d", "TEX_sr4map1", 1);
        map[1] = new ccMask(0x80, 0x20);
        map[1]->layer = fontLayer;
        map[1]->SetTex("town04d", "TEX_sr4map1", 1);
    }
    else {
        map[0] = new ccMask(0x80, 0x20);
        map[0]->layer = worldman->mapLayer;
        map[0]->SetTex("town04", "TEX_sr4map1", 1);
        map[1] = new ccMask(0x80, 0x20);
        map[1]->layer = fontLayer;
        map[1]->SetTex("town04", "TEX_sr4map1", 1);
    }
    map[2] = new ccMask(6, 6);
    map[2]->layer = worldman->mapLayer;
    map[2]->SetTex("xallow0", "TEX_xallow0", 1);
    lgtAnm = new ccAnm;
    lgtAnm->SetLightEnv((ccAnmOption)1);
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
#else
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/town04", lit975_5D5530);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/town04", lit976_5D5540);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/town04", __ct__10ROOTTOWN04Fv);
#endif

ROOTTOWN04::~ROOTTOWN04()
{
    int i;

    delete bg2[0];
    delete bg2[1];
    delete bg2[2];
    delete bg2[3];
    delete bg2[4];
    delete lensflare;
    for (i = 0; i < 25; i++) {
        delete cloud[i];
    }
}

#ifdef NON_MATCHING
void ROOTTOWN04::DrawBG()
{
    static float v[2];
    ccMaterial* mat;
    ccDummyPosChunk* dmy;
    sceVu0FVECTOR pos = { 0.0f, 0.0f, 0.0f, 1.0f };
    sceVu0FVECTOR rot = { 0.0f, 0.0f, 0.0f, 1.0f };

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
    worldman->SetActiveLayer(3);
    bg2[1]->SetMatrix_PosRotZYX(pos, rot);
    bg2[1]->Draw();
    bg2[2]->SetMatrix_PosRotZYX(pos, rot);
    bg2[2]->Draw();
    bg2[3]->SetMatrix_PosRotZYX(pos, rot);
    bg2[3]->Draw();
}
#else
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/town04", lit1267_5D5550);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/town04", lit1268_5D5560);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/town04", DrawBG__10ROOTTOWN04Fv);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/town04", lit1340_6A7820);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/town04", lit1341_6A7838);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/town04", lit1342_6A7848);
#endif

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

#ifdef NON_MATCHING
// TODO: finish adapting DrawMap from town05.
void ROOTTOWN04::DrawMap()
{
    static signed char init;
    static float r;
    int bx1;
    int bx2;
    int by1;
    int by2;
    int px;
    int py;
    int alpha2;
    sceVu0FVECTOR direc;
    sceVu0FVECTOR pos;
    int i;
    int addy;
    int cy;
    float x;
    float y;
    int alpha;
    int coveralpha;

    addy = 0;
    cy = (maph - 160) / 2;
    if (!init) {
        r = 0.0f;
        init = 1;
    }
    if (worldman->townMapMode == 1) {
        return;
    }
    ccRotate(r, 0.31415927f);
    alpha = (int)(64.0f * cosf(r)) + 80;
    if (alpha > 128) {
        alpha = 128;
    }
    if (cy < 0) {
        cy = 0;
    }
    map[0]->transp = worldman->GetMapAlpha();
    map[1]->transp = worldman->GetMapAlpha();
    map[2]->transp = worldman->GetMapAlpha();
    sceVu0CopyVector(direc, plw.pw->dirc);
    sceVu0CopyVector(pos, plw.pw->pos);
    x = pos[0] / 100.0f;
    x *= stepw;
    y = -1.0f * pos[1];
    y /= 100.0f;
    y *= steph;
    y += 16.0f;
    if (cy) {
        addy = (int)y;
        if (addy > cy) {
            addy = cy;
            y -= cy;
        }
        else if (addy < -cy) {
            addy = -cy;
            y += cy;
        }
        else {
            y = 0.0f;
        }
    }
    SetScale(map[0], 140.0f, 160.0f);
    SetTexSize(map[0], 140, 160);
    map[0]->SetTexPos(0, cy + addy, 1);
    map[0]->SetPos(0.0f, 0.0f);
    map[0]->SetCenter(0.0f, 0.0f);
    map[0]->SetAlpha(128);
    map[0]->MakePacket(0, 1);
    map[2]->SetTexPos(0, 0, 1);
    SetScale(map[2], 16.0f, 16.0f);
    SetTexSize(map[2], 16, 16);
    map[2]->SetPos(70.0f + x, 80.0f + y - 14.0f);
    map[2]->rot = direc[2];
    map[2]->SetCenter(-8.0f, -10.0f);
    map[2]->SetAlpha(alpha);
    map[2]->MakePacketS(0, 1);
    px = (int)(70.0f + (340.0f + x));
    py = (int)(116.0f + y - 14.0f);
    map[1]->SetCenter(0.0f, 0.0f);
    for (i = 0; i < sizeof(RT04ICONPOS) / sizeof(ICONPOS); i++) {
        if (cy + addy < RT04ICONPOS[i].y) {
            map[1]->SetTexPos(0xA4, 0, 1);
            SetTexSize(map[1], 54, 59);
            map[0]->SetCenter(-27.0f, -29.0f);
            SetScale(map[1], 54.0f, 59.0f);
            if (RT04ICONPOS[i].x > mapw / 2) {
                map[1]->SetPos(340.0f + RT04ICONPOS[i].x, 36.0f + RT04ICONPOS[i].y - cy - addy - 59.0f);
                RT04ICONPOS[i].tmpx = (int)(340.0f + RT04ICONPOS[i].x);
                RT04ICONPOS[i].tmpy = (int)(36.0f + RT04ICONPOS[i].y - cy - addy - 59.0f);
            }
            else {
                map[1]->SetPos(6.0f + (340.0f + RT04ICONPOS[i].x) - 54.0f, 36.0f + RT04ICONPOS[i].y - cy - addy - 59.0f);
                RT04ICONPOS[i].tmpx = (int)(6.0f + (340.0f + RT04ICONPOS[i].x) - 54.0f);
                RT04ICONPOS[i].tmpy = (int)(36.0f + RT04ICONPOS[i].y - cy - addy);
                map[1]->ctrl |= 0x20;
            }
            bx1 = RT04ICONPOS[i].tmpx;
            by1 = RT04ICONPOS[i].tmpy + 10;
            bx2 = bx1 + 46;
            by2 = by1 + 35;
            if (bx1 + 8 <= px && bx2 >= px && by1 <= py && by2 >= py) {
                alpha2 = 64;
            }
            else {
                alpha2 = 128;
            }
            if (alpha2 == 128) {
                map[1]->SetAlpha(RT04ICONPOS[i].alpha);
            }
            else {
                map[1]->SetAlpha(alpha2);
            }
            map[1]->MakePacket(0, 1);
            map[1]->ctrl &= ~0x20;
            map[1]->SetTexPos(RT04ICONPOS[i].u, RT04ICONPOS[i].v, 1);
            SetScale(map[1], 25.0f, 24.0f);
            SetTexSize(map[1], 25, 24);
            if (RT04ICONPOS[i].x > mapw / 2) {
                map[1]->SetPos(15.0f + (340.0f + RT04ICONPOS[i].x), 14.0f + (36.0f + RT04ICONPOS[i].y - cy - addy - 59.0f));
                RT04ICONPOS[i].tmpx2 = (int)(15.0f + (340.0f + RT04ICONPOS[i].x));
                RT04ICONPOS[i].tmpy2 = (int)(14.0f + (36.0f + RT04ICONPOS[i].y - cy - addy - 59.0f));
            }
            else {
                map[1]->SetPos(6.0f + (15.0f + (340.0f + RT04ICONPOS[i].x) - 54.0f), 14.0f + (36.0f + RT04ICONPOS[i].y - cy - addy - 59.0f));
                RT04ICONPOS[i].tmpx2 = (int)(6.0f + (15.0f + (340.0f + RT04ICONPOS[i].x) - 54.0f));
                RT04ICONPOS[i].tmpy2 = (int)(14.0f + (36.0f + RT04ICONPOS[i].y - cy - addy - 59.0f));
            }
            if (bx1 + 8 <= px && bx2 >= px && by1 <= py && by2 >= py) {
                alpha2 = 64;
            }
            else {
                alpha2 = 128;
            }
            if (alpha2 == 128) {
                map[1]->SetAlpha(RT04ICONPOS[i].alpha);
            }
            else {
                map[1]->SetAlpha(alpha2);
            }
            map[1]->MakePacket(0, 1);
            if (RT04ICONPOS[i].alpha != 128) {
                RT04ICONPOS[i].alpha += 4;
                if (RT04ICONPOS[i].alpha > 128) {
                    RT04ICONPOS[i].alpha = 128;
                }
            }
        }
        else {
            if (RT04ICONPOS[i].alpha != 0 && RT04ICONPOS[i].tmpx != -1) {
                map[1]->SetTexPos(0xA4, 0, 1);
                SetTexSize(map[1], 54, 59);
                SetScale(map[1], 54.0f, 59.0f);
                SetPosI(map[1], RT04ICONPOS[i].tmpx, RT04ICONPOS[i].tmpy);
                map[1]->SetAlpha(RT04ICONPOS[i].alpha);
                if (RT04ICONPOS[i].x > mapw / 2) {
                    map[1]->ctrl &= ~0x20;
                }
                else {
                    map[1]->ctrl |= 0x20;
                }
                map[1]->MakePacket(0, 1);
                map[1]->ctrl &= ~0x20;
                map[1]->SetTexPos(RT04ICONPOS[i].u, RT04ICONPOS[i].v, 1);
                SetScale(map[1], 25.0f, 24.0f);
                SetTexSize(map[1], 25, 24);
                SetPosI(map[1], RT04ICONPOS[i].tmpx2, RT04ICONPOS[i].tmpy2);
                map[1]->SetAlpha(RT04ICONPOS[i].alpha);
                map[1]->MakePacket(0, 1);
                RT04ICONPOS[i].alpha -= 4;
                if (RT04ICONPOS[i].alpha < 0) {
                    RT04ICONPOS[i].alpha = 0;
                }
            }
            else {
                RT04ICONPOS[i].alpha = 0;
            }
        }
    }
    coveralpha = 128;
    map[0]->SetTexPos(0x8C, 0, 1);
    SetScale(map[0], 24.0f, 140.0f);
    SetTexSize(map[0], 24, 140);
    map[0]->SetPos(71.0f, 12.0f);
    SetRot(map[0], -1.5707964f);
    map[0]->SetCenter(-12.0f, -70.0f);
    if (cy + addy <= 9) {
        coveralpha = ((cy + addy) << 7) / 10;
    }
    map[0]->SetAlpha(coveralpha);
    map[0]->MakePacketS(0, 1);
    map[0]->SetTexPos(0x8C, 0, 1);
    SetScale(map[0], 24.0f, 140.0f);
    SetTexSize(map[0], 24, 140);
    map[0]->SetPos(71.0f, 148.0f);
    SetRot(map[0], 1.5707964f);
    map[0]->SetCenter(-12.0f, -70.0f);
    coveralpha = 128;
    if (39 <= addy) {
        coveralpha = ((cy - addy) << 7) / 10;
    }
    map[0]->SetAlpha(coveralpha);
    map[0]->MakePacketS(0, 1);
    map[2]->SendPacketS();
    map[0]->SendPacketS();
    map[1]->SendPacketS();
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/town04", DrawMap__10ROOTTOWN04Fv);
#endif

#ifdef NON_MATCHING
void ROOTTOWN04::Draw()
{
    static signed char init;
    static float u;
    int i;
    sceVu0FVECTOR camPos;

    if (!init) {
        u = 0.0f;
        init = 1;
    }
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
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/town04", Draw__10ROOTTOWN04Fv);
#endif
