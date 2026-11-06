// D:\usr\RpgUS\prog\source\enemyL.cpp
// Enemy type L (five groups: x1, l1, w1/wa, the d* family and the g* family):
// a ccEnemy with weapon trails, dust and fire breath. The g group also has
// lights and animates its model's scale, colour and texture.

// Declare ccClump::Duplicate and ChangeClut, and ccEnemy::initSkillList and
// actEscape(int, float) (see their headers).
#define CCCLUMP_CHANGE_CLUT
#define CCENEMY_INIT_SKILL_LIST
#define ENEMY_ACT_ESCAPE_TYPE

#include "include_asm.h"
#include "string.h"
#include "source/calc.h"
#include "source/enemy.h"
#include "source/enesub.h"
#include "system/libcc3d.h"
#include "system/libcc3d_eff.h"
#include "system/libccs.h"
#include "system/libccs2.h"
#include "system/sysmem.h"
#include "system/system.h"

class ccEnemyL : public ccEnemy {  // size 0x3b0
public:
    /* 0x340 */ ccEnemyWeaponCtrl* wc;
    /* 0x344 */ ccEnemyDustCtrl* dc;
    /* 0x348 */ ccEnemyBreath* br;
    /* 0x34C */ int elgType;
    /* 0x350 */ ccObj* bobj0;
    /* 0x354 */ ccObj* bobj1;
    /* 0x358 */ ccModelDmaST* stBuf0;
    /* 0x35C */ unsigned short surfaceDeg;
    /* 0x35E */ unsigned short attackType;
    /* 0x360 */ unsigned short damageDeg;
    /* 0x362 */ unsigned short damageNum;
    /* 0x364 */ unsigned short damageCnt;
    /* 0x366 */ unsigned short damageBlink;
    /* 0x368 */ float springCnt;
    /* 0x36C */ float springDec;
    /* 0x370 */ float springZoom;
    /* 0x380 */ sceVu0FVECTOR scale;
    /* 0x390 */ signed short scaleDeg[4];
    /* 0x398 */ float scaleOfs;
    /* 0x39C */ unsigned char lgtFlag : 1;
    /* 0x39E */ signed short lgtDeg;
    /* 0x3A0 */ ccOmniLight* lgt[2];

    ccEnemyL(ccEntry* ent);
    void think();
    void action();
    void moveEL();
    void moveEL2();
    void exclusive();
    void exclELW();
    void exclELD();
    void animScale();
    void animColor();
    void animTexture();
    void setLight();
    void delLight();
    void setExtendSkill();
    void initELG();
    void moveELG();
    void dispELG();
    void exclELG();
    void note(ccAnmNote* note);
};
typedef char check_size_ccEnemyL[sizeof(ccEnemyL) == 0x3b0 ? 1 : -1];

// Only the members used here (the ccSkillParam members aren't reconstructed yet).
class ccEnemySkillParam {  // size 0xe8
public:
    /* 0x00 */ char atc[0x70];  // ccSkillParam atc0, atc1
    /* 0x70 */ int mag0;
    /* 0x74 */ int mag1;
    /* 0x78 */ char ski[0x70];  // ccSkillParam ski0, ski1
};

char elx1AnmTbl[11][30] = {
    "ANM_elx1atc0",
    "",
    "",
    "",
    "",
    "",
    "ANM_elx1nut0",
    "ANM_elx1mov0",
    "ANM_elx1dmg0",
    "ANM_elx1dmg1",
    "ANM_elx1dwn0",
};

char ell1AnmTbl[11][30] = {
    "ANM_ell1atc0",
    "ANM_ell1atc1",
    "",
    "",
    "ANM_ell1ski0",
    "",
    "ANM_ell1nut0",
    "ANM_ell1mov0",
    "ANM_ell1dmg0",
    "ANM_ell1dmg1",
    "ANM_ell1dwn0",
};

char elw1AnmTbl[11][30] = {
    "ANM_elw1atc0",
    "ANM_elw1atc1",
    "ANM_elw1mag0",
    "ANM_elw1mag0",
    "ANM_elw1ski0",
    "",
    "ANM_elw1nut0",
    "ANM_elw1mov0",
    "ANM_elw1dmg0",
    "ANM_elw1dmg1",
    "ANM_elw1dwn0",
};

char elwaAnmTbl[11][30] = {
    "ANM_elwaatc0",
    "ANM_elwaatc1",
    "ANM_elwamag0",
    "ANM_elwamag0",
    "ANM_elwaski0",
    "",
    "ANM_elwanut0",
    "ANM_elwamov0",
    "ANM_elwadmg0",
    "ANM_elwadmg1",
    "ANM_elwadwn0",
};

char eldfAnmTbl[11][30] = {
    "ANM_eldfatc0",
    "",
    "ANM_eldfmag0",
    "ANM_eldfmag0",
    "ANM_eldfski0",
    "ANM_eldfski1",
    "ANM_eldfnut0",
    "ANM_eldfmov0",
    "ANM_eldfdmg0",
    "ANM_eldfdmg1",
    "ANM_eldfdwn0",
};

