// D:\usr\RpgUS\prog\source\gmsymbol.cpp
// Symbols: gimmicks that grant a random skill when touched. The symbol itself
// (gimmick 0x11) burns with flames; the object form (0x12) gives off smoke.
// Both light their surroundings.

#include "libvu0.h"
#include "source/calc.h"
#include "source/effect.h"
#include "source/entctrl.h"
#include "source/gimmick.h"
#include "source/particle.h"
#include "source/player.h"
#include "source/skill.h"
#include "source/sndlib.h"
#include "source/world_man.h"
#include "system/libcc3d.h"
#include "system/libcc3d_clump.h"
#include "system/libcc3d_eff.h"
#include "system/libccs.h"
#include "system/libccs2.h"
#include "system/system.h"

class ccEffChunk;

// Inline: the game loads the light once for both stores. The name is ours.
inline void SetFarDown(ccOmniLight* l, float e, float e2)
{
    l->farDownEnd = e;
    l->farDownEnd2 = e2;
}

// Inline: the game loads the light before cc3d, as an inline call's bound
// argument is. The names are ours.
inline void AddLight(ccLight* l)
{
    cc3d->lightGrp.AddGrp(l);
}
inline void DelLight(ccLight* l)
{
    cc3d->lightGrp.DelGrp(l);
}

// One flame around the symbol.
class ccSymFire {  // size 0x20
public:
    /* 0x00 */ int status;
    /* 0x04 */ int actNum;
    /* 0x08 */ int actCnt;
    /* 0x0C */ float speed;
    /* 0x10 */ float radCnt;
    /* 0x14 */ int anmFlag;
    /* 0x18 */ int effAnmPat;
    /* 0x1C */ ccEff* eff;

    void fade(int act, int var);
    void main(int sw);
};
typedef char check_size_ccSymFire[sizeof(ccSymFire) == 0x20 ? 1 : -1];

class ccGimSymbol : public ccGimmick {  // size 0x710
public:
    /* 0x1E0 */ unsigned char fireFlag : 1;
    /* 0x1E4 */ ccSymFire symFire[40];
    /* 0x6F0 */ sceVu0FVECTOR effPos;
    /* 0x700 */ unsigned char lgtFlag : 1;
    /* 0x704 */ ccOmniLight* lgt;

    ccGimSymbol(ccEntry* ent);
    void initFire();
    void deleteFire();
    void setFire(int ftype, int fnum);
    void advanceFire();
    void invokeEff();
    void symDelLight();
    unsigned char main();
    unsigned char symMain();
    unsigned char objMain();

    // Inline: the game's callers have no locals for these loops. The names
    // are ours.
    void stopFire()
    {
        for (int i = 0; i < 40; i++) {
            ccSymFire* fr = &symFire[i];

            fr->status = 0;
        }
    }
    void mainFire(int sw)
    {
        for (int i = 0; i < 40; i++) {
            ccSymFire* fr = &symFire[i];

            if (fr->status) {
                fr->main(sw);
            }
        }
    }
    // Moves the light to the flames and adds it. The name is ours.
    void symAddLight()
    {
        ccOmniLight* l;

        lgt->intensity = 1.0f + ccRandF(0.2f);
        ccTransPosFW2LW(effPos, effPos);
        l = lgt;
        sceVu0UnitMatrix(l->matrix);
        sceVu0TransMatrix(l->matrix, l->matrix, effPos);
        l->matCalcSW = 1;
        AddLight(lgt);
        lgtFlag = 1;
    }
};
typedef char check_size_ccGimSymbol[sizeof(ccGimSymbol) == 0x710 ? 1 : -1];

// The skills a symbol can grant.
static const int symbolSkillTbl[16] = {
    0x128, 0x128, 0x129, 0x12A, 0x12B, 0x12C, 0x12D, 0x12E,
    0x12F, 0xBB, 0xBC, 0xBD, 0xBE, 0xBF, 0xC0, 0x128,
};

static void ccDestGimSymbol(ccEntryObj* obj);

