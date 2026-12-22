#line 2 "D:\\usr\\RpgUS\\prog\\source\\dungeon.h"
#ifndef DUNGEON_H
#define DUNGEON_H

#include "libvu0.h"
#include "system/libcc3d.h"

class ccAnm;
class ccMask;
class ccStream;

class EDITDUNGEON;
class FIREFLY;
class GIMPOS;
class LEAF;
class BLOCKOBJECT_INFO;
class ROOM_INFO;
class FOOT;
class SNOW;
class ccKanji;

class MAP_INFO {
public:
    /* 0x00 */ unsigned char d;
    /* 0x01 */ unsigned char next;
    /* 0x02 */ unsigned char here;
}; /* size 0x3 */
typedef char check_size_MAP_INFO[sizeof(MAP_INFO) == 0x3 ? 1 : -1];

class ANIM_INFO {
public:
    /* 0x00 */ char k;
    /* 0x01 */ char r;
    /* 0x02 */ unsigned char size;
    /* 0x04 */ ROOM_INFO* info;
}; /* size 0x8 */
typedef char check_size_ANIM_INFO[sizeof(ANIM_INFO) == 0x8 ? 1 : -1];

class MINIMAP_INFO {
public:
    /* 0x00 */ unsigned char size;
    /* 0x01 */ unsigned char direc;
    /* 0x02 */ unsigned char flag;
}; /* size 0x3 */
typedef char check_size_MINIMAP_INFO[sizeof(MINIMAP_INFO) == 0x3 ? 1 : -1];

class ROOMDATA {
public:
    /* 0x00 */ int floor;
    /* 0x04 */ int index;
    /* 0x08 */ int x;
    /* 0x0C */ int y;
    /* 0x10 */ int type;
    /* 0x14 */ int size;
    /* 0x18 */ int modelIndex;
    /* 0x1C */ int tpFlag;
    /* 0x20 */ int eventFlag;
    /* 0x24 */ int dirc;
    /* 0x28 */ int nFlag;
    /* 0x2C */ int sFlag;
    /* 0x30 */ int eFlag;
    /* 0x34 */ int wFlag;
    /* 0x38 */ int next0;
    /* 0x3C */ int next1;
    /* 0x40 */ int next2;
    /* 0x44 */ int next3;
    /* 0x48 */ int itemID;
    int GetIndex()
    {
        return index;
    }
}; /* size 0x4c */
typedef char check_size_ROOMDATA[sizeof(ROOMDATA) == 0x4c ? 1 : -1];

class GIMMICKDATA {
public:
    /* 0x00 */ int floor;
    /* 0x04 */ int index;
    /* 0x08 */ int x;
    /* 0x0C */ int y;
    /* 0x10 */ int type;
    /* 0x14 */ int kind;
    /* 0x18 */ int flag;
    /* 0x1C */ int direc;
}; /* size 0x20 */
typedef char check_size_GIMMICKDATA[sizeof(GIMMICKDATA) == 0x20 ? 1 : -1];

class EDITDUNGEON {
public:
    /* 0x00 */ int evNumber;
    /* 0x04 */ int index;
    /* 0x08 */ ROOMDATA* roomname;
    /* 0x0C */ int roomnum;
    /* 0x10 */ GIMMICKDATA* gimname;
    /* 0x14 */ int gimnum;
}; /* size 0x18 */
typedef char check_size_EDITDUNGEON[sizeof(EDITDUNGEON) == 0x18 ? 1 : -1];

EDITDUNGEON* GetEditDungeonPtr(int val);

class ROOMLIGHT {
public:
    /* 0x00 */ int patNum;
    /* 0x04 */ int patNum2;
    /* 0x10 */ sceVu0FVECTOR effPos;
    /* 0x20 */ sceVu0FVECTOR effPos2;
    /* 0x30 */ ccEff* eff;
    /* 0x34 */ ccEff* eff2;
    /* 0x38 */ ccOmniLight* light;
    /* 0x3C */ int use;

    ROOMLIGHT();

#if defined(VERSION_KR) || defined(VERSION_PAL)
    void AddEffect(ccStream* ccs, unsigned int color, ccCoord* coord, char* name, float x, float y, float z);
#endif

