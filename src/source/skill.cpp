#line 2 "D:\\usr\\RpgUS\\prog\\source\\skill.cpp"
#include "source/skill.h"
#include "source/timing.h"

#include "source/skillparam.h"
#include "source/common.h"
#include "source/enemy.h"
#include "source/enetable.h"
#include "source/menu.h"
#include "source/camera.h"
#include "source/calc.h"
#include "source/gamectrl.h"
#include "source/mother.h"
#include "source/world_man.h"
#include "source/particle.h"
#include "source/boss.h"
#include "source/player.h"
#include "source/party.h"
#include "source/sndlib.h"
#include "source/effect.h"
#include "source/vector.h"
#include "source/entctrl.h"
#include "source/effect2.h"
#include "source/menuwin.h"
#include "source/personal.h"

#include "system/libccs.h"
#include "system/libccs2.h"
#include "system/libcc3d.h"
#include "system/thread.h"
#include "system/thread_cleanup.h"
#include "system/system.h"

#include "cchalt.h"
#include "math.h"
#include "string.h"
#include "stdlib.h"

int SkillEntryNum;
ccSkill* nowSkillPtr;
ccSkill* SkillEntryTop;
ccSkill* SkillEntryTail;
ccStream* xnote_ccs;
// Unused
ccFileList skillTempFileList;

// Condition durations in frames.
const short REGENE_SP_TIME = CONDITION_TIME(90.0f);
const short REGENE_HP_TIME = CONDITION_TIME(90.0f);
const short SPEED_UP_TIME = CONDITION_TIME(150.0f);
const short ABILITY_UP_TIME = CONDITION_TIME(150.0f);
const short ATTRIBUTE_UP_TIME = CONDITION_TIME(150.0f);
#include "source/condition_time.inc"
#ifdef VERSION_JP
const short ATTRIBUTE_DOWN_TIME = CONDITION_TIME(30.0f);
const short ABILITY_DOWN_TIME = CONDITION_TIME(30.0f);
#else
const short ATTRIBUTE_DOWN_TIME = CONDITION_TIME(15.0f);
const short ABILITY_DOWN_TIME = CONDITION_TIME(15.0f);
const short SLEEP_TIME_E = CONDITION_TIME(15.0f);
const short CONFUSION_TIME_E = CONDITION_TIME(10.0f);
const short CHARM_TIME_E = CONDITION_TIME(10.0f);
const short PARALYSIS_TIME_E = CONDITION_TIME(15.0f);
const short SPEED_DOWN_TIME_E = CONDITION_TIME(30.0f);
const short ATTRIBUTE_DOWN_TIME_E = CONDITION_TIME(30.0f);
const short ABILITY_DOWN_TIME_E = CONDITION_TIME(30.0f);
#endif

void ccThSkill(void* data)
{
    ccTscb* tsm;
    ccSkill* sp;
    ccSkill* np;

    tsm = (ccTscb*)data;
    tsm->name = "SKILL";
    SetDeleteFunc(tsm, ccThSkillDelete, 0);

    SkillEntryTop = 0;
    SkillEntryTail = 0;
    SkillEntryNum = 0;
    xnote_ccs = ccStream::GetCCSAdrs("xnote");
    for (;;) {
        tsm->Breath(1);
        sp = SkillEntryTop;

        while (sp) {
            np = sp->GetNext();
            if (sp->Main()) {
                delete sp;
            }
            sp = np;
        }
    }
}

void ccThSkillDelete(void*)
{
    ccSkill* sp;
    ccSkill* np;

    sp = SkillEntryTop;

    while (sp) {
        np = sp->GetNext();
        delete sp;
        sp = np;
    }
}

int ccSkillCheck(ccChar* cp)
{
    ccSkill* sp;
    ccSkill* np;

    sp = SkillEntryTop;

    while (sp) {
        np = sp->GetNext();

        if (sp->creator == cp && sp->ID && sp->endFlag == 0) {
#ifdef VERSION_JP
            if (TypeOf(cp) & 0x0700000F) {
                if (sp->unwired == 1 || (ccGetSkillParam(sp->ID)->type & 1) ||
                    ((ccGetSkillParam(sp->ID)->type & 2) && plw.pw->actNum == 17) || plw.pw->actNum == 18) {
                    return sp->ID;
                }
            }
#elif defined(VERSION_US)
            if (cp->base->type & 0x0700000F) {
                if (sp->unwired == 1 || (ccGetSkillParam(sp->ID)->type & 1) || ((ccGetSkillParam(sp->ID)->type & 2) && plw.pw->actNum == 17) || plw.pw->actNum == 18) {
                    return sp->ID;
                }
            }
#else
            if (TypeOf(cp) & 0x0700000F) {
                if (sp->ID == cp->skillID) {
                    return sp->ID;
                }
            }
            else {
                return sp->ID;
            }
#endif
        }

        sp = np;
    }

    return 0;
}

int ccSkillCostCheck(ccChar* cp, int id)
{
    return ccSkillCostCheck(cp, ccGetSkillParam(id));
}

int ccSkillCostCheck(ccChar* cp, ccSkillParam* param)
{
    return cp->SP >= param->cost;
}

#ifndef VERSION_JP
#ifndef VERSION_US
int ccSkillCostCheckMax(ccChar* cp, int id)
{
    return ccSkillCostCheckMax(cp, ccGetSkillParam(id));
}

int ccSkillCostCheckMax(ccChar* cp, ccSkillParam* param)
{
    return cp->maxSP >= param->cost;
}
#endif

int ccSkillAttributeCheck(int id)
{
    return ccSkillAttributeCheck(ccGetSkillParam(id));
}

int ccSkillAttributeCheck(ccSkillParam* param)
{
    int result;

    result = -1;

    if (param->type & 4) {
        result = 2;
    }

    if (param->type & 8) {
        result = 3;
    }

    if (param->type & 0x10) {
        result = 4;
    }

    if (param->type & 0x20) {
        result = 5;
    }

    if (param->type & 0x40) {
        result = 6;
    }

    if (param->type & 0x80) {
        result = 7;
    }

    return result;
}
#endif

int ccSkillCostConsume(ccChar* cp, ccSkillParam* param)
{
#if defined(VERSION_KR) || defined(VERSION_PAL)
    if (param->cost > cp->SP) {
        return 0;
    }

    cp->SP = cp->SP - param->cost;
#else
    if (cp->SP < param->cost) {
        return 0;
    }

    cp->SP -= param->cost;
#endif
    return 1;
}

int ccSkillRangeCheck(int id, float dist)
{
    return ccSkillRangeCheck(ccGetSkillParam(id), dist);
}

int ccSkillRangeCheck(ccSkillParam* param, float dist)
{
    if (dist <= param->triggerRange) {
        return 1;
    }

    return 0;
}

int ccSkillRecoveryCheck(int sid)
{
    switch (sid) {
    case 156:
    case 157:
    case 158:
    case 163:
    case 164:
    case 165:
    case 169:
    case 170:
    case 171:
    case 172:
    case 173:
    case 174:
        return 178;

    case 159:
    case 160:
    case 161:
    case 162:
    case 166:
    case 167:
    case 168:
        return 179;

    default:
        return 179;
    }
}

void ccSkillRequest(ccChar* cp, ccChar* tp, int id)
{
    _ccSkillRequest(cp, tp, id, 0);
}

#ifndef VERSION_JP
void ccItemSkillCompel(ccChar* cp, ccChar* tp, int id, int anm)
{
    ccSkill* sp;

    if (id == -1) {
        return;
    }

    sp = _ccSkillRequest(cp, tp, id, anm ? 2 : 1);

    if (sp) {
        sp->successFlag = 1;
    }
}
#endif

void ccItemSkillRequest(ccChar* cp, ccChar* tp, int id, int anm)
{
    if (id == -1) {
        return;
    }

    _ccSkillRequest(cp, tp, id, anm ? 2 : 1);
}

#ifndef VERSION_JP
void ccItemSkillRequestParam(ccChar* cp, ccChar* tp, int id, int param, int anm)
{
    ccSkill* sp;

    if (id == -1) {
        return;
    }

    sp = _ccSkillRequest(cp, tp, id, anm ? 2 : 1);

    if (sp) {
        sp->cParam = param;
    }
}

void ccSkillRequestParam(ccChar* cp, ccChar* tp, int id, int param)
{
    ccSkill* sp;

    sp = _ccSkillRequest(cp, tp, id, 0);

    if (sp) {
        sp->cParam = param;
    }
}
#endif

static inline void SetSP(ccChar* c, short sp)
{
    c->SP = sp;
}

static inline void SetNoteProcess(ccAnm* a, void (*func)(ccAnmNote*))
{
    a->funcNoteProcess = func;
}

ccSkill* _ccSkillRequest(ccChar* cp, ccChar* tp, int id, int type)
{
    ccSkill* sp;
    ccSkill* np;
    int sf;
    int ii;
    char name[20];
#ifndef VERSION_JP
    int atr;
    int adef;
    ccBattleAbility* tbt;
    ccBattleAbility* tbtElm;
#endif
    if (type == 0 || type == 2) {
        sp = SkillEntryTop;
        while (sp) {
            np = sp->GetNext();
            if (sp->creator == cp && sp->ID == 1) {
                cp->skillStatus = 0;
                sp->endFlag = 1;
            }
            sp = np;
        }

        if (type == 0 && id > 1 && !(ccGetSkillParam(id)->type & 0x50000) && id != 178 && id != 179 && id != 180) {
            cp->SP = cp->GetSP() - ccGetSkillParam(id)->cost;
        }
    }

    sp = 0;

    if (id) {
        sp = new ccSkill(id);
        sp->type = type;
        sp->creator = cp;
        sp->target = tp;
        sp->param = ccGetSkillParam(id);
        sceVu0CopyVector(sp->cPos, cp->pos);
        sceVu0CopyVector(sp->cDirc, cp->dirc);
        sp->cHeight = cp->base->height;

#ifdef VERSION_JP
        if (tp) {
            sceVu0CopyVector(sp->tPos, tp->pos);
            sp->tType = tp->base->type;

            if (cp != tp && id != 1 && (ccGetSkillParam(id)->type & 0x30000) && id != 178 && id != 179 && id != 180 && (type == 0 || type == 2)) {
                sf = type == 2 ? 1 : 0;
                effSkillStart(tp, id, sf, 1);
            }
        }
#else
        if (ccCheckTarget(tp)) {
            sceVu0CopyVector(sp->tPos, tp->pos);
#ifndef VERSION_US
            sceVu0CopyVector(sp->tPos0, tp->pos);
#endif
            sp->tType = tp->base->type;

            if (cp != tp && id != 1 && !(ccGetSkillParam(id)->type & 0x30000) && id != 178 && id != 179 && id != 180 && (type == 0 || type == 2)) {
                sf = type == 2 ? 1 : 0;
                effSkillStart(tp, id, sf, 1);
            }
        }
#endif

        sp->skillType = ccGetSkillParam(id)->type;

        if ((sp->skillType & 0x30000) && id != 178 && id != 179 && id != 180) {
            sp->conFlag = 1;
        }

        if (type == 1) {
            effSkillStart(cp, id, 1, 0);
        }
        else {
            sf = type == 2 ? 9 : 1;
            cp->skillID = id;
            cp->skillStatus = sf;
            cp->targetChar = tp;

            if (id >= 6) {
                ccWordsPlay(id, cp);
            }
        }

        sp->unwired = 0;

        if (id < 6 || (sp->skillType & 0x70000)) {
            sp->holdFlag = 0;
        }
        else {
            sp->holdFlag = 1;
        }

        if (type == 0 && (cp->base->type & 5) && xnote_ccs && ccGetSkillParam(id)->filename) {
            sp->nTrack = new ccAnm;

            sp->nCcs = ccStream::GetCCSAdrs(ccGetSkillParam(id)->filename);

            strcpy(name, "ANM_");
            strcat(name, ccGetSkillParam(id)->filename);
            sp->nTrack->SetAnm((ccAnmChunk*)sp->nCcs->GetChunkAdrsF(name, 0), 0);

            SetNoteProcess(sp->nTrack, ccSkillCheckNote);
        }

#ifndef VERSION_JP
        if (id != 1 && !(sp->skillType & 0x70000) && (type == 0 || type == 2) && (cp->base->type & 5) && ccCheckTarget(tp) && (tp->base->type & 0xE0)) {
            if (tp->base->type & 0x60) {
                tbt = &EnemyParamOf(tp)->real.battleAbility;
                tbtElm = &ccGetEnemyParam(tp->base->id)->elm.battleAbility;
                adef = ccGetEnemyParam(tp->base->id)->Exdefense;
            }
            else if (tp->base->type & 0x80) {
                tbt = &BossParamOf(tp)->real.battleAbility;
                tbtElm = &ccGetBossParam(tp->base->id)->elm.battleAbility;
                adef = ccGetBossParam(tp->base->id)->Exdefense;
            }
            else {
                goto end;
            }
            if (adef & 1) {
                if (sp->skillType & 1) {
                    if (tbt->pDef >= tbtElm->pDef) {
                        goto end;
                    }
                }
            }

            if (adef & 2) {
                if (sp->skillType & 2) {
                    if (tbt->mDef >= tbtElm->mDef) {
                        goto end;
                    }
                }
            }

            atr = ccSkillAttributeCheck(ccGetSkillParam(id));

            if (atr != -1) {
                if (atr == tp->CheckCharAttribute(1)) {
                    if ((rand() >> 3) % 100 < 50) {
                        sp->acFlag = 1;
                    }
                }
            }
        }
#endif
    }

#ifndef VERSION_JP
end:
#endif

    return sp;
}

int ccSkillEntryCheck(ccSkill* ptr)
{
    ccSkill* sp;

    sp = SkillEntryTop;

    while (sp) {
        if (sp == ptr) {
            return 1;
        }
        sp = sp->next;
    }

    return 0;
}

ccSkill::ccSkill(int snum)
{
    int i;

    ID = snum;
    next = 0;
    param = 0;
    clump = 0;
    nCcs = 0;
    nTrack = 0;

    type = 0;
    endFlag = 0;
    conFlag = 0;
    unwired = 0;
    holdFlag = 0;
#ifndef VERSION_JP
    successFlag = 0;
    acFlag = 0;
#endif

    level = 0;
    count = 0;
    trigger = 0;
    step = 0;
    effNum = 0;
    atkCnt = 0;
    tempCnt = 0;
    skillType = 0;
    tType = 0;
    cParam = 0;

    ZERO_VECTOR(cPos);
    ZeroVector(cDirc);
    cHeight = 200.0f;
    ZERO_VECTOR(tPos);

    creator = 0;
    target = 0;
    for (i = 0; i < 8; i++) {
        effPtr[i] = 0;
    }

    if (!SkillEntryTop) {
        SkillEntryTop = this;
    }
    if (SkillEntryTail) {
        SkillEntryTail->next = this;
    }
    SkillEntryTail = this;
    SkillEntryNum++;

    m_effElm = 0;
}

ccSkill::~ccSkill()
{
    ccSkill* sp;

    if (nTrack) {
        delete nTrack;
    }

    sp = SkillEntryTop;

    if (sp == this) {
        SkillEntryTop = next;
        if (!next) {
            SkillEntryTail = 0;
        }
    }
    else {
        while (sp->next != this) {
            sp = sp->next;
        }

        sp->next = next;
        if (SkillEntryTail == this) {
            SkillEntryTail = sp;
        }
    }

    SkillEntryNum--;
}