char eldaAnmTbl[11][30] = {
    "ANM_eldaatc0",
    "",
    "ANM_eldamag0",
    "ANM_eldamag0",
    "ANM_eldaski0",
    "ANM_eldaski1",
    "ANM_eldanut0",
    "ANM_eldamov0",
    "ANM_eldadmg0",
    "ANM_eldadmg1",
    "ANM_eldadwn0",
};

char eldwAnmTbl[11][30] = {
    "ANM_eldwatc0",
    "",
    "ANM_eldwmag0",
    "ANM_eldwmag0",
    "ANM_eldwski0",
    "ANM_eldwski1",
    "ANM_eldwnut0",
    "ANM_eldwmov0",
    "ANM_eldwdmg0",
    "ANM_eldwdmg1",
    "ANM_eldwdwn0",
};

char eldeAnmTbl[11][30] = {
    "ANM_eldeatc0",
    "",
    "ANM_eldemag0",
    "ANM_eldemag0",
    "ANM_eldeski0",
    "ANM_eldeski1",
    "ANM_eldenut0",
    "ANM_eldemov0",
    "ANM_eldedmg0",
    "ANM_eldedmg1",
    "ANM_eldedwn0",
};

char eldlAnmTbl[11][30] = {
    "ANM_eldlatc0",
    "",
    "ANM_eldlmag0",
    "ANM_eldlmag0",
    "ANM_eldlski0",
    "ANM_eldlski1",
    "ANM_eldlnut0",
    "ANM_eldlmov0",
    "ANM_eldldmg0",
    "ANM_eldldmg1",
    "ANM_eldldwn0",
};

char elddAnmTbl[11][30] = {
    "ANM_elddatc0",
    "",
    "ANM_elddmag0",
    "ANM_elddmag0",
    "ANM_elddski0",
    "ANM_elddski1",
    "ANM_elddnut0",
    "ANM_elddmov0",
    "ANM_eldddmg0",
    "ANM_eldddmg1",
    "ANM_eldddwn0",
};

char eldzAnmTbl[11][30] = {
    "ANM_eldzatc0",
    "",
    "ANM_eldzmag0",
    "ANM_eldzmag0",
    "ANM_eldzski0",
    "ANM_eldzski1",
    "ANM_eldznut0",
    "ANM_eldzmov0",
    "ANM_eldzdmg0",
    "ANM_eldzdmg1",
    "ANM_eldzdwn0",
};

char elgxAnmTbl[11][30] = {
    "ANM_elgxatc0",
    "",
    "ANM_elgxmag0",
    "ANM_elgxmag0",
    "",
    "",
    "ANM_elgxnut0",
    "ANM_elgxnut0",
    "ANM_elgxdmg0",
    "ANM_elgxdmg1",
    "ANM_elgxdwn0",
};

char elg1AnmTbl[11][30] = {
    "ANM_elg1atc0",
    "",
    "ANM_elg1mag0",
    "ANM_elg1mag0",
    "",
    "",
    "ANM_elg1nut0",
    "ANM_elg1nut0",
    "ANM_elg1dmg0",
    "ANM_elg1dmg0",
    "ANM_elg1dwn0",
};

char elgaAnmTbl[11][30] = {
    "ANM_elgaatc0",
    "",
    "ANM_elgamag0",
    "ANM_elgamag0",
    "",
    "",
    "ANM_elganut0",
    "ANM_elganut0",
    "ANM_elgadmg0",
    "ANM_elgadmg0",
    "ANM_elgadwn0",
};

// Not in the debug info.
static ccEnemyWpInfo elx1WpInfo[1] = {
    { "", "OBJ_t0 head", 0x1992, 0.5f, 0.0f, 0, 1, 1, { { 25.0f, 75.0f, 0.0f, 1.0f } } },
};

static ccEnemyWpInfo ell1WpInfo[4] = {
    { "", "OBJ_t0 l hand", 0x1992, 0.6f, 0.0f, 0, 1, 1, { { 0.0f, 0.0f, 0.0f, 1.0f } } },
    { "", "OBJ_t0 r hand", 0x1992, 0.6f, 0.0f, 0, 1, 1, { { 0.0f, 0.0f, 0.0f, 1.0f } } },
    { "", "OBJ_t0 r toe0", 0x1992, 0.6f, 0.0f, 0, 1, 1, { { 0.0f, 0.0f, 0.0f, 1.0f } } },
    { "", "OBJ_sword", 0x1B6, 0.6f, -1.0f, 2, 12, 4, { { 0.0f, -20.0f, 0.0f, 1.0f }, { 0.0f, -50.0f, 0.0f, 1.0f }, { 0.0f, -100.0f, 0.0f, 1.0f }, { 0.0f, -165.0f, 0.0f, 1.0f } } },
};

