#line 2 "D:\\usr\\RpgUS\\prog\\source\\gmbox.cpp"
#include "libvu0.h"
#include "string.h"
#include "source/calc.h"
#include "source/effect.h"
#include "source/enesub.h"
#include "source/entctrl.h"
#include "source/gimmick.h"
#include "source/mother.h"
#include "source/player.h"
#include "source/skill.h"
#include "source/sndlib.h"
#include "source/spc.h"
#include "source/world_man.h"
#include "system/libcc3d.h"
#include "system/libccs.h"
#include "system/libccs2.h"

class ccGimBox : public ccGimmick {
public:
    /* 0x1E0 */ ccPrimRadiate* boxRadiate;

    ccGimBox(ccEntry* ent);
    void breakObject();
    void invokeTrap();
    unsigned char boxMain();
    unsigned char objectMain();
    unsigned char virusMain();
    unsigned char main();
}; /* size 0x1f0 */
#ifdef __MWERKS__
typedef char check_size_ccGimBox[sizeof(ccGimBox) == 0x1f0 ? 1 : -1];
#endif

#pragma align(8)
const ccChunkName tboxAnimTbl[4] = { "ANM_xgbbox00", "ANM_xgbbox01", "ANM_xgbbox02", "ANM_xgbbox03" };
#pragma align

static void ccDestGimBox(ccEntryObj* obj);

ccChar* ccEntryGimBox(ccEntry* ent)
{
    ccGimBox* gw;

    gw = new ccGimBox(ent);
    return gw;
}

static void ccDestGimBox(ccEntryObj* obj)
{
    ccGimBox* gw;

    gw = (ccGimBox*)obj;

    if (gw->boxRadiate) {
        delete gw->boxRadiate;
    }
}

ccGimBox::ccGimBox(ccEntry* ent)
{
    ccEntryParam* lep;
    sceVu0FVECTOR lposp;
    ccCharBaseParam* bParam;
    ccStream* lccsc;
    ccClump* lclump;
    ccAnm* lanm;
    ccChunkName cmpName;
    ccChunkName anmName;
    ccCondition* mycon;
    lep = ent->ep;
    ccEntryParamCopy(&entParam, lep);

    sceVu0CopyVector(pos, lep->pos);
    ccTransPosW2P(lposp, lep->pos);
    sceVu0CopyVector(posP, lposp);
    sceVu0CopyVector(dirc, lep->dirc);

    gimId = lep->id;

    SetBaseParam(ccGetGimmickParam(gimId));
    bParam = GetBaseParam();

    sceVu0CopyVector(bodyHit.pos, pos);
    bodyHit.radius = bParam->width;
    bodyHit.height = bParam->height / 2.0f;
    bodyHit.type = bParam->type;
    bodyHit.SetHitSW(1);

    actNum = 0;

    switch (gimId) {
    case 0:
    case 1:

        strcpy(cmpName, "CMP_xgbbox00");
        strcpy(anmName, "ANM_xgbbox00");
        break;
    case 2:
    case 3:

        strcpy(cmpName, "CMP_xgbcont0");
        strcpy(anmName, "ANM_xgbcont0");
        break;
    case 4:
    case 5:

        strcpy(cmpName, "CMP_xgbbutt0");
        strcpy(anmName, "ANM_xgbbutt0");
        break;
    case 6:

        strcpy(cmpName, "CMP_xgvirus0");
        strcpy(anmName, "ANM_xgvirus0");
        break;
    case 7:

        strcpy(cmpName, "CMP_xgbcont0");
        strcpy(anmName, "ANM_xgbcont0");
        break;
    case 8:
        strcpy(cmpName, "CMP_xgbbutt0");
        strcpy(anmName, "ANM_xgbbutt0");
        break;
    case 9:
        strcpy(cmpName, "CMP_xgbpot1");
        strcpy(anmName, "ANM_xgbpot1");
        break;
    case 10:
        strcpy(cmpName, "CMP_xgbpot0");
        strcpy(anmName, "ANM_xgbpot0");
        break;
    case 11:
        strcpy(cmpName, "CMP_xgbske1");
        strcpy(anmName, "ANM_xgbske1");
        break;
    case 12:
        strcpy(cmpName, "CMP_xgbske0");
        strcpy(anmName, "ANM_xgbske0");
        break;
    case 13:
        strcpy(cmpName, "CMP_xgbegg0");
        strcpy(anmName, "ANM_xgbegg0");
        break;
    case 14:
        strcpy(cmpName, "CMP_xgbegg1");
        strcpy(anmName, "ANM_xgbegg1");
        break;
    }

    ccsc = lccsc = ent->ccsc;

    clump = lclump = new ccClump((ccClumpChunk*)lccsc->GetChunkAdrsF(cmpName, 0));

    ccEntryChangeCLUT(ent, lclump);

    lanm = anm = new ccAnm;
    lanm->ApplyClump(lclump, lccsc);
    lanm->SetAnm((ccAnmChunk*)lccsc->GetChunkAdrsF(anmName, 0), 0);

    switch (gimId) {
    case 1:
    case 3:
    case 5:

        switch (entParam.param[2]) {
        default:
        case -1:

            switch (ccRand() & 3) {
            case 0:
            case 1:
                entParam.param[2] = 0;
                break;
            case 2:
                entParam.param[2] = 1;
                break;
            case 3:
                entParam.param[2] = 2;
                break;
            }
            break;
        case 0:
        case 1:
        case 2:
            break;
        }
        break;
    }

    switch (entParam.param[2]) {
    case 0:

        skillID = 1;

        mycon = &condition;
        mycon->dying = 100;

        break;
    case 1:

        skillID = 0x9C;
        break;
    case 2:

        skillID = 0xA2;
        break;
    }

    setTransparency = transparency = 0.0f;
    fadeFlag = 1;
    fadeCnt = 10;

    boxRadiate = entryBoxRadiate(this);

    destFunc = ccDestGimBox;
}

