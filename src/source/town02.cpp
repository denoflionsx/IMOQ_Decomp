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

// Only the members and functions this file uses.
class ccTexChunk {
public:
    /* 0x00 */ char unk_00[0x48]; // not reconstructed yet

    ccTexChunk(ccChunkIndex* texIndex, ccChunkIndex* clutIndex, ccTexChunkDesc* desc)
    {
        Init(texIndex, clutIndex, desc);
    }
    ~ccTexChunk();
    void Init(ccChunkIndex* texIndex, ccChunkIndex* clutIndex, ccTexChunkDesc* desc);
}; /* size 0x48 */

class ROOTTOWN02 : public ROOTTOWN {
public:
    /* 0x1B0 */ ccAnm* waterAnm[3];
    /* 0x1BC */ ccTexChunkDesc desc;
    /* 0x1D4 */ ccTexChunk* texChunk;
    /* 0x1D8 */ CLOUD* cloud[25];
    /* 0x23C */ LENSFLARE* lensflare;
    /* 0x240 */ ccStream* effccs;
    /* 0x244 */ ccClump* bg2[5];

    ROOTTOWN02();
    ~ROOTTOWN02();
    void Draw();
    void DrawBG();
    void DrawObj();
    void DrawObj2();
    void DrawFloor();
    void DrawMap();
}; /* size 0x258 */
typedef char check_size_ROOTTOWN02[sizeof(ROOTTOWN02) == 0x258 ? 1 : -1];

extern ccLayer* fontLayer;
extern ccChunkIndex nullTexIndex;
extern ccChunkIndex nullClutIndex;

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

STATIC_MODEL_INFO RT_MODELTABLE02[20] = {
    { 1, "MDL_floor_01", 2, "DMY_floor_01pos", 100000.0f },
    { 1, "MDL_floor_02", 2, "DMY_floor_02pos", 100000.0f },
    { 1, "MDL_floor_03", 2, "DMY_floor_03pos", 100000.0f },
    { 1, "MDL_floor_04", 2, "DMY_floor_04pos", 100000.0f },
    { 1, "MDL_floor_05", 2, "DMY_floor_05pos", 100000.0f },
    { 2, "MDL_obj_01", 2, "DMY_floor_01pos", 100000.0f },
    { 2, "MDL_obj_02", 2, "DMY_floor_02pos", 100000.0f },
    { 2, "MDL_obj_03", 2, "DMY_floor_03pos", 100000.0f },
    { 2, "MDL_obj_04", 2, "DMY_floor_04pos", 100000.0f },
    { 2, "MDL_obj_05", 2, "DMY_floor_05pos", 100000.0f },
    { 2, "MDL_sr2wep1", 2, "DMY_sr2wep1pos", 100000.0f },
    { 2, "MDL_sr2mag1", 2, "DMY_sr2mag1pos", 100000.0f },
    { 2, "MDL_sr2fai1", 2, "DMY_sr2fai1pos", 100000.0f },
    { 2, "MDL_sr2ite1", 2, "DMY_sr2ite1pos", 100000.0f },
    { 2, "MDL_sr2sav1", 2, "DMY_sr2sav1pos", 100000.0f },
    { 3, "MDL_obj2_01", 2, "DMY_floor_01pos", 100000.0f },
    { 3, "MDL_obj2_02", 2, "DMY_floor_02pos", 100000.0f },
    { 3, "MDL_obj2_03", 2, "DMY_floor_03pos", 100000.0f },
    { 3, "MDL_obj2_04", 2, "DMY_floor_04pos", 100000.0f },
    { 3, "MDL_obj2_05", 2, "DMY_floor_05pos", 100000.0f },
};

STATIC_OBJ_INFO RT_OBJTABLE02[9] = {
    { 2, 0, "ANM_sr2win1a", 2, "DMY_sr2win1_1pos", 100000.0f },
    { 2, 0, "ANM_sr2win1a", 2, "DMY_sr2win1_2pos", 100000.0f },
    { 2, 0, "ANM_sr2win1a", 2, "DMY_sr2win1_3pos", 100000.0f },
    { 2, 0, "ANM_sr2win1a", 2, "DMY_sr2win1_4pos", 100000.0f },
    { 2, 0, "ANM_sr2win2a", 2, "DMY_sr2win2_1pos", 100000.0f },
    { 2, 0, "ANM_sr2win2a", 2, "DMY_sr2win2_2pos", 100000.0f },
    { 2, 0, "ANM_sr2win2a", 2, "DMY_sr2win2_3pos", 100000.0f },
    { 2, 0, "ANM_sr2win2a", 2, "DMY_sr2win2_4pos", 100000.0f },
    { 3, "CMP_sr2bal1", "ANM_sr2bal1a", 0, 0, 100000.0f },
};