static ccEnemyWpInfo elw1WpInfo[5] = {
    { "", "OBJ_t0 head", 0x92, 1.0f, 0.0f, 0, 1, 1, { { 0.0f, 80.0f, 0.0f, 1.0f } } },
    { "", "OBJ_t0 tail2", 0x65E, 1.0f, -1.0f, 1, 12, 4, { { -100.0f, -50.0f, 0.0f, 1.0f }, { -30.0f, 0.0f, 0.0f, 1.0f }, { 50.0f, 0.0f, 0.0f, 1.0f }, { 200.0f, -30.0f, 0.0f, 1.0f } } },
    { "", "OBJ_t0 tail2", 0x15E, 1.0f, -1.0f, 2, 12, 4, { { -100.0f, -50.0f, 0.0f, 1.0f }, { -30.0f, 0.0f, 0.0f, 1.0f }, { 50.0f, 0.0f, 0.0f, 1.0f }, { 200.0f, -40.0f, 0.0f, 1.0f } } },
    { "", "OBJ_t0 head", 0x612, 0.7f, 0.0f, 0, 1, 1, { { 10.0f, 13.0f, 20.0f, 1.0f } } },
    { "", "OBJ_t0 head", 0x612, 0.7f, 0.0f, 0, 1, 1, { { 10.0f, 13.0f, -20.0f, 1.0f } } },
};

static ccEnemyWpInfo eldfWpInfo[3] = {
    { "", "OBJ_t0 head", 0x192, 1.0f, 0.0f, 0, 1, 1, { { 20.0f, 110.0f, 0.0f, 1.0f } } },
    { "", "OBJ_t0 head", 0x1E12, 0.7f, 0.0f, 0, 1, 1, { { 40.0f, 30.0f, 20.0f, 1.0f } } },
    { "", "OBJ_t0 head", 0x1E12, 0.7f, 0.0f, 0, 1, 1, { { 40.0f, 30.0f, -20.0f, 1.0f } } },
};

static ccEnemyWpInfo eldaWpInfo[3] = {
    { "", "OBJ_t0 head", 0x192, 1.0f, 0.0f, 0, 1, 1, { { 20.0f, 110.0f, 0.0f, 1.0f } } },
    { "", "OBJ_t0 head", 0x1E12, 0.7f, 0.0f, 0, 1, 1, { { 55.0f, 55.0f, 110.0f, 1.0f } } },
    { "", "OBJ_t0 head", 0x1E12, 0.7f, 0.0f, 0, 1, 1, { { 55.0f, 55.0f, -110.0f, 1.0f } } },
};

static ccEnemyWpInfo eldwWpInfo[3] = {
    { "", "OBJ_t0 head", 0x192, 1.0f, 0.0f, 0, 1, 1, { { 20.0f, 110.0f, 0.0f, 1.0f } } },
    { "", "OBJ_t0 head", 0x1E12, 0.7f, 0.0f, 0, 1, 1, { { 38.0f, 50.0f, 20.0f, 1.0f } } },
    { "", "OBJ_t0 head", 0x1E12, 0.7f, 0.0f, 0, 1, 1, { { 38.0f, 50.0f, -20.0f, 1.0f } } },
};

static ccEnemyWpInfo eldeWpInfo[3] = {
    { "", "OBJ_t0 head", 0x192, 0.7f, 0.0f, 0, 1, 1, { { 30.0f, 100.0f, 0.0f, 1.0f } } },
    { "", "OBJ_t0 head", 0x1E12, 0.7f, 0.0f, 0, 1, 1, { { 50.0f, 42.0f, 30.0f, 1.0f } } },
    { "", "OBJ_t0 head", 0x1E12, 0.7f, 0.0f, 0, 1, 1, { { 50.0f, 42.0f, -30.0f, 1.0f } } },
};

static ccEnemyWpInfo eldlWpInfo[3] = {
    { "", "OBJ_t0 head", 0x192, 1.0f, 0.0f, 0, 1, 1, { { 20.0f, 110.0f, 0.0f, 1.0f } } },
    { "", "OBJ_t0 head", 0x1E12, 0.7f, 0.0f, 0, 1, 1, { { 52.0f, 30.0f, 20.0f, 1.0f } } },
    { "", "OBJ_t0 head", 0x1E12, 0.7f, 0.0f, 0, 1, 1, { { 52.0f, 30.0f, -20.0f, 1.0f } } },
};

static ccEnemyWpInfo elddWpInfo[3] = {
    { "", "OBJ_t0 head", 0x192, 1.0f, 0.0f, 0, 1, 1, { { 20.0f, 50.0f, 0.0f, 1.0f } } },
    { "", "OBJ_t0 head", 0x1E12, 0.7f, 0.0f, 0, 1, 1, { { 40.0f, 25.0f, 25.0f, 1.0f } } },
    { "", "OBJ_t0 head", 0x1E12, 0.7f, 0.0f, 0, 1, 1, { { 40.0f, 25.0f, -25.0f, 1.0f } } },
};

static ccEnemyWpInfo eldzWpInfo[3] = {
    { "", "OBJ_t0 head", 0x192, 1.0f, 0.0f, 0, 1, 1, { { 0.0f, 60.0f, 0.0f, 1.0f } } },
    { "", "OBJ_t0 head", 0x1E12, 0.7f, 0.0f, 0, 1, 1, { { 15.0f, 25.0f, 30.0f, 1.0f } } },
    { "", "OBJ_t0 head", 0x1E12, 0.7f, 0.0f, 0, 1, 1, { { 15.0f, 25.0f, -30.0f, 1.0f } } },
};

