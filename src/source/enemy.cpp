#line 2 "D:\\usr\\RpgUS\\prog\\source\\enemy.cpp"
#include "source/calc.h"
#include "source/ccSaveData.h"
#include "source/camera.h"
#include "source/effect.h"
#include "source/enemy.h"
#include "source/enetable.h"
#include "source/entctrl.h"
#include "source/event.h"
#include "source/gamectrl.h"
#include "source/hit.h"
#include "source/mother.h"
#include "source/player.h"
#include "source/skillparam.h"
#include "source/spcchar.h"
#include "source/world_man.h"
#include "math.h"
#include "string.h"
#include "system/libccs2.h"
#include "system/libhit.h"
#include "system/libcc3d.h"
#include "system/libccs.h"
#include "system/system.h"
#include "source/common.h"
#include "source/effect2.h"
#include "source/skill.h"
#include "source/sndlib.h"

static ccEnemy* ccEnemyNoteChar;

void ccEnemyInfluence(ccChar* p)
{
    ccEnemy* ew = (ccEnemy*)p;
    ew->affectFlag = 1;

#ifndef VERSION_JP
    if (ew->affectEnemy()) {
        ew->drainFlag = 1;
    }
#endif
}

#ifdef VERSION_JP
static inline void SetNoteProcess(ccAnm* a, void (*func)(ccAnmNote*))
{
    a->funcNoteProcess = func;
}
#endif

void ccEnemyCheckNote(ccAnmNote* note)
{
    ccEnemy* ene;
    int ctg;
    sceVu0FVECTOR lpos;

    ene = ccEnemyNoteChar;

    ctg = ccEntryRaceTbl[ene->race].seCategory;

    switch (note->event) {
    case 0x8001:
    case 0x8004:
    case 3:
        break;

    case 0x8002:
        sceVu0CopyVector(lpos, ene->pos);
        if (checkCameraShakeRange(lpos)) {
            switch (note->param) {
            case 0:
                cameraShake(0, 2, 20, 2);
                break;
            case 1:
                cameraShake(1, 2, 20, 2);
                break;
            case 2:
                cameraShake(2, 2, 20, 2);
                break;
            }
        }

        break;

    case 0x8003:
        ene->startSkill();
        break;

    case 0x8005:
        ene->affectSkill();
        break;

    case 1:
        ccSeSetParamEnemy(note->param, ene, ctg);
        break;
    case 2:
        ccSeSetParamEnemy(note->param, ene, ctg);
        break;
    }

    ene->note(note);
}

ccEnemy::ccEnemy()
{
#ifdef VERSION_JP
    pauseSW = targetFlag = actionFlag = moveFlag = madFlag = 0;
#else
    targetFlag = actionFlag = drainFlag = moveFlag = madFlag = virusFlag = 0;
#endif

    optFlag0 = optFlag1 = 0;

    targetPtr = 0;
#ifndef VERSION_JP
    targetDirc = targetDist = crisisRate = 0.0f;
#endif

    setTransparency = transparency = 0.0f;
    fadeFlag = 1;
    fadeCnt = 30;

    hitSpd = 1.0f;
    maxSpd = speed = radCnt = 0.0f;

    hitCnt = 0;

    atkNum = 0;
    atkCnt = 0;
#ifdef VERSION_JP
    cnt = 0;
#else
    atkDellay = 0;
    drainCnt = 0;
    damageCnt = 0;
#endif

    yoffs = zoffs = 0.0f;

    frameNum = 0;
    anmFlag = 0;

#ifndef VERSION_JP
    lifeRate = 1.0f;
#endif

    skillId = 0;
    skillParam = 0;
    skillTarget = 0;

    clearSkillList();
}

// Returns 1 when the enemy should be deleted
unsigned char ccEnemy::main()
{
    mycon = &condition;

#ifndef VERSION_JP
    if (drainCnt) {
        drainCnt--;
        if (drainCnt) {
            mycon->hold = 1;
        }
        else {
            mycon->dead = 0;
        }
    }
#endif

    if (mycon->dead == 3) {
        g_entCtrl->entryEnemyObject(this);

        return 1;
    }

#ifdef VERSION_JP
    if (freezeFlag) {
        clearConditionEnemy();

        if (cmndFlag == 1) {
            return 1;
        }

        if (mycon->dead == 2 || mycon->dead == 3) {
            return 1;
        }

        clearTarget();
        setAct(0);

        speed = 0.0f;

        return 0;
    }

    CalcReal(0);

    maxSpd = mycon->speedValue * (tParam->maxSpd * hitSpd);

    if (atkDellay > 0) {
        atkDellay--;
    }

    if (eventMng->puppetShow) {
        if (atkDellay > 0) {
            atkDellay--;
        }
    }
#else
    if (freeze()) {
        clearConditionEnemy();

        if (cmndFlag == 1) {
            return 1;
        }

        if (mycon->dead == 2 || mycon->dead == 3) {
            return 1;
        }

        clearTarget();
        setAct(0);

        speed = 0.0f;

        anmNum = 6;
        anmNumOld = 0;

        return 0;
    }

    routineEnemy();
#endif

    checkEnemy();

#ifdef VERSION_JP
    if (affectFlag && affectEnemy()) {
        saveData->AddEnemyKill(eneId);

        saveData->SetEnemyKillArea(eneId, game->GetServer(), worldman->A, worldman->B, worldman->C);

        clearConditionEnemy();

        deleteCmnd(1);

        entryDrainEnemy();

        return 1;
    }
#else
    if (drainFlag) {
        saveData->AddEnemyKill(eneId);

#ifdef VERSION_US
        saveData->SetEnemyKillArea(eneId, game->server, worldman->A, worldman->B, worldman->C);
#else
        saveData->SetEnemyKillArea(eneId, game->GetServer(), worldman->A, worldman->B, worldman->C);
#endif

        clearConditionEnemy();

        deleteCmnd(1);

        entryDrainEnemy();

        return 1;
    }
#endif

    think();

    interruptThink();

#ifdef VERSION_JP
    condition.hold = 0;

    action();
#else
    action();

    condition.hold = 0;
#endif

    moveEnemy();

    animEnemy();

    if (dispSW) {
        dispEnemy();
    }

    exclusive();

    return 0;
}

#ifdef VERSION_US
typedef void (*ccNoteFunc)(ccAnmNote*);

inline ccNoteFunc& NoteFunc(ccAnm* a)
{
    return a->funcNoteProcess;
}
#endif

void ccEnemy::initEnemyCCS(ccEntry* ent)
{
    int bid;
    ccChunkName anmName;
#ifndef VERSION_JP
    ccEnemyParamData* dt;
#endif

    anmTbl = ent->anm;

#ifdef VERSION_US
    clump = new ccClump((ccClumpChunk*)ccsc->GetChunkAdrsF("CMP_trall", 0));
#else
    clump = new ccClump((ccClumpChunk*)GetChunk(ccsc, "CMP_trall"));
#endif

    ccEntryChangeCLUT(ent, clump);

    anm = new ccAnm;

    anm->ApplyClump(clump, ccsc);

    anm->SetAnm((ccAnmChunk*)GetChunk(ccsc, ent->anm[6]), 0);

#ifdef VERSION_JP
    SetNoteProcess(anm, ccEnemyCheckNote);
#elif defined(VERSION_US)
    NoteFunc(anm) = ccEnemyCheckNote;
#else
    anm->funcNoteProcess = ccEnemyCheckNote;
#endif

    bid = ccCheckMiddleBoss(eneId);
    if (bid >= 0) {
        ccsc2 = ent->ccsc2;

#ifdef VERSION_US
        clump2 = new ccClump((ccClumpChunk*)ccsc2->GetChunkAdrsF("CMP_trall", 0));
#else
        clump2 = new ccClump((ccClumpChunk*)GetChunk(ccsc2, "CMP_trall"));
#endif

        anm2 = new ccAnm;
        anm2->ApplyClump(clump2, ccsc2);

        ccGetNameBossAnm(anmTbl[6], anmName);
        anm2->SetAnm((ccAnmChunk*)ccsc2->GetChunkAdrsF(anmName, 0), 0);

        anm2->SetShadowSw(0);

        ccs2Flag = 1;

        fadeFlag = 0;
        setTransparency = transparency = 1.0f;

#ifndef VERSION_JP
        dt = ccGetEnemyParam(eneId);

        if (dt->maxPP != -1) {
            virusFlag = 1;
        }
#endif
    }
    else {
        ccsc2 = 0;
        clump2 = 0;
        anm2 = 0;

        ccs2Flag = 0;
    }
}

