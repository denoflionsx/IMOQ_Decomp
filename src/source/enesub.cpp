#include "include_asm.h"
#include "libvu0.h"
#include "math.h"
#include "source/enemy.h"
#include "source/enesub.h"
#include "source/player.h"
#include "source/common.h"
#include "source/world_man.h"
#include "system/libcc3d.h"
#include "system/libcc3d_eff.h"
#include "system/libccs.h"
#include "system/system.h"

#define ZERO_VECTOR(v) __asm__ volatile("sqc2 $vf0, 0x0(%0)" : : "r"(v))

class ccDummyPosRotChunk;

unsigned int hsv2rgb(unsigned int hsv);
class ccEff;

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

    ccEnemyWeapon(ccEnemyWpInfo* wi, ccEntryObj* op);
    ~ccEnemyWeapon();
    void init(int stype);
    void initCell(ccEnemyCell* c);
    void initCellColorHSV(ccEnemyCell* c);
    ccEnemyCell* getNewCell();
    bool checkWeapon(int ev, int idx);
}; /* size 0x74 */

class ccEnemyDust {
public:
    /* 0x00 */ ccEnemyDustInfo* info;
    /* 0x04 */ ccEntryObj* user;
    /* 0x08 */ signed short frameNum;
    /* 0x0C */ ccEnemyDust* next;

    ccEnemyDust(ccEnemyDustInfo* di, ccEntryObj* op)
    {
        info = di;
        user = op;
        frameNum = 0;
    }
    ~ccEnemyDust()
    {
        info = 0;
        user = 0;
    }
}; /* size 0x10 */

class ccEnemyBrPart {
public:
    /* 0x00 bit 0 */ unsigned char landFlag : 1;
    /* 0x00 bit 1 */ unsigned char wallFlag : 1;
    /* 0x02 */ unsigned short life;
    /* 0x04 */ unsigned short type;
    /* 0x06 */ unsigned short actNum;
    /* 0x08 */ unsigned short actCnt;
    /* 0x0A */ unsigned short effAnmPat;
    /* 0x0C */ float transparency;
    /* 0x10 */ sceVu0FVECTOR mdirc;
    /* 0x20 */ sceVu0FVECTOR velocity;
    /* 0x30 */ int status;
    /* 0x34 */ float rate;
    /* 0x38 */ ccEff* eff;
    /* 0x3C */ ccEnemyBrInfo* binfo;
    /* 0x40 */ ccEnemyBrParam* bparam;
    /* 0x44 */ ccEnemyBrPart* next;

    void move();
    void anim();

    // Counts down the part's life and frees it at zero. The name is ours.
    bool decLife()
    {
        if (--life == 0) {
            status = 0;
            return true;
        }
        return false;
    }
}; /* size 0x48 */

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

extern unsigned int attrRgbTable[8];
extern unsigned int attrHsvTable[8];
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
// Scales an HSV colour's saturation by 1.4 - rate and its alpha by alpha.
unsigned int ccFractionalHsv(unsigned int hsv, float rate, float alpha)
{
    int h;
    int s;
    int v;
    int a;
    float af;
    unsigned int col;

    v = hsv & 0xFF;
    s = (hsv >> 8) & 0xFF;
    h = (hsv >> 16) & 0xFF;
    a = (hsv >> 24) & 0xFF;
    af = s;
    af *= 1.4f - rate;
    s = af;
    if (s < 0) {
        s = 0;
    }
    if (s > 255) {
        s = 255;
    }
    af = a;
    af *= alpha;
    a = af;
    if (a < 0) {
        a = 0;
    }
    if (a > 255) {
        a = 255;
    }
    col = hsv2rgb((h << 16) | (s << 8) | v);
    return (a << 24) | col;
}

// Cubic Bezier through p0..p3 at t.
void eneSplineB(float* dp, float* p0, float* p1, float* p2, float* p3, float t)
{
    float T = 1.0f - t;
    float b0 = T * (T * T);
    float b1 = t * (3.0f * T * T);
    float b2 = t * (3.0f * T * t);
    float b3 = t * (t * t);

    dp[0] = p0[0] * b0 + p1[0] * b1 + p2[0] * b2 + p3[0] * b3;
    dp[1] = p0[1] * b0 + p1[1] * b1 + p2[1] * b2 + p3[1] * b3;
    dp[2] = p0[2] * b0 + p1[2] * b1 + p2[2] * b2 + p3[2] * b3;
    dp[3] = 1.0f;
}