static ccEnemyWpInfo elgxWpInfo[1] = {
    { "", "OBJ_elgxbody", 0x1F92, 1.2f, 0.0f, 0, 1, 1, { { 0.0f, 0.0f, 0.0f, 1.0f } } },
};

static ccEnemyWpInfo elg1WpInfo[2] = {
    { "", "OBJ_elg1ndl1", 0x1992, 1.0f, 0.0f, 0, 1, 1, { { 0.0f, -300.0f, -50.0f, 1.0f } } },
    { "", "OBJ_elg1lng1", 0x612, 1.2f, 0.0f, 0, 1, 1, { { 0.0f, 0.0f, 0.0f, 1.0f } } },
};

static ccEnemyWpInfo elgaWpInfo[4] = {
    { "", "OBJ_elgacan1b", 0x1FDE, 2.0f, -1.0f, 3, 16, 4, { { 0.0f, 0.0f, 0.0f, 1.0f }, { 0.0f, -100.0f, 0.0f, 1.0f }, { 0.0f, -180.0f, 0.0f, 1.0f }, { 0.0f, -200.0f, 0.0f, 1.0f } } },
    { "", "OBJ_elgacan2b", 0x1FDE, 2.0f, -1.0f, 3, 16, 4, { { 0.0f, 0.0f, 0.0f, 1.0f }, { 0.0f, -100.0f, 0.0f, 1.0f }, { 0.0f, -180.0f, 0.0f, 1.0f }, { 0.0f, -200.0f, 0.0f, 1.0f } } },
    { "", "OBJ_elgacan3b", 0x1FDE, 2.0f, -1.0f, 3, 16, 4, { { 0.0f, 0.0f, 0.0f, 1.0f }, { 0.0f, -100.0f, 0.0f, 1.0f }, { 0.0f, -180.0f, 0.0f, 1.0f }, { 0.0f, -200.0f, 0.0f, 1.0f } } },
    { "", "OBJ_elgacan4b", 0x1FDE, 2.0f, -1.0f, 3, 16, 4, { { 0.0f, 0.0f, 0.0f, 1.0f }, { 0.0f, -100.0f, 0.0f, 1.0f }, { 0.0f, -180.0f, 0.0f, 1.0f }, { 0.0f, -200.0f, 0.0f, 1.0f } } },
};

static ccEnemyDustInfo elw1DustInfo[3] = {
    { 10, 8, 20, 4, 20, 29, 6.0f, 150.0f, { 0.0f, 0.0f, 0.0f, 1.0f } },
    { 6, 8, 30, 0, 0, 30, 4.0f, 100.0f, { 0.0f, 0.0f, 0.0f, 1.0f } },
    { 7, 8, 30, 0, 0, 30, 4.0f, 100.0f, { 0.0f, 0.0f, 0.0f, 1.0f } },
};

static ccEnemyDustInfo eld1DustInfo[7] = {
    { 10, 8, 30, 8, 45, 60, 6.0f, 150.0f, { 0.0f, 0.0f, 0.0f, 1.0f } },
    { 4, 3, 20, 2, 206, 210, 3.0f, 0.0f, { -100.0f, -200.0f, 0.0f, 1.0f } },
    { 4, 3, 20, 2, 206, 210, 3.0f, 0.0f, { 100.0f, -200.0f, 0.0f, 1.0f } },
    { 7, 3, 20, 0, 0, 60, 3.0f, 0.0f, { -100.0f, -400.0f, 0.0f, 1.0f } },
    { 7, 3, 20, 0, 0, 60, 3.0f, 0.0f, { 180.0f, -50.0f, 0.0f, 1.0f } },
    { 7, 3, 20, 0, 60, 120, 3.0f, 0.0f, { 100.0f, -400.0f, 0.0f, 1.0f } },
    { 7, 3, 20, 0, 60, 120, 3.0f, 0.0f, { -180.0f, -50.0f, 0.0f, 1.0f } },
};

static ccEnemyBrParam elBrParam[3] = {
    { 48, 122, 168, 1, { 40.0f, 0.0f, 0.0f, 1.2f }, { -0.02f, 0.0f, 0.0f, 0.14f }, { -0.15f, 0.0f, 0.0f, 0.1f } },
    { 48, 60, 96, 1, { 30.0f, 0.0f, 0.0f, 1.2f }, { -0.04f, 0.0f, 0.0f, 0.14f }, { -0.04f, 0.0f, 0.0f, 0.02f } },
    { 48, 29, 59, 1, { 30.0f, 0.0f, 0.0f, 1.2f }, { -0.01f, 0.0f, 0.0f, 0.14f }, { -0.25f, 0.0f, 0.0f, 0.1f } },
};