int ccSkill::Main()
{
    int flag;

    if (endFlag) {
        return (char)endFlag;
    }

#ifdef VERSION_JP
    if (creator && (!ccCheckTarget(creator) || creator->condition.dead)) {
#else
    if (creator && (!ccCheckTarget(creator) || (creator->condition.dead != 0 && creator->condition.dead != 1))) {
#endif
        if (ID == 1) {
            creator->skillID = 0;
            creator->skillStatus = 0;
        }
        creator = 0;
    }

    if (creator && ccCheckTarget(creator)) {
        sceVu0CopyVector(cPos, creator->pos);
        sceVu0CopyVector(cDirc, creator->dirc);
    }

    if (type == 0 || type == 2) {
        if ((!ccCheckTarget(creator) || creator->condition.dead) && (ccGetSkillParam(ID)->type & 1)) {
            endFlag = -1;
            return endFlag;
        }
    }

    if (target) {
        if (ccCheckTarget(target)) {
            if (!target->condition.dead || (ccGetSkillParam(ID)->type & 0x4000) || ID == 180 || nTrack || ID == 1) {
                sceVu0CopyVector(tPos, target->pos);
            }
            else {
                endFlag = 1;
                if (creator && (type == 0 || type == 2)) {
                    creator->skillID = 0;
                    creator->skillStatus = 0;
                }
                return endFlag;
            }
        }
        else {
            if (!(ccGetSkillParam(ID)->type & 0x4000) && !nTrack && ID != 1) {
                endFlag = 1;
                if (creator && (type == 0 || type == 2)) {
                    creator->skillID = 0;
                    creator->skillStatus = 0;
                }
                return endFlag;
            }
            target = 0;
        }
    }

    if (nTrack) {
        flag = nTrack->AnimateForward();

        nowSkillPtr = this;

        nTrack->NoteProcess();

        if (flag) {
            if (creator && (type == 0 || type == 2)) {
                creator->skillID = 0;
                creator->skillStatus = 0;
            }
            endFlag = 1;

            holdFlag = 0;
        }
    }

    if (conFlag) {
        ConditionModifySystem();
    }
    else if (ccSkillCheckType(ID) == 0) {
        if (ID == 1) {
            if (creator && ccCheckTarget(creator) && endFlag == 1) {
                creator->skillID = 0;
                creator->skillStatus = 0;
            }
        }
        else {
            if (creator && ccCheckTarget(creator) && (creator->base->type & 0x20)) {
                endFlag = 1;
            }

            if (count >= 450) {
                if (creator && ccCheckTarget(creator)) {
                    creator->skillID = 0;
                    creator->skillStatus = 0;
                }
                endFlag = 1;

                holdFlag = 0;
            }
        }
    }
    else if (skillType & 2) {
        switch (ID) {
        case 0x96:
        case 0x97:
        case 0x98:
        case 0x99:
        case 0x9A:
        case 0x9B:
        case 0x127:

            HealingSystem();
            break;
        case 0xB2:
        case 0xB3:
        case 0xB4:

            RecoverySystem();
            break;
        case 0xC5:
        case 0xC6:
        case 0xC7:
        case 0xC8:
        case 0xD1:
        case 0xD2:
        case 0xD3:
        case 0xD4:
        case 0xE5:
        case 0xE6:
        case 0xE7:
        case 0xE8:
        case 0xF1:
        case 0xF2:
        case 0xF3:
        case 0xF4:
        case 0x105:
        case 0x106:
        case 0x107:
        case 0x108:

            TornadoSystem();
            break;
        case 0xC1:
        case 0xC2:
        case 0xC3:
        case 0xC4:
        case 0xE1:
        case 0xE2:
        case 0xE3:
        case 0xE4:
        case 0x101:
        case 0x102:
        case 0x103:
        case 0x104:
        case 0x111:
        case 0x112:
        case 0x113:
        case 0x114:

            FallSystem();
            break;
        case 0xD5:
        case 0xD6:
        case 0xD7:
        case 0xD8:
        case 0xE9:
        case 0xEA:
        case 0xEB:
        case 0xEC:
        case 0xF5:
        case 0xF6:
        case 0xF7:
        case 0xF8:
        case 0x109:
        case 0x10A:
        case 0x10B:
        case 0x10C:
        case 0x115:
        case 0x116:
        case 0x117:
        case 0x118:

            ConvergenceSystem();
            break;
        case 0xC9:
        case 0xCA:
        case 0xCB:
        case 0xCC:
        case 0xD9:
        case 0xDA:
        case 0xDB:
        case 0xDC:
        case 0xF9:
        case 0xFA:
        case 0xFB:
        case 0xFC:
        case 0x119:
        case 0x11A:
        case 0x11B:
        case 0x11C:

            UpheavalSystem();
            break;
        case 0xCD:
        case 0xCE:
        case 0xCF:
        case 0xD0:
        case 0xDD:
        case 0xDE:
        case 0xDF:
        case 0xE0:
        case 0xED:
        case 0xEE:
        case 0xEF:
        case 0xF0:
        case 0xFD:
        case 0xFE:
        case 0xFF:
        case 0x100:
        case 0x10D:
        case 0x10E:
        case 0x10F:
        case 0x110:
        case 0x11D:
        case 0x11E:
        case 0x11F:
        case 0x120:
#ifndef VERSION_JP
        case 0x121:
        case 0x122:
#endif
        case 0x123:
        case 0x124:
        case 0x125:
        case 0x126:

            SummonsSystem();
            break;
        default:

            if (creator && ccCheckTarget(creator) && (type == 0 || type == 2) && (creator->base->type & 5)) {
                creator->skillID = 0;
                creator->skillStatus = 0;
            }

            endFlag = 1;
            break;
        }
    }

#ifdef VERSION_JP
    else if (ID) {
        endFlag = 1;
    }

    if (target && holdFlag) {
        if (ccCheckTarget(target)) {
            ccSkillHold(creator, target, ID);
        }
        else {
            ccSkillHold(creator, tPos, tType, ID);
        }
    }
#else
#ifdef VERSION_US
    else if (ID) {
        endFlag = 1;
    }
#else
    else {
        // FAKEMATCH: a switch gives this body the aligned label retail has
        switch (ID) {
        case 0:
            break;
        default:
            endFlag = 1;
            break;
        }
    }
#endif

    if (holdFlag) {
        if (ccCheckTarget(target)) {
            ccSkillHold(creator, target, ID);
        }
        else {
            ccSkillHold(creator, tPos, tType, ID);
        }
    }
#endif

    count++;

    return endFlag;
}

void ccSkill::NoteEventAffect(unsigned int a)
{
    short p1;
    short p2;
    short p3;

    switch (a) {
    case 1:
    case 3:

        if (ccCheckTarget(target) && !target->condition.dead) {
#ifdef VERSION_JP
            ccSkillDamage(creator, target, ID);
#else
            ccSkillDamage(creator, target, acFlag, ID);
#endif
        }
        else {
            ccSkillDamage(creator, tPos, tType, ID);
        }

        break;
    case 2:
    case 4:
        p3 = 0;
        p2 = 0;
        p1 = 1;
        if (ccCheckTarget(target)) {
            target->EntryAffect(creator, a, p1, p2, p3);
        }
        break;
    case 5:

        holdFlag = 1;
        break;
    case 6:

        holdFlag = 0;
        break;
    }
}

static inline void SpcSeOn(ccChar* ch, unsigned int param)
{
    if (ch->base->type & 7) {
        ccSeSetParamSPC(param, ch);
    }
}

void ccSkill::CheckNote(ccAnmNote* note)
{
    int atr;

    atr = ccGetSkillParam(ID)->type & 0xFC;
    switch (note->event) {
    case 0x8002:
        effPhysicalSkillHitShockWave(tPos, atr);
        break;
    case 0x8003:
        break;
    case 0x8005:
        NoteEventAffect(note->param);
        break;
    case 1:
    case 2:
        SpcSeOn(creator, note->param);
        break;
    }
}

void ccSkillCheckNote(ccAnmNote* note)
{
    nowSkillPtr->CheckNote(note);
}

int ccSkillCheckTypeAttribute(int type)
{
    int result;

    result = 0;

    if (type & 4) {
        return 2;
    }
    if (type & 8) {
        return 3;
    }
    if (type & 0x10) {
        return 4;
    }
    if (type & 0x20) {
        return 5;
    }
    if (type & 0x40) {
        return 6;
    }
    if (type & 0x80) {
        result = 7;
    }

    return result;
}

int ccSkillCheckType(int id)
{
    if (id == 1) {
        return 0;
    }
    return _ccSkillCheckType(ccGetSkillParam(id)->type);
}

int ccSkillCheckType(ccSkillParam* param)
{
    if (param == ccGetSkillParam(1)) {
        return 0;
    }
    return _ccSkillCheckType(param->type);
}

int _ccSkillCheckType(int type)
{
    if (type & 1) {
        return type & 0x1C00 ? 0 : -1;
    }

    if (type & 2) {
        if (type & 0x40000) {
            return 3;
        }

        if (type & 0x10000) {
            return 2;
        }

        return type & 0x20000 ? -2 : 1;
    }

    return -1;
}

int ccGetArmsEffectAttribute(int a)
{
    int n;

    switch (a) {
    case 2:
        n = 40;
        break;
    case 3:

        n = 41;
        break;
    case 4:

        n = 42;
        break;
    case 5:

        n = 43;
        break;
    case 6:

        n = 44;
        break;
    case 7:

        n = 45;
        break;
    default:

        n = 0;
        break;
    }
    return n;
}

#ifdef VERSION_JP
int ccSkillDamage(ccChar* attacker, ccChar* target, int skillID)
{
    return ccSkillDamage(attacker, target, ccGetSkillParam(skillID));
}
#else
int ccSkillDamage(ccChar* attacker, ccChar* target, ccSkill* sp)
{
    if (!ccSkillEntryCheck(sp)) {
        return 0;
    }

    return ccSkillDamage(attacker, target, sp->param, sp->acFlag, sp->GetID());
}

int ccSkillDamage(ccChar* attacker, ccChar* target, ccSkillParam* skillParam, int skillID)
{
    short acFlag = 0;

    return ccSkillDamage(attacker, target, skillParam, acFlag, skillID);
}

int ccSkillDamage(ccChar* attacker, ccChar* target, short& acFlag, int skillID)
{
    return ccSkillDamage(attacker, target, ccGetSkillParam(skillID), acFlag, skillID);
}
#endif

static inline void CopyCharPosP(float* d, ccChar* c)
{
    sceVu0CopyVector(d, c->posP);
}

inline float DistXY(float* v, ccCharBaseParam* b)
{
    return sqrtf(sceVu0InnerProduct(v, v)) - b->width;
}

#ifdef VERSION_JP
int ccSkillDamage(ccChar* attacker, ccChar* target, ccSkillParam* skillParam)
#else
// FAKEMATCH: the single-target result is written through a reference
static inline void SetSingleSkillHit(int& count)
{
    count = 1;
}

int ccSkillDamage(ccChar* attacker, ccChar* target, ccSkillParam* skillParam, short& acFlag, int sid)
#endif
{
    struct S {
        float dist;
        sceVu0FVECTOR pos0;
        sceVu0FVECTOR pos1;
    };

    S* s = static_cast<S*>(ccSpadAlloc(sizeof(S)));
    ccChar* cmnd;
    int tType;
    int rType;
#ifdef VERSION_JP
    int result = 0;
    int halfDmgFlag;
#else
    int result = 0, halfDmgFlag, hitRate = -1;
#endif
    float range;
#ifndef VERSION_JP
    float dmgRate;
#endif
    short damage;

#ifdef VERSION_JP
    if (!ccCheckTarget(attacker) || attacker->condition.dead || !ccCheckTarget(target) || target->condition.dead) {
        ccSys->spadAdrs = (upointer)s;
        return 0;
    }
#elif defined(VERSION_US)
    if (!ccCheckTarget(attacker) || (attacker->condition.dead != 0 && attacker->condition.dead != 1) || !ccCheckTarget(target) || target->condition.dead) {
        ccSys->spadAdrs = (upointer)s;
        return 0;
    }
#else
    if (!ccCheckTarget(attacker) || (attacker->condition.dead != 0 && attacker->condition.dead != 1) || !ccCheckTarget(target)) {
        ccSys->spadAdrs = (upointer)s;
        return 0;
    }
#endif

    halfDmgFlag = skillParam->type & 0x8000;
    rType = skillParam->type & 0x2000;
    tType = target->GetType();
    range = skillParam->targetRange;

    if (!(range <= 0.0f)) {
        if (rType) {
            CopyCharPosP(s->pos0, attacker);
        }
        else {
            CopyCharPosP(s->pos0, target);
        }

        if (tType & 6) {
            cmnd = cmndPcRoot;
        }
        else if (tType & 0xE0) {
            cmnd = cmndEneRoot;
#if defined(VERSION_KR) || defined(VERSION_PAL)
            tType = 0xE0;
#endif
        }
        else {
#ifndef VERSION_JP
            ccSys->spadAdrs = (upointer)s;
#endif
            return 0;
        }

        while (cmnd) {
            if (tType & cmnd->base->type) {
                if (!cmnd->condition.dead) {
                    CopyCharPosP(s->pos1, cmnd);
                    sceVu0SubVector(s->pos1, s->pos1, s->pos0);
                    s->pos1[2] = 0.0f;
                    s->pos1[3] = 1.0f;

                    s->dist = DistXY(s->pos1, cmnd->base);

                    if (s->dist <= range) {
#ifdef VERSION_JP
                        damage = attacker->CalcBattleDamage(cmnd, skillParam, -1);
                        if (halfDmgFlag && target != cmnd) {
                            damage *= 0.5f;
                        }
                        cmnd->EntryAffect(attacker, 1, damage, 0, 0);
#else
                        if (target == cmnd && acFlag == 1) {
                            ccParticleAttributeCritical(target);

                            if (attacker->base->id) {
                                ((ccSpcChar*)attacker)->ai->ChatMessageAttributeCritical();
                            }

                            hitRate = 100;
                            acFlag = -1;
                        }

                        if (acFlag && target == cmnd) {
                            dmgRate = 2.0f;
                        }
                        else if (halfDmgFlag && target != cmnd) {
                            dmgRate = 0.5f;
                        }
                        else {
                            dmgRate = 1.0f;
                        }

                        damage = attacker->CalcBattleDamage(cmnd, skillParam, dmgRate, hitRate);

                        cmnd->EntryAffect(attacker, 1, damage, sid, 0);

                        if (target == cmnd && (attacker->base->type & 6) && attacker->base->id) {
                            if (((ccSpcChar*)attacker)->partyFlag) {
                                if (((ccSpcChar*)attacker)->ai && (target->base->type & 0xE0)) {
                                    ((ccSpcChar*)attacker)->ai->ChatMessageAttack(target, damage, sid);
                                }
                            }
                        }
#endif

                        result++;
                    }
                }
            }

            cmnd = cmnd->GetCmndLink();
        }
    }

#ifdef VERSION_JP
    else {
        damage = attacker->CalcBattleDamage(target, skillParam, -1);
        target->EntryAffect(attacker, 1, damage, 0, 0);
        result = 1;
    }
#elif defined(VERSION_US)
    else {
        if (acFlag == 1) {
            ccParticleAttributeCritical(target);

            if (attacker->base->id) {
                ((ccSpcChar*)attacker)->ai->ChatMessageAttributeCritical();
            }

            hitRate = 100;
            acFlag = -1;
        }

        damage = attacker->CalcBattleDamage(target, skillParam, acFlag ? 2.0f : 1.0f, hitRate);

        target->EntryAffect(attacker, 1, damage, sid, 0);

        if ((attacker->base->type & 6) && attacker->base->id) {
            if (((ccSpcChar*)attacker)->partyFlag) {
                if (((ccSpcChar*)attacker)->ai && (target->base->type & 0xE0)) {
                    ((ccSpcChar*)attacker)->ai->ChatMessageAttack(target, damage, sid);
                }
            }
        }

        SetSingleSkillHit(result);
    }
#else
    else if (!target->condition.dead) {
        if (acFlag == 1) {
            ccParticleAttributeCritical(target);

            if (attacker->base->id) {
                ((ccSpcChar*)attacker)->ai->ChatMessageAttributeCritical();
            }

            hitRate = 100;
            acFlag = -1;
        }

        damage = attacker->CalcBattleDamage(target, skillParam, acFlag ? 2.0f : 1.0f, hitRate);

        target->EntryAffect(attacker, 1, damage, sid, 0);

        if ((attacker->base->type & 6) && attacker->base->id) {
            if (((ccSpcChar*)attacker)->partyFlag) {
                if (((ccSpcChar*)attacker)->ai && (target->base->type & 0xE0)) {
                    ((ccSpcChar*)attacker)->ai->ChatMessageAttack(target, damage, sid);
                }
            }
        }

        SetSingleSkillHit(result);
    }
#endif

    ccSys->spadAdrs = (upointer)s;

    return result;
}

int ccSkillDamage(ccChar* attacker, float* tPos, int tType, int skillID)
{
#ifdef VERSION_JP
    return ccSkillDamage(attacker, tPos, tType, ccGetSkillParam(skillID));
#else
    return ccSkillDamage(attacker, tPos, tType, ccGetSkillParam(skillID), skillID);
#endif
}

#ifdef VERSION_JP
int ccSkillDamage(ccChar* attacker, float* tPos, int tType, ccSkillParam* skillParam)
#else
int ccSkillDamage(ccChar* attacker, float* tPos, int tType, ccSkillParam* skillParam, int sid)
#endif
{
    struct S {
        float dist;
        sceVu0FVECTOR pos0;
        sceVu0FVECTOR pos1;
    };
    S* s;
    ccChar* cmnd;
    int rType;
    int result;
    int halfDmgFlag;
    float range;
    short damage;
    s = (S*)ccSpadAlloc(sizeof(S));

    result = 0;

#ifdef VERSION_JP
    if (!ccCheckTarget(attacker) || attacker->condition.dead) {
        ccSys->spadAdrs = (upointer)s;
        return 0;
    }
#else
    if (!ccCheckTarget(attacker) || (attacker->condition.dead != 0 && attacker->condition.dead != 1)) {
        ccSys->spadAdrs = (upointer)s;
        return 0;
    }
#endif

    halfDmgFlag = skillParam->type & 0x8000;
    rType = skillParam->type & 0x2000;
    range = skillParam->targetRange;

    if (!(range <= 0.0f)) {
        if (rType) {
            CopyCharPosP(s->pos0, attacker);
        }
        else {
            ccTransPosW2P(s->pos0, tPos);
        }

        if (tType & 6) {
            cmnd = cmndPcRoot;
        }
        else if (tType & 0xE0) {
            cmnd = cmndEneRoot;
#if defined(VERSION_KR) || defined(VERSION_PAL)
            tType = 0xE0;
#endif
        }
        else {
#ifndef VERSION_JP
            ccSys->spadAdrs = (upointer)s;
#endif
            return 0;
        }

        while (cmnd) {
            if (tType & cmnd->base->type) {
                if (!cmnd->condition.dead) {
                    CopyCharPosP(s->pos1, cmnd);
                    sceVu0SubVector(s->pos1, s->pos1, s->pos0);
                    s->pos1[2] = 0.0f;
                    s->pos1[3] = 1.0f;

                    s->dist = DistXY(s->pos1, cmnd->GetBaseParam());

                    if (s->dist <= range) {
#ifdef VERSION_JP
                        damage = attacker->CalcBattleDamage(cmnd, skillParam, -1);
                        if (halfDmgFlag) {
                            damage *= 0.5f;
                        }
                        cmnd->EntryAffect(attacker, 1, damage, 0, 0);
#else
                        damage = attacker->CalcBattleDamage(cmnd, skillParam, halfDmgFlag ? 0.5f : 1.0f, -1);

                        cmnd->EntryAffect(attacker, 1, damage, sid, 0);
#endif

                        result++;
                    }
                }
            }

            cmnd = cmnd->GetCmndLink();
        }
    }

#ifndef VERSION_JP
    else {
        result = 0;
    }
#endif

    ccSys->spadAdrs = (upointer)s;

    return result;
}

#ifdef VERSION_JP
static inline int ccSkillDamage2(ccChar* attacker, ccChar* target, float* tPos, int tType, int skillID)
{
    return ccSkillDamage2(attacker, target, tPos, tType, ccGetSkillParam(skillID));
}

int ccSkillDamage2(ccChar* attacker, ccChar* target, float* tPos, int tType, ccSkillParam* skillParam)
#else
int ccSkillDamage2(ccChar* attacker, ccChar* target, float* tPos, int tType, short& acFlag, int skillID)
{
    return ccSkillDamage2(attacker, target, tPos, tType, ccGetSkillParam(skillID), acFlag, skillID);
}

int ccSkillDamage2(ccChar* attacker, ccChar* target, float* tPos, int tType, ccSkillParam* skillParam, short& acFlag, int sid)
#endif
{
    struct S {
        float dist;
        sceVu0FVECTOR pos0;
        sceVu0FVECTOR pos1;
    };

#ifdef VERSION_JP
    S* s;
#else
    S* s = static_cast<S*>(ccSpadAlloc(sizeof(S)));
#endif
    ccChar* cmnd;
    int rType;
#ifdef VERSION_JP
    int result;
    int halfDmgFlag;
#else
    int result = 0, halfDmgFlag, hitRate = -1;
#endif
    float range;
#ifndef VERSION_JP
    float dmgRate;
#endif
    short damage;

#ifdef VERSION_JP
    s = (S*)ccSpadAlloc(sizeof(S));

    result = 0;

    if (!ccCheckTarget(attacker) || attacker->condition.dead) {
        ccSys->spadAdrs = (upointer)s;
        return 0;
    }
#else
    if (!ccCheckTarget(attacker) || (attacker->condition.dead != 0 && attacker->condition.dead != 1)) {
        ccSys->spadAdrs = (upointer)s;
        return 0;
    }
#endif

    halfDmgFlag = skillParam->type & 0x8000;
    rType = skillParam->type & 0x2000;
    range = skillParam->targetRange;

    if (!(range <= 0.0f)) {
        if (rType) {
            CopyCharPosP(s->pos0, attacker);
        }
        else {
            ccTransPosW2P(s->pos0, tPos);
        }

        if (tType & 6) {
            cmnd = cmndPcRoot;
        }
        else if (tType & 0xE0) {
            cmnd = cmndEneRoot;
#if defined(VERSION_KR) || defined(VERSION_PAL)
            tType = 0xE0;
#endif
        }
        else {
#ifndef VERSION_JP
            ccSys->spadAdrs = (upointer)s;
#endif
            return 0;
        }

        while (cmnd) {
            if (tType & cmnd->base->type) {
                if (!cmnd->condition.dead) {
                    CopyCharPosP(s->pos1, cmnd);
                    sceVu0SubVector(s->pos1, s->pos1, s->pos0);
                    s->pos1[2] = 0.0f;
                    s->pos1[3] = 1.0f;

#ifdef VERSION_JP
                    s->dist = DistXY(s->pos1, cmnd->GetBaseParam());
#else
                    s->dist = DistXY(s->pos1, cmnd->base);
#endif

                    if (s->dist <= range) {
#ifdef VERSION_JP
                        damage = attacker->CalcBattleDamage(cmnd, skillParam, -1);
                        if (cmnd != target && halfDmgFlag) {
                            damage *= 0.5f;
                        }
                        cmnd->EntryAffect(attacker, 1, damage, 0, 0);
#else
                        if (target == cmnd && ccCheckTarget(target) && acFlag == 1) {
                            ccParticleAttributeCritical(target);

                            if (attacker->base->id) {
                                ((ccSpcChar*)attacker)->ai->ChatMessageAttributeCritical();
                            }

                            hitRate = 100;
                            acFlag = -1;
                        }

                        if (acFlag && target == cmnd) {
                            dmgRate = 2.0f;
                        }
                        else if (halfDmgFlag && target != cmnd) {
                            dmgRate = 0.5f;
                        }
                        else {
                            dmgRate = 1.0f;
                        }

                        damage = attacker->CalcBattleDamage(cmnd, skillParam, dmgRate, hitRate);

                        cmnd->EntryAffect(attacker, 1, damage, sid, 0);

                        if (target == cmnd && (attacker->base->type & 6) && attacker->base->id) {
                            if (((ccSpcChar*)attacker)->partyFlag) {
                                if (((ccSpcChar*)attacker)->ai && (target->base->type & 0xE0)) {
                                    ((ccSpcChar*)attacker)->ai->ChatMessageAttack(target, damage, sid);
                                }
                            }
                        }
#endif

                        result++;
                    }
                }
            }

            cmnd = cmnd->GetCmndLink();
        }
    }

#ifndef VERSION_JP
    else if (ccCheckTarget(target)) {
        if (acFlag == 1) {
            ccParticleAttributeCritical(target);

            if (attacker->base->id) {
                ((ccSpcChar*)attacker)->ai->ChatMessageAttributeCritical();
            }

            hitRate = 100;
            acFlag = -1;
        }

        damage = attacker->CalcBattleDamage(target, skillParam, acFlag ? 2.0f : 1.0f, hitRate);

        target->EntryAffect(attacker, 1, damage, sid, 0);

        if ((attacker->base->type & 6) && attacker->base->id) {
            if (((ccSpcChar*)attacker)->partyFlag) {
                if (((ccSpcChar*)attacker)->ai && (target->base->type & 0xE0)) {
                    ((ccSpcChar*)attacker)->ai->ChatMessageAttack(target, damage, sid);
                }
            }
        }

        SetSingleSkillHit(result);
    }
#endif

    ccSys->spadAdrs = (upointer)s;

    return result;
}

int ccSkillRecovery(ccChar* creator, ccChar* target, int id, int param)
{
    struct S {
        float dist;
        sceVu0FVECTOR pos0;
        sceVu0FVECTOR pos1;
    };
    S* s;
    ccChar* cmnd;
    ccSkillParam* skillParam;
    int recovery;
    int rType;
    int tType;
    int result;
    float range;
    s = (S*)ccSpadAlloc(sizeof(S));

    result = 0;

    if (!creator || !ccCheckTarget(creator) || creator->condition.dead) {
        ccSys->spadAdrs = (upointer)s;
        return 0;
    }

    skillParam = ccGetSkillParam(id);
    tType = creator->GetType();

    rType = skillParam->type & 0x2000;
    range = skillParam->targetRange;

    if (!(range <= 0.0f)) {
        if (rType) {
            CopyCharPosP(s->pos0, creator);
        }
        else {
            CopyCharPosP(s->pos0, target);
        }

        if (tType & 6) {
            cmnd = cmndPcRoot;
        }
        else if (tType & 0xE0) {
            cmnd = cmndEneRoot;
        }
        else {
#ifndef VERSION_JP
            ccSys->spadAdrs = (upointer)s;
#endif
            return 0;
        }

        while (cmnd) {
            if (tType & cmnd->base->type) {
                if (!cmnd->condition.dead) {
                    CopyCharPosP(s->pos1, cmnd);
                    sceVu0SubVector(s->pos1, s->pos1, s->pos0);
                    s->pos1[2] = 0.0f;
                    s->pos1[3] = 1.0f;

                    s->dist = DistXY(s->pos1, cmnd->base);

                    if (s->dist <= range) {
                        switch (id) {
                        case 150:
                        case 153:
                            recovery = 150;
                            break;
                        case 151:

                        case 154:
                            recovery = 400;
                            break;
                        case 152:

                        case 155:
                            recovery = cmnd->maxHP;
                            break;

                        case 295:
                            recovery = param;
                            break;
                        }

                        cmnd->EntryAffect(creator, 7, recovery, 0, 0);

                        effHealSkill(cmnd, id);

                        result++;
                    }
                }
            }

            cmnd = cmnd->GetCmndLink();
        }
    }
    else {
        switch (id) {
        case 150:
        case 153:
            recovery = 150;
            break;
        case 151:
        case 154:

            recovery = 400;
            break;
        case 152:
        case 155:

            recovery = target->maxHP;
            break;
        case 295:

            recovery = param;
            break;
        }

        target->EntryAffect(creator, 7, recovery, 0, 0);

        effHealSkill(target, id);

        result = 1;
    }

    ccSys->spadAdrs = (upointer)s;

    return result;
}

int ccSkillRecovery(ccChar* creator, float* tPos, int id, int param)
{
    struct S {
        float dist;
        sceVu0FVECTOR pos0;
        sceVu0FVECTOR pos1;
    };
    S* s;
    ccChar* cmnd;
    ccSkillParam* skillParam;
    int recovery;
    int rType;
    int tType;
    int result;
    float range;
    s = (S*)ccSpadAlloc(sizeof(S));

    result = 0;

    if (!creator || !ccCheckTarget(creator) || creator->condition.dead) {
        ccSys->spadAdrs = (upointer)s;
        return 0;
    }

    skillParam = ccGetSkillParam(id);
    tType = creator->GetType();
    rType = skillParam->type & 0x2000;
    range = skillParam->targetRange;

    if (!(range <= 0.0f)) {
        if (rType) {
            CopyCharPosP(s->pos0, creator);
        }
        else {
            ccTransPosW2P(s->pos0, tPos);
        }

        if (tType & 6) {
            cmnd = cmndPcRoot;
        }
        else if (tType & 0xE0) {
            cmnd = cmndEneRoot;
        }
        else {
#ifndef VERSION_JP
            ccSys->spadAdrs = (upointer)s;
#endif
            return 0;
        }

        while (cmnd) {
            if (tType & cmnd->base->type) {
                if (!cmnd->condition.dead) {
                    CopyCharPosP(s->pos1, cmnd);
                    sceVu0SubVector(s->pos1, s->pos1, s->pos0);
                    s->pos1[2] = 0.0f;
                    s->pos1[3] = 1.0f;

                    s->dist = DistXY(s->pos1, cmnd->base);

                    if (s->dist <= range) {
                        switch (id) {
                        case 150:
                        case 153:
                            recovery = 150;
                            break;
                        case 151:

                        case 154:
                            recovery = 400;
                            break;
                        case 152:

                        case 155:
                            recovery = cmnd->maxHP;
                            break;

                        case 295:
                            recovery = param;
                            break;
                        }

                        cmnd->EntryAffect(creator, 7, recovery, 0, 0);

                        effHealSkill(cmnd, id);

                        result++;
                    }
                }
            }

            cmnd = cmnd->GetCmndLink();
        }
    }

#if defined(VERSION_KR) || defined(VERSION_PAL)
    else {
        result = 0;
    }
#endif

    ccSys->spadAdrs = (upointer)s;

    return result;
}

int ccSkillHold(ccChar* attacker, ccChar* target, int skillID)
{
    return ccSkillHold(attacker, target, ccGetSkillParam(skillID));
}

int ccSkillHold(ccChar* attacker, ccChar* target, ccSkillParam* skillParam)
{
    struct S {
        float dist;
        sceVu0FVECTOR pos0;
        sceVu0FVECTOR pos1;
    };
    S* s;
    ccChar* cmnd;
    int tType;
    int rType;
    int result;
    float range;
    s = (S*)ccSpadAlloc(sizeof(S));

    result = 0;

    rType = skillParam->type & 0x2000;
    tType = TypeOf(target);
    range = skillParam->targetRange;

    if (!(range <= 0.0f)) {
        if (rType) {
            CopyCharPosP(s->pos0, attacker);
        }
        else {
            CopyCharPosP(s->pos0, target);
        }

        if (tType & 6) {
            cmnd = cmndPcRoot;
        }
        else if (tType & 0xE0) {
            cmnd = cmndEneRoot;
#if defined(VERSION_KR) || defined(VERSION_PAL)
            tType = 0xE0;
#endif
        }
        else {
#ifndef VERSION_JP
            ccSys->spadAdrs = (upointer)s;
#endif
            return 0;
        }

        while (cmnd) {
            if (tType & cmnd->base->type) {
                if (!cmnd->condition.dead) {
                    CopyCharPosP(s->pos1, cmnd);
                    sceVu0SubVector(s->pos1, s->pos1, s->pos0);
                    s->pos1[2] = 0.0f;
                    s->pos1[3] = 1.0f;

                    s->dist = DistXY(s->pos1, cmnd->base);

                    if (s->dist <= range) {
                        cmnd->EntryAffect(attacker, 5, 0, 0, 0);

                        result++;
                    }
                }
            }

            cmnd = cmnd->GetCmndLink();
        }
    }
    else {
        target->EntryAffect(attacker, 5, 0, 0, 0);

        result = 1;
    }

    ccSys->spadAdrs = (upointer)s;

    return result;
}

int ccSkillHold(ccChar* caster, float* tPos, int tType, int skillID)
{
    return ccSkillHold(caster, tPos, tType, ccGetSkillParam(skillID));
}

int ccSkillHold(ccChar* caster, float* tPos, int tType, ccSkillParam* skillParam)
{
    struct S {
        float dist;
        sceVu0FVECTOR pos0;
        sceVu0FVECTOR pos1;
    };
    S* s;
    ccChar* cmnd;
    int rType;
    int result;
    float range;
    s = (S*)ccSpadAlloc(sizeof(S));

    result = 0;

    rType = skillParam->type & 0x2000;
    range = skillParam->targetRange;

    if (!(range <= 0.0f)) {
        if (rType) {
            CopyCharPosP(s->pos0, caster);
        }
        else {
            ccTransPosW2P(s->pos0, tPos);
        }

        if (tType & 6) {
            cmnd = cmndPcRoot;
        }
        else if (tType & 0xE0) {
            cmnd = cmndEneRoot;
#if defined(VERSION_KR) || defined(VERSION_PAL)
            tType = 0xE0;
#endif
        }
        else {
#ifndef VERSION_JP
            ccSys->spadAdrs = (upointer)s;
#endif
            return 0;
        }

        while (cmnd) {
            if (tType & cmnd->base->type) {
                if (!cmnd->condition.dead) {
                    CopyCharPosP(s->pos1, cmnd);
                    sceVu0SubVector(s->pos1, s->pos1, s->pos0);
                    s->pos1[2] = 0.0f;
                    s->pos1[3] = 1.0f;

                    s->dist = DistXY(s->pos1, cmnd->base);

                    if (s->dist <= range) {
                        cmnd->EntryAffect(caster, 5, 0, 0, 0);

                        result++;
                    }
                }
            }

            cmnd = cmnd->GetCmndLink();
        }
    }

#if defined(VERSION_KR) || defined(VERSION_PAL)
    else {
        result = 0;
    }
#endif

    ccSys->spadAdrs = (upointer)s;

    return result;
}

#ifdef VERSION_JP
int ccSkillModifyCondition(ccChar* caster, ccChar* target, int skillID, int item)
#else
int ccSkillModifyCondition(ccChar* caster, ccChar* target, int skillID, int item, int successFlag)
#endif
{
    struct S {
        float dist;
        sceVu0FVECTOR pos0;
        sceVu0FVECTOR pos1;
    };
    S* s;
    ccChar* cmnd;
    int tType;
    int result;
    int eType;
    float range;
    s = (S*)ccSpadAlloc(sizeof(S));

    result = 0;

#ifdef VERSION_JP
    if (!ccCheckTarget(target) || target->condition.dead) {
        ccSys->spadAdrs = (upointer)s;
        return 0;
    }
#endif

    tType = TypeOf(target);
    range = ccGetSkillParam(skillID)->targetRange;

    eType = item == 2 ? 1 : 0;

    if (!(range <= 0.0f)) {
        CopyCharPosP(s->pos0, target);

        if (tType & 6) {
            cmnd = cmndPcRoot;
        }
        else if (tType & 0xE0) {
            cmnd = cmndEneRoot;
#if defined(VERSION_KR) || defined(VERSION_PAL)
            tType = 0xE0;
#endif
        }
        else {
#ifndef VERSION_JP
            ccSys->spadAdrs = (upointer)s;
#endif
            return 0;
        }

        while (cmnd) {
            if (tType & cmnd->base->type) {
                if (!cmnd->condition.dead) {
                    CopyCharPosP(s->pos1, cmnd);
                    sceVu0SubVector(s->pos1, s->pos1, s->pos0);
                    s->pos1[2] = 0.0f;
                    s->pos1[3] = 1.0f;

                    s->dist = DistXY(s->pos1, cmnd->GetBaseParam());

                    if (s->dist <= range) {
#ifndef VERSION_JP
                        if (successFlag) {
                            goto applyAreaCondition;
                        }
#endif

                        if (item == 1 && (skillID == 156 || skillID == 162)) {
                            goto applyAreaCondition;
                        }

                        if (ccCheckConditionSkillSuccess(cmnd, skillID)) {
                        applyAreaCondition:

                            _ccSkillModifyCondition(caster, cmnd, skillID);

                            effSkillStart(cmnd, skillID, eType, 1);

                            result++;
                        }
                        else {
                            sceVu0CopyVector(s->pos1, cmnd->pos);
#ifdef VERSION_JP
                            ccEntryFlyFontNum(2, -1, s->pos1, 1.4f, 1.5f, -20);
#else
                            ccEntryFlyFontNew(2, -1, s->pos1, cmnd, 1.0f, 1.0f);
#endif
                        }
                    }
                }
            }

            cmnd = cmnd->GetCmndLink();
        }
    }
    else {
#ifndef VERSION_JP
        if (successFlag) {
            goto applyCondition;
        }
#endif

        if (item == 1 && (skillID == 156 || skillID == 162)) {
            goto applyCondition;
        }
        if (ccCheckConditionSkillSuccess(target, skillID)) {
        applyCondition:

            _ccSkillModifyCondition(caster, target, skillID);

            effSkillStart(target, skillID, eType, 1);

            result = 1;
        }
        else {
            sceVu0CopyVector(s->pos1, target->pos);
#ifdef VERSION_JP
            ccEntryFlyFontNum(2, -1, s->pos1, 1.4f, 1.5f, -20);
#else
            ccEntryFlyFontNew(2, -1, s->pos1, target, 1.0f, 1.0f);
#endif
        }
    }

    ccSys->spadAdrs = (upointer)s;

    return result;
}

#ifdef VERSION_JP
int ccSkillModifyCondition(ccChar* caster, float* tPos, int tType, int skillID, int item)
#else
int ccSkillModifyCondition(ccChar* caster, float* tPos, int tType, int skillID, int item, int successFlag)
#endif
{
    struct S {
        float dist;
        sceVu0FVECTOR pos0;
        sceVu0FVECTOR pos1;
    };
    S* s;
    ccChar* cmnd;
    int result;
    int eType;
    float range;
    s = (S*)ccSpadAlloc(sizeof(S));

    result = 0;

    range = ccGetSkillParam(skillID)->targetRange;

    eType = item == 2 ? 1 : 0;

    if (!(range <= 0.0f)) {
        ccTransPosW2P(s->pos0, tPos);

        if (tType & 6) {
            cmnd = cmndPcRoot;
        }
        else if (tType & 0xE0) {
            cmnd = cmndEneRoot;
#if defined(VERSION_KR) || defined(VERSION_PAL)
            tType = 0xE0;
#endif
        }
        else {
#ifndef VERSION_JP
            ccSys->spadAdrs = (upointer)s;
#endif
            return 0;
        }

        while (cmnd) {
            if (tType & cmnd->base->type) {
                if (!cmnd->condition.dead) {
                    CopyCharPosP(s->pos1, cmnd);
                    sceVu0SubVector(s->pos1, s->pos1, s->pos0);
                    s->pos1[2] = 0.0f;
                    s->pos1[3] = 1.0f;

                    s->dist = DistXY(s->pos1, cmnd->GetBaseParam());

                    if (s->dist <= range) {
#ifndef VERSION_JP
                        if (successFlag) {
                            goto applyAreaCondition;
                        }
#endif

                        if (item == 1 && (skillID == 156 || skillID == 162)) {
                            goto applyAreaCondition;
                        }
                        if (ccCheckConditionSkillSuccess(cmnd, skillID)) {
                        applyAreaCondition:

                            _ccSkillModifyCondition(caster, cmnd, skillID);

                            effSkillStart(cmnd, skillID, eType, 1);

                            result++;
                        }
                        else {
                            sceVu0CopyVector(s->pos1, cmnd->pos);
#ifdef VERSION_JP
                            ccEntryFlyFontNum(2, -1, s->pos1, 1.4f, 1.5f, -20);
#else
                            ccEntryFlyFontNew(2, -1, s->pos1, cmnd, 1.0f, 1.0f);
#endif
                        }
                    }
                }
            }

            cmnd = cmnd->GetCmndLink();
        }
    }
    else {
        result = 0;
    }

    ccSys->spadAdrs = (upointer)s;

    return result;
}

void _ccSkillModifyCondition(ccChar* creator, ccChar* target, int ID)
{
    ccCondition* cp;
    ccCharParamElement* baTemp;
    ccCharParamElement* baTime;
    int charType;

    cp = target->GetCondition();

#ifdef VERSION_JP
    charType = target->GetType();

    if ((charType & 0x60) != 0) {
        baTemp = &((ccEnemyParam*)target->personality)->temp;
        baTime = &((ccEnemyParam*)target->personality)->time;
    }
    else if ((charType & 0x80) != 0) {
        baTemp = &((ccBossParam*)target->personality)->temp;
        baTime = &((ccBossParam*)target->personality)->time;
    }
    else if ((charType & 7) != 0) {
        baTemp = &((ccSpcParam*)target->personality)->temp;
        baTime = &((ccSpcParam*)target->personality)->time;
    }
    else {
        ccHalt();
    }

    switch (ID) {
    case 0x9C:

        cp->poison = POISON_TIME;
        target->conditionNum = 0;

        target->EntryAffect(creator, 0x12, 0, 0, 0);
        return;
    case 0x9D:

        if (cp->paralysis != 0) {
            target->EntryAffect(creator, 3, -1, 0, 0);

            return;
        }

        cp->paralysis = PARALYSIS_TIME;
        target->conditionNum = 1;

        target->EntryAffect(creator, 0x12, 0, 0, 0);

        return;
    case 0x9E:

        cp->speed = SPEED_DOWN_TIME;
        cp->speedValue = 0.5f;
        target->conditionNum = 2;

        target->EntryAffect(creator, 0x12, 0, 0, 0);
        return;
    case 0xB1:

        cp->speed = SPEED_UP_TIME;
        cp->speedValue = 1.75f;

        target->conditionNum = 0x16;

        target->EntryAffect(creator, 0x11, 0, 0, 0);
        return;
    case 0x9F:

        if (cp->charm != 0) {
            target->EntryAffect(creator, 3, -1, 0, 0);

            return;
        }

        cp->charm = CHARM_TIME;
        target->conditionNum = 3;

        target->EntryAffect(creator, 0x12, 0, 0, 0);

        return;
    case 0xA1:

        if (cp->confusion != 0) {
            target->EntryAffect(creator, 3, -1, 0, 0);

            return;
        }

        cp->confusion = CONFUSION_TIME;
        target->conditionNum = 4;

        target->EntryAffect(creator, 0x12, 0, 0, 0);

        return;
    case 0xA0:

        if (cp->sleep != 0) {
            target->EntryAffect(creator, 3, -1, 0, 0);

            return;
        }

        cp->sleep = SLEEP_TIME;
        target->conditionNum = 5;

        target->EntryAffect(creator, 0x12, 0, 0, 0);

        return;
    case 0xA2:

        cp->curse = CURSE_TIME;
        target->conditionNum = 6;

        target->EntryAffect(creator, 0x12, 0, 0, 0);
        return;
    case 0xA3:

        baTemp->battleAbility.pAtk = ccGetSkillParam(ID)->atk;
        baTime->battleAbility.pAtk = ABILITY_DOWN_TIME;
        target->conditionNum = 7;

        target->EntryAffect(creator, 0x12, 0, 0, 0);
        return;
    case 0xB5:
    case 0x12A:

        baTemp->battleAbility.pAtk = ccGetSkillParam(ID)->atk;
        baTime->battleAbility.pAtk = ABILITY_UP_TIME;
        target->conditionNum = 0x17;

        target->EntryAffect(creator, 0x11, 0, 0, 0);
        return;
    case 0xA4:

        baTemp->battleAbility.pDef = ccGetSkillParam(ID)->atk;
        baTime->battleAbility.pDef = ABILITY_DOWN_TIME;
        target->conditionNum = 8;

        target->EntryAffect(creator, 0x12, 0, 0, 0);
        return;
    case 0xB6:
    case 0x12B:

        baTemp->battleAbility.pDef = ccGetSkillParam(ID)->atk;
        baTime->battleAbility.pDef = ABILITY_UP_TIME;
        target->conditionNum = 0x18;

        target->EntryAffect(creator, 0x11, 0, 0, 0);
        return;
    case 0xA5:

        baTemp->battleAbility.pHit = ccGetSkillParam(ID)->hit;
        baTime->battleAbility.pHit = ABILITY_DOWN_TIME;
        target->conditionNum = 9;

        target->EntryAffect(creator, 0x12, 0, 0, 0);
        return;
    case 0xB7:
    case 0x12C:

        baTemp->battleAbility.pHit = ccGetSkillParam(ID)->hit;
        baTime->battleAbility.pHit = ABILITY_UP_TIME;
        target->conditionNum = 0x19;

        target->EntryAffect(creator, 0x11, 0, 0, 0);
        return;
    case 0xA6:

        baTemp->battleAbility.mAtk = ccGetSkillParam(ID)->atk;
        baTime->battleAbility.mAtk = ABILITY_DOWN_TIME;
        target->conditionNum = 0xA;

        target->EntryAffect(creator, 0x12, 0, 0, 0);
        return;
    case 0xB8:
    case 0x12D:

        baTemp->battleAbility.mAtk = ccGetSkillParam(ID)->atk;
        baTime->battleAbility.mAtk = ABILITY_UP_TIME;
        target->conditionNum = 0x1A;

        target->EntryAffect(creator, 0x11, 0, 0, 0);
        return;
    case 0xA7:

        baTemp->battleAbility.mDef = ccGetSkillParam(ID)->atk;
        baTime->battleAbility.mDef = ABILITY_DOWN_TIME;
        target->conditionNum = 0xB;

        target->EntryAffect(creator, 0x12, 0, 0, 0);
        return;
    case 0xB9:
    case 0x12E:

        baTemp->battleAbility.mDef = ccGetSkillParam(ID)->atk;
        baTime->battleAbility.mDef = ABILITY_UP_TIME;
        target->conditionNum = 0x1B;

        target->EntryAffect(creator, 0x11, 0, 0, 0);
        return;
    case 0xA8:

        baTemp->battleAbility.mHit = ccGetSkillParam(ID)->hit;
        baTime->battleAbility.mHit = ABILITY_DOWN_TIME;
        target->conditionNum = 0xC;

        target->EntryAffect(creator, 0x12, 0, 0, 0);
        return;
    case 0xBA:
    case 0x12F:

        baTemp->battleAbility.mHit = ccGetSkillParam(ID)->hit;
        baTime->battleAbility.mHit = ABILITY_UP_TIME;
        target->conditionNum = 0x1C;

        target->EntryAffect(creator, 0x11, 0, 0, 0);
        return;
    case 0xA9:

        baTemp->attribute.soil = ccGetSkillParam(ID)->attribute.soil;
        baTime->attribute.soil = ATTRIBUTE_DOWN_TIME;
        target->conditionNum = 0xD;

        target->EntryAffect(creator, 0x12, 0, 0, 0);
        return;
    case 0xBB:

        baTemp->attribute.soil = ccGetSkillParam(ID)->attribute.soil;
        baTime->attribute.soil = ATTRIBUTE_UP_TIME;
        target->conditionNum = 0x1D;

        target->EntryAffect(creator, 0x11, 0, 0, 0);
        return;
    case 0xAA:

        baTemp->attribute.water = ccGetSkillParam(ID)->attribute.water;
        baTime->attribute.water = ATTRIBUTE_DOWN_TIME;
        target->conditionNum = 0xE;

        target->EntryAffect(creator, 0x12, 0, 0, 0);
        return;
    case 0xBC:

        baTemp->attribute.water = ccGetSkillParam(ID)->attribute.water;
        baTime->attribute.water = ATTRIBUTE_UP_TIME;
        target->conditionNum = 0x1E;

        target->EntryAffect(creator, 0x11, 0, 0, 0);
        return;
    case 0xAB:

        baTemp->attribute.fire = ccGetSkillParam(ID)->attribute.fire;
        baTime->attribute.fire = ATTRIBUTE_DOWN_TIME;
        target->conditionNum = 0xF;

        target->EntryAffect(creator, 0x12, 0, 0, 0);
        return;
    case 0xBD:

        baTemp->attribute.fire = ccGetSkillParam(ID)->attribute.fire;
        baTime->attribute.fire = ATTRIBUTE_UP_TIME;
        target->conditionNum = 0x1F;

        target->EntryAffect(creator, 0x11, 0, 0, 0);
        return;
    case 0xAC:

        baTemp->attribute.wind = ccGetSkillParam(ID)->attribute.wind;
        baTime->attribute.wind = ATTRIBUTE_DOWN_TIME;
        target->conditionNum = 0x10;

        target->EntryAffect(creator, 0x12, 0, 0, 0);
        return;
    case 0xBE:

        baTemp->attribute.wind = ccGetSkillParam(ID)->attribute.wind;
        baTime->attribute.wind = ATTRIBUTE_UP_TIME;
        target->conditionNum = 0x20;

        target->EntryAffect(creator, 0x11, 0, 0, 0);
        return;
    case 0xAD:

        baTemp->attribute.thunder = ccGetSkillParam(ID)->attribute.thunder;
        baTime->attribute.thunder = ATTRIBUTE_DOWN_TIME;
        target->conditionNum = 0x11;

        target->EntryAffect(creator, 0x12, 0, 0, 0);
        return;
    case 0xBF:

        baTemp->attribute.thunder = ccGetSkillParam(ID)->attribute.thunder;
        baTime->attribute.thunder = ATTRIBUTE_UP_TIME;
        target->conditionNum = 0x21;

        target->EntryAffect(creator, 0x11, 0, 0, 0);
        return;
    case 0xAE:

        baTemp->attribute.dark = ccGetSkillParam(ID)->attribute.dark;
        baTime->attribute.dark = ATTRIBUTE_DOWN_TIME;
        target->conditionNum = 0x12;

        target->EntryAffect(creator, 0x12, 0, 0, 0);
        return;
    case 0xC0:

        baTemp->attribute.dark = ccGetSkillParam(ID)->attribute.dark;
        baTime->attribute.dark = ATTRIBUTE_UP_TIME;
        target->conditionNum = 0x22;

        target->EntryAffect(creator, 0x11, 0, 0, 0);
        return;
    case 0xAF:
    case 0x128:

        cp->regeneHP = REGENE_HP_TIME;
        target->conditionNum = 0x14;

        target->EntryAffect(creator, 0x11, 0, 0, 0);
        return;
    case 0xB0:
    case 0x129:

        cp->regeneSP = REGENE_SP_TIME;
        target->conditionNum = 0x15;

        target->EntryAffect(creator, 0x11, 0, 0, 0);
        break;
    }
#else
    if (cp->dead == 0) {
        charType = target->GetType();

        if ((charType & 0x60) != 0) {
            baTemp = &((ccEnemyParam*)target->personality)->temp;
            baTime = &((ccEnemyParam*)target->personality)->time;
        }
        else if ((charType & 0x80) != 0) {
            baTemp = &((ccBossParam*)target->personality)->temp;
            baTime = &((ccBossParam*)target->personality)->time;
        }
        else if ((charType & 7) != 0) {
            baTemp = &((ccSpcParam*)target->personality)->temp;
            baTime = &((ccSpcParam*)target->personality)->time;
        }
        else {
            ccHalt();
        }

        switch (ID) {
        case 0x9C:

            cp->poison = POISON_TIME;
            target->conditionNum = 0;

            target->EntryAffect(creator, 0x12, 0, ID, 0);
            return;
        case 0x9D:

            if (cp->paralysis != 0) {
                target->EntryAffect(creator, 3, -1, ID, 0);

                return;
            }

            if ((charType & 0xE0) != 0) {
                cp->paralysis = PARALYSIS_TIME_E;
            }
            else {
                cp->paralysis = PARALYSIS_TIME;
            }
            target->conditionNum = 1;

            target->EntryAffect(creator, 0x12, 0, ID, 0);

            return;
        case 0x9E:

            if ((charType & 0xE0) != 0) {
                cp->speed = SPEED_DOWN_TIME_E;
            }
            else {
                cp->speed = SPEED_DOWN_TIME;
            }

            cp->speedValue = FRAME_STEP(0.5f);
            target->conditionNum = 2;

            target->EntryAffect(creator, 0x12, 0, ID, 0);
            return;
        case 0xB1:

            cp->speed = SPEED_UP_TIME;
            cp->speedValue = FRAME_STEP(1.75f);

            target->conditionNum = 0x16;

            target->EntryAffect(creator, 0x11, 0, ID, 0);
            return;
        case 0x9F:

            if (cp->charm != 0) {
                target->EntryAffect(creator, 3, -1, ID, 0);

                return;
            }

            if ((charType & 0xE0) != 0) {
                cp->charm = CHARM_TIME_E;
            }
            else {
                cp->charm = CHARM_TIME;
            }
            target->conditionNum = 3;

            target->EntryAffect(creator, 0x12, 0, ID, 0);

            return;
        case 0xA1:

            if (cp->confusion != 0) {
                target->EntryAffect(creator, 3, -1, ID, 0);

                return;
            }

            if ((charType & 0xE0) != 0) {
                cp->confusion = CONFUSION_TIME_E;
            }
            else {
                cp->confusion = CONFUSION_TIME;
            }
            target->conditionNum = 4;

            target->EntryAffect(creator, 0x12, 0, ID, 0);

            return;
        case 0xA0:

            if (cp->sleep != 0) {
                target->EntryAffect(creator, 3, -1, ID, 0);

                return;
            }

            if ((charType & 0xE0) != 0) {
                cp->sleep = SLEEP_TIME_E;
            }
            else {
                cp->sleep = SLEEP_TIME;
            }
            target->conditionNum = 5;

            target->EntryAffect(creator, 0x12, 0, ID, 0);

            return;
        case 0xA2:

            cp->curse = CURSE_TIME;
            target->conditionNum = 6;

            target->EntryAffect(creator, 0x12, 0, ID, 0);
            return;
        case 0xA3:

            if ((charType & 0xE0) != 0) {
                baTime->battleAbility.pAtk = ABILITY_DOWN_TIME_E;
            }
            else {
                baTime->battleAbility.pAtk = ABILITY_DOWN_TIME;
            }
            baTemp->battleAbility.pAtk = ccGetSkillParam(ID)->atk;
            target->conditionNum = 7;

            target->EntryAffect(creator, 0x12, 0, ID, 0);
            return;
        case 0xB5:
        case 0x12A:

            baTemp->battleAbility.pAtk = ccGetSkillParam(ID)->atk;
            baTime->battleAbility.pAtk = ABILITY_UP_TIME;
            target->conditionNum = 0x17;

            target->EntryAffect(creator, 0x11, 0, ID, 0);
            return;
        case 0xA4:

            if ((charType & 0xE0) != 0) {
                baTime->battleAbility.pDef = ABILITY_DOWN_TIME_E;
            }
            else {
                baTime->battleAbility.pDef = ABILITY_DOWN_TIME;
            }
            baTemp->battleAbility.pDef = ccGetSkillParam(ID)->atk;
            target->conditionNum = 8;

            target->EntryAffect(creator, 0x12, 0, ID, 0);
            return;
        case 0xB6:
        case 0x12B:

            baTemp->battleAbility.pDef = ccGetSkillParam(ID)->atk;
            baTime->battleAbility.pDef = ABILITY_UP_TIME;
            target->conditionNum = 0x18;

            target->EntryAffect(creator, 0x11, 0, ID, 0);
            return;
        case 0xA5:

            if ((charType & 0xE0) != 0) {
                baTime->battleAbility.pHit = ABILITY_DOWN_TIME_E;
            }
            else {
                baTime->battleAbility.pHit = ABILITY_DOWN_TIME;
            }
            baTemp->battleAbility.pHit = ccGetSkillParam(ID)->hit;
            target->conditionNum = 9;

            target->EntryAffect(creator, 0x12, 0, ID, 0);
            return;
        case 0xB7:
        case 0x12C:

            baTemp->battleAbility.pHit = ccGetSkillParam(ID)->hit;
            baTime->battleAbility.pHit = ABILITY_UP_TIME;
            target->conditionNum = 0x19;

            target->EntryAffect(creator, 0x11, 0, ID, 0);
            return;
        case 0xA6:

            if ((charType & 0xE0) != 0) {
                baTime->battleAbility.mAtk = ABILITY_DOWN_TIME_E;
            }
            else {
                baTime->battleAbility.mAtk = ABILITY_DOWN_TIME;
            }
            baTemp->battleAbility.mAtk = ccGetSkillParam(ID)->atk;
            target->conditionNum = 0xA;

            target->EntryAffect(creator, 0x12, 0, ID, 0);
            return;
        case 0xB8:
        case 0x12D:

            baTemp->battleAbility.mAtk = ccGetSkillParam(ID)->atk;
            baTime->battleAbility.mAtk = ABILITY_UP_TIME;
            target->conditionNum = 0x1A;

            target->EntryAffect(creator, 0x11, 0, ID, 0);
            return;
        case 0xA7:

            if ((charType & 0xE0) != 0) {
                baTime->battleAbility.mDef = ABILITY_DOWN_TIME_E;
            }
            else {
                baTime->battleAbility.mDef = ABILITY_DOWN_TIME;
            }
            baTemp->battleAbility.mDef = ccGetSkillParam(ID)->atk;
            target->conditionNum = 0xB;

            target->EntryAffect(creator, 0x12, 0, ID, 0);
            return;
        case 0xB9:
        case 0x12E:

            baTemp->battleAbility.mDef = ccGetSkillParam(ID)->atk;
            baTime->battleAbility.mDef = ABILITY_UP_TIME;
            target->conditionNum = 0x1B;

            target->EntryAffect(creator, 0x11, 0, ID, 0);
            return;
        case 0xA8:

            if ((charType & 0xE0) != 0) {
                baTime->battleAbility.mHit = ABILITY_DOWN_TIME_E;
            }
            else {
                baTime->battleAbility.mHit = ABILITY_DOWN_TIME;
            }
            baTemp->battleAbility.mHit = ccGetSkillParam(ID)->hit;
            target->conditionNum = 0xC;

            target->EntryAffect(creator, 0x12, 0, ID, 0);
            return;
        case 0xBA:
        case 0x12F:

            baTemp->battleAbility.mHit = ccGetSkillParam(ID)->hit;
            baTime->battleAbility.mHit = ABILITY_UP_TIME;
            target->conditionNum = 0x1C;

            target->EntryAffect(creator, 0x11, 0, ID, 0);
            return;
        case 0xA9:

            if ((charType & 0xE0) != 0) {
                baTime->attribute.soil = ATTRIBUTE_DOWN_TIME_E;
            }
            else {
                baTime->attribute.soil = ATTRIBUTE_DOWN_TIME;
            }
            baTemp->attribute.soil = ccGetSkillParam(ID)->attribute.soil;
            target->conditionNum = 0xD;

            target->EntryAffect(creator, 0x12, 0, ID, 0);
            return;
        case 0xBB:

            baTemp->attribute.soil = ccGetSkillParam(ID)->attribute.soil;
            baTime->attribute.soil = ATTRIBUTE_UP_TIME;
            target->conditionNum = 0x1D;

            target->EntryAffect(creator, 0x11, 0, ID, 0);
            return;
        case 0xAA:

            if ((charType & 0xE0) != 0) {
                baTime->attribute.water = ATTRIBUTE_DOWN_TIME_E;
            }
            else {
                baTime->attribute.water = ATTRIBUTE_DOWN_TIME;
            }
            baTemp->attribute.water = ccGetSkillParam(ID)->attribute.water;
            target->conditionNum = 0xE;

            target->EntryAffect(creator, 0x12, 0, ID, 0);
            return;
        case 0xBC:

            baTemp->attribute.water = ccGetSkillParam(ID)->attribute.water;
            baTime->attribute.water = ATTRIBUTE_UP_TIME;
            target->conditionNum = 0x1E;

            target->EntryAffect(creator, 0x11, 0, ID, 0);
            return;
        case 0xAB:

            if ((charType & 0xE0) != 0) {
                baTime->attribute.fire = ATTRIBUTE_DOWN_TIME_E;
            }
            else {
                baTime->attribute.fire = ATTRIBUTE_DOWN_TIME;
            }
            baTemp->attribute.fire = ccGetSkillParam(ID)->attribute.fire;
            target->conditionNum = 0xF;

            target->EntryAffect(creator, 0x12, 0, ID, 0);
            return;
        case 0xBD:

            baTemp->attribute.fire = ccGetSkillParam(ID)->attribute.fire;
            baTime->attribute.fire = ATTRIBUTE_UP_TIME;
            target->conditionNum = 0x1F;

            target->EntryAffect(creator, 0x11, 0, ID, 0);
            return;
        case 0xAC:

            if ((charType & 0xE0) != 0) {
                baTime->attribute.wind = ATTRIBUTE_DOWN_TIME_E;
            }
            else {
                baTime->attribute.wind = ATTRIBUTE_DOWN_TIME;
            }
            baTemp->attribute.wind = ccGetSkillParam(ID)->attribute.wind;
            target->conditionNum = 0x10;

            target->EntryAffect(creator, 0x12, 0, ID, 0);
            return;
        case 0xBE:

            baTemp->attribute.wind = ccGetSkillParam(ID)->attribute.wind;
            baTime->attribute.wind = ATTRIBUTE_UP_TIME;
            target->conditionNum = 0x20;

            target->EntryAffect(creator, 0x11, 0, ID, 0);
            return;
        case 0xAD:

            if ((charType & 0xE0) != 0) {
                baTime->attribute.thunder = ATTRIBUTE_DOWN_TIME_E;
            }
            else {
                baTime->attribute.thunder = ATTRIBUTE_DOWN_TIME;
            }
            baTemp->attribute.thunder = ccGetSkillParam(ID)->attribute.thunder;
            target->conditionNum = 0x11;

            target->EntryAffect(creator, 0x12, 0, ID, 0);
            return;
        case 0xBF:

            baTemp->attribute.thunder = ccGetSkillParam(ID)->attribute.thunder;
            baTime->attribute.thunder = ATTRIBUTE_UP_TIME;
            target->conditionNum = 0x21;

            target->EntryAffect(creator, 0x11, 0, ID, 0);
            return;
        case 0xAE:

            if ((charType & 0xE0) != 0) {
                baTime->attribute.dark = ATTRIBUTE_DOWN_TIME_E;
            }
            else {
                baTime->attribute.dark = ATTRIBUTE_DOWN_TIME;
            }
            baTemp->attribute.dark = ccGetSkillParam(ID)->attribute.dark;
            target->conditionNum = 0x12;

            target->EntryAffect(creator, 0x12, 0, ID, 0);
            return;
        case 0xC0:

            baTemp->attribute.dark = ccGetSkillParam(ID)->attribute.dark;
            baTime->attribute.dark = ATTRIBUTE_UP_TIME;
            target->conditionNum = 0x22;

            target->EntryAffect(creator, 0x11, 0, ID, 0);
            return;
        case 0xAF:
        case 0x128:

            cp->regeneHP = REGENE_HP_TIME;
            target->conditionNum = 0x14;

            target->EntryAffect(creator, 0x11, 0, ID, 0);
            return;
        case 0xB0:
        case 0x129:

            cp->regeneSP = REGENE_SP_TIME;
            target->conditionNum = 0x15;

            target->EntryAffect(creator, 0x11, 0, ID, 0);
            break;
        }
    }
#endif
}

void ccSkill::ConditionModifySystem()
{
#ifndef VERSION_JP
    int n;
#endif

    if (ccCheckTarget(target)) {
        if (!target->condition.dead || ID == 180) {
            if (count == 0) {
#ifdef VERSION_JP
                if (ccCheckTarget(target)) {
                    ccSkillModifyCondition(creator, target, ID, type);
                }
                else {
                    ccSkillModifyCondition(creator, tPos, tType, ID, type);
                }

                if (ccCheckTarget(creator) && type == 0 && (creator->base->type & 5) && (skillType & 0x50000)) {
                    SetSP(creator, creator->GetSP() - ccGetSkillParam(ID)->cost);
                }
#else
                if (type == 1 || (ccCheckTarget(creator) && !creator->condition.dead)) {
                    if (ccCheckTarget(target)) {
                        ccSkillModifyCondition(creator, target, ID, type, successFlag);
                    }
                    else {
                        ccSkillModifyCondition(creator, tPos, tType, ID, type, successFlag);
                    }

                    if (ccCheckTarget(creator) && type == 0 && (creator->base->type & 5) && (skillType & 0x50000)) {
                        n = creator->GetSP() - ccGetSkillParam(ID)->cost;

                        if (n < 0) {
                            n = 0;
                        }
                        SetSP(creator, n);
                    }
                }
#endif
            }
        }
    }
    if (creator && (type == 0 || type == 2) && (creator->base->type & 0x85)) {
        if (((ccSpcChar*)creator)->anmFlag || (creator->base->type & 0x80)) {
            creator->skillID = 0;
            creator->skillStatus = 0;

            endFlag = 1;
        }
    }
    else {
        endFlag = 1;
    }
}

void ccSkill::HealingSystem()
{
#ifdef VERSION_JP
    int START = 75;
#else
    int START;
    int n;
    START = 75;
#endif

    if (type == 1 || count == START) {
        if (target && ccCheckTarget(target)) {
#ifdef VERSION_JP
            ccSeOn3D(74, tPos);
#else
            ccSeOn3D(75, tPos);
#endif

            if (ID == 295) {
                if (target && ccCheckTarget(target)) {
                    ccSkillRecovery(creator, target, ID, cParam);
                }
                else {
                    ccSkillRecovery(creator, tPos, ID, cParam);
                }
            }
            else {
                if (target && ccCheckTarget(target)) {
                    ccSkillRecovery(creator, target, ID, 0);
                }
                else {
                    ccSkillRecovery(creator, tPos, ID, 0);
                }
            }
        }

        if (creator && (type == 0 || type == 2)) {
            if (type == 0) {
#ifdef VERSION_JP
                SetSP(creator, creator->GetSP() - ccGetSkillParam(ID)->cost);
#else
                n = creator->GetSP() - ccGetSkillParam(ID)->cost;

                if (n < 0) {
                    n = 0;
                }
                SetSP(creator, n);
#endif
            }

            creator->skillID = 0;
            creator->skillStatus = 0;
        }

        endFlag = 1;
    }
}

void ccSkill::RecoverySystem()
{
    ccCondition* cp;
    ccCharParamElement* baTemp;
    ccCharParamElement* baTime;
    int charType;
#ifndef VERSION_JP
    int affect;
    int n;
    affect = 0;
#endif

    if (ccCheckTarget(target)) {
        if (!target->condition.dead || ID == 180) {
            if (count == 0 && ccCheckConditionSkillSuccess(target, ID)) {
                cp = target->GetCondition();

                charType = target->GetType();

                if (charType & 0x60) {
                    baTemp = &((ccEnemyParam*)target->personality)->temp;
                    baTime = &((ccEnemyParam*)target->personality)->time;
                }
                else if (charType & 0x80) {
                    baTemp = &((ccBossParam*)target->personality)->temp;
                    baTime = &((ccBossParam*)target->personality)->time;
                }
                else if (charType & 7) {
                    baTemp = &((ccSpcParam*)target->personality)->temp;
                    baTime = &((ccSpcParam*)target->personality)->time;
                }
                else {
                    ccHalt();
                }

                switch (ID) {
                case 0xB2:

#ifdef VERSION_JP
                    cp->poison = 0;
                    cp->paralysis = 0;
                    if (cp->speedValue < 1.0f) {
                        cp->speed = 0;
                        cp->speedValue = 1.0f;
                    }
#else
                    if (cp->poison != 0) {
                        cp->poison = 0;
                        affect += 1;
                    }

                    if (cp->paralysis != 0) {
                        cp->paralysis = 0;
                        affect += 1;
                    }

#ifdef VERSION_PAL
                    if (cp->speedValue < 1.2f) {
                        cp->speed = 0;
                        cp->speedValue = 1.2f;
                        affect += 1;
                    }
#else
                    if (cp->speedValue < 1.0f) {
                        cp->speed = 0;
                        cp->speedValue = 1.0f;
                        affect += 1;
                    }
#endif
#endif

                    if (baTemp->battleAbility.pAtk < 0) {
                        baTemp->battleAbility.pAtk = 0;
                        baTime->battleAbility.pAtk = 0;
#ifndef VERSION_JP
                        affect += 1;
#endif
                    }

                    if (baTemp->battleAbility.pDef < 0) {
                        baTemp->battleAbility.pDef = 0;
                        baTime->battleAbility.pDef = 0;
#ifndef VERSION_JP
                        affect += 1;
#endif
                    }

                    if (baTemp->battleAbility.pHit < 0) {
                        baTemp->battleAbility.pHit = 0;
                        baTime->battleAbility.pHit = 0;
#ifndef VERSION_JP
                        affect += 1;
#endif
                    }

                    if (baTemp->attribute.soil < 0) {
                        baTemp->attribute.soil = 0;
                        baTime->attribute.soil = 0;
#ifndef VERSION_JP
                        affect += 1;
#endif
                    }

                    if (baTemp->attribute.water < 0) {
                        baTemp->attribute.water = 0;
                        baTime->attribute.water = 0;
#ifndef VERSION_JP
                        affect += 1;
#endif
                    }

                    if (baTemp->attribute.fire < 0) {
                        baTemp->attribute.fire = 0;
                        baTime->attribute.fire = 0;
#ifndef VERSION_JP
                        affect += 1;
#endif
                    }

                    if (baTemp->attribute.wind < 0) {
                        baTemp->attribute.wind = 0;
                        baTime->attribute.wind = 0;
#ifndef VERSION_JP
                        affect += 1;
#endif
                    }

                    if (baTemp->attribute.thunder < 0) {
                        baTemp->attribute.thunder = 0;
                        baTime->attribute.thunder = 0;
#ifndef VERSION_JP
                        affect += 1;
#endif
                    }

                    if (baTemp->attribute.dark < 0) {
                        baTemp->attribute.dark = 0;
                        baTime->attribute.dark = 0;
#ifndef VERSION_JP
                        affect += 1;
#endif
                    }

                    effCure(target);

#ifdef VERSION_JP
                    target->EntryAffect(creator, 0x10, 0, 0, 0);
#else
                    if (affect > 0) {
                        target->EntryAffect(creator, 0x10, 0, ID, 0);
                    }
#endif
                    break;
                case 0xB3:

#ifdef VERSION_JP
                    cp->charm = 0;
                    cp->confusion = 0;
                    cp->sleep = 0;
                    cp->curse = 0;
#else
                    if (cp->charm != 0) {
                        cp->charm = 0;
                        affect += 1;
                    }

                    if (cp->confusion != 0) {
                        cp->confusion = 0;
                        affect += 1;
                    }

                    if (cp->sleep != 0) {
                        cp->sleep = 0;
                        affect += 1;
                    }

                    if (cp->curse != 0) {
                        cp->curse = 0;
                        affect += 1;
                    }
#endif

                    if (baTemp->battleAbility.mAtk < 0) {
                        baTemp->battleAbility.mAtk = 0;
                        baTime->battleAbility.mAtk = 0;
#ifndef VERSION_JP
                        affect += 1;
#endif
                    }

                    if (baTemp->battleAbility.mDef < 0) {
                        baTemp->battleAbility.mDef = 0;
                        baTime->battleAbility.mDef = 0;
#ifndef VERSION_JP
                        affect += 1;
#endif
                    }

                    if (baTemp->battleAbility.mHit < 0) {
                        baTemp->battleAbility.mHit = 0;
                        baTime->battleAbility.mHit = 0;
#ifndef VERSION_JP
                        affect += 1;
#endif
                    }

                    effSanity(target);

#ifdef VERSION_JP
                    target->EntryAffect(creator, 0x10, 0, 0, 0);
#else
                    if (affect > 0) {
                        target->EntryAffect(creator, 0x10, 0, ID, 0);
                    }
#endif

                    break;
                case 0xB4:

                    if (checkPartyAnnihilation() == 0) {
                        target->HP = target->maxHP;
                        target->SP = 0;

                        effResurrect(target);

#ifdef VERSION_JP
                        target->EntryAffect(creator, 0x14, 0, 0, 0);
#else
                        target->EntryAffect(creator, 0x14, 0, ID, 0);
#endif
                    }
                    break;
                }

                if (creator && (creator->base->type & 5) && type == 0) {
#ifdef VERSION_JP
                    SetSP(creator, creator->GetSP() - ccGetSkillParam(ID)->cost);
#else
                    n = creator->GetSP() - ccGetSkillParam(ID)->cost;

                    if (n < 0) {
                        n = 0;
                    }
                    SetSP(creator, n);
#endif
                }
            }

            if (creator && (type == 0 || type == 2) && (creator->base->type & 5)) {
                if (((ccSpcChar*)creator)->anmFlag) {
                    creator->skillID = 0;
                    creator->skillStatus = 0;

                    endFlag = 1;
                }
            }
            else {
                endFlag = 1;
            }
        }
    }
}

void ccSkill::TornadoSystem()
{
    int START_1 = 20;
    int START_2 = 30;
    int BLUR = START_2 + 10;
    int LAG = 5;
    int TC1 = START_2 + LAG, TC2 = TC1 + LAG, TC3 = TC2 + LAG;
    int TC4 = TC3 + LAG, TC5 = TC4 + LAG, TC6 = TC5 + LAG;
    int TC7 = TC6 + LAG, TC8 = TC7 + LAG, TC9 = TC8 + LAG;
#ifndef VERSION_JP
    sceVu0FVECTOR offset;
#endif

    if (count == 0) {
        switch (param->type & 0xFC) {
        case 4:
            level = ID - 196;
            break;

        case 8:
            level = ID - 208;
            break;

        case 16:
            level = ID - 228;
            break;

        case 32:
            level = ID - 240;
            break;

        case 64:
            level = ID - 260;
            break;
        }

        if (ccCheckTarget(target)) {
            effMagicAttackSign(target, param->type & 0xFC);

            if (level >= 3) {
                m_effElm = ccSkillTornadeElementsGenerate(this, level);
            }
        }
        else {
            endFlag = 1;

            if (creator != 0 && (type == 0 || type == 2)) {
                creator->skillID = 0;
                creator->skillStatus = 0;
            }
        }
    }

    if (m_effElm != 0 && level >= 3) {
        if (m_effElm->m_delFlag != 0) {
            m_effElm = 0;

            holdFlag = 0;

            endFlag = 1;

            if (creator != 0 && (type == 0 || type == 2)) {
                creator->skillID = 0;
                creator->skillStatus = 0;
            }
        }
    }
    else {
        if (count == START_1) {
#ifdef VERSION_JP
            if (target && ccCheckTarget(target)) {
                effSkillTornadeSmoke(target, param->type & 0xFC, level);
            }
            else {
                endFlag = 1;
                if (creator && (type == 0 || type == 2)) {
                    creator->skillID = 0;
                    creator->skillStatus = 0;
                }
            }
#elif defined(VERSION_US)
            ZERO_VECTOR(offset);
            effSkillTornadeSmoke(tPos, offset, param->type & 0xFC, level);
#else
            ZERO_VECTOR(offset);
            effSkillTornadeSmoke(tPos0, offset, param->type & 0xFC, level);
#endif
        }
        else if (count == START_2) {
#ifdef VERSION_JP
            if (target && ccCheckTarget(target)) {
                int sndcode[4] = { 59, 59, 60, 61 };

                ccSeOn3D(sndcode[level - 1], tPos);
                effSkillTornadeRings(target, param->type & 0xFC, level);
            }
            else {
                endFlag = 1;
                if (creator && (type == 0 || type == 2)) {
                    creator->skillID = 0;
                    creator->skillStatus = 0;
                }
            }
#elif defined(VERSION_US)
            int sndcode[4] = { 59, 59, 60, 61 };

            ccSeOn3D(sndcode[level - 1], tPos);

            effSkillTornadeRingsPos(tPos, param->type & 0xFC, level);

            if (creator != 0 && (type == 0 || type == 2)) {
                creator->skillID = 0;
                creator->skillStatus = 0;
            }
#else
            int sndcode[4] = { 59, 59, 60, 61 };

            ccSeOn3D(sndcode[level - 1], tPos0);

            effSkillTornadeRingsPos(tPos0, param->type & 0xFC, level);
#endif
        }
        else if (count == TC1 || count == TC2 || count == TC3 || count == TC4 || count == TC5 || count == TC6 || count == TC7 || count == TC8 || count == TC9) {
#ifdef VERSION_JP
            if (target && ccCheckTarget(target)) {
                ccSkillDamage(creator, target, ID);
            }
#elif defined(VERSION_US)
            if (ccCheckTarget(target) && !target->condition.dead) {
                ccSkillDamage(creator, target, acFlag, ID);
            }
#else
            if (ccCheckTarget(target) && !target->GetCondition()->dead) {
                ccSkillDamage(creator, target, acFlag, ID);
            }
#endif
            else {
#if defined(VERSION_KR) || defined(VERSION_PAL)
                ccSkillDamage(creator, tPos0, tType, ID);
#else
                ccSkillDamage(creator, tPos, tType, ID);
#endif
            }
        }

        if (count == BLUR) {
#if defined(VERSION_KR) || defined(VERSION_PAL)
            if (checkCameraShakeRange(tPos0)) {
                ccMenu->menuNoiz->SetNoizBs(20);

                cameraShake(0, 2, 20, 2);
            }
#else
            if (checkCameraShakeRange(tPos)) {
                ccMenu->menuNoiz->SetNoizBs(20);

                cameraShake(0, 2, 20, 2);
            }
#endif
        }

        if (count > TC9) {
            holdFlag = 0;

            endFlag = 1;
#if defined(VERSION_KR) || defined(VERSION_PAL)
            if (creator != 0 && (type == 0 || type == 2)) {
                creator->skillID = 0;
                creator->skillStatus = 0;
            }
#endif
        }
    }
}

short FallSystemLevelTbl[4] = { 1, 2, 3, 4 };
short fsDelay[4] = { 0, 20, 17, 15 };

void ccSkill::FallSystem()
{
    int TC1;
    int LAG;
    int TC2;
    int TC3;
#if defined(VERSION_KR) || defined(VERSION_PAL)
    int FREE;
#endif
    sceVu0FVECTOR p;
    int n;
    float f;
    float rr;
    float r;
    float zz;
    int i;
    TC1 = 20;
    LAG = 1;
    TC2 = TC1 + LAG;
    TC3 = TC2 + LAG;
#if defined(VERSION_KR) || defined(VERSION_PAL)
    FREE = 120;
#endif
    if (count == 0) {
        if (ccCheckTarget(target)) {
            effMagicAttackSign(target, param->type & 0xFC);

            if (param->type & 0x10) {
                startParticleEffect(target, 38);
            }
        }
        else {
#if defined(VERSION_KR) || defined(VERSION_PAL)
            if (creator && (type == 0 || type == 2)) {
                creator->skillID = 0;
                creator->skillStatus = 0;
            }
#endif
            endFlag = 1;
        }

#if defined(VERSION_US) || defined(VERSION_JP)
        if (creator && (type == 0 || type == 2)) {
            creator->skillID = 0;
            creator->skillStatus = 0;
        }
#endif

        switch (param->type & 0xFC) {
        case 4:
            level = ID - 192;
            break;
        case 16:

            level = ID - 224;
            break;
        case 64:

            level = ID - 256;
            break;
        case 128:

            level = ID - 272;
            break;
        }

        tempCnt = FallSystemLevelTbl[level - 1];
    }

    if (count >= TC1 && step < FallSystemLevelTbl[level - 1]) {
        if (level >= 3) {
            if (!m_effElm) {
                m_effElm = ccFallElementGenerate(this, param->type & 0xFC, level);
                m_effElm->m_skillPtr = this;
            }
        }

        else if ((count - TC1) % fsDelay[level - 1] == 0) {
            if (target && ccCheckTarget(target)) {
#if defined(VERSION_KR) || defined(VERSION_PAL)
                sceVu0CopyVector(p, tPos0);
#else
                sceVu0CopyVector(p, tPos);
#endif
                zz = p[2];

                n = rand() >> 3;
#ifdef VERSION_JP
                r = 1.6f * target->base->width;
#else
                r = target->base->width;
                if (r < 200.0f) {
                    r *= 1.6f;
                }
#endif
                r = r - 0.8f * r * (n % 101) / 100.0f;
                f = DEG2RAD((n & 0x3F00) - 0x1000);
                p[2] = r * sinf(f);

                rr = r * cosf(f);
                f = DEG2RAD((n << 8) & 0xFF00);
                p[0] = rr * sinf(f);
                p[1] = -rr * cosf(f);
                p[3] = 1.0f;

                p[2] += 500.0f + (zz + target->base->height);

#ifndef VERSION_JP
                if (!(p[2] < 900.0f)) {
                    if ((worldman->GetFieldType() == 4 && game->dungeon == 0) || game->area == 2) {
                        p[2] = 890.0f;
                    }
                }
#endif

                effPtr[effNum] = effMeteoFireBall2(p, target, param->type & 0xFC);
                effNum++;
                step++;

#if defined(VERSION_KR) || defined(VERSION_PAL)
                ccSeOn3D(57, tPos0);
#else
                ccSeOn3D(57, tPos);
#endif
            }
            else {
#if defined(VERSION_KR) || defined(VERSION_PAL)
                if (count < FREE) {
                    if (creator && (type == 0 || type == 2)) {
                        creator->skillID = 0;
                        creator->skillStatus = 0;
                    }
                }
#endif
                endFlag = 1;
            }
        }
    }

#if defined(VERSION_KR) || defined(VERSION_PAL)
    if (count == FREE) {
        if (creator && (type == 0 || type == 2)) {
            creator->skillID = 0;
            creator->skillStatus = 0;
        }
    }
#endif

    if (level >= 3) {
        if (m_effElm) {
            if (m_effElm->m_delFlag) {
                m_effElm = 0;
#if defined(VERSION_KR) || defined(VERSION_PAL)
                if (count < FREE) {
                    if (creator && (type == 0 || type == 2)) {
                        creator->skillID = 0;
                        creator->skillStatus = 0;
                    }
                }
#endif

                holdFlag = 0;
                endFlag = 1;
            }
        }
    }

    else if (count > TC1) {
        for (i = 0; i < 8; i++) {
            if (effPtr[i] && effPtr[i]->endFlag) {
                effPtr[i] = 0;
                tempCnt--;

#ifdef VERSION_JP
                if (target && ccCheckTarget(target)) {
                    ccSkillDamage2(creator, target, tPos, tType, ID);
                }
#elif defined(VERSION_US)
                ccSkillDamage2(creator, target, tPos, tType, acFlag, ID);
#else
                ccSkillDamage2(creator, target, tPos0, tType, acFlag, ID);
#endif
            }
        }

        if (tempCnt == 0 && step >= FallSystemLevelTbl[level - 1]) {
            holdFlag = 0;
#if defined(VERSION_KR) || defined(VERSION_PAL)
            if (count < FREE) {
                if (creator && (type == 0 || type == 2)) {
                    creator->skillID = 0;
                    creator->skillStatus = 0;
                }
            }
#endif

            endFlag = 1;
        }
    }
}

void ccSkill::ConvergenceSystem()
{
    int START = 20;
    int MOVE = 45;
#ifdef VERSION_JP
    int FIRE = 40;
#elif defined(VERSION_US)
    int FIRE = START + 20;
#else
    int FIRE = START + 20;
    int FREE = 93;
#endif
    sceVu0FVECTOR tp;
    sceVu0FVECTOR sp;
    int maxFragmentTbl[4] = { 6, 8, 10, 12 };
    int maxSmokeObjTbl[4] = { 6, 8, 10, 12 };
    int maxChargeObjTbl[4] = { 8, 16, 24, 32 };

    if (count == 0) {
        effPtr[0] = 0;

        if (ccCheckTarget(target)) {
            effMagicAttackSign(target, param->type & 0xFC);
        }
        else {
            endFlag = 1;

            if (creator && (type == 0 || type == 2)) {
                creator->skillID = 0;
                creator->skillStatus = 0;
            }
        }

        switch (param->type & 0xFC) {
        case 8:
            level = ID - 212;
            break;

        case 16:
            level = ID - 232;
            break;

        case 32:
            level = ID - 244;
            break;

        case 64:
            level = ID - 264;
            break;

        case 128:
            level = ID - 276;
            break;
        }
    }
    else if (count == START) {
        if (target && ccCheckTarget(target)) {
#if defined(VERSION_US) || defined(VERSION_JP)
            sceVu0CopyVector(tp, target->pos);
            sceVu0CopyVector(tPos, target->pos);
#else
            sceVu0CopyVector(tPos0, target->pos);
            sceVu0CopyVector(tPos0, target->pos);
#endif

            if (level >= 3) {
                m_effElm = ccConvergenceElementGenerate(this, param->type & 0xFC, level);
            }
            else {
                effPtr[0] = effSkillChargeObject(target, param->type, level);

#if defined(VERSION_KR) || defined(VERSION_PAL)
                ccSeOn3D(63, tPos0);
#else
                ccSeOn3D(63, tPos);
#endif
            }
        }
        else {
            endFlag = 1;

            if (creator && (type == 0 || type == 2)) {
                creator->skillID = 0;
                creator->skillStatus = 0;
            }
        }
    }
    else if (count == MOVE) {
        if (level < 3) {
#if defined(VERSION_KR) || defined(VERSION_PAL)
            ccSeOn3D(64, tPos0);
#else
            ccSeOn3D(64, tPos);
#endif
        }
    }
    else if (count == FIRE) {
        atkCnt = 1;
        if (level < 3 && effPtr[0]) {
            effPtr[0]->temp[0].i = 1;
        }

#if defined(VERSION_US) || defined(VERSION_JP)
        if (creator && (type == 0 || type == 2)) {
            creator->skillID = 0;
            creator->skillStatus = 0;
        }
#endif
    }
    else {
        if (level >= 3) {
#if defined(VERSION_KR) || defined(VERSION_PAL)
            if (count == FREE && creator && (type == 0 || type == 2)) {
                creator->skillID = 0;
                creator->skillStatus = 0;
            }
#endif
            if (m_effElm && m_effElm->m_delFlag) {
                endFlag = 1;
#if defined(VERSION_KR) || defined(VERSION_PAL)
                if (creator && count < FREE && (type == 0 || type == 2)) {
                    creator->skillID = 0;
                    creator->skillStatus = 0;
                }
#endif

                if (ccCheckTarget(target)) {
#ifdef VERSION_JP
                    ccSkillDamage(creator, target, ID);
#else
                    ccSkillDamage(creator, target, acFlag, ID);
#endif
                }
            }
        }
        else if (effPtr[0] && effPtr[0]->temp[0].i > 1) {
            if (tempCnt == 0) {
                if (tempCnt == 0 && target != 0 && ccCheckTarget(target)) {
                    sceVu0CopyVector(tp, target->pos);
                    tp[2] += 0.5f * target->base->height;
                    ZeroVector(sp);
                    sp[0] = DEG2RAD(-0x4000);
                    effRadiateSomething(tp, sp, FRAME_STEP(30.0f), param->type & 0xFC, maxFragmentTbl[level - 1]);

                    switch (param->type & 0xFC) {
                    case 8:
                        effSmokeIce(tp, sp, FRAME_STEP(30.0f), 0.5f, maxSmokeObjTbl[level - 1]);
                        break;

                    case 16:
                        effSmokeSparks(tp, sp, FRAME_STEP(30.0f), 2.0f, maxSmokeObjTbl[level - 1]);
                        break;

                    case 32:
                        effSmokeLeaf(tp, sp, FRAME_STEP(30.0f), 1.0f, maxSmokeObjTbl[level - 1]);
                        break;

                    case 64:
                        effSmokeElectric(tp, sp, FRAME_STEP(30.0f), 1.0f, maxSmokeObjTbl[level - 1]);
                        break;

                    case 128:
                        effSmokeSmoke(tp, sp, FRAME_STEP(30.0f), 2.0f, maxSmokeObjTbl[level - 1]);
                        break;
                    }

#ifdef VERSION_JP
                    ccSkillDamage(creator, target, ID);
                    ccMenu->menuNoiz->SetNoizBs(10);
                    cameraShake(0, 2, 10, 0);
#elif defined(VERSION_US)
                    ccSkillDamage(creator, target, acFlag, ID);

                    if (checkCameraShakeRange(tPos)) {
                        ccMenu->menuNoiz->SetNoizBs(10);

                        cameraShake(0, 2, 10, 0);
                    }
#else
                    ccSkillDamage(creator, target, acFlag, ID);
                    if (checkCameraShakeRange(tPos0)) {
                        ccMenu->menuNoiz->SetNoizBs(10);
                        cameraShake(0, 2, 10, 0);
                    }
#endif

                    if ((param->type & 0xFC) == 8) {
#if defined(VERSION_KR) || defined(VERSION_PAL)
                        ccSeOn3DNote(66, tPos0, 52);
#else
                        ccSeOn3DNote(66, tPos, 52);
#endif
                    }
                    else {
                        effSkillBreakSE(tp, param->type & 0xFC);
                    }
                }

                tempCnt = maxChargeObjTbl[level - 1] + 1;
            }

#if defined(VERSION_KR) || defined(VERSION_PAL)
            if (count == FREE && creator && (type == 0 || type == 2)) {
                creator->skillID = 0;
                creator->skillStatus = 0;
            }
#endif

            if (effPtr[0] && effPtr[0]->temp[0].i >= tempCnt) {
                holdFlag = 0;

                endFlag = 1;
#if defined(VERSION_KR) || defined(VERSION_PAL)
                if (creator && (type == 0 || type == 2)) {
                    creator->skillID = 0;
                    creator->skillStatus = 0;
                }
#endif
            }
        }
    }
}

inline void UpheavalGeneratorIndex(int type, int& n)
{
    switch (type) {
    case 4:
        n = 144;
        break;
    case 8:
        n = 145;
        break;
    case 32:
        n = 144;
        break;
    case 128:
        n = 146;
        break;
    }
}

// FAKEMATCH: the caller retains the damage result through an output parameter
#ifndef VERSION_JP
static inline void ccSkillDamage2(ccChar* attacker, ccChar* target, float* tPos, int tType, short& acFlag, int skillID, int& damage)
{
    damage = ccSkillDamage2(attacker, target, tPos, tType, acFlag, skillID);
}
#endif

void ccSkill::UpheavalSystem()
{
#ifdef VERSION_JP
    int START = 20;
    const int TC1 = 35;
    const int TC2 = 55;
    const int TC3 = 75;
    const int TC4 = 95;
    const int TS = 2;
    const int TD = 14;
    const int TE = TS * 3 + 30;
#elif defined(VERSION_US)
    int START = 20, TC1 = START + 15, TC2 = TC1 + 20, TC3 = TC2 + 20, TC4 = TC3 + 20, TS = 2, TE = TS * 3 + 30;
    int TD = 14;
#else
    int START = 20, TC1 = START + 15, TC2 = TC1 + 20, TC3 = TC2 + 20, TC4 = TC3 + 20, TS = 2, TE = TS * 3 + 30, RELEASE = 93;
    int TD = 14;
#endif
    int s = 0;
    int dmg;
    int s1;
    int sc;

    if (count == 0) {
        if (target && ccCheckTarget(target)) {
            effMagicAttackSign(target, param->type & 0xFC);
        }
        else {
            endFlag = 1;

            if (creator && (type == 0 || type == 2)) {
                creator->skillID = 0;
                creator->skillStatus = 0;
            }
        }

        switch (param->type & 0xFC) {
        case 4:
            level = ID - 200;
            break;
        case 8:

            level = ID - 216;
            break;
        case 32:

            level = ID - 248;
            break;
        case 128:

            level = ID - 280;
            break;
        }
    }
    else if (count == START) {
        sceVu0FVECTOR pp;
        ccParticleGenerator* gp;
        UpheavalGeneratorIndex(param->type & 0xFC, s1);

        if (level >= 3) {
            m_effElm = ccUpheavalElementGenerate(this, level);
        }

        gp = new ccParticleGenerator(&particleGeneratorTbl[s1], 0, 0, 0, 0);

        ZeroVector(pp);
        pp[2] = 40.0f;
        sceVu0CopyVector(gp->offset, pp);

#if defined(VERSION_KR) || defined(VERSION_PAL)
        sceVu0CopyVector(gp->pos, tPos0);
#else
        sceVu0CopyVector(gp->pos, tPos);
#endif
        startParticleGenerator(gp);
    }

    if (level > 0 && (count == TC1 || count == TC1 + TS || count == TC1 + TS + TS || count == TC1 + TS + TS + TS)) {
        s = (count - TC1) / 2 + 1;
    }
    if (level >= 2 && (count == TC2 || count == TC2 + TS || count == TC2 + TS + TS || count == TC2 + TS + TS + TS)) {
        s = (count - TC2) / 2 + 5;
    }
    if (level >= 3 && (count == TC3 || count == TC3 + TS || count == TC3 + TS + TS || count == TC3 + TS + TS + TS)) {
        s = (count - TC3) / 2 + 9;
    }
    if (level >= 4 && (count == TC4 || count == TC4 + TS || count == TC4 + TS + TS || count == TC4 + TS + TS + TS)) {
        s = (count - TC4) / 2 + 13;
    }

    if (level < 3 && s) {
        ccEffect* eff;
        int p;
        float d;
        float r;
        sceVu0FVECTOR pp;
        sceVu0FVECTOR rr;

        short pillarDegTbl[16] = { 0, -32768, 16384, -16384, 24576, -8192, 8192, -24576, -16384, 16384, 0, -32768, 8192, -24576, 24576, -8192 };

        switch (param->type & 0xFC) {
        case 4:
            p = s % 4 + 29;
#ifdef VERSION_JP
            sc = 0;
#endif

            break;
        case 8:

            p = s % 4 + 33;
#ifdef VERSION_JP
            sc = 1;
#endif

            break;
        case 32:

            p = s % 4 + 37;
#ifdef VERSION_JP
            sc = 0;
#endif

            break;
        case 128:

            p = 41;
#ifdef VERSION_JP
            sc = 2;
#endif
            break;
        }

        eff = ccNewEffect(p);

        if (eff) {
            eff->lifeTime = GAME_FRAMES(80);

            if (s < 5) {
                r = 150.0f;
            }
            else if (s < 9) {
                r = 200.0f;
            }
            else if (s < 13) {
                r = 300.0f;
            }
            else {
                r = 400.0f;
            }
            d = DEG2RAD(pillarDegTbl[s - 1]);
#if defined(VERSION_KR) || defined(VERSION_PAL)
            sceVu0CopyVector(pp, tPos0);
#else
            sceVu0CopyVector(pp, tPos);
#endif
            pp[0] += r * cosf(d);
            pp[1] += r * sinf(d);
            sceVu0CopyVector(eff->offset, pp);

            ZeroVector(rr);
            rr[2] = DEG2RAD(RAD2DEG(d) + 0x7FFF + 0x4001);
            sceVu0CopyVector(eff->rot, rr);

#ifdef VERSION_JP
            ccParticleGenerator* gp = new ccParticleGenerator(&particleGeneratorTbl[147 + sc], 0, 0, 0, 0);
            if (gp) {
                sceVu0FVECTOR ofst;

                gp->syncPosType = 0;
                gp->syncPos = eff->pos;
                ZeroVector(ofst);
                ofst[2] = 200.0f;
                sceVu0CopyVector(gp->offset, ofst);
                startParticleGenerator(gp);
            }
#else
            ((ccClump*)eff->effPtr)->SetFogSw(1);
#endif
        }
    }

    if ((level < 3 && count == TC1 + TD) || (level == 2 && count == TC2 + TD)) {
#ifdef VERSION_JP
        dmg = ccSkillDamage2(creator, target, tPos, tType, ID);

        ccSeOn3DNote(56, tPos, 67);

        if (checkCameraShakeRange(tPos)) {
            cameraShake(0, 2, 10, 0);
        }
#elif defined(VERSION_US)
        ccSkillDamage2(creator, target, tPos, tType, acFlag, ID, dmg);

        ccSeOn3DNote(56, tPos, 67);

        if (checkCameraShakeRange(tPos)) {
            cameraShake(0, 2, 10, 0);
        }
#else
        ccSkillDamage2(creator, target, tPos0, tType, acFlag, ID, dmg);
        ccSeOn3DNote(56, tPos0, 67);
        if (checkCameraShakeRange(tPos0)) {
            cameraShake(0, 2, 10, 0);
        }
#endif
    }

#if defined(VERSION_KR) || defined(VERSION_PAL)
    if (count == RELEASE) {
        if (creator && (type == 0 || type == 2)) {
            creator->skillID = 0;
            creator->skillStatus = 0;
        }
    }
#else
    if (count == TC1) {
        if (creator && (type == 0 || type == 2)) {
            creator->skillID = 0;
            creator->skillStatus = 0;
        }
    }
#endif

    if ((level == 1 && count == TC1 + TE) || (level == 2 && count == TC2 + TE) || (level >= 3 && m_effElm && m_effElm->m_delFlag)) {
        holdFlag = 0;

        endFlag = 1;
#if defined(VERSION_KR) || defined(VERSION_PAL)
        if (creator && count < RELEASE && (type == 0 || type == 2)) {
            creator->skillID = 0;
            creator->skillStatus = 0;
        }
#endif
    }
}

void ccSkill::SummonsSystem()
{
#ifdef VERSION_JP
    int START = 45;
    int DAMAGE = 85;
    int END = 95;
#elif defined(VERSION_US)
    int START = 30;
    int DAMAGE = 52, END = 62;
    int sp = 0, FREE = 150;
    sceVu0FVECTOR vp;
    int s;

    if (ID == 289) {
        DAMAGE = FREE;

        END = 190;
    }

    if (ID == 290) {
        DAMAGE = 115;
        END = 125;
    }
#else
    int START = 30;
    int DAMAGE = 52, END = 62;
    int sp = 0, FREE = 60;
    sceVu0FVECTOR vp;
    int s;

    if (count > 0 && level >= 3 && ID != 289 && ID != 290) {
        FREE = 100;
    }

    if (ID == 289) {
        DAMAGE = 150;
        FREE = 100;
        END = 190;
    }

    if (ID == 290) {
        DAMAGE = 115;
        FREE = 100;
        END = 125;
    }
#endif

    if (count == 0) {
        if (target && ccCheckTarget(target)) {
#if defined(VERSION_KR) || defined(VERSION_PAL)
            ccSeOn3D(62, tPos0);
#else
            ccSeOn3D(62, tPos);
#endif

            effMagicAttackSign(target, param->type & 0xFC);
        }
        else {
            endFlag = 1;

            if (creator && (type == 0 || type == 2)) {
                creator->skillID = 0;
                creator->skillStatus = 0;
            }
        }

        switch (param->type & 0xFC) {
        case 4:
            level = ID - 204;
            break;
        case 8:

            level = ID - 220;
            break;
        case 16:

            level = ID - 236;
            break;
        case 32:

            level = ID - 252;
            break;
        case 64:

            level = ID - 268;
            break;
        case 128:

            level = ID - 284;
            break;
        default:

#ifdef VERSION_JP
            level = ID - 290;
#else
            if (ID >= 291) {
                level = ID - 290;
            }
            else {
                level = 1;
            }
#endif
            break;
        }
    }
    else if (count == START) {
#ifdef VERSION_JP
        ccSeOn3D(62, tPos);
        effSummonsRing(cPos, param->type & 0xFC, level);
        effSummonsElement(cPos, cHeight, cDirc[2], param->type & 0xFC);
        if (level >= 3) {
            m_effElm = ccSummonsElementGenerate(this, param->type & 0xFC, level);
            if (creator && (type == 0 || type == 2)) {
                creator->skillID = 0;
                creator->skillStatus = 0;
            }
        }
#else
#ifdef VERSION_US
        ccSeOn3D(62, tPos);
#else
        ccSeOn3D(62, tPos0);
#endif

        if (ID == 289) {
            sp = 1;
        }

        if (ID == 290) {
            sp = 2;
#ifdef VERSION_US
            sceVu0CopyVector(vp, tPos);
#else
            sceVu0CopyVector(vp, tPos0);
#endif

            if (ccCheckTarget(target)) {
                vp[2] += 0.5f * target->base->height;
            }
            effSBLockon(vp);
        }

        effSummonsRing(cPos, param->type & 0xFC, level, sp);

        effSummonsElement(cPos, cHeight, cDirc[2], param->type & 0xFC, sp);

        if (ID == 289) {
            s = 0;

            if (ccCheckTarget(target)) {
                switch (ccCheckObjectSize(target)) {
                case 4:
                    s = 0;
                    break;
                case 3:

                    s = 1;
                    break;
                case 1:

                    s = 2;
                    break;
                }
            }

#ifdef VERSION_US
            effTCDrillMissile(cPos, tPos, s);
#else
            effTCDrillMissile(cPos, tPos0, s);
#endif
        }

        if (level >= 3 && ID != 289 && ID != 290) {
            m_effElm = ccSummonsElementGenerate(this, param->type & 0xFC, level);
        }
#endif
    }

#ifdef VERSION_JP
    if (count == DAMAGE) {
        ccSeOn3D(35, cPos);
        switch (param->type & 0xFC) {
        case 4:
            ccSeOn3D(56, cPos);
            break;
        case 8:
            ccSeOn3DNote(66, cPos, 48);
            break;
        case 128:
            ccSeOn3D(69, cPos);
            break;
        }
    }

    if (level >= 3) {
        if (m_effElm) {
            if (m_effElm->m_delFlag) {
                ccSkillDamage2(creator, target, tPos, tType, ID);
                holdFlag = 0;
                endFlag = 1;
            }
        }
    }
#else
    if (ID != 289 && ID != 290) {
        if (count == DAMAGE) {
            ccSeOn3D(35, cPos);
            switch (param->type & 0xFC) {
            case 4:
                ccSeOn3D(56, cPos);
                break;
            case 8:
                ccSeOn3DNote(66, cPos, 48);
                break;
            case 128:
                ccSeOn3D(69, cPos);
                break;
            }
        }
        if (level >= 3) {
#ifndef VERSION_US
            if (count == FREE && ccCheckTarget(creator) && (type == 0 || type == 2)) {
                creator->skillID = 0;
                creator->skillStatus = 0;
            }
#endif
            if (m_effElm) {
                if (m_effElm->m_delFlag) {
                    holdFlag = 0;

#ifdef VERSION_US
                    if (ccCheckTarget(creator) && (type == 0 || type == 2)) {
                        creator->skillID = 0;
                        creator->skillStatus = 0;
                    }
#endif

                    endFlag = 1;
                }
            }
        }
        else {
            if (count == DAMAGE) {
#ifdef VERSION_US
                ccSkillDamage2(creator, target, tPos, tType, acFlag, ID);
#else
                ccSkillDamage2(creator, target, tPos0, tType, acFlag, ID);
#endif

                if (checkCameraShakeRange(cPos)) {
                    if (level == 1) {
                        cameraShake(0, 2, 20, 0);
                    }
                    else {
                        cameraShake(2, 2, 30, 2);
                    }

                    ccMenu->menuNoiz->SetNoizBs(20);
                }
            }

#ifndef VERSION_US
            if (count == FREE && ccCheckTarget(creator) && (type == 0 || type == 2)) {
                creator->skillID = 0;
                creator->skillStatus = 0;
            }
#endif

            if (count == END) {
                holdFlag = 0;

                endFlag = 1;

#ifdef VERSION_US
                if (ccCheckTarget(creator) && (type == 0 || type == 2)) {
                    creator->skillID = 0;
                    creator->skillStatus = 0;
                }
#endif
            }
        }
    }
#endif
    else {
        if (count == DAMAGE) {
#ifdef VERSION_JP
            ccSkillDamage2(creator, target, tPos, tType, ID);
            if (checkCameraShakeRange(cPos)) {
                if (level == 1) {
                    cameraShake(0, 2, 20, 0);
                }
                else {
                    cameraShake(2, 2, 30, 2);
                }

                ccMenu->menuNoiz->SetNoizBs(20);
            }
#elif defined(VERSION_US)
            ccSkillDamage2(creator, target, tPos, tType, acFlag, ID);
#else
            ccSkillDamage2(creator, target, tPos0, tType, acFlag, ID);
#endif
        }

#if defined(VERSION_KR) || defined(VERSION_PAL)
        if (count == FREE && ccCheckTarget(creator) && (type == 0 || type == 2)) {
            creator->skillID = 0;
            creator->skillStatus = 0;
        }
#endif

        if (count == END) {
            holdFlag = 0;

            endFlag = 1;

#ifdef VERSION_JP
            if (creator && (type == 0 || type == 2)) {
                creator->skillID = 0;
                creator->skillStatus = 0;
            }
#elif defined(VERSION_US)
            if (ccCheckTarget(creator) && (type == 0 || type == 2)) {
                creator->skillID = 0;
                creator->skillStatus = 0;
            }
#endif
        }
    }
}

int ccCheckTargetConditionBySkill(ccChar* tp, int sid)
{
    ccCondition* cd;
    ccBattleAbility* ba;
    ccAttribute* at;

    cd = tp->GetCondition();

    if (tp->base->type & 0x60) {
        ba = &((ccEnemyParam*)tp->personality)->temp.battleAbility;
        at = &((ccEnemyParam*)tp->personality)->temp.attribute;
    }
    else if (tp->base->type & 0x80) {
        ba = &((ccBossParam*)tp->personality)->temp.battleAbility;
        at = &((ccBossParam*)tp->personality)->temp.attribute;
    }
    else if (tp->base->type & 4) {
        ba = &((ccSpcParam*)tp->personality)->temp.battleAbility;
        at = &((ccSpcParam*)tp->personality)->temp.attribute;
    }
    else {
        return -1;
    }

    switch (sid) {
    case 156:
        if (cd->poison > 0) {
            return cd->poison;
        }
        break;

    case 157:
        if (cd->paralysis > 0) {
            return cd->paralysis;
        }
        break;

    case 158:
        if (!(cd->speedValue <= 0.0f)) {
            return cd->speed;
        }
        break;

    case 159:
        if (cd->charm > 0) {
            return cd->charm;
        }
        break;

    case 160:
        if (cd->sleep > 0) {
            return cd->sleep;
        }
        break;

    case 161:
        if (cd->confusion > 0) {
            return cd->confusion;
        }
        break;

    case 162:
        if (cd->curse > 0) {
            return cd->curse;
        }
        break;

    case 163:
        if (ba->pAtk < 0) {
            return ba->pAtk;
        }
        break;

    case 164:
        if (ba->pDef < 0) {
            return ba->pDef;
        }
        break;

    case 165:
        if (ba->pHit < 0) {
            return ba->pHit;
        }
        break;

    case 166:
        if (ba->mAtk < 0) {
            return ba->mAtk;
        }
        break;

    case 167:
        if (ba->mDef < 0) {
            return ba->mDef;
        }
        break;

    case 168:
        if (ba->mHit < 0) {
            return ba->mHit;
        }
        break;

    case 169:
        if (at->soil < 0) {
            return at->soil;
        }
        break;

    case 170:
        if (at->water < 0) {
            return at->water;
        }
        break;

    case 171:
        if (at->fire < 0) {
            return at->fire;
        }
        break;

    case 172:
        if (at->wind < 0) {
            return at->wind;
        }
        break;

    case 173:
        if (at->thunder < 0) {
            return at->thunder;
        }
        break;

    case 174:
        if (at->dark < 0) {
            return at->dark;
        }
        break;

    case 175:
        return cd->regeneHP;

    case 176:
        return cd->regeneSP;

    case 177:
        if (!(cd->speedValue <= 1.0f)) {
            return cd->speed;
        }
        break;

    case 181:
        if (ba->pAtk > 0) {
            return ba->pAtk;
        }
        break;

    case 182:
        if (ba->pDef > 0) {
            return ba->pDef;
        }
        break;

    case 183:
        if (ba->pHit > 0) {
            return ba->pHit;
        }
        break;

    case 184:
        if (ba->mAtk > 0) {
            return ba->mAtk;
        }
        break;

    case 185:
        if (ba->mDef > 0) {
            return ba->mDef;
        }
        break;

    case 186:
        if (ba->mHit > 0) {
            return ba->mHit;
        }
        break;

    case 187:
        if (at->soil > 0) {
            return at->soil;
        }
        break;

    case 188:
        if (at->water > 0) {
            return at->water;
        }
        break;

    case 189:
        if (at->fire > 0) {
            return at->fire;
        }
        break;

    case 190:
        if (at->wind > 0) {
            return at->wind;
        }
        break;

    case 191:
        if (at->thunder > 0) {
            return at->thunder;
        }
        break;

    case 192:
        if (at->dark > 0) {
            return at->dark;
        }
        break;
    }

    return 0;
}