INCLUDE_ASM("asm/gcmn/nonmatchings/source/enesub", eneSplineH__FPfPfPfPfPfff);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/enesub", makePacket__12ccPrimPacketF5cczQW5cczQW5cczQW5cczQWi);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/enesub", sendPacket__12ccPrimPacketFi);
void ccPrimPart::setAlphaPart(float rate)
{
    ccPrimVert* lv;
    int ai;
    float af;
    int i;

    for (i = 0; i < 4; i++) {
        lv = &vert[i];
        if (i & 1) {
            ai = col1 >> 24;
        }
        else {
            ai = col0 >> 24;
        }
        af = ai;
        af *= rate;
        ai = af;
        if (ai > 255) {
            ai = 255;
        }
        if (ai < 0) {
            ai = 0;
        }
        lv->color &= 0xFFFFFF;
        lv->color |= ai << 24;
    }
}

ccPrimRadiate::ccPrimRadiate(ccPrimRadInfo* inf, ccChar* chr)
{
    user = 0;
    info = 0;
    part = 0;
    partC = 0;
    lgt = 0;
    user = chr;
    info = inf;
    init();
    part = new ccPrimPart[info->pnum];
    if (inf->type & 0x10) {
        partC = new ccPrimPart[info->pnum];
    }
    lgt = new ccOmniLight;
    init();
}

ccPrimRadiate::~ccPrimRadiate()
{
    user = 0;
    info = 0;
    if (part) {
        delete[] part;
    }
    if (partC) {
        delete[] partC;
    }
    if (lgt) {
        delLight();
        delete lgt;
    }
}

void ccPrimRadiate::init()
{
    ZERO_VECTOR(pos);
    *(u_long128*)rot = 0;
    type = info->type;
    pnum = info->pnum;
    center = info->center;
    angle = 6.2831855f / pnum;
    bank = 0.0f;
    alpha = lscale = scale = 1.0f;
    width = info->width;
    length = info->length;
    fzoom = info->fzoom;
    dpLength = 0.0f;
    dpBank = 0.0f;
    setColorRadiate(info->col0, info->col1);
    radFlag = 0;
    lgtFlag = 0;
    life = actNum = actCnt = 0;
    param[0] = param[1] = param[2] = param[3] = 0.0f;
}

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
void ccPrimRadiate::main()
{
    if (radFlag) {
        ctrl();
        create();
        if (part) {
            disp(part);
        }
        if (partC) {
            disp(partC);
        }
    }
}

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
void ccEnemyEffDustRing(ccChar* chr, float* opos, float scale, float radius, int div, int life, int ptcl)
{
    class S {
    public:
        float pos[4];
        float vec[4];
        float mat[4][4];
    };
    S* s;

    s = (S*)ccSys->spadAdrs;
    ccSys->spadAdrs += sizeof(S);
    sceVu0CopyVector(s->vec, chr->dirc);
    sceVu0UnitMatrix(s->mat);
    sceVu0RotMatrix(s->mat, s->mat, s->vec);
    sceVu0CopyVector(s->vec, opos);
    sceVu0ApplyMatrix(s->vec, s->mat, s->vec);
    sceVu0CopyVector(s->pos, chr->pos);
    ccTransPosFW2LW(s->pos, s->pos);
    sceVu0AddVector(s->pos, s->pos, s->vec);
    s->pos[3] = 1.0f;
    ccEnemyEffDustRing(s->pos, scale, radius, div, life, ptcl);
    ccSys->spadAdrs = (unsigned int)s;
}

ccEnemyDustCtrl::ccEnemyDustCtrl(int dn, ccEnemyDustInfo* di, ccEntryObj* op)
{
    ccEnemyDust* lds;
    ccEnemyDust* pre;
    int i;

    dsNum = 0;
    dsTop = 0;
    for (i = 0; i < dn; i++) {
        lds = new ccEnemyDust(di, op);
        if (lds) {
            if (i == 0) {
                dsTop = lds;
            }
            else {
                pre->next = lds;
            }
            pre = lds;
            di++;
            dsNum++;
        }
    }
}

ccEnemyDustCtrl::~ccEnemyDustCtrl()
{
    ccEnemyDust* lds;
    ccEnemyDust* ldsn;
    int i;

    for (i = 0, lds = dsTop; i < dsNum; i++) {
        if (lds) {
            ldsn = lds->next;
            delete lds;
            lds = ldsn;
        }
    }
}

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