static ccEnemyBrInfo elBrInfo[17] = {
    { 0, 207, 0, 0, "OBJ_t0 head", "EFF_plane01", "CLT_elw1fire" },
    { 0, 209, 0, 0, "OBJ_t0 head", "EFF_plane01", "CLT_elw1firec1" },
    { 0, 204, 0, 0, "OBJ_t0 head", "EFF_plane01", "CLT_elwafire" },
    { 0, 205, 0, 0, "OBJ_t0 head", "EFF_plane01", "CLT_elwafirec1" },
    { 0, 204, 0, 0, "OBJ_t0 head", "EFF_plane01", "CLT_elwafire" },
    { 0, 204, 0, 0, "OBJ_t0 head", "EFF_plane01", "CLT_elwafire" },
    { 0, 44, 0, 0, "OBJ_t0 head", "EFF_plane01", "" },
    { 0, 205, 0, 0, "OBJ_t0 head", "EFF_plane01", "" },
    { 0, 207, 0, 0, "OBJ_t0 head", "EFF_plane01", "" },
    { 0, 209, 0, 0, "OBJ_t0 head", "EFF_plane01", "" },
    { 0, 206, 0, 0, "OBJ_t0 head", "EFF_plane01", "" },
    { 0, 208, 0, 0, "OBJ_t0 head", "EFF_plane01", "" },
    { 0, 204, 0, 0, "OBJ_t0 head", "EFF_plane01", "" },
    { 0, 204, 0, 0, "OBJ_t0 head", "EFF_plane01", "" },
    { 0, 204, 0, 0, "OBJ_t0 head", "EFF_plane01", "" },
    { 0, 204, 0, 0, "OBJ_t0 head", "EFF_plane01", "" },
    { 0, 204, 0, 0, "OBJ_t0 head", "EFF_plane01", "" },
};

ccSkillParam* ccGetSkillParam(int id);

static void ccDestEnemyL(ccEntryObj* obj);

ccChar* ccEntryEnemyL(ccEntry* ent)
{
    ccEnemy* ew;

    ew = new ccEnemyL(ent);
    return ew;
}

static void ccDestEnemyL(ccEntryObj* obj)
{
    ccEnemyL* gw;
    ccEnemyWeaponCtrl* wc;
    ccEnemyDustCtrl* dc;
    ccEnemyBreath* br;
    int i;

    gw = (ccEnemyL*)obj;
    wc = gw->wc;
    if (wc) {
        delete wc;
    }
    dc = gw->dc;
    if (dc) {
        delete dc;
    }
    br = gw->br;
    if (br) {
        delete br;
    }
    if (gw->stBuf0) {
        delete gw->stBuf0;
    }
    gw->delLight();
    for (i = 0; i < 2; i++) {
        if (gw->lgt[i]) {
            delete gw->lgt[i];
        }
    }
}

ccEnemyL::ccEnemyL(ccEntry* ent)
{
    ccEnemyBrInfo* bi;
    int lid;
    int i;

    initEnemy(ent);
    actNum = 0;
    actCnt = 0;
    anmNumOld = -1;
    anmNum = 6;
    switch (eneId) {
    case 193:
        eneType = 0;
        break;
    case 194:
    case 195:
    case 196:
        eneType = 1;
        break;
    case 197:
    case 198:
    case 199:
    case 200:
    case 201:
    case 202:
        eneType = 2;
        break;
    case 203:
    case 204:
    case 205:
    case 206:
        eneType = 3;
        switch (eneId) {
        case 203:
            elgType = 0;
            break;
        case 204:
            elgType = 1;
            break;
        case 205:
            elgType = 2;
            break;
        case 206:
            elgType = 3;
            break;
        }
        break;
    case 207:
    case 208:
    case 209:
    case 210:
    case 211:
    case 212:
    case 213:
    case 214:
    case 215:
    case 216:
    case 217:
        eneType = 4;
        break;
    }
    wc = 0;
    switch (eneType) {
    case 0:
        wc = new ccEnemyWeaponCtrl(1, elx1WpInfo, this);
        break;
    case 1:
        wc = new ccEnemyWeaponCtrl(4, ell1WpInfo, this);
        break;
    case 2:
        wc = new ccEnemyWeaponCtrl(5, elw1WpInfo, this);
        break;
    case 3:
        switch (elgType) {
        case 0:
            wc = new ccEnemyWeaponCtrl(1, elgxWpInfo, this);
            break;
        case 1:
        case 2:
            wc = new ccEnemyWeaponCtrl(2, elg1WpInfo, this);
            break;
        case 3:
            wc = new ccEnemyWeaponCtrl(4, elgaWpInfo, this);
            break;
        }
        break;
    case 4:
        switch (eneId) {
        case 207:
        case 213:
        case 215:
        case 216:
        case 217:
            wc = new ccEnemyWeaponCtrl(3, eldfWpInfo, this);
            break;
        case 208:
            wc = new ccEnemyWeaponCtrl(3, eldaWpInfo, this);
            break;
        case 209:
            wc = new ccEnemyWeaponCtrl(3, eldwWpInfo, this);
            break;
        case 210:
            wc = new ccEnemyWeaponCtrl(3, eldeWpInfo, this);
            break;
        case 211:
            wc = new ccEnemyWeaponCtrl(3, eldlWpInfo, this);
            break;
        case 212:
            wc = new ccEnemyWeaponCtrl(3, elddWpInfo, this);
            break;
        case 214:
            wc = new ccEnemyWeaponCtrl(3, eldzWpInfo, this);
            break;
        }
        break;
    }
    dc = 0;
    switch (eneType) {
    case 2:
        dc = new ccEnemyDustCtrl(3, elw1DustInfo, this);
        break;
    case 4:
        dc = new ccEnemyDustCtrl(7, eld1DustInfo, this);
        break;
    }
    br = 0;
    switch (eneType) {
    case 2:
    case 4:
        br = new ccEnemyBreath;
        if (br) {
            switch (eneType) {
            case 2:
                lid = eneId - 197;
                break;
            case 4:
                lid = eneId - 201;
                break;
            }
            bi = &elBrInfo[lid];
            bi->objp = (ccObj*)clump->GetObjAdrsF(bi->objName, 0, 0);
            bi->ccsc = ccsc;
            br->initBreath(bi);
        }
        break;
    }
    bobj0 = bobj1 = 0;
    stBuf0 = 0;
    surfaceDeg = 0;
    attackType = 0;
    damageDeg = damageNum = damageCnt = damageBlink = 0;
    springCnt = springDec = springZoom = 0.0f;
    scale[0] = scale[1] = scale[2] = scale[3] = 1.0f;
    scaleDeg[0] = ccRandS();
    scaleDeg[1] = ccRandS();
    scaleDeg[2] = ccRandS();
    scaleDeg[3] = ccRandS();
    scaleOfs = 0.0f;
    for (i = 0; i < 2; i++) {
        lgt[i] = 0;
    }
    lgtFlag = 0;
    lgtDeg = 0;
    if (eneType == 3) {
        initELG();
    }
    destFunc = ccDestEnemyL;
}

