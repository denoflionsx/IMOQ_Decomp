#define CCCOORD_ROT_XYZ

#include "include_asm.h"
#include "eetypes.h"
#include "source/area.h"
#include "source/calc.h"
#include "source/mother.h"
#include "source/snow.h"
#include "source/sobj.h"
#include "source/world_man.h"
#include "system/libcc3d.h"
#include "system/libcc3d_blt.h"
#include "system/libcc3d_clump.h"
#include "system/libccs.h"
#include "system/libccs2.h"
#include "system/syshelper.h"
#include "system/syslayer.h"
#include "system/system.h"

class FLOATROCK {
public:
    /* 0x00 */ unsigned int x;
    /* 0x04 */ unsigned int y;
    /* 0x08 */ int cnt;
    /* 0x0C */ int life;
    /* 0x10 */ float dirc;
    /* 0x14 */ float rot;
    /* 0x18 */ float speed;
    /* 0x20 */ sceVu0FVECTOR pos;
    /* 0x30 */ ccClump* rock;
}; /* size 0x40 */
typedef char check_size_FLOATROCK[sizeof(FLOATROCK) == 0x40 ? 1 : -1];

class EVENTAREAB8 : public EVENTAREA {
public:
    /* 0x1C4 */ int discCnt;
    /* 0x1C8 */ int move;
    /* 0x1CC */ ccCam* cam;
    /* 0x1D0 */ ccStream* effccs;
    /* 0x1D4 */ ccStream* bodyccs;
    /* 0x1D8 */ ccClump* body[6];
    /* 0x1F0 */ ccAnm* bodyanm;
    /* 0x200 */ FLOATROCK rock[40];
    /* 0xC00 */ CLOUD* cloud[25];
    /* 0xC70 */ sceVu0FVECTOR discCenter;
    /* 0xC80 */ sceVu0FVECTOR discDiff;
    /* 0xC90 */ sceVu0FVECTOR discPos;
    /* 0xCA0 */ sceVu0FVECTOR discPrevPos;
    /* 0xCB0 */ ccAnm* discAnm;

    EVENTAREAB8();
    ~EVENTAREAB8();
    void DrawBG();
    void DrawObj();
    void DrawObj2();
    void DrawFloor();
    void Move();
    int IsMove();
    void HitDisable(int num);
    void HitEnable(int num);
    void Draw();
    void DrawRock();
}; /* size 0xcc0 */
typedef char check_size_EVENTAREAB8[sizeof(EVENTAREAB8) == 0xcc0 ? 1 : -1];

class LIGHT_INFO {
public:
    /* 0x00 */ int type;
    /* 0x04 */ char* lightName;
}; /* size 0x8 */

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
    *(unsigned long*)&sys->db.clear0.rgbaq = *(unsigned long*)&sys->db.clear1.rgbaq = (unsigned long)(sys->bgColor | 0x80000000) | ((unsigned long)0x3F800000 << 32);
}

STATIC_MODEL_INFO EA_MODELTABLEB8[1] = {
    { 1, "MDL_se1_6flo1", 0, 0, 100000.0f },
};

STATIC_OBJ_INFO EA_OBJTABLEB8[1] = {
    { 2, 0, "ANM_se1_6ob1a", 0, 0, 100000.0f },
};

LIGHT_INFO eventareaB8Light[1] = {
    { 0, "LGT_se1_6lig1" },
};

// Keep these declarations local until the shared headers are reconstructed.
extern "C" int _AnimateFrame__5ccAnmFUi(ccAnm* anm, unsigned int frame);
extern "C" void SetHitMatrix__7ccClumpFPA4_f(ccClump* clump, float m[4][4]);

static char* rockname[6] = {
    "CMP_se1_6ro1", "CMP_se1_6ro2", "CMP_se1_6ro3", "CMP_se1_6ro4", "CMP_se1_6ro5", "CMP_se1_6ro6",
};

// Rock occupancy in a 10x10 grid.
static signed char floatRockPos[10][10];

static void SetFloatRockParam(FLOATROCK* rock);

