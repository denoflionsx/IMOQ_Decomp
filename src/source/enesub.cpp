#include "include_asm.h"
#include "libvu0.h"
#include "source/enemy.h"
#include "source/enesub.h"
#include "source/player.h"
#include "system/libcc3d.h"

class ccDummyPosRotChunk;

class ccPrimVert {
public:
    /* 0x00 bit 0 */ unsigned char calcFlag : 1;
    /* 0x04 */ unsigned int color;
    /* 0x10 */ sceVu0FVECTOR pos;
    /* 0x20 */ int pos2[4];
}; /* size 0x30 */

class ccPrimRadInfo {
public:
    /* 0x00 */ signed short type;
    /* 0x02 */ signed short pnum;
    /* 0x04 */ float center;
    /* 0x08 */ float length;
    /* 0x0C */ float width;
    /* 0x10 */ float fzoom;
    /* 0x14 */ unsigned int col0;
    /* 0x18 */ unsigned int col1;
}; /* size 0x1c */

class ccPrimPart {
public:
    /* 0x00 */ int life;
    /* 0x04 */ float alpha;
    /* 0x08 */ unsigned int col0;
    /* 0x0C */ unsigned int col1;
    /* 0x10 */ ccPrimVert vert[4];

    void setAlphaPart(float a);
}; /* size 0xd0 */

class ccEnemyCell {
public:
    /* 0x00 bit 0 */ signed short insert : 1;
    /* 0x02 */ signed short life;
    /* 0x04 */ float alpha;
    /* 0x08 */ ccEnemyCell* pre;
    /* 0x0C */ ccEnemyCell* next;
    /* 0x10 */ ccPrimVert vert[4];
}; /* size 0xd0 */

class ccEnemyWeapon {
public:
    /* 0x00 bit 0 */ int extObjFlag : 1;
    /* 0x00 bit 1 */ int flashFlag : 1;
    /* 0x00 bit 2 */ int flashType : 1;
    /* 0x04 */ int type;
    /* 0x08 */ int attr;
    /* 0x0C */ signed short cellNum;
    /* 0x0E */ signed short edgeNum;
    /* 0x10 */ float edgeRate[4];
    /* 0x20 */ ccEnemyCell* cell;
    /* 0x24 */ ccEnemyCell* head;
    /* 0x28 */ ccEnemyCell* tail;
    /* 0x2C */ int cellActive;
    /* 0x30 */ ccEnemyWpInfo* info;
    /* 0x34 */ ccEntryObj* user;
    /* 0x38 */ ccDummyPosRotChunk* dmyp;
    /* 0x3C */ ccObj* objp;
    /* 0x40 */ int flashLife;
    /* 0x44 */ ccPrimRadiate* wpRadiate;
    /* 0x48 */ ccPrimPacket packet;
    /* 0x5C */ ccPrimPacket packetL;
    /* 0x70 */ ccEnemyWeapon* next;

    void initCell(ccEnemyCell* c);
    void initCellColorHSV(ccEnemyCell* c);
}; /* size 0x74 */

class ccGimBoxRad : public ccPrimRadiate {
public:
    ccGimBoxRad(ccPrimRadInfo* info, ccChar* user)
        : ccPrimRadiate(info, user)
    {
    }
    void ctrl();
};

class ccEnemyWeaponRad : public ccPrimRadiate {
public:
    void ctrl();
};

extern ccPrimRadInfo boxRadInfo[1];
extern ccPrimRadInfo wpRadInfo[1];

inline void AddLight(ccLight* l)
{
    cc3d->lightGrp.AddGrp(l);
}

inline void DelLight(ccLight* l)
{
    cc3d->lightGrp.DelGrp(l);
}

// Places a coordinate frame at pos. The name is ours.
inline void SetCoordPos(ccCoord* c, float* pos)
{
    sceVu0UnitMatrix(c->matrix);
    sceVu0TransMatrix(c->matrix, c->matrix, pos);
    c->matCalcSW = 1;
}

INCLUDE_ASM("asm/gcmn/nonmatchings/source/enesub", hsv2rgb__FUi);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/enesub", ccFractionalRgba__FUiUif);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/enesub", ccFractionalHsv__FUiff);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/enesub", eneSplineB__FPfPfPfPfPff);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/enesub", eneSplineH__FPfPfPfPfPfff);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/enesub", makePacket__12ccPrimPacketF5cczQW5cczQW5cczQW5cczQWi);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/enesub", sendPacket__12ccPrimPacketFi);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/enesub", setAlphaPart__10ccPrimPartFf);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/enesub", __ct__13ccPrimRadiateFP13ccPrimRadInfoP6ccChar);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/enesub", __dt__13ccPrimRadiateFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/enesub", init__13ccPrimRadiateFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/enesub", setColorRadiate__13ccPrimRadiateFUiUi);
void ccPrimRadiate::setLight(float* pos)
{
    ccTransPosFW2LW(pos, pos);
    SetCoordPos(lgt, pos);
    AddLight(lgt);
    lgtFlag = 1;
}

