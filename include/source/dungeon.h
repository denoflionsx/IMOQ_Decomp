#line 2 "D:\\usr\\RpgUS\\prog\\source\\dungeon.h"
#ifndef DUNGEON_H
#define DUNGEON_H

#include "libvu0.h"

class ccAnm;
class ccBltGrpChunk;
class ccDistantLight;
class ccMask;
class ccClump;
class ccStream;

class EDITDUNGEON;
class FIREFLY;
class GIMPOS;
class LEAF;
class ROOMLIGHT;
class BLOCKOBJECT_INFO;
class ccEff;
class ccCoord;
class ROOM_INFO;
class FOOT;
class SNOW;
class ccClutChunk;
class ccClutRoll;
class ccDirectLight;
class ccKanji;
class ccTexChunk;

#ifndef CCBUFFPOS_DEFINED
#define CCBUFFPOS_DEFINED
class ccBuffPos {
public:
    /* 0x00 */ signed short x;
    /* 0x02 */ signed short y;
}; /* size 0x4 */
typedef char check_size_ccBuffPos[sizeof(ccBuffPos) == 0x4 ? 1 : -1];
#endif

#ifndef CCTEXCHUNKDESC_DEFINED
#define CCTEXCHUNKDESC_DEFINED
class ccTexChunkDesc {
public:
    /* 0x00 */ unsigned short flag;
    /* 0x02 */ unsigned char psm;
    /* 0x03 */ unsigned char tw;
    /* 0x04 */ unsigned char th;
    /* 0x05 */ unsigned char mipmap;
    /* 0x06 */ unsigned char aref;
    /* 0x08 */ ccBuffPos pos[4];
}; /* size 0x18 */
typedef char check_size_ccTexChunkDesc[sizeof(ccTexChunkDesc) == 0x18 ? 1 : -1];
#endif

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

EDITDUNGEON* GetEditDungeonPtr(int evNumber);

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
    /* 0x430 */ MAP_INFO realmap[10][80][80];
    /* 0x2F230 */ ccAnm* room[10][15];
    /* 0x2F488 */ float rotate[10][15];
    /* 0x2F6E0 */ sceVu0FVECTOR pos[10][15];
    /* 0x30040 */ ANIM_INFO animIdx[10][15];
    /* 0x304F0 */ char flag[10][15];
    /* 0x30590 */ sceVu0FVECTOR startpos[2][10];
    /* 0x306D0 */ MINIMAP_INFO minimap[10][15];
    /* 0x30894 */ ROOMDATA roomdata[150];
    /* 0x3351C */ EDITDUNGEON* edit;
    /* 0x33520 */ sceVu0FVECTOR center;
    /* 0x33530 */ ccDistantLight* envLight[2];
    /* 0x33538 */ unsigned char smallmap[10][256][256];
    /* 0xD3538 */ int UpRoom[10];
    /* 0xD3560 */ int DownRoom[10];
    /* 0xD3588 */ ccClump* object[10];
    /* 0xD35B0 */ ccAnm* anmobj[10];
    /* 0xD35D8 */ ccAnm* anmobj2[10];
    /* 0xD3600 */ sceVu0FVECTOR anmPos[10];
    /* 0xD36A0 */ sceVu0FVECTOR anmRot[10];
    /* 0xD3740 */ sceVu0FVECTOR watPos[10];
    /* 0xD37E0 */ sceVu0FVECTOR watRot[10];
    /* 0xD3880 */ ccClump* blockObject;
    /* 0xD3884 */ ccStream* ccs;
    /* 0xD3888 */ ccStream* spccs;
    /* 0xD388C */ ccMask* map;
    /* 0xD3890 */ ccMask* map1;
    /* 0xD3894 */ ccMask* map2;
    /* 0xD3898 */ ccMask* map3;
    /* 0xD389C */ ccKanji* kanji[2];
    /* 0xD38A4 */ ccBltGrpChunk* objTexGrp;
    /* 0xD38A8 */ FIREFLY* firefly[5];
    /* 0xD38BC */ ccAnm* tree;
    /* 0xD38C0 */ LEAF* leaf[20];

    DUNGEON(int n);
    ~DUNGEON();
    void Generate();
    void GetStartPosition(float* pos);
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
    int MakeMiniMap(int idx);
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
    void SetRoom(int floor, int block);
    void RoomSelect(float* nxt, int floor, int block);
    int ShowMap();
    void SetIDOL();
    void SetItemBox();
    void SetMagicCircle();
    void EntryBreakObject();
}; /* size 0xd3910 */
typedef char check_size_DUNGEON[sizeof(DUNGEON) == 0xd3910 ? 1 : -1];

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

class ccEffUVPat {
public:
    /* 0x00 */ unsigned short u;
    /* 0x02 */ unsigned short v;
    /* 0x04 */ unsigned short transparency;
    /* 0x06 */ signed short pad0;
}; /* size 0x8 */

#endif