// Inline: the game loads the target before the skill, as inline arguments are
// bound right to left. The name and argument order are ours.
inline void ItemSkill(ccChar* cp, int id, ccChar* tp)
{
    ccItemSkillRequest(cp, tp, id, 0);
}

void ccSymFire::fade(int act, int var)
{
    unsigned int lcol;
    int r;
    int g;
    int b;
    int a;

    lcol = eff->color;
    r = lcol & 0xFF;
    g = (lcol >> 8) & 0xFF;
    b = (lcol >> 16) & 0xFF;
    a = (lcol >> 24) & 0xFF;
    switch (act) {
    case 0:
        r += var;
        if (r > 0xFF) {
            r = 0xFF;
        }
        g += var;
        if (g > 0xFF) {
            g = 0xFF;
        }
        b += var;
        if (b > 0xFF) {
            b = 0xFF;
        }
        a += var;
        if (a > 0xFF) {
            a = 0xFF;
        }
        break;
    case 1:
        r -= var;
        if (r < 0) {
            r = 0xFF;
        }
        g -= var;
        if (g < 0) {
            g = 0xFF;
        }
        b -= var;
        if (b < 0) {
            b = 0xFF;
        }
        a -= var;
        if (a < 0) {
            a = 0xFF;
        }
        break;
    }
    lcol = (a << 24) | (b << 16) | (g << 8) | r;
    eff->color = lcol;
}

void ccSymFire::main(int sw)
{
    ccTransPosFW2LW(eff->pos, eff->pos);
    switch (status) {
    case 0:
        break;
    case 1:
        switch (actNum) {
        case 0:
            if (actCnt == 0) {
                eff->scaleX = eff->scaleY = 1.2f;
                actCnt++;
            }
            eff->pos[2] += 0.8f;
            if (anmFlag) {
                anmFlag = 0;
                actNum = 1;
                actCnt = 0;
                effAnmPat = 0;
            }
            fade(actNum, 3);
            break;
        case 1:
            eff->pos[2] += 1.6f;
            fade(actNum, 3);
            break;
        }
        break;
    case 2:
        break;
    case 3:
        break;
    }
    if (anmFlag == 1) {
        status = 0;
    }
    if (status) {
        if (sw) {
            eff->Draw(effAnmPat);
        }
        effAnmPat++;
        if (effAnmPat == eff->patNum) {
            anmFlag = 1;
        }
    }
}

ccChar* ccEntryGimSymbol(ccEntry* ent)
{
    ccGimSymbol* gw;

    gw = new ccGimSymbol(ent);
    return gw;
}

static void ccDestGimSymbol(ccEntryObj* obj)
{
    ccGimSymbol* gw;

    gw = (ccGimSymbol*)obj;
    if (gw->fireFlag) {
        gw->deleteFire();
    }
    gw->symDelLight();
    if (gw->lgt) {
        delete gw->lgt;
    }
}

ccGimSymbol::ccGimSymbol(ccEntry* ent)
{
    ccEntryParam* lep;
    float lposp[4];
    ccCharBaseParam* bParam;
    ccStream* lccsc;
    ccClump* lclump;
    ccAnm* lanm;

    lep = ent->ep;
    ccEntryParamCopy(&entParam, lep);
    sceVu0CopyVector(pos, lep->pos);
    ccTransPosW2P(lposp, lep->pos);
    sceVu0CopyVector(posP, lposp);
    sceVu0CopyVector(dirc, lep->dirc);
    gimId = lep->id;
    SetBaseParam(ccGetGimmickParam(gimId));
    bParam = base;
    actNum = 0;
    skillID = symbolSkillTbl[ccRand() & 0xF];
    fireFlag = 0;
    lgtFlag = 0;
    lgt = new ccOmniLight;
    lgt->farDownStart = 0.0f;
    SetFarDown(lgt, 1000.0f, 1000000.0f);
    ccSetColor(lgt->color, 0x7FFF, 1.0f);
    destFunc = ccDestGimSymbol;
    if (gimId != 0x11) {
        sceVu0CopyVector(lposp, pos);
        lposp[2] += 60.0f;
        sceVu0CopyVector(effPos, lposp);
        return;
    }
    sceVu0CopyVector(lposp, pos);
    lposp[2] += 160.0f;
    sceVu0CopyVector(effPos, lposp);
    sceVu0CopyVector(bodyHit.pos, pos);
    bodyHit.radius = bParam->width;
    bodyHit.height = bParam->height / 2.0f;
    bodyHit.type = bParam->type;
    bodyHit.SetHitSW(1);
    lccsc = ent->ccsc;
    ccsc = lccsc;
    lclump = new ccClump((ccClumpChunk*)lccsc->GetChunkAdrsF("CMP_xgsymbo0", 0));
    clump = lclump;
    lanm = anm = new ccAnm;
    lanm->ApplyClump(lclump, lccsc);
    lanm->SetAnm((ccAnmChunk*)lccsc->GetChunkAdrsF("ANM_xgsymbol", 0), 0);
    initFire();
    advanceFire();
}