void lwmat2lmat(float (*lmat)[4], int type)
{
    float ltrans[4];
    float lrot[4];
    float umat[4][4];

    sceVu0CopyVector(ltrans, lmat[3]);
    switch (type) {
    case 0:
        lrot[0] = 1.5707964f;
        lrot[1] = 1.5707964f;
        lrot[2] = 0.0f;
        lrot[3] = 1.0f;
        sceVu0UnitMatrix(umat);
        sceVu0RotMatrix(umat, umat, lrot);
        sceVu0MulMatrix(lmat, lmat, umat);
        break;
    case 1:
        break;
    }
}

// Recovers XYZ rotation angles from a rotation matrix.
void ccSetMat2Rot(float (*mat)[4], float* rot)
{
    struct S {
        sceVu0FMATRIX m;
        sceVu0FVECTOR t;
        sceVu0FVECTOR pos;
    };
    S* s;

    s = (S*)ccSpadAlloc(sizeof(S));
    sceVu0CopyMatrix(s->m, mat);
    __asm__ volatile("sq $0, 0x0(%0)" : : "r"(s->t));
    s->t[1] = 1.0f;
    s->t[2] = 1.0f;
    sceVu0ApplyMatrix(s->t, s->m, s->t);
    s->pos[0] = atan2f(s->t[2], s->t[1]);
    sceVu0RotMatrixX(s->m, s->m, -s->pos[0]);
    __asm__ volatile("sq $0, 0x0(%0)" : : "r"(s->t));
    s->t[0] = 1.0f;
    sceVu0ApplyMatrix(s->t, s->m, s->t);
    s->pos[1] = -atan2f(s->t[2], s->t[0]);
    sceVu0RotMatrixY(s->m, s->m, -s->pos[1]);
    __asm__ volatile("sq $0, 0x0(%0)" : : "r"(s->t));
    s->t[0] = 1.0f;
    sceVu0ApplyMatrix(s->t, s->m, s->t);
    s->pos[2] = atan2f(s->t[1], s->t[0]);
    sceVu0RotMatrixZ(s->m, s->m, -s->pos[2]);
    rot[0] = s->pos[0];
    rot[1] = s->pos[1];
    rot[2] = s->pos[2];
    rot[3] = 0.0f;
    ccSys->spadAdrs = (unsigned int)s;
}

INCLUDE_ASM("asm/gcmn/nonmatchings/source/enesub", mov2rot__FPfPfPf);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/enesub", init__13ccEnemyBrPartFPA4_fP14ccEnemyBrParam);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/enesub", anim__13ccEnemyBrPartFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/enesub", move__13ccEnemyBrPartFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/enesub", explode__13ccEnemyBrPartFv);
ccEnemyBreath::ccEnemyBreath()
{
}

ccEnemyBreath::~ccEnemyBreath()
{
    ccEnemyBrPart* bp;
    ccEnemyBrPart* bp1;
    int i;

    for (i = 0, bp = bpart; i < 64; i++) {
        bp1 = bp->next;
        delete bp->eff;
        delete bp;
        bp = bp1;
    }
}

void ccEnemyBreath::initBreath(ccEnemyBrInfo* bi)
{
    ccEnemyBrPart* bp0;
    ccEnemyBrPart* bp;
    int i;

    breathNum = 0;
    binfo = bi;
    objMouth = bi->objp;
    for (i = 0; i < 64; i++) {
        bp = new ccEnemyBrPart;
        if (i == 0) {
            bpart = bp;
            bp0 = bp;
        }
        bp->status = 0;
        bp->binfo = bi;
        bp->eff = new ccEff((ccEffChunk*)bi->ccsc->GetChunkAdrsF(bi->effName, 0), 0);
        if (*bi->cltName) {
            ccStream* sc = bi->ccsc;
            ccEff* eff = bp->eff;
            eff->tex.clutChunk = (ccClutChunk*)sc->GetChunkAdrsF(bi->cltName, 0);
        }
        bp0->next = bp;
        bp0 = bp;
    }
}

void ccEnemyBreath::ctrlBreath()
{
    ccEnemyBrPart* bp;
    int i;

    for (i = 0, bp = bpart; i < 64; i++) {
        if (bp->status) {
            bp->move();
            bp->anim();
            worldman->SetActiveLayer(3);
            bp->eff->Draw(bp->effAnmPat);
            worldman->SetActiveLayer(0);
            if (bp->decLife()) {
                breathNum--;
            }
        }
        bp = bp->next;
    }
}

INCLUDE_ASM("asm/gcmn/nonmatchings/source/enesub", setBreath__13ccEnemyBreathFP14ccEnemyBrParamP10ccEntryObj);
ccPrimRadiate* entryBoxRadiate(ccChar* user)
{
    return new ccGimBoxRad(boxRadInfo, user);
}