void ccEnemy::initEnemy(ccEntry* ent)
{
    ccEntryParam* lep;
    sceVu0FVECTOR lpos;
    sceVu0FVECTOR lposP;

    lep = ent->ep;

    ccEntryParamCopy(&entParam, lep);

    eneId = lep->id;

    ccGetEnemyRace(eneId, &race, &raceId);
#ifdef VERSION_JP
    part = lep->param[3];
#else
    enePart = lep->param[3];
#endif
    ccsc = ent->ccsc;

    sceVu0CopyVector(lpos, lep->pos);

    sceVu0CopyVector(pos, lpos);

    ccTransPosW2P(lposP, lpos);
    sceVu0CopyVector(posP, lposP);

    sceVu0CopyVector(bpos, lpos);

    sceVu0CopyVector(dirc, lep->dirc);

    sceVu0CopyVector(mdirc, lep->dirc);

    clearTarget();

    SetBaseParam(ccGetEnemyParam(eneId), &eParam);

    bParam = base;

    tParam = &enemyTbl[eneId].think;

    sParam = &enemyTbl[eneId].skill;

    atkDellay = (ccRand() & 0x3F) + 32;

    initEnemyCCS(ent);

    sceVu0CopyVector(bodyHit.pos, pos);
    bodyHit.radius = bParam->width;
    bodyHit.height = bParam->height / 2.0f;
    bodyHit.type = bParam->type;
    bodyHit.mask2 = 0x40000002;
    bodyHit.SetHitSW(1);

    affectFunc = ccEnemyInfluence;

#ifdef VERSION_JP
    makeSkillList();
#else
    initSkillList();
#endif

    eneSmoke = ccCheckDustColor(this);

#ifndef VERSION_JP
    eneRand = ccRand();
#endif
}

void ccEnemy::setAct(int act)
{
#ifdef VERSION_JP
    if (act == 6) {
        if (selectAttack()) {
            actNum = 6;
        }
        else {
            actNum = 0;
        }
    }
    else {
        actNum = act;
    }

    actCnt = 0;
#else
    short actNumOld;

    actNumOld = actNum;

    switch (act) {
    case 6:

        if (selectAttack()) {
            actNum = 6;
        }

        else if (targetDist > tParam->atkRangeB) {
            actNum = 3;
        }
        else {
            actNum = 0;
        }

        break;
    case 1:

        if (eventMng->puppetShow) {
            if (!atkDellay && selectAttack()) {
                actNum = 6;
            }
            else {
                actNum = 0;
            }
        }

        else if (raceId > 0 && !atkDellay && selectAttack()) {
            actNum = 6;
        }
        else {
            actNum = 1;
        }

        break;
    default:

        actNum = act;
        break;
    }

    if (actNum != actNumOld) {
        actCnt = 0;
    }
#endif
}

void ccEnemy::clearConditionEnemy()
{
    ClearCondition(&eParam);
    ClearConditionEffect();
}

#ifndef VERSION_JP
#pragma dont_inline on
void ccEnemy::checkCrisisRate()
{
    if (0.0f != tParam->atkRangeA) {
        if (eventMng->puppetShow) {
            crisisRate = 0.0f;
        }
        else {
            crisisRate = targetDist / tParam->atkRangeA;
            if (crisisRate > 1.0f) {
                crisisRate = 1.0f;
            }
            if (crisisRate < 0.0f) {
                crisisRate = 0.0f;
            }
            crisisRate = 1.0f - crisisRate;

            if (crisisRate < 0.1f) {
                crisisRate = 0.1f;
            }
            if (crisisRate > 1.0f) {
                crisisRate = 0.99f;
            }
        }
    }
}
#pragma dont_inline reset
#endif

inline unsigned char ccEnemy::checkSkillTarget(ccChar* t)
{
    if (ccCheckTarget(t) == 0) {
        return 0;
    }

    if (skillId != 180 && t->condition.dead) {
        return 0;
    }

    return 1;
}

// Updates base and target direction and distance
#if defined(VERSION_KR) || defined(VERSION_PAL)
// FAKEMATCH: preserve lbp load order in MWCC 3.0b38
#pragma opt_propagation off
#endif
void ccEnemy::checkEnemy()
{
    sceVu0FVECTOR mp;
    sceVu0FVECTOR tp;
    ccChar* ltg;
    ccCharBaseParam* lbp;

    ccTransPosW2P(posP, pos);
    ccTransPosP2W(pos, posP);

    sceVu0CopyVector(mp, posP);

    ccTransPosW2P(tp, bpos);

    baseDirc = ccGetDirc(mp, tp);
    baseDist = ccGetDist(mp, tp) - bParam->width;

    if (targetFlag) {
        if (actNum == 6 && skillTarget && skillTarget != this) {
            ltg = skillTarget;
        }
        else {
            ltg = targetPtr;
        }

        if (checkSkillTarget(ltg) == 0) {
            clearTarget();
            return;
        }

        if (ltg == this) {
#ifdef VERSION_JP
            targetDirc = dirc[2];
#else
            if (!(actCnt & 4)) {
                switch (ccCheckObjectSize(this)) {
                case 4:
                    ccSetRadDisperse(&targetDirc, 1.5707964f);
                    break;
                case 3:
                    ccSetRadDisperse(&targetDirc, 0.7853982f);
                    break;
                case 1:
                    ccSetRadDisperse(&targetDirc, 0.31415927f);
                    break;
                }
            }
#endif
            targetDist = 0.0f;
#ifndef VERSION_JP
            crisisRate = 0.5f;
#endif

            return;
        }
        sceVu0CopyVector(tp, ltg->posP);
        targetDirc = ccGetDirc(mp, tp);
        targetDist = ccGetDist(mp, tp);

        lbp = ltg->base;
        targetDist -= bParam->width + lbp->width;

#ifndef VERSION_JP
        checkCrisisRate();
#endif
    }
}

#ifndef VERSION_JP
#ifndef VERSION_US
#pragma opt_propagation reset
#endif

void ccEnemy::routineEnemy()
{
    float lhp;
    float lmh;

    CalcReal(0);

    lhp = GetHP();
    lmh = GetMaxHP();
    lifeRate = lhp / lmh;

    maxSpd = mycon->speedValue * (tParam->maxSpd * hitSpd);

    if (atkDellay > 0) {
        atkDellay--;
    }

    if (eventMng->puppetShow) {
        if (atkDellay > 0) {
            atkDellay--;
        }
    }

    if (actNum != 7 && damageCnt > 0) {
        damageCnt--;
    }
}
#endif