LIGHT_INFO town02Light[6] = {
    { 0, "LGT_sr2lig1" },
    { 1, "LGT_sr2omn01" },
    { 1, "LGT_sr2omn02" },
    { 1, "LGT_sr2omn03" },
    { 1, "LGT_sr2omn04" },
    { 1, "LGT_sr2omn05" },
};

INCLUDE_RODATA("asm/gcmn/nonmatchings/source/town02", lit988_5D4E50);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/town02", lit989_5D4E60);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/town02", __ct__10ROOTTOWN02Fv);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/town02", lit1319_6A6DD8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/town02", lit1340_6A6DF0);
ROOTTOWN02::~ROOTTOWN02()
{
    int i;

    delete bg2[0];
    delete bg2[1];
    delete bg2[2];
    delete bg2[3];
    delete lensflare;
    for (i = 0; i < 25; i++) {
        delete cloud[i];
    }
    for (i = 0; i < 3; i++) {
        delete waterAnm[i];
    }
    delete texChunk;
}

INCLUDE_RODATA("asm/gcmn/nonmatchings/source/town02", lit1344_5D4E70);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/town02", lit1345_5D4E80);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/town02", DrawBG__10ROOTTOWN02Fv);

ICONPOS RT02ICONPOS[6] = {
    { 65, 58, 231, 120, -1, -1, -1, -1, 128 },
    { 110, 84, 231, 96, -1, -1, -1, -1, 128 },
    { 116, 167, 231, 48, -1, -1, -1, -1, 128 },
    { 84, 155, 231, 24, -1, -1, -1, -1, 128 },
    { 16, 120, 231, 72, -1, -1, -1, -1, 128 },
    { 46, 108, 231, 0, -1, -1, -1, -1, 128 },
};

void ROOTTOWN02::DrawObj()
{
    int i;

    objTexGrp->LockBlt();
    for (i = 0; i < sizeof(RT_MODELTABLE02) / sizeof(STATIC_MODEL_INFO); i++) {
        if (modelArray[i]->type == 2) {
            modelArray[i]->Draw();
        }
    }
    for (i = 0; i < sizeof(RT_OBJTABLE02) / sizeof(STATIC_OBJ_INFO); i++) {
        if (anmArray[i]->type == 2) {
            anmArray[i]->Draw();
        }
    }
    objTexGrp->UnlockBlt();
    objTexGrp->MakePacketLoadData(ccLayer::active);
}

void ROOTTOWN02::DrawObj2()
{
    int i;

    objTexGrp2->LockBlt();
    for (i = 0; i < sizeof(RT_MODELTABLE02) / sizeof(STATIC_MODEL_INFO); i++) {
        if (modelArray[i]->type == 3) {
            modelArray[i]->Draw();
        }
    }
    for (i = 0; i < sizeof(RT_OBJTABLE02) / sizeof(STATIC_OBJ_INFO); i++) {
        if (anmArray[i]->type == 3) {
            anmArray[i]->Draw();
        }
    }
    objTexGrp2->UnlockBlt();
    objTexGrp2->MakePacketLoadData(ccLayer::active);
}

void ROOTTOWN02::DrawFloor()
{
    int i;

    floorTexGrp->LockBlt();
    for (i = 0; i < sizeof(RT_MODELTABLE02) / sizeof(STATIC_MODEL_INFO); i++) {
        if (modelArray[i]->type == 1) {
            modelArray[i]->Draw();
        }
    }
    floorTexGrp->UnlockBlt();
    floorTexGrp->MakePacketLoadData(ccLayer::active);
}

INCLUDE_ASM("asm/gcmn/nonmatchings/source/town02", DrawMap__10ROOTTOWN02Fv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/town02", Draw__10ROOTTOWN02Fv);