INCLUDE_ASM("asm/gcmn/nonmatchings/source/enesub", ctrl__11ccGimBoxRadFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/enesub", ctrl__16ccEnemyWeaponRadFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/enesub", __ct__13ccEnemyWeaponFP13ccEnemyWpInfoP10ccEntryObj);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/enesub", __dt__13ccEnemyWeaponFv);
void ccEnemyWeapon::init(int stype)
{
    int i;

    attr = stype;
    flashFlag = 0;
    flashType = 0;
    flashLife = 0;
    for (i = 0; i < cellNum; i++) {
        initCell(&cell[i]);
    }
    cellActive = 0;
    head = tail = 0;
}

INCLUDE_ASM("asm/gcmn/nonmatchings/source/enesub", setEdgeRate__13ccEnemyWeaponFv);
void ccEnemyWeapon::initCell(ccEnemyCell* c)
{
    c->life = 0;
    c->alpha = 1.0f;
    c->insert = 0;
    initCellColorHSV(c);
    c->pre = c->next = 0;
}

void ccEnemyWeapon::initCellColorHSV(ccEnemyCell* c)
{
    ccPrimVert* lv;
    unsigned int hsv;
    int i;

    hsv = attrHsvTable[attr] | 0x80000000;
    for (i = 0; i < edgeNum; i++) {
        lv = &c->vert[i];
        lv->calcFlag = 0;
        if (type & 1) {
            lv->color = attrRgbTable[attr];
        }
        else if (type & 2) {
            lv->color = ccFractionalHsv(hsv, edgeRate[i], 0.7f * edgeRate[i]);
        }
    }
}

ccEnemyCell* ccEnemyWeapon::getNewCell()
{
    ccEnemyCell* c;
    int i;

    for (i = 0; i < cellNum; i++) {
        c = &cell[i];
        if (!c->life) {
            break;
        }
        c = 0;
    }
    if (c) {
        cellActive++;
    }
    else if (tail) {
        c = tail;
        c->pre->next = 0;
        tail = c->pre;
    }
    initCell(c);
    return c;
}

INCLUDE_ASM("asm/gcmn/nonmatchings/source/enesub", interpolateCell__13ccEnemyWeaponFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/enesub", makePacketCell__13ccEnemyWeaponFP10ccPrimVerti);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/enesub", setCell__13ccEnemyWeaponFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/enesub", ctrlCell__13ccEnemyWeaponFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/enesub", dispCell__13ccEnemyWeaponFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/enesub", ctrlRadiate__13ccEnemyWeaponFv);
bool ccEnemyWeapon::checkWeapon(int ev, int idx)
{
    bool ret = false;

    if (ev == 6) {
        switch (idx) {
        case 0:
            if (type & 0x80) {
                ret = true;
            }
            break;
        case 1:
            if (type & 0x100) {
                ret = true;
            }
            break;
        case 2:
            if (type & 0x200) {
                ret = true;
            }
            break;
        case 3:
            if (type & 0x400) {
                ret = true;
            }
            break;
        case 4:
            if (type & 0x800) {
                ret = true;
            }
            break;
        case 5:
            if (type & 0x1000) {
                ret = true;
            }
            break;
        }
    }
    return ret;
}

ccEnemyWeaponCtrl::ccEnemyWeaponCtrl(int wn, ccEnemyWpInfo* wi, ccEntryObj* op)
{
    ccEnemyWeapon* lwp;
    ccEnemyWeapon* pre;
    int i;

    wpNum = 0;
    wpTop = 0;
    for (i = 0; i < wn; i++) {
        lwp = new ccEnemyWeapon(wi, op);
        if (lwp) {
            if (i == 0) {
                wpTop = lwp;
            }
            else {
                pre->next = lwp;
            }
            pre = lwp;
            wi++;
            wpNum++;
        }
    }
}

ccEnemyWeaponCtrl::~ccEnemyWeaponCtrl()
{
    ccEnemyWeapon* lwp;
    ccEnemyWeapon* lwpn;
    int i;

    for (i = 0, lwp = wpTop; i < wpNum; i++) {
        if (lwp) {
            lwpn = lwp->next;
            delete lwp;
            lwp = lwpn;
        }
    }
}

INCLUDE_ASM("asm/gcmn/nonmatchings/source/enesub", ctrl__17ccEnemyWeaponCtrlFP10ccEntryObj);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/enesub", note__17ccEnemyWeaponCtrlFP10ccEntryObjP9ccAnmNote);
