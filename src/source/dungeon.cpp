#define DUNGEON_IMPL
#define CCTEXCHUNK_CTOR
#define CCCOORD_ROT_ZYX
#define CCSAVEDATA_AREA_BAN
#define CCANM_SET_UV
#define CCANM_CHANGE_CLUT
#define CCANM_HIT_ENABLE
#define CCCLUMP_CHANGE_CLUT
#define CCCLUMP_HIT_API
#define CCDIRECTLIGHT_API
#define CCOBJ_DUPLICATE

#include "include_asm.h"
#include "source/dungeon.h"
#include "source/ccSaveData.h"
#include "source/calc.h"
#include "source/entctrl.h"
#include "source/fractal.h"
#include "source/snow.h"
#include "source/sndlib.h"
#include "source/mother.h"
#include "source/menu.h"
#include "source/ccnavi.h"
#include "source/event.h"
#include "source/player.h"
#include "source/world_man.h"
#include "system/libccs2.h"
#include "system/libcc3d_eff.h"
#include "system/libcc3d_clump.h"
#include "system/libcc3d_distant_ctor.h"
#include "system/libcc3d_tex.h"
#include "system/libcc3d_blt.h"
#include "system/system.h"
#include "system/libccs.h"
#include "system/font.h"
#include "system/sprite.h"
#include "system/syslayer.h"
#include "system/syslayer_ctor.h"
#include "system/sysblt.h"
#include "string.h"
#include "cchalt.h"
#include "math.h"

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

class FOOT {
public:
    /* 0x00 */ int x;
    /* 0x04 */ int y;
    /* 0x08 */ unsigned char direc;
    /* 0x09 */ unsigned char back;
    /* 0x0C */ int live;
    /* 0x10 */ unsigned char size;
    /* 0x11 */ unsigned char exitSize[4];
    /* 0x18 */ int exitNum;
    /* 0x1C */ int nextX[4];
    /* 0x2C */ int nextY[4];
    /* 0x40 */ sceVu0FVECTOR pos;
    /* 0x50 */ int roomNumber;
    /* 0x54 */ unsigned char oldDirec;

    FOOT(int level, MAP_INFO (*RealMap)[80][80]);
    FOOT(int level, int n, int xpos, int ypos, int s, unsigned char d, MAP_INFO (*RealMap)[80][80]);
    int Move(int level, int d, MAP_INFO (*RealMap)[80][80], int flag, int);
    unsigned char CheckDirection(int level, MAP_INFO (*RealMap)[80][80]);
}; /* size 0x60 */
typedef char check_size_FOOT[sizeof(FOOT) == 0x60 ? 1 : -1];

class BLOCKOBJECT_INFO {
public:
    /* 0x00 */ int lvl;
    /* 0x04 */ int roomNum;
    /* 0x08 */ int prevRoom;
}; /* size 0xC */

class ccEffUVPat {
public:
    /* 0x00 */ unsigned short u;
    /* 0x02 */ unsigned short v;
    /* 0x04 */ unsigned short transparency;
    /* 0x06 */ signed short pad0;
}; /* size 0x8 */

// Inferred inline game-state accessors, as in the sibling units; the names are ours.
static inline int FieldOf(ccGame* g)
{
    return g->field;
}

static inline int DungeonOf(ccGame* g)
{
    return g->dungeon;
}

static inline int BlockOf(ccGame* g)
{
    return g->block;
}

// Inferred inline animation accessor, as in boss03; the name is ours.
static inline unsigned int FrameMaxOf(ccAnm* a)
{
    return a->anmChunk->frameMax;
}

// Replaces a coordinate frame's local matrix. Inferred inline API; the name is ours.
static inline void SetCoordMatrix(ccCoord* c, float (*m)[4])
{
    sceVu0CopyMatrix(c->matrix, m);
    c->matCalcSW = 1;
}

// Looks up an animation chunk by name. Inferred inline API; the name is ours.
static inline ccAnmChunk* AnmChunkOf(ccStream* s, char* name)
{
    return (ccAnmChunk*)s->GetChunkAdrsF(name, 0);
}

// Inferred inline menu API. The name is ours.
static inline void SetMapStatus(ccMenuCtrl* m, int status)
{
    m->mapStatus = status;
}

// Inferred inline pattern-opacity API. The name is ours.
static inline float EffectPatternTransparency(ccEff* eff, unsigned short frame)
{
    return eff->transparency * ((float)eff->pat[frame].transparency / 4096.0f);
}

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

    ROOMLIGHT()
    {
        use = 0;
        patNum = 0;
        patNum2 = 0;
        eff = 0;
        eff2 = 0;
        light = 0;
    }

    void Draw()
    {
        if (eff) {
            eff->Draw(effPos, patNum);
            if (eff2) {
                eff2->Draw(effPos2, patNum2);
                patNum2++;
                if (patNum2 >= eff2->patNum) {
                    patNum2 = 0;
                }
            }
            light->intensity = EffectPatternTransparency(eff, patNum);
            patNum++;
            if (patNum >= eff->patNum) {
                patNum = 0;
            }
        }
    }
    ~ROOMLIGHT();
}; /* size 0x40 */
typedef char check_size_ROOMLIGHT[sizeof(ROOMLIGHT) == 0x40 ? 1 : -1];

// Inferred inline light and effect APIs, as in the sibling units; the names are ours.
static inline void DelLight(ccLight* l)
{
    cc3d->lightGrp.DelGrp(l);
}

// SetWorldPos places a coordinate frame at a world position.
static inline void SetWorldPos(ccCoord* c, float* p)
{
    sceVu0UnitMatrix(c->matrix);
    sceVu0TransMatrix(c->matrix, c->matrix, p);
    c->matCalcSW = 1;
}

static inline void SetFarDownStart(ccOmniLight* l, float s)
{
    l->farDownStart = s;
}

// Sets the far fade distance and its square.
static inline void SetFarDown(ccOmniLight* l, float e)
{
    l->farDownEnd = e;
    l->farDownEnd2 = e * e;
}

static inline void AddLight(ccLight* l)
{
    cc3d->lightGrp.AddGrp(l);
}

// Clears PRIM bits. The 64-bit flag parameter is what leaves retail's long mask where the bit is cleared twice in a block.
static inline void OffPrim(ccEff* e, unsigned long f)
{
    e->prim = e->prim & ~f;
}

// Inferred inline room-light setup APIs. The names are ours. The stream precedes the coordinate frame: retail
// loads the frame first.
static inline void SetupRoomLight(ROOMLIGHT* roomlight, ccStream* stream, ccCoord* coord, char* name, float x, float y, float z, unsigned int color)
{
    sceVu0FVECTOR ofs;
    sceVu0FVECTOR p;

    ofs[0] = x;
    ofs[1] = y;
    ofs[2] = z;
    ofs[3] = 0.0f;
    roomlight->eff = new ccEff((ccEffChunk*)stream->GetChunkAdrsF(name, 0), 1);
    OffPrim(roomlight->eff, 0x20);
    coord->UpdateLWMatrix();
    sceVu0CopyVector(p, coord->lwMatrix[3]);
    sceVu0ApplyMatrix(roomlight->effPos, coord->lwMatrix, ofs);
    sceVu0AddVector(roomlight->effPos, roomlight->effPos, p);
    roomlight->patNum = fieldrand(roomlight->eff->patNum);
    roomlight->use = 1;
    roomlight->light = new ccOmniLight;
    ccSetColor(roomlight->light->color, color, 1.0f);
    SetFarDownStart(roomlight->light, 100.0f);
    SetFarDown(roomlight->light, 250.0f);
    SetWorldPos(roomlight->light, p);
    AddLight(roomlight->light);
}

static inline void SetupRoomLightSecondary(ROOMLIGHT* roomlight, ccStream* stream, ccCoord* coord, char* name, float x, float y, float z)
{
    sceVu0FVECTOR ofs;
    sceVu0FVECTOR p;

    ofs[0] = x;
    ofs[1] = y;
    ofs[2] = z;
    ofs[3] = 0.0f;
    roomlight->eff2 = new ccEff((ccEffChunk*)stream->GetChunkAdrsF(name, 0), 1);
    coord->UpdateLWMatrix();
    sceVu0CopyVector(p, coord->lwMatrix[3]);
    sceVu0ApplyMatrix(roomlight->effPos2, coord->lwMatrix, ofs);
    sceVu0AddVector(roomlight->effPos2, roomlight->effPos2, p);
    roomlight->patNum2 = fieldrand(roomlight->eff2->patNum);
}

void waterUVModifi(ccObj* obj);
extern "C" void ChangeClut__5ccEffFP11ccClutChunkP11ccClutChunk(ccEff* eff, ccClutChunk* clutChunk, ccClutChunk* check);
extern "C" void HitDisable__5ccAnmFv(ccAnm* anm);
extern "C" void ChangeTex__7ccModelFP10ccTexChunkP10ccTexChunk(ccModel* model, ccTexChunk* tex, ccTexChunk* check);

int ccGetItemEditCode(int code);

unsigned char ccCheckActiveObject();
unsigned char ccCheckActiveObject(int floor, int block);

// Inferred inline object texture API. The name is ours.
static inline void ChangeObjectTexture(ccObj* obj, ccTexChunk* tex, ccTexChunk* check)
{
    if (obj->model) {
        ChangeTex__7ccModelFP10ccTexChunkP10ccTexChunk(obj->model, tex, check);
    }
}

// Inferred inline door APIs. Names are ours.
static inline void PlayDoorSound(int type, float* pos)
{
    switch (type) {
    case 0:
    case 4:
        ccSeOn3D(45, pos);
        break;
    case 1:
    case 5:
        ccSeOn3D(46, pos);
        break;
    case 2:
    case 6:
        ccSeOn3D(47, pos);
        break;
    case 3:
    case 7:
        ccSeOn3D(51, pos);
        break;
    case 8:
    case 9:
        ccSeOn3D(48, pos);
        break;
    }
}

static inline void DisableObjectHit(ccObj* obj)
{
    if (obj->model) {
        if (obj->model->hit) {
            obj->model->hit->HitDisable();
        }
    }
}

// Inferred inline animation palette API. The name is ours.
static inline void ChangeDungeonAnmClut(DUNGEON* dungeon, ccAnm* anm)
{
    int i;

    if (dungeon->type != 8 && dungeon->type != 9) {
        for (i = 0; i < 64; i++) {
            if (!dungeon->clut0[i]) {
                break;
            }
            anm->ChangeClut(dungeon->clut1[i], dungeon->clut0[i]);
        }
    }
}

// Inferred inline gimmick registration and matrix-angle APIs. The names are ours.
static inline void StoreGimmickPosition(DUNGEON* d, float* pos, float* dirc, int room, int type)
{
    int i;

    for (i = 0; i < 750; i++) {
        if (d->gimPos[i].type == -1) {
            break;
        }
    }
    // Retail does not handle exhaustion of the position array.
    sceVu0CopyVector(d->gimPos[i].pos, pos);
    sceVu0CopyVector(d->gimPos[i].dirc, dirc);
    d->gimPos[i].floor = d->level;
    d->gimPos[i].room = room;
    d->gimPos[i].type = type;
}

// Quadword clear, as in enesub, effect and strdemo. Inline assembly in a function also keeps MWCC from sharing address
// computations across its statements, which SetAllGim shows throughout.
static inline void ZeroVector(float* v)
{
    __asm__ volatile("sq $0, 0x0(%0)" : : "r"(v));
}

// Z rotation of a matrix as a direction vector. Inferred inline; the name is ours.
static inline void MatrixZDirection(float* dirc, float m[4][4])
{
    sceVu0FVECTOR v;
    sceVu0FMATRIX tmp;
    float z;

    sceVu0CopyMatrix(tmp, m);
    ZeroVector(v);
    v[0] = 1.0f;
    sceVu0ApplyMatrix(v, tmp, v);
    z = atan2f(v[1], v[0]);
    dirc[0] = 0.0f;
    dirc[1] = 0.0f;
    dirc[2] = z;
    dirc[3] = 0.0f;
}

// Inferred inline editing APIs. Names are ours.
static inline int TakeGimmickPosition(DUNGEON* d, int type)
{
    int i;

    for (i = 0; i < 750; i++) {
        if (d->gimPos[i].type == type) {
            d->gimPos[i].type = -1;
            return i;
        }
    }
    return -1;
}

static inline ROOMDATA* FindEditRoom(EDITDUNGEON* edit, int floor, int block)
{
    int i;

    if (!edit) {
        return 0;
    }
    for (i = 0; i < edit->roomnum; i++) {
        if (floor == edit->roomname[i].floor && block == edit->roomname[i].index) {
            return &edit->roomname[i];
        }
    }
    return 0;
}

// Inferred inline; the name is ours.
static inline int ToDigit(int n)
{
    return n + '0';
}

// Item code of an edit gimmick: type in the high half, a number below 256 in the low byte. Inferred inline; the name is ours.
static inline int ItemCodeFromGimmickFlag(int flag)
{
    int c0;
    int c1;
    int type;
    int num;

    type = flag >> 16;
    num = flag & 0xFF;
    c0 = num - num % 100;
    c0 = c0 / 100 + '0';
    c1 = num - num % 10;
    c1 = c1 / 10 + '0';
    num %= 10;
    num = ToDigit(num);
    return ccGetItemEditCode((type << 24) | (c0 << 16) | (c1 << 8) | num);
}

static inline int ItemCodeFromEditID(int id)
{
    int c0;
    int c1;
    int c2;
    int type;
    int num;

    type = id >> 16;
    num = id - (type << 16);
    c0 = num / 100 + '0';
    num %= 100;
    c1 = num / 10 + '0';
    c2 = num % 10 + '0';
    return ccGetItemEditCode((type << 24) | (c0 << 16) | (c1 << 8) | c2);
}

// Inferred inline position API. The name is ours.
static inline void CopyWorldPosition(ccCoord* coord, float* p)
{
    coord->UpdateLWMatrix();
    sceVu0CopyVector(p, coord->lwMatrix[3]);
}

// Inferred inline clump palette API. The name is ours.
static inline void ChangeDungeonClut(DUNGEON* dungeon, ccClump* clump)
{
    int i;

    if ((dungeon->type == 8 || dungeon->type == 9) && worldman->GetBG()) {
        for (i = 0; i < 64; i++) {
            if (!dungeon->clut0[i]) {
                break;
            }
            clump->ChangeClut(dungeon->clut1[i], dungeon->clut0[i]);
        }
    }
}

// Inferred inline animation palette API. The name is ours.
static inline void ChangeDungeonClut(DUNGEON* dungeon, ccAnm* anm)
{
    int i;

    if ((dungeon->type == 8 || dungeon->type == 9) && worldman->GetBG()) {
        for (i = 0; i < 64; i++) {
            if (!dungeon->clut0[i]) {
                break;
            }
            anm->ChangeClut(dungeon->clut1[i], dungeon->clut0[i]);
        }
    }
}

// Inferred inline lookup API. The name is ours.
static inline int EventRoomType(EDITDUNGEON* edit, int floor, int block)
{
    int i;

    if (!edit) {
        return 0;
    }
    for (i = 0; i < edit->roomnum; i++) {
        if (edit->roomname[i].type >= 16 && floor == edit->roomname[i].floor && block == edit->roomname[i].index) {
            return edit->roomname[i].type;
        }
    }
    return 0;
}

// VU0 conversion to signed 12-bit fixed point, shared with the town renderers.
inline long Ftoi12(float f)
{
    long fixed_point;

    __asm__ volatile("qmtc2.ni %1, $vf1; vftoi12.x $vf1, $vf1; qmfc2.ni %0, $vf1; dsll32 %0, %0, 0; dsra32 %0, %0, 0" : "=r"(fixed_point) : "r"(f));
    return fixed_point;
}

inline void SetUVOf(ccAnm* a, float u, float v, int n)
{
    unsigned short iu = Ftoi12(u);
    unsigned short iv = Ftoi12(v);

    a->SetUV(iu, iv, 0, n);
}

// The room-object name tables are still assembly fallbacks; their placeholders are byte arrays.
extern const unsigned char lroom_obj_info40[];
extern const unsigned char lroom_obj_info41[];
extern const unsigned char lroom_obj_info42[];
extern const unsigned char lroom_obj_info43[];
extern const unsigned char lroom_obj_info44[];
extern const unsigned char lroom_obj_info45[];
extern const unsigned char lroom_obj_info46[];
extern const unsigned char lroom_obj_info40_2[];
extern const unsigned char lroom_obj_info41_2[];
extern const unsigned char lroom_obj_info42_2[];
extern const unsigned char lroom_obj_info43_2[];
extern const unsigned char lroom_obj_info44_2[];
extern const unsigned char lroom_obj_infoA0[];
extern const unsigned char lroom_obj_infoA1[];
extern const unsigned char lroom_obj_infoA2[];
extern const unsigned char lroom_obj_infoA3[];
extern const unsigned char lroom_obj_infoA4[];
extern const unsigned char lroom_obj_infoA5[];
extern const unsigned char lroom_obj_infoA6[];
extern const unsigned char lroom_obj_infoA0_2[];
extern const unsigned char lroom_obj_infoA1_2[];
extern const unsigned char lroom_obj_infoA2_2[];
extern const unsigned char lroom_obj_infoA3_2[];
extern const unsigned char lroom_obj_infoA4_2[];
extern const unsigned char lroom_obj_infoB0[];
extern const unsigned char lroom_obj_infoB1[];
extern const unsigned char lroom_obj_infoB2[];
extern const unsigned char lroom_obj_infoB3[];
extern const unsigned char lroom_obj_infoB4[];
extern const unsigned char lroom_obj_infoB5[];
extern const unsigned char lroom_obj_infoB6[];
extern const unsigned char lroom_obj_infoB0_2[];
extern const unsigned char lroom_obj_infoB1_2[];
extern const unsigned char lroom_obj_infoB2_2[];
extern const unsigned char lroom_obj_infoB3_2[];
extern const unsigned char lroom_obj_infoB4_2[];
extern const unsigned char lroom_obj_infoC0[];
extern const unsigned char lroom_obj_infoC1[];
extern const unsigned char lroom_obj_infoC2[];
extern const unsigned char lroom_obj_infoC3[];
extern const unsigned char lroom_obj_infoC4[];
extern const unsigned char lroom_obj_infoC5[];
extern const unsigned char lroom_obj_infoC6[];
extern const unsigned char lroom_obj_infoC0_2[];
extern const unsigned char lroom_obj_infoC1_2[];
extern const unsigned char lroom_obj_infoC2_2[];
extern const unsigned char lroom_obj_infoC3_2[];
extern const unsigned char lroom_obj_infoC4_2[];
extern const unsigned char lroom_obj_infoE0[];
extern const unsigned char lroom_obj_infoE1[];
extern const unsigned char lroom_obj_infoE2[];
extern const unsigned char lroom_obj_infoE3[];
extern const unsigned char lroom_obj_infoE4[];
extern const unsigned char lroom_obj_infoE5[];
extern const unsigned char lroom_obj_infoE6[];
extern const unsigned char lroom_obj_infoE01[];
extern const unsigned char lroom_obj_infoE11[];
extern const unsigned char lroom_obj_infoE21[];
extern const unsigned char lroom_obj_infoE31[];
extern const unsigned char lroom_obj_infoE41[];
extern const unsigned char lroom_obj_infoE51[];
extern const unsigned char lroom_obj_infoE61[];
extern const unsigned char lroom_obj_infoE02[];
extern const unsigned char lroom_obj_infoE12[];
extern const unsigned char lroom_obj_infoE22[];
extern const unsigned char lroom_obj_infoE32[];
extern const unsigned char lroom_obj_infoE42[];
extern const unsigned char lroom_obj_infoE52[];
extern const unsigned char lroom_obj_infoE62[];
extern const unsigned char lroom_obj_infoE04[];
extern const unsigned char lroom_obj_infoE14[];
extern const unsigned char lroom_obj_infoE24[];
extern const unsigned char lroom_obj_infoE34[];
extern const unsigned char lroom_obj_infoE44[];
extern const unsigned char lroom_obj_infoE54[];
extern const unsigned char lroom_obj_infoE64[];
extern const unsigned char lroom_obj_infoX0[];
extern const unsigned char lroom_obj_infoX1[];
extern const unsigned char lroom_obj_infoX2[];
extern const unsigned char lroom_obj_infoX3[];
extern const unsigned char lroom_obj_infoX4[];
extern const unsigned char lroom_obj_infoX5[];
extern const unsigned char lroom_obj_infoX6[];
extern const unsigned char mroom_obj_info40[];
extern const unsigned char mroom_obj_info41[];
extern const unsigned char mroom_obj_info42[];
extern const unsigned char mroom_obj_info43[];
extern const unsigned char mroom_obj_info44[];
extern const unsigned char mroom_obj_info45[];
extern const unsigned char mroom_obj_info46[];
extern const unsigned char mroom_obj_infoA0[];
extern const unsigned char mroom_obj_infoA1[];
extern const unsigned char mroom_obj_infoA2[];
extern const unsigned char mroom_obj_infoA3[];
extern const unsigned char mroom_obj_infoA4[];
extern const unsigned char mroom_obj_infoA5[];
extern const unsigned char mroom_obj_infoA6[];
extern const unsigned char mroom_obj_infoB0[];
extern const unsigned char mroom_obj_infoB1[];
extern const unsigned char mroom_obj_infoB2[];
extern const unsigned char mroom_obj_infoB3[];
extern const unsigned char mroom_obj_infoB4[];
extern const unsigned char mroom_obj_infoB5[];
extern const unsigned char mroom_obj_infoB6[];
extern const unsigned char mroom_obj_infoC0[];
extern const unsigned char mroom_obj_infoC1[];
extern const unsigned char mroom_obj_infoC2[];
extern const unsigned char mroom_obj_infoC3[];
extern const unsigned char mroom_obj_infoC4[];
extern const unsigned char mroom_obj_infoC5[];
extern const unsigned char mroom_obj_infoC6[];
extern const unsigned char mroom_obj_infoE0[];
extern const unsigned char mroom_obj_infoE1[];
extern const unsigned char mroom_obj_infoE2[];
extern const unsigned char mroom_obj_infoE3[];
extern const unsigned char mroom_obj_infoE4[];
extern const unsigned char mroom_obj_infoE5[];
extern const unsigned char mroom_obj_infoE6[];
extern const unsigned char mroom_obj_infoE01[];
extern const unsigned char mroom_obj_infoE11[];
extern const unsigned char mroom_obj_infoE21[];
extern const unsigned char mroom_obj_infoE31[];
extern const unsigned char mroom_obj_infoE41[];
extern const unsigned char mroom_obj_infoE51[];
extern const unsigned char mroom_obj_infoE61[];
extern const unsigned char mroom_obj_infoE02[];
extern const unsigned char mroom_obj_infoE12[];
extern const unsigned char mroom_obj_infoE22[];
extern const unsigned char mroom_obj_infoE32[];
extern const unsigned char mroom_obj_infoE42[];
extern const unsigned char mroom_obj_infoE52[];
extern const unsigned char mroom_obj_infoE62[];
extern const unsigned char mroom_obj_infoE04[];
extern const unsigned char mroom_obj_infoE14[];
extern const unsigned char mroom_obj_infoE24[];
extern const unsigned char mroom_obj_infoE34[];
extern const unsigned char mroom_obj_infoE44[];
extern const unsigned char mroom_obj_infoE54[];
extern const unsigned char mroom_obj_infoE64[];
extern const unsigned char mroom_obj_infoX0[];
extern const unsigned char mroom_obj_infoX1[];
extern const unsigned char mroom_obj_infoX2[];
extern const unsigned char mroom_obj_infoX3[];
extern const unsigned char mroom_obj_infoX4[];
extern const unsigned char mroom_obj_infoX5[];
extern const unsigned char mroom_obj_infoX6[];
extern const unsigned char sroom_obj_info40[];
extern const unsigned char sroom_obj_info41[];
extern const unsigned char sroom_obj_info42[];
extern const unsigned char sroom_obj_info43[];
extern const unsigned char sroom_obj_info44[];
extern const unsigned char sroom_obj_info45[];
extern const unsigned char sroom_obj_info46[];
extern const unsigned char sroom_obj_infoA0[];
extern const unsigned char sroom_obj_infoA1[];
extern const unsigned char sroom_obj_infoA2[];
extern const unsigned char sroom_obj_infoA3[];
extern const unsigned char sroom_obj_infoA4[];
extern const unsigned char sroom_obj_infoA5[];
extern const unsigned char sroom_obj_infoA6[];
extern const unsigned char sroom_obj_infoB0[];
extern const unsigned char sroom_obj_infoB1[];
extern const unsigned char sroom_obj_infoB2[];
extern const unsigned char sroom_obj_infoB3[];
extern const unsigned char sroom_obj_infoB4[];
extern const unsigned char sroom_obj_infoB5[];
extern const unsigned char sroom_obj_infoB6[];
extern const unsigned char sroom_obj_infoC0[];
extern const unsigned char sroom_obj_infoC1[];
extern const unsigned char sroom_obj_infoC2[];
extern const unsigned char sroom_obj_infoC3[];
extern const unsigned char sroom_obj_infoC4[];
extern const unsigned char sroom_obj_infoC5[];
extern const unsigned char sroom_obj_infoC6[];
extern const unsigned char sroom_obj_infoE0[];
extern const unsigned char sroom_obj_infoE1[];
extern const unsigned char sroom_obj_infoE2[];
extern const unsigned char sroom_obj_infoE3[];
extern const unsigned char sroom_obj_infoE4[];
extern const unsigned char sroom_obj_infoE5[];
extern const unsigned char sroom_obj_infoE6[];
extern const unsigned char sroom_obj_infoE01[];
extern const unsigned char sroom_obj_infoE11[];
extern const unsigned char sroom_obj_infoE21[];
extern const unsigned char sroom_obj_infoE31[];
extern const unsigned char sroom_obj_infoE41[];
extern const unsigned char sroom_obj_infoE51[];
extern const unsigned char sroom_obj_infoE61[];
extern const unsigned char sroom_obj_infoE02[];
extern const unsigned char sroom_obj_infoE12[];
extern const unsigned char sroom_obj_infoE22[];
extern const unsigned char sroom_obj_infoE32[];
extern const unsigned char sroom_obj_infoE42[];
extern const unsigned char sroom_obj_infoE52[];
extern const unsigned char sroom_obj_infoE62[];
extern const unsigned char sroom_obj_infoE04[];
extern const unsigned char sroom_obj_infoE14[];
extern const unsigned char sroom_obj_infoE24[];
extern const unsigned char sroom_obj_infoE34[];
extern const unsigned char sroom_obj_infoE44[];
extern const unsigned char sroom_obj_infoE54[];
extern const unsigned char sroom_obj_infoE64[];
extern const unsigned char sroom_obj_infoX0[];
extern const unsigned char sroom_obj_infoX1[];
extern const unsigned char sroom_obj_infoX2[];
extern const unsigned char sroom_obj_infoX3[];
extern const unsigned char sroom_obj_infoX4[];
extern const unsigned char sroom_obj_infoX5[];
extern const unsigned char sroom_obj_infoX6[];
extern ROOM_INFO lroom_info4[23];
extern ROOM_INFO lroom_info4_2[23];
extern ROOM_INFO lroom_infoA[23];
extern ROOM_INFO lroom_infoA_2[23];
extern ROOM_INFO lroom_infoB[23];
extern ROOM_INFO lroom_infoB_2[23];
extern ROOM_INFO lroom_infoC[23];
extern ROOM_INFO lroom_infoC_2[23];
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

extern char* DungeonName[20];
extern char* DungeonName2[20];
extern ccLayer* fontLayer;
extern ccChunkIndex nullTexIndex;
extern ccChunkIndex nullClutIndex;
extern float dungeonFog[36];
extern float dungeonFog_TEX[36];
extern float dungeonFog_C1[36];
extern float dungeonFog_C2[36];
extern float dungeonFog_TEX_C1[36];
extern float dungeonFog_TEX_C2[36];
extern float dungeonFog_hacked[36];
extern float dungeonFog_hacked_C1[36];
extern float dungeonFog_hacked_C2[36];
extern float dungeonFog_hacked_TEX[36];
extern float dungeonFog_hacked_TEX_C1[36];
extern float dungeonFog_hacked_TEX_C2[36];
extern float dungeonFog_forest[36];
extern const unsigned char D0001_gim[];
extern const unsigned char D0001_room[];
extern const unsigned char D0021_gim[];
extern const unsigned char D0021_room[];
extern const unsigned char D0031_gim[];
extern const unsigned char D0031_room[];
extern const unsigned char D0041_gim[];
extern const unsigned char D0041_room[];
extern const unsigned char D0051_gim[];
extern const unsigned char D0051_room[];
extern const unsigned char D0061_gim[];
extern const unsigned char D0061_room[];
extern const unsigned char D0071_gim[];
extern const unsigned char D0071_room[];
extern const unsigned char D0081_gim[];
extern const unsigned char D0081_room[];
extern const unsigned char D0091_gim[];
extern const unsigned char D0091_room[];
extern const unsigned char D0101_gim[];
extern const unsigned char D0101_room[];
extern const unsigned char D0111_gim[];
extern const unsigned char D0111_room[];
extern const unsigned char D0121_gim[];
extern const unsigned char D0121_room[];
extern const unsigned char D0151_gim[];
extern const unsigned char D0151_room[];
extern const unsigned char D0161_gim[];
extern const unsigned char D0161_room[];
extern const unsigned char D0171_gim[];
extern const unsigned char D0171_room[];
extern const unsigned char D0181_gim[];
extern const unsigned char D0181_room[];
extern const unsigned char D0201_gim[];
extern const unsigned char D0201_room[];
extern const unsigned char D0211_gim[];
extern const unsigned char D0211_room[];
extern const unsigned char D0221_gim[];
extern const unsigned char D0221_room[];
extern const unsigned char D0241_gim[];
extern const unsigned char D0241_room[];
extern const unsigned char D0251_gim[];
extern const unsigned char D0251_room[];
extern const unsigned char D0261_gim[];
extern const unsigned char D0261_room[];
extern const unsigned char D0271_gim[];
extern const unsigned char D0271_room[];
extern const unsigned char D0291_gim[];
extern const unsigned char D0291_room[];
extern const unsigned char D0301_gim[];
extern const unsigned char D0301_room[];
extern const unsigned char D0311_gim[];
extern const unsigned char D0311_room[];
extern const unsigned char D0321_gim[];
extern const unsigned char D0321_room[];
extern const unsigned char D0331_gim[];
extern const unsigned char D0331_room[];
extern const unsigned char D0341_gim[];
extern const unsigned char D0341_room[];
extern const unsigned char D0351_gim[];
extern const unsigned char D0351_room[];
extern const unsigned char D0361_gim[];
extern const unsigned char D0361_room[];
extern const unsigned char D0371_gim[];
extern const unsigned char D0371_room[];
extern const unsigned char D0391_gim[];
extern const unsigned char D0391_room[];
extern const unsigned char D0401_gim[];
extern const unsigned char D0401_room[];
extern const unsigned char D0411_gim[];
extern const unsigned char D0411_room[];
extern const unsigned char D0421_gim[];
extern const unsigned char D0421_room[];
extern const unsigned char D0431_gim[];
extern const unsigned char D0431_room[];
extern const unsigned char D0441_gim[];
extern const unsigned char D0441_room[];
extern const unsigned char D0451_gim[];
extern const unsigned char D0451_room[];
extern const unsigned char D0461_gim[];
extern const unsigned char D0461_room[];
extern const unsigned char D0471_gim[];
extern const unsigned char D0471_room[];
extern const unsigned char D0481_gim[];
extern const unsigned char D0481_room[];
extern const unsigned char D0491_gim[];
extern const unsigned char D0491_room[];
extern const unsigned char D0501_gim[];
extern const unsigned char D0501_room[];
extern const unsigned char D0511_gim[];
extern const unsigned char D0511_room[];
extern const unsigned char D0521_gim[];
extern const unsigned char D0521_room[];
extern const unsigned char D0531_gim[];
extern const unsigned char D0531_room[];
extern const unsigned char D0541_gim[];
extern const unsigned char D0541_room[];
extern const unsigned char D0551_gim[];
extern const unsigned char D0551_room[];
extern const unsigned char D0561_gim[];
extern const unsigned char D0561_room[];
extern const unsigned char D0571_gim[];
extern const unsigned char D0571_room[];
extern const unsigned char D0591_gim[];
extern const unsigned char D0591_room[];
extern const unsigned char D0601_gim[];
extern const unsigned char D0601_room[];
extern const unsigned char D0611_gim[];
extern const unsigned char D0611_room[];
extern const unsigned char D0621_gim[];
extern const unsigned char D0621_room[];
extern const unsigned char D0631_gim[];
extern const unsigned char D0631_room[];
extern const unsigned char D0641_gim[];
extern const unsigned char D0641_room[];
extern const unsigned char D0651_gim[];
extern const unsigned char D0651_room[];
extern const unsigned char D0661_gim[];
extern const unsigned char D0661_room[];
extern const unsigned char D0671_gim[];
extern const unsigned char D0671_room[];
extern const unsigned char D0681_gim[];
extern const unsigned char D0681_room[];
extern const unsigned char D0691_gim[];
extern const unsigned char D0691_room[];
extern const unsigned char D0701_gim[];
extern const unsigned char D0701_room[];
extern const unsigned char D0711_gim[];
extern const unsigned char D0711_room[];
extern const unsigned char D0721_gim[];
extern const unsigned char D0721_room[];
extern const unsigned char D0731_gim[];
extern const unsigned char D0731_room[];
extern const unsigned char D0741_gim[];
extern const unsigned char D0741_room[];
extern const unsigned char D0751_gim[];
extern const unsigned char D0751_room[];
extern const unsigned char D0761_gim[];
extern const unsigned char D0761_room[];
extern const unsigned char D0771_gim[];
extern const unsigned char D0771_room[];
extern const unsigned char D0781_gim[];
extern const unsigned char D0781_room[];
extern const unsigned char D0791_gim[];
extern const unsigned char D0791_room[];
extern const unsigned char D0801_gim[];
extern const unsigned char D0801_room[];
extern const unsigned char D0811_gim[];
extern const unsigned char D0811_room[];
extern const unsigned char D0821_gim[];
extern const unsigned char D0821_room[];
extern const unsigned char D0831_gim[];
extern const unsigned char D0831_room[];
extern const unsigned char D0841_gim[];
extern const unsigned char D0841_room[];
extern const unsigned char D0861_gim[];
extern const unsigned char D0861_room[];
extern const unsigned char D0871_gim[];
extern const unsigned char D0871_room[];
extern const unsigned char D0881_gim[];
extern const unsigned char D0881_room[];
extern const unsigned char D0891_gim[];
extern const unsigned char D0891_room[];
extern const unsigned char D120_gim[];
extern const unsigned char D120_room[];
extern const unsigned char D121_gim[];
extern const unsigned char D121_room[];
extern const unsigned char D122_gim[];
extern const unsigned char D122_room[];
extern const unsigned char D123_gim[];
extern const unsigned char D123_room[];
extern const unsigned char D124_gim[];
extern const unsigned char D124_room[];
extern const unsigned char D125_gim[];
extern const unsigned char D125_room[];
extern EDITDUNGEON EditDungeon[88];
extern const unsigned char lit1434_6F8320[];
extern const unsigned char lit1435_6F8328[];
extern const unsigned char lit1436_6F8330[];
extern const unsigned char lit1437_6F8338[];
extern const unsigned char lit1438_6F8340[];
extern const unsigned char lit1439_6F8348[];
extern const unsigned char lit1440_6F8350[];
extern const unsigned char lit1441_6F8358[];
extern const unsigned char lit1442_6F8360[];
extern const unsigned char lit1443_6F8368[];
extern char* levelstr[10];

INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", sroom_obj_infoA0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", sroom_obj_infoA1);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", sroom_obj_infoA2);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", sroom_obj_infoA3);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", sroom_obj_infoA4);
INCLUDE_RODATA("asm/main/nonmatchings/source/dungeon", sroom_obj_infoA5);
INCLUDE_RODATA("asm/main/nonmatchings/source/dungeon", sroom_obj_infoA6);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", mroom_obj_infoA0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", mroom_obj_infoA1);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", mroom_obj_infoA2);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", mroom_obj_infoA3);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", mroom_obj_infoA4);
INCLUDE_RODATA("asm/main/nonmatchings/source/dungeon", mroom_obj_infoA5);
INCLUDE_RODATA("asm/main/nonmatchings/source/dungeon", mroom_obj_infoA6);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lroom_obj_infoA0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lroom_obj_infoA1);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lroom_obj_infoA2);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lroom_obj_infoA3);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lroom_obj_infoA4);
INCLUDE_RODATA("asm/main/nonmatchings/source/dungeon", lroom_obj_infoA5);
INCLUDE_RODATA("asm/main/nonmatchings/source/dungeon", lroom_obj_infoA6);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lroom_obj_infoA0_2);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lroom_obj_infoA1_2);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lroom_obj_infoA2_2);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lroom_obj_infoA3_2);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lroom_obj_infoA4_2);
ROOM_INFO sroom_infoA[23] = {
    { (char**)sroom_obj_infoA0, 5, 1, 3.1415927f },
    { (char**)sroom_obj_infoA0, 5, 2, 0.0f },
    { (char**)sroom_obj_infoA0, 5, 8, -1.5707964f },
    { (char**)sroom_obj_infoA0, 5, 4, 1.5707964f },
    { (char**)sroom_obj_infoA1, 5, 3, 0.0f },
    { (char**)sroom_obj_infoA1, 5, 12, 1.5707964f },
    { (char**)sroom_obj_infoA2, 5, 9, -1.5707964f },
    { (char**)sroom_obj_infoA2, 5, 10, 0.0f },
    { (char**)sroom_obj_infoA2, 5, 6, 1.5707964f },
    { (char**)sroom_obj_infoA2, 5, 5, 3.1415927f },
    { (char**)sroom_obj_infoA3, 4, 11, 0.0f },
    { (char**)sroom_obj_infoA3, 4, 14, 1.5707964f },
    { (char**)sroom_obj_infoA3, 4, 7, 3.1415927f },
    { (char**)sroom_obj_infoA3, 4, 13, -1.5707964f },
    { (char**)sroom_obj_infoA4, 4, 15, 0.0f },
    { (char**)sroom_obj_infoA5, 1, 17, 3.1415927f },
    { (char**)sroom_obj_infoA5, 1, 18, 0.0f },
    { (char**)sroom_obj_infoA5, 1, 24, -1.5707964f },
    { (char**)sroom_obj_infoA5, 1, 20, 1.5707964f },
    { (char**)sroom_obj_infoA6, 1, 33, 3.1415927f },
    { (char**)sroom_obj_infoA6, 1, 34, 0.0f },
    { (char**)sroom_obj_infoA6, 1, 40, -1.5707964f },
    { (char**)sroom_obj_infoA6, 1, 36, 1.5707964f },
};
ROOM_INFO mroom_infoA[23] = {
    { (char**)mroom_obj_infoA0, 6, 1, 3.1415927f },
    { (char**)mroom_obj_infoA0, 6, 2, 0.0f },
    { (char**)mroom_obj_infoA0, 6, 8, -1.5707964f },
    { (char**)mroom_obj_infoA0, 6, 4, 1.5707964f },
    { (char**)mroom_obj_infoA1, 8, 3, 0.0f },
    { (char**)mroom_obj_infoA1, 8, 12, 1.5707964f },
    { (char**)mroom_obj_infoA2, 8, 9, -1.5707964f },
    { (char**)mroom_obj_infoA2, 8, 10, 0.0f },
    { (char**)mroom_obj_infoA2, 8, 6, 1.5707964f },
    { (char**)mroom_obj_infoA2, 8, 5, 3.1415927f },
    { (char**)mroom_obj_infoA3, 7, 11, 0.0f },
    { (char**)mroom_obj_infoA3, 7, 14, 1.5707964f },
    { (char**)mroom_obj_infoA3, 7, 7, 3.1415927f },
    { (char**)mroom_obj_infoA3, 7, 13, -1.5707964f },
    { (char**)mroom_obj_infoA4, 7, 15, 0.0f },
    { (char**)mroom_obj_infoA5, 1, 17, 3.1415927f },
    { (char**)mroom_obj_infoA5, 1, 18, 0.0f },
    { (char**)mroom_obj_infoA5, 1, 24, -1.5707964f },
    { (char**)mroom_obj_infoA5, 1, 20, 1.5707964f },
    { (char**)mroom_obj_infoA6, 1, 33, 3.1415927f },
    { (char**)mroom_obj_infoA6, 1, 34, 0.0f },
    { (char**)mroom_obj_infoA6, 1, 40, -1.5707964f },
    { (char**)mroom_obj_infoA6, 1, 36, 1.5707964f },
};
ROOM_INFO lroom_infoA[23] = {
    { (char**)lroom_obj_infoA0, 7, 1, 3.1415927f },
    { (char**)lroom_obj_infoA0, 7, 2, 0.0f },
    { (char**)lroom_obj_infoA0, 7, 8, -1.5707964f },
    { (char**)lroom_obj_infoA0, 7, 4, 1.5707964f },
    { (char**)lroom_obj_infoA1, 7, 3, 0.0f },
    { (char**)lroom_obj_infoA1, 7, 12, 1.5707964f },
    { (char**)lroom_obj_infoA2, 7, 9, -1.5707964f },
    { (char**)lroom_obj_infoA2, 7, 10, 0.0f },
    { (char**)lroom_obj_infoA2, 7, 6, 1.5707964f },
    { (char**)lroom_obj_infoA2, 7, 5, 3.1415927f },
    { (char**)lroom_obj_infoA3, 6, 11, 0.0f },
    { (char**)lroom_obj_infoA3, 6, 14, 1.5707964f },
    { (char**)lroom_obj_infoA3, 6, 7, 3.1415927f },
    { (char**)lroom_obj_infoA3, 6, 13, -1.5707964f },
    { (char**)lroom_obj_infoA4, 6, 15, 0.0f },
    { (char**)lroom_obj_infoA5, 1, 17, 3.1415927f },
    { (char**)lroom_obj_infoA5, 1, 18, 0.0f },
    { (char**)lroom_obj_infoA5, 1, 24, -1.5707964f },
    { (char**)lroom_obj_infoA5, 1, 20, 1.5707964f },
    { (char**)lroom_obj_infoA6, 1, 33, 3.1415927f },
    { (char**)lroom_obj_infoA6, 1, 34, 0.0f },
    { (char**)lroom_obj_infoA6, 1, 40, -1.5707964f },
    { (char**)lroom_obj_infoA6, 1, 36, 1.5707964f },
};
ROOM_INFO lroom_infoA_2[23] = {
    { (char**)lroom_obj_infoA0_2, 7, 1, 3.1415927f },
    { (char**)lroom_obj_infoA0_2, 7, 2, 0.0f },
    { (char**)lroom_obj_infoA0_2, 7, 8, -1.5707964f },
    { (char**)lroom_obj_infoA0_2, 7, 4, 1.5707964f },
    { (char**)lroom_obj_infoA1_2, 10, 3, 0.0f },
    { (char**)lroom_obj_infoA1_2, 10, 12, 1.5707964f },
    { (char**)lroom_obj_infoA2_2, 11, 9, -1.5707964f },
    { (char**)lroom_obj_infoA2_2, 11, 10, 0.0f },
    { (char**)lroom_obj_infoA2_2, 11, 6, 1.5707964f },
    { (char**)lroom_obj_infoA2_2, 11, 5, 3.1415927f },
    { (char**)lroom_obj_infoA3_2, 11, 11, 0.0f },
    { (char**)lroom_obj_infoA3_2, 11, 14, 1.5707964f },
    { (char**)lroom_obj_infoA3_2, 11, 7, 3.1415927f },
    { (char**)lroom_obj_infoA3_2, 11, 13, -1.5707964f },
    { (char**)lroom_obj_infoA4_2, 10, 15, 0.0f },
    { (char**)lroom_obj_infoA5, 1, 17, 3.1415927f },
    { (char**)lroom_obj_infoA5, 1, 18, 0.0f },
    { (char**)lroom_obj_infoA5, 1, 24, -1.5707964f },
    { (char**)lroom_obj_infoA5, 1, 20, 1.5707964f },
    { (char**)lroom_obj_infoA6, 1, 33, 3.1415927f },
    { (char**)lroom_obj_infoA6, 1, 34, 0.0f },
    { (char**)lroom_obj_infoA6, 1, 40, -1.5707964f },
    { (char**)lroom_obj_infoA6, 1, 36, 1.5707964f },
};
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", sroom_obj_infoB0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", sroom_obj_infoB1);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", sroom_obj_infoB2);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", sroom_obj_infoB3);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", sroom_obj_infoB4);
INCLUDE_RODATA("asm/main/nonmatchings/source/dungeon", sroom_obj_infoB5);
INCLUDE_RODATA("asm/main/nonmatchings/source/dungeon", sroom_obj_infoB6);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", mroom_obj_infoB0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", mroom_obj_infoB1);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", mroom_obj_infoB2);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", mroom_obj_infoB3);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", mroom_obj_infoB4);
INCLUDE_RODATA("asm/main/nonmatchings/source/dungeon", mroom_obj_infoB5);
INCLUDE_RODATA("asm/main/nonmatchings/source/dungeon", mroom_obj_infoB6);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lroom_obj_infoB0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lroom_obj_infoB1);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lroom_obj_infoB2);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lroom_obj_infoB3);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lroom_obj_infoB4);
INCLUDE_RODATA("asm/main/nonmatchings/source/dungeon", lroom_obj_infoB5);
INCLUDE_RODATA("asm/main/nonmatchings/source/dungeon", lroom_obj_infoB6);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lroom_obj_infoB0_2);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lroom_obj_infoB1_2);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lroom_obj_infoB2_2);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lroom_obj_infoB3_2);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lroom_obj_infoB4_2);
ROOM_INFO sroom_infoB[23] = {
    { (char**)sroom_obj_infoB0, 5, 1, 3.1415927f },
    { (char**)sroom_obj_infoB0, 5, 2, 0.0f },
    { (char**)sroom_obj_infoB0, 5, 8, -1.5707964f },
    { (char**)sroom_obj_infoB0, 5, 4, 1.5707964f },
    { (char**)sroom_obj_infoB1, 5, 3, 0.0f },
    { (char**)sroom_obj_infoB1, 5, 12, 1.5707964f },
    { (char**)sroom_obj_infoB2, 5, 9, -1.5707964f },
    { (char**)sroom_obj_infoB2, 5, 10, 0.0f },
    { (char**)sroom_obj_infoB2, 5, 6, 1.5707964f },
    { (char**)sroom_obj_infoB2, 5, 5, 3.1415927f },
    { (char**)sroom_obj_infoB3, 4, 11, 0.0f },
    { (char**)sroom_obj_infoB3, 4, 14, 1.5707964f },
    { (char**)sroom_obj_infoB3, 4, 7, 3.1415927f },
    { (char**)sroom_obj_infoB3, 4, 13, -1.5707964f },
    { (char**)sroom_obj_infoB4, 4, 15, 0.0f },
    { (char**)sroom_obj_infoB5, 1, 17, 3.1415927f },
    { (char**)sroom_obj_infoB5, 1, 18, 0.0f },
    { (char**)sroom_obj_infoB5, 1, 24, -1.5707964f },
    { (char**)sroom_obj_infoB5, 1, 20, 1.5707964f },
    { (char**)sroom_obj_infoB6, 1, 33, 3.1415927f },
    { (char**)sroom_obj_infoB6, 1, 34, 0.0f },
    { (char**)sroom_obj_infoB6, 1, 40, -1.5707964f },
    { (char**)sroom_obj_infoB6, 1, 36, 1.5707964f },
};
ROOM_INFO mroom_infoB[23] = {
    { (char**)mroom_obj_infoB0, 6, 1, 3.1415927f },
    { (char**)mroom_obj_infoB0, 6, 2, 0.0f },
    { (char**)mroom_obj_infoB0, 6, 8, -1.5707964f },
    { (char**)mroom_obj_infoB0, 6, 4, 1.5707964f },
    { (char**)mroom_obj_infoB1, 8, 3, 0.0f },
    { (char**)mroom_obj_infoB1, 8, 12, 1.5707964f },
    { (char**)mroom_obj_infoB2, 8, 9, -1.5707964f },
    { (char**)mroom_obj_infoB2, 8, 10, 0.0f },
    { (char**)mroom_obj_infoB2, 8, 6, 1.5707964f },
    { (char**)mroom_obj_infoB2, 8, 5, 3.1415927f },
    { (char**)mroom_obj_infoB3, 7, 11, 0.0f },
    { (char**)mroom_obj_infoB3, 7, 14, 1.5707964f },
    { (char**)mroom_obj_infoB3, 7, 7, 3.1415927f },
    { (char**)mroom_obj_infoB3, 7, 13, -1.5707964f },
    { (char**)mroom_obj_infoB4, 7, 15, 0.0f },
    { (char**)mroom_obj_infoB5, 1, 17, 3.1415927f },
    { (char**)mroom_obj_infoB5, 1, 18, 0.0f },
    { (char**)mroom_obj_infoB5, 1, 24, -1.5707964f },
    { (char**)mroom_obj_infoB5, 1, 20, 1.5707964f },
    { (char**)mroom_obj_infoB6, 1, 33, 3.1415927f },
    { (char**)mroom_obj_infoB6, 1, 34, 0.0f },
    { (char**)mroom_obj_infoB6, 1, 40, -1.5707964f },
    { (char**)mroom_obj_infoB6, 1, 36, 1.5707964f },
};
ROOM_INFO lroom_infoB[23] = {
    { (char**)lroom_obj_infoB0, 7, 1, 3.1415927f },
    { (char**)lroom_obj_infoB0, 7, 2, 0.0f },
    { (char**)lroom_obj_infoB0, 7, 8, -1.5707964f },
    { (char**)lroom_obj_infoB0, 7, 4, 1.5707964f },
    { (char**)lroom_obj_infoB1, 7, 3, 0.0f },
    { (char**)lroom_obj_infoB1, 7, 12, 1.5707964f },
    { (char**)lroom_obj_infoB2, 7, 9, -1.5707964f },
    { (char**)lroom_obj_infoB2, 7, 10, 0.0f },
    { (char**)lroom_obj_infoB2, 7, 6, 1.5707964f },
    { (char**)lroom_obj_infoB2, 7, 5, 3.1415927f },
    { (char**)lroom_obj_infoB3, 6, 11, 0.0f },
    { (char**)lroom_obj_infoB3, 6, 14, 1.5707964f },
    { (char**)lroom_obj_infoB3, 6, 7, 3.1415927f },
    { (char**)lroom_obj_infoB3, 6, 13, -1.5707964f },
    { (char**)lroom_obj_infoB4, 6, 15, 0.0f },
    { (char**)lroom_obj_infoB5, 1, 17, 3.1415927f },
    { (char**)lroom_obj_infoB5, 1, 18, 0.0f },
    { (char**)lroom_obj_infoB5, 1, 24, -1.5707964f },
    { (char**)lroom_obj_infoB5, 1, 20, 1.5707964f },
    { (char**)lroom_obj_infoB6, 1, 33, 3.1415927f },
    { (char**)lroom_obj_infoB6, 1, 34, 0.0f },
    { (char**)lroom_obj_infoB6, 1, 40, -1.5707964f },
    { (char**)lroom_obj_infoB6, 1, 36, 1.5707964f },
};
ROOM_INFO lroom_infoB_2[23] = {
    { (char**)lroom_obj_infoB0_2, 12, 1, 3.1415927f },
    { (char**)lroom_obj_infoB0_2, 12, 2, 0.0f },
    { (char**)lroom_obj_infoB0_2, 12, 8, -1.5707964f },
    { (char**)lroom_obj_infoB0_2, 12, 4, 1.5707964f },
    { (char**)lroom_obj_infoB1_2, 10, 3, 0.0f },
    { (char**)lroom_obj_infoB1_2, 10, 12, 1.5707964f },
    { (char**)lroom_obj_infoB2_2, 16, 9, -1.5707964f },
    { (char**)lroom_obj_infoB2_2, 16, 10, 0.0f },
    { (char**)lroom_obj_infoB2_2, 16, 6, 1.5707964f },
    { (char**)lroom_obj_infoB2_2, 16, 5, 3.1415927f },
    { (char**)lroom_obj_infoB3_2, 11, 11, 0.0f },
    { (char**)lroom_obj_infoB3_2, 11, 14, 1.5707964f },
    { (char**)lroom_obj_infoB3_2, 11, 7, 3.1415927f },
    { (char**)lroom_obj_infoB3_2, 11, 13, -1.5707964f },
    { (char**)lroom_obj_infoB4_2, 10, 15, 0.0f },
    { (char**)lroom_obj_infoB5, 1, 17, 3.1415927f },
    { (char**)lroom_obj_infoB5, 1, 18, 0.0f },
    { (char**)lroom_obj_infoB5, 1, 24, -1.5707964f },
    { (char**)lroom_obj_infoB5, 1, 20, 1.5707964f },
    { (char**)lroom_obj_infoB6, 1, 33, 3.1415927f },
    { (char**)lroom_obj_infoB6, 1, 34, 0.0f },
    { (char**)lroom_obj_infoB6, 1, 40, -1.5707964f },
    { (char**)lroom_obj_infoB6, 1, 36, 1.5707964f },
};
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", sroom_obj_infoC0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", sroom_obj_infoC1);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", sroom_obj_infoC2);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", sroom_obj_infoC3);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", sroom_obj_infoC4);
INCLUDE_RODATA("asm/main/nonmatchings/source/dungeon", sroom_obj_infoC5);
INCLUDE_RODATA("asm/main/nonmatchings/source/dungeon", sroom_obj_infoC6);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", mroom_obj_infoC0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", mroom_obj_infoC1);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", mroom_obj_infoC2);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", mroom_obj_infoC3);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", mroom_obj_infoC4);
INCLUDE_RODATA("asm/main/nonmatchings/source/dungeon", mroom_obj_infoC5);
INCLUDE_RODATA("asm/main/nonmatchings/source/dungeon", mroom_obj_infoC6);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lroom_obj_infoC0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lroom_obj_infoC1);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lroom_obj_infoC2);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lroom_obj_infoC3);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lroom_obj_infoC4);
INCLUDE_RODATA("asm/main/nonmatchings/source/dungeon", lroom_obj_infoC5);
INCLUDE_RODATA("asm/main/nonmatchings/source/dungeon", lroom_obj_infoC6);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lroom_obj_infoC0_2);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lroom_obj_infoC1_2);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lroom_obj_infoC2_2);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lroom_obj_infoC3_2);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lroom_obj_infoC4_2);
ROOM_INFO sroom_infoC[23] = {
    { (char**)sroom_obj_infoC0, 5, 1, 3.1415927f },
    { (char**)sroom_obj_infoC0, 5, 2, 0.0f },
    { (char**)sroom_obj_infoC0, 5, 8, -1.5707964f },
    { (char**)sroom_obj_infoC0, 5, 4, 1.5707964f },
    { (char**)sroom_obj_infoC1, 5, 3, 0.0f },
    { (char**)sroom_obj_infoC1, 5, 12, 1.5707964f },
    { (char**)sroom_obj_infoC2, 5, 9, -1.5707964f },
    { (char**)sroom_obj_infoC2, 5, 10, 0.0f },
    { (char**)sroom_obj_infoC2, 5, 6, 1.5707964f },
    { (char**)sroom_obj_infoC2, 5, 5, 3.1415927f },
    { (char**)sroom_obj_infoC3, 4, 11, 0.0f },
    { (char**)sroom_obj_infoC3, 4, 14, 1.5707964f },
    { (char**)sroom_obj_infoC3, 4, 7, 3.1415927f },
    { (char**)sroom_obj_infoC3, 4, 13, -1.5707964f },
    { (char**)sroom_obj_infoC4, 4, 15, 0.0f },
    { (char**)sroom_obj_infoC5, 1, 17, 3.1415927f },
    { (char**)sroom_obj_infoC5, 1, 18, 0.0f },
    { (char**)sroom_obj_infoC5, 1, 24, -1.5707964f },
    { (char**)sroom_obj_infoC5, 1, 20, 1.5707964f },
    { (char**)sroom_obj_infoC6, 1, 33, 3.1415927f },
    { (char**)sroom_obj_infoC6, 1, 34, 0.0f },
    { (char**)sroom_obj_infoC6, 1, 40, -1.5707964f },
    { (char**)sroom_obj_infoC6, 1, 36, 1.5707964f },
};
ROOM_INFO mroom_infoC[23] = {
    { (char**)mroom_obj_infoC0, 7, 1, 3.1415927f },
    { (char**)mroom_obj_infoC0, 7, 2, 0.0f },
    { (char**)mroom_obj_infoC0, 7, 8, -1.5707964f },
    { (char**)mroom_obj_infoC0, 7, 4, 1.5707964f },
    { (char**)mroom_obj_infoC1, 8, 3, 0.0f },
    { (char**)mroom_obj_infoC1, 8, 12, 1.5707964f },
    { (char**)mroom_obj_infoC2, 8, 9, -1.5707964f },
    { (char**)mroom_obj_infoC2, 8, 10, 0.0f },
    { (char**)mroom_obj_infoC2, 8, 6, 1.5707964f },
    { (char**)mroom_obj_infoC2, 8, 5, 3.1415927f },
    { (char**)mroom_obj_infoC3, 7, 11, 0.0f },
    { (char**)mroom_obj_infoC3, 7, 14, 1.5707964f },
    { (char**)mroom_obj_infoC3, 7, 7, 3.1415927f },
    { (char**)mroom_obj_infoC3, 7, 13, -1.5707964f },
    { (char**)mroom_obj_infoC4, 7, 15, 0.0f },
    { (char**)mroom_obj_infoC5, 1, 17, 3.1415927f },
    { (char**)mroom_obj_infoC5, 1, 18, 0.0f },
    { (char**)mroom_obj_infoC5, 1, 24, -1.5707964f },
    { (char**)mroom_obj_infoC5, 1, 20, 1.5707964f },
    { (char**)mroom_obj_infoC6, 1, 33, 3.1415927f },
    { (char**)mroom_obj_infoC6, 1, 34, 0.0f },
    { (char**)mroom_obj_infoC6, 1, 40, -1.5707964f },
    { (char**)mroom_obj_infoC6, 1, 36, 1.5707964f },
};
ROOM_INFO lroom_infoC[23] = {
    { (char**)lroom_obj_infoC0, 7, 1, 3.1415927f },
    { (char**)lroom_obj_infoC0, 7, 2, 0.0f },
    { (char**)lroom_obj_infoC0, 7, 8, -1.5707964f },
    { (char**)lroom_obj_infoC0, 7, 4, 1.5707964f },
    { (char**)lroom_obj_infoC1, 7, 3, 0.0f },
    { (char**)lroom_obj_infoC1, 7, 12, 1.5707964f },
    { (char**)lroom_obj_infoC2, 7, 9, -1.5707964f },
    { (char**)lroom_obj_infoC2, 7, 10, 0.0f },
    { (char**)lroom_obj_infoC2, 7, 6, 1.5707964f },
    { (char**)lroom_obj_infoC2, 7, 5, 3.1415927f },
    { (char**)lroom_obj_infoC3, 6, 11, 0.0f },
    { (char**)lroom_obj_infoC3, 6, 14, 1.5707964f },
    { (char**)lroom_obj_infoC3, 6, 7, 3.1415927f },
    { (char**)lroom_obj_infoC3, 6, 13, -1.5707964f },
    { (char**)lroom_obj_infoC4, 6, 15, 0.0f },
    { (char**)lroom_obj_infoC5, 1, 17, 3.1415927f },
    { (char**)lroom_obj_infoC5, 1, 18, 0.0f },
    { (char**)lroom_obj_infoC5, 1, 24, -1.5707964f },
    { (char**)lroom_obj_infoC5, 1, 20, 1.5707964f },
    { (char**)lroom_obj_infoC6, 1, 33, 3.1415927f },
    { (char**)lroom_obj_infoC6, 1, 34, 0.0f },
    { (char**)lroom_obj_infoC6, 1, 40, -1.5707964f },
    { (char**)lroom_obj_infoC6, 1, 36, 1.5707964f },
};
ROOM_INFO lroom_infoC_2[23] = {
    { (char**)lroom_obj_infoC0_2, 12, 1, 3.1415927f },
    { (char**)lroom_obj_infoC0_2, 12, 2, 0.0f },
    { (char**)lroom_obj_infoC0_2, 12, 8, -1.5707964f },
    { (char**)lroom_obj_infoC0_2, 12, 4, 1.5707964f },
    { (char**)lroom_obj_infoC1_2, 10, 3, 0.0f },
    { (char**)lroom_obj_infoC1_2, 10, 12, 1.5707964f },
    { (char**)lroom_obj_infoC2_2, 13, 9, -1.5707964f },
    { (char**)lroom_obj_infoC2_2, 13, 10, 0.0f },
    { (char**)lroom_obj_infoC2_2, 13, 6, 1.5707964f },
    { (char**)lroom_obj_infoC2_2, 13, 5, 3.1415927f },
    { (char**)lroom_obj_infoC3_2, 11, 11, 0.0f },
    { (char**)lroom_obj_infoC3_2, 11, 14, 1.5707964f },
    { (char**)lroom_obj_infoC3_2, 11, 7, 3.1415927f },
    { (char**)lroom_obj_infoC3_2, 11, 13, -1.5707964f },
    { (char**)lroom_obj_infoC4_2, 10, 15, 0.0f },
    { (char**)lroom_obj_infoC5, 1, 17, 3.1415927f },
    { (char**)lroom_obj_infoC5, 1, 18, 0.0f },
    { (char**)lroom_obj_infoC5, 1, 24, -1.5707964f },
    { (char**)lroom_obj_infoC5, 1, 20, 1.5707964f },
    { (char**)lroom_obj_infoC6, 1, 33, 3.1415927f },
    { (char**)lroom_obj_infoC6, 1, 34, 0.0f },
    { (char**)lroom_obj_infoC6, 1, 40, -1.5707964f },
    { (char**)lroom_obj_infoC6, 1, 36, 1.5707964f },
};
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", sroom_obj_infoX0);
INCLUDE_RODATA("asm/main/nonmatchings/source/dungeon", sroom_obj_infoX1);
INCLUDE_RODATA("asm/main/nonmatchings/source/dungeon", sroom_obj_infoX2);
INCLUDE_RODATA("asm/main/nonmatchings/source/dungeon", sroom_obj_infoX3);
INCLUDE_RODATA("asm/main/nonmatchings/source/dungeon", sroom_obj_infoX4);
INCLUDE_RODATA("asm/main/nonmatchings/source/dungeon", sroom_obj_infoX5);
INCLUDE_RODATA("asm/main/nonmatchings/source/dungeon", sroom_obj_infoX6);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", mroom_obj_infoX0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", mroom_obj_infoX1);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", mroom_obj_infoX2);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", mroom_obj_infoX3);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", mroom_obj_infoX4);
INCLUDE_RODATA("asm/main/nonmatchings/source/dungeon", mroom_obj_infoX5);
INCLUDE_RODATA("asm/main/nonmatchings/source/dungeon", mroom_obj_infoX6);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lroom_obj_infoX0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lroom_obj_infoX1);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lroom_obj_infoX2);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lroom_obj_infoX3);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lroom_obj_infoX4);
INCLUDE_RODATA("asm/main/nonmatchings/source/dungeon", lroom_obj_infoX5);
INCLUDE_RODATA("asm/main/nonmatchings/source/dungeon", lroom_obj_infoX6);
ROOM_INFO sroom_infoX[23] = {
    { (char**)sroom_obj_infoX0, 6, 1, 3.1415927f },
    { (char**)sroom_obj_infoX0, 6, 2, 0.0f },
    { (char**)sroom_obj_infoX0, 6, 8, -1.5707964f },
    { (char**)sroom_obj_infoX0, 6, 4, 1.5707964f },
    { (char**)sroom_obj_infoX1, 2, 3, 0.0f },
    { (char**)sroom_obj_infoX1, 2, 12, 1.5707964f },
    { (char**)sroom_obj_infoX2, 2, 9, -1.5707964f },
    { (char**)sroom_obj_infoX2, 2, 10, 0.0f },
    { (char**)sroom_obj_infoX2, 2, 6, 1.5707964f },
    { (char**)sroom_obj_infoX2, 2, 5, 3.1415927f },
    { (char**)sroom_obj_infoX3, 2, 11, 0.0f },
    { (char**)sroom_obj_infoX3, 2, 14, 1.5707964f },
    { (char**)sroom_obj_infoX3, 2, 7, 3.1415927f },
    { (char**)sroom_obj_infoX3, 2, 13, -1.5707964f },
    { (char**)sroom_obj_infoX4, 2, 15, 0.0f },
    { (char**)sroom_obj_infoX5, 1, 17, 3.1415927f },
    { (char**)sroom_obj_infoX5, 1, 18, 0.0f },
    { (char**)sroom_obj_infoX5, 1, 24, -1.5707964f },
    { (char**)sroom_obj_infoX5, 1, 20, 1.5707964f },
    { (char**)sroom_obj_infoX6, 1, 33, 3.1415927f },
    { (char**)sroom_obj_infoX6, 1, 34, 0.0f },
    { (char**)sroom_obj_infoX6, 1, 40, -1.5707964f },
    { (char**)sroom_obj_infoX6, 1, 36, 1.5707964f },
};
ROOM_INFO mroom_infoX[23] = {
    { (char**)mroom_obj_infoX0, 4, 1, 3.1415927f },
    { (char**)mroom_obj_infoX0, 4, 2, 0.0f },
    { (char**)mroom_obj_infoX0, 4, 8, -1.5707964f },
    { (char**)mroom_obj_infoX0, 4, 4, 1.5707964f },
    { (char**)mroom_obj_infoX1, 3, 3, 0.0f },
    { (char**)mroom_obj_infoX1, 3, 12, 1.5707964f },
    { (char**)mroom_obj_infoX2, 3, 9, -1.5707964f },
    { (char**)mroom_obj_infoX2, 3, 10, 0.0f },
    { (char**)mroom_obj_infoX2, 3, 6, 1.5707964f },
    { (char**)mroom_obj_infoX2, 3, 5, 3.1415927f },
    { (char**)mroom_obj_infoX3, 3, 11, 0.0f },
    { (char**)mroom_obj_infoX3, 3, 14, 1.5707964f },
    { (char**)mroom_obj_infoX3, 3, 7, 3.1415927f },
    { (char**)mroom_obj_infoX3, 3, 13, -1.5707964f },
    { (char**)mroom_obj_infoX4, 3, 15, 0.0f },
    { (char**)mroom_obj_infoX5, 1, 17, 3.1415927f },
    { (char**)mroom_obj_infoX5, 1, 18, 0.0f },
    { (char**)mroom_obj_infoX5, 1, 24, -1.5707964f },
    { (char**)mroom_obj_infoX5, 1, 20, 1.5707964f },
    { (char**)mroom_obj_infoX6, 1, 33, 3.1415927f },
    { (char**)mroom_obj_infoX6, 1, 34, 0.0f },
    { (char**)mroom_obj_infoX6, 1, 40, -1.5707964f },
    { (char**)mroom_obj_infoX6, 1, 36, 1.5707964f },
};
ROOM_INFO lroom_infoX[23] = {
    { (char**)lroom_obj_infoX0, 4, 1, 3.1415927f },
    { (char**)lroom_obj_infoX0, 4, 2, 0.0f },
    { (char**)lroom_obj_infoX0, 4, 8, -1.5707964f },
    { (char**)lroom_obj_infoX0, 4, 4, 1.5707964f },
    { (char**)lroom_obj_infoX1, 3, 3, 0.0f },
    { (char**)lroom_obj_infoX1, 3, 12, 1.5707964f },
    { (char**)lroom_obj_infoX2, 3, 9, -1.5707964f },
    { (char**)lroom_obj_infoX2, 3, 10, 0.0f },
    { (char**)lroom_obj_infoX2, 3, 6, 1.5707964f },
    { (char**)lroom_obj_infoX2, 3, 5, 3.1415927f },
    { (char**)lroom_obj_infoX3, 3, 11, 0.0f },
    { (char**)lroom_obj_infoX3, 3, 14, 1.5707964f },
    { (char**)lroom_obj_infoX3, 3, 7, 3.1415927f },
    { (char**)lroom_obj_infoX3, 3, 13, -1.5707964f },
    { (char**)lroom_obj_infoX4, 3, 15, 0.0f },
    { (char**)lroom_obj_infoX5, 1, 17, 3.1415927f },
    { (char**)lroom_obj_infoX5, 1, 18, 0.0f },
    { (char**)lroom_obj_infoX5, 1, 24, -1.5707964f },
    { (char**)lroom_obj_infoX5, 1, 20, 1.5707964f },
    { (char**)lroom_obj_infoX6, 1, 33, 3.1415927f },
    { (char**)lroom_obj_infoX6, 1, 34, 0.0f },
    { (char**)lroom_obj_infoX6, 1, 40, -1.5707964f },
    { (char**)lroom_obj_infoX6, 1, 36, 1.5707964f },
};
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", sroom_obj_info40);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", sroom_obj_info41);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", sroom_obj_info42);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", sroom_obj_info43);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", sroom_obj_info44);
INCLUDE_RODATA("asm/main/nonmatchings/source/dungeon", sroom_obj_info45);
INCLUDE_RODATA("asm/main/nonmatchings/source/dungeon", sroom_obj_info46);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", mroom_obj_info40);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", mroom_obj_info41);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", mroom_obj_info42);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", mroom_obj_info43);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", mroom_obj_info44);
INCLUDE_RODATA("asm/main/nonmatchings/source/dungeon", mroom_obj_info45);
INCLUDE_RODATA("asm/main/nonmatchings/source/dungeon", mroom_obj_info46);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lroom_obj_info40);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lroom_obj_info41);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lroom_obj_info42);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lroom_obj_info43);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lroom_obj_info44);
INCLUDE_RODATA("asm/main/nonmatchings/source/dungeon", lroom_obj_info45);
INCLUDE_RODATA("asm/main/nonmatchings/source/dungeon", lroom_obj_info46);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lroom_obj_info40_2);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lroom_obj_info41_2);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lroom_obj_info42_2);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lroom_obj_info43_2);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lroom_obj_info44_2);
ROOM_INFO sroom_info4[23] = {
    { (char**)sroom_obj_info40, 5, 1, 3.1415927f },
    { (char**)sroom_obj_info40, 5, 2, 0.0f },
    { (char**)sroom_obj_info40, 5, 8, -1.5707964f },
    { (char**)sroom_obj_info40, 5, 4, 1.5707964f },
    { (char**)sroom_obj_info41, 5, 3, 0.0f },
    { (char**)sroom_obj_info41, 5, 12, 1.5707964f },
    { (char**)sroom_obj_info42, 5, 9, -1.5707964f },
    { (char**)sroom_obj_info42, 5, 10, 0.0f },
    { (char**)sroom_obj_info42, 5, 6, 1.5707964f },
    { (char**)sroom_obj_info42, 5, 5, 3.1415927f },
    { (char**)sroom_obj_info43, 4, 11, 0.0f },
    { (char**)sroom_obj_info43, 4, 14, 1.5707964f },
    { (char**)sroom_obj_info43, 4, 7, 3.1415927f },
    { (char**)sroom_obj_info43, 4, 13, -1.5707964f },
    { (char**)sroom_obj_info44, 4, 15, 0.0f },
    { (char**)sroom_obj_info45, 1, 17, 3.1415927f },
    { (char**)sroom_obj_info45, 1, 18, 0.0f },
    { (char**)sroom_obj_info45, 1, 24, -1.5707964f },
    { (char**)sroom_obj_info45, 1, 20, 1.5707964f },
    { (char**)sroom_obj_info46, 1, 33, 3.1415927f },
    { (char**)sroom_obj_info46, 1, 34, 0.0f },
    { (char**)sroom_obj_info46, 1, 40, -1.5707964f },
    { (char**)sroom_obj_info46, 1, 36, 1.5707964f },
};
ROOM_INFO mroom_info4[23] = {
    { (char**)mroom_obj_info40, 7, 1, 3.1415927f },
    { (char**)mroom_obj_info40, 7, 2, 0.0f },
    { (char**)mroom_obj_info40, 7, 8, -1.5707964f },
    { (char**)mroom_obj_info40, 7, 4, 1.5707964f },
    { (char**)mroom_obj_info41, 8, 3, 0.0f },
    { (char**)mroom_obj_info41, 8, 12, 1.5707964f },
    { (char**)mroom_obj_info42, 8, 9, -1.5707964f },
    { (char**)mroom_obj_info42, 8, 10, 0.0f },
    { (char**)mroom_obj_info42, 8, 6, 1.5707964f },
    { (char**)mroom_obj_info42, 8, 5, 3.1415927f },
    { (char**)mroom_obj_info43, 7, 11, 0.0f },
    { (char**)mroom_obj_info43, 7, 14, 1.5707964f },
    { (char**)mroom_obj_info43, 7, 7, 3.1415927f },
    { (char**)mroom_obj_info43, 7, 13, -1.5707964f },
    { (char**)mroom_obj_info44, 7, 15, 0.0f },
    { (char**)mroom_obj_info45, 1, 17, 3.1415927f },
    { (char**)mroom_obj_info45, 1, 18, 0.0f },
    { (char**)mroom_obj_info45, 1, 24, -1.5707964f },
    { (char**)mroom_obj_info45, 1, 20, 1.5707964f },
    { (char**)mroom_obj_info46, 1, 33, 3.1415927f },
    { (char**)mroom_obj_info46, 1, 34, 0.0f },
    { (char**)mroom_obj_info46, 1, 40, -1.5707964f },
    { (char**)mroom_obj_info46, 1, 36, 1.5707964f },
};
ROOM_INFO lroom_info4[23] = {
    { (char**)lroom_obj_info40, 7, 1, 3.1415927f },
    { (char**)lroom_obj_info40, 7, 2, 0.0f },
    { (char**)lroom_obj_info40, 7, 8, -1.5707964f },
    { (char**)lroom_obj_info40, 7, 4, 1.5707964f },
    { (char**)lroom_obj_info41, 7, 3, 0.0f },
    { (char**)lroom_obj_info41, 7, 12, 1.5707964f },
    { (char**)lroom_obj_info42, 7, 9, -1.5707964f },
    { (char**)lroom_obj_info42, 7, 10, 0.0f },
    { (char**)lroom_obj_info42, 7, 6, 1.5707964f },
    { (char**)lroom_obj_info42, 7, 5, 3.1415927f },
    { (char**)lroom_obj_info43, 6, 11, 0.0f },
    { (char**)lroom_obj_info43, 6, 14, 1.5707964f },
    { (char**)lroom_obj_info43, 6, 7, 3.1415927f },
    { (char**)lroom_obj_info43, 6, 13, -1.5707964f },
    { (char**)lroom_obj_info44, 6, 15, 0.0f },
    { (char**)lroom_obj_info45, 1, 17, 3.1415927f },
    { (char**)lroom_obj_info45, 1, 18, 0.0f },
    { (char**)lroom_obj_info45, 1, 24, -1.5707964f },
    { (char**)lroom_obj_info45, 1, 20, 1.5707964f },
    { (char**)lroom_obj_info46, 1, 33, 3.1415927f },
    { (char**)lroom_obj_info46, 1, 34, 0.0f },
    { (char**)lroom_obj_info46, 1, 40, -1.5707964f },
    { (char**)lroom_obj_info46, 1, 36, 1.5707964f },
};
ROOM_INFO lroom_info4_2[23] = {
    { (char**)lroom_obj_info40_2, 12, 1, 3.1415927f },
    { (char**)lroom_obj_info40_2, 12, 2, 0.0f },
    { (char**)lroom_obj_info40_2, 12, 8, -1.5707964f },
    { (char**)lroom_obj_info40_2, 12, 4, 1.5707964f },
    { (char**)lroom_obj_info41_2, 10, 3, 0.0f },
    { (char**)lroom_obj_info41_2, 10, 12, 1.5707964f },
    { (char**)lroom_obj_info42_2, 13, 9, -1.5707964f },
    { (char**)lroom_obj_info42_2, 13, 10, 0.0f },
    { (char**)lroom_obj_info42_2, 13, 6, 1.5707964f },
    { (char**)lroom_obj_info42_2, 13, 5, 3.1415927f },
    { (char**)lroom_obj_info43_2, 11, 11, 0.0f },
    { (char**)lroom_obj_info43_2, 11, 14, 1.5707964f },
    { (char**)lroom_obj_info43_2, 11, 7, 3.1415927f },
    { (char**)lroom_obj_info43_2, 11, 13, -1.5707964f },
    { (char**)lroom_obj_info44_2, 10, 15, 0.0f },
    { (char**)lroom_obj_info45, 1, 17, 3.1415927f },
    { (char**)lroom_obj_info45, 1, 18, 0.0f },
    { (char**)lroom_obj_info45, 1, 24, -1.5707964f },
    { (char**)lroom_obj_info45, 1, 20, 1.5707964f },
    { (char**)lroom_obj_info46, 1, 33, 3.1415927f },
    { (char**)lroom_obj_info46, 1, 34, 0.0f },
    { (char**)lroom_obj_info46, 1, 40, -1.5707964f },
    { (char**)lroom_obj_info46, 1, 36, 1.5707964f },
};
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", sroom_obj_infoE0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", sroom_obj_infoE1);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", sroom_obj_infoE2);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", sroom_obj_infoE3);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", sroom_obj_infoE4);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", sroom_obj_infoE5);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", sroom_obj_infoE6);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", mroom_obj_infoE0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", mroom_obj_infoE1);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", mroom_obj_infoE2);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", mroom_obj_infoE3);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", mroom_obj_infoE4);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", mroom_obj_infoE5);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", mroom_obj_infoE6);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lroom_obj_infoE0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lroom_obj_infoE1);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lroom_obj_infoE2);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lroom_obj_infoE3);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lroom_obj_infoE4);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lroom_obj_infoE5);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lroom_obj_infoE6);
ROOM_INFO sroom_infoE0[23] = {
    { (char**)sroom_obj_infoE0, 6, 1, 3.1415927f },
    { (char**)sroom_obj_infoE0, 6, 2, 0.0f },
    { (char**)sroom_obj_infoE0, 6, 8, -1.5707964f },
    { (char**)sroom_obj_infoE0, 6, 4, 1.5707964f },
    { (char**)sroom_obj_infoE1, 6, 3, 0.0f },
    { (char**)sroom_obj_infoE1, 6, 12, 1.5707964f },
    { (char**)sroom_obj_infoE2, 6, 9, -1.5707964f },
    { (char**)sroom_obj_infoE2, 6, 10, 0.0f },
    { (char**)sroom_obj_infoE2, 6, 6, 1.5707964f },
    { (char**)sroom_obj_infoE2, 6, 5, 3.1415927f },
    { (char**)sroom_obj_infoE3, 6, 11, 0.0f },
    { (char**)sroom_obj_infoE3, 6, 14, 1.5707964f },
    { (char**)sroom_obj_infoE3, 6, 7, 3.1415927f },
    { (char**)sroom_obj_infoE3, 6, 13, -1.5707964f },
    { (char**)sroom_obj_infoE4, 6, 15, 0.0f },
    { (char**)sroom_obj_infoE5, 6, 17, 3.1415927f },
    { (char**)sroom_obj_infoE5, 6, 18, 0.0f },
    { (char**)sroom_obj_infoE5, 6, 24, -1.5707964f },
    { (char**)sroom_obj_infoE5, 6, 20, 1.5707964f },
    { (char**)sroom_obj_infoE6, 6, 33, 3.1415927f },
    { (char**)sroom_obj_infoE6, 6, 34, 0.0f },
    { (char**)sroom_obj_infoE6, 6, 40, -1.5707964f },
    { (char**)sroom_obj_infoE6, 6, 36, 1.5707964f },
};
ROOM_INFO mroom_infoE0[23] = {
    { (char**)mroom_obj_infoE0, 6, 1, 3.1415927f },
    { (char**)mroom_obj_infoE0, 6, 2, 0.0f },
    { (char**)mroom_obj_infoE0, 6, 8, -1.5707964f },
    { (char**)mroom_obj_infoE0, 6, 4, 1.5707964f },
    { (char**)mroom_obj_infoE1, 6, 3, 0.0f },
    { (char**)mroom_obj_infoE1, 6, 12, 1.5707964f },
    { (char**)mroom_obj_infoE2, 6, 9, -1.5707964f },
    { (char**)mroom_obj_infoE2, 6, 10, 0.0f },
    { (char**)mroom_obj_infoE2, 6, 6, 1.5707964f },
    { (char**)mroom_obj_infoE2, 6, 5, 3.1415927f },
    { (char**)mroom_obj_infoE3, 6, 11, 0.0f },
    { (char**)mroom_obj_infoE3, 6, 14, 1.5707964f },
    { (char**)mroom_obj_infoE3, 6, 7, 3.1415927f },
    { (char**)mroom_obj_infoE3, 6, 13, -1.5707964f },
    { (char**)mroom_obj_infoE4, 6, 15, 0.0f },
    { (char**)mroom_obj_infoE5, 6, 17, 3.1415927f },
    { (char**)mroom_obj_infoE5, 6, 18, 0.0f },
    { (char**)mroom_obj_infoE5, 6, 24, -1.5707964f },
    { (char**)mroom_obj_infoE5, 6, 20, 1.5707964f },
    { (char**)mroom_obj_infoE6, 6, 33, 3.1415927f },
    { (char**)mroom_obj_infoE6, 6, 34, 0.0f },
    { (char**)mroom_obj_infoE6, 6, 40, -1.5707964f },
    { (char**)mroom_obj_infoE6, 6, 36, 1.5707964f },
};
ROOM_INFO lroom_infoE0[23] = {
    { (char**)lroom_obj_infoE0, 6, 1, 3.1415927f },
    { (char**)lroom_obj_infoE0, 6, 2, 0.0f },
    { (char**)lroom_obj_infoE0, 6, 8, -1.5707964f },
    { (char**)lroom_obj_infoE0, 6, 4, 1.5707964f },
    { (char**)lroom_obj_infoE1, 6, 3, 0.0f },
    { (char**)lroom_obj_infoE1, 6, 12, 1.5707964f },
    { (char**)lroom_obj_infoE2, 6, 9, -1.5707964f },
    { (char**)lroom_obj_infoE2, 6, 10, 0.0f },
    { (char**)lroom_obj_infoE2, 6, 6, 1.5707964f },
    { (char**)lroom_obj_infoE2, 6, 5, 3.1415927f },
    { (char**)lroom_obj_infoE3, 6, 11, 0.0f },
    { (char**)lroom_obj_infoE3, 6, 14, 1.5707964f },
    { (char**)lroom_obj_infoE3, 6, 7, 3.1415927f },
    { (char**)lroom_obj_infoE3, 6, 13, -1.5707964f },
    { (char**)lroom_obj_infoE4, 6, 15, 0.0f },
    { (char**)lroom_obj_infoE5, 6, 17, 3.1415927f },
    { (char**)lroom_obj_infoE5, 6, 18, 0.0f },
    { (char**)lroom_obj_infoE5, 6, 24, -1.5707964f },
    { (char**)lroom_obj_infoE5, 6, 20, 1.5707964f },
    { (char**)lroom_obj_infoE6, 6, 33, 3.1415927f },
    { (char**)lroom_obj_infoE6, 6, 34, 0.0f },
    { (char**)lroom_obj_infoE6, 6, 40, -1.5707964f },
    { (char**)lroom_obj_infoE6, 6, 36, 1.5707964f },
};
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", sroom_obj_infoE01);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", sroom_obj_infoE11);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", sroom_obj_infoE21);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", sroom_obj_infoE31);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", sroom_obj_infoE41);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", sroom_obj_infoE51);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", sroom_obj_infoE61);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", mroom_obj_infoE01);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", mroom_obj_infoE11);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", mroom_obj_infoE21);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", mroom_obj_infoE31);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", mroom_obj_infoE41);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", mroom_obj_infoE51);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", mroom_obj_infoE61);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lroom_obj_infoE01);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lroom_obj_infoE11);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lroom_obj_infoE21);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lroom_obj_infoE31);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lroom_obj_infoE41);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lroom_obj_infoE51);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lroom_obj_infoE61);
ROOM_INFO sroom_infoE1[23] = {
    { (char**)sroom_obj_infoE01, 6, 1, 3.1415927f },
    { (char**)sroom_obj_infoE01, 6, 2, 0.0f },
    { (char**)sroom_obj_infoE01, 6, 8, -1.5707964f },
    { (char**)sroom_obj_infoE01, 6, 4, 1.5707964f },
    { (char**)sroom_obj_infoE11, 6, 3, 0.0f },
    { (char**)sroom_obj_infoE11, 6, 12, 1.5707964f },
    { (char**)sroom_obj_infoE21, 6, 9, -1.5707964f },
    { (char**)sroom_obj_infoE21, 6, 10, 0.0f },
    { (char**)sroom_obj_infoE21, 6, 6, 1.5707964f },
    { (char**)sroom_obj_infoE21, 6, 5, 3.1415927f },
    { (char**)sroom_obj_infoE31, 6, 11, 0.0f },
    { (char**)sroom_obj_infoE31, 6, 14, 1.5707964f },
    { (char**)sroom_obj_infoE31, 6, 7, 3.1415927f },
    { (char**)sroom_obj_infoE31, 6, 13, -1.5707964f },
    { (char**)sroom_obj_infoE41, 6, 15, 0.0f },
    { (char**)sroom_obj_infoE51, 3, 17, 3.1415927f },
    { (char**)sroom_obj_infoE51, 3, 18, 0.0f },
    { (char**)sroom_obj_infoE51, 3, 24, -1.5707964f },
    { (char**)sroom_obj_infoE51, 3, 20, 1.5707964f },
    { (char**)sroom_obj_infoE61, 3, 33, 3.1415927f },
    { (char**)sroom_obj_infoE61, 3, 34, 0.0f },
    { (char**)sroom_obj_infoE61, 3, 40, -1.5707964f },
    { (char**)sroom_obj_infoE61, 3, 36, 1.5707964f },
};
ROOM_INFO mroom_infoE1[23] = {
    { (char**)mroom_obj_infoE01, 6, 1, 3.1415927f },
    { (char**)mroom_obj_infoE01, 6, 2, 0.0f },
    { (char**)mroom_obj_infoE01, 6, 8, -1.5707964f },
    { (char**)mroom_obj_infoE01, 6, 4, 1.5707964f },
    { (char**)mroom_obj_infoE11, 6, 3, 0.0f },
    { (char**)mroom_obj_infoE11, 6, 12, 1.5707964f },
    { (char**)mroom_obj_infoE21, 6, 9, -1.5707964f },
    { (char**)mroom_obj_infoE21, 6, 10, 0.0f },
    { (char**)mroom_obj_infoE21, 6, 6, 1.5707964f },
    { (char**)mroom_obj_infoE21, 6, 5, 3.1415927f },
    { (char**)mroom_obj_infoE31, 6, 11, 0.0f },
    { (char**)mroom_obj_infoE31, 6, 14, 1.5707964f },
    { (char**)mroom_obj_infoE31, 6, 7, 3.1415927f },
    { (char**)mroom_obj_infoE31, 6, 13, -1.5707964f },
    { (char**)mroom_obj_infoE41, 6, 15, 0.0f },
    { (char**)mroom_obj_infoE51, 6, 17, 3.1415927f },
    { (char**)mroom_obj_infoE51, 6, 18, 0.0f },
    { (char**)mroom_obj_infoE51, 6, 24, -1.5707964f },
    { (char**)mroom_obj_infoE51, 6, 20, 1.5707964f },
    { (char**)mroom_obj_infoE61, 6, 33, 3.1415927f },
    { (char**)mroom_obj_infoE61, 6, 34, 0.0f },
    { (char**)mroom_obj_infoE61, 6, 40, -1.5707964f },
    { (char**)mroom_obj_infoE61, 6, 36, 1.5707964f },
};
ROOM_INFO lroom_infoE1[23] = {
    { (char**)lroom_obj_infoE01, 6, 1, 3.1415927f },
    { (char**)lroom_obj_infoE01, 6, 2, 0.0f },
    { (char**)lroom_obj_infoE01, 6, 8, -1.5707964f },
    { (char**)lroom_obj_infoE01, 6, 4, 1.5707964f },
    { (char**)lroom_obj_infoE11, 6, 3, 0.0f },
    { (char**)lroom_obj_infoE11, 6, 12, 1.5707964f },
    { (char**)lroom_obj_infoE21, 6, 9, -1.5707964f },
    { (char**)lroom_obj_infoE21, 6, 10, 0.0f },
    { (char**)lroom_obj_infoE21, 6, 6, 1.5707964f },
    { (char**)lroom_obj_infoE21, 6, 5, 3.1415927f },
    { (char**)lroom_obj_infoE31, 6, 11, 0.0f },
    { (char**)lroom_obj_infoE31, 6, 14, 1.5707964f },
    { (char**)lroom_obj_infoE31, 6, 7, 3.1415927f },
    { (char**)lroom_obj_infoE31, 6, 13, -1.5707964f },
    { (char**)lroom_obj_infoE41, 6, 15, 0.0f },
    { (char**)lroom_obj_infoE51, 6, 17, 3.1415927f },
    { (char**)lroom_obj_infoE51, 6, 18, 0.0f },
    { (char**)lroom_obj_infoE51, 6, 24, -1.5707964f },
    { (char**)lroom_obj_infoE51, 6, 20, 1.5707964f },
    { (char**)lroom_obj_infoE61, 6, 33, 3.1415927f },
    { (char**)lroom_obj_infoE61, 6, 34, 0.0f },
    { (char**)lroom_obj_infoE61, 6, 40, -1.5707964f },
    { (char**)lroom_obj_infoE61, 6, 36, 1.5707964f },
};
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", sroom_obj_infoE02);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", sroom_obj_infoE12);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", sroom_obj_infoE22);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", sroom_obj_infoE32);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", sroom_obj_infoE42);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", sroom_obj_infoE52);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", sroom_obj_infoE62);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", mroom_obj_infoE02);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", mroom_obj_infoE12);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", mroom_obj_infoE22);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", mroom_obj_infoE32);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", mroom_obj_infoE42);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", mroom_obj_infoE52);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", mroom_obj_infoE62);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lroom_obj_infoE02);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lroom_obj_infoE12);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lroom_obj_infoE22);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lroom_obj_infoE32);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lroom_obj_infoE42);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lroom_obj_infoE52);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lroom_obj_infoE62);
ROOM_INFO sroom_infoE2[23] = {
    { (char**)sroom_obj_infoE02, 6, 1, 3.1415927f },
    { (char**)sroom_obj_infoE02, 6, 2, 0.0f },
    { (char**)sroom_obj_infoE02, 6, 8, -1.5707964f },
    { (char**)sroom_obj_infoE02, 6, 4, 1.5707964f },
    { (char**)sroom_obj_infoE12, 6, 3, 0.0f },
    { (char**)sroom_obj_infoE12, 6, 12, 1.5707964f },
    { (char**)sroom_obj_infoE22, 6, 9, -1.5707964f },
    { (char**)sroom_obj_infoE22, 6, 10, 0.0f },
    { (char**)sroom_obj_infoE22, 6, 6, 1.5707964f },
    { (char**)sroom_obj_infoE22, 6, 5, 3.1415927f },
    { (char**)sroom_obj_infoE32, 6, 11, 0.0f },
    { (char**)sroom_obj_infoE32, 6, 14, 1.5707964f },
    { (char**)sroom_obj_infoE32, 6, 7, 3.1415927f },
    { (char**)sroom_obj_infoE32, 6, 13, -1.5707964f },
    { (char**)sroom_obj_infoE42, 6, 15, 0.0f },
    { (char**)sroom_obj_infoE52, 6, 17, 3.1415927f },
    { (char**)sroom_obj_infoE52, 6, 18, 0.0f },
    { (char**)sroom_obj_infoE52, 6, 24, -1.5707964f },
    { (char**)sroom_obj_infoE52, 6, 20, 1.5707964f },
    { (char**)sroom_obj_infoE62, 6, 33, 3.1415927f },
    { (char**)sroom_obj_infoE62, 6, 34, 0.0f },
    { (char**)sroom_obj_infoE62, 6, 40, -1.5707964f },
    { (char**)sroom_obj_infoE62, 6, 36, 1.5707964f },
};
ROOM_INFO mroom_infoE2[23] = {
    { (char**)mroom_obj_infoE02, 6, 1, 3.1415927f },
    { (char**)mroom_obj_infoE02, 6, 2, 0.0f },
    { (char**)mroom_obj_infoE02, 6, 8, -1.5707964f },
    { (char**)mroom_obj_infoE02, 6, 4, 1.5707964f },
    { (char**)mroom_obj_infoE12, 6, 3, 0.0f },
    { (char**)mroom_obj_infoE12, 6, 12, 1.5707964f },
    { (char**)mroom_obj_infoE22, 6, 9, -1.5707964f },
    { (char**)mroom_obj_infoE22, 6, 10, 0.0f },
    { (char**)mroom_obj_infoE22, 6, 6, 1.5707964f },
    { (char**)mroom_obj_infoE22, 6, 5, 3.1415927f },
    { (char**)mroom_obj_infoE32, 6, 11, 0.0f },
    { (char**)mroom_obj_infoE32, 6, 14, 1.5707964f },
    { (char**)mroom_obj_infoE32, 6, 7, 3.1415927f },
    { (char**)mroom_obj_infoE32, 6, 13, -1.5707964f },
    { (char**)mroom_obj_infoE42, 6, 15, 0.0f },
    { (char**)mroom_obj_infoE52, 6, 17, 3.1415927f },
    { (char**)mroom_obj_infoE52, 6, 18, 0.0f },
    { (char**)mroom_obj_infoE52, 6, 24, -1.5707964f },
    { (char**)mroom_obj_infoE52, 6, 20, 1.5707964f },
    { (char**)mroom_obj_infoE62, 6, 33, 3.1415927f },
    { (char**)mroom_obj_infoE62, 6, 34, 0.0f },
    { (char**)mroom_obj_infoE62, 6, 40, -1.5707964f },
    { (char**)mroom_obj_infoE62, 6, 36, 1.5707964f },
};
ROOM_INFO lroom_infoE2[23] = {
    { (char**)lroom_obj_infoE02, 6, 1, 3.1415927f },
    { (char**)lroom_obj_infoE02, 6, 2, 0.0f },
    { (char**)lroom_obj_infoE02, 6, 8, -1.5707964f },
    { (char**)lroom_obj_infoE02, 6, 4, 1.5707964f },
    { (char**)lroom_obj_infoE12, 6, 3, 0.0f },
    { (char**)lroom_obj_infoE12, 6, 12, 1.5707964f },
    { (char**)lroom_obj_infoE22, 6, 9, -1.5707964f },
    { (char**)lroom_obj_infoE22, 6, 10, 0.0f },
    { (char**)lroom_obj_infoE22, 6, 6, 1.5707964f },
    { (char**)lroom_obj_infoE22, 6, 5, 3.1415927f },
    { (char**)lroom_obj_infoE32, 6, 11, 0.0f },
    { (char**)lroom_obj_infoE32, 6, 14, 1.5707964f },
    { (char**)lroom_obj_infoE32, 6, 7, 3.1415927f },
    { (char**)lroom_obj_infoE32, 6, 13, -1.5707964f },
    { (char**)lroom_obj_infoE42, 6, 15, 0.0f },
    { (char**)lroom_obj_infoE52, 6, 17, 3.1415927f },
    { (char**)lroom_obj_infoE52, 6, 18, 0.0f },
    { (char**)lroom_obj_infoE52, 6, 24, -1.5707964f },
    { (char**)lroom_obj_infoE52, 6, 20, 1.5707964f },
    { (char**)lroom_obj_infoE62, 6, 33, 3.1415927f },
    { (char**)lroom_obj_infoE62, 6, 34, 0.0f },
    { (char**)lroom_obj_infoE62, 6, 40, -1.5707964f },
    { (char**)lroom_obj_infoE62, 6, 36, 1.5707964f },
};
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", sroom_obj_infoE04);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", sroom_obj_infoE14);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", sroom_obj_infoE24);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", sroom_obj_infoE34);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", sroom_obj_infoE44);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", sroom_obj_infoE54);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", sroom_obj_infoE64);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", mroom_obj_infoE04);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", mroom_obj_infoE14);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", mroom_obj_infoE24);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", mroom_obj_infoE34);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", mroom_obj_infoE44);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", mroom_obj_infoE54);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", mroom_obj_infoE64);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lroom_obj_infoE04);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lroom_obj_infoE14);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lroom_obj_infoE24);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lroom_obj_infoE34);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lroom_obj_infoE44);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lroom_obj_infoE54);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lroom_obj_infoE64);
ROOM_INFO sroom_infoE4[23] = {
    { (char**)sroom_obj_infoE04, 6, 1, 3.1415927f },
    { (char**)sroom_obj_infoE04, 6, 2, 0.0f },
    { (char**)sroom_obj_infoE04, 6, 8, -1.5707964f },
    { (char**)sroom_obj_infoE04, 6, 4, 1.5707964f },
    { (char**)sroom_obj_infoE14, 6, 3, 0.0f },
    { (char**)sroom_obj_infoE14, 6, 12, 1.5707964f },
    { (char**)sroom_obj_infoE24, 6, 9, -1.5707964f },
    { (char**)sroom_obj_infoE24, 6, 10, 0.0f },
    { (char**)sroom_obj_infoE24, 6, 6, 1.5707964f },
    { (char**)sroom_obj_infoE24, 6, 5, 3.1415927f },
    { (char**)sroom_obj_infoE34, 6, 11, 0.0f },
    { (char**)sroom_obj_infoE34, 6, 14, 1.5707964f },
    { (char**)sroom_obj_infoE34, 6, 7, 3.1415927f },
    { (char**)sroom_obj_infoE34, 6, 13, -1.5707964f },
    { (char**)sroom_obj_infoE44, 6, 15, 0.0f },
    { (char**)sroom_obj_infoE54, 6, 17, 3.1415927f },
    { (char**)sroom_obj_infoE54, 6, 18, 0.0f },
    { (char**)sroom_obj_infoE54, 6, 24, -1.5707964f },
    { (char**)sroom_obj_infoE54, 6, 20, 1.5707964f },
    { (char**)sroom_obj_infoE64, 6, 33, 3.1415927f },
    { (char**)sroom_obj_infoE64, 6, 34, 0.0f },
    { (char**)sroom_obj_infoE64, 6, 40, -1.5707964f },
    { (char**)sroom_obj_infoE64, 6, 36, 1.5707964f },
};
ROOM_INFO mroom_infoE4[23] = {
    { (char**)mroom_obj_infoE04, 6, 1, 3.1415927f },
    { (char**)mroom_obj_infoE04, 6, 2, 0.0f },
    { (char**)mroom_obj_infoE04, 6, 8, -1.5707964f },
    { (char**)mroom_obj_infoE04, 6, 4, 1.5707964f },
    { (char**)mroom_obj_infoE14, 6, 3, 0.0f },
    { (char**)mroom_obj_infoE14, 6, 12, 1.5707964f },
    { (char**)mroom_obj_infoE24, 6, 9, -1.5707964f },
    { (char**)mroom_obj_infoE24, 6, 10, 0.0f },
    { (char**)mroom_obj_infoE24, 6, 6, 1.5707964f },
    { (char**)mroom_obj_infoE24, 6, 5, 3.1415927f },
    { (char**)mroom_obj_infoE34, 6, 11, 0.0f },
    { (char**)mroom_obj_infoE34, 6, 14, 1.5707964f },
    { (char**)mroom_obj_infoE34, 6, 7, 3.1415927f },
    { (char**)mroom_obj_infoE34, 6, 13, -1.5707964f },
    { (char**)mroom_obj_infoE44, 6, 15, 0.0f },
    { (char**)mroom_obj_infoE54, 6, 17, 3.1415927f },
    { (char**)mroom_obj_infoE54, 6, 18, 0.0f },
    { (char**)mroom_obj_infoE54, 6, 24, -1.5707964f },
    { (char**)mroom_obj_infoE54, 6, 20, 1.5707964f },
    { (char**)mroom_obj_infoE64, 6, 33, 3.1415927f },
    { (char**)mroom_obj_infoE64, 6, 34, 0.0f },
    { (char**)mroom_obj_infoE64, 6, 40, -1.5707964f },
    { (char**)mroom_obj_infoE64, 6, 36, 1.5707964f },
};
ROOM_INFO lroom_infoE4[23] = {
    { (char**)lroom_obj_infoE04, 6, 1, 3.1415927f },
    { (char**)lroom_obj_infoE04, 6, 2, 0.0f },
    { (char**)lroom_obj_infoE04, 6, 8, -1.5707964f },
    { (char**)lroom_obj_infoE04, 6, 4, 1.5707964f },
    { (char**)lroom_obj_infoE14, 6, 3, 0.0f },
    { (char**)lroom_obj_infoE14, 6, 12, 1.5707964f },
    { (char**)lroom_obj_infoE24, 6, 9, -1.5707964f },
    { (char**)lroom_obj_infoE24, 6, 10, 0.0f },
    { (char**)lroom_obj_infoE24, 6, 6, 1.5707964f },
    { (char**)lroom_obj_infoE24, 6, 5, 3.1415927f },
    { (char**)lroom_obj_infoE34, 6, 11, 0.0f },
    { (char**)lroom_obj_infoE34, 6, 14, 1.5707964f },
    { (char**)lroom_obj_infoE34, 6, 7, 3.1415927f },
    { (char**)lroom_obj_infoE34, 6, 13, -1.5707964f },
    { (char**)lroom_obj_infoE44, 6, 15, 0.0f },
    { (char**)lroom_obj_infoE54, 6, 17, 3.1415927f },
    { (char**)lroom_obj_infoE54, 6, 18, 0.0f },
    { (char**)lroom_obj_infoE54, 6, 24, -1.5707964f },
    { (char**)lroom_obj_infoE54, 6, 20, 1.5707964f },
    { (char**)lroom_obj_infoE64, 6, 33, 3.1415927f },
    { (char**)lroom_obj_infoE64, 6, 34, 0.0f },
    { (char**)lroom_obj_infoE64, 6, 40, -1.5707964f },
    { (char**)lroom_obj_infoE64, 6, 36, 1.5707964f },
};
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0001_room);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0001_gim);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0021_room);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0021_gim);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0031_room);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0031_gim);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0041_room);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0041_gim);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0051_room);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0051_gim);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0061_room);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0061_gim);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0071_room);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0071_gim);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0081_room);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0081_gim);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0091_room);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0091_gim);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0101_room);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0101_gim);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0111_room);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0111_gim);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0121_room);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0121_gim);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0151_room);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0151_gim);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0161_room);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0161_gim);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0171_room);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0171_gim);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0181_room);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0181_gim);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0201_room);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0201_gim);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0211_room);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0211_gim);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0221_room);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0221_gim);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0241_room);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0241_gim);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0251_room);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0251_gim);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0261_room);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0261_gim);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0271_room);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0271_gim);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0291_room);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0291_gim);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0301_room);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0301_gim);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0311_room);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0311_gim);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0321_room);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0321_gim);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0331_room);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0331_gim);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0341_room);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0341_gim);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0351_room);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0351_gim);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0361_room);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0361_gim);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0371_room);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0371_gim);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0391_room);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0391_gim);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0401_room);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0401_gim);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0411_room);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0411_gim);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0421_room);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0421_gim);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0431_room);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0431_gim);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0441_room);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0441_gim);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0451_room);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0451_gim);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0461_room);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0461_gim);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0471_room);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0471_gim);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0481_room);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0481_gim);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0491_room);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0491_gim);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0501_room);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0501_gim);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0511_room);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0511_gim);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0521_room);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0521_gim);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0531_room);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0531_gim);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0541_room);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0541_gim);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0551_room);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0551_gim);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0561_room);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0561_gim);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0571_room);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0571_gim);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0591_room);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0591_gim);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0601_room);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0601_gim);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0611_room);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0611_gim);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0621_room);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0621_gim);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0631_room);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0631_gim);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0641_room);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0641_gim);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0651_room);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0651_gim);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0661_room);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0661_gim);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0671_room);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0671_gim);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0681_room);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0681_gim);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0691_room);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0691_gim);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0701_room);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0701_gim);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0711_room);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0711_gim);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0721_room);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0721_gim);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0731_room);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0731_gim);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0741_room);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0741_gim);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0751_room);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0751_gim);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0761_room);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0761_gim);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0771_room);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0771_gim);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0781_room);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0781_gim);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0791_room);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0791_gim);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0801_room);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0801_gim);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0811_room);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0811_gim);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0821_room);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0821_gim);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0831_room);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0831_gim);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0841_room);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0841_gim);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0861_room);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0861_gim);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0871_room);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0871_gim);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0881_room);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0881_gim);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0891_room);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D0891_gim);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D120_room);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D120_gim);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D121_room);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D121_gim);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D122_room);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D122_gim);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D123_room);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D123_gim);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D124_room);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D124_gim);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D125_room);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", D125_gim);
char* levelstr[10] = {
    (char*)lit1434_6F8320, (char*)lit1435_6F8328, (char*)lit1436_6F8330, (char*)lit1437_6F8338, (char*)lit1438_6F8340,
    (char*)lit1439_6F8348, (char*)lit1440_6F8350, (char*)lit1441_6F8358, (char*)lit1442_6F8360, (char*)lit1443_6F8368,
};
float dungeonFog[36] = {
    0.0f, 10.0f, 15.0f, 200.0f, 4000.0f, 80.0f, 55.0f, 75.0f, 80.0f,
    10.0f, 80.0f, 120.0f, 0.0f, 4000.0f, 50.0f, 50.0f, 60.0f, 70.0f,
    10.0f, 10.0f, 20.0f, 0.0f, 5000.0f, 80.0f, 60.0f, 60.0f, 80.0f,
    100.0f, 0.0f, 120.0f, 0.0f, 4000.0f, 60.0f, 90.0f, 30.0f, 120.0f,
};
float dungeonFog_TEX[36] = {
    0.0f, 30.0f, 20.0f, 200.0f, 7000.0f, 100.0f, 50.0f, 60.0f, 60.0f,
    30.0f, 5.0f, 10.0f, 0.0f, 4000.0f, 60.0f, 80.0f, 60.0f, 30.0f,
    40.0f, 10.0f, 0.0f, 200.0f, 4000.0f, 60.0f, 80.0f, 30.0f, 30.0f,
    15.0f, 15.0f, 5.0f, 200.0f, 5000.0f, 85.0f, 50.0f, 70.0f, 40.0f,
};
float dungeonFog_C1[36] = {
    0.0f, 10.0f, 30.0f, 300.0f, 3000.0f, 80.0f, 40.0f, 50.0f, 60.0f,
    45.0f, 35.0f, 10.0f, 0.0f, 3000.0f, 75.0f, 50.0f, 40.0f, 20.0f,
    0.0f, 20.0f, 20.0f, 0.0f, 4000.0f, 90.0f, 50.0f, 55.0f, 60.0f,
    0.0f, 5.0f, 15.0f, 0.0f, 5000.0f, 80.0f, 50.0f, 60.0f, 70.0f,
};
float dungeonFog_C2[36] = {
    30.0f, 20.0f, 10.0f, 300.0f, 4000.0f, 70.0f, 50.0f, 40.0f, 10.0f,
    35.0f, 20.0f, 40.0f, 0.0f, 3000.0f, 75.0f, 40.0f, 20.0f, 60.0f,
    10.0f, 20.0f, 30.0f, 0.0f, 4000.0f, 70.0f, 20.0f, 40.0f, 50.0f,
    20.0f, 45.0f, 45.0f, 200.0f, 4000.0f, 80.0f, 20.0f, 60.0f, 50.0f,
};
float dungeonFog_TEX_C1[36] = {
    40.0f, 20.0f, 40.0f, 300.0f, 6000.0f, 90.0f, 50.0f, 20.0f, 60.0f,
    40.0f, 50.0f, 100.0f, 0.0f, 4000.0f, 60.0f, 40.0f, 40.0f, 70.0f,
    30.0f, 10.0f, 40.0f, 0.0f, 5000.0f, 80.0f, 50.0f, 40.0f, 80.0f,
    30.0f, 60.0f, 60.0f, 0.0f, 5000.0f, 80.0f, 30.0f, 80.0f, 60.0f,
};
float dungeonFog_TEX_C2[36] = {
    20.0f, 20.0f, 30.0f, 300.0f, 3000.0f, 80.0f, 40.0f, 30.0f, 70.0f,
    40.0f, 60.0f, 20.0f, 0.0f, 2000.0f, 60.0f, 40.0f, 60.0f, 30.0f,
    35.0f, 15.0f, 45.0f, 200.0f, 4000.0f, 70.0f, 50.0f, 10.0f, 40.0f,
    40.0f, 15.0f, 45.0f, 200.0f, 4000.0f, 75.0f, 40.0f, 20.0f, 60.0f,
};
float dungeonFog_hacked[36] = {
    0.0f, 10.0f, 30.0f, 200.0f, 4000.0f, 80.0f, 35.0f, 75.0f, 100.0f,
    0.0f, 80.0f, 140.0f, 0.0f, 4000.0f, 50.0f, 30.0f, 60.0f, 90.0f,
    10.0f, 20.0f, 20.0f, 0.0f, 5000.0f, 80.0f, 20.0f, 50.0f, 60.0f,
    80.0f, 20.0f, 120.0f, 0.0f, 4000.0f, 60.0f, 60.0f, 50.0f, 120.0f,
};
float dungeonFog_hacked_C1[36] = {
    0.0f, 10.0f, 30.0f, 200.0f, 4000.0f, 80.0f, 35.0f, 75.0f, 100.0f,
    0.0f, 80.0f, 140.0f, 0.0f, 4000.0f, 50.0f, 30.0f, 60.0f, 90.0f,
    10.0f, 20.0f, 20.0f, 0.0f, 5000.0f, 80.0f, 20.0f, 50.0f, 60.0f,
    80.0f, 20.0f, 120.0f, 0.0f, 4000.0f, 60.0f, 60.0f, 50.0f, 120.0f,
};
float dungeonFog_hacked_C2[36] = {
    0.0f, 10.0f, 30.0f, 200.0f, 4000.0f, 80.0f, 35.0f, 75.0f, 100.0f,
    0.0f, 80.0f, 140.0f, 0.0f, 4000.0f, 50.0f, 30.0f, 60.0f, 90.0f,
    10.0f, 20.0f, 20.0f, 0.0f, 5000.0f, 80.0f, 20.0f, 50.0f, 60.0f,
    80.0f, 20.0f, 120.0f, 0.0f, 4000.0f, 60.0f, 60.0f, 50.0f, 120.0f,
};
float dungeonFog_hacked_TEX[36] = {
    0.0f, 30.0f, 40.0f, 200.0f, 7000.0f, 100.0f, 35.0f, 55.0f, 60.0f,
    60.0f, 50.0f, 120.0f, 0.0f, 4000.0f, 60.0f, 30.0f, 20.0f, 60.0f,
    10.0f, 20.0f, 25.0f, 200.0f, 4000.0f, 60.0f, 20.0f, 45.0f, 50.0f,
    40.0f, 70.0f, 100.0f, 200.0f, 5000.0f, 85.0f, 30.0f, 70.0f, 90.0f,
};
float dungeonFog_hacked_TEX_C1[36] = {
    0.0f, 30.0f, 40.0f, 200.0f, 7000.0f, 100.0f, 35.0f, 55.0f, 60.0f,
    60.0f, 50.0f, 120.0f, 0.0f, 4000.0f, 60.0f, 30.0f, 20.0f, 60.0f,
    10.0f, 20.0f, 25.0f, 200.0f, 4000.0f, 60.0f, 20.0f, 45.0f, 50.0f,
    40.0f, 70.0f, 100.0f, 200.0f, 5000.0f, 85.0f, 30.0f, 70.0f, 90.0f,
};
float dungeonFog_hacked_TEX_C2[36] = {
    0.0f, 30.0f, 40.0f, 200.0f, 7000.0f, 100.0f, 35.0f, 55.0f, 60.0f,
    60.0f, 50.0f, 120.0f, 0.0f, 4000.0f, 60.0f, 30.0f, 20.0f, 60.0f,
    10.0f, 20.0f, 25.0f, 200.0f, 4000.0f, 60.0f, 20.0f, 45.0f, 50.0f,
    40.0f, 70.0f, 100.0f, 200.0f, 5000.0f, 85.0f, 30.0f, 70.0f, 90.0f,
};
float dungeonFog_forest[36] = {
    60.0f, 100.0f, 110.0f, 1000.0f, 7000.0f, 75.0f, 50.0f, 70.0f, 70.0f,
    15.0f, 10.0f, 20.0f, 1000.0f, 5000.0f, 80.0f, 100.0f, 60.0f, 40.0f,
    40.0f, 30.0f, 40.0f, 0.0f, 3000.0f, 90.0f, 30.0f, 10.0f, 50.0f,
    50.0f, 70.0f, 80.0f, 1000.0f, 5000.0f, 80.0f, 40.0f, 50.0f, 70.0f,
};
EDITDUNGEON EditDungeon[88] = {
    { 14, 0, (ROOMDATA*)D0001_room, 10, (GIMMICKDATA*)D0001_gim, 15 },  { 17, 0, (ROOMDATA*)D0021_room, 20, (GIMMICKDATA*)D0021_gim, 10 },
    { 18, 0, (ROOMDATA*)D0031_room, 38, (GIMMICKDATA*)D0031_gim, 10 },  { 19, 0, (ROOMDATA*)D0041_room, 17, (GIMMICKDATA*)D0041_gim, 5 },
    { 20, 0, (ROOMDATA*)D0051_room, 35, (GIMMICKDATA*)D0051_gim, 5 },   { 21, 0, (ROOMDATA*)D0061_room, 22, (GIMMICKDATA*)D0061_gim, 10 },
    { 22, 0, (ROOMDATA*)D0071_room, 17, (GIMMICKDATA*)D0071_gim, 5 },   { 23, 0, (ROOMDATA*)D0081_room, 16, (GIMMICKDATA*)D0081_gim, 2 },
    { 24, 0, (ROOMDATA*)D0091_room, 26, (GIMMICKDATA*)D0091_gim, 5 },   { 25, 0, (ROOMDATA*)D0101_room, 27, (GIMMICKDATA*)D0101_gim, 6 },
    { 26, 0, (ROOMDATA*)D0111_room, 21, (GIMMICKDATA*)D0111_gim, 6 },   { 27, 0, (ROOMDATA*)D0121_room, 41, (GIMMICKDATA*)D0121_gim, 1 },
    { 30, 0, (ROOMDATA*)D0161_room, 21, (GIMMICKDATA*)D0161_gim, 5 },   { 31, 0, (ROOMDATA*)D0171_room, 45, (GIMMICKDATA*)D0171_gim, 10 },
    { 29, 0, (ROOMDATA*)D0151_room, 56, (GIMMICKDATA*)D0151_gim, 5 },   { 32, 0, (ROOMDATA*)D0181_room, 21, (GIMMICKDATA*)D0181_gim, 9 },
    { 33, 1, (ROOMDATA*)D0201_room, 42, (GIMMICKDATA*)D0201_gim, 18 },  { 34, 0, (ROOMDATA*)D0211_room, 26, (GIMMICKDATA*)D0211_gim, 5 },
    { 35, 0, (ROOMDATA*)D0221_room, 21, (GIMMICKDATA*)D0221_gim, 11 },  { 16, 0, (ROOMDATA*)D0241_room, 18, (GIMMICKDATA*)D0241_gim, 6 },
    { 36, 0, (ROOMDATA*)D0251_room, 33, (GIMMICKDATA*)D0251_gim, 6 },   { 37, 0, (ROOMDATA*)D0261_room, 31, (GIMMICKDATA*)D0261_gim, 2 },
    { 38, 0, (ROOMDATA*)D0271_room, 34, (GIMMICKDATA*)D0271_gim, 4 },   { 44, 0, (ROOMDATA*)D0291_room, 28, (GIMMICKDATA*)D0291_gim, 16 },
    { 45, 0, (ROOMDATA*)D0301_room, 23, (GIMMICKDATA*)D0301_gim, 15 },  { 46, 0, (ROOMDATA*)D0311_room, 25, (GIMMICKDATA*)D0311_gim, 13 },
    { 47, 0, (ROOMDATA*)D0321_room, 29, (GIMMICKDATA*)D0321_gim, 25 },  { 48, 1, (ROOMDATA*)D0331_room, 21, (GIMMICKDATA*)D0331_gim, 12 },
    { 49, 0, (ROOMDATA*)D0341_room, 35, (GIMMICKDATA*)D0341_gim, 16 },  { 50, 0, (ROOMDATA*)D0351_room, 32, (GIMMICKDATA*)D0351_gim, 9 },
    { 51, 0, (ROOMDATA*)D0361_room, 31, (GIMMICKDATA*)D0361_gim, 18 },  { 52, 0, (ROOMDATA*)D0371_room, 53, (GIMMICKDATA*)D0371_gim, 26 },
    { 61, 0, (ROOMDATA*)D0421_room, 18, (GIMMICKDATA*)D0421_gim, 14 },  { 58, 0, (ROOMDATA*)D0391_room, 34, (GIMMICKDATA*)D0391_gim, 12 },
    { 59, 0, (ROOMDATA*)D0401_room, 28, (GIMMICKDATA*)D0401_gim, 10 },  { 60, 0, (ROOMDATA*)D0411_room, 30, (GIMMICKDATA*)D0411_gim, 12 },
    { 62, 0, (ROOMDATA*)D0431_room, 25, (GIMMICKDATA*)D0431_gim, 8 },   { 63, 0, (ROOMDATA*)D0441_room, 29, (GIMMICKDATA*)D0441_gim, 7 },
    { 64, 0, (ROOMDATA*)D0451_room, 29, (GIMMICKDATA*)D0451_gim, 7 },   { 65, 0, (ROOMDATA*)D0461_room, 23, (GIMMICKDATA*)D0461_gim, 4 },
    { 66, 0, (ROOMDATA*)D0471_room, 30, (GIMMICKDATA*)D0471_gim, 6 },   { 67, 0, (ROOMDATA*)D0471_room, 30, (GIMMICKDATA*)D0471_gim, 6 },
    { 68, 0, (ROOMDATA*)D0481_room, 25, (GIMMICKDATA*)D0481_gim, 3 },   { 69, 0, (ROOMDATA*)D0491_room, 25, (GIMMICKDATA*)D0491_gim, 2 },
    { 70, 1, (ROOMDATA*)D0501_room, 26, (GIMMICKDATA*)D0501_gim, 2 },   { 120, 0, (ROOMDATA*)D120_room, 25, (GIMMICKDATA*)D120_gim, 3 },
    { 71, 0, (ROOMDATA*)D0511_room, 33, (GIMMICKDATA*)D0511_gim, 8 },   { 72, 1, (ROOMDATA*)D0521_room, 23, (GIMMICKDATA*)D0521_gim, 5 },
    { 73, 0, (ROOMDATA*)D0531_room, 37, (GIMMICKDATA*)D0531_gim, 5 },   { 74, 0, (ROOMDATA*)D0541_room, 22, (GIMMICKDATA*)D0541_gim, 11 },
    { 75, 0, (ROOMDATA*)D0551_room, 42, (GIMMICKDATA*)D0551_gim, 8 },   { 76, 0, (ROOMDATA*)D0561_room, 26, (GIMMICKDATA*)D0561_gim, 2 },
    { 77, 0, (ROOMDATA*)D0571_room, 25, (GIMMICKDATA*)D0571_gim, 1 },   { 86, 0, (ROOMDATA*)D0621_room, 19, (GIMMICKDATA*)D0621_gim, 4 },
    { 83, 0, (ROOMDATA*)D0591_room, 26, (GIMMICKDATA*)D0591_gim, 15 },  { 84, 0, (ROOMDATA*)D0601_room, 21, (GIMMICKDATA*)D0601_gim, 11 },
    { 85, 0, (ROOMDATA*)D0611_room, 24, (GIMMICKDATA*)D0611_gim, 8 },   { 87, 0, (ROOMDATA*)D0631_room, 19, (GIMMICKDATA*)D0631_gim, 4 },
    { 88, 0, (ROOMDATA*)D0641_room, 27, (GIMMICKDATA*)D0641_gim, 13 },  { 89, 1, (ROOMDATA*)D0651_room, 22, (GIMMICKDATA*)D0651_gim, 6 },
    { 90, 0, (ROOMDATA*)D0661_room, 40, (GIMMICKDATA*)D0661_gim, 3 },   { 91, 0, (ROOMDATA*)D0671_room, 25, (GIMMICKDATA*)D0671_gim, 4 },
    { 92, 0, (ROOMDATA*)D0681_room, 42, (GIMMICKDATA*)D0681_gim, 5 },   { 93, 0, (ROOMDATA*)D0691_room, 36, (GIMMICKDATA*)D0691_gim, 5 },
    { 94, 0, (ROOMDATA*)D0701_room, 34, (GIMMICKDATA*)D0701_gim, 3 },   { 95, 0, (ROOMDATA*)D0711_room, 38, (GIMMICKDATA*)D0711_gim, 6 },
    { 96, 0, (ROOMDATA*)D0721_room, 31, (GIMMICKDATA*)D0721_gim, 3 },   { 97, 0, (ROOMDATA*)D0731_room, 34, (GIMMICKDATA*)D0731_gim, 5 },
    { 98, 0, (ROOMDATA*)D0741_room, 38, (GIMMICKDATA*)D0741_gim, 5 },   { 99, 0, (ROOMDATA*)D0751_room, 39, (GIMMICKDATA*)D0751_gim, 5 },
    { 121, 0, (ROOMDATA*)D121_room, 28, (GIMMICKDATA*)D121_gim, 1 },    { 123, 0, (ROOMDATA*)D123_room, 34, (GIMMICKDATA*)D123_gim, 1 },
    { 100, 0, (ROOMDATA*)D0761_room, 33, (GIMMICKDATA*)D0761_gim, 5 },  { 101, 0, (ROOMDATA*)D0771_room, 42, (GIMMICKDATA*)D0771_gim, 6 },
    { 102, 0, (ROOMDATA*)D0781_room, 37, (GIMMICKDATA*)D0781_gim, 5 },  { 103, 1, (ROOMDATA*)D0791_room, 47, (GIMMICKDATA*)D0791_gim, 5 },
    { 104, 0, (ROOMDATA*)D0801_room, 37, (GIMMICKDATA*)D0801_gim, 5 },  { 105, 0, (ROOMDATA*)D0811_room, 41, (GIMMICKDATA*)D0811_gim, 5 },
    { 106, 0, (ROOMDATA*)D0821_room, 51, (GIMMICKDATA*)D0821_gim, 5 },  { 107, 0, (ROOMDATA*)D0831_room, 51, (GIMMICKDATA*)D0831_gim, 6 },
    { 108, 0, (ROOMDATA*)D0841_room, 86, (GIMMICKDATA*)D0841_gim, 10 }, { 117, 0, (ROOMDATA*)D0891_room, 33, (GIMMICKDATA*)D0891_gim, 7 },
    { 114, 0, (ROOMDATA*)D0861_room, 26, (GIMMICKDATA*)D0861_gim, 7 },  { 115, 0, (ROOMDATA*)D0871_room, 30, (GIMMICKDATA*)D0871_gim, 18 },
    { 116, 0, (ROOMDATA*)D0881_room, 38, (GIMMICKDATA*)D0881_gim, 8 },  { 122, 0, (ROOMDATA*)D122_room, 27, (GIMMICKDATA*)D122_gim, 3 },
    { 124, 0, (ROOMDATA*)D124_room, 39, (GIMMICKDATA*)D124_gim, 1 },    { 125, 0, (ROOMDATA*)D125_room, 99, (GIMMICKDATA*)D125_gim, 7 },
};
void DUNGEON::GetBanRoom(BLOCKOBJECT_INFO* info)
{
    int i;

    if (!edit) {
        info->lvl = -1;
        return;
    }
    for (i = 0; i < edit->roomnum; i++) {
        info->lvl = edit->roomname[i].floor;
        info->roomNum = edit->roomname[i].index;
        if (saveData->CheckAreaBan(FieldOf(game), DungeonOf(game), info->lvl, info->roomNum)) {
            if (edit->roomname[i].next0 != 20) {
                info->prevRoom = edit->roomname[i].next0;
            }
            if (edit->roomname[i].next1 != 20) {
                info->prevRoom = edit->roomname[i].next1;
            }
            if (edit->roomname[i].next2 != 20) {
                info->prevRoom = edit->roomname[i].next2;
            }
            if (edit->roomname[i].next3 != 20) {
                info->prevRoom = edit->roomname[i].next3;
            }
            return;
        }
    }
    info->lvl = -1;
}

static int CheckBossEffect()
{
    switch (FieldOf(game)) {
    case 17:
        if (saveData->eventFlag[14] & 0x4000000000000000L) {
            return 0;
        }
        break;
    case 19:
        if (saveData->eventFlag[18] & 0x4000000000000000L) {
            return 0;
        }
        break;
    case 18:
        if (saveData->eventFlag[17] & 0x4000000000000000L) {
            return 0;
        }
        break;
    case 21:
        if (saveData->eventFlag[21] & 0x4000000000000000L) {
            return 0;
        }
        break;
    case 22:
        if (saveData->eventFlag[24] & 0x4000000000000000L) {
            return 0;
        }
        break;
    case 44:
        if (saveData->eventFlag[104] & 0x4000000000000000L) {
            return 0;
        }
        break;
    case 45:
        if (saveData->eventFlag[105] & 0x4000000000000000L) {
            return 0;
        }
        break;
    case 50:
        if (saveData->eventFlag[113] & 0x4000000000000000L) {
            return 0;
        }
        break;
    case 72:
        if (saveData->eventFlag[206] & 0x4000000000000000L) {
            return 0;
        }
        break;
    case 74:
        if (saveData->eventFlag[209] & 0x4000000000000000L) {
            return 0;
        }
        break;
    case 75:
        if (saveData->eventFlag[213] & 0x4000000000000000L) {
            return 0;
        }
        break;
    case 76:
        if (saveData->eventFlag[214] & 0x4000000000000000L) {
            return 0;
        }
        break;
    case 100:
        if (saveData->eventFlag[302] & 0x4000000000000000L) {
            return 0;
        }
        break;
    case 103:
    case 104:
    case 105:
    case 106:
        if (saveData->eventFlag[311] & 0x4000000000000000L) {
            return 0;
        }
        break;
    case 23:
    case 25:
    case 48:
    case 71:
    case 77:
    case 101:
        return 0;
    default:
        return 1;
    }
    return 1;
}

EDITDUNGEON* GetEditDungeonPtr(int val)
{
    int i;

    if (val) {
        for (i = 0; i < sizeof(EditDungeon) / sizeof(EditDungeon[0]); i++) {
            if (val == EditDungeon[i].evNumber) {
                return &EditDungeon[i];
            }
        }
    }
    return 0;
}

static int ChooseRoomSize()
{
    int exit;
    unsigned int s;

    s = fieldrand(100);
    exit = 1;
    if (volumeNum == 1 && (game->server == 0 || game->server == 1)) {
        if (s < 20) {
            exit = 0;
        }
        else if (s < 50) {
            exit = 2;
        }
    }
    else if (s < 20) {
        exit = 0;
    }
    else if (s < 40) {
        exit = 2;
    }
    return exit;
}

FOOT::FOOT(int level, MAP_INFO (*RealMap)[80][80])
{
    int i;
    int j;
    int door;
    int roomsize;
    int exit;
    float blocksize;
    int s;

    blocksize = 750.0f;
    x = y = 40;
    roomNumber = 0;
    live = 1;
    direc = 0;
    oldDirec = 0;
    // This discarded draw advances the dungeon generation sequence.
    s = fieldrand(1000);
    size = ChooseRoomSize();
    if (volumeNum != 1 && game->server >= 2 && size == 2 && fieldrand(100) > 30) {
        size = 1;
    }
    switch (size) {
    case 0:
        door = 1;
        roomsize = 4;
        break;
    case 1:
        door = 3;
        roomsize = 8;
        break;
    case 2:
        door = 7;
        roomsize = 16;
        break;
    }
    x -= roomsize / 2;
    y -= roomsize / 2;
    pos[0] = blocksize * (x + roomsize / 2);
    pos[1] = blocksize * (y + roomsize / 2);
    exitNum = 1;
    for (i = 0; i < 4; i++) {
        exitSize[i] = 0x80;
    }
    if (!(direc & 2)) {
        direc = 2;
        exitSize[1] = ChooseRoomSize();
    }
    for (j = y; j < y + roomsize; j++) {
        for (i = x; i < x + roomsize; i++) {
            RealMap[level][i][j].here = 0;
        }
    }
    if (direc & 1) {
        RealMap[level][x + door][y].d = 1;
        RealMap[level][x + door + 1][y].d = 1;
    }
    if (direc & 2) {
        RealMap[level][x + door][y + roomsize - 1].d = 2;
        RealMap[level][x + door + 1][y + roomsize - 1].d = 2;
    }
    if (direc & 4) {
        RealMap[level][x][y + door].d = 4;
        RealMap[level][x][y + door + 1].d = 4;
    }
    if (direc & 8) {
        RealMap[level][x + roomsize - 1][y + door].d = 8;
        RealMap[level][x + roomsize - 1][y + door + 1].d = 8;
    }
}

FOOT::FOOT(int level, int n, int xpos, int ypos, int s, unsigned char d, MAP_INFO (*RealMap)[80][80])
{
    int i;
    int j;
    int door;
    int roomsize;
    int exit;
    float blocksize;

    blocksize = 750.0f;
    x = xpos;
    y = ypos;
    roomNumber = n;
    live = 1;
    direc = 0;
    oldDirec = d;
    size = s;
    switch (s) {
    case 0:
        door = 1;
        roomsize = 4;
        break;
    case 1:
        door = 3;
        roomsize = 8;
        break;
    case 2:
        door = 7;
        roomsize = 16;
        break;
    }
    for (j = y; j < y + roomsize; j++) {
        for (i = x; i < x + roomsize; i++) {
            RealMap[level][i][j].here = n;
        }
    }
    pos[0] = blocksize * (x + roomsize / 2);
    pos[1] = blocksize * (y + roomsize / 2);
retry:
    exitNum = fieldrand(4000) / 1000;
    if (!exitNum) {
        exitNum = 1;
    }
    for (i = 0; i < 4; i++) {
        exitSize[i] = 0x80;
    }
    i = exitNum;
    while (i) {
        // Retail retries draws whose quotient is outside the four directions.
        switch (fieldrand(400) / 4) {
        case 0:
            if (!(direc & 1)) {
                direc |= 1;
                exitSize[0] = ChooseRoomSize();
                i--;
            }
            break;
        case 1:
            if (!(direc & 2)) {
                direc |= 2;
                exitSize[1] = ChooseRoomSize();
                i--;
            }
            break;
        case 2:
            if (!(direc & 4)) {
                direc |= 4;
                exitSize[2] = ChooseRoomSize();
                i--;
            }
            break;
        case 3:
            if (!(direc & 8)) {
                direc |= 8;
                exitSize[3] = ChooseRoomSize();
                i--;
            }
            break;
        }
    }
    if (direc & d) {
        switch (d) {
        case 1:
            exitSize[0] = 0x80;
            break;
        case 2:
            exitSize[1] = 0x80;
            break;
        case 4:
            exitSize[2] = 0x80;
            break;
        case 8:
            exitSize[3] = 0x80;
            break;
        }
        direc -= d;
        exitNum--;
        if (!exitNum) {
            goto retry;
        }
    }
    if (level == worldman->dungeonLevelNum - 1) {
        for (i = 0; i < 4; i++) {
            if (exitSize[i] != 0x80) {
                exitSize[i] = 1;
            }
        }
    }
    if (oldDirec & 1) {
        RealMap[level][x + door][y].d = 1;
        RealMap[level][x + door + 1][y].d = 1;
    }
    if (oldDirec & 2) {
        RealMap[level][x + door][y + roomsize - 1].d = 2;
        RealMap[level][x + door + 1][y + roomsize - 1].d = 2;
    }
    if (oldDirec & 4) {
        RealMap[level][x][y + door].d = 4;
        RealMap[level][x][y + door + 1].d = 4;
    }
    if (oldDirec & 8) {
        RealMap[level][x + roomsize - 1][y + door].d = 8;
        RealMap[level][x + roomsize - 1][y + door + 1].d = 8;
    }
}

int FOOT::Move(int level, int d, MAP_INFO (*RealMap)[80][80], int flag, int)
{
    int i;
    int j;
    int roomsize;
    int loopsize;
    int door;
    int ofs;

    if (exitSize[d] == 0x80) {
        return 0;
    }
    switch (size) {
    case 0:
        door = 1;
        roomsize = 4;
        break;
    case 1:
        door = 3;
        roomsize = 8;
        break;
    case 2:
        door = 7;
        roomsize = 16;
        break;
    }
    switch (exitSize[d]) {
    case 0:
        switch (size) {
        case 0:
            ofs = 0;
            break;
        case 1:
            ofs = 2;
            break;
        case 2:
            ofs = 6;
            break;
        }
        loopsize = 4;
        break;
    case 1:
        switch (size) {
        case 0:
            ofs = -2;
            break;
        case 1:
            ofs = 0;
            break;
        case 2:
            ofs = 4;
            break;
        }
        loopsize = 8;
        break;
    case 2:
        switch (size) {
        case 0:
            ofs = -6;
            break;
        case 1:
            ofs = -4;
            break;
        case 2:
            ofs = 0;
            break;
        }
        loopsize = 16;
        break;
    }
    switch (d) {
    case 0:
        nextX[d] = x + ofs;
        nextY[d] = y - loopsize;
        break;
    case 1:
        nextX[d] = x + ofs;
        nextY[d] = y + roomsize;
        break;
    case 2:
        nextX[d] = x - loopsize;
        nextY[d] = y + ofs;
        break;
    case 3:
        nextX[d] = x + roomsize;
        nextY[d] = y + ofs;
        break;
    }
    if (nextX[d] >= 80 || nextX[d] < 0) {
        return 0;
    }
    if (nextY[d] >= 80 || nextY[d] < 0) {
        return 0;
    }
    for (j = nextY[d]; j < nextY[d] + loopsize; j++) {
        for (i = nextX[d]; i < nextX[d] + loopsize; i++) {
            if (i >= 80 || j >= 80) {
                return 0;
            }
            if (RealMap[level][i][j].here != 15) {
                return 0;
            }
        }
    }
    if (!flag) {
        return 1;
    }
    switch (d) {
    case 0:
        RealMap[level][x + door][y].d = 1;
        RealMap[level][x + door + 1][y].d = 1;
        break;
    case 1:
        RealMap[level][x + door][y + roomsize - 1].d = 2;
        RealMap[level][x + door + 1][y + roomsize - 1].d = 2;
        break;
    case 2:
        RealMap[level][x][y + door].d = 4;
        RealMap[level][x][y + door + 1].d = 4;
        break;
    case 3:
        RealMap[level][x + roomsize - 1][y + door].d = 8;
        RealMap[level][x + roomsize - 1][y + door + 1].d = 8;
        break;
    }
    return 1;
}

unsigned char FOOT::CheckDirection(int level, MAP_INFO (*RealMap)[80][80])
{
    int roomsize;
    int door;
    int d;

    d = 0;
    switch (size) {
    case 0:
        roomsize = 4;
        door = 1;
        break;
    case 1:
        roomsize = 8;
        door = 3;
        break;
    case 2:
        roomsize = 16;
        door = 7;
        break;
    }
    if (y - 1 > 0) {
        if (RealMap[level][x + door][y].d && RealMap[level][x + door][y - 1].d && RealMap[level][x + door + 1][y - 1].d) {
            RealMap[level][x + door][y].next = RealMap[level][x + door][y - 1].here;
            RealMap[level][x + door + 1][y].next = RealMap[level][x + door][y - 1].here;
            d |= 1;
        }
    }
    if (y + roomsize < 80) {
        if (RealMap[level][x + door][y + roomsize - 1].d && RealMap[level][x + door][y + roomsize].d && RealMap[level][x + door + 1][y + roomsize].d) {
            RealMap[level][x + door][y + roomsize - 1].next = RealMap[level][x + door][y + roomsize].here;
            RealMap[level][x + door + 1][y + roomsize - 1].next = RealMap[level][x + door + 1][y + roomsize].here;
            d |= 2;
        }
    }
    if (x - 1 > 0) {
        if (RealMap[level][x][y + door].d && RealMap[level][x - 1][y + door].d && RealMap[level][x - 1][y + door + 1].d) {
            RealMap[level][x][y + door].next = RealMap[level][x - 1][y + door].here;
            RealMap[level][x][y + door + 1].next = RealMap[level][x - 1][y + door + 1].here;
            d |= 4;
        }
    }
    if (x + roomsize < 80) {
        if (RealMap[level][x + roomsize - 1][y + door].d && RealMap[level][x + roomsize][y + door].d && RealMap[level][x + roomsize][y + door + 1].d) {
            RealMap[level][x + roomsize - 1][y + door].next = RealMap[level][x + roomsize][y + door].here;
            RealMap[level][x + roomsize - 1][y + door + 1].next = RealMap[level][x + roomsize][y + door + 1].here;
            d |= 8;
        }
    }
    return d;
}

// Sets the frame clear color, as in areab0. Inferred inline API; the name is ours.
static inline void SetBgColor(ccSystem* sys, unsigned int color)
{
    sys->bgColor = color & 0xFFFFFF;
    *(unsigned long*)&sys->db.clear0.rgbaq = *(unsigned long*)&sys->db.clear1.rgbaq = (unsigned long)(sys->bgColor | 0x80000000) | ((unsigned long)0x3F800000 << 32);
}

// Looks up the edited dungeon for an event area and entry code. Inferred inline API; the name is ours.
static inline EDITDUNGEON* FindEditDungeon(int val, int idx)
{
    int i;

    if (worldman->GetFieldType() == 4 && idx == 0) {
        return 0;
    }
    if (val) {
        for (i = 0; i < sizeof(EditDungeon) / sizeof(EditDungeon[0]); i++) {
            if (val == EditDungeon[i].evNumber && idx == EditDungeon[i].index) {
                return &EditDungeon[i];
            }
        }
    }
    return 0;
}

// Layer setters for the map masks and the font. Inferred inline APIs; the names are ours.
static inline void SetMaskLayer(ccMask* m, ccLayer* l)
{
    m->layer = l;
}

static inline void SetKanjiLayer(ccKanji* k, ccLayer* l)
{
    k->layer = l;
}

DUNGEON::DUNGEON(int c)
{
    int i;
    int j;
    int k;

    roomEnterFlag = 1;
    mapHideFlag = 0;
    gimIdx = 0;
    symFlag = 0;
    lockNum = 0;
    lockOff = 0;
    doorAnm = 0;
    lakeFlag = 0;
    isEventArea = worldman->GetEventAreaNumber();
    if (isEventArea && worldman->GetFieldType() == 4 && !c) {
        isEventArea = 0;
    }
    clutAnm = 0;
    tree = 0;
    sceVu0FVECTOR amb = { 0.2f, 0.2f, 0.2f, 1.0f };
    level = 0;
    blockObject = 0;
    for (i = 0; i < 3; ++i) {
        water[i] = 0;
    }
    for (i = 0; i < 20; ++i) {
        leaf[i] = 0;
    }
    directLight = 0;
    for (i = 0; i < 32; ++i) {
        roomlight[i] = 0;
    }
    gimPos = new GIMPOS[750];
    for (i = 0; i < 750; ++i) {
        gimPos[i].type = -1;
    }
    type = worldman->GetDungeonType();
    if (worldman->texType == 1) {
        ccs = ccStream::GetCCSAdrs(DungeonName2[worldman->GetDungeonType() * 2 + 1]);
    }
    else {
        ccs = ccStream::GetCCSAdrs(DungeonName[worldman->GetDungeonType() * 2 + 1]);
    }
    for (i = 0; i < 64; ++i) {
        clut0[i] = 0;
        clut1[i] = 0;
    }
    if (type == 8 || type == 9) {
        switch (worldman->GetBG()) {
        case 1:
            SetClutList("c1");
            break;
        case 2:
            SetClutList("c2");
            break;
        case 3:
            SetClutList("c3");
            break;
        }
    }
    else {
        switch (type) {
        case 0:
        case 1:
        case 2:
        case 3:
            if (worldman->clutType == 3) {
                SetClutList("c1");
            }
            if (worldman->clutType == 4) {
                SetClutList("c2");
            }
            break;
        }
    }
    ishack = worldman->hackFlag;
    for (i = 0; i < 10; ++i) {
        object[i] = 0;
        anmobj[i] = 0;
        anmobj2[i] = 0;
    }
    code = c;
    center[0] = 0.0f;
    center[1] = 0.0f;
    kanji[0] = ccInitKanji(16, 0);
    kanji[0]->ctrl |= 0x10;
    SetKanjiLayer(kanji[0], fontLayer);
    fog = 0;
    fogParam = dungeonFog;
    fogIndex = 0;
    if (worldman->clutType == 2 && !worldman->texType) {
        if (type == 8 || type == 9) {
            fogParam = dungeonFog_forest;
            fogIndex = worldman->GetBG();
        }
        else if (type >= 4) {
            fogParam = dungeonFog_hacked;
            fogIndex = type - 4;
        }
        else {
            fogParam = dungeonFog;
            fogIndex = type;
        }
    }
    if (worldman->clutType == 3 && !worldman->texType) {
        if (type == 8 || type == 9) {
            fogParam = dungeonFog_forest;
            fogIndex = worldman->GetBG();
        }
        else if (type >= 4) {
            fogParam = dungeonFog_hacked_C1;
            fogIndex = type - 4;
        }
        else {
            fogParam = dungeonFog_C1;
            fogIndex = type;
        }
    }
    if (worldman->clutType == 4 && !worldman->texType) {
        if (type == 8 || type == 9) {
            fogParam = dungeonFog_forest;
            fogIndex = worldman->GetBG();
        }
        else if (type >= 4) {
            fogParam = dungeonFog_hacked_C2;
            fogIndex = type - 4;
        }
        else {
            fogParam = dungeonFog_C2;
            fogIndex = type;
        }
    }
    if (worldman->clutType == 2 && worldman->texType == 1) {
        if (type == 8 || type == 9) {
            fogParam = dungeonFog_forest;
            fogIndex = worldman->GetBG();
        }
        else if (type >= 4) {
            fogParam = dungeonFog_hacked_TEX;
            fogIndex = type - 4;
        }
        else {
            fogParam = dungeonFog_TEX;
            fogIndex = type;
        }
    }
    if (worldman->clutType == 3 && worldman->texType == 1) {
        if (type == 8 || type == 9) {
            fogParam = dungeonFog_forest;
            fogIndex = worldman->GetBG();
        }
        else if (type >= 4) {
            fogParam = dungeonFog_hacked_TEX_C1;
            fogIndex = type - 4;
        }
        else {
            fogParam = dungeonFog_TEX_C1;
            fogIndex = type;
        }
    }
    if (worldman->clutType == 4 && worldman->texType == 1) {
        if (type == 8 || type == 9) {
            fogParam = dungeonFog_forest;
            fogIndex = worldman->GetBG();
        }
        else if (type >= 4) {
            fogParam = dungeonFog_hacked_TEX_C2;
            fogIndex = type - 4;
        }
        else {
            fogParam = dungeonFog_TEX_C2;
            fogIndex = type;
        }
    }
    int r = fogParam[fogIndex * 9];
    int g = fogParam[fogIndex * 9 + 1];
    int b = fogParam[fogIndex * 9 + 2];
    amb[0] = fogParam[fogIndex * 9 + 6] / 255.0f;
    amb[1] = fogParam[fogIndex * 9 + 7] / 255.0f;
    amb[2] = fogParam[fogIndex * 9 + 8] / 255.0f;
    fog = (b << 16) | (g << 8) | r;
    cc3d->SetFog(fogParam[fogIndex * 9 + 3], fogParam[fogIndex * 9 + 4], 0.0f, fogParam[fogIndex * 9 + 5], fog);
    SetBgColor(ccSys, fog);
    cc3d->SetAmbient(amb);
    worldman->mapLayer = new ccLayer(50, 0);
    worldman->mapLayer->SetFrame(340.0f, 28.0f, 160.0f, 160.0f, 80.0f, 80.0f, 1.0f, 1.0f);
    map1 = new ccMask(50, 5);
    SetMaskLayer(map1, worldman->mapLayer);
    if (worldman->texType == 1) {
        map1->SetTex(DungeonName2[worldman->GetDungeonType() * 2 + 1], "TEX_xdsmap01", 1);
    }
    else {
        map1->SetTex(DungeonName[worldman->GetDungeonType() * 2 + 1], "TEX_xdsmap01", 1);
    }
    map = new ccMask(2, 0);
    SetMaskLayer(map, worldman->mapLayer);
    if (worldman->texType == 1) {
        map->SetTex(DungeonName2[worldman->GetDungeonType() * 2 + 1], "TEX_xdsmap01", 1);
    }
    else {
        map->SetTex(DungeonName[worldman->GetDungeonType() * 2 + 1], "TEX_xdsmap01", 1);
    }
    map2 = new ccMask(2, 0);
    SetMaskLayer(map2, worldman->mapLayer);
    if (worldman->texType == 1) {
        map2->SetTex(DungeonName2[worldman->GetDungeonType() * 2 + 1], "TEX_xdsmap02", 1);
    }
    else {
        map2->SetTex(DungeonName[worldman->GetDungeonType() * 2 + 1], "TEX_xdsmap02", 1);
    }
    map3 = new ccMask(50, 5);
    SetMaskLayer(map3, worldman->mapLayer);
    map3->SetTex("xallow0", "TEX_xallow0", 1);
    for (k = 0; k < 10; ++k) {
        UpRoom[k] = 15;
        DownRoom[k] = 15;
    }
    for (i = 0; i < 10; ++i) {
        for (j = 0; j < 15; ++j) {
            animIdx[i][j].info = 0;
            flag[i][j] = 0;
            room[i][j] = 0;
            minimap[i][j].flag = 0;
        }
    }
    for (k = 0; k < 10; ++k) {
        for (i = 0; i < 80; ++i) {
            for (j = 0; j < 80; ++j) {
                realmap[k][i][j].d = 0;
                realmap[k][i][j].next = 15;
                realmap[k][i][j].here = 15;
            }
        }
    }
    for (i = 0; i < 150; ++i) {
        roomdata[i].floor = 10;
    }
    edit = FindEditDungeon(worldman->eventAreaNumber, code);
    if (edit) {
        for (i = 0; i < edit->roomnum; ++i) {
            memcpy(&roomdata[i], &edit->roomname[i], sizeof(ROOMDATA));
        }
    }
    sceVu0FVECTOR color = { 0.7f, 0.7f, 0.7f, 0.0f };
    sceVu0FVECTOR rot = { 0.0f, 0.0f, 0.0f, 0.0f };
    rot[0] = -0.8f;
    rot[1] = 0.0f;
    rot[2] = -0.6f;
    envLight[0] = new ccDistantLight;
    sceVu0CopyVector(envLight[0]->color, color);
    envLight[0]->SetMatrix_RotZYX(rot);
    AddLight(envLight[0]);
    worldman->SetLightDirection(envLight[0]);
    for (k = 0; k < 10; ++k) {
        for (j = 0; j < 200; ++j) {
            for (i = 0; i < 200; ++i) {
                smallmap[k][i][j] = 0;
            }
        }
    }
    desc.flag = 0x50;
    desc.psm = 0;
    desc.tw = 7;
    desc.th = 7;
    desc.aref = 0x70;
    desc.mipmap = 0;
    desc.pos[0].x = 896;
    desc.pos[0].y = 0;
    ccTexChunk* texc = new ccTexChunk(&nullTexIndex, &nullClutIndex, &desc);
    texChunk = texc;
    for (i = 0; i < 4; ++i) {
        door[i] = 0;
    }
    worldman->specialRoom = -1;
    BG[0] = 0;
    BG[1] = 0;
    BG[2] = 0;
    BG[3] = 0;
    BG[4] = 0;
    for (i = 0; i < 5; ++i) {
        firefly[i] = 0;
    }
    if (type == 8) {
        effccs = ccStream::GetCCSAdrs("field_eff");
        switch (worldman->GetBG()) {
        case 0:
            BG[0] = new ccClump((ccClumpChunk*)ccs->GetChunkAdrsF("CMP_o_bac_l0_", 0));
            BG[1] = new ccClump((ccClumpChunk*)ccs->GetChunkAdrsF("CMP_o_bac_m0_", 0));
            BG[2] = new ccClump((ccClumpChunk*)ccs->GetChunkAdrsF("CMP_o_clo_l0_", 0));
            BG[3] = new ccClump((ccClumpChunk*)ccs->GetChunkAdrsF("CMP_o_clo_m0_", 0));
            break;
        case 1:
            BG[0] = new ccClump((ccClumpChunk*)ccs->GetChunkAdrsF("CMP_o_bac_l1_", 0));
            BG[1] = new ccClump((ccClumpChunk*)ccs->GetChunkAdrsF("CMP_o_bac_m1_", 0));
            BG[2] = new ccClump((ccClumpChunk*)ccs->GetChunkAdrsF("CMP_o_clo_l1_", 0));
            BG[3] = new ccClump((ccClumpChunk*)ccs->GetChunkAdrsF("CMP_o_clo_m1_", 0));
            break;
        case 2:
            BG[0] = new ccClump((ccClumpChunk*)ccs->GetChunkAdrsF("CMP_o_bac_l2_", 0));
            BG[1] = new ccClump((ccClumpChunk*)ccs->GetChunkAdrsF("CMP_o_bac_m2_", 0));
            BG[2] = new ccClump((ccClumpChunk*)ccs->GetChunkAdrsF("CMP_o_clo_l2_", 0));
            BG[3] = new ccClump((ccClumpChunk*)ccs->GetChunkAdrsF("CMP_o_clo_m2_", 0));
            break;
        case 3:
            BG[0] = new ccClump((ccClumpChunk*)ccs->GetChunkAdrsF("CMP_o_bac_l3_", 0));
            BG[1] = new ccClump((ccClumpChunk*)ccs->GetChunkAdrsF("CMP_o_bac_m3_", 0));
            BG[2] = new ccClump((ccClumpChunk*)ccs->GetChunkAdrsF("CMP_o_clo_l3_", 0));
            BG[3] = new ccClump((ccClumpChunk*)ccs->GetChunkAdrsF("CMP_o_clo_m3_", 0));
            break;
        }
        BG[0]->SetFogSw(0);
        BG[1]->SetFogSw(0);
        BG[2]->SetFogSw(0);
        BG[3]->SetFogSw(0);
    }
    if (type == 9) {
        effccs = ccStream::GetCCSAdrs("field_eff");
        switch (worldman->GetBG()) {
        case 0:
            BG[0] = new ccClump((ccClumpChunk*)ccs->GetChunkAdrsF("CMP_o_bac_l0_", 0));
            BG[1] = new ccClump((ccClumpChunk*)ccs->GetChunkAdrsF("CMP_o_bac_m0_", 0));
            BG[2] = new ccClump((ccClumpChunk*)ccs->GetChunkAdrsF("CMP_o_ero_l0_", 0));
            BG[3] = new ccClump((ccClumpChunk*)ccs->GetChunkAdrsF("CMP_o_ero_m0_", 0));
            BG[4] = new ccClump((ccClumpChunk*)ccs->GetChunkAdrsF("CMP_o_ero_s0_", 0));
            break;
        case 1:
            BG[0] = new ccClump((ccClumpChunk*)ccs->GetChunkAdrsF("CMP_o_bac_l1_", 0));
            BG[1] = new ccClump((ccClumpChunk*)ccs->GetChunkAdrsF("CMP_o_bac_m1_", 0));
            BG[2] = new ccClump((ccClumpChunk*)ccs->GetChunkAdrsF("CMP_o_ero_l1_", 0));
            BG[3] = new ccClump((ccClumpChunk*)ccs->GetChunkAdrsF("CMP_o_ero_m1_", 0));
            BG[4] = new ccClump((ccClumpChunk*)ccs->GetChunkAdrsF("CMP_o_ero_s1_", 0));
            break;
        case 2:
            BG[0] = new ccClump((ccClumpChunk*)ccs->GetChunkAdrsF("CMP_o_bac_l2_", 0));
            BG[1] = new ccClump((ccClumpChunk*)ccs->GetChunkAdrsF("CMP_o_bac_m2_", 0));
            BG[2] = new ccClump((ccClumpChunk*)ccs->GetChunkAdrsF("CMP_o_ero_l2_", 0));
            BG[3] = new ccClump((ccClumpChunk*)ccs->GetChunkAdrsF("CMP_o_ero_m2_", 0));
            BG[4] = new ccClump((ccClumpChunk*)ccs->GetChunkAdrsF("CMP_o_ero_s2_", 0));
            break;
        case 3:
            BG[0] = new ccClump((ccClumpChunk*)ccs->GetChunkAdrsF("CMP_o_bac_l3_", 0));
            BG[1] = new ccClump((ccClumpChunk*)ccs->GetChunkAdrsF("CMP_o_bac_m3_", 0));
            BG[2] = new ccClump((ccClumpChunk*)ccs->GetChunkAdrsF("CMP_o_ero_l3_", 0));
            BG[3] = new ccClump((ccClumpChunk*)ccs->GetChunkAdrsF("CMP_o_ero_m3_", 0));
            BG[4] = new ccClump((ccClumpChunk*)ccs->GetChunkAdrsF("CMP_o_ero_s3_", 0));
            break;
        }
        BG[0]->SetFogSw(0);
        BG[1]->SetFogSw(0);
        BG[2]->SetFogSw(0);
        BG[3]->SetFogSw(0);
        BG[4]->SetFogSw(0);
    }
    for (i = 0; i < 60; ++i) {
        fire[i] = 0;
    }
    if (type == 9) {
        objTexGrp = (ccBltGrpChunk*)ccs->GetChunkAdrsF("BLT_obj", 0);
    }
}

DUNGEON::~DUNGEON()
{
    int i;
    int j;

    for (i = 0; i < 60; i++) {
        delete fire[i];
    }
    for (i = 0; i < 20; i++) {
        delete leaf[i];
    }
    delete tree;
    delete clutAnm;
    delete texChunk;
    delete kanji[0];
    for (i = 0; i < 3; i++) {
        delete water[i];
    }
    for (i = 0; i < 5; i++) {
        delete BG[i];
    }
    delete blockObject;
    blockObject = 0;
    for (i = 0; i < 4; i++) {
        delete door[i];
    }
    if (directLight) {
        cc3d->lightGrp.DelGrp(directLight);
    }
    for (i = 0; i < 10; i++) {
        for (j = 0; j < 15; j++) {
            delete room[i][j];
        }
    }
    for (i = 0; i < 5; i++) {
        delete firefly[i];
    }
    DelLight(envLight[0]);
    delete envLight[0];
    delete[] gimPos;
    delete map;
    delete map1;
    delete map2;
    delete map3;
    delete worldman->mapLayer;
    for (i = 0; i < 10; i++) {
        delete object[i];
        delete anmobj[i];
        delete anmobj2[i];
    }
    for (i = 0; i < 32; i++) {
        delete roomlight[i];
    }
}

void DUNGEON::MakeRoom(int idx, FOOT* foot, ROOM_INFO* info, int num)
{
    int k;
    int r;
    int exit;
    unsigned char direc;
    sceVu0FVECTOR rot = { 0.0f, 0.0f, 0.0f, 1.0f };
    sceVu0FVECTOR p = { 0.0f, 0.0f, 0.0f, 1.0f };
    sceVu0FVECTOR circlePos;
    ccCoord* coord;
    ccSubstSearchResult result;
    ccSubstSearchResult result2;
    ccSubstSearchResult result3;
    ccSubstSearchResult result4;
    char* symroom[10] = { "ANM_sd1m0n90", "ANM_sd2m0n90", "ANM_sd3m0n90", "ANM_sd5m0n90", "ANM_sd1m0n90",
                          "ANM_sd2m0n90", "ANM_sd3m0n90", "ANM_sd5m0n90", "ANM_sd4m0n80", "ANM_sd4m0n80" };
    char name[128];

    direc = foot->CheckDirection(level, realmap);
    if (idx == UpRoom[level]) {
        direc |= 16;
    }
    if (idx == DownRoom[level]) {
        direc |= 32;
    }
    for (k = 0; k < num; k++) {
        if (direc == info[k].exit) {
            r = fieldrand(info[k].num);
            room[level][idx] = new ccAnm;
            exit = 0;
            if (direc & 1) {
                exit++;
            }
            if (direc & 2) {
                exit++;
            }
            if (direc & 4) {
                exit++;
            }
            if (direc & 8) {
                exit++;
            }
            if (!(direc & 16) && !(direc & 32)) {
                if (type != 8 && type != 9) {
                    if (exit == 1 && foot->size == 1 && level == worldman->dungeonLevelNum - 1 && !symFlag) {
                        room[level][idx]->SetAnm((ccAnmChunk*)ccs->GetChunkAdrsF(symroom[type], 0), 0);
                        symFlag = 1;
                        symFloor = level;
                        symBlock = idx;
                    }
                    else {
                        room[level][idx]->SetAnm((ccAnmChunk*)ccs->GetChunkAdrsF(info[k].roomobj[r], 0), 0);
                    }
                }
                else if (exit == 1 && foot->size == 1 && !lakeFlag) {
                    room[level][idx]->SetAnm((ccAnmChunk*)ccs->GetChunkAdrsF(symroom[type], 0), 0);
                    lakeFlag = 1;
                    symFloor = level;
                    symBlock = idx;
                }
                else {
                    room[level][idx]->SetAnm((ccAnmChunk*)ccs->GetChunkAdrsF(info[k].roomobj[r], 0), 0);
                }
            }
            else {
                room[level][idx]->SetAnm((ccAnmChunk*)ccs->GetChunkAdrsF(info[k].roomobj[r], 0), 0);
            }
            room[level][idx]->AnimateForward();
            animIdx[level][idx].k = k;
            animIdx[level][idx].r = r;
            animIdx[level][idx].size = foot->size;
            animIdx[level][idx].info = info;
            rotate[level][idx] = info[k].r;
            pos[level][idx][0] = foot->pos[0];
            pos[level][idx][1] = foot->pos[1];
            rot[2] = rotate[level][idx];
            p[0] = pos[level][idx][0];
            p[1] = pos[level][idx][1];
            room[level][idx]->SetMatrix_PosRotZYX(p, rot);
            minimap[level][idx].size = foot->size;
            minimap[level][idx].direc = 128;
            if (direc & 32) {
                minimap[level][idx].direc = 4;
            }
            else if (direc & 16) {
                minimap[level][idx].direc = 3;
            }
            else if (exit == 2 && (direc & 1) && (direc & 2)) {
                minimap[level][idx].direc = 5;
            }
            else if (exit == 2 && (direc & 4) && (direc & 8)) {
                minimap[level][idx].direc = 5;
            }
            else {
                if (exit == 2) {
                    minimap[level][idx].direc = 6;
                }
                else if (exit == 3) {
                    minimap[level][idx].direc = 0;
                }
                else if (exit == 4) {
                    minimap[level][idx].direc = 1;
                }
                else if (exit == 1) {
                    if (minimap[level][idx].direc == 128) {
                        minimap[level][idx].direc = 2;
                    }
                }
            }
            if (direc & 16) {
                if (type != 8 && type != 9) {
                    strcpy(name, "OBJ_0ppp");
                    coord = (ccCoord*)room[level][idx]->GetSubstAdrsF(name, false);
                    coord->UpdateLWMatrix();
                    CopyWorldPosition(coord, circlePos);
                    sceVu0CopyVector(startpos[0][level], circlePos);
                    if (rotate[level][idx] == 0.0f) {
                        startpos[0][level][3] = 3.1415927f;
                    }
                    if (rotate[level][idx] == 3.1415927f) {
                        startpos[0][level][3] = 0.0f;
                    }
                    if (rotate[level][idx] == 1.5707964f) {
                        startpos[0][level][3] = -1.5707964f;
                    }
                    if (rotate[level][idx] == -1.5707964f) {
                        startpos[0][level][3] = 1.5707964f;
                    }
                }
                else {
                    sceVu0CopyVector(startpos[0][0], p);
                    if (worldman->GetFieldType() == 4 && code == 0) {
                        if (level == 0 && idx == 0) {
                            if (rotate[level][idx] == 0.0f) {
                                startpos[0][level][3] = 3.1415927f;
                            }
                            if (rotate[level][idx] == 3.1415927f) {
                                startpos[0][level][3] = 0.0f;
                            }
                            if (rotate[level][idx] == 1.5707964f) {
                                startpos[0][level][3] = -1.5707964f;
                            }
                            if (rotate[level][idx] == -1.5707964f) {
                                startpos[0][level][3] = 1.5707964f;
                            }
                        }
                    }
                }
            }
            if (direc & 32) {
                strcpy(name, "OBJ_0ppp");
                coord = (ccCoord*)room[level][idx]->GetSubstAdrsF(name, false);
                coord->UpdateLWMatrix();
                CopyWorldPosition(coord, circlePos);
                sceVu0CopyVector(startpos[1][level], circlePos);
                if (rotate[level][idx] == 0.0f) {
                    startpos[1][level][3] = 3.1415927f;
                }
                if (rotate[level][idx] == 3.1415927f) {
                    startpos[1][level][3] = 0.0f;
                }
                if (rotate[level][idx] == 1.5707964f) {
                    startpos[1][level][3] = -1.5707964f;
                }
                if (rotate[level][idx] == -1.5707964f) {
                    startpos[1][level][3] = 1.5707964f;
                }
            }
            SetAllGim(idx);
            DeleteRoom(level, idx);
            return;
        }
    }
}

void DUNGEON::SetAllGim(int idx)
{
    int i;
    sceVu0FVECTOR rot = { 0.0f, 0.0f, 0.0f, 1.0f };
    sceVu0FVECTOR p = { 0.0f, 0.0f, 0.0f, 1.0f };
    sceVu0FVECTOR circlePos;
    sceVu0FVECTOR tmp;
    sceVu0FVECTOR tmp2;
    sceVu0FVECTOR dirc;
    sceVu0FMATRIX m;
    ccCoord* coord;
    ccSubstSearchResult result;
    ccSubstSearchResult result2;
    ccSubstSearchResult result3;
    ccSubstSearchResult result4;
    sceVu0FVECTOR ofs;

    rot[1] = 0.0f;
    rot[0] = 0.0f;
    rot[2] = rotate[level][idx];
    rot[3] = 1.0f;
    result.num = 0;
    room[level][idx]->GetSubstAdrs("OBJ_0ppi*", &result);
    p[0] = pos[level][idx][0];
    p[1] = pos[level][idx][1];
    p[2] = 0.0f;
    for (i = 0; i < result.num; i++) {
        coord = (ccCoord*)result.tbl[i].adrs;
        coord->UpdateLWMatrix();
        CopyWorldPosition(coord, circlePos);
        tmp[0] = 0.0f;
        tmp[1] = -150.0f;
        tmp[2] = 0.0f;
        tmp[3] = 1.0f;
        sceVu0ApplyMatrix(tmp, coord->lwMatrix, tmp);
        sceVu0SubVector(tmp2, tmp, circlePos);
        dirc[0] = 0.0f;
        dirc[1] = 0.0f;
        dirc[2] = atan2(tmp2[0], -1.0f * tmp2[1]);
        dirc[3] = 0.0f;
        if (CheckEntryItemBox(level, idx) == 1) {
            StoreGimmickPosition(this, circlePos, dirc, idx, 0);
        }
    }
    rot[1] = 0.0f;
    rot[0] = 0.0f;
    rot[2] = rotate[level][idx];
    rot[3] = 1.0f;
    result2.num = 0;
    room[level][idx]->GetSubstAdrs("OBJ_0ppm*", &result2);
    p[0] = pos[level][idx][0];
    p[1] = pos[level][idx][1];
    p[2] = 0.0f;
    for (i = 0; i < result2.num; i++) {
        coord = (ccCoord*)result2.tbl[i].adrs;
        coord->UpdateLWMatrix();
        CopyWorldPosition(coord, circlePos);
        tmp[0] = 0.0f;
        tmp[1] = -150.0f;
        tmp[2] = 0.0f;
        tmp[3] = 1.0f;
        sceVu0ApplyMatrix(tmp, coord->lwMatrix, tmp);
        sceVu0SubVector(tmp2, tmp, circlePos);
        dirc[0] = 0.0f;
        dirc[1] = 0.0f;
        dirc[2] = atan2f(tmp2[0], tmp2[1]);
        dirc[2] = atan2f(tmp[0], tmp[1]);
        dirc[3] = 0.0f;
        if (CheckEntryCircle(level, idx) == 1) {
            StoreGimmickPosition(this, circlePos, dirc, idx, 1);
        }
    }
    rot[1] = 0.0f;
    rot[0] = 0.0f;
    rot[2] = rotate[level][idx];
    rot[3] = 1.0f;
    result3.num = 0;
    room[level][idx]->GetSubstAdrs("OBJ_0ppg", &result3);
    p[0] = pos[level][idx][0];
    p[1] = pos[level][idx][1];
    p[2] = 0.0f;
    for (i = 0; i < result3.num; i++) {
        coord = (ccCoord*)result3.tbl[i].adrs;
        coord->UpdateLWMatrix();
        CopyWorldPosition(coord, circlePos);
        sceVu0CopyMatrix(m, coord->lwMatrix);
        m[3][0] = 0.0f;
        m[3][1] = 0.0f;
        m[3][2] = 0.0f;
        MatrixZDirection(dirc, m);
        StoreGimmickPosition(this, circlePos, dirc, idx, 2);
    }
    rot[1] = 0.0f;
    rot[0] = 0.0f;
    rot[2] = rotate[level][idx];
    rot[3] = 1.0f;
    result3.num = 0;
    room[level][idx]->GetSubstAdrs("OBJ_o_fountain_l0_", &result3);
    p[0] = pos[level][idx][0];
    p[1] = pos[level][idx][1];
    p[2] = 0.0f;
    for (i = 0; i < result3.num; i++) {
        coord = (ccCoord*)result3.tbl[i].adrs;
        coord->UpdateLWMatrix();
        CopyWorldPosition(coord, circlePos);
        sceVu0CopyMatrix(m, coord->lwMatrix);
        m[3][0] = 0.0f;
        m[3][1] = 0.0f;
        m[3][2] = 0.0f;
        MatrixZDirection(dirc, m);
        StoreGimmickPosition(this, circlePos, dirc, idx, 2);
    }
    rot[1] = 0.0f;
    rot[0] = 0.0f;
    rot[2] = rotate[level][idx];
    rot[3] = 1.0f;
    result4.num = 0;
    room[level][idx]->GetSubstAdrs("OBJ_0ps0*", &result4);
    p[0] = pos[level][idx][0];
    p[1] = pos[level][idx][1];
    p[2] = 0.0f;
    for (i = 0; i < result4.num; i++) {
        ofs[0] = 0.0f;
        ofs[1] = -400.0f;
        ofs[2] = 0.0f;
        ofs[3] = 0.0f;
        coord = (ccCoord*)result4.tbl[i].adrs;
        coord->UpdateLWMatrix();
        CopyWorldPosition(coord, circlePos);
        sceVu0ApplyMatrix(ofs, coord->lwMatrix, ofs);
        sceVu0AddVector(circlePos, ofs, circlePos);
        sceVu0CopyMatrix(m, coord->lwMatrix);
        m[3][0] = 0.0f;
        m[3][1] = 0.0f;
        m[3][2] = 0.0f;
        MatrixZDirection(dirc, m);
        if (fieldrand(100) > 30) {
            StoreGimmickPosition(this, circlePos, dirc, idx, 3);
        }
    }
    rot[1] = 0.0f;
    rot[0] = 0.0f;
    rot[2] = rotate[level][idx];
    rot[3] = 1.0f;
    result4.num = 0;
    room[level][idx]->GetSubstAdrs("OBJ_0ps1*", &result4);
    p[0] = pos[level][idx][0];
    p[1] = pos[level][idx][1];
    p[2] = 0.0f;
    for (i = 0; i < result4.num; i++) {
        ofs[0] = -200.0f;
        ofs[1] = -100.0f;
        ofs[2] = 150.0f;
        ofs[3] = 0.0f;
        coord = (ccCoord*)result4.tbl[i].adrs;
        coord->UpdateLWMatrix();
        CopyWorldPosition(coord, circlePos);
        sceVu0ApplyMatrix(ofs, coord->lwMatrix, ofs);
        sceVu0AddVector(circlePos, ofs, circlePos);
        sceVu0CopyMatrix(m, coord->lwMatrix);
        m[3][0] = 0.0f;
        m[3][1] = 0.0f;
        m[3][2] = 0.0f;
        MatrixZDirection(dirc, m);
        if (fieldrand(100) > 30) {
            StoreGimmickPosition(this, circlePos, dirc, idx, 4);
        }
    }
    rot[1] = 0.0f;
    rot[0] = 0.0f;
    rot[2] = rotate[level][idx];
    rot[3] = 1.0f;
    result4.num = 0;
    room[level][idx]->GetSubstAdrs("OBJ_0ps2*", &result4);
    p[0] = pos[level][idx][0];
    p[1] = pos[level][idx][1];
    p[2] = 0.0f;
    for (i = 0; i < result4.num; i++) {
        ofs[0] = 0.0f;
        ofs[1] = 0.0f;
        ofs[2] = 150.0f;
        ofs[3] = 0.0f;
        coord = (ccCoord*)result4.tbl[i].adrs;
        coord->UpdateLWMatrix();
        CopyWorldPosition(coord, circlePos);
        sceVu0ApplyMatrix(ofs, coord->lwMatrix, ofs);
        sceVu0AddVector(circlePos, ofs, circlePos);
        sceVu0CopyMatrix(m, coord->lwMatrix);
        m[3][0] = 0.0f;
        m[3][1] = 0.0f;
        m[3][2] = 0.0f;
        MatrixZDirection(dirc, m);
        if (fieldrand(100) > 30) {
            StoreGimmickPosition(this, circlePos, dirc, idx, 5);
        }
    }
    rot[1] = 0.0f;
    rot[0] = 0.0f;
    rot[2] = rotate[level][idx];
    rot[3] = 1.0f;
    result4.num = 0;
    room[level][idx]->GetSubstAdrs("OBJ_0ps3*", &result4);
    p[0] = pos[level][idx][0];
    p[1] = pos[level][idx][1];
    p[2] = 0.0f;
    for (i = 0; i < result4.num; i++) {
        ofs[0] = 0.0f;
        ofs[1] = -150.0f;
        ofs[2] = 0.0f;
        ofs[3] = 0.0f;
        coord = (ccCoord*)result4.tbl[i].adrs;
        coord->UpdateLWMatrix();
        CopyWorldPosition(coord, circlePos);
        sceVu0ApplyMatrix(ofs, coord->lwMatrix, ofs);
        sceVu0AddVector(circlePos, ofs, circlePos);
        sceVu0CopyMatrix(m, coord->lwMatrix);
        m[3][0] = 0.0f;
        m[3][1] = 0.0f;
        m[3][2] = 0.0f;
        MatrixZDirection(dirc, m);
        if (fieldrand(100) > 30) {
            StoreGimmickPosition(this, circlePos, dirc, idx, 6);
        }
    }
}

INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit987_6F6750);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit988_6F6760);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit989_6F6770);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit990_6F6780);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit991_6F6790);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit992_6F67A0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit993_6F67B0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit994_6F67C0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit995_6F67D0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit996_6F67E0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit997_6F67F0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit998_6F6800);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit999_6F6810);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1000_6F6820);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1001_6F6830);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1002_6F6840);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1003_6F6850);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1004_6F6860);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1005_6F6870);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1006_6F6880);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1007_6F6890);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1008_6F68A0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1009_6F68B0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1010_6F68C0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1011_6F68D0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1012_6F68E0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1013_6F68F0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1014_6F6900);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1015_6F6910);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1016_6F6920);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1017_6F6930);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1018_6F6940);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1019_6F6950);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1020_6F6960);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1021_6F6970);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1022_6F6980);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1023_6F6990);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1024_6F69A0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1025_6F69B0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1026_6F69C0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1027_6F69D0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1028_6F69E0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1029_6F69F0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1030_6F6A00);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1031_6F6A10);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1032_6F6A20);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1033_6F6A30);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1034_6F6A40);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1035_6F6A50);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1036_6F6A60);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1037_6F6A70);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1038_6F6A80);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1039_6F6A90);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1040_6F6AA0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1041_6F6AB0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1042_6F6AC0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1043_6F6AD0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1044_6F6AE0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1045_6F6AF0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1046_6F6B00);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1047_6F6B10);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1048_6F6B20);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1049_6F6B30);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1050_6F6B40);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1051_6F6B50);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1052_6F6B60);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1053_6F6B70);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1054_6F6B80);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1055_6F6B90);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1056_6F6BA0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1057_6F6BB0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1058_6F6BC0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1059_6F6BD0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1060_6F6BE0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1061_6F6BF0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1062_6F6C00);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1063_6F6C10);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1064_6F6C20);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1065_6F6C30);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1066_6F6C40);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1067_6F6C50);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1068_6F6C60);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1069_6F6C70);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1070_6F6C80);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1071_6F6C90);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1072_6F6CA0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1073_6F6CB0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1074_6F6CC0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1075_6F6CD0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1076_6F6CE0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1077_6F6CF0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1078_6F6D00);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1079_6F6D10);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1080_6F6D20);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1081_6F6D30);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1082_6F6D40);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1083_6F6D50);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1084_6F6D60);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1085_6F6D70);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1086_6F6D80);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1087_6F6D90);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1088_6F6DA0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1089_6F6DB0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1090_6F6DC0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1091_6F6DD0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1092_6F6DE0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1093_6F6DF0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1094_6F6E00);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1095_6F6E10);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1096_6F6E20);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1097_6F6E30);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1098_6F6E40);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1099_6F6E50);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1100_6F6E60);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1101_6F6E70);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1102_6F6E80);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1103_6F6E90);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1104_6F6EA0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1105_6F6EB0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1106_6F6EC0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1107_6F6ED0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1108_6F6EE0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1109_6F6EF0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1110_6F6F00);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1111_6F6F10);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1112_6F6F20);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1113_6F6F30);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1114_6F6F40);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1115_6F6F50);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1116_6F6F60);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1117_6F6F70);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1118_6F6F80);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1119_6F6F90);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1120_6F6FA0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1121_6F6FB0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1122_6F6FC0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1123_6F6FD0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1124_6F6FE0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1125_6F6FF0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1126_6F7000);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1127_6F7010);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1128_6F7020);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1129_6F7030);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1130_6F7040);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1131_6F7050);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1132_6F7060);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1133_6F7070);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1134_6F7080);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1135_6F7090);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1136_6F70A0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1137_6F70B0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1138_6F70C0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1139_6F70D0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1140_6F70E0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1141_6F70F0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1142_6F7100);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1143_6F7110);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1144_6F7120);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1145_6F7130);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1146_6F7140);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1147_6F7150);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1148_6F7160);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1149_6F7170);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1150_6F7180);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1151_6F7190);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1152_6F71A0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1153_6F71B0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1154_6F71C0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1155_6F71D0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1156_6F71E0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1157_6F71F0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1158_6F7200);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1159_6F7210);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1160_6F7220);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1161_6F7230);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1162_6F7240);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1163_6F7250);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1164_6F7260);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1165_6F7270);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1166_6F7280);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1167_6F7290);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1168_6F72A0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1169_6F72B0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1170_6F72C0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1171_6F72D0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1172_6F72E0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1173_6F72F0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1174_6F7300);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1175_6F7310);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1176_6F7320);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1177_6F7330);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1178_6F7340);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1179_6F7350);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1180_6F7360);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1181_6F7370);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1182_6F7380);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1183_6F7390);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1184_6F73A0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1185_6F73B0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1186_6F73C0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1187_6F73D0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1188_6F73E0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1189_6F73F0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1190_6F7400);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1191_6F7410);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1192_6F7420);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1193_6F7430);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1194_6F7440);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1195_6F7450);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1196_6F7460);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1197_6F7470);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1198_6F7480);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1199_6F7490);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1200_6F74A0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1201_6F74B0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1202_6F74C0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1203_6F74D0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1204_6F74E0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1205_6F74F0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1206_6F7500);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1207_6F7510);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1208_6F7520);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1209_6F7530);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1210_6F7540);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1211_6F7550);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1212_6F7560);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1213_6F7570);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1214_6F7580);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1215_6F7590);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1216_6F75A0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1217_6F75B0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1218_6F75C0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1219_6F75D0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1220_6F75E0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1221_6F75F0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1222_6F7600);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1223_6F7610);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1224_6F7620);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1225_6F7630);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1226_6F7640);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1227_6F7650);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1228_6F7660);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1229_6F7670);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1230_6F7680);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1231_6F7690);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1232_6F76A0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1233_6F76B0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1234_6F76C0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1235_6F76D0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1236_6F76E0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1237_6F76F0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1238_6F7700);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1239_6F7710);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1240_6F7720);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1241_6F7730);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1242_6F7740);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1243_6F7750);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1244_6F7760);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1245_6F7770);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1246_6F7780);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1247_6F7790);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1248_6F77A0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1249_6F77B0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1250_6F77C0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1251_6F77D0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1252_6F77E0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1253_6F77F0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1254_6F7800);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1255_6F7810);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1256_6F7820);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1257_6F7830);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1258_6F7840);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1259_6F7850);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1260_6F7860);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1261_6F7870);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1262_6F7880);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1263_6F7890);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1264_6F78A0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1265_6F78B0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1266_6F78C0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1267_6F78D0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1268_6F78E0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1269_6F78F0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1270_6F7900);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1271_6F7910);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1272_6F7920);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1273_6F7930);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1274_6F7940);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1275_6F7950);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1276_6F7960);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1277_6F7970);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1278_6F7980);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1279_6F7990);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1280_6F79A0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1281_6F79B0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1282_6F79C0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1283_6F79D0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1284_6F79E0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1285_6F79F0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1286_6F7A00);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1287_6F7A10);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1288_6F7A20);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1289_6F7A30);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1290_6F7A40);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1291_6F7A50);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1292_6F7A60);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1293_6F7A70);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1294_6F7A80);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1295_6F7A90);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1296_6F7AA0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1297_6F7AB0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1298_6F7AC0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1299_6F7AD0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1300_6F7AE0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1301_6F7AF0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1302_6F7B00);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1303_6F7B10);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1304_6F7B20);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1305_6F7B30);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1306_6F7B40);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1307_6F7B50);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1308_6F7B60);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1309_6F7B70);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1310_6F7B80);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1311_6F7B90);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1312_6F7BA0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1313_6F7BB0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1314_6F7BC0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1315_6F7BD0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1316_6F7BE0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1317_6F7BF0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1318_6F7C00);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1319_6F7C10);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1320_6F7C20);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1321_6F7C30);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1322_6F7C40);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1323_6F7C50);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1324_6F7C60);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1325_6F7C70);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1326_6F7C80);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1327_6F7C90);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1328_6F7CA0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1329_6F7CB0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1330_6F7CC0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1331_6F7CD0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1332_6F7CE0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1333_6F7CF0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1334_6F7D00);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1335_6F7D10);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1336_6F7D20);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1337_6F7D30);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1338_6F7D40);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1339_6F7D50);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1340_6F7D60);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1341_6F7D70);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1342_6F7D80);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1343_6F7D90);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1344_6F7DA0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1345_6F7DB0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1346_6F7DC0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1347_6F7DD0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1348_6F7DE0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1349_6F7DF0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1350_6F7E00);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1351_6F7E10);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1352_6F7E20);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1353_6F7E30);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1354_6F7E40);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1355_6F7E50);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1356_6F7E60);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1357_6F7E70);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1358_6F7E80);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1359_6F7E90);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1360_6F7EA0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1361_6F7EB0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1362_6F7EC0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1363_6F7ED0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1364_6F7EE0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1365_6F7EF0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1366_6F7F00);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1367_6F7F10);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1368_6F7F20);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1369_6F7F30);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1370_6F7F40);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1371_6F7F50);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1372_6F7F60);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1373_6F7F70);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1374_6F7F80);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1375_6F7F90);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1376_6F7FA0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1377_6F7FB0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1378_6F7FC0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1379_6F7FD0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1380_6F7FE0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1381_6F7FF0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1382_6F8000);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1383_6F8010);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1384_6F8020);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1385_6F8030);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1386_6F8040);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1387_6F8050);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1388_6F8060);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1389_6F8070);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1390_6F8080);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1391_6F8090);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1392_6F80A0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1393_6F80B0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1394_6F80C0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1395_6F80D0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1396_6F80E0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1397_6F80F0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1398_6F8100);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1399_6F8110);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1400_6F8120);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1401_6F8130);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1402_6F8140);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1403_6F8150);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1404_6F8160);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1405_6F8170);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1406_6F8180);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1407_6F8190);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1408_6F81A0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1409_6F81B0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1410_6F81C0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1411_6F81D0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1412_6F81E0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1413_6F81F0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1414_6F8200);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1415_6F8210);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1416_6F8220);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1417_6F8230);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1418_6F8240);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1419_6F8250);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1420_6F8260);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1421_6F8270);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1422_6F8280);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1423_6F8290);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1424_6F82A0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1425_6F82B0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1426_6F82C0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1427_6F82D0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1428_6F82E0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1429_6F82F0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1430_6F8300);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1431_6F8310);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1434_6F8320);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1435_6F8328);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1436_6F8330);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1437_6F8338);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1438_6F8340);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1439_6F8348);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1440_6F8350);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1441_6F8358);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1442_6F8360);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit1443_6F8368);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit2767);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit2768);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit2769);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit2770);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit2771);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit2772);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit2773);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit2774_6F83C0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit2775);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit2776);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit2777);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit2778);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit2779);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit2780);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit2781);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit2782);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit2783_6F8450);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit2784);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit2785);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit2786);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit2787);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit2788);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit2789_6F84B0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit2790);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit2791);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit2792);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit2793);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit2794);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit2795);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit2796);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit2797);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit2798);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit2799);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit2800);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit2801);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit2802_6F8580);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit2803_6F8590);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit2919);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit2920);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit2921);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit2922);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit2923);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit3158);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit3353);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit3354);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit3355);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit3356);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit3357);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit3358);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit3359);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit3360);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit3642);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit3643_6F8690);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit3644);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit3645);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit3646);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit3647);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit3648);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit3649);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit3650);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit3651);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit3652);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit3653);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit3654);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit3655);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit3656);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit3657);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit3658);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit3659);

INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit3364);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit3365);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit3366);
// Inferred inline accessor; the name is ours.
static inline int RoomIndexOf(ROOMDATA* r)
{
    return r->index;
}

#ifdef NON_MATCHING
void DUNGEON::MakeRoom(ROOMDATA* roomdata, ROOM_INFO* info, int num)
{
    int k;
    int r;
    int exit;
    int idx;
    int roomsize;
    int ret;
    unsigned char direc;
    sceVu0FVECTOR rot = { 0.0f, 0.0f, 0.0f, 1.0f };
    sceVu0FVECTOR p = { 0.0f, 0.0f, 0.0f, 1.0f };
    sceVu0FVECTOR circlePos;
    sceVu0FVECTOR rpos;
    char name[128];
    float blocksize = 750.0f;
    ccSubstSearchResult result3;
    char* symroom[10] = { "ANM_sd1m0n90", "ANM_sd2m0n90", "ANM_sd3m0n90", "ANM_sd5m0n90", "ANM_sd1m0n90",
                          "ANM_sd2m0n90", "ANM_sd3m0n90", "ANM_sd5m0n90", "ANM_sd4m0n80", "ANM_sd4m0n80" };

    if (roomdata->floor != level) {
        return;
    }
    idx = RoomIndexOf(roomdata);
    if (idx >= 15) {
        // An asm trap: retail reuses the level load across it.
        asm { sw zero, 0(zero); nop }
    }
    ret = EventRoomType(edit, level, idx);
    if (ret == 0) {
        switch (roomdata->size) {
        case 0:
            roomsize = 4;
            break;
        case 1:
            roomsize = 8;
            break;
        case 2:
            roomsize = 16;
            break;
        }
    }
    else {
        roomsize = 16;
    }
    // rpos is never passed by address here, so MWCC keeps it in registers and out of the debug records, as retail shows.
    rpos[0] = blocksize * (roomdata->x + roomsize / 2);
    rpos[1] = blocksize * (roomdata->y + roomsize / 2);
    // FAKEMATCH: an unread store, written as SetRoom fills the same vector. Retail's two zero-angle tests below compile
    // this way only when an earlier 0.0f precedes them; the original statement is not established.
    rpos[2] = 0.0f;
    direc = roomdata->dirc;
    for (k = 0; k < num; k++) {
        if (direc == info[k].exit) {
            r = roomdata->type;
            if (r >= 6) {
                r = 0;
            }
            room[level][idx] = new ccAnm;
            if (roomdata->type >= 12) {
                switch (roomdata->type) {
                case 12:
                case 13:
                    r = 0;
                    room[level][idx]->SetAnm((ccAnmChunk*)ccs->GetChunkAdrsF(info[k].roomobj[0], 0), 0);
                    break;
                case 14:
                    room[level][idx]->SetAnm((ccAnmChunk*)ccs->GetChunkAdrsF(symroom[type], 0), 0);
                    symFlag = 1;
                    symFloor = level;
                    symBlock = idx;
                    break;
                case 16:
                case 17:
                case 18:
                case 19:
                case 20:
                case 21:
                case 22:
                case 23:
                case 24:
                case 34:
                    pos[level][idx][0] = rpos[0];
                    pos[level][idx][1] = rpos[1];
                    DeleteRoom(level, idx);
                    return;
                case 25:
                    if (worldman->eventAreaNumber == 23) {
                        spccs = ccStream::GetCCSAdrs("se1_3");
                        room[level][idx]->SetAnm((ccAnmChunk*)spccs->GetChunkAdrsF("ANM_se1_3_1a", 0), 0);
                    }
                    else if (worldman->eventAreaNumber == 25) {
                        spccs = ccStream::GetCCSAdrs("se1_4");
                        room[level][idx]->SetAnm((ccAnmChunk*)spccs->GetChunkAdrsF("ANM_se1_4_1a", 0), 0);
                    }
                    break;
                case 28:
                    spccs = ccStream::GetCCSAdrs("se1_4");
                    room[level][idx]->SetAnm((ccAnmChunk*)spccs->GetChunkAdrsF("ANM_se1_4_1a", 0), 0);
                    break;
                case 26:
                    spccs = ccStream::GetCCSAdrs("se1_7_2");
                    room[level][idx]->SetAnm((ccAnmChunk*)spccs->GetChunkAdrsF("ANM_se1_7sh2a", 0), 0);
                    break;
                case 35:
                    spccs = ccStream::GetCCSAdrs("se3_5_2");
                    room[level][idx]->SetAnm((ccAnmChunk*)spccs->GetChunkAdrsF("ANM_se3_5_2a", 0), 0);
                    break;
                case 29:
                    spccs = ccStream::GetCCSAdrs("se2_2");
                    room[level][idx]->SetAnm((ccAnmChunk*)spccs->GetChunkAdrsF("ANM_se2_2_1a", 0), 0);
                    break;
                case 30:
                    spccs = ccStream::GetCCSAdrs("se3_1");
                    room[level][idx]->SetAnm((ccAnmChunk*)spccs->GetChunkAdrsF("ANM_se3_1_1a", 0), 0);
                    break;
                case 31:
                    spccs = ccStream::GetCCSAdrs("se3_3");
                    room[level][idx]->SetAnm((ccAnmChunk*)spccs->GetChunkAdrsF("ANM_se3_3_1a", 0), 0);
                    break;
                case 32:
                    spccs = ccStream::GetCCSAdrs("se4_2");
                    room[level][idx]->SetAnm((ccAnmChunk*)spccs->GetChunkAdrsF("ANM_se4_2_1a", 0), 0);
                    break;
                case 33:
                    spccs = ccStream::GetCCSAdrs("se4_6");
                    room[level][idx]->SetAnm((ccAnmChunk*)spccs->GetChunkAdrsF("ANM_se4_6_1a", 0), 0);
                    break;
                default:
                    r = 0;
                    break;
                }
            }
            else {
                room[level][idx]->SetAnm((ccAnmChunk*)ccs->GetChunkAdrsF(info[k].roomobj[r], 0), 0);
            }
            room[level][idx]->AnimateForward();
            animIdx[level][idx].k = k;
            animIdx[level][idx].r = r;
            animIdx[level][idx].size = roomdata->size;
            animIdx[level][idx].info = info;
            rotate[level][idx] = info[k].r;
            pos[level][idx][0] = rpos[0];
            pos[level][idx][1] = rpos[1];
            rot[2] = rotate[level][idx];
            p[0] = pos[level][idx][0];
            p[1] = pos[level][idx][1];
            room[level][idx]->SetMatrix_PosRotZYX(p, rot);
            exit = 0;
            if (direc & 1) {
                exit++;
            }
            if (direc & 2) {
                exit++;
            }
            if (direc & 4) {
                exit++;
            }
            if (direc & 8) {
                exit++;
            }
            minimap[level][idx].size = roomdata->size;
            minimap[level][idx].direc = 128;
            if (direc & 32) {
                minimap[level][idx].direc = 4;
            }
            else if (direc & 16) {
                minimap[level][idx].direc = 3;
            }
            else if (exit == 2 && (direc & 1) && (direc & 2)) {
                minimap[level][idx].direc = 5;
            }
            else if (exit == 2 && (direc & 4) && (direc & 8)) {
                minimap[level][idx].direc = 5;
            }
            else {
                if (exit == 2) {
                    minimap[level][idx].direc = 6;
                }
                else if (exit == 3) {
                    minimap[level][idx].direc = 0;
                }
                else if (exit == 4) {
                    minimap[level][idx].direc = 1;
                }
                else if (exit == 1) {
                    if (minimap[level][idx].direc == 128) {
                        minimap[level][idx].direc = 2;
                    }
                }
            }
            minimap[level][idx].flag = 0;
            if (direc & 16) {
                if (type != 8 && type != 9) {
                    strcpy(name, "OBJ_0ppp");
                    ccCoord* coord = (ccCoord*)room[level][idx]->GetSubstAdrsF(name, false);
                    coord->UpdateLWMatrix();
                    CopyWorldPosition(coord, circlePos);
                    sceVu0CopyVector(startpos[0][level], circlePos);
                    if (rotate[level][idx] == 0.0f) {
                        startpos[0][level][3] = 3.1415927f;
                    }
                    if (rotate[level][idx] == 3.1415927f) {
                        startpos[0][level][3] = 0.0f;
                    }
                    if (rotate[level][idx] == 1.5707964f) {
                        startpos[0][level][3] = -1.5707964f;
                    }
                    if (rotate[level][idx] == -1.5707964f) {
                        startpos[0][level][3] = 1.5707964f;
                    }
                }
            }
            if (direc & 32) {
                strcpy(name, "OBJ_0ppp");
                ccCoord* coord = (ccCoord*)room[level][idx]->GetSubstAdrsF(name, false);
                coord->UpdateLWMatrix();
                CopyWorldPosition(coord, circlePos);
                sceVu0CopyVector(startpos[1][level], circlePos);
                if (rotate[level][idx] == 0.0f) {
                    startpos[1][level][3] = 3.1415927f;
                }
                if (rotate[level][idx] == 3.1415927f) {
                    startpos[1][level][3] = 0.0f;
                }
                if (rotate[level][idx] == 1.5707964f) {
                    startpos[1][level][3] = -1.5707964f;
                }
                if (rotate[level][idx] == -1.5707964f) {
                    startpos[1][level][3] = 1.5707964f;
                }
            }
            SetAllGim(idx);
            DeleteRoom(level, idx);
            return;
        }
    }
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/dungeon", MakeRoom__7DUNGEONFP8ROOMDATAP9ROOM_INFOi);
#endif

#ifdef NON_MATCHING
// opt_lifetimes splits the loop and exit-bit uses of k from its first use, the room size; retail colors them late.
// Retail still keeps the first exit-bit read in the loop counter register.
#pragma opt_lifetimes on
void DUNGEON::MakeRealMap()
{
    int i;
    int j;
    int k;
    int door;
    int roomsize;

    for (i = 0; i < 150; i++) {
        if (roomdata[i].floor == level) {
            k = roomdata[i].size;
            switch (k) {
            case 0:
                door = 1;
                roomsize = 4;
                break;
            case 1:
                door = 3;
                roomsize = 8;
                break;
            case 2:
                door = 7;
                roomsize = 16;
                break;
            }
            for (j = 0; j < roomsize; j++) {
                for (k = 0; k < roomsize; k++) {
                    realmap[level][j + roomdata[i].x][k + roomdata[i].y].here = roomdata[i].index;
                }
            }
            k = roomdata[i].dirc;
            if (k & 1) {
                realmap[level][roomdata[i].x + door][roomdata[i].y].d = 1;
                realmap[level][roomdata[i].x + door + 1][roomdata[i].y].d = 1;
                realmap[level][roomdata[i].x + door][roomdata[i].y].next = roomdata[i].next0;
                realmap[level][roomdata[i].x + door + 1][roomdata[i].y].next = roomdata[i].next0;
            }
            if (roomdata[i].dirc & 2) {
                realmap[level][roomdata[i].x + door][roomdata[i].y + roomsize - 1].d = 2;
                realmap[level][roomdata[i].x + door + 1][roomdata[i].y + roomsize - 1].d = 2;
                realmap[level][roomdata[i].x + door][roomdata[i].y + roomsize - 1].next = roomdata[i].next1;
                realmap[level][roomdata[i].x + door + 1][roomdata[i].y + roomsize - 1].next = roomdata[i].next1;
            }
            if (roomdata[i].dirc & 4) {
                realmap[level][roomdata[i].x][roomdata[i].y + door].d = 4;
                realmap[level][roomdata[i].x][roomdata[i].y + door + 1].d = 4;
                realmap[level][roomdata[i].x][roomdata[i].y + door].next = roomdata[i].next2;
                realmap[level][roomdata[i].x][roomdata[i].y + door + 1].next = roomdata[i].next2;
            }
            if (roomdata[i].dirc & 8) {
                realmap[level][roomdata[i].x + roomsize - 1][roomdata[i].y + door].d = 8;
                realmap[level][roomdata[i].x + roomsize - 1][roomdata[i].y + door + 1].d = 8;
                realmap[level][roomdata[i].x + roomsize - 1][roomdata[i].y + door].next = roomdata[i].next3;
                realmap[level][roomdata[i].x + roomsize - 1][roomdata[i].y + door + 1].next = roomdata[i].next3;
            }
        }
    }
}
#pragma opt_lifetimes reset
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/dungeon", MakeRealMap__7DUNGEONFv);
#endif

void DUNGEON::SetIDOL()
{
    int i;
    ccEntryParam param;
    float rot;
    ROOMDATA* roomdata;
    int id;

    for (;;) {
        i = TakeGimmickPosition(this, 2);
        if (i == -1) {
            break;
        }
        ccEntryParamClear(&param);
        sceVu0CopyVector(param.pos, gimPos[i].pos);
        param.type = 1;
        if (worldman->timeSym == 1 && type != 8 && type != 9) {
            param.id = 44;
        }
        else if (lakeFlag == 1) {
            param.id = 20;
        }
        else {
            switch (worldman->GetFieldAttrb()) {
            case 0:
                param.id = 42;
                break;
            case 1:
                param.id = 38;
                break;
            case 2:
                param.id = 39;
                break;
            case 3:
                param.id = 40;
                break;
            case 4:
                param.id = 41;
                break;
            case 5:
                param.id = 43;
                break;
            }
        }
        param.area = 2;
        param.floor = gimPos[i].floor;
        param.block = gimPos[i].room;
        param.land = 0;
        rot = rotate[param.floor][param.block];
        ccRotate(rot, 3.14f);
        param.dirc[2] = rot;
        param.entRoot = -1;
        param.areaNum = DungeonOf(game);
        if (isEventArea) {
            param.entRoot = 0;
            param.param[0] = gimIdx;
            roomdata = FindEditRoom(edit, gimPos[i].floor, gimPos[i].room);
            id = roomdata->itemID;
            if (id) {
                param.param[1] = ItemCodeFromEditID(id);
            }
            gimIdx++;
        }
        g_entCtrl->entryObject(&param);
    }
}

void DUNGEON::SetItemBox()
{
    int i;
    int idx;
    int cnt;
    ccEntryParam param;
    sceVu0FVECTOR dmy;
    int paramTbl[53] = { 6, 1, 0, 0, 17, 0, 19, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                         6, 6, 6, 6, 6,  6, 6,  6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6 };
    BLOCKOBJECT_INFO info;

    DeleteRoom(0, 0);
    paramTbl[5] = worldman->GetFood();
    for (;;) {
        i = TakeGimmickPosition(this, 0);
        if (i == -1) {
            break;
        }
        ccEntryParamClear(&param);
        sceVu0CopyVector(param.pos, gimPos[i].pos);
        sceVu0CopyVector(param.dirc, gimPos[i].dirc);
        param.type = 1;
        cnt = fieldrand(100);
        param.id = 0;
        if (cnt < 10) {
            if (type == 8 || type == 9) {
                param.id = worldman->GetFood();
            }
            else {
                param.id = 22;
            }
        }
        else if (cnt < 30) {
            param.id = worldman->GetFood();
        }
        param.area = 2;
        param.floor = gimPos[i].floor;
        param.block = gimPos[i].room;
        param.entRoot = -1;
        param.areaNum = DungeonOf(game);
        SetRoom(gimPos[i].floor, gimPos[i].room);
        g_entCtrl->entryObject(&param);
        DeleteRoom(gimPos[i].floor, gimPos[i].room);
    }
    if (isEventArea && edit) {
        for (i = 0; i < edit->gimnum; i++) {
            ccEntryParamClear(&param);
            dmy[0] = edit->gimname[i].x;
            dmy[1] = edit->gimname[i].y;
            dmy[2] = 0.0f;
            // The first copied homogeneous component is unspecified in retail.
            sceVu0CopyVector(param.pos, dmy);
            param.type = 1;
            param.area = 2;
            param.floor = edit->gimname[i].floor;
            param.block = edit->gimname[i].index;
            param.entRoot = 0;
            param.areaNum = DungeonOf(game);
            dmy[3] = 0.0f;
            dmy[2] = 0.0f;
            dmy[1] = 0.0f;
            dmy[0] = 0.0f;
            switch (edit->gimname[i].direc) {
            case 0:
                dmy[2] = 0.0f;
                break;
            case 1:
                dmy[2] = 3.1415927f;
                break;
            case 2:
                dmy[2] = 1.5707964f;
                break;
            case 3:
                dmy[2] = -1.5707964f;
                break;
            }
            sceVu0CopyVector(param.dirc, dmy);
            switch (EventRoomType(edit, param.floor, param.block)) {
            case 16:
            case 17:
            case 18:
            case 19:
            case 20:
            case 21:
            case 22:
            case 23:
            case 24:
            case 34:
                break;
            default:
                SetRoom(param.floor, param.block);
                break;
            }
            switch (edit->gimname[i].type) {
            case 0:
                dmy[0] = edit->gimname[i].x;
                dmy[1] = edit->gimname[i].y;
                dmy[2] = 250.0f;
                sceVu0CopyVector(param.pos, dmy);
                param.id = 0;
                switch (edit->gimname[i].kind) {
                case 0:
                    param.id = 0;
                    break;
                case 1:
                    param.id = 2;
                    break;
                case 2:
                    param.id = 4;
                    break;
                }
                if (edit->gimname[i].flag) {
                    param.param[1] = ItemCodeFromGimmickFlag(edit->gimname[i].flag);
                }
                param.param[0] = gimIdx;
                gimIdx++;
                g_entCtrl->entryObject(&param);
                break;
            case 3:
                if (edit->gimname[i].kind < 7 || edit->gimname[i].kind >= 27) {
                    param.id = paramTbl[edit->gimname[i].kind];
                    if (param.id == 19) {
                        GetBanRoom(&info);
                        if (info.lvl == -1) {
                            GetNearDoorPosition(param.pos, param.pos, param.floor, param.block);
                            param.param[0] = gimIdx;
                            gimIdx++;
                            if (CheckBossEffect() == 1) {
                                g_entCtrl->entryObject(&param);
                            }
                        }
                    }
                    else {
                        if (edit->gimname[i].kind >= 27) {
                            param.param[1] = (edit->gimname[i].kind - 27) | 0xF0000;
                        }
                        if (edit->gimname[i].kind == 0) {
                            param.param[1] = 0;
                        }
                        param.param[0] = gimIdx;
                        gimIdx++;
                        g_entCtrl->entryObject(&param);
                    }
                }
                break;
            }
            idx = EventRoomType(edit, param.floor, param.block);
            if (idx != 34 && idx != 24 && idx != 23 && idx != 22 && idx != 21 && idx != 20 && idx != 19 && idx != 18 && idx != 17 && idx != 16) {
                DeleteRoom(param.floor, param.block);
            }
        }
    }
    if (!worldman->dungeonback) {
        SetRoom(0, 0);
    }
    else {
        DeleteRoom(0, worldman->lastRoom);
        SetRoom(0, worldman->lastRoom);
    }
    worldman->dungeonback = 0;
}

void DUNGEON::SetMagicCircle()
{
    int i;
    ccEntryParam param;
    sceVu0FVECTOR dmy;

    for (;;) {
        i = TakeGimmickPosition(this, 1);
        if (i == -1) {
            break;
        }
        ccEntryParamClear(&param);
        sceVu0CopyVector(param.pos, gimPos[i].pos);
        param.pos[2] = 0.0f;
        param.type = 1;
        param.id = 15;
        param.area = 2;
        param.floor = gimPos[i].floor;
        param.block = gimPos[i].room;
        param.entRoot = -1;
        param.areaNum = DungeonOf(game);
        g_entCtrl->entryObject(&param);
    }
    if (isEventArea && edit) {
        for (i = 0; i < edit->gimnum; i++) {
            if (edit->gimname[i].type == 1) {
                ccEntryParamClear(&param);
                dmy[0] = edit->gimname[i].x;
                dmy[1] = edit->gimname[i].y;
                dmy[2] = 0.0f;
                // Retail leaves the copied homogeneous component unspecified.
                sceVu0CopyVector(param.pos, dmy);
                param.type = 1;
                param.id = 15;
                param.area = 2;
                param.floor = edit->gimname[i].floor;
                param.block = edit->gimname[i].index;
                param.entRoot = -1;
                param.areaNum = DungeonOf(game);
                param.param[0] = gimIdx;
                gimIdx++;
                g_entCtrl->entryObject(&param);
            }
        }
    }
    if (type == 8 || type == 9) {
        for (;;) {
            i = TakeGimmickPosition(this, 3);
            if (i == -1) {
                break;
            }
            ccEntryParamClear(&param);
            sceVu0CopyVector(param.pos, gimPos[i].pos);
            param.type = 1;
            param.id = 18;
            param.area = 2;
            param.floor = gimPos[i].floor;
            param.block = gimPos[i].room;
            param.entRoot = -1;
            param.areaNum = DungeonOf(game);
            param.land = 0;
            g_entCtrl->entryObject(&param);
        }
        for (;;) {
            i = TakeGimmickPosition(this, 4);
            if (i == -1) {
                break;
            }
            ccEntryParamClear(&param);
            sceVu0CopyVector(param.pos, gimPos[i].pos);
            param.type = 1;
            param.id = 18;
            param.area = 2;
            param.floor = gimPos[i].floor;
            param.block = gimPos[i].room;
            param.entRoot = -1;
            param.areaNum = DungeonOf(game);
            param.land = 0;
            g_entCtrl->entryObject(&param);
        }
        for (;;) {
            i = TakeGimmickPosition(this, 5);
            if (i == -1) {
                break;
            }
            ccEntryParamClear(&param);
            sceVu0CopyVector(param.pos, gimPos[i].pos);
            param.type = 1;
            param.id = 18;
            param.area = 2;
            param.floor = gimPos[i].floor;
            param.block = gimPos[i].room;
            param.entRoot = -1;
            param.areaNum = DungeonOf(game);
            param.land = 0;
            g_entCtrl->entryObject(&param);
        }
        for (;;) {
            i = TakeGimmickPosition(this, 6);
            if (i == -1) {
                break;
            }
            ccEntryParamClear(&param);
            sceVu0CopyVector(param.pos, gimPos[i].pos);
            param.type = 1;
            param.id = 18;
            param.area = 2;
            param.floor = gimPos[i].floor;
            param.block = gimPos[i].room;
            param.entRoot = -1;
            param.areaNum = DungeonOf(game);
            param.land = 0;
            g_entCtrl->entryObject(&param);
        }
    }
}

#ifdef NON_MATCHING
void DUNGEON::EntryBreakObjectMain(char* name, int gimID)
{
    int i;
    ccCoord* coord;
    sceVu0FVECTOR entryPos;
    ccSubstSearchResult result;
    int idx;
    ccEntryParam param;
    int breakID[4];
    sceVu0FVECTOR rot;

    idx = BlockOf(game);
    result.num = 0;
    switch (type) {
    case 0:
    case 4:
        breakID[0] = 8;
        breakID[1] = 10;
        breakID[2] = 7;
        breakID[3] = 12;
        break;
    case 1:
    case 5:
        breakID[0] = 8;
        breakID[1] = 9;
        breakID[2] = 7;
        breakID[3] = 12;
        break;
    case 2:
    case 6:
        breakID[0] = 10;
        breakID[1] = 9;
        breakID[2] = 11;
        breakID[3] = 12;
        break;
    case 3:
    case 7:
        breakID[0] = 13;
        breakID[1] = 14;
        breakID[2] = 11;
        breakID[3] = 12;
        break;
    }
    room[level][idx]->GetSubstAdrs(name, &result);
    // FAKEMATCH: an unread store. Retail colors the lookup above as if a second 4-byte per-room read existed when common
    // subexpressions were collected; which statement that was is not established.
    rot[2] = rotate[level][idx];
    for (i = 0; i < result.num; i++) {
        coord = (ccCoord*)result.tbl[i].adrs;
        coord->UpdateLWMatrix();
        CopyWorldPosition(coord, entryPos);
        ccEntryParamClear(&param);
        sceVu0CopyVector(param.pos, entryPos);
        param.type = 1;
        param.id = breakID[fieldrand(4)];
        if (gimID) {
            param.id = gimID;
        }
        param.area = 2;
        param.floor = level;
        param.block = idx;
        param.entRoot = 2;
        param.areaNum = DungeonOf(game);
        param.land = 0;
        g_entCtrl->entryObject(&param);
    }
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/dungeon", EntryBreakObjectMain__7DUNGEONFPci);
#endif

INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4161);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4162);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4163);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4164);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4165);

void DUNGEON::EntryBreakObject()
{
    int i;
    ROOMDATA* roomdata;
    int type4;
    int type5;
    int type6;
    int type7;

    if (type == 8 || type == 9) {
        return;
    }
    if (FieldOf(game) == 14) {
        return;
    }
    if (edit) {
        roomdata = edit->roomname;
        for (i = 0; i < edit->roomnum; i++) {
            if (roomdata[i].eventFlag && level == roomdata[i].floor && roomdata[i].index == BlockOf(game)) {
                return;
            }
        }
    }
    switch (type) {
    case 0:
    case 4:
        type4 = 8;
        type5 = 10;
        type6 = 7;
        type7 = 12;
        break;
    case 1:
    case 5:
        type4 = 8;
        type5 = 9;
        type6 = 7;
        type7 = 12;
        break;
    case 2:
    case 6:
        type4 = 10;
        type5 = 9;
        type6 = 11;
        type7 = 12;
        break;
    case 3:
    case 7:
        type4 = 13;
        type5 = 14;
        type6 = 11;
        type7 = 12;
        break;
    }
    EntryBreakObjectMain("OBJ_0pr2*", 0);
    EntryBreakObjectMain("OBJ_0pr4*", type4);
    EntryBreakObjectMain("OBJ_0pr5*", type5);
    EntryBreakObjectMain("OBJ_0pr6*", type6);
    EntryBreakObjectMain("OBJ_0pr7*", type7);
}

static inline int ServerOf(ccGame* g)
{
    return g->server;
}

void DUNGEON::MakeFloor()
{
    int i;
    int j;
    int k;
    int roomNum = 0;
    int result;
    int flag = 1;

    if (isEventArea) {
        UpRoom[level] = 0;
        if (level != 9) {
            for (i = 0; i < 150; i++) {
                if (roomdata[i].floor == level && (roomdata[i].dirc & 32)) {
                    DownRoom[level] = roomdata[i].index;
                }
            }
        }
        j = edit->roomnum;
        for (i = 0; i < j; i++) {
            switch (type) {
            case 0:
            case 4:
                if (roomdata[i].size == 0) {
                    MakeRoom(&roomdata[i], sroom_infoE0, 23);
                }
                if (roomdata[i].size == 1) {
                    MakeRoom(&roomdata[i], mroom_infoE0, 23);
                }
                if (roomdata[i].size == 2) {
                    MakeRoom(&roomdata[i], lroom_infoE0, 23);
                }
                break;
            case 1:
            case 5:
                if (roomdata[i].size == 0) {
                    MakeRoom(&roomdata[i], sroom_infoE1, 23);
                }
                if (roomdata[i].size == 1) {
                    MakeRoom(&roomdata[i], mroom_infoE1, 23);
                }
                if (roomdata[i].size == 2) {
                    MakeRoom(&roomdata[i], lroom_infoE1, 23);
                }
                break;
            case 2:
            case 6:
                if (roomdata[i].size == 0) {
                    MakeRoom(&roomdata[i], sroom_infoE2, 23);
                }
                if (roomdata[i].size == 1) {
                    MakeRoom(&roomdata[i], mroom_infoE2, 23);
                }
                if (roomdata[i].size == 2) {
                    MakeRoom(&roomdata[i], lroom_infoE2, 23);
                }
                break;
            case 3:
            case 7:
                if (roomdata[i].size == 0) {
                    MakeRoom(&roomdata[i], sroom_infoE4, 23);
                }
                if (roomdata[i].size == 1) {
                    MakeRoom(&roomdata[i], mroom_infoE4, 23);
                }
                if (roomdata[i].size == 2) {
                    MakeRoom(&roomdata[i], lroom_infoE4, 23);
                }
                break;
            }
        }
        return;
    }
    unsigned char direc[4] = { 1, 2, 4, 8 };
    unsigned char rDirec[4] = { 2, 1, 8, 4 };
    FOOT* foot[15];
    int cnt;
retry:
    for (i = 0; i < 80; i++) {
        for (j = 0; j < 80; j++) {
            realmap[level][i][j].d = 0;
            realmap[level][i][j].next = 15;
            realmap[level][i][j].here = 15;
        }
    }
    for (i = 0; i < 15; i++) {
        foot[i] = 0;
    }
    foot[roomNum] = new FOOT(level, realmap);
    if (!foot[roomNum]) {
        ccHalt();
    }
    cnt = 0;
    for (;;) {
        cnt++;
        if (floorRoomNum * 2 < cnt) {
            for (i = 0; i < 15; i++) {
                if (foot[i]) {
                    delete foot[i];
                }
            }
            roomNum = 0;
            goto retry;
        }
        for (i = 0; i < roomNum + 1; i++) {
            if (foot[i]->live != 1) {
                continue;
            }
            for (j = 0; j < 4; j++) {
                if (foot[i]->exitSize[j] != 128 && foot[i]->Move(level, j, realmap, 0, i) == 0) {
                    foot[i]->exitSize[j] = 128;
                    foot[i]->direc -= direc[j];
                }
            }
            for (k = 0; k < 4; k++) {
                if (foot[i]->exitSize[k] == 128) {
                    continue;
                }
                if (foot[i]->Move(level, k, realmap, 1, i) == 1) {
                    foot[i]->live = 0;
                    roomNum++;
                    foot[roomNum] = new FOOT(level, roomNum, foot[i]->nextX[k], foot[i]->nextY[k], foot[i]->exitSize[k], rDirec[k], realmap);
                }
                if (roomNum == floorRoomNum - 1) {
                    goto generated;
                }
            }
        }
    }
generated:
    cnt = 0;
    for (i = 0; i < floorRoomNum; i++) {
        if (foot[i]->exitNum == 1) {
            cnt++;
        }
    }
    if (cnt < 2) {
        for (i = 0; i < 15; i++) {
            if (foot[i]) {
                delete foot[i];
            }
        }
        roomNum = 0;
        goto retry;
    }
    UpRoom[level] = 0;
    if (level != worldman->dungeonLevelNum - 1) {
        while (flag) {
            for (i = 0; i < floorRoomNum; i++) {
                result = foot[i]->CheckDirection(level, realmap);
                if ((result == 1 || result == 2 || result == 4 || result == 8) && fieldrand(100) > 90) {
                    if (UpRoom[level] != i) {
                        DownRoom[level] = i;
                        flag = 0;
                    }
                }
            }
        }
    }
    for (i = 0; i < floorRoomNum; i++) {
        if (foot[i]->size == 0) {
            switch (type) {
            case 0:
                MakeRoom(i, foot[i], sroom_infoA, 23);
                break;
            case 4:
                MakeRoom(i, foot[i], sroom_infoE0, 23);
                break;
            case 1:
                MakeRoom(i, foot[i], sroom_infoB, 23);
                break;
            case 5:
                MakeRoom(i, foot[i], sroom_infoE1, 23);
                break;
            case 2:
                MakeRoom(i, foot[i], sroom_infoC, 23);
                break;
            case 6:
                MakeRoom(i, foot[i], sroom_infoE2, 23);
                break;
            case 3:
                MakeRoom(i, foot[i], sroom_info4, 23);
                break;
            case 7:
                MakeRoom(i, foot[i], sroom_infoE4, 23);
                break;
            case 8:
                MakeRoom(i, foot[i], sroom_infoX, 23);
                break;
            case 9:
                MakeRoom(i, foot[i], sroom_infoX, 23);
                break;
            }
        }
        if (foot[i]->size == 1) {
            switch (type) {
            case 0:
                MakeRoom(i, foot[i], mroom_infoA, 23);
                break;
            case 4:
                MakeRoom(i, foot[i], mroom_infoE0, 23);
                break;
            case 1:
                MakeRoom(i, foot[i], mroom_infoB, 23);
                break;
            case 5:
                MakeRoom(i, foot[i], mroom_infoE1, 23);
                break;
            case 2:
                MakeRoom(i, foot[i], mroom_infoC, 23);
                break;
            case 6:
                MakeRoom(i, foot[i], mroom_infoE2, 23);
                break;
            case 3:
                MakeRoom(i, foot[i], mroom_info4, 23);
                break;
            case 7:
                MakeRoom(i, foot[i], mroom_infoE4, 23);
                break;
            case 8:
                MakeRoom(i, foot[i], mroom_infoX, 23);
                break;
            case 9:
                MakeRoom(i, foot[i], mroom_infoX, 23);
                break;
            }
        }
        if (foot[i]->size == 2) {
            if (volumeNum == 1 && (ServerOf(game) == 0 || ServerOf(game) == 1)) {
                switch (type) {
                case 0:
                    MakeRoom(i, foot[i], lroom_infoA, 23);
                    break;
                case 4:
                    MakeRoom(i, foot[i], lroom_infoE0, 23);
                    break;
                case 1:
                    MakeRoom(i, foot[i], lroom_infoB, 23);
                    break;
                case 5:
                    MakeRoom(i, foot[i], lroom_infoE1, 23);
                    break;
                case 2:
                    MakeRoom(i, foot[i], lroom_infoC, 23);
                    break;
                case 6:
                    MakeRoom(i, foot[i], lroom_infoE2, 23);
                    break;
                case 3:
                    MakeRoom(i, foot[i], lroom_info4, 23);
                    break;
                case 7:
                    MakeRoom(i, foot[i], lroom_infoE4, 23);
                    break;
                case 8:
                    MakeRoom(i, foot[i], lroom_infoX, 23);
                    break;
                case 9:
                    MakeRoom(i, foot[i], lroom_infoX, 23);
                    break;
                }
            }
            else {
                switch (type) {
                case 0:
                    MakeRoom(i, foot[i], lroom_infoA_2, 23);
                    break;
                case 4:
                    MakeRoom(i, foot[i], lroom_infoE0, 23);
                    break;
                case 1:
                    MakeRoom(i, foot[i], lroom_infoB_2, 23);
                    break;
                case 5:
                    MakeRoom(i, foot[i], lroom_infoE1, 23);
                    break;
                case 2:
                    MakeRoom(i, foot[i], lroom_infoC_2, 23);
                    break;
                case 6:
                    MakeRoom(i, foot[i], lroom_infoE2, 23);
                    break;
                case 3:
                    MakeRoom(i, foot[i], lroom_info4_2, 23);
                    break;
                case 7:
                    MakeRoom(i, foot[i], lroom_infoE4, 23);
                    break;
                case 8:
                    MakeRoom(i, foot[i], lroom_infoX, 23);
                    break;
                case 9:
                    MakeRoom(i, foot[i], lroom_infoX, 23);
                    break;
                }
            }
        }
    }
    for (i = 0; i < 15; i++) {
        if (foot[i]) {
            delete foot[i];
        }
    }
}

void DUNGEON::Generate()
{
    int k;

    k = 10;
    if (isEventArea) {
        for (level = 0; level < 10; level++) {
            MakeRealMap();
        }
    }
    else {
        if (worldman->A == 131 && type != 8 && type != 9) {
            worldman->dungeonLevelNum = 4;
        }
        k = worldman->dungeonLevelNum;
    }
    if (type == 8 || type == 9) {
        k = 1;
    }
    for (level = 0; level < k; level++) {
        floorRoomNum = worldman->dungeonRoomNum + fieldrand(5);
        if (floorRoomNum >= 15) {
            floorRoomNum = 12;
        }
        MakeFloor();
    }
    level = 0;
    if (worldman->prevFlag) {
        SetRoom(worldman->prevFloor, worldman->prevBlock);
        worldman->prevFlag = 0;
    }
    else {
        SetRoom(0, 0);
    }
}

void DUNGEON::SetClutList(char* add)
{
    int i;
    int num;
    char* clutlist;
    char* clutlist0[52] = {
        "CLT_sd100c00", "CLT_sd100c01", "CLT_sd100c02", "CLT_sd100c03", "CLT_sd100f00", "CLT_sd100f01", "CLT_sd100f02", "CLT_sd100f03", "CLT_sd100f04",
        "CLT_sd100f05", "CLT_sd100f06", "CLT_sd100f07", "CLT_sd100f08", "CLT_sd100g00", "CLT_sd100g01", "CLT_sd100g02", "CLT_sd100g03", "CLT_sd100g04",
        "CLT_sd100g05", "CLT_sd100g06", "CLT_sd100g07", "CLT_sd100g08", "CLT_sd100o00", "CLT_sd100o01", "CLT_sd100o02", "CLT_sd100o03", "CLT_sd100o04",
        "CLT_sd100o05", "CLT_sd100o06", "CLT_sd100o07", "CLT_sd100o08", "CLT_sd100o09", "CLT_sd100o10", "CLT_sd100p00", "CLT_sd100p01", "CLT_sd100p02",
        "CLT_sd100p03", "CLT_sd100p04", "CLT_sd100p05", "CLT_sd100w00", "CLT_sd100w01", "CLT_sd100w02", "CLT_sd100w03", "CLT_sd100w04", "CLT_sd100w05",
        "CLT_sd100w06", "CLT_sd100w07", "CLT_sd100w08", "CLT_sd100w09", "CLT_sd100w10", "CLT_sd100w11", "CLT_sd100w14",
    };
    char* clutlist1[62] = {
        "CLT_sd200c00", "CLT_sd200c01", "CLT_sd200c02", "CLT_sd200c03", "CLT_sd200f00", "CLT_sd200f01", "CLT_sd200f02", "CLT_sd200f03", "CLT_sd200f04",
        "CLT_sd200f05", "CLT_sd200f06", "CLT_sd200f07", "CLT_sd200f08", "CLT_sd200g00", "CLT_sd200g01", "CLT_sd200g02", "CLT_sd200g03", "CLT_sd200g04",
        "CLT_sd200g05", "CLT_sd200g06", "CLT_sd200g07", "CLT_sd200g08", "CLT_sd200o00", "CLT_sd200o01", "CLT_sd200o02", "CLT_sd200o03", "CLT_sd200o04",
        "CLT_sd200o05", "CLT_sd200o06", "CLT_sd200o07", "CLT_sd200o08", "CLT_sd200o09", "CLT_sd200o10", "CLT_sd200o11", "CLT_sd200o12", "CLT_sd200o13",
        "CLT_sd200o14", "CLT_sd200p00", "CLT_sd200p01", "CLT_sd200p02", "CLT_sd200p03", "CLT_sd200p04", "CLT_sd200p06", "CLT_sd200p07", "CLT_sd200w00",
        "CLT_sd200w01", "CLT_sd200w02", "CLT_sd200w03", "CLT_sd200w04", "CLT_sd200w05", "CLT_sd200w06", "CLT_sd200w07", "CLT_sd200w08", "CLT_sd200w09",
        "CLT_sd200w10", "CLT_sd200w11", "CLT_sd200w12", "CLT_sd200w13", "CLT_sd200o15", "CLT_sd200o16", "CLT_sd200o17", "CLT_sd200o18",
    };
    char* clutlist2[37] = {
        "CLT_sd300f00", "CLT_sd300f01", "CLT_sd300f02", "CLT_sd300f03", "CLT_sd300f04", "CLT_sd300f05", "CLT_sd300f06", "CLT_sd300f07", "CLT_sd300g00", "CLT_sd300g01",
        "CLT_sd300g02", "CLT_sd300g03", "CLT_sd300g04", "CLT_sd300g05", "CLT_sd300g06", "CLT_sd300g07", "CLT_sd300g08", "CLT_sd300o00", "CLT_sd300o01", "CLT_sd300o02",
        "CLT_sd300o03", "CLT_sd300o04", "CLT_sd300o05", "CLT_sd300o06", "CLT_sd300o07", "CLT_sd300o08", "CLT_sd300o09", "CLT_sd300o10", "CLT_sd300o11", "CLT_sd300w00",
        "CLT_sd300w01", "CLT_sd300w02", "CLT_sd300w03", "CLT_sd300w04", "CLT_sd300w05", "CLT_sd300w06", "CLT_sd300w07",
    };
    char* clutlist3[42] = {
        "CLT_sd500c00", "CLT_sd500c01", "CLT_sd500c02", "CLT_sd500c03", "CLT_sd500f00", "CLT_sd500f01", "CLT_sd500f02", "CLT_sd500f03", "CLT_sd500f04",
        "CLT_sd500g00", "CLT_sd500g01", "CLT_sd500g02", "CLT_sd500g03", "CLT_sd500g04", "CLT_sd500g05", "CLT_sd500g06", "CLT_sd500g07", "CLT_sd500g08",
        "CLT_sd500o00", "CLT_sd500o01", "CLT_sd500o02", "CLT_sd500o03", "CLT_sd500o04", "CLT_sd500o05", "CLT_sd500o06", "CLT_sd500o07", "CLT_sd500o08",
        "CLT_sd500o09", "CLT_sd500o10", "CLT_sd500o12", "CLT_sd500o13", "CLT_sd500o14", "CLT_sd500p00", "CLT_sd500p01", "CLT_sd500p02", "CLT_sd500w00",
        "CLT_sd500w01", "CLT_sd500w02", "CLT_sd500w03", "CLT_sd500w04", "CLT_sd500w05", "CLT_sd500w06",
    };
    char* clutlist4[40] = {
        "CLT_sd400f00", "CLT_sd400f01", "CLT_sd400f02", "CLT_sd400f03", "CLT_sd400f04", "CLT_sd400f05", "CLT_sd400f06", "CLT_sd400o00", "CLT_sd400o01", "CLT_sd400o02",
        "CLT_sd400o03", "CLT_sd400o04", "CLT_sd400o05", "CLT_sd400o06", "CLT_sd400o07", "CLT_sd400o08", "CLT_sd400o09", "CLT_sd400o10", "CLT_sd400o11", "CLT_sd400o12",
        "CLT_sd400o13", "CLT_sd400o14", "CLT_sd400o15", "CLT_sd400o16", "CLT_sd400o17", "CLT_sd400o18", "CLT_sd400o19", "CLT_sd400o20", "CLT_sd400o21", "CLT_sd400o22",
        "CLT_sd400o23", "CLT_sd400o24", "CLT_sd400o25", "CLT_sd400w00", "CLT_sd400w01", "CLT_sd400w02", "CLT_sd400w03", "CLT_sd400w04", "CLT_sd400w05", "CLT_sd400w06",
    };
    char clutname[128];

    switch (type) {
    case 0:
        num = 52;
        clutlist = clutlist0[0];
        break;
    case 1:
        num = 62;
        clutlist = clutlist1[0];
        break;
    case 2:
        num = 37;
        clutlist = clutlist2[0];
        break;
    case 3:
        num = 42;
        clutlist = clutlist3[0];
        break;
    case 8:
    case 9:
        num = 40;
        clutlist = clutlist4[0];
        break;
    default:
        return;
    }
    for (i = 0; i < num; i++) {
        switch (type) {
        case 0:
            clutlist = clutlist0[i];
            break;
        case 1:
            clutlist = clutlist1[i];
            break;
        case 2:
            clutlist = clutlist2[i];
            break;
        case 3:
            clutlist = clutlist3[i];
            break;
        case 8:
        case 9:
            clutlist = clutlist4[i];
            break;
        }
        strcpy(clutname, clutlist);
        strcat(clutname, add);
        if (num < 64) {
            clut0[i] = (ccClutChunk*)ccs->GetChunkAdrsF(clutlist, 0);
            clut1[i] = (ccClutChunk*)ccs->GetChunkAdrsF(clutname, 0);
        }
        clutlist++;
    }
}

// Looks up a palette chunk by name. Inferred inline API; the name is ours.
static inline ccClutChunk* ClutChunkOf(ccStream* s, char* name)
{
    return (ccClutChunk*)s->GetChunkAdrsF(name, 0);
}

void DUNGEON::ChangeClut(ccEff* eff, char* add)
{
    if (type == 8 || type == 9) {
        return;
    }

    int i;
    int num;
    ccClutChunk* clutA;
    ccClutChunk* clutB;
    char* clutlist;
    char* clutlist0[1] = { "CLT_sd100o11" };
    char* clutlist1[1] = { "CLT_sd200o19" };
    char clutname[128];

    switch (type) {
    case 0:
        clutlist = clutlist0[0];
        num = 1;
        break;
    case 1:
        clutlist = clutlist1[0];
        num = 1;
        break;
    default:
        return;
    }
    for (i = 0; i < num; i++) {
        switch (type) {
        case 0:
        case 4:
            clutlist = clutlist0[i];
            break;
        case 1:
        case 5:
            clutlist = clutlist1[i];
            break;
        }
        strcpy(clutname, clutlist);
        strcat(clutname, add);
        clutA = ClutChunkOf(ccs, clutlist);
        clutB = ClutChunkOf(ccs, clutname);
        ChangeClut__5ccEffFP11ccClutChunkP11ccClutChunk(eff, clutB, clutA);
        clutlist++;
    }
}

void DUNGEON::DeleteRoom(int lvl, int idx)
{
    int i;

    delete clutAnm;
    clutAnm = 0;
    delete tree;
    tree = 0;
    for (i = 0; i < 20; i++) {
        delete leaf[i];
        leaf[i] = 0;
    }
    for (i = 0; i < 60; i++) {
        delete fire[i];
        fire[i] = 0;
    }
    delete room[lvl][idx];
    room[lvl][idx] = 0;
    delete blockObject;
    blockObject = 0;
    if (directLight) {
        cc3d->lightGrp.DelGrp(directLight);
    }
    for (i = 0; i < 3; i++) {
        delete water[i];
        water[i] = 0;
    }
    for (i = 0; i < 5; i++) {
        delete firefly[i];
        firefly[i] = 0;
    }
    for (i = 0; i < 10; i++) {
        delete object[i];
        delete anmobj[i];
        delete anmobj2[i];
        object[i] = 0;
        anmobj[i] = 0;
        anmobj2[i] = 0;
    }
    for (i = 0; i < 32; i++) {
        delete roomlight[i];
        roomlight[i] = 0;
    }
    for (i = 0; i < 4; i++) {
        delete door[i];
        door[i] = 0;
    }
}

INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4523);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4524);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4525_6F8970);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4526);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4527);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4528);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4529);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4530);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4531);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4532);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4533_6F89F0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4534);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4535);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4536);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4537);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4538);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4539);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4540);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4541);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4542);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4543);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4544);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4545);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4546);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4547);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4548);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4549);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4550);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4551);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4552);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4553);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4554);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4555);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4556);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4557);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4558);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4559);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4560);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4561);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4562_6F8BC0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4563);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4564);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4565);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4566);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4567);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4568);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4569);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4570);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4571);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4572);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4573);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4574);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4576);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4577);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4578);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4579);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4580);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4581);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4582);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4583);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4584);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4585);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4586);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4587);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4588);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4589);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4590);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4591);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4592);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4593);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4594);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4595);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4596);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4597);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4598);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4599);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4600);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4601);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4602);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4603);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4604);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4605);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4606);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4607);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4608);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4609);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4610);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4611);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4612);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4613);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4614);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4615);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4616);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4617_6F8F20);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4618_6F8F30);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4619_6F8F40);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4620_6F8F50);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4621);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4622);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4623);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4624);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4625);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4626);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4627);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4628);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4629);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4630);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4631);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4632);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4633);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4634);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4635);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4636);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4637);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4639);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4640);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4641);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4642);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4643);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4644);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4645);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4646);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4647);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4648);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4649);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4650);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4651);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4652);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4653);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4654);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4655);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4656);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4657);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4658);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4659);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4660);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4661);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4662);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4663);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4664);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4665);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4666);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4667);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4668);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4669);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4670_6F9260);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4671);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4672);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4673);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4674);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4675);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4677_6F92C0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4678_6F92D0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4679_6F92E0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4680);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4681);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4682);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4683);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4684);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4685);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4686_6F9350);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4687);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4688);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4689);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4690);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4691);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4692);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4693);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4694_6F93D0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4695);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4696);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4697);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4698);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4699);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4700);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4701);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4702);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4703);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4704_6F9470);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4705);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4706);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4707);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4708);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4709);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4710);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4711_6F94E0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4712);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4713);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4714);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4715);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4716);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4717);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4718);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4720);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4721);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4722);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4723);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4724);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4725);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4726);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4727);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4728);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4729);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4730);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4731);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4732);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4733);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4734);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4735);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4736);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4737);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4738);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4739);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4740);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4741);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4742);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4743);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4744);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4745);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4746);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4747);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4748);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4749);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4750);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4751);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4752);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4753);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4754);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4755);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4756);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4757);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4758);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4759);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4817);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4819);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit5443);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit5444);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit5445);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit5446);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit5447);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit5448);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit5449);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit5450);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit5451);

INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4949);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit4950);
#ifdef NON_MATCHING
void DUNGEON::SetRoom(int lvl, int idx)
{
    int i;
    int ret;
    sceVu0FVECTOR ambient;
    sceVu0FVECTOR amb = { 0.2f, 0.2f, 0.2f, 1.0f };
    ROOMDATA* roomdata;
    sceVu0FVECTOR p;
    sceVu0FVECTOR rot;
    sceVu0FVECTOR rpos;
    char* symroom[10] = { "ANM_sd1m0n90", "ANM_sd2m0n90", "ANM_sd3m0n90", "ANM_sd5m0n90", "ANM_sd1m0n90",
                          "ANM_sd2m0n90", "ANM_sd3m0n90", "ANM_sd5m0n90", "ANM_sd4m0n80", "ANM_sd4m0n80" };
    float blocksize = 750.0f;

    stillOpenDoor = 0;
    CloseStart = 0;
    if (directLight) {
        cc3d->lightGrp.DelGrp(directLight);
    }
    room[lvl][idx] = new ccAnm;
    if ((lakeFlag == 1 || symFlag == 1) && symFloor == lvl && symBlock == idx) {
        amb[0] = fogParam[fogIndex * 9 + 6] / 255.0f;
        amb[1] = fogParam[fogIndex * 9 + 7] / 255.0f;
        amb[2] = fogParam[fogIndex * 9 + 8] / 255.0f;
        cc3d->SetFog(fogParam[fogIndex * 9 + 3], fogParam[fogIndex * 9 + 4], 0.0f, fogParam[fogIndex * 9 + 5], fog);
        cc3d->SetAmbient(amb);
        if (symFlag == 1) {
            room[lvl][idx]->SetAnm((ccAnmChunk*)ccs->GetChunkAdrsF(symroom[type], 0), 0);
            ChangeDungeonClut(this, room[lvl][idx]);
            if (worldman->clutType == 3) {
                ChangeDungeonAnmClut(this, room[lvl][idx]);
            }
            if (worldman->clutType == 4) {
                ChangeDungeonAnmClut(this, room[lvl][idx]);
            }
        }
        else {
            room[lvl][idx]->SetAnm((ccAnmChunk*)ccs->GetChunkAdrsF(symroom[type], 0), 0);
            ChangeDungeonClut(this, room[lvl][idx]);
            if (worldman->clutType == 3) {
                ChangeDungeonAnmClut(this, room[lvl][idx]);
            }
            if (worldman->clutType == 4) {
                ChangeDungeonAnmClut(this, room[lvl][idx]);
            }
        }
    }
    else {
        ret = EventRoomType(edit, lvl, idx);
        switch (ret) {
        case 25:
            roomdata = FindEditRoom(edit, lvl, idx);
            rpos[0] = (roomdata->x + 4) * blocksize;
            rpos[1] = (roomdata->y + 4) * blocksize;
            rpos[2] = 0.0f;
            room[lvl][idx]->SetLightEnv((ccAnmOption)1);
            if (worldman->eventAreaNumber == 23) {
                room[lvl][idx]->SetAnm((ccAnmChunk*)spccs->GetChunkAdrsF("ANM_se1_3_1a", 0), 0);
                room[lvl][idx]->AnimateForward();
                directLight = (ccDirectLight*)room[lvl][idx]->GetSubstAdrsF("LGT_se1_3lig1", false);
            }
            else if (worldman->eventAreaNumber == 25) {
                room[lvl][idx]->SetAnm((ccAnmChunk*)spccs->GetChunkAdrsF("ANM_se1_4_1a", 0), 0);
                room[lvl][idx]->AnimateForward();
                directLight = (ccDirectLight*)room[lvl][idx]->GetSubstAdrsF("LGT_se1_3lig1", false);
            }
            directLight->SetMatrix_PosRotZYX(rpos, rot);
            room[lvl][idx]->GetAmbient(ambient);
            cc3d->lightGrp.AddGrp(directLight);
            cc3d->SetAmbient(ambient);
            cc3d->SetFog(32767.0f, 65536.0f, 0.0f, 100.0f, 0);
            rotate[lvl][idx] = 0.0f;
            break;
        case 28:
            roomdata = FindEditRoom(edit, lvl, idx);
            rpos[0] = (roomdata->x + 4) * blocksize;
            rpos[1] = (roomdata->y + 4) * blocksize;
            rpos[2] = 0.0f;
            room[lvl][idx]->SetLightEnv((ccAnmOption)1);
            room[lvl][idx]->SetAnm((ccAnmChunk*)spccs->GetChunkAdrsF("ANM_se1_4_1a", 0), 0);
            room[lvl][idx]->AnimateForward();
            directLight = (ccDirectLight*)room[lvl][idx]->GetSubstAdrsF("LGT_se1_3lig1", false);
            directLight->SetMatrix_PosRotZYX(rpos, rot);
            room[lvl][idx]->GetAmbient(ambient);
            cc3d->lightGrp.AddGrp(directLight);
            cc3d->SetAmbient(ambient);
            cc3d->SetFog(32767.0f, 65536.0f, 0.0f, 100.0f, 0);
            rotate[lvl][idx] = 0.0f;
            break;
        case 26:
            roomdata = FindEditRoom(edit, lvl, idx);
            rpos[0] = (roomdata->x + 8) * blocksize;
            rpos[1] = (roomdata->y + 8) * blocksize;
            rpos[0] = (roomdata->x + 4) * blocksize;
            rpos[1] = (roomdata->y + 4) * blocksize;
            rpos[2] = 0.0f;
            room[lvl][idx]->SetLightEnv((ccAnmOption)1);
            room[lvl][idx]->SetAnm((ccAnmChunk*)spccs->GetChunkAdrsF("ANM_se1_7sh2a", 0), 0);
            room[lvl][idx]->AnimateForward();
            room[lvl][idx]->GetAmbient(ambient);
            cc3d->SetFog(32767.0f, 65536.0f, 0.0f, 100.0f, 0);
            rotate[lvl][idx] = 3.1415927f;
            break;
        case 29:
            roomdata = FindEditRoom(edit, lvl, idx);
            rpos[0] = (roomdata->x + 4) * blocksize;
            rpos[1] = (roomdata->y + 4) * blocksize;
            rpos[2] = 0.0f;
            room[lvl][idx]->SetLightEnv((ccAnmOption)1);
            room[lvl][idx]->SetAnm((ccAnmChunk*)spccs->GetChunkAdrsF("ANM_se2_2_1a", 0), 0);
            room[lvl][idx]->AnimateForward();
            directLight = (ccDirectLight*)room[lvl][idx]->GetSubstAdrsF("LGT_se2_2lig1", false);
            directLight->SetMatrix_PosRotZYX(rpos, rot);
            room[lvl][idx]->GetAmbient(ambient);
            cc3d->lightGrp.AddGrp(directLight);
            cc3d->SetAmbient(ambient);
            cc3d->SetFog(32767.0f, 65536.0f, 0.0f, 100.0f, 0);
            rotate[lvl][idx] = 0.0f;
            break;
        case 30:
            roomdata = FindEditRoom(edit, lvl, idx);
            rpos[0] = (roomdata->x + 4) * blocksize;
            rpos[1] = (roomdata->y + 4) * blocksize;
            rpos[2] = 0.0f;
            room[lvl][idx]->SetLightEnv((ccAnmOption)1);
            room[lvl][idx]->SetAnm((ccAnmChunk*)spccs->GetChunkAdrsF("ANM_se3_1_1a", 0), 0);
            room[lvl][idx]->AnimateForward();
            directLight = (ccDirectLight*)room[lvl][idx]->GetSubstAdrsF("LGT_se3_1lig1", false);
            directLight->SetMatrix_PosRotZYX(rpos, rot);
            room[lvl][idx]->GetAmbient(ambient);
            cc3d->lightGrp.AddGrp(directLight);
            cc3d->SetAmbient(ambient);
            cc3d->SetFog(32767.0f, 65536.0f, 0.0f, 100.0f, 0);
            rotate[lvl][idx] = 0.0f;
            break;
        case 31:
            roomdata = FindEditRoom(edit, lvl, idx);
            rpos[0] = (roomdata->x + 4) * blocksize;
            rpos[1] = (roomdata->y + 4) * blocksize;
            rpos[2] = 0.0f;
            room[lvl][idx]->SetLightEnv((ccAnmOption)1);
            room[lvl][idx]->SetAnm((ccAnmChunk*)spccs->GetChunkAdrsF("ANM_se3_3_1a", 0), 0);
            room[lvl][idx]->AnimateForward();
            directLight = (ccDirectLight*)room[lvl][idx]->GetSubstAdrsF("LGT_se3_3lig1", false);
            directLight->SetMatrix_PosRotZYX(rpos, rot);
            room[lvl][idx]->GetAmbient(ambient);
            cc3d->lightGrp.AddGrp(directLight);
            cc3d->SetAmbient(ambient);
            cc3d->SetFog(32767.0f, 65536.0f, 0.0f, 100.0f, 0);
            rotate[lvl][idx] = 0.0f;
            break;
        case 32:
            roomdata = FindEditRoom(edit, lvl, idx);
            rpos[0] = (roomdata->x + 4) * blocksize;
            rpos[1] = (roomdata->y + 4) * blocksize;
            rpos[2] = 0.0f;
            room[lvl][idx]->SetLightEnv((ccAnmOption)1);
            room[lvl][idx]->SetAnm((ccAnmChunk*)spccs->GetChunkAdrsF("ANM_se4_2_1a", 0), 0);
            room[lvl][idx]->AnimateForward();
            directLight = (ccDirectLight*)room[lvl][idx]->GetSubstAdrsF("LGT_se4_2lig1", false);
            directLight->SetMatrix_PosRotZYX(rpos, rot);
            room[lvl][idx]->GetAmbient(ambient);
            cc3d->lightGrp.AddGrp(directLight);
            cc3d->SetAmbient(ambient);
            cc3d->SetFog(32767.0f, 65536.0f, 0.0f, 100.0f, 0);
            rpos[0] = pos[lvl][idx][0];
            rpos[1] = pos[lvl][idx][1];
            rpos[2] = 0.0f;
            tree = new ccAnm;
            tree->SetAnm((ccAnmChunk*)spccs->GetChunkAdrsF("ANM_se4_2lea", 0), 0);
            SetWorldPos(tree, rpos);
            tree->AnimateForward();
            for (i = 0; i < 20; i++) {
                leaf[i] = new LEAF(spccs, rpos);
            }
            rotate[lvl][idx] = 0.0f;
            break;
        case 33:
            roomdata = FindEditRoom(edit, lvl, idx);
            rpos[0] = (roomdata->x + 4) * blocksize;
            rpos[1] = (roomdata->y + 4) * blocksize;
            rpos[2] = 0.0f;
            room[lvl][idx]->SetLightEnv((ccAnmOption)1);
            room[lvl][idx]->SetAnm((ccAnmChunk*)spccs->GetChunkAdrsF("ANM_se4_6_1a", 0), 0);
            room[lvl][idx]->AnimateForward();
            directLight = (ccDirectLight*)room[lvl][idx]->GetSubstAdrsF("LGT_se4_6lig1", false);
            directLight->SetMatrix_PosRotZYX(rpos, rot);
            room[lvl][idx]->GetAmbient(ambient);
            cc3d->lightGrp.AddGrp(directLight);
            cc3d->SetAmbient(ambient);
            cc3d->SetFog(32767.0f, 65536.0f, 0.0f, 100.0f, 0);
            rotate[lvl][idx] = 0.0f;
            break;
        case 35:
            roomdata = FindEditRoom(edit, lvl, idx);
            rpos[0] = (roomdata->x + 4) * blocksize;
            rpos[1] = (roomdata->y + 4) * blocksize;
            rpos[2] = 0.0f;
            room[lvl][idx]->SetLightEnv((ccAnmOption)1);
            room[lvl][idx]->SetAnm((ccAnmChunk*)spccs->GetChunkAdrsF("ANM_se3_5_2a", 0), 0);
            room[lvl][idx]->AnimateForward();
            room[lvl][idx]->GetAmbient(ambient);
            cc3d->SetFog(32767.0f, 65536.0f, 0.0f, 100.0f, 0);
            rotate[lvl][idx] = 0.0f;
            break;
        default:
            amb[0] = fogParam[fogIndex * 9 + 6] / 255.0f;
            amb[1] = fogParam[fogIndex * 9 + 7] / 255.0f;
            amb[2] = fogParam[fogIndex * 9 + 8] / 255.0f;
            cc3d->SetFog(fogParam[fogIndex * 9 + 3], fogParam[fogIndex * 9 + 4], 0.0f, fogParam[fogIndex * 9 + 5], fog);
            cc3d->SetAmbient(amb);
            room[lvl][idx]->SetAnm((ccAnmChunk*)ccs->GetChunkAdrsF(animIdx[lvl][idx].info[animIdx[lvl][idx].k].roomobj[animIdx[lvl][idx].r], 0), 0);
            ChangeDungeonClut(this, room[lvl][idx]);
            if (worldman->clutType == 3) {
                ChangeDungeonAnmClut(this, room[lvl][idx]);
            }
            if (worldman->clutType == 4) {
                ChangeDungeonAnmClut(this, room[lvl][idx]);
            }
            break;
        }
    }
    room[lvl][idx]->AnimateForward();
    p[0] = pos[lvl][idx][0];
    p[1] = pos[lvl][idx][1];
    p[2] = 0.0f;
    rot[0] = 0.0f;
    rot[1] = 0.0f;
    rot[2] = rotate[lvl][idx];
    room[lvl][idx]->SetMatrix_PosRotZYX(p, rot);
    room[lvl][idx]->HitEnable(1);
    room[lvl][idx]->SetHitMatrix();
    SetWater(lvl, idx);
    SetLight(lvl, idx);
    SetObject(lvl, idx);
    SetDoor(lvl, idx);
    SetAnmObject(lvl, idx);
    if ((type == 8 || type == 9) && (worldman->GetTime() == 2 || ishack == 3)) {
        for (i = 0; i < 5; i++) {
            delete firefly[i];
        }
        for (i = 0; i < 5; i++) {
            firefly[i] = new FIREFLY;
            rpos[0] = p[0] + fieldrand(1000);
            rpos[1] = p[1] + fieldrand(1000);
            rpos[2] = 0.0f;
            firefly[i]->SetBasePosition(rpos);
            if (ishack == 3) {
                firefly[i]->Init(effccs, 600);
            }
            else {
                firefly[i]->Init(effccs, "EFF_sfpfir_1", "EFF_sfpfir_2", 300);
            }
        }
    }
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/dungeon", SetRoom__7DUNGEONFii);
#endif

void DUNGEON::ClearRoom()
{
    int i;
    int j;

    for (i = 0; i < 10; i++) {
        for (j = 0; j < 15; j++) {
            DeleteRoom(i, j);
        }
    }
}

void DUNGEON::SetAnmObject(int lvl, int idx)
{
    int i;
    int k = 0;
    sceVu0FVECTOR p;
    sceVu0FVECTOR dmy;
    sceVu0FVECTOR rot;
    sceVu0FMATRIX m;
    ccSubstSearchResult result;
    ccCoord* coord;
    char* serachName[4] = { "OBJ_0pag0_*", "OBJ_0pac0_*", "OBJ_0par0_*", "OBJ_0pab0_*" };
    char* anmName[4] = { "ANM_sd1ag0_a", "ANM_sd2ag0_a", "ANM_sd3ag0_a", "ANM_sd5ag0_a" };

    if (type >= 4) {
        return;
    }
    for (i = 0; i < 10; i++) {
        delete anmobj2[i];
        anmobj2[i] = 0;
    }
    room[lvl][idx]->GetSubstAdrs(serachName[type], &result);
    for (i = 0; i < result.num; i++) {
        coord = (ccCoord*)result.tbl[i].adrs;
        if (!anmobj2[k]) {
            anmobj2[k] = new ccAnm;
            anmobj2[k]->SetAnm((ccAnmChunk*)ccs->GetChunkAdrsF(anmName[type], 0), 0);
            anmobj2[k]->AnimateForward();
            p[0] = pos[lvl][idx][0];
            p[1] = pos[lvl][idx][1];
            p[2] = 0.0f;
            rot[0] = 0.0f;
            rot[1] = 0.0f;
            rot[2] = rotate[lvl][idx];
            sceVu0CopyVector(dmy, coord->matrix[3]);
            sceVu0CopyMatrix(m, coord->matrix);
            sceVu0RotMatrix(m, m, rot);
            sceVu0TransMatrix(m, m, p);
            sceVu0CopyMatrix(anmobj2[i]->matrix, m);
            anmobj2[k]->matCalcSW = 1;
            anmobj2[k]->HitEnable(1);
            anmobj2[k]->SetHitMatrix();
            if (worldman->clutType == 3) {
                ChangeDungeonAnmClut(this, anmobj2[k]);
            }
            if (worldman->clutType == 4) {
                ChangeDungeonAnmClut(this, anmobj2[k]);
            }
            k++;
            if (k == 10) {
                return;
            }
        }
    }
}

void DUNGEON::SetWater(int lvl, int idx)
{
    int i;
    sceVu0FVECTOR p;
    ccSubstSearchResult result;
    ccCoord* coord;
    sceVu0FMATRIX mat;
    ccObj* obj;
    char* waterAnmName[10] = { "ANM_sd1af0_a", "ANM_sd2af0_a", "ANM_sd3af0_a", "ANM_sd5af0_a", "ANM_sd1af0_a",
                               "ANM_sd2af0_a", "ANM_sd3af0_a", "ANM_sd5af0_a", "ANM_sd4af0_a", "ANM_sd4af0_a" };
    char* waterObjName[10] = { "OBJ_f_8s40_", "OBJ_f_8s40_", "OBJ_f_8s40_", "OBJ_f_8s40_", "OBJ_f_8s40_",
                               "OBJ_f_8s40_", "OBJ_f_8s40_", "OBJ_f_8s40_", "OBJ_f_8s40_", "OBJ_f_8s40_" };
    sceVu0FVECTOR firePos;

    for (i = 0; i < 3; i++) {
        delete water[i];
        water[i] = 0;
    }
    result.num = 0;
    room[lvl][idx]->GetSubstAdrs("OBJ_0paf0_", &result);
    p[0] = pos[lvl][idx][0];
    p[1] = pos[lvl][idx][1];
    p[2] = 0.0f;
    if (result.num) {
        coord = (ccCoord*)result.tbl[0].adrs;
        sceVu0CopyMatrix(mat, coord->matrix);
        sceVu0TransMatrix(mat, mat, p);
        water[0] = new ccAnm;
        water[0]->SetAnm(AnmChunkOf(ccs, waterAnmName[type]), 0);
        water[0]->SetFogSw(0);
        obj = (ccObj*)water[0]->GetSubstAdrsF(waterObjName[type], false);
        obj->Duplicate(0x2008);
        ChangeObjectTexture(obj, texChunk, 0);
        water[1] = new ccAnm;
        water[1]->SetAnm(AnmChunkOf(ccs, waterAnmName[type]), 0);
        water[1]->SetFogSw(0);
        obj = (ccObj*)water[1]->GetSubstAdrsF(waterObjName[type], false);
        obj->Duplicate(0x2000);
        water[2] = new ccAnm;
        water[2]->SetAnm(AnmChunkOf(ccs, waterAnmName[type]), 0);
        water[2]->SetFogSw(0);
        obj = (ccObj*)water[2]->GetSubstAdrsF(waterObjName[type], false);
        obj->Duplicate(0x2000);
        SetCoordMatrix(water[0], mat);
        water[0]->AnimateForward();
        SetCoordMatrix(water[1], mat);
        water[1]->AnimateForward();
        SetCoordMatrix(water[2], mat);
        water[2]->AnimateForward();
    }
    result.num = 0;
    room[lvl][idx]->GetSubstAdrs("OBJ_o_magma*", &result);
    for (i = 0; i < result.num; i++) {
        coord = (ccCoord*)result.tbl[i].adrs;
        sceVu0CopyMatrix(mat, coord->lwMatrix);
        sceVu0CopyVector(firePos, mat[3]);
        firePos[2] = -100.0f;
        fire[i] = new SNOW(ccs, firePos);
        if (worldman->clutType == 3) {
            ChangeClut(fire[i]->eff, "c1");
        }
        if (worldman->clutType == 4) {
            ChangeClut(fire[i]->eff, "c2");
        }
    }
}

ROOMLIGHT::~ROOMLIGHT()
{
    use = 0;
    delete eff;
    delete eff2;
    if (light) {
        cc3d->lightGrp.DelGrp(light);
    }
    delete light;
}

INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit5562);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit5563);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit5564);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit5565_6F98F0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit5567);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit5568);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit5569);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit5570);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit5652);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit5653);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit5654);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit5655);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit5656);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit5658);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit5756);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit5757);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit6859);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit6860);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit6861);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit6862);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit6863);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit6864);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit6865);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit6866);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit6867);

#ifdef NON_MATCHING
// Structure and DWARF locals match; in the arms that add a secondary effect last, the room-light slot address and the
// stream still take each other's saved register. `j`, `color` and `coord` are dead in retail too.
void DUNGEON::SetLight(int lvl, int idx)
{
    int i = 0;
    int j = 0;
    int cnt = 0;
    unsigned int color;
    ccSubstSearchResult result;
    ccCoord* coord;

    for (; i < 32; i++) {
        if (roomlight[i]) {
            delete roomlight[i];
        }
        roomlight[i] = 0;
    }
    result.num = 0;
    room[lvl][idx]->GetSubstAdrs("OBJ_o_light_m0*", &result);
    for (i = 0; i < result.num; i++) {
        if (cnt >= 32) {
            return;
        }
        coord = (ccCoord*)result.tbl[i].adrs;
        switch (type) {
        case 0:
        case 4:
            roomlight[cnt] = new ROOMLIGHT;
            color = 0xE6FAFA;
            SetupRoomLight(roomlight[cnt], ccs, (ccCoord*)result.tbl[i].adrs, "EFF_0lel0_", 0.0f, -2.35f, 310.0f, color);
            cnt++;
            break;
        case 1:
        case 5:
            roomlight[cnt] = new ROOMLIGHT;
            color = 0xE6FAFA;
            SetupRoomLight(roomlight[cnt], ccs, (ccCoord*)result.tbl[i].adrs, "EFF_0lel0_", 0.0f, -0.35f, 310.0f, color);
            cnt++;
            break;
        case 2:
        case 6:
            roomlight[cnt] = new ROOMLIGHT;
            color = 0x96B4FA;
            SetupRoomLight(roomlight[cnt], ccs, (ccCoord*)result.tbl[i].adrs, "EFF_0lec0_", 0.0f, 175.0f, 215.0f, color);
            SetupRoomLightSecondary(roomlight[cnt], ccs, (ccCoord*)result.tbl[i].adrs, "EFF_0lec1_", 0.0f, 175.0f, 215.0f);
            cnt++;
            break;
        case 3:
        case 7:
            roomlight[cnt] = new ROOMLIGHT;
            color = 0x6EC3E1;
            SetupRoomLight(roomlight[cnt], ccs, (ccCoord*)result.tbl[i].adrs, "EFF_0leb0_", 0.0f, 64.0f, 416.0f, color);
            cnt++;
            break;
        }
    }
    result.num = 0;
    room[lvl][idx]->GetSubstAdrs("OBJ_o_light_s0*", &result);
    for (i = 0; i < result.num; i++) {
        if (cnt >= 32) {
            return;
        }
        coord = (ccCoord*)result.tbl[i].adrs;
        switch (type) {
        case 0:
        case 4:
            roomlight[cnt] = new ROOMLIGHT;
            color = 0x96B4FA;
            SetupRoomLight(roomlight[cnt], ccs, (ccCoord*)result.tbl[i].adrs, "EFF_0let0_", 0.0f, 0.0f, 90.0f, color);
            SetupRoomLightSecondary(roomlight[cnt], ccs, (ccCoord*)result.tbl[i].adrs, "EFF_0let1_", 0.0f, 0.0f, 90.0f);
            cnt++;
            break;
        case 1:
        case 5:
            roomlight[cnt] = new ROOMLIGHT;
            color = 0x96B4FA;
            SetupRoomLight(roomlight[cnt], ccs, (ccCoord*)result.tbl[i].adrs, "EFF_0lec0_", 45.0f, 0.0f, 205.0f, color);
            SetupRoomLightSecondary(roomlight[cnt], ccs, (ccCoord*)result.tbl[i].adrs, "EFF_0lec1_", 45.0f, 0.0f, 205.0f);
            cnt++;
            if (cnt >= 32) {
                return;
            }
            roomlight[cnt] = new ROOMLIGHT;
            color = 0x96B4FA;
            SetupRoomLight(roomlight[cnt], ccs, (ccCoord*)result.tbl[i].adrs, "EFF_0lec0_", -45.0f, 0.0f, 205.0f, color);
            SetupRoomLightSecondary(roomlight[cnt], ccs, (ccCoord*)result.tbl[i].adrs, "EFF_0lec1_", -45.0f, 0.0f, 205.0f);
            cnt++;
            break;
        case 2:
        case 6:
            roomlight[cnt] = new ROOMLIGHT;
            color = 0x96B4FA;
            SetupRoomLight(roomlight[cnt], ccs, (ccCoord*)result.tbl[i].adrs, "EFF_0lec0_", 0.0f, 10.0f, 215.0f, color);
            SetupRoomLightSecondary(roomlight[cnt], ccs, (ccCoord*)result.tbl[i].adrs, "EFF_0lec1_", 0.0f, 10.0f, 215.0f);
            cnt++;
            break;
        case 3:
        case 7:
            roomlight[cnt] = new ROOMLIGHT;
            color = 0xE6FAFA;
            SetupRoomLight(roomlight[cnt], ccs, (ccCoord*)result.tbl[i].adrs, "EFF_0leb0_", 0.0f, 0.0f, 400.0f, color);
            cnt++;
            if (cnt >= 32) {
                return;
            }
            roomlight[cnt] = new ROOMLIGHT;
            color = 0xE6FAFA;
            SetupRoomLight(roomlight[cnt], ccs, (ccCoord*)result.tbl[i].adrs, "EFF_0leb0_", 100.0f, 0.0f, 275.0f, color);
            cnt++;
            if (cnt >= 32) {
                return;
            }
            roomlight[cnt] = new ROOMLIGHT;
            color = 0xE6FAFA;
            SetupRoomLight(roomlight[cnt], ccs, (ccCoord*)result.tbl[i].adrs, "EFF_0leb0_", -100.0f, 0.0f, 200.0f, color);
            cnt++;
            break;
        }
    }
    result.num = 0;
    room[lvl][idx]->GetSubstAdrs("OBJ_o_altar_l0*", &result);
    for (i = 0; i < result.num; i++) {
        if (cnt >= 32) {
            return;
        }
        coord = (ccCoord*)result.tbl[i].adrs;
        switch (type) {
        case 2:
        case 6:
            roomlight[cnt] = new ROOMLIGHT;
            color = 0x96B4FA;
            SetupRoomLight(roomlight[cnt], ccs, (ccCoord*)result.tbl[i].adrs, "EFF_0lec0_", 200.0f, 310.0f, 215.0f, color);
            SetupRoomLightSecondary(roomlight[cnt], ccs, (ccCoord*)result.tbl[i].adrs, "EFF_0lec1_", 200.0f, 310.0f, 215.0f);
            cnt++;
            if (cnt >= 32) {
                return;
            }
            roomlight[cnt] = new ROOMLIGHT;
            color = 0x96B4FA;
            SetupRoomLight(roomlight[cnt], ccs, (ccCoord*)result.tbl[i].adrs, "EFF_0lec0_", -200.0f, 310.0f, 215.0f, color);
            SetupRoomLightSecondary(roomlight[cnt], ccs, (ccCoord*)result.tbl[i].adrs, "EFF_0lec1_", -200.0f, 310.0f, 215.0f);
            cnt++;
            break;
        }
    }
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/dungeon", SetLight__7DUNGEONFii);
#endif

void DUNGEON::EntryObject(ccCoord* coord, int lvl, int idx, char* name, int num)
{
    sceVu0FVECTOR p;
    sceVu0FVECTOR rot;
    sceVu0FMATRIX m;

    if (num >= 10) {
        return;
    }
    object[num] = new ccClump((ccClumpChunk*)ccs->GetChunkAdrsF(name, 0));
    p[0] = pos[lvl][idx][0];
    p[1] = pos[lvl][idx][1];
    p[2] = 0.0f;
    rot[0] = 0.0f;
    rot[1] = 0.0f;
    rot[2] = rotate[lvl][idx];
    sceVu0CopyMatrix(m, coord->matrix);
    sceVu0RotMatrix(m, m, rot);
    sceVu0TransMatrix(m, m, p);
    sceVu0CopyMatrix(object[num]->matrix, m);
    object[num]->matCalcSW = 1;
    object[num]->HitEnable(1);
    object[num]->SetHitMatrix(object[num]->matrix);
    ChangeDungeonClut(this, object[num]);
}

void DUNGEON::SetObject(int lvl, int idx)
{
    int i;
    int k;
    sceVu0FVECTOR p;
    sceVu0FVECTOR dmy;
    sceVu0FVECTOR rot;
    sceVu0FMATRIX m;
    ccSubstSearchResult result;
    ccCoord* coord;

    if (type == 8 || type == 9) {
        k = 0;
        result.num = 0;
        room[level][idx]->GetSubstAdrs("OBJ_0ps0*", &result);
        for (i = 0; i < result.num; i++) {
            coord = (ccCoord*)result.tbl[i].adrs;
            EntryObject(coord, lvl, idx, "CMP_o_statue_l2_", k);
            k++;
        }
        result.num = 0;
        room[level][idx]->GetSubstAdrs("OBJ_0ps1*", &result);
        for (i = 0; i < result.num; i++) {
            coord = (ccCoord*)result.tbl[i].adrs;
            EntryObject(coord, lvl, idx, "CMP_o_statue_l3_", k);
            k++;
        }
        result.num = 0;
        room[level][idx]->GetSubstAdrs("OBJ_0ps2*", &result);
        for (i = 0; i < result.num; i++) {
            coord = (ccCoord*)result.tbl[i].adrs;
            EntryObject(coord, lvl, idx, "CMP_o_flower_l2_", k);
            k++;
        }
        result.num = 0;
        room[level][idx]->GetSubstAdrs("OBJ_0ps3*", &result);
        for (i = 0; i < result.num; i++) {
            coord = (ccCoord*)result.tbl[i].adrs;
            EntryObject(coord, lvl, idx, "CMP_o_flower_l3_", k);
            k++;
        }
        result.num = 0;
        room[level][idx]->GetSubstAdrs("OBJ_0ps4*", &result);
        for (i = 0; i < result.num; i++) {
            coord = (ccCoord*)result.tbl[i].adrs;
            switch (fieldrand(4)) {
            case 0:
                EntryObject(coord, lvl, idx, "CMP_o_statue_l0_", k);
                break;
            case 1:
                EntryObject(coord, lvl, idx, "CMP_o_statue_l1_", k);
                break;
            case 2:
                EntryObject(coord, lvl, idx, "CMP_o_flower_l0_", k);
                break;
            case 3:
                EntryObject(coord, lvl, idx, "CMP_o_flower_l1_", k);
                break;
            }
            k++;
        }
    }
    if (type != 3 && type != 7) {
        return;
    }
    for (i = 0; i < 10; i++) {
        delete anmobj[i];
        anmobj[i] = 0;
    }
    k = 0;
    room[lvl][idx]->GetSubstAdrs("OBJ_0paw0*", &result);
    p[0] = pos[lvl][idx][0];
    p[1] = pos[lvl][idx][1];
    p[2] = 0.0f;
    for (i = 0; i < result.num; i++) {
        coord = (ccCoord*)result.tbl[i].adrs;
        if (!anmobj[k]) {
            anmobj[k] = new ccAnm;
            anmobj[k]->SetAnm((ccAnmChunk*)ccs->GetChunkAdrsF("ANM_sd5aw0_a", 0), 0);
            anmobj[k]->AnimateForward();
            p[0] = pos[lvl][idx][0];
            p[1] = pos[lvl][idx][1];
            p[2] = 0.0f;
            rot[0] = 0.0f;
            rot[1] = 0.0f;
            rot[2] = rotate[lvl][idx];
            sceVu0CopyVector(dmy, coord->matrix[3]);
            sceVu0CopyMatrix(m, coord->matrix);
            sceVu0RotMatrix(m, m, rot);
            sceVu0TransMatrix(m, m, p);
            // Retail uses the search index for the matrix destination in both passes.
            sceVu0CopyMatrix(anmobj[i]->matrix, m);
            anmobj[k]->matCalcSW = 1;
            anmobj[k]->HitEnable(1);
            anmobj[k]->SetHitMatrix();
            if (worldman->clutType == 3) {
                ChangeDungeonAnmClut(this, anmobj[k]);
            }
            if (worldman->clutType == 4) {
                ChangeDungeonAnmClut(this, anmobj[k]);
            }
        }
        k++;
        if (k == 10) {
            return;
        }
    }
    result.num = 0;
    room[lvl][idx]->GetSubstAdrs("OBJ_0paw1*", &result);
    p[0] = pos[lvl][idx][0];
    p[1] = pos[lvl][idx][1];
    p[2] = 0.0f;
    for (i = 0; i < result.num; i++) {
        coord = (ccCoord*)result.tbl[i].adrs;
        if (!anmobj[k]) {
            anmobj[k] = new ccAnm;
            anmobj[k]->SetAnm((ccAnmChunk*)ccs->GetChunkAdrsF("ANM_sd5aw1_a", 0), 0);
            anmobj[k]->AnimateForward();
            p[0] = pos[lvl][idx][0];
            p[1] = pos[lvl][idx][1];
            p[2] = 0.0f;
            rot[0] = 0.0f;
            rot[1] = 0.0f;
            rot[2] = rotate[lvl][idx];
            sceVu0CopyVector(dmy, coord->matrix[3]);
            sceVu0CopyMatrix(m, coord->matrix);
            sceVu0RotMatrix(m, m, rot);
            sceVu0TransMatrix(m, m, p);
            // Retail uses the search index for the matrix destination in both passes.
            sceVu0CopyMatrix(anmobj[i]->matrix, m);
            anmobj[k]->matCalcSW = 1;
            anmobj[k]->HitEnable(1);
            anmobj[k]->SetHitMatrix();
            if (worldman->clutType == 3) {
                ChangeDungeonAnmClut(this, anmobj[k]);
            }
            if (worldman->clutType == 4) {
                ChangeDungeonAnmClut(this, anmobj[k]);
            }
        }
        k++;
        if (k == 10) {
            return;
        }
    }
}

INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit7078);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit7079);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit7080);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit7081);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit7082);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit7083);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit7084);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit7085);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit7086);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit7087);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit7088);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit7089);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit7090);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit7094);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit7305);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit7306);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit7307_6F9C08);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit7308_6F9C18);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit7309_6F9C28);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit7310);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit7311);

INCLUDE_RODATA("asm/main/nonmatchings/source/dungeon", lit7095);
#ifdef NON_MATCHING
void DUNGEON::SetDoor(int lvl, int idx)
{
    int i;
    int j;
    ccSubstSearchResult result;
    ccCoord* coord;
    sceVu0FVECTOR p;
    sceVu0FVECTOR rot;
    sceVu0FMATRIX m;
    unsigned char flag;
    char* doorname[1] = { "OBJ_0pae0_*" };

    EDITDUNGEON* now;
    sceVu0FVECTOR nxtRoomPos;
    sceVu0FVECTOR doorPos[4];
    BLOCKOBJECT_INFO info;
    float gDist[4];
    int minA;
    int minB;

    lockNum = 0;
    lockOff = 0;
    doorAnm = 0;
    doorFlag = 0;
    room[lvl][idx]->GetSubstAdrs(doorname[0], &result);
    lockNum = result.num;
    for (i = 0; i < 4; i++) {
        delete door[i];
        door[i] = 0;
    }
    now = GetEditDungeonPtr(isEventArea);
    if (now) {
        // Retail retains an empty loop over the event gimmicks.
        for (j = 0; j < now->gimnum; j++) {
        }
    }
    for (i = 0; i < result.num; i++) {
        coord = (ccCoord*)result.tbl[i].adrs;
        door[i] = new ccAnm;
        switch (type) {
        case 0:
            door[i]->SetAnm((ccAnmChunk*)ccs->GetChunkAdrsF("ANM_sd1ae0_a", 0), 0);
            break;
        case 1:
            door[i]->SetAnm((ccAnmChunk*)ccs->GetChunkAdrsF("ANM_sd2ae0_a", 0), 0);
            break;
        case 2:
            door[i]->SetAnm((ccAnmChunk*)ccs->GetChunkAdrsF("ANM_sd3ae0_a", 0), 0);
            break;
        case 3:
            door[i]->SetAnm((ccAnmChunk*)ccs->GetChunkAdrsF("ANM_sd5ae0_a", 0), 0);
            break;
        case 4:
            door[i]->SetAnm((ccAnmChunk*)ccs->GetChunkAdrsF("ANM_sd1ae0_a", 0), 0);
            break;
        case 5:
            door[i]->SetAnm((ccAnmChunk*)ccs->GetChunkAdrsF("ANM_sd2ae0_a", 0), 0);
            break;
        case 6:
            door[i]->SetAnm((ccAnmChunk*)ccs->GetChunkAdrsF("ANM_sd3ae0_a", 0), 0);
            break;
        case 7:
            door[i]->SetAnm((ccAnmChunk*)ccs->GetChunkAdrsF("ANM_sd5ae0_a", 0), 0);
            break;
        case 8:
        case 9:
            door[i]->SetAnm((ccAnmChunk*)ccs->GetChunkAdrsF("ANM_sd4ae0_a", 0), 0);
            ChangeDungeonClut(this, door[i]);
            break;
        }
        p[0] = pos[lvl][idx][0];
        p[1] = pos[lvl][idx][1];
        p[2] = 0.0f;
        rot[0] = 0.0f;
        rot[1] = 0.0f;
        rot[2] = rotate[lvl][idx];
        sceVu0CopyMatrix(m, coord->matrix);
        sceVu0RotMatrix(m, m, rot);
        sceVu0TransMatrix(m, m, p);
        sceVu0CopyMatrix(door[i]->matrix, m);
        door[i]->matCalcSW = 1;
        flag = ccCheckActiveObject(lvl, idx);
        if (flag == 1) {
            doorFlag = 1;
            for (j = 0; j < door[i]->anmChunk->frameMax; j++) {
                door[i]->AnimateForward();
            }
        }
        else {
            door[i]->AnimateForward();
        }
        door[i]->HitEnable(1);
        door[i]->SetHitMatrix();
        if (worldman->clutType == 3) {
            ChangeDungeonAnmClut(this, door[i]);
        }
        if (worldman->clutType == 4) {
            ChangeDungeonAnmClut(this, door[i]);
        }
    }
    delete blockObject;
    blockObject = 0;
    if (FieldOf(game)) {
        GetBanRoom(&info);
        if (info.lvl == lvl && info.prevRoom == idx) {
            blockObject = new ccClump((ccClumpChunk*)ccs->GetChunkAdrsF("CMP_o_block_m0_", 0));
            sceVu0CopyVector(nxtRoomPos, pos[info.lvl][info.roomNum]);
            result.num = 0;
            room[lvl][idx]->GetSubstAdrs("OBJ_w_0g10_*", &result);
            if (!result.num) {
                room[lvl][idx]->GetSubstAdrs(doorname[0], &result);
            }
            for (i = 0; i < result.num; i++) {
                coord = (ccCoord*)result.tbl[i].adrs;
                p[0] = pos[lvl][idx][0];
                p[1] = pos[lvl][idx][1];
                p[2] = 0.0f;
                rot[0] = 0.0f;
                rot[1] = 0.0f;
                rot[2] = rotate[lvl][idx];
                sceVu0CopyMatrix(m, coord->matrix);
                sceVu0RotMatrix(m, m, rot);
                sceVu0TransMatrix(m, m, p);
                sceVu0CopyVector(doorPos[i], m[3]);
            }
            gDist[0] = 100000.0f;
            gDist[1] = 100000.0f;
            gDist[2] = 100000.0f;
            gDist[3] = 100000.0f;
            if (result.num > 0) {
                gDist[0] = ccGetDist(nxtRoomPos, doorPos[0]);
            }
            if (result.num >= 2) {
                gDist[1] = ccGetDist(nxtRoomPos, doorPos[1]);
            }
            if (result.num >= 3) {
                gDist[2] = ccGetDist(nxtRoomPos, doorPos[2]);
            }
            if (result.num >= 4) {
                gDist[3] = ccGetDist(nxtRoomPos, doorPos[3]);
            }
            // Retail keeps an unconditional branch over this else arm and the last one; the then arms that
            // leave it are not recovered.
            minA = 0;
            if (!(gDist[0] < gDist[1])) {
                minA = 1;
            }
            if (gDist[2] < gDist[3]) {
                minB = 2;
            }
            else {
                minB = 3;
            }
            if (!(gDist[minA] < gDist[minB])) {
                minA = minB;
            }
            coord = (ccCoord*)result.tbl[minA].adrs;
            p[0] = pos[lvl][idx][0];
            p[1] = pos[lvl][idx][1];
            p[2] = 0.0f;
            rot[0] = 0.0f;
            rot[1] = 0.0f;
            rot[2] = rotate[lvl][idx];
            sceVu0CopyMatrix(m, coord->matrix);
            sceVu0RotMatrix(m, m, rot);
            sceVu0TransMatrix(m, m, p);
            SetCoordMatrix(blockObject, m);
            blockObject->HitEnable(1);
            blockObject->SetHitMatrix(m);
        }
    }
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/dungeon", SetDoor__7DUNGEONFii);
#endif

void DUNGEON::CloseDoor2(int, int)
{
    stillOpenDoor = 0;
    CloseStart = door[0]->anmChunk->frameMax;
}

void DUNGEON::OpenDoor(int lvl, int idx)
{
    int i;
    int j;
    ccSubstSearchResult result;
    ccCoord* coord;
    sceVu0FVECTOR p;
    sceVu0FVECTOR rot;
    sceVu0FMATRIX m;
    unsigned char flag;
    char* doorname[1] = { "OBJ_0pae0_*" };

    EDITDUNGEON* now;

    lockNum = 0;
    lockOff = 0;
    doorAnm = 0;
    doorFlag = 0;
    room[lvl][idx]->GetSubstAdrs(doorname[0], &result);
    lockNum = result.num;
    for (i = 0; i < 4; i++) {
        delete door[i];
        door[i] = 0;
    }
    now = GetEditDungeonPtr(isEventArea);
    if (now) {
        // Retail retains an empty loop over the event gimmicks.
        for (j = 0; j < now->gimnum; j++) {
        }
    }
    for (i = 0; i < result.num; i++) {
        coord = (ccCoord*)result.tbl[i].adrs;
        door[i] = new ccAnm;
        switch (type) {
        case 0:
            door[i]->SetAnm((ccAnmChunk*)ccs->GetChunkAdrsF("ANM_sd1ae0_a", 0), 0);
            break;
        case 1:
            door[i]->SetAnm((ccAnmChunk*)ccs->GetChunkAdrsF("ANM_sd2ae0_a", 0), 0);
            break;
        case 2:
            door[i]->SetAnm((ccAnmChunk*)ccs->GetChunkAdrsF("ANM_sd3ae0_a", 0), 0);
            break;
        case 3:
            door[i]->SetAnm((ccAnmChunk*)ccs->GetChunkAdrsF("ANM_sd5ae0_a", 0), 0);
            break;
        case 4:
            door[i]->SetAnm((ccAnmChunk*)ccs->GetChunkAdrsF("ANM_sd1ae0_a", 0), 0);
            break;
        case 5:
            door[i]->SetAnm((ccAnmChunk*)ccs->GetChunkAdrsF("ANM_sd2ae0_a", 0), 0);
            break;
        case 6:
            door[i]->SetAnm((ccAnmChunk*)ccs->GetChunkAdrsF("ANM_sd3ae0_a", 0), 0);
            break;
        case 7:
            door[i]->SetAnm((ccAnmChunk*)ccs->GetChunkAdrsF("ANM_sd5ae0_a", 0), 0);
            break;
        case 8:
        case 9:
            door[i]->SetAnm((ccAnmChunk*)ccs->GetChunkAdrsF("ANM_sd4ae0_a", 0), 0);
            ChangeDungeonClut(this, door[i]);
            break;
        }
        p[0] = pos[lvl][idx][0];
        p[1] = pos[lvl][idx][1];
        p[2] = 0.0f;
        rot[0] = 0.0f;
        rot[1] = 0.0f;
        rot[2] = rotate[lvl][idx];
        sceVu0CopyMatrix(m, coord->matrix);
        sceVu0RotMatrix(m, m, rot);
        sceVu0TransMatrix(m, m, p);
        sceVu0CopyMatrix(door[i]->matrix, m);
        door[i]->matCalcSW = 1;
        doorFlag = 1;
        stillOpenDoor = 1;
        for (j = 0; j < door[i]->anmChunk->frameMax; j++) {
            door[i]->AnimateForward();
        }
        door[i]->HitEnable(1);
        door[i]->SetHitMatrix();
        if (worldman->clutType == 3) {
            ChangeDungeonAnmClut(this, door[i]);
        }
        if (worldman->clutType == 4) {
            ChangeDungeonAnmClut(this, door[i]);
        }
    }
}

void DUNGEON::CloseDoor(int lvl, int idx)
{
    int i;
    ccSubstSearchResult result;
    ccCoord* coord;
    sceVu0FVECTOR p;
    sceVu0FVECTOR rot;
    sceVu0FMATRIX m;
    char* doorname[1] = { "OBJ_0pae0_*" };

    lockNum = 0;
    lockOff = 0;
    doorAnm = 0;
    doorFlag = 0;
    room[lvl][idx]->GetSubstAdrs(doorname[0], &result);
    lockNum = result.num;
    for (i = 0; i < 4; i++) {
        delete door[i];
        door[i] = 0;
    }
    for (i = 0; i < result.num; i++) {
        coord = (ccCoord*)result.tbl[i].adrs;
        door[i] = new ccAnm;
        switch (type) {
        case 0:
            door[i]->SetAnm((ccAnmChunk*)ccs->GetChunkAdrsF("ANM_sd1ae0_a", 0), 0);
            break;
        case 1:
            door[i]->SetAnm((ccAnmChunk*)ccs->GetChunkAdrsF("ANM_sd2ae0_a", 0), 0);
            break;
        case 2:
            door[i]->SetAnm((ccAnmChunk*)ccs->GetChunkAdrsF("ANM_sd3ae0_a", 0), 0);
            break;
        case 3:
            door[i]->SetAnm((ccAnmChunk*)ccs->GetChunkAdrsF("ANM_sd5ae0_a", 0), 0);
            break;
        case 4:
            door[i]->SetAnm((ccAnmChunk*)ccs->GetChunkAdrsF("ANM_sd1ae0_a", 0), 0);
            break;
        case 5:
            door[i]->SetAnm((ccAnmChunk*)ccs->GetChunkAdrsF("ANM_sd2ae0_a", 0), 0);
            break;
        case 6:
            door[i]->SetAnm((ccAnmChunk*)ccs->GetChunkAdrsF("ANM_sd3ae0_a", 0), 0);
            break;
        case 7:
            door[i]->SetAnm((ccAnmChunk*)ccs->GetChunkAdrsF("ANM_sd5ae0_a", 0), 0);
            break;
        case 8:
        case 9:
            door[i]->SetAnm((ccAnmChunk*)ccs->GetChunkAdrsF("ANM_sd4ae0_a", 0), 0);
            ChangeDungeonClut(this, door[i]);
            break;
        }
        p[0] = pos[lvl][idx][0];
        p[1] = pos[lvl][idx][1];
        p[2] = 0.0f;
        rot[0] = 0.0f;
        rot[1] = 0.0f;
        rot[2] = rotate[lvl][idx];
        sceVu0CopyMatrix(m, coord->matrix);
        sceVu0RotMatrix(m, m, rot);
        sceVu0TransMatrix(m, m, p);
        sceVu0CopyMatrix(door[i]->matrix, m);
        door[i]->matCalcSW = 1;
        door[i]->AnimateForward();
        door[i]->HitEnable(1);
        door[i]->SetHitMatrix();
        if (worldman->clutType == 3) {
            ChangeDungeonAnmClut(this, door[i]);
        }
        if (worldman->clutType == 4) {
            ChangeDungeonAnmClut(this, door[i]);
        }
    }
}

void DUNGEON::RoomSelect(float* nxt, int floor, int block)
{
    int ret;
    ccCoord* coord;
    sceVu0FVECTOR p = { 0.0f, 0.0f, 0.0f, 1.0f };
    sceVu0FVECTOR dmy;
    sceVu0FVECTOR lp;
    sceVu0FVECTOR rot;
    ccSubstSearchResult result;
    sceVu0FMATRIX m;

    roomEnterFlag = 1;
    mapHideFlag = 2;
    SetMapStatus(ccMenu, 3);
    p[0] = pos[floor][block][0];
    p[1] = pos[floor][block][1];
    p[2] = 0.0f;
    level = floor;
    sceVu0CopyVector(nxt, p);
    switch (isEventArea) {
    case 71:
        ret = EventRoomType(edit, floor, block);
        switch (ret) {
        case 30:
                worldman->specialRoom = 0;
                SetWorldPos(room[floor][block], p);
                room[floor][block]->AnimateForward();
                coord = (ccCoord*)room[floor][block]->GetSubstAdrsF("OBJ_user_point", false);
                CopyWorldPosition(coord, dmy);
                sceVu0CopyVector(nxt, dmy);
                return;
        }
        break;
    case 77:
        ret = EventRoomType(edit, floor, block);
        switch (ret) {
        case 31:
                worldman->specialRoom = 0;
                SetWorldPos(room[floor][block], p);
                room[floor][block]->AnimateForward();
                coord = (ccCoord*)room[floor][block]->GetSubstAdrsF("OBJ_user_point", false);
                CopyWorldPosition(coord, dmy);
                sceVu0CopyVector(nxt, dmy);
                return;
        }
        break;
    }
    result.num = 0;
    room[floor][block]->GetSubstAdrs("OBJ_w_0g10_*", &result);
    if (!result.num) {
        room[floor][block]->GetSubstAdrs("OBJ_0pae0_*", &result);
    }
    if (!result.num) {
        return;
    }
    coord = (ccCoord*)result.tbl[0].adrs;
    rot[0] = 0.0f;
    rot[1] = 0.0f;
    rot[2] = worldman->dungeon[DungeonOf(game)]->rotate[floor][block];
    lp[0] = 0.0f;
    lp[1] = -200.0f;
    lp[2] = 0.0f;
    lp[3] = 1.0f;
    CopyWorldPosition(coord, p);
    sceVu0UnitMatrix(m);
    sceVu0RotMatrix(m, m, rot);
    sceVu0ApplyMatrix(lp, coord->lwMatrix, lp);
    sceVu0CopyVector(nxt, lp);
}

int DUNGEON::GetNearDoorPosition(float* nxt, float* now, int floor, int block)
{
    int i;
    ccCoord* coord;
    sceVu0FVECTOR p = { 0.0f, 0.0f, 0.0f, 1.0f };
    sceVu0FVECTOR doorPos;
    ccSubstSearchResult result;
    float dist;

    dist = 12000.0f;
    p[0] = pos[floor][block][0];
    p[1] = pos[floor][block][1];
    p[2] = 0.0f;
    sceVu0CopyVector(nxt, now);
    result.num = 0;
    room[floor][block]->GetSubstAdrs("OBJ_w_0g10_*", &result);
    if (!result.num) {
        room[floor][block]->GetSubstAdrs("OBJ_0pae0_*", &result);
    }
    if (!result.num) {
        return 0;
    }
    for (i = 0; i < result.num; i++) {
        coord = (ccCoord*)result.tbl[i].adrs;
        CopyWorldPosition(coord, p);
        if (!(dist <= ccGetDist(now, p))) {
            dist = ccGetDist(now, p);
            sceVu0CopyVector(doorPos, p);
        }
    }
    // Retail leaves doorPos unspecified if no candidate is within the initial distance.
    sceVu0CopyVector(nxt, doorPos);
    return 1;
}

// Block indices of two map-space offsets for a given block size; retail discards them. Both arguments are
// evaluated before either conversion, x last. Inferred inline; the name is ours.
static inline void MapBlockBy(float y, float x, float size)
{
    int i;
    int j;

    i = (int)(x / size);
    j = (int)(y / size);
}

// Room, neighbor, and exit fields of one map cell. The x index is converted before y. Inferred inline; the name is ours.
static inline void GetMapInfo(DUNGEON* d, int y, int x, unsigned char& here, unsigned char& next, unsigned char& dir)
{
    here = d->realmap[d->level][x][y].here;
    next = d->realmap[d->level][x][y].next;
    dir = d->realmap[d->level][x][y].d;
}

int DUNGEON::GotoNextRoom(float* nxt, float* now)
{
    sceVu0FVECTOR rot = { 0.0f, 0.0f, 0.0f, 1.0f };
    sceVu0FVECTOR p = { 0.0f, 0.0f, 0.0f, 1.0f };
    sceVu0FVECTOR dmy;
    ccCoord* coord;
    ROOMDATA* roomdata;
    int ret;
    unsigned char here;
    unsigned char next;
    unsigned char direc;
    float blocksize = 750.0f;
    ccDummyPosRotChunk* dmyPosRot;

    MapBlockBy(30000.0f + -1.0f * now[1], 30000.0f + now[0], blocksize);
    GetMapInfo(this, (int)(now[1] / blocksize), (int)(now[0] / blocksize), here, next, direc);
    p[0] = pos[level][here][0];
    p[1] = pos[level][here][1];
    worldman->SetPrevRoom(p);
    HitDisable__5ccAnmFv(room[level][here]);
    DeleteRoom(level, here);
    worldman->specialRoom = -1;
    if (next == 15 && UpRoom[level] == here) {
        mapHideFlag = 1;
        SetMapStatus(ccMenu, 3);
        if (level != 0) {
            sceVu0CopyVector(nxt, startpos[1][level - 1]);
            SetRoom(level - 1, DownRoom[level - 1]);
        }
        roomEnterFlag = 1;
        return 15;
    }
    if (next == 15 && DownRoom[level] == here) {
        mapHideFlag = 1;
        SetMapStatus(ccMenu, 3);
        if (type == 8 || type == 9) {
            return -1;
        }
        sceVu0CopyVector(nxt, startpos[0][level + 1]);
        SetRoom(level + 1, UpRoom[level + 1]);
        roomEnterFlag = 1;
        return -1;
    }
    switch (isEventArea) {
    case 23:
        ret = EventRoomType(edit, level, next);
        switch (ret) {
        case 25:
            if (saveData->CheckAreaBan(23, DungeonOf(game), level, next)) {
                SetRoom(level, here);
                return -100;
            }
            worldman->specialRoom = 0;
            p[0] = pos[level][next][0];
            p[1] = pos[level][next][1];
            room[level][next] = new ccAnm;
            room[level][next]->SetAnm((ccAnmChunk*)spccs->GetChunkAdrsF("ANM_se1_3_1a", 0), 0);
            SetWorldPos(room[level][next], p);
            room[level][next]->AnimateForward();
            coord = (ccCoord*)room[level][next]->GetSubstAdrsF("OBJ_user_point", false);
            CopyWorldPosition(coord, dmy);
            sceVu0CopyVector(nxt, dmy);
            delete room[level][next];
            room[level][next] = 0;
            break;
        default:
            goto normal;
        }
        break;
    case 25:
        ret = EventRoomType(edit, level, next);
        switch (ret) {
        case 25:
        case 28:
            if (saveData->CheckAreaBan(25, DungeonOf(game), level, next)) {
                SetRoom(level, here);
                return -100;
            }
            worldman->specialRoom = 0;
            p[0] = pos[level][next][0];
            p[1] = pos[level][next][1];
            room[level][next] = new ccAnm;
            room[level][next]->SetAnm((ccAnmChunk*)spccs->GetChunkAdrsF("ANM_se1_4_1a", 0), 0);
            SetWorldPos(room[level][next], p);
            room[level][next]->AnimateForward();
            coord = (ccCoord*)room[level][next]->GetSubstAdrsF("OBJ_user_point", false);
            CopyWorldPosition(coord, dmy);
            sceVu0CopyVector(nxt, dmy);
            delete room[level][next];
            room[level][next] = 0;
            break;
        default:
            goto normal;
        }
        break;
    case 48:
        ret = EventRoomType(edit, level, next);
        switch (ret) {
        case 29:
            if (saveData->CheckAreaBan(48, DungeonOf(game), level, next)) {
                SetRoom(level, here);
                return -100;
            }
            worldman->specialRoom = 0;
            p[0] = pos[level][next][0];
            p[1] = pos[level][next][1];
            room[level][next] = new ccAnm;
            room[level][next]->SetAnm((ccAnmChunk*)spccs->GetChunkAdrsF("ANM_se2_2_1a", 0), 0);
            SetWorldPos(room[level][next], p);
            room[level][next]->AnimateForward();
            coord = (ccCoord*)room[level][next]->GetSubstAdrsF("OBJ_user_point", false);
            CopyWorldPosition(coord, dmy);
            sceVu0CopyVector(nxt, dmy);
            delete room[level][next];
            room[level][next] = 0;
            break;
        default:
            goto normal;
        }
        break;
    case 71:
        ret = EventRoomType(edit, level, next);
        switch (ret) {
        case 30:
            if (saveData->CheckAreaBan(71, DungeonOf(game), level, next)) {
                SetRoom(level, here);
                return -100;
            }
            worldman->specialRoom = 0;
            p[0] = pos[level][next][0];
            p[1] = pos[level][next][1];
            room[level][next] = new ccAnm;
            room[level][next]->SetAnm((ccAnmChunk*)spccs->GetChunkAdrsF("ANM_se3_1_1a", 0), 0);
            SetWorldPos(room[level][next], p);
            room[level][next]->AnimateForward();
            coord = (ccCoord*)room[level][next]->GetSubstAdrsF("OBJ_user_point", false);
            CopyWorldPosition(coord, dmy);
            sceVu0CopyVector(nxt, dmy);
            delete room[level][next];
            room[level][next] = 0;
            break;
        default:
            goto normal;
        }
        break;
    case 77:
        ret = EventRoomType(edit, level, next);
        switch (ret) {
        case 31:
            if (saveData->CheckAreaBan(77, DungeonOf(game), level, next)) {
                SetRoom(level, here);
                return -100;
            }
            worldman->specialRoom = 0;
            p[0] = pos[level][next][0];
            p[1] = pos[level][next][1];
            room[level][next] = new ccAnm;
            room[level][next]->SetAnm((ccAnmChunk*)spccs->GetChunkAdrsF("ANM_se3_3_1a", 0), 0);
            SetWorldPos(room[level][next], p);
            room[level][next]->AnimateForward();
            coord = (ccCoord*)room[level][next]->GetSubstAdrsF("OBJ_user_point", false);
            CopyWorldPosition(coord, dmy);
            sceVu0CopyVector(nxt, dmy);
            delete room[level][next];
            room[level][next] = 0;
            break;
        default:
            goto normal;
        }
        break;
    case 101:
        ret = EventRoomType(edit, level, next);
        switch (ret) {
        case 32:
            if (saveData->CheckAreaBan(101, DungeonOf(game), level, next)) {
                SetRoom(level, here);
                return -100;
            }
            worldman->specialRoom = 0;
            p[0] = pos[level][next][0];
            p[1] = pos[level][next][1];
            room[level][next] = new ccAnm;
            room[level][next]->SetAnm((ccAnmChunk*)spccs->GetChunkAdrsF("ANM_se4_2_1a", 0), 0);
            SetWorldPos(room[level][next], p);
            room[level][next]->AnimateForward();
            coord = (ccCoord*)room[level][next]->GetSubstAdrsF("OBJ_user_point", false);
            CopyWorldPosition(coord, dmy);
            sceVu0CopyVector(nxt, dmy);
            delete room[level][next];
            room[level][next] = 0;
            break;
        default:
            goto normal;
        }
        break;
    case 16:
        ret = EventRoomType(edit, level, next);
        switch (ret) {
        case 26:
            if (saveData->CheckAreaBan(108, DungeonOf(game), level, next)) {
                SetRoom(level, here);
                return -100;
            }
            p[0] = pos[level][next][0];
            p[1] = pos[level][next][1];
            room[level][next] = new ccAnm;
            room[level][next]->SetAnm((ccAnmChunk*)spccs->GetChunkAdrsF("ANM_se1_7sh2a", 0), 0);
            SetWorldPos(room[level][next], p);
            room[level][next]->AnimateForward();
            delete room[level][next];
            room[level][next] = 0;
            goto offset;
        default:
            goto normal;
        }
    case 91:
        ret = EventRoomType(edit, level, next);
        switch (ret) {
        case 35:
            if (saveData->CheckAreaBan(108, DungeonOf(game), level, next)) {
                SetRoom(level, here);
                return -100;
            }
            p[0] = pos[level][next][0];
            p[1] = pos[level][next][1];
            room[level][next] = new ccAnm;
            room[level][next]->SetAnm((ccAnmChunk*)spccs->GetChunkAdrsF("ANM_se3_5_2a", 0), 0);
            SetWorldPos(room[level][next], p);
            room[level][next]->AnimateForward();
            dmyPosRot = (ccDummyPosRotChunk*)spccs->GetChunkAdrsF("DMY_marker01", 0);
            sceVu0CopyVector(nxt, dmyPosRot->pos);
            sceVu0AddVector(nxt, nxt, p);
            delete room[level][next];
            room[level][next] = 0;
            break;
        default:
            goto normal;
        }
        break;
    case 27:
    case 46:
    case 66:
    case 47:
    case 73:
    case 108:
        ret = EventRoomType(edit, level, next);
        if (ret) {
            if (saveData->CheckAreaBan(isEventArea, DungeonOf(game), level, next)) {
                SetRoom(level, here);
                return -100;
            }
            if (isEventArea == 66) {
                saveData->SetAreaBan(isEventArea, DungeonOf(game), level, next);
            }
            return -255;
        }
        goto normal;
    default:
        goto normal;
    }
    goto enter;
normal:
    worldman->warpFlag = 0;
    if (isEventArea) {
        roomdata = FindEditRoom(edit, level, here);
        if (next == roomdata->next0 && roomdata->nFlag) {
            sceVu0CopyVector(nxt, worldman->warpPoint[roomdata->nFlag - 1].pos);
            if (isEventArea == 52) {
                nxt[3] = 0.0f;
            }
            next = worldman->warpPoint[roomdata->nFlag - 1].block;
            worldman->warpFlag = 1;
        }
        else if (next == roomdata->next1 && roomdata->sFlag) {
            sceVu0CopyVector(nxt, worldman->warpPoint[roomdata->sFlag - 1].pos);
            if (isEventArea == 52) {
                nxt[3] = 0.0f;
            }
            next = worldman->warpPoint[roomdata->sFlag - 1].block;
            worldman->warpFlag = 1;
        }
        else if (next == roomdata->next2 && roomdata->eFlag) {
            // Retail tests the east flag and uses the west flag for this warp.
            sceVu0CopyVector(nxt, worldman->warpPoint[roomdata->wFlag - 1].pos);
            if (isEventArea == 52) {
                nxt[3] = 0.0f;
            }
            next = worldman->warpPoint[roomdata->wFlag - 1].block;
            worldman->warpFlag = 1;
        }
        else if (next == roomdata->next3 && roomdata->wFlag) {
            sceVu0CopyVector(nxt, worldman->warpPoint[roomdata->eFlag - 1].pos);
            if (isEventArea == 52) {
                nxt[3] = 0.0f;
            }
            next = worldman->warpPoint[roomdata->eFlag - 1].block;
            worldman->warpFlag = 1;
        }
        else {
            goto offset;
        }
    }
    else {
        goto offset;
    }
    goto enter;
offset:
    sceVu0CopyVector(nxt, now);
    switch (direc) {
    case 2:
        nxt[1] += 1125.0f;
        nxt[3] = 3.1415927f;
        break;
    case 1:
        nxt[1] -= 1125.0f;
        nxt[3] = 0.0f;
        break;
    case 8:
        nxt[0] += 1125.0f;
        nxt[3] = 1.5707964f;
        break;
    case 4:
        nxt[0] -= 1125.0f;
        nxt[3] = -1.5707964f;
        break;
    }
enter:
    SetRoom(level, next);
    roomEnterFlag = 1;
    return next;
}

// Pixel data of a loaded texture chunk. Inferred inline; the name is ours.
static inline unsigned char* TextureDataOf(ccTexChunk* tex)
{
    if (tex->bltData) {
        return (unsigned char*)tex->bltData->dataAdrs;
    }
    return 0;
}

void DUNGEON::DrawMap()
{
    static float r = 0.0f;
    static float alpharate = 0.7f;
    int i;
    int j;
    int k;
    int x;
    int y;
    int sx;
    int sy;
    int idol;
    int tx;
    int ty;
    sceVu0FVECTOR p = { 0.0f, 0.0f, 0.0f, 1.0f };
    ccTexChunk* tex;
    unsigned char* texp;
    int alpha;
    sceVu0FVECTOR d;
    ccEntryObj* temp;

    if (worldman->dungeonMapMode != 1 && worldman->specialRoom == -1) {
        if (mapHideFlag != 0) {
            tex = (ccTexChunk*)ccs->GetChunkAdrsF("TEX_xdsmap02", 0);
            texp = TextureDataOf(tex);
            for (j = 0; j < 200; j++) {
                for (k = 199, i = 0; i < 200; k--, i++) {
                    switch (smallmap[level][i][j]) {
                    case 1:
                        texp[(255 - (j + 12)) * 256 + k + 12] = 0xFF;
                        break;
                    case 2:
                        texp[(255 - (j + 12)) * 256 + k + 12] = 0xFE;
                        break;
                    case 3:
                        texp[(255 - (j + 12)) * 256 + k + 12] = 0xFD;
                        break;
                    case 4:
                        texp[(255 - (j + 12)) * 256 + k + 12] = 0xFB;
                        break;
                    default:
                        texp[(255 - (j + 12)) * 256 + k + 12] = 1;
                        break;
                    }
                }
            }
            if (mapHideFlag != 2 && !eventMng->puppetShow) {
                SetMapStatus(ccMenu, 1);
            }
            mapHideFlag = 0;
        }
        map->transp = worldman->GetMapAlpha();
        map1->transp = worldman->GetMapAlpha();
        map2->transp = worldman->GetMapAlpha();
        map3->transp = worldman->GetMapAlpha();
        kanji[0]->transp = worldman->GetMapAlpha();
        ccRotate(r, 0.31415927f);
        alpha = (int)(64.0f * cosf(r)) + 80;
        if (alpha > 128) {
            alpha = 128;
        }
        sceVu0CopyVector(p, plw.pw->pos);
        sx = (int)(p[0] / 300.0f);
        sx = 200 - sx;
        sy = (int)(p[1] / 300.0f);
        sx = (float)(sx * 2) - 80.0f;
        sy = (float)(sy * 2) - 80.0f;
        sceVu0CopyVector(d, plw.pw->dirc);
        temp = g_entCtrl->mcHead;
        map1->rot = 0.0f;
        map1->SetCenter(0.0f, 0.0f);
        map1->SetTexPos(239, 1, 1);
        map1->SetTexelSize(4, 4);
        map1->SetDrawSize(4.0f, 4.0f);
        while (temp) {
            if (temp->entParam.floor == level && minimap[level][temp->entParam.block].flag == 1) {
                tx = temp->entParam.pos[0];
                ty = temp->entParam.pos[1];
                x = tx / 300;
                x = 200 - x;
                y = ty / 300;
                x *= 2;
                y *= 2;
                x -= 1;
                if (tx % 300 > 200) {
                    x -= 2;
                }
                if (ty % 300 <= 200) {
                    y -= 2;
                }
                map1->SetPos(x - sx, y - sy);
                map1->SetAlpha(128);
                map1->MakePacket(0, 1);
            }
            temp = temp->next;
        }
        temp = g_entCtrl->gimHead;
        map1->rot = 0.0f;
        map1->SetCenter(0.0f, 0.0f);
        map1->SetTexPos(243, 1, 1);
        map1->SetTexelSize(4, 4);
        map1->SetDrawSize(4.0f, 4.0f);
        while (temp) {
            if (temp->entParam.floor == level && minimap[level][temp->entParam.block].flag == 1) {
                idol = 0;
                if (temp->entParam.id >= 38 && temp->entParam.id < 45) {
                    idol = 1;
                }
                if (temp->entParam.id <= 5 || temp->entParam.id == 17 || idol == 1) {
                    tx = temp->entParam.pos[0];
                    ty = temp->entParam.pos[1];
                    x = tx / 300;
                    x = 200 - x;
                    y = ty / 300;
                    x *= 2;
                    y *= 2;
                    x -= 1;
                    if (tx % 300 > 200) {
                        x -= 2;
                    }
                    if (ty % 300 <= 200) {
                        y -= 2;
                    }
                    map1->SetPos(x - sx, y - sy);
                    map1->SetAlpha(128);
                    if (temp->entParam.id == 17 || idol == 1) {
                        if (temp->entParam.param[2]) {
                            map1->MakePacket(0, 1);
                        }
                    }
                    else {
                        map1->MakePacket(0, 1);
                    }
                }
            }
            temp = temp->next;
        }
        if (UpRoom[level] != 15 && minimap[level][UpRoom[level]].flag == 1) {
            x = (int)(startpos[0][level][0] / 300.0f);
            x = 200 - x;
            y = (int)(startpos[0][level][1] / 300.0f);
            map1->SetTexPos(233, 45, 1);
            map1->SetTexelSize(14, 10);
            map1->SetDrawSize(14.0f, 10.0f);
            map1->SetPos(x * 2 - sx, y * 2 - sy);
            map1->rot = 0.0f;
            map1->SetCenter(-6.0f, -5.0f);
            map1->SetAlpha(alpha);
            if (type != 8 && type != 9) {
                map1->MakePacket(0, 1);
            }
        }
        if (DownRoom[level] != 15 && minimap[level][DownRoom[level]].flag == 1) {
            x = (int)(startpos[1][level][0] / 300.0f);
            x = 200 - x;
            y = (int)(startpos[1][level][1] / 300.0f);
            map1->SetTexPos(225, 19, 1);
            map1->SetTexelSize(29, 10);
            map1->SetDrawSize(29.0f, 10.0f);
            map1->SetPos(x * 2 - sx, y * 2 - sy);
            map1->rot = 0.0f;
            map1->SetCenter(-15.0f, -5.0f);
            map1->SetAlpha(alpha);
            map1->MakePacket(0, 1);
        }
        if (type == 8 || type == 9) {
            temp = g_entCtrl->gimHead;
            for (i = 0; i < g_entCtrl->gimNum; i++) {
                if (temp->entParam.id == 20 && minimap[level][temp->entParam.block].flag == 1) {
                    x = (int)(temp->entParam.pos[0] / 300.0f);
                    x = 200 - x;
                    y = (int)(temp->entParam.pos[1] / 300.0f);
                    map1->rot = 0.0f;
                    map1->SetCenter(0.0f, 0.0f);
                    map1->SetTexPos(225, 70, 1);
                    map1->SetTexelSize(18, 18);
                    map1->SetDrawSize(18.0f, 18.0f);
                    map1->SetPos(x * 2 - 9 - sx, y * 2 - 9 - sy);
                    map1->SetAlpha(128);
                    map1->MakePacket(0, 1);
                    break;
                }
                temp = temp->next;
            }
        }
        map3->SetTexPos(0, 0, 1);
        map3->SetTexelSize(16, 16);
        map3->SetDrawSize(16.0f, 16.0f);
        map3->SetPos(80.0f, 80.0f);
        map3->rot = d[2];
        map3->SetCenter(-8.0f, -4.0f);
        map3->SetAlpha(alpha);
        map3->ctrl |= 0x40;
        map3->MakePacketS(0, 1);
        map3->ctrl &= ~0x40;
        map->SetTexPos(0, 0, 1);
        map->SetDrawSize(448.0f, 448.0f);
        map->SetTexelSize(224, 224);
        map->SetPos(-24 - sx, -24 - sy);
        map->SetAlpha(64.0f * alpharate);
        map->MakePacket(0, 1);
        map2->SetTexPos(0, 0, 1);
        map2->SetDrawSize(448.0f, 448.0f);
        map2->SetTexelSize(224, 224);
        map2->SetPos(-24 - sx, -24 - sy);
        map2->SetAlpha(128);
        map2->MakePacket(0, 1);
        map3->SendPacketS();
        map1->SendPacketS();
        map2->SendPacket();
        map->SendPacket();
        worldman->SetActiveLayer(1);
        if (type != 8 && type != 9) {
            kanji[0]->SetPos(350.0f, 34.0f);
            kanji[0]->SetColor(7);
            kanji[0]->Disp(levelstr[level], -1, 1.0f, 1.0f);
        }
    }
}

INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit7704);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit8234);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit8658);

void DUNGEON::MoveDoor(int here)
{
    int i;
    ccObj* obj;
    sceVu0FVECTOR n = { 0.0f, 0.0f, -1.0f, 1.0f };

    doorAnm = ccCheckActiveObject();
    if (room[level][here]) {
        for (i = 0; i < 4; i++) {
            if (door[i]) {
                if (!stillOpenDoor) {
                    if (doorAnm) {
                        if (!doorFlag) {
                            sceVu0CopyVector(n, door[i]->matrix[3]);
                            PlayDoorSound(type, n);
                        }
                        lockOff = door[i]->AnimateForward();
                        door[i]->HitEnable(1);
                        if (type != 3 && type != 7 && type != 8 && type != 9) {
                            door[i]->SetHitMatrix();
                        }
                        if (lockOff) {
                            if (type != 0 && type != 1 && type != 4 && type != 5 && type != 2 && type != 6) {
                                obj = (ccObj*)door[i]->GetSubstAdrsF("OBJ_w_9e20_", false);
                                DisableObjectHit(obj);
                            }
                        }
                    }
                    else {
                        if (CloseStart == FrameMaxOf(door[i])) {
                            sceVu0CopyVector(n, door[i]->matrix[3]);
                            PlayDoorSound(type, n);
                        }
                        if (CloseStart) {
                            obj = (ccObj*)door[i]->GetSubstAdrsF("OBJ_w_9e20_", false);
                            sceVu0CopyVector(n, obj->matrix[3]);
                            n[2] = n[2] - 6.4f;
                            sceVu0UnitMatrix(obj->matrix);
                            sceVu0TransMatrix(obj->matrix, obj->matrix, n);
                            obj->matCalcSW = 1;
                            door[i]->HitEnable(1);
                            door[i]->SetHitMatrix();
                        }
                    }
                }
                door[i]->Draw();
            }
        }
        if (doorAnm) {
            doorFlag = 1;
        }
        if (CloseStart == 1) {
            SetDoor(level, here);
        }
        if (CloseStart) {
            CloseStart--;
        }
    }
}

int DUNGEON::MakeMiniMap(int here)
{
    int i;
    int j;
    int ret;
    int sx;
    int sy;
    int step;
    float x;
    float y;
    float length;
    sceVu0FVECTOR p = { 0.0f, 0.0f, 0.0f, 1.0f };
    sceVu0FVECTOR p2 = { 0.0f, 0.0f, 0.0f, 1.0f };
    sceVu0FVECTOR p3 = { 0.0f, 0.0f, 0.0f, 1.0f };
    sceVu0FVECTOR n = { 0.0f, 0.0f, -1.0f, 1.0f };

    if (here >= 15) {
        return 0;
    }
    if (!minimap[level][here].flag) {
        minimap[level][here].flag = 1;
        p[0] = pos[level][here][0];
        p[1] = pos[level][here][1];
        p[2] = 1500.0f;
        p2[0] = pos[level][here][0];
        p2[1] = pos[level][here][1];
        p2[2] = -500.0f;
        if (!EventRoomType(edit, level, here)) {
            switch (minimap[level][here].size) {
            case 0:
                x = 150.0f + (p[0] - 1800.0f);
                y = 15.0f + (150.0f + (p[1] - 1800.0f));
                step = 12;
                break;
            case 1:
                x = 150.0f + (p[0] - 3300.0f);
                y = 15.0f + (150.0f + (p[1] - 3300.0f));
                step = 22;
                break;
            case 2:
                x = 150.0f + (p[0] - 6300.0f);
                y = 15.0f + (150.0f + (p[1] - 6300.0f));
                step = 42;
                break;
            }
        }
        else {
            x = 150.0f + (p[0] - 6300.0f);
            y = 15.0f + (150.0f + (p[1] - 6300.0f));
            step = 82;
        }
        p[1] = y;
        p2[1] = y;
        for (j = 0; j < step; j++) {
            p[0] = x;
            p2[0] = x;
            for (i = 0; i < step; i++) {
                ret = (int)(p[0] / 375.0f);
                sx = (int)((p[0] - 150.0f) / 300.0f);
                ret = (int)(p[1] / 375.0f);
                sy = (int)((p[1] - 165.0f) / 300.0f);
                if (sx < 200 && sy < 200 && (length = ccHitCheckLM(p, p2, 0xFFFFFFFF)) != -1.0f) {
                    if (!smallmap[level][sx][sy]) {
                        if (hitResultNearest.face.attlibute & 0x20000) {
                            smallmap[level][sx][sy] = 3;
                        }
                        else if (hitResultNearest.face.attlibute & 0x80000) {
                            smallmap[level][sx][sy] = 2;
                        }
                        else if ((hitResultNearest.face.attlibute & 0xF0F0F0) == 0xC0C0) {
                            smallmap[level][sx][sy] = 4;
                        }
                        else if ((hitResultNearest.face.attlibute & 0xF0F0F0) == 0x303030) {
                            smallmap[level][sx][sy] = 0;
                        }
                        else {
                            smallmap[level][sx][sy] = 1;
                        }
                    }
                }
                p[0] += 300.0f;
                p2[0] += 300.0f;
                p[2] = 1500.0f;
                p2[2] = -500.0f;
            }
            p[1] += 300.0f;
            p2[1] += 300.0f;
        }
        return 1;
    }
    return 0;
}

void DUNGEON::DrawEff()
{
    int i;
    int flag;

    for (i = 0; i < 60; i++) {
        if (fire[i]) {
            fire[i]->Move();
            fire[i]->Draw();
        }
    }
    for (i = 0; i < 32; i++) {
        if (roomlight[i]) {
            roomlight[i]->Draw();
        }
    }
    if (type == 8 || type == 9) {
        if (worldman->GetTime() == 2 || ishack == 3) {
            for (i = 0; i < 5; i++) {
                firefly[i]->Move();
                firefly[i]->Draw();
            }
        }
    }
    if (tree) {
        tree->AnimateForward();
        tree->Draw();
        for (i = 0; i < 20; i++) {
            leaf[i]->Move();
            leaf[i]->Draw();
        }
    }
}

void DUNGEON::DrawWater()
{
    static float u = 0.0f;

    if (water[0]) {
        water[0]->AnimateForward();
        water[1]->AnimateForward();
        water[2]->AnimateForward();
        SetUVOf(water[1], u, 0.0f, 2);
        SetUVOf(water[2], 0.0f, u, 1);
        u = 0.005f + u;
        if (u >= 1.0f) {
            u = 0.0f;
        }
        waterUVModifi((ccObj*)water[0]->GetSubstAdrsF("OBJ_f_8s40_", false));
        worldman->SetActiveLayer(1);
        water[1]->Draw();
        water[2]->Draw();
        worldman->SetActiveLayer(6);
        water[0]->Draw();
        worldman->refLayer->MakePacketDrawBuffTrans(texChunk);
    }
}

void DUNGEON::DrawBG(int here)
{
    static float v = 0.0f;
    static float v2 = 1.0f;
    sceVu0FVECTOR BGPos;
    sceVu0FVECTOR rot = { 0.0f, 0.0f, 0.0f, 1.0f };
    static sceVu0FVECTOR rot2 = { 0.0f, 0.0f, 0.0f, 1.0f };
    static sceVu0FVECTOR rot3 = { 0.0f, 0.0f, 0.0f, 1.0f };
    sceVu0FVECTOR scale;
    ccMaterial* mat;

    if (type == 8 || type == 9) {
        BGPos[0] = pos[level][here][0];
        BGPos[1] = pos[level][here][1];
        BGPos[2] = 0.0f;
        if (type == 8) {
            switch (worldman->GetBG()) {
            case 0:
                mat = (ccMaterial*)ccs->GetSubstAdrsF("MAT_sfp7bac1", 0);
                break;
            case 1:
                mat = (ccMaterial*)ccs->GetSubstAdrsF("MAT_sfp7bac2", 0);
                break;
            case 2:
                mat = (ccMaterial*)ccs->GetSubstAdrsF("MAT_sfp7bac3", 0);
                break;
            case 3:
                mat = (ccMaterial*)ccs->GetSubstAdrsF("MAT_sfp7bac4", 0);
                break;
            }
            mat->v = Ftoi12(v) - mat->chunk->cropV;
            v += 0.003f;
            if (!(v <= 1.0f)) {
                v -= 1.0f;
            }
        }
        if (type == 9) {
            switch (worldman->GetBG()) {
            case 0:
                mat = (ccMaterial*)ccs->GetSubstAdrsF("MAT_sfp9dat1_3", 0);
                break;
            case 1:
                mat = (ccMaterial*)ccs->GetSubstAdrsF("MAT_sfp9dat2_3", 0);
                break;
            case 2:
                mat = (ccMaterial*)ccs->GetSubstAdrsF("MAT_sfp9dat3_3", 0);
                break;
            case 3:
                mat = (ccMaterial*)ccs->GetSubstAdrsF("MAT_sfp9dat4_3", 0);
                break;
            }
            mat->v = Ftoi12(v) - mat->chunk->cropV;
            v += 0.003f;
            if (!(v <= 1.0f)) {
                v -= 1.0f;
            }
        }
        switch (minimap[level][here].size) {
        case 0:
            scale[0] = scale[1] = scale[2] = 0.5f;
            break;
        case 1:
            scale[0] = scale[1] = scale[2] = 1.0f;
            break;
        case 2:
            scale[0] = scale[1] = scale[2] = 1.5f;
            break;
        }
        ccLayer::active = worldman->bgLayer[0];
        BG[0]->SetMatrix_PosRotZYXScale(BGPos, rot, scale);
        BG[0]->Draw();
        ccLayer::active = worldman->bgLayer[1];
        BG[1]->SetMatrix_PosRotZYXScale(BGPos, rot, scale);
        BG[1]->Draw();
        ccLayer::active = worldman->bgLayer[2];
        BG[2]->SetMatrix_PosRotZYXScale(BGPos, rot2, scale);
        BG[2]->Draw();
        ccLayer::active = worldman->bgLayer[3];
        BG[3]->SetMatrix_PosRotZYXScale(BGPos, rot3, scale);
        BG[3]->Draw();
        if (type == 9) {
            ccLayer::active = worldman->bgLayer[4];
            BG[4]->SetMatrix_PosRotZYXScale(BGPos, rot2, scale);
            BG[4]->Draw();
        }
    }
}

// Block indices of two map-space offsets. Both arguments are evaluated before either conversion, x last.
// Inferred inline; the name is ours.
static inline void MapBlockOf(int& bx, int& by, float y, float x)
{
    bx = (int)(x / 750.0f);
    by = (int)(y / 750.0f);
}

void DUNGEON::Draw()
{
    int i;
    int j;
    int k;
    int xp;
    int yp;
    int ret;
    sceVu0FVECTOR rot = { 0.0f, 0.0f, 0.0f, 1.0f };
    sceVu0FVECTOR p = { 0.0f, 0.0f, 0.0f, 1.0f };
    sceVu0FVECTOR p2 = { 0.0f, 0.0f, 0.0f, 1.0f };
    sceVu0FVECTOR p3 = { 0.0f, 0.0f, 0.0f, 1.0f };
    sceVu0FVECTOR n = { 0.0f, 0.0f, -1.0f, 1.0f };
    int pos2d[4];
    sceVu0FVECTOR postmp;
    int here;
    ccTexChunk* tex;
    unsigned char* texp;
    unsigned int bgcol;

    GetRoom2DPos(pos2d);
    sceVu0CopyVector(p, plw.pw->pos);
    MapBlockOf(xp, yp, 30000.0f + -1.0f * p[1], 30000.0f + p[0]);
    xp = (int)(p[0] / 750.0f);
    yp = (int)(p[1] / 750.0f);
    here = realmap[level][xp][yp].here;
    worldman->Get2DPos(p, postmp);
    DrawBG(here);
    worldman->SetActiveLayer(1);
    DrawWater();
    worldman->SetActiveLayer(3);
    DrawEff();
    worldman->SetActiveLayer(1);
    rot[2] = rotate[level][here];
    if (type == 9) {
        objTexGrp->LockBlt();
    }
    for (i = 0; i < 10; i++) {
        if (object[i]) {
            object[i]->Draw();
        }
        if (anmobj[i]) {
            anmobj[i]->AnimateForward();
            anmobj[i]->Draw();
        }
        if (anmobj2[i]) {
            anmobj2[i]->AnimateForward();
            anmobj2[i]->Draw();
        }
    }
    MoveDoor(here);
    worldman->SetActiveLayer(1);
    ret = MakeMiniMap(here);
    if (ret) {
        tex = (ccTexChunk*)ccs->GetChunkAdrsF("TEX_xdsmap02", 0);
        texp = TextureDataOf(tex);
        for (j = 0; j < 200; j++) {
            for (k = 199, i = 0; i < 200; k--, i++) {
                switch (smallmap[level][i][j]) {
                case 1:
                    texp[(255 - (j + 12)) * 256 + k + 12] = 0xFF;
                    break;
                case 2:
                    texp[(255 - (j + 12)) * 256 + k + 12] = 0xFE;
                    break;
                case 3:
                    texp[(255 - (j + 12)) * 256 + k + 12] = 0xFD;
                    break;
                case 4:
                    texp[(255 - (j + 12)) * 256 + k + 12] = 0xFB;
                    break;
                }
            }
        }
    }
    if (room[level][here]) {
        bgcol = ccSys->bgColor;
        if (fog != bgcol) {
            SetBgColor(ccSys, fog);
        }
        if (roomEnterFlag) {
            SetPathFindingMap();
            roomEnterFlag = 0;
        }
        room[level][here]->Draw();
    }
    if (blockObject) {
        blockObject->Draw();
    }
    if (type == 9) {
        objTexGrp->UnlockBlt();
        objTexGrp->MakePacketLoadData(ccLayer::active);
    }
    worldman->SetActiveLayer(1);
    if (!game->inBattle) {
        DrawMap();
    }
    worldman->SetActiveLayer(0);
}

void DUNGEON::SetCenter(float x, float y)
{
    center[0] = x;
    center[1] = y;
}

void DUNGEON::AddCenter(float x, float y)
{
    center[0] += x;
    center[1] += y;
}

float DUNGEON::GetHeight(float x, float y)
{
    return 0.0f;
}

void DUNGEON::GetStartPosition(float* p)
{
    sceVu0CopyVector(p, startpos[0][0]);
}

void DUNGEON::GetRoom2DPos(int* pos2d)
{
    int here;
    int size;
    int ret;
    sceVu0FVECTOR tmp;

    here = game->block;
    ret = EventRoomType(edit, level, here);
    if (!ret) {
        switch (minimap[level][here].size) {
        case 0:
            size = 10;
            break;
        case 1:
            size = 20;
            break;
        case 2:
            size = 40;
            break;
        }
    }
    else {
        size = 80;
    }
    worldman->Get2DPos(pos[level][here], tmp);
    pos2d[0] = (int)tmp[0];
    pos2d[1] = (int)tmp[1];
    pos2d[0] -= size / 2;
    pos2d[1] -= size / 2;
    pos2d[2] = size;
}

// Block indices of two map-space offsets; retail discards them. Its arguments are evaluated before either
// conversion, x last. Inferred inline; the name is ours.
static inline void MapBlock(float y, float x)
{
    int i;
    int j;

    i = (int)(x / 750.0f);
    j = (int)(y / 750.0f);
}

// Map block index of a world coordinate. Inferred inline; the name is ours.
static inline int ToBlock(float v)
{
    return (int)(v / 750.0f);
}

int DUNGEON::ShowMap()
{
    int now;
    int i;
    int j;
    int k;
    sceVu0FVECTOR rot = { 0.0f, 0.0f, 0.0f, 1.0f };
    sceVu0FVECTOR p = { 0.0f, 0.0f, 0.0f, 1.0f };
    sceVu0FVECTOR p2 = { 0.0f, 0.0f, 0.0f, 1.0f };
    sceVu0FVECTOR p3 = { 0.0f, 0.0f, 0.0f, 1.0f };
    sceVu0FVECTOR n = { 0.0f, 0.0f, -1.0f, 1.0f };
    int here;
    ccTexChunk* tex;
    unsigned char* texp;

    sceVu0CopyVector(p, plw.pw->pos);
    MapBlock(30000.0f + -1.0f * p[1], 30000.0f + p[0]);
    now = (int)(p[0] / 750.0f);
    here = realmap[level][now][ToBlock(p[1])].here;
    DeleteRoom(level, here);
    tex = (ccTexChunk*)ccs->GetChunkAdrsF("TEX_xdsmap02", 0);
    texp = TextureDataOf(tex);
    for (now = 0; now < 15; now++) {
        if (animIdx[level][now].info && !minimap[level][now].flag) {
            SetRoom(level, now);
            MakeMiniMap(now);
            for (j = 0; j < 200; j++) {
                for (k = 199, i = 0; i < 200; k--, i++) {
                    switch (smallmap[level][i][j]) {
                    case 1:
                        texp[(255 - (j + 12)) * 256 + k + 12] = 0xFF;
                        break;
                    case 2:
                        texp[(255 - (j + 12)) * 256 + k + 12] = 0xFE;
                        break;
                    case 3:
                        texp[(255 - (j + 12)) * 256 + k + 12] = 0xFD;
                        break;
                    case 4:
                        texp[(255 - (j + 12)) * 256 + k + 12] = 0xFB;
                        break;
                    }
                }
            }
            DeleteRoom(level, now);
            return 0;
        }
    }
    SetRoom(level, here);
    return 1;
}

int DUNGEON::CheckEntryCircle(int lvl, int idx)
{
    int i;
    ROOMDATA* roomdata;

    if (!edit) {
        return 1;
    }
    for (i = 0; i < edit->gimnum; i++) {
        if (lvl == edit->gimname[i].floor && idx == edit->gimname[i].index) {
            switch (edit->gimname[i].type) {
            case 0:
                break;
            case 1:
                return 0;
            case 2:
                return 0;
            case 3:
                return 0;
            case 4:
                return 0;
            }
        }
    }
    roomdata = edit->roomname;
    for (i = 0; i < edit->roomnum; i++) {
        if (roomdata[i].eventFlag && lvl == roomdata[i].floor && idx == roomdata[i].index) {
            return 0;
        }
    }
    return 1;
}

int DUNGEON::CheckEntryItemBox(int lvl, int idx)
{
    int i;
    ROOMDATA* roomdata;

    if (!edit) {
        if (fieldrand(100) < 20) {
            return 0;
        }
        return 1;
    }
    for (i = 0; i < edit->gimnum; i++) {
        if (lvl == edit->gimname[i].floor && idx == edit->gimname[i].index) {
            switch (edit->gimname[i].type) {
            case 0:
                return 0;
            case 1:
                return 0;
            case 2:
                return 0;
            case 3:
                return 0;
            case 4:
                return 0;
            }
        }
    }
    roomdata = edit->roomname;
    for (i = 0; i < edit->roomnum; i++) {
        if (roomdata[i].eventFlag && lvl == roomdata[i].floor && idx == roomdata[i].index) {
            return 0;
        }
    }
    if (fieldrand(100) < 20) {
        return 0;
    }
    return 1;
}

INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit9002);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit9003);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit9004);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit9005);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit9006);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit9007);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit9008);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/dungeon", lit9009);