void ccGimBox::breakObject()
{
    ccCharBaseParam* bParam;
    sceVu0FVECTOR lpos;

    sceVu0CopyVector(lpos, pos);
    bParam = base;
    lpos[2] += bParam->height / 2.0f;

    switch (gimId) {
    case 2:
    case 4:
    case 7:
    case 8:
#ifdef VERSION_JP
        ccSeOn3D(0x55, pos);
#else
        ccSeOn3D(0x56, pos);
#endif

        effCrushBarrel(lpos, 0);
        break;

    case 9:
    case 10:
#ifdef VERSION_JP
        ccSeOn3D(0x56, pos);
#else
        ccSeOn3D(0x57, pos);
#endif

        effCrushPot(lpos, 0);
        break;

    case 11:
    case 12:
#ifdef VERSION_JP
        ccSeOn3D(0x57, pos);
#else
        ccSeOn3D(0x58, pos);
#endif

        effCrushCorpse(lpos, 0);
        break;

    case 13:
    case 14:
#ifdef VERSION_JP
        ccSeOn3D(0x58, pos);
#else
        ccSeOn3D(0x59, pos);
#endif

        effCrushEgg(lpos, 0);
        break;
    }
}

inline void TrapDamage(ccGimBox* g, ccChar* t)
{
#ifdef VERSION_JP
    int d = g->CalcBattleDamage(t, g->skillID, -1);
#else
    int d = g->CalcBattleDamage(t, g->skillID, 1.0f, -1);
#endif

    t->EntryAffect(g, 1, d, 0, 0);
}

void ccGimBox::invokeTrap()
{
    ccChar* ltg;
    int smokeCol;
    ccCharBaseParam* bParam;
    sceVu0FVECTOR lpos;

#ifndef VERSION_JP
    ccSpcMessageOpenTrapBox();
#endif

    ltg = GetAffectPerson();

    switch (entParam.param[2]) {
    case 0:
        TrapDamage(this, ltg);

        smokeCol = 0;
        break;

    case 1:
        ccItemSkillRequest(this, ltg, skillID, 0);

        smokeCol = 3;
        break;

    case 2:
        ccItemSkillRequest(this, ltg, skillID, 0);

        smokeCol = 4;
        break;
    }

    ccSeOn3D(0x27, pos);

    sceVu0CopyVector(lpos, pos);
    bParam = base;
    lpos[2] += bParam->height / 2.0f;

    switch (gimId) {
    case 1:
        effOpenTrapBox(lpos, 0, smokeCol);
        break;

    case 3:
    case 5:
        effOpenTrapBox(lpos, 1, smokeCol);
        break;
    }
}