void ccGimSymbol::initFire()
{
    ccSymFire* fr;
    int i;

    for (i = 0; i < 40; i++) {
        fr = &symFire[i];
        fr->status = 0;
        fr->eff = new ccEff((ccEffChunk*)ccsc->GetChunkAdrsF("EFF_x008", 0), 0);
    }
    fireFlag = 1;
}

void ccGimSymbol::deleteFire()
{
    ccSymFire* fr;
    int i;

    for (i = 0; i < 40; i++) {
        fr = &symFire[i];
        fr->status = 0;
        delete fr->eff;
    }
    fireFlag = 0;
}

void ccGimSymbol::setFire(int ftype, int fnum)
{
    ccSymFire* fr;
    int i;
    int j;
    float lmat[4][4];
    float lvec[4];
    float lpos[4];

    for (j = 0; j < fnum; j++) {
        for (i = 0; i < 40; i++) {
            fr = &symFire[i];
            if (fr->status == 0) {
                fr->actNum = 0;
                fr->actCnt = 0;
                fr->speed = 0.0f;
                fr->radCnt = 0.0f;
                fr->anmFlag = 0;
                fr->effAnmPat = 0;
                __asm__ volatile("sqc2 $vf0, 0x0(%0)" : : "r"(fr->eff->pos));
                fr->eff->color = 0;
                fr->status = ftype;
                sceVu0CopyVector(lpos, effPos);
                sceVu0UnitMatrix(lmat);
                sceVu0RotMatrixZ(lmat, lmat, DEG2RAD((unsigned short)ccRand()));
                __asm__ volatile("sqc2 $vf0, 0x0(%0)" : : "r"(lvec));
                lvec[0] += ccRandF(10.0f);
                sceVu0ApplyMatrix(lvec, lmat, lvec);
                sceVu0AddVector(lpos, lpos, lvec);
                lpos[2] += ccRandF(10.0f);
                sceVu0CopyVector(fr->eff->pos, lpos);
                break;
            }
        }
    }
}

void ccGimSymbol::advanceFire()
{
    int i;

    for (i = 0; i < 20; i++) {
        setFire(1, 1);
        mainFire(0);
    }
}

void ccGimSymbol::invokeEff()
{
    float expPos[4];
    float expSpd[4];
    float lmat[4][4];

    sceVu0UnitMatrix(lmat);
    sceVu0RotMatrixX(lmat, lmat, DEG2RAD((unsigned short)ccRand()));
    sceVu0RotMatrixY(lmat, lmat, DEG2RAD((unsigned short)ccRand()));
    sceVu0RotMatrixZ(lmat, lmat, DEG2RAD((unsigned short)ccRand()));
    __asm__ volatile("sqc2 $vf0, 0x0(%0)" : : "r"(expSpd));
    expSpd[0] = 10.0f;
    sceVu0ApplyMatrix(expSpd, lmat, expSpd);
    sceVu0CopyVector(expPos, effPos);
    expPos[0] += expSpd[0];
    expPos[1] += expSpd[1];
    expPos[2] += expSpd[2];
    __asm__ volatile("sqc2 $vf0, 0x0(%0)" : : "r"(expSpd));
    expSpd[0] = 1.0f;
    sceVu0ApplyMatrix(expSpd, lmat, expSpd);
    expSpd[2] += 2.0f;
    ccParticleExplode(expPos, expSpd, 1.5f, 1);
}