void ccEnemyL::think()
{
    defaultThink();
}

void ccEnemyL::action()
{
    switch (actNum) {
    case 0:
        if (actCnt == 0) {
            anmNum = 6;
        }
        break;
    case 2:
        if (actCnt == 0) {
            anmNum = 7;
        }
        break;
    case 3:
        if (actCnt == 0) {
            anmNum = 7;
        }
        break;
    case 1:
        if (actCnt == 0) {
            anmNum = 7;
        }
        break;
    case 4:
        if (actCnt == 0) {
            anmNum = 7;
        }
        break;
    case 6:
        if (actCnt == 0) {
            atkCnt = 0;
        } else {
            atkCnt++;
            if (anmFlag) {
                actionFlag = 1;
            }
        }
        break;
    case 7:
        if (actCnt == 0) {
            anmNum = (ccRand() & 1) + 8;
        }
        if (anmFlag) {
            actionFlag = 1;
        }
        break;
    case 8:
        if (actCnt == 0) {
            anmNum = 10;
            speed = 0.0f;
        }
        break;
    case 9:
        break;
    }
    switch (eneType) {
    case 4:
    case 2:
        moveEL2();
        break;
    case 0:
    case 1:
    default:
        moveEL();
        break;
    case 3:
        moveELG();
        break;
    }
    if (anmNum == 7) {
        moveFlag = 1;
    } else {
        moveFlag = 0;
    }
    if (eneType == 3) {
        dispSW = 0;
    }
}

