// D:\usr\RpgUS\prog\source\gmidol.cpp
// Idols: gimmicks that open (or remove a trap) when touched.
// Status: not linked yet. The constructor can't use its original assembly
// (it owns the "CMP_trall" literal, which the C file must then emit) and its C
// is 2 instructions off.

#include "include_asm.h"
#include "libvu0.h"
#include "source/effect.h"
#include "source/enesub.h"
#include "source/entctrl.h"
#include "source/gimmick.h"
#include "source/player.h"
#include "source/sndlib.h"
#include "system/libcc3d.h"
#include "system/libcc3d_clump.h"
#include "system/libccs.h"
#include "system/libccs2.h"

class ccGimIdol : public ccGimmick {  // size 0x1f0
public:
    /* 0x1E0 */ int effsw;
    /* 0x1E4 */ int idolId;
    /* 0x1E8 */ ccPrimRadiate* boxRadiate;

    ccGimIdol(ccEntry* ent);
    unsigned char main();
    // Inline: main computes the name before loading ccsc, as an inline call's
    // bound argument is. The name is ours.
    void SetEffSw(int sw) { effsw = sw; }
    void ChangeAnm(const char* name) { anm->SetAnm((ccAnmChunk*)ccsc->GetChunkAdrsF(name, 0), 0); }
};
typedef char check_size_ccGimIdol[sizeof(ccGimIdol) == 0x1f0 ? 1 : -1];

static const char idolAnimTbl[7][3][30] = {
    { "ANM_xgsanut0", "ANM_xgsadwn0", "ANM_xgsanut1" },
    { "ANM_xgsfnut0", "ANM_xgsfdwn0", "ANM_xgsfnut1" },
    { "ANM_xgswnut0", "ANM_xgswdwn0", "ANM_xgswnut1" },
    { "ANM_xgslnut0", "ANM_xgsldwn0", "ANM_xgslnut1" },
    { "ANM_xgsenut0", "ANM_xgsedwn0", "ANM_xgsenut1" },
    { "ANM_xgsdnut0", "ANM_xgsddwn0", "ANM_xgsdnut1" },
    { "ANM_xgstnut0", "ANM_xgstdwn0", "ANM_xgstnut1" },
};

static void ccDestGimIdol(ccEntryObj* obj);

ccChar* ccEntryGimIdol(ccEntry* ent)
{
    ccGimIdol* gw;

    gw = new ccGimIdol(ent);
    return gw;
}

static void ccDestGimIdol(ccEntryObj* obj)
{
    ccGimIdol* gw;

    gw = (ccGimIdol*)obj;
    if (gw->boxRadiate) {
        delete gw->boxRadiate;
    }
}

#ifdef NON_MATCHING
/* NONMATCHING: 2 instructions differ: the game loads `this` before the
   constant in `effsw = 1`. */
ccGimIdol::ccGimIdol(ccEntry* ent)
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
    idolId = gimId - 0x26;
    bParam = (ccCharBaseParam*)ccGetGimmickParam(gimId);
    SetBaseParam((ccGimmickParam*)bParam);
    effsw = 1;
    switch (entParam.param[2]) {
    case -1:
        actNum = 0;
        break;
    case 0:
        actNum = 2;
        effsw = 0;
        deleteCmnd(1);
        break;
    }
    lccsc = ent->ccsc;
    ccsc = lccsc;
    lclump = new ccClump((ccClumpChunk*)lccsc->GetChunkAdrsF("CMP_trall", 0));
    clump = lclump;
    lanm = anm = new ccAnm;
    lanm->ApplyClump(lclump, lccsc);
    lanm->SetAnm((ccAnmChunk*)lccsc->GetChunkAdrsF(idolAnimTbl[idolId][actNum], 0), 0);
    boxRadiate = entryBoxRadiate(this);
    destFunc = ccDestGimIdol;
}
#else
INCLUDE_ASM("asm/nonmatchings/source/gmidol/__ct__9ccGimIdolFP7ccEntry.s")
#endif

// The statue-of-god effect above the idol. Inline: the game's main has no
// locals. The name is ours.
inline void IdolEffect(ccGimIdol* g)
{
    float v[4];
    float p[4];
    float m[4][4];

    sceVu0CopyVector(v, g->pos);
    p[0] = 0.0f;
    p[1] = 800.0f;
    p[2] = -530.0f;
    p[3] = 1.0f;
    sceVu0UnitMatrix(m);
    sceVu0RotMatrix(m, m, g->dirc);
    sceVu0ApplyMatrix(p, m, p);
    sceVu0AddVector(p, v, p);
    effStatueOfGod(p, &g->effsw);
}

// A dust ring at the idol's foot. Inline, like IdolEffect; the name is ours.
inline void IdolDust(ccGimIdol* g, float scale, float radius)
{
    float p[4];

    __asm__ volatile("sqc2 $vf0, 0x0(%0)" : : "r"(p));
    p[1] = 800.0f;
    p[2] = -530.0f;
    ccEnemyEffDustRing(g, p, scale, radius, 8, 0x1E, 0x84);
}

#ifdef NON_MATCHING
/* NONMATCHING: 4 instructions differ: the dust ring's two float arguments
   (4.0f, 100.0f) are materialized in the other order. Per the compiler decomp
   (answers.md round 2, 1c) that order depends on leftover parser state from
   earlier inline bodies. */
unsigned char ccGimIdol::main()
{
    if (freezeFlag) {
        return 0;
    }
    boxRadiate->main();
    if (initFlag) {
        if (effsw == 1) {
            IdolEffect(this);
        }
        initFlag = 0;
    }
    ccTransPosW2P(posP, pos);
    ccTransPosP2W(pos, posP);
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
            if (idolId == 6) {
                ccSeOn3D(0xA4, pos);
                effRemoveTrap(pos, -1, -1);
            } else {
                ccSeOn3D(0x49, pos);
                effOpenBox(pos);
                boxRadiate->radFlag = 1;
            }
            deleteCmnd(1);
            g_entCtrl->deleteEventEntry(&entParam);
            entParam.param[2] = 0;
            ChangeAnm(idolAnimTbl[idolId][1]);
            anmFlag = 0;
            break;
        default:
            if (actCnt == 100) {
                ccSeOn3D(0x38, pos);
                effsw = 0;
            }
            if (actCnt > 100 && !(actCnt & 1)) {
                IdolDust(this, 4.0f, 100.0f);
            }
            if (anmFlag) {
                actNum = 2;
                actCnt = 0;
            }
            break;
        }
        break;
    case 2:
        switch (actCnt++) {
        case 0:
            ChangeAnm(idolAnimTbl[idolId][2]);
            break;
        }
        break;
    }
    anmFlag = anm->AnimateForward();
    anm->SetMatrix_PosRotZYX(pos, dirc);
    Draw();
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/source/gmidol/main__9ccGimIdolFv.s")
#endif