#ifdef NON_MATCHING
static void SetFloatRockParam(FLOATROCK* rock)
{
    int i;
    int j;

    rock->cnt = 0;
    rock->rot = 0;
    rock->life = fieldrand(150) + 90;
    rock->speed = fieldrand(20) + 5;
    switch (worldman->eventAreaNumber) {
    case 10:
    case 11:
    case 12:
        for (j = 0; j < 6; j++) {
            for (i = 0; i < 6; i++) {
                floatRockPos[i + 2][j + 2] = 1;
            }
        }
        rock->pos[0] = fieldrand(2000) + 6000;
        rock->pos[1] = fieldrand(2000) + 6000;
        break;
    default:
        for (j = 0; j < 4; j++) {
            for (i = 0; i < 4; i++) {
                floatRockPos[i + 3][j + 3] = 1;
            }
        }
        rock->pos[0] = fieldrand(6000) + 2000;
        rock->pos[1] = fieldrand(6000) + 2000;
        break;
    }
    if (fieldrand(100) > 50) {
        rock->pos[0] *= -1.0f;
    }
    if (fieldrand(100) > 50) {
        rock->pos[1] *= -1.0f;
    }
    rock->pos[2] = fieldrand(7400) + 600;
    rock->pos[3] = 1.0f;
    do {
        rock->x = ccRand();
        rock->y = ccRand();
        rock->x %= 10;
        rock->y %= 10;
    } while (floatRockPos[rock->x][rock->y] == 1 || (floatRockPos[rock->x][rock->y] = 1, 0));
    rock->pos[0] = rock->x;
    rock->pos[0] -= 5.0f;
    if (worldman->eventAreaNumber == 10) {
        rock->pos[0] = 1500.0f * rock->pos[0];
    }
    else {
        rock->pos[0] = 800.0f * rock->pos[0];
    }
    rock->pos[1] = rock->y;
    rock->pos[1] -= 5.0f;
    if (worldman->eventAreaNumber == 10) {
        rock->pos[1] = 1500.0f * rock->pos[1];
    }
    else {
        rock->pos[1] = 800.0f * rock->pos[1];
    }
    rock->dirc = (int)fieldrand(15) / 1000.0f;
    if (fieldrand(100) > 50) {
        rock->dirc *= -1.0f;
    }
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/areabk0", SetFloatRockParam__FP9FLOATROCK);
#endif

#ifdef NON_MATCHING
EVENTAREAB8::EVENTAREAB8()
{
    int i;
    int j;
    int r;
    int g;
    int b;
    float amb[4];
    ccDistantLight* dist;
    ccOmniLight* omni;
    float pos[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    float rot[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    unsigned int fogcolor;
    ccDummyPosRotChunk* dmy;
    float pos2[4];
    ccCoord* coord;
    float diff[4];

    for (j = 0; j < 10; j++) {
        for (i = 0; i < 10; i++) {
            floatRockPos[i][j] = 0;
        }
    }
    ccs = ccStream::GetCCSAdrs("se1_6");
    if (game->field == 12) {
        bodyccs = ccStream::GetCCSAdrs("se4_9");
    }
    cc3d->SetFog(6000.0f, 20000.0f, 0.0f, 90.0f, 0);
    SetBgColor(ccSys, 0);
    for (i = 0; i < 50; i++) {
        modelArray[i] = 0;
    }
    for (i = 0; i < 25; i++) {
        anmArray[i] = 0;
    }
    for (i = 0; i < 5; i++) {
        bg[i] = 0;
    }
    modelNum = 1;
    anmNum = 1;
    for (i = 0; i < modelNum; i++) {
        modelArray[i] = new STATICMODEL(ccs, &EA_MODELTABLEB8[i]);
    }
    for (i = 0; i < anmNum; i++) {
        anmArray[i] = new STATICOBJECT(ccs, &EA_OBJTABLEB8[i], 1);
    }
    if (game->field != 12) {
        anmArray[0]->anm->HitEnable();
        anmArray[0]->anm->SetHitMatrix();
    }
    bg[0] = new ccClump((ccClumpChunk*)GetChunk(ccs, "CMP_se1_6bac1"));
    bg[0]->SetFogSw(0);
    bg[1] = new ccClump((ccClumpChunk*)GetChunk(ccs, "CMP_se1_6clo1_1"));
    bg[1]->SetFogSw(0);
    bg[2] = new ccClump((ccClumpChunk*)GetChunk(ccs, "CMP_se1_6clo1_2"));
    bg[2]->SetFogSw(0);
    bg[3] = new ccClump((ccClumpChunk*)GetChunk(ccs, "CMP_se1_6moo1"));
    bg[3]->SetFogSw(0);
    discAnm = new ccAnm;
    switch (game->field) {
    case 9:
        discCnt = 2;
        discAnm->SetAnm((ccAnmChunk*)GetChunk(ccs, "ANM_se2_4_1_c"), 0);
        break;
    case 10:
        discCnt = 0;
        discAnm->SetAnm((ccAnmChunk*)GetChunk(ccs, "ANM_se3_3_1_c"), 0);
        break;
    case 11:
        discCnt = 0;
        discAnm->SetAnm((ccAnmChunk*)GetChunk(ccs, "ANM_se4_4_1_c"), 0);
        break;
    }
    move = 1;
    discAnm->AnimateForward();
    lgtAnm = new ccAnm;
    lgtAnm->SetLightEnv((ccAnmOption)1);
    lgtAnm->SetAnm((ccAnmChunk*)GetChunk(ccs, "ANM_se1_6bg1a"), 0);
    GetSubst(lgtAnm, eventareaB8Light[0].lightName);
    lgtAnm->AnimateForward();
    lightNum = 0;
    lgtAnm->GetAmbient(amb);
    cc3d->SetAmbient(amb);
    for (i = 0; i < 1; i++) {
        switch (eventareaB8Light[i].type) {
        case 0:
            dist = (ccDistantLight*)GetSubst(lgtAnm, eventareaB8Light[i].lightName);
            cc3d->lightGrp.AddGrp((ccLight*)dist);
            worldman->SetLightDirection(dist);
            lightList[lightNum] = (ccLight*)dist;
            lightNum++;
            break;
        case 1:
            omni = (ccOmniLight*)GetSubst(lgtAnm, eventareaB8Light[i].lightName);
            cc3d->lightGrp.AddGrp((ccLight*)omni);
            lightList[lightNum] = (ccLight*)omni;
            lightNum++;
            break;
        }
    }
    bgTexGrp = (ccBltGrpChunk*)GetChunk(ccs, "BLT_bg");
    objTexGrp = (ccBltGrpChunk*)GetChunk(ccs, "BLT_obj");
    floorTexGrp = (ccBltGrpChunk*)GetChunk(ccs, "BLT_floor");
    if (game->field != 12) {
        dmy = (ccDummyPosRotChunk*)GetChunk(ccs, "DMY_marker01");
    }
    else {
        dmy = (ccDummyPosRotChunk*)GetChunk(ccs, "DMY_marker01");
        sceVu0CopyVector(pos2, dmy->pos);
        pos2[0] = 82.0f;
        pos2[1] = -11122.0f;
        pos2[2] = 910.0f;
        pos2[3] = 3.1415927f;
    }
    sceVu0CopyVector(discPos, dmy->pos);
    if (game->field != 12) {
        worldman->SetTransMode(1);
    }
    switch (game->field) {
    case 9:
        cam = (ccCam*)GetSubst(discAnm, "CAM_camera2_4");
        coord = (ccCoord*)GetSubst(discAnm, "OBJ_dummy2_4");
        if (game->fieldPrev == game->field) {
            _AnimateFrame__5ccAnmFUi(discAnm, 0x1A300);
            discAnm->AnimateForward();
        }
        break;
    case 10:
        cam = (ccCam*)GetSubst(discAnm, "CAM_camera3_3");
        coord = (ccCoord*)GetSubst(discAnm, "OBJ_dummy3_3");
        break;
    case 11:
        cam = (ccCam*)GetSubst(discAnm, "CAM_camera4_4");
        coord = (ccCoord*)GetSubst(discAnm, "OBJ_dummy4_4");
        break;
    }
    for (i = 0; i < 6; i++) {
        body[i] = 0;
    }
    bodyanm = 0;
    if (game->field != 12) {
        coord->UpdateLWMatrix();
        sceVu0CopyVector(pos, coord->lwMatrix[3]);
        sceVu0AddVector(pos, pos, discPos);
        worldman->SetStartPos(pos);
    }
    else {
        worldman->SetStartPos(pos2);
        body[0] = new ccClump((ccClumpChunk*)GetChunk(bodyccs, "CMP_hit01"));
        body[1] = new ccClump((ccClumpChunk*)GetChunk(bodyccs, "CMP_hit02"));
        body[2] = new ccClump((ccClumpChunk*)GetChunk(bodyccs, "CMP_hit03"));
        pos2[0] = -1587.0f;
        pos2[1] = -9111.0f;
        pos2[2] = 0.0f;
        coord = body[0];
        sceVu0UnitMatrix(coord->matrix);
        sceVu0TransMatrix(coord->matrix, coord->matrix, pos2);
        coord->matCalcSW = 1;
        pos2[0] = -2919.8f;
        pos2[1] = -6224.6f;
        pos2[2] = 0.0f;
        coord = body[1];
        sceVu0UnitMatrix(coord->matrix);
        sceVu0TransMatrix(coord->matrix, coord->matrix, pos2);
        coord->matCalcSW = 1;
        pos2[0] = -390.7f;
        pos2[1] = -3812.4f;
        pos2[2] = 0.0f;
        coord = body[2];
        sceVu0UnitMatrix(coord->matrix);
        sceVu0TransMatrix(coord->matrix, coord->matrix, pos2);
        coord->matCalcSW = 1;
        body[0]->HitDisable();
        body[1]->HitDisable();
        body[2]->HitDisable();
        body[0]->HitEnable();
        body[1]->HitEnable();
        body[2]->HitEnable();
        SetHitMatrix__7ccClumpFPA4_f(body[0], body[0]->matrix);
        SetHitMatrix__7ccClumpFPA4_f(body[1], body[1]->matrix);
        SetHitMatrix__7ccClumpFPA4_f(body[2], body[2]->matrix);
        bodyanm = new ccAnm;
        bodyanm->SetAnm(bodyccs, "ANM_se4_7_1a", 0);
        bodyanm->HitEnable();
    }
    for (i = 0; i < 40; i++) {
        SetFloatRockParam(&rock[i]);
        rock[i].rock = new ccClump((ccClumpChunk*)GetChunk(ccs, rockname[fieldrand(6)]));
    }
    effccs = ccStream::GetCCSAdrs("town_z");
    for (i = 0; i < 25; i++) {
        cloud[i] = 0;
    }
    for (i = 0; i < 25; i++) {
        cloud[i] = new CLOUD;
        cloud[i]->Init(effccs, 1);
    }
    if (game->field != 12) {
        float diff[4] = { 0.0f, 0.0f, 0.0f, 0.0f };

        worldman->SetTransCenter(pos);
        worldman->SetTransDiff(diff);
        sceVu0CopyVector(discPrevPos, pos);
    }
}
#else
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/areabk0", lit877_5D2820);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/areabk0", lit878_5D2830);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/areabk0", lit980_6FA8F0);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/areabk0", __ct__11EVENTAREAB8Fv);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/areabk0", lit1246_6A3F90);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/areabk0", lit1247_6A3FA0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/areabk0", lit1248_6A3FB0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/areabk0", lit1249_6A3FC0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/areabk0", lit1250_6A3FD0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/areabk0", lit1251_6A3FE0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/areabk0", lit1252_6A3FF0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/areabk0", lit1253_6A4000);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/areabk0", lit1254_6A4010);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/areabk0", lit1255_6A4020);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/areabk0", lit1256_6A4030);
#endif