void ccGimSymbol::symDelLight()
{
    if (lgtFlag) {
        DelLight(lgt);
        lgtFlag = 0;
    }
}

unsigned char ccGimSymbol::main()
{
    unsigned char ret;

    if (freezeFlag) {
        return 0;
    }
    ccTransPosW2P(posP, pos);
    ccTransPosP2W(pos, posP);
    switch (gimId) {
    case 0x11:
        ret = symMain();
        break;
    case 0x12:
        ret = objMain();
        break;
    }
    return ret;
}

unsigned char ccGimSymbol::symMain()
{
    if (initFlag) {
        if (actNum) {
            stopFire();
            actNum = 2;
            actCnt = 0;
        }
        initFlag = 0;
    }
    if (actNum != 2) {
        symAddLight();
    }
    switch (actNum) {
    case 0:
        if (actCnt & 1) {
            setFire(1, 1);
        }
        actCnt++;
        if (affectFlag) {
            affectFlag = 0;
            switch (affectType) {
            case 0xB:
                actNum = 1;
                actCnt = 0;
                break;
            }
        }
        break;
    case 1:
        switch (actCnt++) {
        case 0:
            deleteCmnd(1);
            entParam.param[2] = 0;
            ccSeOn3D(0x23, pos);
            effUseSymbol(effPos);
            ItemSkill(this, skillID, affectPerson);
            break;
        case 30:
            actNum = 2;
            actCnt = 0;
            symDelLight();
            break;
        }
        setFire(1, 1);
        invokeEff();
        break;
    case 2:
        break;
    }
    if (dispSW) {
        dispSW = ccCheckCameraDeg(pos, 0x3000) != 0;
        if (dispSW) {
            anmFlag = anm->AnimateForward();
            anm->SetMatrix_PosRotZYX(pos, dirc);
            Draw();
            worldman->SetActiveLayer(3);
            mainFire(1);
            worldman->SetActiveLayer(0);
        }
    }
    return 0;
}

unsigned char ccGimSymbol::objMain()
{
    float expPos[4];
    float expSpd[4];
    float lmat[4][4];

    symAddLight();
    switch (actNum) {
    case 0:
        actCnt++;
        if (affectFlag) {
            affectFlag = 0;
            switch (affectType) {
            case 0xB:
                actNum = 1;
                actCnt = 0;
                break;
            }
        }
        break;
    case 1:
        switch (actCnt++) {
        case 0:
            deleteCmnd(1);
            ccSeOn3D(0x23, pos);
            effUseSymbol(effPos);
            ItemSkill(this, skillID, affectPerson);
            break;
        case 30:
            actNum = 2;
            actCnt = 0;
            symDelLight();
            break;
        }
        break;
    case 2:
        return 1;
    }
    if (!(actCnt & 1)) {
        sceVu0UnitMatrix(lmat);
        sceVu0RotMatrixX(lmat, lmat, DEG2RAD((unsigned short)ccRand()));
        sceVu0RotMatrixY(lmat, lmat, DEG2RAD((unsigned short)ccRand()));
        sceVu0RotMatrixZ(lmat, lmat, DEG2RAD((unsigned short)ccRand()));
        __asm__ volatile("sqc2 $vf0, 0x0(%0)" : : "r"(expSpd));
        expSpd[0] = 10.0f;
        sceVu0ApplyMatrix(expSpd, lmat, expSpd);
        sceVu0CopyVector(expPos, effPos);
        expPos[0] += expSpd[0];
        expPos[1] += expSpd[1];
        expPos[2] += expSpd[2];
        __asm__ volatile("sqc2 $vf0, 0x0(%0)" : : "r"(expSpd));
        expSpd[0] = 1.0f;
        sceVu0ApplyMatrix(expSpd, lmat, expSpd);
        expSpd[2] += 2.5f;
        effSmoke(expPos, expSpd, 1.0f, 8, 0xCC, 0x200, 0x20);
    }
    return 0;
}