unsigned char ccGimBox::boxMain()
{
    char* anmName;
    ccEntryParam ep;
    ccChar* ch;

    if (affectFlag) {
        affectFlag = 0;

        switch (affectType) {
        case 11:
            actNum = 2;
            actCnt = 0;
            break;

        case 12:
            switch (gimId) {
            case 0:
                break;

            case 1:
                ccEntryParamCopy(&ep, &entParam);

                sceVu0CopyVector(ep.pos, pos);
                sceVu0CopyVector(ep.dirc, dirc);
                ep.id = 0;

#ifdef VERSION_JP
                ep.param[2] = -1;
#else
                ep.param[2] = 3;
#endif

                ch = g_entCtrl->entryObject(&ep);

                SetTransparencyOf(ch, 1.0f);

                fadeFlag = 0;

                deleteCmnd(1);

                effRemoveTrap(pos, -1, -1);

#ifdef VERSION_JP
                ccSeOn(0x62);
#else
                ccSeOn(0x68);
#endif

                return 1;
            }
            break;
        case 0:
            break;
        }
    }

    ccTransPosW2P(posP, pos);
    ccTransPosP2W(pos, posP);

    switch (actNum) {
    case 0:
        switch (entParam.entRoot) {
#ifdef VERSION_JP
        case 0:
#endif
        case 1:
#ifndef VERSION_JP
        case 2:
        case 3:
#endif
            if (game->inBattle == 0) {
                if (actCnt++ > 900) {
                    actNum = 1;
                    actCnt = 0;
                }
            }
            break;
        case -1:
#ifdef VERSION_JP
        case 2:
#else
        case 0:
#endif
            break;
        }

        break;

    case 1:
        if (actCnt++ == 0) {
            deleteCmnd(1);

            fadeFlag = 2;
            fadeCnt = 30;
        }

        if (actCnt > 30) {
            return 1;
        }
        break;

    case 2:
        switch (actCnt++) {
        case 0:
            if (gimId == 1) {
                invokeTrap();
            }

            deleteCmnd(1);

            if (entParam.param[1] != -1) {
                g_entCtrl->deleteEventEntry(&entParam);
            }

            anmName = (char*)tboxAnimTbl[2];
            anm->SetAnm((ccAnmChunk*)ccsc->GetChunkAdrsF(anmName, 0), 0);
            anmFlag = 0;

#ifdef VERSION_JP
            ccSeOn3D(0x48, pos);
#else
            ccSeOn3D(0x49, pos);
#endif

            effOpenBox(pos);

            boxRadiate->radFlag = 1;
            break;
        }

        if (anmFlag && actCnt > 30) {
            actNum = 3;
            actCnt = 0;
        }
        break;

    case 3:
        if (actCnt++ == 0) {
            fadeFlag = 2;
            fadeCnt = 30;
        }

        if (actCnt > 30) {
            return 1;
        }
        break;
    }

    sceVu0CopyVector(bodyHit.pos, pos);

    return 0;
}