EVENTAREAB8::~EVENTAREAB8()
{
    int i;

    worldman->SetTransMode(0);
    delete discAnm;
    for (i = 0; i < 40; i++) {
        delete rock[i].rock;
    }
    for (i = 0; i < 25; i++) {
        delete cloud[i];
    }
    for (i = 0; i < 6; i++) {
        delete body[i];
    }
    delete bodyanm;
}

void EVENTAREAB8::DrawBG()
{
    float pos[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    float rot[4] = { 0.0f, 0.0f, 0.0f, 1.0f };

    pos[0] = 0.0f;
    pos[1] = 0.0f;
    pos[2] = 0.0f;
    ccLayer::active = worldman->bgLayer[0];
    bg[0]->SetMatrix_PosRotZYX(pos, rot);
    bg[0]->Draw();
    ccLayer::active = worldman->bgLayer[1];
    bg[1]->SetMatrix_PosRotZYX(pos, rot);
    bg[1]->Draw();
    ccLayer::active = worldman->bgLayer[2];
    bg[2]->SetMatrix_PosRotZYX(pos, rot);
    bg[2]->Draw();
    ccLayer::active = worldman->bgLayer[3];
    bg[3]->SetMatrix_PosRotZYX(pos, rot);
    bg[3]->Draw();
}

void EVENTAREAB8::DrawObj()
{
    int i;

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
}

void EVENTAREAB8::DrawObj2()
{
}

void EVENTAREAB8::DrawFloor()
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

void EVENTAREAB8::Move()
{
    if (game->field != 9) {
        discCnt++;
        if (game->field == 10 && discCnt == 3) {
            discCnt = 2;
        }
        if (game->field == 11 && discCnt == 4) {
            discCnt = 3;
        }
    }
}

int EVENTAREAB8::IsMove()
{
    return move;
}

void EVENTAREAB8::HitDisable(int num)
{
    if (game->field == 12) {
        switch (num) {
        case 0:
        case 1:
        case 2:
            body[num]->HitDisable();
            break;
        }
    }
}

void EVENTAREAB8::HitEnable(int num)
{
    if (game->field == 12) {
        switch (num) {
        case 0:
        case 1:
        case 2:
            body[num]->HitEnable();
            break;
        }
    }
}

#ifdef NON_MATCHING
void EVENTAREAB8::Draw()
{
    float pos[4];
    ccCoord* coord;
    int flg;
    static int rockflg;
    static signed char init;

    if (!init) {
        rockflg = 1;
        init = 1;
    }
    switch (game->field) {
    case 9:
        cam = (ccCam*)GetSubst(discAnm, "CAM_camera2_4");
        coord = (ccCoord*)GetSubst(discAnm, "OBJ_dummy2_4");
        break;
    case 10:
        cam = (ccCam*)GetSubst(discAnm, "CAM_camera3_3");
        coord = (ccCoord*)GetSubst(discAnm, "OBJ_dummy3_3");
        break;
    case 11:
        cam = (ccCam*)GetSubst(discAnm, "CAM_camera4_4");
        coord = (ccCoord*)GetSubst(discAnm, "OBJ_dummy4_4");
        break;
    }
    if (game->field != 12) {
        coord->UpdateLWMatrix();
        sceVu0CopyVector(pos, coord->lwMatrix[3]);
        sceVu0AddVector(pos, pos, discPos);
        pos[3] = 1.0f;
        anmArray[0]->SetPos(pos);
    }
    if (game->field != 12) {
        DrawBG();
        worldman->SetActiveLayer(3);
        DrawObj();
    }
    worldman->SetActiveLayer(1);
    if (game->field != 12) {
        if (game->field != 11) {
            DrawRock();
        }
        DrawFloor();
    }
    move = 1;
    switch (game->field) {
    case 9:
        if (discAnm->AnimateForward() == 1) {
            move = 0;
        }
        break;
    case 10:
        switch (discCnt) {
        case 0:
            if (discAnm->frameNow < 420) {
                discAnm->AnimateForward();
            }
            else {
                move = 0;
            }
            break;
        case 1:
            if (discAnm->frameNow < 800) {
                discAnm->AnimateForward();
            }
            else {
                move = 0;
            }
            break;
        case 2:
            if (discAnm->AnimateForward() == 1) {
                move = 0;
            }
            break;
        }
        break;
    case 11:
        switch (discCnt) {
        case 0:
            if (discAnm->frameNow < 400) {
                discAnm->AnimateForward();
            }
            else {
                move = 0;
            }
            break;
        case 1:
            if (discAnm->frameNow < 1270) {
                discAnm->AnimateForward();
            }
            else {
                move = 0;
            }
            break;
        case 2:
            if (discAnm->frameNow < 2340) {
                discAnm->AnimateForward();
            }
            else {
                move = 0;
            }
            break;
        case 3:
            if (discAnm->AnimateForward() == 1) {
                move = 0;
            }
            break;
        }
        break;
    }
    if (game->field != 12) {
        anmArray[0]->anm->SetHitMatrix();
        worldman->SetTransCenter(pos);
        sceVu0SubVector(discPrevPos, pos, discPrevPos);
        worldman->SetTransDiff(discPrevPos);
    }
    else {
        bodyanm->AnimateForward();
        bodyanm->Draw();
        worldman->SetActiveLayer(1);
        body[0]->Draw();
        body[1]->Draw();
        body[2]->Draw();
    }
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/areabk0", Draw__11EVENTAREAB8Fv);
#endif

void EVENTAREAB8::DrawRock()
{
    int i;
    float t;
    float r[4] = { 0.0f, 0.0f, 0.0f, 1.0f };

    for (i = 0; i < 40; i++) {
        if (rock[i].cnt != 40) {
            rock[i].cnt++;
            t = rock[i].cnt;
            t *= 0.025f;
            rock[i].rock->SetTransparency(t);
        }
        if (rock[i].life < 40) {
            t = rock[i].life;
            t *= 0.025f;
            rock[i].rock->SetTransparency(t);
        }
        ccRotate(rock[i].rot, rock[i].dirc);
        r[0] = rock[i].rot;
        rock[i].pos[2] += rock[i].speed;
        rock[i].life--;
        if (ccCheckCameraDeg(rock[i].pos, 0x3000)) {
            rock[i].rock->SetMatrix_PosRotXYZ(rock[i].pos, r);
            rock[i].rock->Draw();
        }
        if (rock[i].life == 0) {
            floatRockPos[rock[i].x][rock[i].y] = 0;
            SetFloatRockParam(&rock[i]);
        }
    }
}