    void Draw();

    ~ROOMLIGHT();
}; /* size 0x40 */
typedef char check_size_ROOMLIGHT[sizeof(ROOMLIGHT) == 0x40 ? 1 : -1];

class DUNGEON {
public:
    /* 0x00 */ int code;
    /* 0x04 */ int level;
    /* 0x08 */ int nowLevel;
    /* 0x0C */ int dungeonDirec;
    /* 0x10 */ int type;
    /* 0x14 */ int isEventArea;
    /* 0x18 */ int floorRoomNum;
    /* 0x1C */ int CloseStart;
    /* 0x20 */ int lockNum;
    /* 0x24 */ int lockOff;
    /* 0x28 */ int doorAnm;
    /* 0x2C */ int doorFlag;
    /* 0x30 */ int symFlag;
    /* 0x34 */ int symFloor;
    /* 0x38 */ int symBlock;
    /* 0x3C */ int gimIdx;
    /* 0x40 */ int ishack;
    /* 0x44 */ int lakeFlag;
    /* 0x48 */ int stillOpenDoor;
    /* 0x4C */ int roomEnterFlag;
    /* 0x50 */ unsigned int fog;
    /* 0x54 */ SNOW* fire[60];
    /* 0x144 */ float* fogParam;
    /* 0x148 */ int fogIndex;
    /* 0x14C */ ccClutChunk* clut0[64];
    /* 0x24C */ ccClutChunk* clut1[64];
    /* 0x34C */ ccStream* effccs;
    /* 0x350 */ ccClump* BG[5];
    /* 0x364 */ ccAnm* water[3];
    /* 0x370 */ ccDirectLight* directLight;
    /* 0x374 */ ROOMLIGHT* roomlight[32];
    /* 0x3F4 */ ccAnm* door[4];
    /* 0x404 */ ccClutRoll* clutAnm;
    /* 0x408 */ ccTexChunk* texChunk;
    /* 0x40C */ ccTexChunkDesc desc;
    /* 0x424 */ GIMPOS* gimPos;
    /* 0x428 */ int directNum;
    /* 0x42C */ int mapHideFlag;
#if defined(VERSION_KR) || defined(VERSION_PAL)
    // Up to 15 floors; the per-floor tables are allocated for maxlevel floors
    /* 0x430 */ int maxlevel;
    /* 0x434 */ MAP_INFO (*realmap)[80][80];
    /* 0x438 */ ccAnm* room[15][15];
    /* 0x7BC */ ANIM_INFO (*animIdx)[15];
    /* 0x7C0 */ MINIMAP_INFO (*minimap)[15];
    /* 0x7C4 */ ROOMDATA* roomdata;
    /* 0x7C8 */ unsigned char (*smallmap)[256][256];
    /* 0x7CC */ float (*rotate)[15];
    /* 0x7D0 */ sceVu0FVECTOR (*pos)[15];
    /* 0x7D4 */ char flag[15][15];
    /* 0x8B8 */ int UpRoom[15];
    /* 0x8F4 */ int DownRoom[15];
    /* 0x930 */ sceVu0FVECTOR (*startpos)[2];
#else
    /* 0x430 */ MAP_INFO realmap[10][80][80];
    /* 0x2F230 */ ccAnm* room[10][15];
    /* 0x2F488 */ float rotate[10][15];
    /* 0x2F6E0 */ sceVu0FVECTOR pos[10][15];
    /* 0x30040 */ ANIM_INFO animIdx[10][15];
    /* 0x304F0 */ char flag[10][15];
    /* 0x30590 */ sceVu0FVECTOR startpos[2][10];
    /* 0x306D0 */ MINIMAP_INFO minimap[10][15];
    /* 0x30894 */ ROOMDATA roomdata[150];
#endif
    /* 0x3351C, KR/PAL 0x934 */ EDITDUNGEON* edit;
    /* 0x33520, KR/PAL 0x940 */ sceVu0FVECTOR center;
    /* 0x33530, KR/PAL 0x950 */ ccDistantLight* envLight[2];
#if defined(VERSION_US) || defined(VERSION_JP)
    /* 0x33538 */ unsigned char smallmap[10][256][256];
    /* 0xD3538 */ int UpRoom[10];
    /* 0xD3560 */ int DownRoom[10];
#endif
    /* 0xD3588, KR/PAL 0x958 */ ccClump* object[10];
    /* 0xD35B0, KR/PAL 0x980 */ ccAnm* anmobj[10];
    /* 0xD35D8, KR/PAL 0x9A8 */ ccAnm* anmobj2[10];
    /* 0xD3600, KR/PAL 0x9D0 */ sceVu0FVECTOR anmPos[10];
    /* 0xD36A0, KR/PAL 0xA70 */ sceVu0FVECTOR anmRot[10];
    /* 0xD3740, KR/PAL 0xB10 */ sceVu0FVECTOR watPos[10];
    /* 0xD37E0, KR/PAL 0xBB0 */ sceVu0FVECTOR watRot[10];
    /* 0xD3880, KR/PAL 0xC50 */ ccClump* blockObject;
    /* 0xD3884, KR/PAL 0xC54 */ ccStream* ccs;
    /* 0xD3888, KR/PAL 0xC58 */ ccStream* spccs;
    /* 0xD388C, KR/PAL 0xC5C */ ccMask* map;
    /* 0xD3890, KR/PAL 0xC60 */ ccMask* map1;
    /* 0xD3894, KR/PAL 0xC64 */ ccMask* map2;
    /* 0xD3898, KR/PAL 0xC68 */ ccMask* map3;
    /* 0xD389C, KR/PAL 0xC6C */ ccKanji* kanji[2];
#ifndef VERSION_JP
    /* 0xC74, US 0xD38A4 */ ccBltGrpChunk* objTexGrp;
#endif
    /* 0xC78, US 0xD38A8, JP 0xD38A4 */ FIREFLY* firefly[5];
#ifndef VERSION_JP
    /* 0xC8C, US 0xD38BC */ ccAnm* tree;
    /* 0xC90, US 0xD38C0 */ LEAF* leaf[20];
#endif