unsigned char ccGimBox::objectMain()
{
    ccEntryParam ep;
    ccChar* ch;

    if (affectFlag) {
        affectFlag = 0;

        switch (affectType) {
        case 11:
            actNum = 1;
            actCnt = 0;
            break;

        case 12:
            switch (gimId) {
            case 2:
            case 4:
                break;

            case 3:
            case 5:
                ccEntryParamCopy(&ep, &entParam);

                sceVu0CopyVector(ep.pos, pos);
                sceVu0CopyVector(ep.dirc, dirc);

#ifdef VERSION_JP
                ep.param[2] = -1;
#else
                ep.param[2] = 3;
#endif

                switch (gimId) {
                case 3:
                    ep.id = 2;
                    break;
                case 5:
                    ep.id = 4;
                    break;
                }

                ch = g_entCtrl->entryObject(&ep);

                SetTransparencyOf(ch, 1.0f);

                deleteCmnd(1);

                effRemoveTrap(pos, -1, -1);

#ifdef VERSION_JP
                ccSeOn(0x62);
#else
                ccSeOn(0x68);
#endif

                return 1;
            }
            break;
        case 0:
            break;
        }
    }

    ccTransPosW2P(posP, pos);
    ccTransPosP2W(pos, posP);

    switch (actNum) {
    case 0:
        break;

    case 1:
        if (actCnt++ == 0) {
            switch (gimId) {
            case 3:
            case 5:
                invokeTrap();
                break;
            default:
                breakObject();
                break;
            }

            deleteCmnd(1);

            if (entParam.param[1] != -1) {
                g_entCtrl->deleteEventEntry(&entParam);
            }

            fadeFlag = 2;
            fadeCnt = 5;
        }

        if (actCnt > 5) {
            actNum = 2;
            actCnt = 0;
        }

        break;

    case 2:
        if (actCnt == 0) {
            return 1;
        }
        break;
    }

    sceVu0CopyVector(bodyHit.pos, pos);

    return 0;
}

unsigned char ccGimBox::virusMain()
{
    sceVu0FVECTOR effPos;

    if (affectFlag) {
        affectFlag = 0;
        switch (affectType) {
        case 11:
            actNum = 1;
            actCnt = 0;
            break;
        case 0:
            break;
        }
    }

    ccTransPosW2P(posP, pos);
    ccTransPosP2W(pos, posP);

    switch (actNum) {
    case 0:
        break;

    case 1:
        if (actCnt++ == 0) {
            deleteCmnd(1);

            if (entParam.param[1] != -1) {
                g_entCtrl->deleteEventEntry(&entParam);
            }
        }
        if (actCnt > 28) {
            actNum = 2;
            actCnt = 0;
        }
        break;

    case 2:
        if (actCnt++ == 0) {
            fadeFlag = 2;
            fadeCnt = 30;

#ifdef VERSION_JP
            ccSeOn(0x4A);
#else
            ccSeOn(0x4B);
#endif

            sceVu0CopyVector(effPos, pos);
            effPos[2] += 100.0f;
            effVirusCrystal(effPos);
        }

        if (actCnt > 30) {
            return 1;
        }
        break;
    }

    sceVu0CopyVector(bodyHit.pos, pos);

    return 0;
}

unsigned char ccGimBox::main()
{
    unsigned char ret;
    int layer;
    float rate;
    float limit;
    limit = 7000.0f;
    if (freezeFlag) {
#ifdef VERSION_JP
        if (entParam.entRoot == 0 || entParam.entRoot == 1) {
            return 1;
        }
#else
        if (entParam.entRoot != -1 && entParam.entRoot != 0) {
            return 1;
        }
#endif

        return 0;
    }

    boxRadiate->main();

    switch (gimId) {
    case 0:
    case 1:
        ret = boxMain();

        layer = 5;
        break;

    case 2:
    case 3:
    case 4:
    case 5:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
        ret = objectMain();

        layer = 5;
        break;
    case 6:
        ret = virusMain();
        layer = 3;
        break;
    }

#ifdef VERSION_PAL
    anm->frameSpd = 307;
#endif

    anmFlag = anm->AnimateForward();

    if (dispSW) {
        dispSW = ccCheckCameraDeg(pos, 0x3000) != 0;
        if (dispSW) {
            rate = ccGetCameraTransparency(pos, 0.0f, 0.0f, 7000.0f, 600.0f);

            rate *= setTransparency;

            (ccDrawEnv::active)->SetShadowAlpha(rate);

            limit = base->height + 2.0f * base->height;
            ccDrawEnv::active->shadowLength = limit;

            anm->localtp = rate;

            worldman->SetActiveLayer(layer);
            anm->SetMatrix_PosRotZYX(pos, dirc);
            anm->Draw();
            worldman->SetActiveLayer(0);

            (ccDrawEnv::active)->ResetShadowAlpha(0x80);
        }
    }

    return ret;
}