void ccPrimRadiate::delLight()
{
    if (lgtFlag) {
        DelLight(lgt);
        lgtFlag = 0;
    }
}

INCLUDE_ASM("asm/gcmn/nonmatchings/source/enesub", create__13ccPrimRadiateFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/enesub", createPlate__13ccPrimRadiateFPA4_f);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/enesub", createRing__13ccPrimRadiateFPA4_f);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/enesub", disp__13ccPrimRadiateFP10ccPrimPart);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/enesub", main__13ccPrimRadiateFv);
void ccPrimRadiate::ctrl()
{
}

INCLUDE_ASM("asm/gcmn/nonmatchings/source/enesub", ccCheckDustColor__FP6ccChar);
void ccEnemyEffDust(float* lpos, int num, float scale)
{
    ccEnemyEffDust(lpos, num, scale, 30, 0x6D);
}

INCLUDE_ASM("asm/gcmn/nonmatchings/source/enesub", ccEnemyEffDust__FPfifii);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/enesub", ccEnemyEffDustRing__FPfffiii);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/enesub", ccEnemyEffDustRing__FP6ccCharPfffiii);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/enesub", __ct__15ccEnemyDustCtrlFiP15ccEnemyDustInfoP10ccEntryObj);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/enesub", __dt__15ccEnemyDustCtrlFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/enesub", ctrl__15ccEnemyDustCtrlFP10ccEntryObji);
void ccPiLimit(float* rot)
{
    if (*rot > 3.1415927f) {
        *rot -= 6.2831855f;
    }
    if (*rot < -3.1415927f) {
        *rot += 6.2831855f;
    }
}

float ccPiLimit(float rot)
{
    if (rot > 3.1415927f) {
        rot -= 6.2831855f;
    }
    if (rot < -3.1415927f) {
        rot += 6.2831855f;
    }
    return rot;
}

INCLUDE_ASM("asm/gcmn/nonmatchings/source/enesub", lwmat2lmat__FPA4_fi);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/enesub", ccSetMat2Rot__FPA4_fPf);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/enesub", mov2rot__FPfPfPf);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/enesub", init__13ccEnemyBrPartFPA4_fP14ccEnemyBrParam);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/enesub", anim__13ccEnemyBrPartFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/enesub", move__13ccEnemyBrPartFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/enesub", explode__13ccEnemyBrPartFv);
ccEnemyBreath::ccEnemyBreath()
{
}

INCLUDE_ASM("asm/gcmn/nonmatchings/source/enesub", __dt__13ccEnemyBreathFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/enesub", initBreath__13ccEnemyBreathFP13ccEnemyBrInfo);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/enesub", ctrlBreath__13ccEnemyBreathFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/enesub", setBreath__13ccEnemyBreathFP14ccEnemyBrParamP10ccEntryObj);
ccPrimRadiate* entryBoxRadiate(ccChar* user)
{
    return new ccGimBoxRad(boxRadInfo, user);
}

INCLUDE_ASM("asm/gcmn/nonmatchings/source/enesub", ctrl__11ccGimBoxRadFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/enesub", ctrl__16ccEnemyWeaponRadFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/enesub", __ct__13ccEnemyWeaponFP13ccEnemyWpInfoP10ccEntryObj);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/enesub", __dt__13ccEnemyWeaponFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/enesub", init__13ccEnemyWeaponFi);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/enesub", setEdgeRate__13ccEnemyWeaponFv);
void ccEnemyWeapon::initCell(ccEnemyCell* c)
{
    c->life = 0;
    c->alpha = 1.0f;
    c->insert = 0;
    initCellColorHSV(c);
    c->pre = c->next = 0;
}

INCLUDE_ASM("asm/gcmn/nonmatchings/source/enesub", initCellColorHSV__13ccEnemyWeaponFP11ccEnemyCell);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/enesub", getNewCell__13ccEnemyWeaponFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/enesub", interpolateCell__13ccEnemyWeaponFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/enesub", makePacketCell__13ccEnemyWeaponFP10ccPrimVerti);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/enesub", setCell__13ccEnemyWeaponFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/enesub", ctrlCell__13ccEnemyWeaponFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/enesub", dispCell__13ccEnemyWeaponFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/enesub", ctrlRadiate__13ccEnemyWeaponFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/enesub", checkWeapon__13ccEnemyWeaponFii);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/enesub", __ct__17ccEnemyWeaponCtrlFiP13ccEnemyWpInfoP10ccEntryObj);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/enesub", __dt__17ccEnemyWeaponCtrlFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/enesub", ctrl__17ccEnemyWeaponCtrlFP10ccEntryObj);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/enesub", note__17ccEnemyWeaponCtrlFP10ccEntryObjP9ccAnmNote);