    DUNGEON(int c);
    ~DUNGEON();
    void Generate();
    void GetStartPosition(float* p);
    int GotoNextRoom(float* nxt, float* now);
    int GetLevel()
    {
        return level;
    }

    int GetDownRoom()
    {
        return DownRoom[level];
    }

    void CloseDoor2(int, int);
    void CloseDoor(int lvl, int idx);
    void OpenDoor(int lvl, int idx);
    void DeleteRoom(int lvl, int idx);
    void GetBanRoom(BLOCKOBJECT_INFO* info);
    void MakeRealMap();
    void MakeFloor();
    void MakeRoom(int idx, FOOT* foot, ROOM_INFO* info, int num);
    void MakeRoom(ROOMDATA* roomdata, ROOM_INFO* info, int num);
    void SetAllGim(int idx);
    int CheckEntryCircle(int lvl, int idx);
    void DrawWater();
    void ChangeClut(ccEff* eff, char* add);
    void EntryBreakObjectMain(char* name, int gimID);
    int CheckEntryItemBox(int lvl, int idx);
    void EntryObject(ccCoord* coord, int lvl, int idx, char* name, int num);
    int GetNearDoorPosition(float* nxt, float* now, int floor, int block);
    void DrawEff();
    void SetClutList(char* add);
    int MakeMiniMap(int here);
    void SetAnmObject(int lvl, int idx);
    void MoveDoor(int here);
    void SetDoor(int lvl, int idx);
    void SetObject(int lvl, int idx);
    void DrawBG(int here);
    void DrawMap();
    void SetWater(int lvl, int idx);
    void SetLight(int lvl, int idx);
    void Draw();
    void SetCenter(float x, float y);
    void AddCenter(float x, float y);
    float GetHeight(float x, float y);
    void GetRoom2DPos(int* pos2d);
    void ClearRoom();
    void SetRoom(int lvl, int idx);
    void RoomSelect(float* nxt, int floor, int block);
    int ShowMap();
    void SetIDOL();
    void SetItemBox();
    void SetMagicCircle();
    void EntryBreakObject();
}; /* size 0xCE0, US 0xd3910, JP 0xD38C0 */
#ifdef VERSION_JP
typedef char check_size_DUNGEON[sizeof(DUNGEON) == 0xD38C0 ? 1 : -1];
#elif defined(VERSION_US)
typedef char check_size_DUNGEON[sizeof(DUNGEON) == 0xd3910 ? 1 : -1];
#else
typedef char check_size_DUNGEON[sizeof(DUNGEON) == 0xCE0 ? 1 : -1];
#endif