// Returns 1 for affect 13 (drain)
unsigned char ccEnemy::affectEnemy()
{
    signed short nhp;
    signed short mhp;
    signed short nsp;
    signed short msp;
    signed short afp;
    sceVu0FVECTOR dpos;
    ccChar* afc;
#ifndef VERSION_JP
    signed short lsid;
    int lexd;
    ccEnemyParamData* lep;
    ccBattleAbility* tbt;
    ccBattleAbility* tbtElm;
#endif
    nhp = HP;
    mhp = MaxHPOf(this);
    nsp = SP;
    msp = this->GetMaxSP();
    afp = Param0Of(this);

    switch (affectType) {
    case 13:

        return 1;
    case 7:
    case 9:

        nhp += afp;
        if (nhp > mhp) {
            nhp = mhp;
        }

        sceVu0CopyVector(dpos, pos);
#ifdef VERSION_JP
        ccEntryFlyFontNum(20, afp, dpos, 1.4f, 1.5f, -20);
#else
        ccEntryFlyFontNew(20, afp, dpos, this, 1.0f, 1.0f);
#endif
        break;
    case 1:
    case 3:

        sceVu0CopyVector(dpos, pos);
#ifdef VERSION_JP
        ccEntryFlyFontNum(2, afp, dpos, 1.4f, 1.5f, -20);
#else
        ccEntryFlyFontNew(2, afp, dpos, this, 1.0f, 1.0f);
#endif

        ccHitMarkDisp(this, GetAffectPerson());

        if (afp >= 0) {
            afc = GetAffectPerson();
            if (afc->base->type & 4) {
                if (!((ccSpcChar*)afc)->partyFlag) {
                    afp = 0;
                }
            }

#ifdef VERSION_JP
            if (base->type == 0x40) {
#else
            if (virusFlag) {
#endif
                afp = (short)((int)afp / 10);

                nhp -= afp;

                if (nhp < mhp / 2) {
                    nhp = mhp / 2;
                }
            }
            else {
                nhp -= afp;
                if (nhp < 0) {
                    nhp = 0;
                }
            }
        }

        selectTarget();

        break;
    case 10:

        nsp += afp;
        if (nsp > msp) {
            nsp = msp;
        }

        sceVu0CopyVector(dpos, pos);
#ifdef VERSION_JP
        ccEntryFlyFontNum(5, afp, dpos, 1.4f, 1.5f, -20);
#else
        ccEntryFlyFontNew(5, afp, dpos, this, 1.0f, 1.0f);
#endif
        break;
    case 4:

        nsp -= afp;
        if (nsp < 0) {
            nsp = 0;
        }

        sceVu0CopyVector(dpos, pos);
#ifdef VERSION_JP
        ccEntryFlyFontNum(3, afp, dpos, 1.4f, 1.5f, -20);
#else
        ccEntryFlyFontNew(3, afp, dpos, this, 1.0f, 1.0f);
#endif
        break;
    case 20:

        if (mycon->dead == 2) {
            nhp = mhp;
            nsp = 0;
        }
        break;
    case 0:
    default:
        break;
    }

    HP = nhp;
    SP = nsp;

#ifndef VERSION_JP
    switch (affectType) {
    case 1:

        lep = ccGetEnemyParam(eneId);

        tbt = &eParam.real.battleAbility;

        tbtElm = &lep->elm.battleAbility;

        lexd = lep->Exdefense;

        lsid = affectParam[1];

        switch (ccSkillCheckType(lsid)) {
        case 0:
        default:

            if ((lexd & 1) && tbt->pDef >= tbtElm->pDef) {
                effResistantShield(this, 0, -1);
            }
            break;
        case 1:

            if ((lexd & 2) && tbt->mDef >= tbtElm->mDef) {
                effResistantShield(this, 1, -1);
            }
            break;
        }
        break;
    }
#endif

    return 0;
}

// Retry at a narrower angle on collision, then steer away.
void ccEnemy::moveEnemy()
{
#ifndef VERSION_JP
    int correctRate;
    float overSpeed;
#endif
    float ff;
    float ss;
    float mm;
#ifndef VERSION_JP
    sceVu0FVECTOR mvec;
#endif
    sceVu0FVECTOR lpos;
    sceVu0FVECTOR lposP;
#ifdef VERSION_JP
    int wall;
    int retry;
    int correctRate;
#else
    int result;
    int retry;
    correctRate = 128;

    overSpeed = speed / 30.0f;
    if (overSpeed > 1.0f) {
        bodyHit.radius *= 0.6f + overSpeed;
        if (bodyHit.radius > 600.0f) {
            bodyHit.radius = 600.0f;
        }

        correctRate = 32;
    }
#endif

    ss = speed;
    ff = mdirc[2];

    for (retry = 0; retry < 6; retry++) {
#ifndef VERSION_JP
        ZERO_VECTOR(mvec);
        mvec[0] = ss * sinf(ff);
        mvec[1] = -(ss * cosf(ff));
#endif

        ccTransPosW2P(lposP, pos);
#ifdef VERSION_JP
        lposP[0] += ss * sinf(ff);
        lposP[1] -= ss * cosf(ff);
#else
        sceVu0AddVector(lposP, lposP, mvec);
        lposP[3] = 1.0f;
#endif
        ccTransPosP2W(lpos, lposP);

#ifndef VERSION_JP
        lpos[2] -= zoffs;
#endif

        lpos[2] = lposP[2] = zoffs + ccLandHitCheck(lpos, 0x20000002);

        sceVu0CopyVector(bodyHit.pos, lpos);
#ifdef VERSION_JP
        wall = bodyHit.CollisionDetection();
        correctRate = 256;
        if (!wall) {
            break;
        }

        sceVu0AddVector(lposP, lposP, bodyHit.offset);
        mm = ccGetDirc(posP, lposP);
        ccSetDirc(&ff, mm, correctRate);

        ss *= 1.0f - 0.001f * bodyHit.radius;
        bodyHit.radius *= 0.9f;
        bodyHit.height *= 0.9f;
#else
        result = bodyHit.CollisionDetection();

        if (!result) {
            break;
        }

        sceVu0AddVector(lpos, mvec, bodyHit.offset);
        sceVu0AddVector(lpos, lpos, pos);
        lpos[3] = 1.0f;

        mm = ccGetDirc(pos, lpos);

        ccSetDirc(&ff, mm, correctRate);

        ss *= 1.0f - 0.0005f * bParam->width;

        if (retry == 4 && bodyHit.radius > 200.0f) {
            bodyHit.radius = 200.0f;

            ccSetDirc(&ff, mdirc[2], correctRate >> 1);

            ss *= 2.0f;

            correctRate >>= 2;
        }
        else {
            bodyHit.radius *= 0.9f;
        }

        if (bParam->height >= 300.0f) {
            bodyHit.height *= 0.9f;
        }
#endif
    }

#ifdef VERSION_JP
    if (!retry) {
        hitCnt = 0;
        optFlag1 = ccRand() & 1;
    }
    else {
        hitCnt++;
    }

    ccSetDirc(&mdirc[2], ff, correctRate);

    if (wall) {
        sceVu0AddVector(lpos, lpos, bodyHit.offset);
        sceVu0AddVector(lposP, lposP, bodyHit.offset);
        lpos[3] = lposP[3] = 1.0f;
        ccSetDist(&hitSpd, 0.8f, 0.06f);
    }
    else {
        ccSetDist(&hitSpd, 1.0f, 0.06f);
    }
#else
    {
        sceVu0FVECTOR hp1;
        sceVu0FVECTOR ap;
        sceVu0FVECTOR bp;
        float lf;

        sceVu0CopyVector(hp1, lpos);

        ccTransPosW2P(lposP, pos);
        ccTransPosP2W(lpos, lposP);

        sceVu0CopyVector(ap, lpos);
        sceVu0CopyVector(bp, hp1);

        lf = bParam->height / 2.0f;
        ap[2] += lf;
        bp[2] += lf;

        lf = ccHitCheckLM2(ap, bp, 0x40000002);

        if (-1.0f != lf) {
#ifdef VERSION_US
            *(u_long128*)mvec = 0;
#else
            ZeroVector(mvec);
#endif
        }
        else {
            sceVu0SubVector(mvec, hp1, lpos);
        }
    }
    sceVu0AddVector(lpos, lpos, mvec);
    sceVu0AddVector(lposP, lposP, mvec);
    {
        float lcc;
        float lcd;
        float lcs;
        int cRateA;
        int cRateB;
        int i;
        if (retry) {
            if (result > 1) {
                ccSetDist(&speed, 0.0f, 0.1f);

                sceVu0ScaleVector(mvec, mvec, 0.5f);
                sceVu0SubVector(lpos, lpos, mvec);
                sceVu0SubVector(lposP, lposP, mvec);
            }

            lcc = ccGetDircChgF(ff, mm, correctRate);

            lcd = 0.1308997f * retry;
            if (lcc < 0.0f) {
                lcd *= -1.0f;
            }

            lcs = speed / maxSpd;

            if (lcs > 1.0f) {
                lcs = 1.0f;
            }
            lcd *= lcs;

            lcs = 1.0f + 0.05f * hitCnt;

            lcd *= lcs;
            cRateB = correctRate;

            switch (ccCheckObjectSize(this)) {
            case 4:
                cRateA = cRateB >> 2;

                break;
            case 3:
                cRateA = cRateB >> 1;
                cRateB <<= 1;
                break;
            case 1:
            default:

                cRateA = cRateB << 2;
                cRateB <<= 4;
                break;
            }

            lcd = ccPiLimit(mdirc[2] + lcd);

            if (speed) {
                ccSetDirc(&mdirc[2], ff, cRateA);

                ccSetDirc(&mdirc[2], lcd, cRateB);
            }
        }

        if (!retry) {
            hitCnt = 0;
            optFlag1 = ccRand() & 1;
        }
        else {
            hitCnt++;
        }

        if (retry) {
            for (i = 0; i < retry; i++) {
#ifdef VERSION_US
#pragma stale_hascall(0, 0, 0, 1)
#endif
                ccSetDist(&hitSpd, 0.8f, 0.06f);
            }
        }
        else {
            ccSetDist(&hitSpd, 1.0f, 0.06f);
        }
    }
#endif

    bodyHit.radius = bParam->width;
    bodyHit.height = bParam->height / 2.0f;

    sceVu0CopyVector(pos, lpos);
    sceVu0CopyVector(posP, lposP);
    sceVu0CopyVector(bodyHit.pos, pos);
}

// Animation speed in 1/256 frame units
void ccEnemy::animEnemy()
{
    ccChunkName anmName1;
    ccChunkName anmName2;
#ifdef VERSION_PAL
    const unsigned int base = 256 * 6 / 5;
    float lspf;
    unsigned short lspd;
    float lcr;
    signed short lact;
#elif defined(VERSION_US) || defined(VERSION_KR)
    float lspf;
    unsigned short lspd;
    float lcr;
    signed short lact;
#endif
    if (anmNumOld != anmNum) {
        strcpy((char*)anmName1, anmTbl[anmNum]);

        anm->SetAnm((ccAnmChunk*)ccsc->GetChunkAdrsF(anmName1, 0), 0);

        if (ccs2Flag) {
            ccGetNameBossAnm(anmName1, anmName2);
            anm2->SetAnm((ccAnmChunk*)ccsc2->GetChunkAdrsF(anmName2, 0), 0);
        }
    }

#ifdef VERSION_JP
    if (moveFlag && tParam->anmSpd != 1.0f) {
        anm->frameSpd = tParam->anmSpd * (256.0f * (speed / tParam->maxSpd));
        if (anm->frameSpd < 64) {
            anm->frameSpd = 64;
        }
        if (ccs2Flag) {
            anm2->frameSpd = tParam->anmSpd * (256.0f * (speed / tParam->maxSpd));
            if (anm2->frameSpd < 64) {
                anm->frameSpd = 64;
            }
        }
    }
    else {
        anm->frameSpd = 256;
        if (ccs2Flag) {
            anm2->frameSpd = 256;
        }
    }
#elif defined(VERSION_PAL)
    lspd = base;

    if (1.0f != (lcr = tParam->anmSpd)) {
        switch (moveFlag) {
        case 0:
        default:

            if (!mycon->dead && actNum != 6) {
                lspf = base * (1.0f + crisisRate);
                lspd = lspf;
            }
            break;
        case 1:

            lspf = base * (lcr * (speed / maxSpd));
            lspd = lspf;
            break;
        case 2:

            lact = actNum;
            actNum = 0;

            selectTarget(0);

            lspf = targetDist / 400.0f;
            if (lspf > 1.0f) {
                lspf = 1.0f;
            }
            if (lspf < 0.0f) {
                lspf = 0.0f;
            }
            lspf = 1.0f - lspf;
            lspf = base + 2.0f * (base * lspf);
            lspd = lspf;

            actNum = lact;

            selectTarget();
            break;
        }
    }

    if (lspd < base / 2) {
        lspd = base / 2;
    }

    anm->frameSpd = lspd;
    if (ccs2Flag) {
        anm2->frameSpd = lspd;
    }
#else
    lspd = 256;

    if (1.0f != (lcr = tParam->anmSpd)) {
        switch (moveFlag) {
        case 0:
        default:

            if (!mycon->dead && actNum != 6) {
                lspf = 256.0f * (1.0f + crisisRate);
                lspd = lspf;
            }
            break;
        case 1:

            lspf = lcr * (256.0f * (speed / maxSpd));
            lspd = lspf;
            break;
        case 2:

            lact = actNum;
            actNum = 0;

            selectTarget(0);

            lcr = targetDist / 400.0f;
            if (lcr > 1.0f) {
                lcr = 1.0f;
            }
            if (lcr < 0.0f) {
                lcr = 0.0f;
            }
            lcr = 1.0f - lcr;

            lspf = 256.0f + 512.0f * lcr;
            lspd = lspf;

            actNum = lact;

            selectTarget();
            break;
        }
    }

    if (lspd < 64) {
        lspd = 64;
    }

    anm->frameSpd = lspd;
    if (ccs2Flag) {
        anm2->frameSpd = lspd;
    }
#endif

    frameNum = anm->frameNow;
    anmFlag = anm->AnimateForward();

    noteEnemy();
    anmNumOld = anmNum;
    if (ccs2Flag) {
        anm2->AnimateForward();
    }
}

void ccEnemy::noteEnemy()
{
    ccEnemyNoteChar = this;

    anm->NoteProcess();
}

void ccEnemy::dispEnemy()
{
    class S {
    public:
        sceVu0FMATRIX m1;
        sceVu0FVECTOR v1;
        sceVu0FVECTOR r1;
        sceVu0FVECTOR p1;
    };
    sceVu0FVECTOR lofs;
    sceVu0FMATRIX lmat;
    S* s;
    float ltrans;

    sceVu0UnitMatrix(lmat);
    sceVu0RotMatrixZ(lmat, lmat, DEG2RAD(-0x4000));
    sceVu0UnitVector(lofs);
    lofs[0] = yoffs;
    sceVu0ApplyMatrix(lofs, lmat, lofs);

    s = (S*)ccSpadAlloc(sizeof(S));

    sceVu0UnitMatrix(s->m1);

    sceVu0RotMatrix(s->m1, s->m1, dirc);

    sceVu0CopyVector(s->v1, lofs);
    sceVu0ApplyMatrix(s->v1, s->m1, s->v1);

    sceVu0CopyVector(s->p1, pos);
    sceVu0AddVector(s->p1, s->v1, s->p1);
    s->p1[3] = 1.0f;

    sceVu0TransMatrix(anm->matrix, s->m1, s->p1);
    anm->matCalcSW = 1;

    if (ccs2Flag) {
        sceVu0TransMatrix(anm2->matrix, s->m1, s->p1);
        anm2->matCalcSW = 1;
    }
    ccSys->spadAdrs = (upointer)s;

    if (ccs2Flag) {
#ifdef VERSION_US
#pragma stale_hascall(0, 1)
#endif
        ltrans = ccGetCameraTransparency(pos, bParam->width, bParam->height, 7000.0f, 600.0f);

        ltrans *= setTransparency;
        anm2->localtp = ltrans;
    }

    if (ccs2Flag) {
        worldman->SetActiveLayer(5);
        anm2->Draw();
        worldman->SetActiveLayer(0);
    }

    Draw();
}

void ccEnemy::defaultThink()
{
#ifndef VERSION_JP
    if (0.0f != tParam->atkRangeA && (actCnt & 3) == 1 && actNum != 6) {
        selectTarget(0);
        if (targetDist > tParam->atkRangeA) {
            selectTarget();
        }
    }
#endif

    switch (actNum) {
    case 0:

        actCnt++;

#ifdef VERSION_JP
        if (mycon->hold || mycon->paralysis || mycon->sleep) {
            break;
        }
#else
        if (mycon->paralysis || mycon->sleep || (mycon->hold && eventMng->puppetShow)) {
            break;
        }

        if (mycon->hold) {
            if (damageCnt && !atkDellay && targetFlag && targetDist < tParam->atkRangeC && raceId) {
                setAct(6);
            }

            break;
        }
#endif

        if (targetFlag) {
            if (targetDist > tParam->atkRangeC) {
#ifdef VERSION_JP
                setAct(3);
#else
                if (actCnt > 30) {
                    setAct(3);
                }
#endif
            }
            else if (tParam->atkRangeA && targetDist < tParam->atkRangeA) {
                setAct(1);
            }

            else if (!atkDellay) {
                setAct(6);
            }
        }

        else if (selectTarget()) {
            setAct(3);
        }

#ifdef VERSION_JP
        else if (!(actCnt & 0x3F)) {
            if (ccRand() & 1) {
                setAct(2);
            }
        }
#else
        else if ((actCnt & 0x3F) == 0x3F) {
            if (ccRand() & 1) {
                setAct(2);
            }
        }
#endif

        break;
    case 1:

        actCnt++;

        if (targetFlag) {
#ifdef VERSION_JP
            if (targetDist > tParam->atkRangeB) {
                setAct(6);
            }
#else
            if (targetDist > tParam->atkRangeB && actCnt > 16) {
                if (!raceId) {
                    setAct(6);
                }

                else if (!atkDellay || lifeRate < 0.5f || (ccRand() & 1)) {
                    setAct(6);
                }
                else {
                    atkDellay >>= 1;
                    setAct(5);
                }
            }

            if (actCnt > 240 || (actCnt > 90 && hitCnt > 90)) {
                setAct(6);

                if (actNum == 6) {
                    hitCnt = 0;
                }
            }

            if (!atkDellay && raceId && actCnt > 16) {
                if (!mycon->hold) {
                    if (selectAttack()) {
                        setAct(6);
                    }
                }

                else if (damageCnt) {
                    setAct(6);
                }
            }
#endif
        }
        else {
            setAct(5);
        }
        break;
    case 2:

        actCnt++;

        if (!(actCnt & 0xFF)) {
            if (ccRand() & 3) {
                setAct(5);
            }
        }

        if (selectTarget()) {
            setAct(3);
        }
        break;
    case 3:

        actCnt++;

        if (targetFlag) {
            if (targetDist < tParam->atkRangeB) {
                setAct(5);
            }
        }
        else {
            setAct(5);
        }

#ifdef VERSION_JP
        if (actCnt > 300) {
            if (!(ccRand() & 7)) {
                setAct(6);
            }
        }
#else
        if (actCnt > 240) {
            if (!(ccRand() & 7)) {
                setAct(5);
            }
        }
#endif

        break;
    case 4:

        actCnt++;

        if (baseDist > tParam->territory) {
#ifdef VERSION_JP
            if (actCnt > 300) {
#else
            if (actCnt > 240) {
#endif
                if (!(actCnt & 0x1F)) {
                    if (ccRand() & 1) {
                        setAct(5);
                    }
                }
            }
        }
        else {
            setAct(5);
        }
        break;
    case 5:

        actCnt++;

        if (speed < 1.0f) {
            speed = 0.0f;
            setAct(0);
        }
        break;
    case 6:

        if (!actCnt) {
            actionFlag = 0;
        }
        actCnt++;

        if (atkNum == 4 || atkNum == 5) {
            if (ccSkillRangeCheck(skillParam, targetDist)) {
#if defined(VERSION_KR) || defined(VERSION_PAL)
                skillTarget->EntryAffect(this, 5, 0, 0, 0);
#else
                targetPtr->EntryAffect(this, 5, 0, 0, 0);
#endif
            }
        }

#ifdef VERSION_JP
        if (actionFlag || actCnt > 300) {
            setAct(0);
            actionFlag = 0;

            setInterval();
        }

        if (!targetFlag) {
            setAct(0);
        }
#else
        if (actionFlag || actCnt > 240) {
            setAct(0);
            actionFlag = 0;

            setInterval();
        }
#endif

        break;
    case 7:

        if (!actCnt) {
            actionFlag = 0;
        }
        actCnt++;

#ifndef VERSION_JP
        damageCnt++;
#endif

        if (actionFlag) {
#ifdef VERSION_JP
            if (mycon->hold || mycon->paralysis || mycon->sleep) {
                setAct(0);
            }
#else
            if (mycon->paralysis || mycon->sleep || (mycon->hold && eventMng->puppetShow)) {
                setAct(0);
            }

            else if (0.0f != tParam->atkRangeA) {
                if (!raceId || lifeRate < 0.5f || !(ccRand() & 3)) {
                    selectTarget(ccRand() % 3);

                    setAct(1);
                }
                else {
                    setAct(0);
                }
            }
#endif

            else if (!atkDellay && selectTarget()) {
                setAct(6);
            }
            else {
                setAct(0);
            }

            actionFlag = 0;
        }

#ifdef VERSION_JP
        else if (actCnt > 300) {
            setAct(0);
        }
#else
        else if (actCnt > 240) {
            setAct(0);
        }
#endif
        break;
    case 8:
    case 9:

        actCnt++;
        break;
    }
}

// Overrides the action for range, conditions, damage, death
void ccEnemy::interruptThink()
{
    if (targetFlag && actNum != 6 && targetDist > tParam->viewRange) {
        clearTarget();

        speed = 0.0f;
        setAct(0);
    }

    if (baseDist > tParam->area) {
        switch (actNum) {
        case 0:
            clearTarget();
            setAct(4);
            break;
        case 1:
        case 2:
        case 3:
            clearTarget();
            setAct(4);
#ifdef VERSION_JP
            actCnt = 1;
#endif
            break;
        }
    }

    if (!madFlag) {
        if (mycon->charm || mycon->confusion) {
            madFlag = 1;
        }
    }

    else if (!mycon->charm && !mycon->confusion) {
        madFlag = 0;

        selectTarget();
#if defined(VERSION_KR) || defined(VERSION_PAL)
        setAct(0);
#endif
    }

    if (madFlag) {
        selectTarget();

        if (targetPtr == this) {
            if (atkDellay > 0) {
                atkDellay--;
            }

            if (actNum == 1 || actNum == 3) {
                if (!atkDellay) {
                    setAct(6);
                }

#ifdef VERSION_JP
                else if (atkDellay < 16) {
                    setAct(5);
                }
#endif
            }
        }
    }

    if (mycon->hold || mycon->paralysis || mycon->sleep) {
#ifdef VERSION_JP
        if (actNum != 6 && actNum != 7 && actNum != 8 && actNum != 9) {
            clearTarget();
            speed = 0.0f;
            setAct(0);
        }
#else
        speed = 0.0f;
#endif
    }

#ifndef VERSION_JP
    if (mycon->paralysis || mycon->sleep || (mycon->hold && eventMng->puppetShow)) {
        if (actNum != 6 && actNum != 7 && actNum != 8 && actNum != 9) {
            clearTarget();

            setAct(0);
        }
    }
#endif

    if (affectFlag) {
        switch (affectType) {
        case 1:
            if (HP > 0) {
#ifdef VERSION_JP
                if (actNum != 6 && actNum != 7) {
                    setAct(7);
                }
#else
                if (base->level > 30) {
                    if (!damageCnt && affectParam[0] > 0 && actNum != 6 && actNum != 7) {
                        setAct(7);
                    }
                }

                else if (affectParam[0] > 0 && actNum != 6 && actNum != 7) {
                    setAct(7);
                }
#endif
            }
            else {
                setAct(8);
            }
            break;

        case 3:
            if (HP <= 0) {
                setAct(8);
            }
            break;
        case 7:
        case 9:
        case 4:
        case 10:
            break;

        case 20:
            if (mycon->dead == 2) {
                mycon->dead = 0;

                setAct(0);
            }
            break;
        case 0:
            break;
        }

        affectFlag = 0;
    }

#ifndef VERSION_JP
    if (HP <= 0 && actNum < 8) {
        setAct(8);
    }
#endif

    switch (actNum) {
    case 8:
        if (!actCnt) {
            mycon->dead = 2;

            clearConditionEnemy();
        }

        if (actCnt > 90) {
            setAct(9);

            clearConditionEnemy();

            deleteCmnd(1);

            ccExpDistributor(base->level);

            fadeFlag = 2;
            fadeCnt = 30;

            saveData->AddEnemyKill(eneId);

#if defined(VERSION_KR) || defined(VERSION_PAL)
            saveData->SetEnemyKillArea(eneId, game->GetServer(), worldman->A, worldman->B, worldman->C);
#else
            saveData->SetEnemyKillArea(eneId, game->server, worldman->A, worldman->B, worldman->C);
#endif
        }

        break;

    case 9:
        if (actCnt > 30) {
            mycon->dead = 3;
        }
        break;
    }

#ifdef VERSION_JP
    if (HP <= 0 && actNum < 8) {
        setAct(8);
    }
#endif
}

void ccEnemy::entryDrainEnemy()
{
    ccChar* ch;
    ccEntry* ent;
    ccEntryParam ep;
    int lid;
#ifndef VERSION_JP
    ccCondition* lc;
    short dc;
#endif
    lid = ccGetDrainId(eneId);
    ent = &enemyTbl[lid].entry;
    ccEntryParamCopy(&ep, &entParam);

    sceVu0CopyVector(ep.pos, pos);
    sceVu0CopyVector(ep.dirc, dirc);

    ep.type = 0;
    ep.id = lid;

    ch = g_entCtrl->entryObject(&ep, 1);

    SetTransparencyOf(ch, 1.0f);

    fadeFlag = 0;
#ifndef VERSION_JP
    lc = &ch->condition;

    lc->dead = 1;

    dc = ccCheckDrainEnemy(lid) ? 60 : 30;

    ((ccEnemy*)ch)->drainCnt = dc;
#endif

    effAfterDrain(ch, -1);
}

void ccEnemy::startSkill()
{
    if (atkNum != 0 && atkNum != 1) {
        effSkillStart(this, skillParam, 0, 0);

        switch (atkNum) {
        case 2:
        case 3:
            ccSkillRequest(this, skillTarget, skillId);
            break;

        case 4:
        case 5:
            ccSkillCostConsume(this, skillParam);
            break;
        }
    }
}

void ccEnemy::affectSkill()
{
    if (checkSkillTarget(skillTarget) != 0) {
        if (ccSkillRangeCheck(skillParam, targetDist)) {
#ifdef VERSION_JP
            ccSkillDamage(this, (ccChar*)skillTarget, skillParam);
#else
            ccSkillDamage(this, (ccChar*)skillTarget, skillParam, 0);
#endif
        }
    }
}

void ccEnemy::clearSkillList()
{
    ccEnemySkill* lst;
    int i;

    for (i = 0; i < 6; i++) {
        lst = &skillList[i];
        lst->atkFlag = 0;
        lst->intFlag = 0;
        lst->rangeFlag = 0;
        lst->costFlag = 0;

        lst->atkId = -1;
        lst->skiId = -1;

#ifndef VERSION_JP
        lst->percentage = 0.0f;
#endif

        lst->skiParam = 0;
        lst->skiTarget = 0;
    }

    skillNum = 0;
}

#ifdef VERSION_JP
void ccEnemy::makeSkillList()
{
    int num;
    char* lanm;
    int aflag;
    int sflag;
    ccSkillParam* spp;
    ccEnemySkill* lst;

    skillNum = 0;

    for (num = 0; num < 6; num++) {
        lanm = anmTbl[num];
        if (*lanm) {
            aflag = 1;
        }
        else {
            aflag = 0;
        }

        switch (num) {
        case 0:
        case 1:
        case 4:
        case 5:

            switch (num) {
            case 0:
                spp = &sParam->atc0;
                break;
            case 1:
                spp = &sParam->atc1;
                break;
            case 4:
                spp = &sParam->ski0;
                break;
            case 5:
                spp = &sParam->ski1;
                break;
            }

            if (spp->type == -1) {
                sflag = 0;
            }
            else {
                sflag = 1;
            }
            break;

        case 2:

            if (!sParam->mag0) {
                sflag = 0;
            }
            else {
                sflag = 1;
            }
            break;
        case 3:

            if (!sParam->mag1) {
                sflag = 0;
            }
            else {
                sflag = 1;
            }
            break;
        }

        if (aflag && sflag) {
            lst = &skillList[skillNum];
            lst->atkId = num;

            skillNum++;
        }
    }
}
#else
void ccEnemy::initSkillList()
{
    int num;
    char* lanm;
    int aflag;
    int sflag;
    ccEnemySkill* lst;
    int sid;
    ccSkillParam* spp;

    skillNum = 0;

    for (num = 0; num < 6; num++) {
        lanm = anmTbl[num];
        if (*lanm) {
            aflag = 1;
        }
        else {
            aflag = 0;
        }

        switch (num) {
        case 0:
        case 1:
        case 4:
        case 5:

            sid = -1;

            switch (num) {
            case 0:
                spp = &sParam->atc0;
                break;
            case 1:
                spp = &sParam->atc1;
                break;
            case 4:
                spp = &sParam->ski0;
                break;
            case 5:
                spp = &sParam->ski1;
                break;
            }

            if (spp->type == -1) {
                sflag = 0;
            }
            else {
                sflag = 1;
            }
            break;

        case 2:

            sid = sParam->mag0;
            spp = ccGetSkillParam(sid);

            if (!sid) {
                sflag = 0;
            }
            else {
                sflag = 1;
            }
            break;
        case 3:

            sid = sParam->mag1;
            spp = ccGetSkillParam(sid);

            if (!sid) {
                sflag = 0;
            }
            else {
                sflag = 1;
            }
            break;
        }

        if (aflag && sflag) {
            lst = &skillList[skillNum];
            lst->atkId = num;

            lst->skiId = sid;
            lst->skiParam = spp;
            skillNum++;
        }
    }

    setSkillRate();
}

void ccEnemy::setSkillRate()
{
    ccEnemySkill* lst;
    float lrate[6];
    float ltotal;
    int i;

    ltotal = 0.0f;
    for (i = 0; i < skillNum; i++) {
        lrate[i] = 1.0f / skillNum;

        lst = &skillList[i];

        switch (lst->skiId) {
        case 0x9C:
        case 0x9D:
        case 0x9E:
        case 0x9F:
        case 0xA0:
        case 0xA1:
        case 0xA2:

            lrate[i] *= 1.3f;
            break;

        case 0xAF:
        case 0xB0:
        case 0xB1:
            lrate[i] *= 1.5f;
            break;

        case 0x96:
        case 0x97:
        case 0x98:
        case 0x99:
        case 0x9A:
        case 0x9B:
        case 0xB4:
            lrate[i] *= 0.0f;
            break;
        }
        ltotal += lrate[i];
    }

    for (i = 0; i < skillNum; i++) {
        lst = &skillList[i];
        lst->percentage = lrate[i] / ltotal;
    }
}

// Returns the usable entry count
#endif
int ccEnemy::checkSkillList()
{
    ccEnemySkill* lst;
    int sid;
    ccSkillParam* spp;
    ccChar* ltg;
    int i;
    int lsnum;

    lsnum = 0;

    for (i = 0; i < skillNum; i++) {
        lst = &skillList[i];
        switch (lst->atkId) {
        case 0:

            sid = -1;

#ifdef VERSION_JP
            spp = &sParam->atc0;
#else
            spp = lst->skiParam;
#endif

            break;
        case 1:
            sid = -1;

#ifdef VERSION_JP
            spp = &sParam->atc1;
#else
            spp = lst->skiParam;
#endif

            break;
        case 2:

#ifdef VERSION_JP
            sid = sParam->mag0;
#else
            sid = lst->skiId;
#endif

            spp = ccGetSkillParam(sid);
            break;
        case 3:

#ifdef VERSION_JP
            sid = sParam->mag1;
#else
            sid = lst->skiId;
#endif

            spp = ccGetSkillParam(sid);
            break;

        case 4:
            sid = -1;

#ifdef VERSION_JP
            spp = &sParam->ski0;
#else
            spp = lst->skiParam;
#endif

            break;
        case 5:
            sid = -1;

#ifdef VERSION_JP
            spp = &sParam->ski1;
#else
            spp = lst->skiParam;
#endif
            break;
        }

        if (sid == 180) {
            lst->intFlag = 1;

            ltg = ccSearchNearPerson(this, 0x60, 2, spp->triggerRange);

            if (ltg) {
                lst->rangeFlag = 1;
            }
            else {
                lst->rangeFlag = 0;
            }
        }
        else if (spp->type & 0x40000) {
            lst->intFlag = 1;

#ifdef VERSION_JP
            ltg = selectSkillTarget(spp);
#else
            ltg = selectSkillTarget(sid, spp);
#endif
            if (ltg) {
                lst->rangeFlag = 1;
            }
            else {
                lst->rangeFlag = 0;
            }
        }
        else if (spp->type & 0x20000) {
            lst->intFlag = 0;

#ifdef VERSION_JP
            ltg = selectSkillTarget(spp);
#else
            ltg = selectSkillTarget(sid, spp);
#endif
            if (ltg) {
                lst->rangeFlag = 1;
            }
            else {
                lst->rangeFlag = 0;
            }
        }
        else if (spp->type & 0x10000) {
            lst->intFlag = 0;

#ifdef VERSION_JP
            ltg = selectSkillTarget(spp);
#else
            ltg = selectSkillTarget(sid, spp);
#endif
            if (ltg) {
                lst->rangeFlag = 1;
            }
            else {
                lst->rangeFlag = 0;
            }
        }
        else {
            lst->intFlag = 0;

            ltg = targetPtr;
            if (ccSkillRangeCheck(spp, targetDist)) {
                lst->rangeFlag = 1;
            }
            else {
                lst->rangeFlag = 0;
            }
        }

        if (ccSkillCostCheck(this, spp)) {
            lst->costFlag = 1;
        }
        else {
            lst->costFlag = 0;
        }

        if (lst->rangeFlag && lst->costFlag) {
            lst->atkFlag = 1;
            lst->skiId = sid;
            lst->skiParam = spp;
            lst->skiTarget = ltg;

            lsnum++;
        }
        else {
            lst->atkFlag = 0;
        }
    }

    return lsnum;
}

unsigned char ccEnemy::checkSkillRange(ccChar* ch, float range)
{
    class S0 {
    public:
        float dist;
        sceVu0FVECTOR pos0;
        sceVu0FVECTOR pos1;
    };
    S0* s0;
    unsigned char ret;

    ret = 0;

    s0 = (S0*)ccSpadAlloc(sizeof(S0));

    sceVu0CopyVector(s0->pos0, posP);

    if (!ch->condition.dead) {
        if (ch == this) {
            ret = 1;
        }
        else {
            sceVu0CopyVector(s0->pos1, ch->posP);
            sceVu0SubVector(s0->pos1, s0->pos1, s0->pos0);
            s0->pos1[2] = 0.0f;
            s0->pos1[3] = 1.0f;
            s0->dist = sqrtf(sceVu0InnerProduct(s0->pos1, s0->pos1));
            if (s0->dist < range) {
                ret = 1;
            }
        }
    }
    ccSys->spadAdrs = (upointer)s0;
    return ret;
}

// Weakest enemy under half life, first eligible, or least tolerant PC
#ifdef VERSION_JP
ccChar* ccEnemy::selectSkillTarget(ccSkillParam* spp)
#else
ccChar* ccEnemy::selectSkillTarget(int sid, ccSkillParam* spp)
#endif
{
    ccChar* cmnd;
    ccChar* ret;
#ifdef VERSION_JP
    float now;
    float max;
#endif
    float per;
    float perMin;
    ret = 0;

    perMin = -1.0f;

#ifndef VERSION_JP
    if (sid == -1) {
        return 0;
    }

    ccTolerance* tot;
#endif

    if (spp->type & 0x40000) {
        cmnd = cmndEneRoot;
        while (cmnd) {
            if (checkSkillRange(cmnd, spp->triggerRange)) {
#ifdef VERSION_JP
                now = cmnd->GetHP();
                max = cmnd->GetMaxHP();
                per = now / max;
#else
                per = ((ccEnemy*)cmnd)->lifeRate;
#endif

                if (per < 0.5f) {
                    if (perMin > per || perMin == -1.0f) {
                        ret = cmnd;
                        perMin = per;
                    }
                }
            }
            cmnd = cmnd->GetCmndLink();
        }
    }
    else if (spp->type & 0x10000) {
        cmnd = cmndEneRoot;
        while (cmnd) {
            if (checkSkillRange(cmnd, spp->triggerRange)) {
#ifdef VERSION_JP
                per = ccRandF();
                if (per < 0.0f) {
                    per *= -1.0f;
                }
                if (perMin > per || perMin == -1.0f) {
                    ret = cmnd;
                    perMin = per;
                }
#else
                if (!ccCheckTargetConditionBySkill(cmnd, sid)) {
                    return cmnd;
                }
#endif
            }
            cmnd = cmnd->GetCmndLink();
        }
    }
    else if (spp->type & 0x20000) {
        cmnd = cmndPcRoot;
        while (cmnd) {
            if (checkSkillRange(cmnd, spp->triggerRange)) {
#ifdef VERSION_JP
                per = ccRandF();
                if (per < 0.0f) {
                    per *= -1.0f;
                }
                if (perMin > per || perMin == -1.0f) {
                    ret = cmnd;
                    perMin = per;
                }
#else
                if (!ccCheckTargetConditionBySkill(cmnd, sid)) {
                    if (ccCheckConditionSkillSuccess(cmnd, sid)) {
                        if (((ccEntryObj*)cmnd)->ccs2Flag) {
                            per = 2000.0f;
                        }
                        else {
                            tot = &((ccSpcParam*)cmnd->personality)->real.tolerance;

                            per = tot->body + tot->spirit;
                        }

                        if (perMin > per || perMin == -1.0f) {
                            ret = cmnd;
                            perMin = per;
                        }
                    }
                }
#endif
            }

            cmnd = cmnd->GetCmndLink();
        }
    }

    return ret;
}

// Charm/confusion force the basic attack; interrupts first
unsigned char ccEnemy::selectAttack()
{
    ccEnemySkill* lst;
    int i;
    int lsnum;
#ifdef VERSION_JP
    int lid;
    int lrnd;
#else
    float lper;
    float lsp[6];
    float lpt;
    int lsi;
    if (mycon->paralysis || mycon->sleep) {
        return 0;
    }
#endif

    lsnum = checkSkillList();

    if (mycon->charm || mycon->confusion) {
        lst = &skillList[0];

        if (lst->atkFlag) {
            skillId = -1;
            skillParam = lst->skiParam;

            skillTarget = targetPtr;
            atkNum = anmNum = lst->atkId;
        }
        else {
            return 0;
        }
        return 1;
    }

    if (!lsnum) {
        return 0;
    }

    for (i = 0; i < skillNum; i++) {
        lst = &skillList[i];

        if (lst->intFlag && lst->atkFlag) {
            skillId = lst->skiId;
            skillParam = lst->skiParam;
            skillTarget = lst->skiTarget;

            atkNum = anmNum = lst->atkId;
            return 1;
        }
    }

#ifdef VERSION_JP
    lrnd = ccRand() % lsnum;
    lid = 0;
#else
    lpt = 0.0f;
#endif
    for (i = 0; i < skillNum; i++) {
        lst = &skillList[i];
        if (lst->atkFlag) {
#ifdef VERSION_JP
            if (lid == lrnd) {
                skillId = lst->skiId;
                skillParam = lst->skiParam;
                skillTarget = lst->skiTarget;

                atkNum = anmNum = lst->atkId;
                return 1;
            }
            lid++;
#else
            lpt += lst->percentage;
#endif
        }
    }

#ifndef VERSION_JP
    for (i = 0; i < skillNum; i++) {
        lst = &skillList[i];
        if (lst->atkFlag) {
            lsp[i] = lst->percentage / lpt;
        }
        else {
            lsp[i] = 0.0f;
        }
    }

    lper = 0.5f + ccRandF(0.5f);

    lpt = 0.0f;
#ifdef VERSION_US
    for (lsi = 0; lsi < skillNum; lsi++) {
        if (lsp[lsi]) {
            lpt += lsp[lsi];
            if (lper < lpt) {
                i = lsi;

                goto found;
            }
        }
    }
#else
    for (i = 0; i < skillNum; i++) {
        if (lsp[i]) {
            lpt += lsp[i];
            if (lper < lpt) {
                goto found;
            }
        }
    }
#endif

    return 0;
found:

    lst = &skillList[i];

    if (lst->atkFlag) {
        skillId = lst->skiId;
        skillParam = lst->skiParam;
        skillTarget = lst->skiTarget;

        atkNum = anmNum = lst->atkId;
        return 1;
    }
#endif

    return 0;
}

void ccEnemy::setInterval()
{
    atkDellay = tParam->attackDelay + ccCheckActiveEnemy() * 8;
}

void ccEnemy::clearTarget()
{
    targetFlag = 0;

    targetDirc = mdirc[2] = dirc[2];
}

inline ccChar* NextPc(ccChar* c)
{
    return c->cmndLink;
}

// lttype 0: nearest in view; 1: lowest HP; 2: lowest level
unsigned char ccEnemy::selectTarget(int lttype)
{
    class S1 {
    public:
        float dist;
        signed short hp;
        signed short level;
        signed short patk;
        signed short pdef;
        signed short matk;
        signed short mdef;
    };
    class S0 {
    public:
        sceVu0FVECTOR tp;
        sceVu0FVECTOR ep;
        sceVu0FVECTOR mp;
        S1 s1[6];
    };
    S0* s0;
    S1* sw;
    ccChar* tt;
    ccBattleAbility* tba;
    ccCondition* tcon;
    int index;
    int pcnum;
    int min_index;
#ifndef VERSION_JP
    int alivenum;
    float fmin;
    float fart;
#endif
    signed short min;
    signed short art;
    tt = cmndPcRoot;
    pcnum = 0;

#ifndef VERSION_JP
    alivenum = 0;
#endif

    while (tt) {
#ifndef VERSION_JP
        tcon = &tt->condition;

        if (!tcon->dead) {
            alivenum++;
        }
#endif

        pcnum++;
        tt = NextPc(tt);
    }

    if (pcnum > 6) {
        pcnum = 6;
    }

#ifdef VERSION_JP
    if (pcnum == 1 && cmndPcRoot->condition.dead) {
        clearTarget();
        return 0;
    }
#else
    if ((!alivenum || !pcnum) && !actNum) {
        clearTarget();

        clearConditionEnemy();

        if (!pgRideFlag) {
            actCnt = 1;
        }

        return 0;
    }
#endif

    if (mycon->charm) {
        tt = ccSearchNearPerson(this, 0x60, 0, tParam->viewRange);

        if (tt) {
            targetFlag = 1;
            targetPtr = tt;
            return 1;
        }
    }

    if (mycon->confusion) {
        tt = ccSearchNearPerson(this, 0x63, 0, tParam->viewRange);

        if (tt) {
            targetFlag = 1;
            targetPtr = tt;
            return 1;
        }
    }

    s0 = (S0*)ccSpadAlloc(sizeof(S0));

    sceVu0CopyVector(s0->mp, pos);

    tt = cmndPcRoot;
    for (index = 0; index < pcnum; index++) {
        sw = &s0->s1[index];

        sceVu0CopyVector(s0->ep, tt->pos);
        sw->dist = ccGetDist(s0->mp, s0->ep);
        sw->hp = tt->HP;

#ifdef VERSION_JP
        tcon = &tt->condition;
        if (!tcon->dead && sw->dist < tParam->viewRange) {
#else
        if (!tt->condition.dead && sw->dist < tParam->viewRange) {
            if (((ccEntryObj*)tt)->ccs2Flag && pcnum != 1) {
                sw->dist = 0.0f;
            }

#endif
            sw->level = tt->base->level;

            tba = &((ccSpcParam*)tt->personality)->real.battleAbility;

            sw->patk = tba->pAtk;
            sw->pdef = tba->pDef;
            sw->matk = tba->mAtk;
            sw->mdef = tba->mDef;
        }
        else {
            sw->dist = 0.0f;
        }

        tt = tt->cmndLink;
    }

    if (!lttype) {
#ifdef VERSION_JP
        tt = ccSearchNearPerson(this, 3, 0, tParam->viewRange);

        if (tt) {
            targetFlag = 1;
            targetPtr = tt;
        }
#else
        fmin = tParam->viewRange;
        min_index = -1;
        for (index = 0; index < pcnum; index++) {
            sw = &s0->s1[index];
            if ((fart = sw->dist)) {
                if (fart < fmin) {
                    fmin = fart;
                    min_index = index;
                }
            }
        }
#endif
    }

#ifndef VERSION_JP
    else {
        min = 0x7FFF;
        min_index = -1;

        for (index = 0; index < pcnum; index++) {
            sw = &s0->s1[index];

            if (sw->dist) {
                switch (lttype) {
                case 0:
                    break;
                case 1:
                    art = sw->hp;
                    break;
                case 2:
                    art = sw->level;
                    break;
                }

                if (art < min) {
                    min = art;
                    min_index = index;
                }
            }
        }
    }

    if (min_index < 0) {
        tt = ccSearchNearPerson(this, 3, 0, tParam->viewRange);

        if (tt) {
            targetFlag = 1;
            targetPtr = tt;
        }
    }
#endif
    else {
#ifdef VERSION_JP
        min = 0x7FFF;
        min_index = -1;

        for (index = 0; index < pcnum; index++) {
            sw = &s0->s1[index];

            if (sw->dist) {
                switch (lttype) {
                case 0:
                    break;
                case 1:
                    art = sw->hp;
                    break;
                case 2:
                    art = sw->level;
                    break;
                }

                if (art < min) {
                    min = art;
                    min_index = index;
                }
            }
        }

        if (min_index < 0) {
            tt = ccSearchNearPerson(this, 3, 0, tParam->viewRange);

            if (tt) {
                targetFlag = 1;
                targetPtr = tt;
            }
        }
        else {
            targetFlag = 1;
            tt = cmndPcRoot;

            for (index = 0; index < min_index; index++) {
                tt = tt->cmndLink;
            }

            targetPtr = tt;
        }
#else
        targetFlag = 1;
        tt = cmndPcRoot;

        for (index = 0; index < min_index; index++) {
            tt = tt->cmndLink;
        }

        targetPtr = tt;
#endif
    }

    ccSys->spadAdrs = (upointer)s0;

    if (targetFlag) {
        checkEnemy();
        return 1;
    }
    return 0;
}

unsigned char ccEnemy::selectTarget()
{
    return selectTarget(tParam->targetType);
}

void ccEnemy::actMove(float targetMd, float paramMd, float targetDd, float paramDd, float targetSpd, float paramSpd, float paramReduce)
{
    float rad0;
    float rad1;
    float radS;

    if (paramReduce) {
        rad0 = mdirc[2];

        rad1 = mdirc[2];

        if (paramMd < 0.0f) {
            ccSetRad(&rad1, targetMd, -0.3f);
        }
        else {
            ccSetRad(&rad1, targetMd, 0.3f);
        }

        radS = rad1 - rad0;

        if (radS > 3.1415927f) {
            radS -= 6.2831855f;
        }
        if (radS < -3.1415927f) {
            radS += 6.2831855f;
        }

        if (radS < 0.0f) {
            radS = -radS;
        }
        targetSpd -= targetSpd * (radS / (3.1415927f * paramReduce));

        if (targetSpd < 0.0f) {
            targetSpd = 0.0f;
        }
    }

    if (paramSpd) {
        ccSetDist(&speed, targetSpd, paramSpd);
    }

    if (paramMd) {
        ccSetRad(&mdirc[2], targetMd, paramMd);
    }

    if (paramDd) {
        ccSetRad(&dirc[2], targetDd, paramDd);
    }
}

void ccEnemy::actFollow(float tMd, float pMd, float tSpd, float pSpd, float pRed)
{
    actMove(tMd, pMd, tMd, pMd, tSpd, pSpd, pRed);
}

void ccEnemy::actSlide(float tMd, float pMd, float tSpd, float pSpd, float pRed)
{
    actMove(dirc[2], pMd, tMd, pMd, tSpd, pSpd, pRed);
}

void ccEnemy::actEscape()
{
#ifdef VERSION_JP
    float crisisDirc;
    float crisisSpeed;
    float crisisParam;

    crisisSpeed = maxSpd + ccRandF(0.2f * maxSpd) + 0.2f * maxSpd;
    crisisParam = 0.125f + ccRandF(0.2f);
    crisisDirc = ccPiLimit(3.1415927f + targetDirc);
    actMove(crisisDirc, crisisParam, crisisDirc, crisisParam, crisisSpeed, 0.04f, 1.0f);
#else
    int escType;
    float escReduce;

    if (!raceId) {
        actEscapeX();

        return;
    }

    switch (ccCheckObjectSize(this)) {
    case 4:
        escReduce = 1.0f;
        break;

    case 3:
        escReduce = 0.8f;
        break;

    case 1:
    default:
        escReduce = 0.4f;
        break;
    }

    if (!actCnt) {
        optFlag0 = ccRand() & 1;
        optFlag1 = ccRand() & 1;
    }
    switch (optFlag0) {
    case 0:
        escType = 0;
        break;
    case 1:
        switch (optFlag1) {
        case 0:
            escType = 1;
            break;
        case 1:
            escType = 2;
            break;
        }
        break;
    }

    actEscape(escType, escReduce);
#endif
}

#ifdef VERSION_JP
void ccEnemy::actEscape(float zoom)
#else
// escType selects the damping

void ccEnemy::actEscape(int escType, float escReduce)
#endif
{
    float crisisDirc;
#ifdef VERSION_JP
    float crisisRate;
#endif
    float crisisSpeed;
#ifdef VERSION_JP
    float crisisParam;
    float lp;

    crisisRate = targetDist / tParam->atkRangeA;
    if (crisisRate > 1.0f) {
        crisisRate = 1.0f;
    }
    if (crisisRate < 0.0f) {
        crisisRate = 0.0f;
    }
    crisisRate = 1.0f - crisisRate;
    crisisSpeed = maxSpd + zoom * (maxSpd * crisisRate);

    lp = 1.0f - crisisRate;
    crisisParam = ccRandF(0.2f * lp);
    crisisParam = crisisParam + 0.5f * crisisParam;

    crisisDirc = ccPiLimit(3.1415927f + targetDirc);
    crisisDirc += ccRandF(3.1415927f * lp, 0.31415927f * lp);

    actMove(crisisDirc, crisisParam, crisisDirc, crisisParam, crisisSpeed, crisisRate, 1.0f);
#else
#ifdef VERSION_US
    float crisisRaise;
    float escapeParam;
#else
    float escapeParam;
    float crisisRaise;
#endif
    float lp;

    if (tParam->atkRangeA < 100.0f) {
        crisisRate = 0.8f;
    }

    if (!raceId) {
        actEscapeX();
        return;
    }

    if (mycon->hold) {
        escReduce /= 1.5f;
    }

#ifdef VERSION_US
    crisisRaise = 1.0f;

    escapeParam = 10.0f * crisisRate;
    escapeParam = crisisRaise * (escapeParam * escapeParam) / 100.0f;
    crisisSpeed = maxSpd + maxSpd * escapeParam;
#else
    escapeParam = 1.0f;

    crisisRaise = 10.0f * crisisRate;
    crisisRaise = escapeParam * (crisisRaise * crisisRaise) / 100.0f;
    crisisSpeed = maxSpd + maxSpd * crisisRaise;
#endif

    crisisDirc = ccPiLimit(3.1415927f + targetDirc);

    if (crisisRate < 0.4f) {
        lp = 1.2566371f * (1.0f - crisisRate) + ccRandF(0.31415927f);

        if ((eneRand >> 1) & 1) {
            lp *= -1.0f;
        }
    }
    else if (crisisRate < 0.8f) {
        lp = 1.2566371f * crisisRate;

        if (!((eneRand >> 1) & 1)) {
            lp *= -1.0f;
        }
    }
    else {
        lp = 0.0f;
    }

    crisisDirc = ccPiLimit(crisisDirc + lp);

    switch (escType) {
    case 0:
    default:
#ifdef VERSION_US
#pragma stale_hascall(0, 1)
#endif
        actMove(crisisDirc, crisisRate / 5.0f * escReduce, crisisDirc, 0.1f * escReduce, crisisSpeed, crisisRate / 10.0f * escReduce, escReduce);

        break;

    case 1:
        actMove(crisisDirc, crisisRate / 5.0f * escReduce, targetDirc, 0.05f * escReduce, crisisSpeed, crisisRate / 10.0f * escReduce, escReduce);

        break;

    case 2:
        actSlide(crisisDirc, 0.05f * escReduce, crisisSpeed, crisisRate / 10.0f * escReduce, escReduce);
        break;
    }
#endif
}

#ifndef VERSION_JP
// Escape for raceId 0
void ccEnemy::actEscapeX()
{
    float crisisDirc;
    float crisisSpeed;
#ifdef VERSION_US
    float crisisParam;
    float crisisRaise;
#else
    float crisisRaise;
    float crisisParam;
#endif
    float escapeParam;
    float lp;

    if (actCnt > 60) {
        if (selectAttack()) {
            setAct(6);

#ifdef VERSION_US
#pragma stale_hascall(0, 0, 0, 1)
#endif
            actFollow(targetDirc, 0.3f, 0.0f, 0.3f, 0.0f);
        }
        else {
            setAct(5);
        }

        return;
    }

#ifdef VERSION_US
#pragma stale_hascall(0, 1)
#endif
    escapeParam = 1.1f + ccRandF(0.2f);

#ifdef VERSION_US
    crisisParam = 10.0f * crisisRate;
    crisisParam = escapeParam * (crisisParam * crisisParam) / 100.0f;
    crisisSpeed = maxSpd + maxSpd * crisisParam;
#else
    crisisRaise = 10.0f * crisisRate;
    crisisRaise = escapeParam * (crisisRaise * crisisRaise) / 100.0f;
    crisisSpeed = maxSpd + maxSpd * crisisRaise;
#endif

    crisisDirc = ccPiLimit(3.1415927f + targetDirc);

    if (crisisRate < 0.4f) {
        lp = 1.2566371f * (1.0f - crisisRate) + ccRandF(0.31415927f);

        if ((eneRand >> 1) & 1) {
            lp *= -1.0f;
        }
    }
    else if (crisisRate < 0.8f) {
        lp = 1.2566371f * crisisRate;

        if (!((eneRand >> 1) & 1)) {
            lp *= -1.0f;
        }
    }
    else {
        lp = 0.0f;
    }

    crisisDirc = ccPiLimit(crisisDirc + lp);

#ifdef VERSION_US
    crisisRaise = 0.2f;

#pragma stale_hascall(0, 1)
    actMove(crisisDirc, crisisRaise, crisisDirc, 0.5f, crisisSpeed, crisisRate, 2.0f);
#else
    crisisParam = 0.2f;

    actMove(crisisDirc, crisisParam, crisisDirc, 0.5f, crisisSpeed, crisisRate, 2.0f);
#endif
}
#endif