// Nonmatching: float-argument load order only (the stale-byte problem; the
// matched enemy files fix theirs with knobs).
#ifdef NON_MATCHING
void ccEnemyL::moveEL()
{
    switch (actNum) {
    case 0:
        if (targetFlag) {
            actFollow(targetDirc, 0.08f, 0.0f, 0.3f, 0.0f);
        } else {
            ccSetDist(&speed, 0.0f, 0.3f);
        }
        break;
    case 2:
        if (!(actCnt & 0xF)) {
            ccSetRadDisperse(&targetDirc, 1.5707964f);
        }
        actFollow(targetDirc, 0.02f, 0.5f * maxSpd, 0.03f, 1.0f);
        ccSetRad(&dirc[2], mdirc[2], 0.05f);
        break;
    case 3:
        if (targetFlag) {
            actFollow(targetDirc, 0.03f, maxSpd, 0.02f, 1.0f);
        }
        break;
    case 1:
        actEscape();
        break;
    case 4:
        actFollow(baseDirc, 0.03f, 0.6f * maxSpd, 0.3f, 1.0f);
        break;
    case 5:
        if (targetFlag) {
            actFollow(targetDirc, 0.08f, 0.0f, 0.3f, 0.0f);
        } else {
            ccSetDist(&speed, 0.0f, 0.3f);
        }
        break;
    case 6:
        if (targetFlag) {
            actFollow(targetDirc, 0.08f, 0.0f, 0.3f, 0.0f);
        }
        break;
    case 7:
        ccSetDist(&speed, 0.0f, 0.5f);
        break;
    case 8:
        break;
    case 9:
        break;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/source/enemyL/moveEL__8ccEnemyLFv.s")
#endif

// Nonmatching: float-argument load order only (the stale-byte problem; the
// matched enemy files fix theirs with knobs).
#ifdef NON_MATCHING
void ccEnemyL::moveEL2()
{
    switch (actNum) {
    case 0:
        if (targetFlag) {
            actFollow(targetDirc, 0.08f, 0.0f, 0.3f, 0.0f);
        } else {
            ccSetDist(&speed, 0.0f, 0.3f);
        }
        break;
    case 2:
        if (!(actCnt & 0xF)) {
            ccSetRadDisperse(&targetDirc, 0.7853982f);
        }
        actFollow(targetDirc, 0.01f, 0.5f * maxSpd, 0.06f, 1.0f);
        break;
    case 3:
        if (targetFlag) {
            actFollow(targetDirc, 0.03f, maxSpd, 0.02f, 1.5f);
        }
        break;
    case 1:
        actEscape(1, 0.3f);
        break;
    case 4:
        actFollow(baseDirc, 0.01f, 0.5f * maxSpd, 0.06f, 0.0f);
        break;
    case 5:
        if (targetFlag) {
            actFollow(targetDirc, 0.08f, 0.0f, 0.3f, 0.0f);
        } else {
            ccSetDist(&speed, 0.0f, 0.3f);
        }
        break;
    case 6:
        switch (atkNum) {
        case 4:
            actFollow(targetDirc, 0.08f, 0.0f, 0.3f, 0.0f);
            break;
        case 5:
        default:
            actFollow(targetDirc, 0.08f, 0.0f, 0.3f, 0.0f);
            break;
        }
        break;
    case 7:
        ccSetDist(&speed, 0.0f, 0.5f);
        break;
    case 8:
        break;
    case 9:
        break;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/source/enemyL/moveEL2__8ccEnemyLFv.s")
#endif

void ccEnemyL::exclusive()
{
    if (eneType == 3) {
        dispELG();
    }
    if (wc) {
        wc->ctrl(this);
    }
    if (dc) {
        dc->ctrl(this, 0);
    }
    switch (eneType) {
    case 2:
        exclELW();
        break;
    case 4:
        exclELD();
        break;
    case 3:
        exclELG();
        break;
    }
}

void ccEnemyL::exclELW()
{
    ccEnemyBrParam* bp;

    if (dispSW && br) {
        br->ctrlBreath();
        if (targetFlag && actNum == 6 && atkNum == 4) {
            bp = &elBrParam[2];
            br->setBreath(bp, this);
        }
    }
}

INCLUDE_ASM("asm/nonmatchings/source/enemyL/exclELD__8ccEnemyLFv.s")
INCLUDE_ASM("asm/nonmatchings/source/enemyL/animScale__8ccEnemyLFv.s")
INCLUDE_ASM("asm/nonmatchings/source/enemyL/animColor__8ccEnemyLFv.s")
INCLUDE_ASM("asm/nonmatchings/source/enemyL/animTexture__8ccEnemyLFv.s")
INCLUDE_ASM("asm/nonmatchings/source/enemyL/setLight__8ccEnemyLFv.s")

void ccEnemyL::delLight()
{
    int i;

    if (lgtFlag) {
        for (i = 0; i < 2; i++) {
            if (lgt[i]) {
                cc3d->lightGrp.DelGrp(lgt[i]);
            }
        }
        lgtFlag = 0;
    }
}

// The extra skills of the g group, by elgType (1 to 3). Not in the debug info.
static const int elgSkillTbl[3][8] = {
    { 0xC4, 0xC8, 0xCC, 0xD0, 0x104, 0x108, 0x10C, 0x110 },
    { 0xF4, 0xF8, 0xFC, 0x100, 0xD4, 0xD8, 0xDC, 0xE0 },
    { 0xE4, 0xE8, 0xEC, 0xF0, 0x114, 0x118, 0x11C, 0x120 },
};

// Nonmatching attempt: it reads elgSkillTbl, which the graft only reaches
// through a C body (the game's code addresses it from the jump table before it).
#ifdef NON_MATCHING
void ccEnemyL::setExtendSkill()
{
    ccEnemySkill* lst;
    ccSkillParam* lspp;
    int lsid;
    int i;

    if (actNum == 6) {
        return;
    }
    for (i = 0; i < skillNum; i++) {
        lst = &skillList[i];
        switch (lst->atkId) {
        case 2:
        case 3:
            switch (elgType) {
            case 0:
                lsid = ccRand() % 304;
                if (lsid < 0) {
                    lsid = -lsid;
                }
                if (lsid < 150) {
                    lsid += 150;
                }
                if (lsid > 294) {
                    lsid -= 9;
                }
                if (lsid == 152 || lsid == 155 || (lsid >= 163 && lsid <= 192 && lsid != 177)) {
                    lsid = ccRand() % 102;
                    if (lsid < 0) {
                        lsid = -lsid;
                    }
                    lsid += 193;
                }
                lspp = ccGetSkillParam(lsid);
                if (lsid >= 193 && *(short*)((char*)lspp + 0x30) == 1) {
                    lsid++;
                }
                break;
            case 1:
            case 2:
            case 3:
                lsid = ccRand() % 8;
                if (lsid < 0) {
                    lsid = -lsid;
                }
                lsid = elgSkillTbl[elgType - 1][lsid];
                lspp = ccGetSkillParam(lsid);
                break;
            }
            lst->skiId = lsid;
            lst->skiParam = lspp;
            setSkillRate();
            break;
        }
    }
    SP = 999;
}
#else
INCLUDE_ASM("asm/nonmatchings/source/enemyL/setExtendSkill__8ccEnemyLFv.s")
#endif

// A copy of n elements of es bytes from src in a new block. Inline: the
// arguments are bound right to left (the count's load, then src), and the size
// is computed once in the body, as in the game. The block pointer has no
// debug-info local. The name is ours.
inline void* DupMem(void* src, int n, int es)
{
    int size = n * es;
    void* p = ccMalloc(size);

    if (p) {
        memcpy(p, src, size);
    }
    return p;
}

// Object-first setter: the light is loaded once for both stores. The name is
// ours.
inline void SetFarDown(ccOmniLight* l, float end, float end2)
{
    l->farDownEnd = end;
    l->farDownEnd2 = end2;
}

// Nonmatching (4 words): the game loads stData before shifting the vertex
// count into the size (`sll s3` after `lw s1`); here the shift comes first.
void ccEnemyL::initELG()
{
    ccMaterialChunk* mater;
    ccClutChunk* clut;
    int i;
    int m0;
    int m1;

    switch (elgType) {
    case 0:
        break;
    case 1:
    case 2:
        bobj0 = (ccObj*)anm->GetSubstAdrsF("OBJ_elg1body", 0);
        bobj1 = (ccObj*)anm->GetSubstAdrsF("OBJ_elg1body2", 0);
        clump->Duplicate(0x2008);
        stBuf0 = (ccModelDmaST*)DupMem(bobj0->model->mmat->stData,
                                       bobj0->model->mmat->vertexNum, sizeof(ccModelDmaST));
        if (elgType == 2) {
            mater = (ccMaterialChunk*)ccsc->GetChunkAdrsF("MAT_clut2", 0);
            clut = (ccClutChunk*)ccsc->GetChunkAdrsF("CLT_elg1bodyc1", 0);
            clump->ChangeClut(clut, mater);
        }
        break;
    case 3:
        break;
    }
    switch (elgType) {
    case 1:
    case 2:
        if (eneType == 3) {
            for (i = 0; i < 2; i++) {
                lgt[i] = new ccOmniLight;
            }
            switch (elgType) {
            case 1:
            default:
                m1 = 0x80E0FF;
                break;
            case 2:
                m1 = 0xFF4040;
                break;
            }
            for (i = 0; i < 2; i++) {
                lgt[i]->farDownStart = 0.0f;
                SetFarDown(lgt[i], 1500.0f, 2250000.0f);
                ccSetColor(lgt[i]->color, m1, 1.0f);
            }
        }
        break;
    }
    m0 = sParam->mag0;
    m1 = sParam->mag1;
    sParam->mag0 = 1;
    sParam->mag1 = 1;
    initSkillList();
    sParam->mag0 = m0;
    sParam->mag1 = m1;
    maxSP = 999;
}

// Nonmatching: float-argument load order only (the stale-byte problem; the
// matched enemy files fix theirs with knobs).
#ifdef NON_MATCHING
void ccEnemyL::moveELG()
{
    switch (actNum) {
    case 0:
        if (targetFlag) {
            actFollow(targetDirc, 0.02f, 0.0f, 0.3f, 0.0f);
        } else {
            ccSetDist(&speed, 0.0f, 0.3f);
        }
        break;
    case 2:
        if (!(actCnt & 0xF)) {
            ccSetRadDisperse(&targetDirc, 0.7853982f);
        }
        actFollow(targetDirc, 0.01f, 0.5f * maxSpd, 0.06f, 1.0f);
        break;
    case 3:
        if (targetFlag) {
            actFollow(targetDirc, 0.02f, maxSpd, 0.02f, 1.5f);
        }
        break;
    case 1:
        actEscape(1, 0.3f);
        break;
    case 4:
        actFollow(baseDirc, 0.02f, 0.5f * maxSpd, 0.06f, 0.0f);
        break;
    case 5:
        if (targetFlag) {
            actFollow(targetDirc, 0.02f, 0.0f, 0.3f, 0.0f);
        } else {
            ccSetDist(&speed, 0.0f, 0.3f);
        }
        break;
    case 6:
        actFollow(targetDirc, 0.04f, 0.0f, 0.3f, 0.0f);
        break;
    case 7:
        ccSetDist(&speed, 0.0f, 0.5f);
        break;
    case 8:
        break;
    case 9:
        break;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/source/enemyL/moveELG__8ccEnemyLFv.s")
#endif

INCLUDE_ASM("asm/nonmatchings/source/enemyL/dispELG__8ccEnemyLFv.s")

void ccEnemyL::exclELG()
{
    if (dispSW) {
        setExtendSkill();
        switch (elgType) {
        case 0:
            break;
        case 1:
        case 2:
            setLight();
            animScale();
            animColor();
            animTexture();
            break;
        case 3:
            break;
        }
    }
}

void ccEnemyL::note(ccAnmNote* note)
{
    if (wc) {
        wc->note(this, note);
    }
    switch (note->event) {
    case 1:
    case 2:
        if (dc) {
            dc->ctrl(this, 1);
        }
        break;
    }
}