class GIMPOS {
public:
    /* 0x00 */ sceVu0FVECTOR pos;
    /* 0x10 */ sceVu0FVECTOR dirc;
    /* 0x20 */ char floor;
    /* 0x21 */ char room;
    /* 0x22 */ char type;
}; /* size 0x30 */
typedef char check_size_GIMPOS[sizeof(GIMPOS) == 0x30 ? 1 : -1];

class ROOM_INFO {
public:
    /* 0x00 */ char** roomobj;
    /* 0x04 */ unsigned int num;
    /* 0x08 */ unsigned char exit;
    /* 0x0C */ float r;
}; /* size 0x10 */
typedef char check_size_ROOM_INFO[sizeof(ROOM_INFO) == 0x10 ? 1 : -1];

#ifdef VERSION_JP
extern EDITDUNGEON EditDungeon[82];
#elif defined(VERSION_US)
extern EDITDUNGEON EditDungeon[88];
#else
extern EDITDUNGEON EditDungeon[90];
#endif
extern float dungeonFog[36];
extern float dungeonFog_C1[36];
extern float dungeonFog_C2[36];
extern float dungeonFog_TEX[36];
extern float dungeonFog_TEX_C1[36];
extern float dungeonFog_TEX_C2[36];
extern float dungeonFog_forest[36];
extern float dungeonFog_hacked[36];
extern float dungeonFog_hacked_C1[36];
extern float dungeonFog_hacked_C2[36];
extern float dungeonFog_hacked_TEX[36];
extern float dungeonFog_hacked_TEX_C1[36];
extern float dungeonFog_hacked_TEX_C2[36];
extern ROOM_INFO lroom_info4[23];
#ifndef VERSION_JP
extern ROOM_INFO lroom_info4_2[23];
#endif
extern ROOM_INFO lroom_infoA[23];
#ifndef VERSION_JP
extern ROOM_INFO lroom_infoA_2[23];
#endif
extern ROOM_INFO lroom_infoB[23];
#ifndef VERSION_JP
extern ROOM_INFO lroom_infoB_2[23];
#endif
extern ROOM_INFO lroom_infoC[23];
#ifndef VERSION_JP
extern ROOM_INFO lroom_infoC_2[23];
#endif
extern ROOM_INFO lroom_infoE0[23];
extern ROOM_INFO lroom_infoE1[23];
extern ROOM_INFO lroom_infoE2[23];
extern ROOM_INFO lroom_infoE4[23];
extern ROOM_INFO lroom_infoX[23];
extern ROOM_INFO mroom_info4[23];
extern ROOM_INFO mroom_infoA[23];
extern ROOM_INFO mroom_infoB[23];
extern ROOM_INFO mroom_infoC[23];
extern ROOM_INFO mroom_infoE0[23];
extern ROOM_INFO mroom_infoE1[23];
extern ROOM_INFO mroom_infoE2[23];
extern ROOM_INFO mroom_infoE4[23];
extern ROOM_INFO mroom_infoX[23];
extern ROOM_INFO sroom_info4[23];
extern ROOM_INFO sroom_infoA[23];
extern ROOM_INFO sroom_infoB[23];
extern ROOM_INFO sroom_infoC[23];
extern ROOM_INFO sroom_infoE0[23];
extern ROOM_INFO sroom_infoE1[23];
extern ROOM_INFO sroom_infoE2[23];
extern ROOM_INFO sroom_infoE4[23];
extern ROOM_INFO sroom_infoX[23];

#endif
