#include "include_asm.h"
#include "cchalt.h"
#include "source/skill.h"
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
#include "system/libccs.h"
#include "system/libccs2.h"
#include "system/libcc3d.h"
#include "system/thread.h"
#include "system/system.h"
#include "math.h"
#include "string.h"
#include "stdlib.h"

class ccSkill;

class ccAnimateObject {
public:
    /* 0x00 */ float m_startFade;
    /* 0x04 */ float m_endFade;
    /* 0x08 */ float m_fadeSpd;
    /* 0x0C */ float m_fadeAccel;
    /* 0x10 */ int m_fadeFlag;
    /* 0x20 */ sceVu0FVECTOR m_startScale;
    /* 0x30 */ sceVu0FVECTOR m_endScale;
    /* 0x40 */ sceVu0FVECTOR m_scaleSpd;
    /* 0x50 */ sceVu0FVECTOR m_scaleAccel;
    /* 0x60 */ int m_scaleFlag;
    /* 0x70 */ sceVu0FVECTOR m_accel;
    /* 0x80 */ sceVu0FVECTOR m_startSpeed;
    /* 0x90 */ sceVu0FVECTOR m_endSpeed;
    /* 0xA0 */ int m_posFlag;
    /* 0xA4 */ int m_accelFlag;
    /* 0xB0 */ sceVu0FVECTOR m_pos;
    /* 0xC0 */ sceVu0FVECTOR m_dirc;
    /* 0xD0 */ sceVu0FVECTOR m_offset;
    /* 0xE0 */ sceVu0FVECTOR m_speed;
    /* 0xF0 */ sceVu0FVECTOR m_sp;
    /* 0x100 */ sceVu0FVECTOR m_ep;
    /* 0x110 */ sceVu0FVECTOR m_scale;
    /* 0x120 */ float m_transparency;

    void SetFade(float s, float e, float t);
    void AnimateFade();
}; /* size 0x130 */
typedef char check_size_ccAnimateObject[sizeof(ccAnimateObject) == 0x130 ? 1 : -1];

class ccEffectElement : public ccAnimateObject {
public:
    /* 0x130 */ ccSkill* m_skillPtr;
    /* 0x134 */ ccChar* m_target;
    /* 0x138 */ int m_level;
    /* 0x13C */ int m_endFlag;
    /* 0x140 */ int m_delFlag;
    /* 0x144 */ int m_life;
    /* 0x148 */ int m_attr;
    /* 0x14C */ int m_count;
    /* 0x150 */ int m_proccess;
    /* 0x154 */ int m_status[4];
    /* 0x164 */ int m_interval;
    /* 0x170 */ sceVu0FVECTOR m_accel;
    /* 0x180 */ float (*m_syncPos)[4];
    /* 0x184 */ float (*m_syncDirc)[4];
}; /* size 0x190 */
typedef char check_size_ccEffectElement[sizeof(ccEffectElement) == 0x190 ? 1 : -1];

class FreeTemp {
public:
    union {
        float f;
        int i;
        short s[2];
        char c[4];
    };
}; /* size 0x4 */

class ccEffect {
public:
    /* 0x00 */ sceVu0FVECTOR pos;
    /* 0x10 */ sceVu0FVECTOR offset;
    /* 0x20 */ sceVu0FVECTOR rot;
    /* 0x30 */ sceVu0FVECTOR speed;
    /* 0x40 */ sceVu0FVECTOR scale;
    /* 0x50 */ sceVu0FVECTOR posT;
    /* 0x60 bit 0 */ unsigned char distSW : 1;
    /* 0x60 bit 1 */ unsigned char dispSW : 1;
    /* 0x60 bit 2 */ unsigned char pauseSW : 1;
    /* 0x60 bit 3 */ unsigned char endFlag : 1;
    /* 0x60 bit 4 */ unsigned char zyxFlag : 1;
    /* 0x60 bit 5 */ int level : 4;
    /* 0x64 */ int param;
    /* 0x68 */ int flags;
    /* 0x6C */ short id;
    /* 0x6E */ short status;
    /* 0x70 */ short lifeTime;
    /* 0x72 */ short age;
    /* 0x74 */ short cnt;
    /* 0x76 */ unsigned short texAnmPat;
    /* 0x78 */ unsigned short rotSpeed[4];
    /* 0x80 */ float velocity;
    /* 0x84 */ float transparency;
    /* 0x88 */ ccChar* targetPtr;
    /* 0x8C */ void* effPtr;
    /* 0x90 */ float (*posPtr)[4];
    /* 0x94 */ float (*rotPtr)[4];
    /* 0x98 */ ccEffect* linkPtr;
    /* 0x9C */ ccLayer* layer;
    /* 0xA0 */ FreeTemp temp[4];
    /* 0xB0 */ unsigned int sn;
}; /* size 0xC0 */
typedef char check_size_ccEffect[sizeof(ccEffect) == 0xC0 ? 1 : -1];

class ccNoiz {
public:
    void SetNoizBs(int);
};

#define ZERO_VECTOR(v) __asm__ volatile("sqc2 $vf0, 0x0(%0)" : : "r"(v))

class ccAI {
public:
    void ChatMessageAttack(ccChar*, int, int);
    void ChatMessageAttributeCritical();
};

ccEffectElement* ccSkillTornadeElementsGenerate(ccSkill* skillPtr, int level);
ccEffectElement* ccFallElementGenerate(ccSkill* skillPtr, int atr, int level);
ccEffectElement* ccConvergenceElementGenerate(ccSkill* skillPtr, int attr, int level);
ccEffectElement* ccUpheavalElementGenerate(ccSkill* skillPtr, int level);
ccEffectElement* ccSummonsElementGenerate(ccSkill* skillPtr, int attr, int level);
ccEffect* ccNewEffect(int e);
int effMagicAttackSign(ccChar* tp, int atr);
ccEffect* effMeteoFireBall2(float* p, ccChar* t, int atr);
ccEffect* effSkillChargeObject(ccChar* tp, int atr, int lvl);
ccEffect* effSkillTornadeRingsPos(float* tpos, int atr, int level);
ccEffect* effRadiateSomething(float* p, float* r, float v, int atr, int n);
ccEffect* effSmokeElectric(float* p, float* r, float v, float s, int n);
ccEffect* effSmokeIce(float* p, float* r, float v, float s, int n);
ccEffect* effSmokeLeaf(float* p, float* r, float v, float s, int n);
ccEffect* effSmokeSmoke(float* p, float* r, float v, float s, int n);
ccEffect* effSmokeSparks(float* p, float* r, float v, float s, int n);
void effSkillBreakSE(float* pos, int attr);
ccEffect* effSBLockon(float* p);
ccEffect* effSummonsElement(float* p, float ofs, float dd, int atr, int sp);
ccEffect* effSummonsRing(float* p, int atr, int lvl, int sw);
ccEffect* effTCDrillMissile(float* p, float* c, int size);
void startParticleEffect(ccChar* cp, int num);
int ccCheckObjectSize(ccChar* tptr);
void effSkillTornadeSmoke(float*, float*, int, int);
void ccSeOn3DNote(int, float*, char);
extern short FallSystemLevelTbl[4];
extern short fsDelay[4];
extern ccParticleGeneratorParam particleGeneratorTbl[];

void ccParticleAttributeCritical(ccChar*);
ccEnemyParamData* ccGetEnemyParam(int);
void ccWordsPlay(int, ccChar*);
extern "C" int CheckCharAttribute__6ccCharFi(ccChar*, int);

class ccSkill {
public:
    /* 0x00 */ int ID;
    /* 0x04 */ ccSkill* next;
    /* 0x08 */ ccSkillParam* param;
    /* 0x0C bit 0 */ short type : 4;
    /* 0x0C bit 4 */ short endFlag : 2;
    /* 0x0C bit 6 */ unsigned char conFlag : 1;
    /* 0x0C bit 7 */ unsigned char unwired : 1;
    /* 0x0D bit 0 */ unsigned char holdFlag : 1;
    /* 0x0D bit 1 */ unsigned char successFlag : 1;
    /* 0x10 */ int level;
    /* 0x14 */ short count;
    /* 0x16 */ short trigger;
    /* 0x18 */ short step;
    /* 0x1A */ short effNum;
    /* 0x1C */ int atkCnt;
    /* 0x20 */ int tempCnt;
    /* 0x24 */ int skillType;
    /* 0x28 */ int tType;
    /* 0x2C */ int cParam;
    /* 0x30 */ sceVu0FVECTOR cPos;
    /* 0x40 */ sceVu0FVECTOR cDirc;
    /* 0x50 */ float cHeight;
    /* 0x54 */ short acFlag;
    /* 0x60 */ sceVu0FVECTOR tPos;
    /* 0x70 */ ccChar* creator;
    /* 0x74 */ ccChar* target;
    /* 0x78 */ ccClump* clump;
    /* 0x7C */ ccStream* nCcs;
    /* 0x80 */ ccAnm* nTrack;
    /* 0x84 */ ccEffect* effPtr[8];
    /* 0xA4 */ ccEffectElement* m_effElm;

    ccSkill(int);
    ~ccSkill();
    int Main();
    void NoteEventAffect(unsigned int);
    void ConditionModifySystem();
    void HealingSystem();
    void RecoverySystem();
    void TornadoSystem();
    void FallSystem();
    void ConvergenceSystem();
    void UpheavalSystem();
    void SummonsSystem();
}; /* size 0xB0 */
typedef char check_size_ccSkill[sizeof(ccSkill) == 0xB0 ? 1 : -1];

extern int SkillEntryNum;
extern ccSkill* nowSkillPtr;
extern ccSkill* SkillEntryTop;
extern ccSkill* SkillEntryTail;
extern ccStream* xnote_ccs;
extern ccChar* cmndPcRoot;
extern ccChar* cmndEneRoot;
int ccTransPosW2P(float*, float*);

void ccThSkill(void*);
void ccThSkillDelete(void*);
int ccSkillCheck(ccChar*);
int ccSkillCostCheck(ccChar*, int);
int ccSkillCostCheck(ccChar*, ccSkillParam*);
int ccSkillAttributeCheck(int);
int ccSkillAttributeCheck(ccSkillParam*);
int ccSkillCostConsume(ccChar*, ccSkillParam*);
int ccSkillRangeCheck(int, float);
int ccSkillRangeCheck(ccSkillParam*, float);
int ccSkillRecoveryCheck(int);
void ccSkillRequest(ccChar*, ccChar*, int);
void ccItemSkillCompel(ccChar*, ccChar*, int, int);
void ccItemSkillRequest(ccChar*, ccChar*, int, int);
void ccItemSkillRequestParam(ccChar*, ccChar*, int, int, int);
void ccSkillRequestParam(ccChar*, ccChar*, int, int);
ccSkill* _ccSkillRequest(ccChar*, ccChar*, int, int);
int ccSkillEntryCheck(ccSkill*);
void ccSkillCheckNote(ccAnmNote*);
int ccSkillCheckTypeAttribute(int);
int ccSkillCheckType(ccSkillParam*);
int _ccSkillCheckType(int);
int ccGetArmsEffectAttribute(int);
int ccSkillDamage(ccChar*, ccChar*, ccSkill*);
int ccSkillDamage(ccChar*, ccChar*, ccSkillParam*, int);
int ccSkillDamage(ccChar*, ccChar*, short&, int);
int ccSkillDamage(ccChar*, ccChar*, ccSkillParam*, short&, int);
int ccSkillDamage(ccChar*, float*, int, int);
int ccSkillDamage(ccChar*, float*, int, ccSkillParam*, int);
int ccSkillDamage2(ccChar*, ccChar*, float*, int, short&, int);
int ccSkillDamage2(ccChar*, ccChar*, float*, int, ccSkillParam*, short&, int);
int ccSkillRecovery(ccChar*, ccChar*, int, int);
int ccSkillRecovery(ccChar*, float*, int, int);
int ccSkillHold(ccChar*, ccChar*, int);
int ccSkillHold(ccChar*, ccChar*, ccSkillParam*);
int ccSkillHold(ccChar*, float*, int, int);
int ccSkillHold(ccChar*, float*, int, ccSkillParam*);
int ccSkillModifyCondition(ccChar*, ccChar*, int, int, int);
int ccSkillModifyCondition(ccChar*, float*, int, int, int, int);
void _ccSkillModifyCondition(ccChar*, ccChar*, int);
int ccCheckTargetConditionBySkill(ccChar*, int);
void effPhysicalSkillHitShockWave(float*, int);
void effHealSkill(ccChar*, int);
ccEffect* effCure(ccChar*);
ccEffect* effSanity(ccChar*);
ccEffect* effResurrect(ccChar*);
ccEffect* effSkillStart(ccChar*, int, int, int);
int ccCheckConditionSkillSuccess(ccChar*, int);
class ccDamUprStr;
ccDamUprStr* ccEntryFlyFontNew(int, int, float*, ccChar*, float, float);
extern "C" int CalcBattleDamage__6ccCharFP6ccCharP12ccSkillParamfi(ccChar*, ccChar*, ccSkillParam*, float, int);
void ccSeSetParamSPC(unsigned int, ccChar*);

ccSkillParam* ccGetSkillParam(int);
int ccSkillCheckType(int);

#ifdef NON_MATCHING
void ccThSkill(void* data)
{
    ccSkill* np;
    ccSkill* sp;
    ccTscb* tsm;
    tsm = (ccTscb*)data;
    tsm->name = "SKILL";
    tsm->func = ccThSkillDelete;
    tsm->tmng = 0;
    SkillEntryTop = 0;
    SkillEntryTail = 0;
    SkillEntryNum = 0;
    xnote_ccs = ccStream::GetCCSAdrs("xnote");
    for (;;) {
        tsm->Breath(1);
        sp = SkillEntryTop;
        while (sp) {
            np = sp->next;
            if (sp->Main()) {
                delete sp;
            }
            sp = np;
        }
    }
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/skill", ccThSkill__FPv);
#endif

void ccThSkillDelete(void*)
{
    ccSkill* np;
    ccSkill* sp;
    sp = SkillEntryTop;
    while (sp) {
        np = sp->next;
        delete sp;
        sp = np;
    }
}

#ifdef NON_MATCHING
int ccSkillCheck(ccChar* cp)
{
    ccSkill* np;
    ccSkill* sp;
    sp = SkillEntryTop;
    while (sp) {
        np = sp->next;
        if (sp->creator == cp && sp->ID && sp->endFlag == 0 && (cp->base->type & 0x0700000F)) {
            if (sp->unwired == 1 || (ccGetSkillParam(sp->ID)->type & 1) || ((ccGetSkillParam(sp->ID)->type & 2) && plw.pw->actNum == 17) || plw.pw->actNum == 18) {
                return sp->ID;
            }
        }
        sp = np;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/skill", ccSkillCheck__FP6ccChar);
#endif

int ccSkillCostCheck(ccChar* cp, int id)
{
    return ccSkillCostCheck(cp, ccGetSkillParam(id));
}

int ccSkillCostCheck(ccChar* cp, ccSkillParam* param)
{
    return cp->SP >= param->cost;
}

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

int ccSkillCostConsume(ccChar* cp, ccSkillParam* param)
{
    if (cp->SP < param->cost) {
        return 0;
    }
    cp->SP -= param->cost;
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

void ccItemSkillRequest(ccChar* cp, ccChar* tp, int id, int anm)
{
    if (id == -1) {
        return;
    }
    _ccSkillRequest(cp, tp, id, anm ? 2 : 1);
}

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

#ifdef NON_MATCHING
ccSkill* _ccSkillRequest(ccChar* cp, ccChar* tp, int id, int type)
{
    ccBattleAbility* tbtElm;
    ccBattleAbility* tbt;
    int adef;
    int atr;
    char name[20];
    int sf;
    ccSkill* np;
    ccSkill* sp;
    if (type == 0 || type == 2) {
        np = SkillEntryTop;
        while (np) {
            if (np->creator == cp && np->ID == 1) {
                cp->skillStatus = 0;
                np->endFlag = 1;
            }
            np = np->next;
        }
        if (type == 0 && id >= 2 && !(ccGetSkillParam(id)->type & 0x50000) && id != 178 && id != 179 && id != 180) {
            cp->SP -= ccGetSkillParam(id)->cost;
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
        if (ccCheckTarget(tp)) {
            sceVu0CopyVector(sp->tPos, tp->pos);
            sp->tType = tp->base->type;
            if (cp != tp && id != 1 && !(ccGetSkillParam(id)->type & 0x30000) && id != 178 && id != 179 && id != 180 && (type == 0 || type == 2)) {
                effSkillStart(tp, id, type == 2 ? 1 : 0, 1);
            }
        }
        sp->skillType = ccGetSkillParam(id)->type;
        if ((sp->skillType & 0x30000) && id != 178 && id != 179 && id != 180) {
            sp->conFlag = 1;
        }
        sf = 1;
        if (type == 1) {
            effSkillStart(cp, id, 1, 0);
        }
        else {
            if (type == 2) {
                sf = 9;
            }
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
            sp->nTrack->funcNoteProcess = ccSkillCheckNote;
        }
        if (id != 1 && !(sp->skillType & 0x70000) && (type == 0 || type == 2) && (cp->base->type & 5) && ccCheckTarget(tp)) {
            if (tp->base->type & 0xE0) {
                if (tp->base->type & 0x60) {
                    tbtElm = &((ccEnemyParam*)tp->personality)->real.battleAbility;
                    tbt = &ccGetEnemyParam(tp->base->id)->elm.battleAbility;
                    adef = ccGetEnemyParam(tp->base->id)->Exdefense;
                }
                else if (tp->base->type & 0x80) {
                    tbtElm = &((ccBossParam*)tp->personality)->real.battleAbility;
                    tbt = &ccGetBossParam(tp->base->id)->elm.battleAbility;
                    adef = ccGetBossParam(tp->base->id)->Exdefense;
                }
                else {
                    return sp;
                }
                if ((!(adef & 1) || !(sp->skillType & 1) || tbtElm->pDef < tbt->pDef) && (!(adef & 2) || !(sp->skillType & 2) || tbtElm->mDef < tbt->mDef)) {
                    atr = ccSkillAttributeCheck(ccGetSkillParam(id));
                    if (atr != -1 && atr == CheckCharAttribute__6ccCharFi(tp, 1) && (rand() >> 3) % 100 < 50) {
                        sp->acFlag = 1;
                    }
                }
            }
        }
    }
    return sp;
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/skill", _ccSkillRequest__FP6ccCharP6ccCharii);
#endif

int ccSkillEntryCheck(ccSkill* ptr)
{
    ccSkill* sp;
    for (sp = SkillEntryTop; sp; sp = sp->next) {
        if (sp == ptr) {
            return 1;
        }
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
    successFlag = 0;
    acFlag = 0;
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
    __asm__ volatile("sq $zero, 0x0(%0)" : : "r"(cDirc));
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

#ifdef NON_MATCHING
int ccSkill::Main()
{
    int flag;
    flag = endFlag;
    if (flag) {
        return (char)flag;
    }
    if (creator && (!ccCheckTarget(creator) || (creator->condition.dead != 0 && creator->condition.dead != 1))) {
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
    if ((type == 0 || type == 2) && (!ccCheckTarget(creator) || creator->condition.dead) && (ccGetSkillParam(ID)->type & 1)) {
        endFlag = -1;
        return endFlag;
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
        case 0x121:
        case 0x122:
        case 0x123:
        case 0x124:
        case 0x125:
        case 0x126:
            SummonsSystem();
            break;
        default:
            if (creator && ccCheckTarget(creator) && (type == 0 || type == 2)) {
                if (creator->base->type & 5) {
                    creator->skillID = 0;
                    creator->skillStatus = 0;
                }
            }
            endFlag = 1;
            break;
        }
    }
    else if (ID) {
        endFlag = 1;
    }
    if (holdFlag) {
        if (ccCheckTarget(target)) {
            ccSkillHold(creator, target, ID);
        }
        else {
            ccSkillHold(creator, tPos, tType, ID);
        }
    }
    count++;
    return endFlag;
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/skill", Main__7ccSkillFv);
#endif

#ifdef NON_MATCHING
void ccSkill::NoteEventAffect(unsigned int a)
{
    short p3;
    short p2;
    short p1;
    switch (a) {
    case 1:
    case 3:
        if (ccCheckTarget(target) && !target->condition.dead) {
            ccSkillDamage(creator, target, acFlag, ID);
        }
        else {
            ccSkillDamage(creator, tPos, tType, ID);
        }
        break;
    case 2:
    case 4:
        if (ccCheckTarget(target)) {
            p3 = 0;
            p2 = 0;
            p1 = 1;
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
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/skill", NoteEventAffect__7ccSkillFUi);
#endif

#ifdef NON_MATCHING
void ccSkillCheckNote(ccAnmNote* note)
{
    ccSkill* sp;
    int atr;
    sp = nowSkillPtr;
    atr = ccGetSkillParam(sp->ID)->type & 0xFC;
    switch (note->event) {
    case 0x8002:
        effPhysicalSkillHitShockWave(sp->tPos, atr);
        break;
    case 0x8005:
        sp->NoteEventAffect(note->param);
        break;
    case 1:
    case 2:
        if (sp->creator->base->type & 7) {
            ccSeSetParamSPC(note->param, sp->creator);
        }
        break;
    case 0x8003:
        break;
    }
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/skill", ccSkillCheckNote__FP9ccAnmNote);
#endif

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

#ifdef NON_MATCHING
int ccSkillDamage(ccChar* attacker, ccChar* target, ccSkill* sp)
{
    if (!ccSkillEntryCheck(sp)) {
        return 0;
    }
    return ccSkillDamage(attacker, target, sp->param, sp->acFlag, sp->ID);
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/skill", ccSkillDamage__FP6ccCharP6ccCharP7ccSkill);
#endif

int ccSkillDamage(ccChar* attacker, ccChar* target, ccSkillParam* skillParam, int skillID)
{
    short acFlag = 0;
    return ccSkillDamage(attacker, target, skillParam, acFlag, skillID);
}

int ccSkillDamage(ccChar* attacker, ccChar* target, short& acFlag, int skillID)
{
    return ccSkillDamage(attacker, target, ccGetSkillParam(skillID), acFlag, skillID);
}

#ifdef NON_MATCHING
int ccSkillDamage(ccChar* attacker, ccChar* target, ccSkillParam* skillParam, short& acFlag, int sid)
{
    struct S {
        float dist;
        sceVu0FVECTOR pos0;
        sceVu0FVECTOR pos1;
    };
    short damage;
    float dmgRate;
    float range;
    int hitRate;
    int halfDmgFlag;
    int result;
    int rType;
    int tType;
    ccChar* cmnd;
    S* s;
    s = (S*)ccSpadAlloc(sizeof(S));
    result = 0;
    hitRate = -1;
    if (!ccCheckTarget(attacker) || (attacker->condition.dead != 0 && attacker->condition.dead != 1) || !ccCheckTarget(target) || target->condition.dead) {
        ccSys->spadAdrs = (unsigned int)s;
        return 0;
    }
    halfDmgFlag = skillParam->type & 0x8000;
    tType = target->base->type;
    range = skillParam->targetRange;
    if (!(range <= 0.0f)) {
        if (skillParam->type & 0x2000) {
            sceVu0CopyVector(s->pos0, attacker->posP);
        }
        else {
            sceVu0CopyVector(s->pos0, target->posP);
        }
        if (tType & 6) {
            cmnd = cmndPcRoot;
        }
        else if (tType & 0xE0) {
            cmnd = cmndEneRoot;
        }
        else {
            ccSys->spadAdrs = (unsigned int)s;
            return 0;
        }
        while (cmnd) {
            if ((tType & cmnd->base->type) && !cmnd->condition.dead) {
                sceVu0CopyVector(s->pos1, cmnd->posP);
                sceVu0SubVector(s->pos1, s->pos1, s->pos0);
                s->pos1[2] = 0.0f;
                s->pos1[3] = 1.0f;
                s->dist = sqrtf(sceVu0InnerProduct(s->pos1, s->pos1)) - cmnd->base->width;
                if (s->dist <= range) {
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
                    damage = CalcBattleDamage__6ccCharFP6ccCharP12ccSkillParamfi(attacker, cmnd, skillParam, dmgRate, hitRate);
                    cmnd->EntryAffect(attacker, 1, damage, sid, 0);
                    if (target == cmnd) {
                        if ((attacker->base->type & 6) && attacker->base->id && ((ccSpcChar*)attacker)->partyFlag) {
                            if (((ccSpcChar*)attacker)->ai && (target->base->type & 0xE0)) {
                                ((ccSpcChar*)attacker)->ai->ChatMessageAttack(target, damage, sid);
                            }
                        }
                    }
                    result++;
                }
            }
            cmnd = cmnd->cmndLink;
        }
    }
    else {
        if (acFlag == 1) {
            ccParticleAttributeCritical(target);
            if (attacker->base->id) {
                ((ccSpcChar*)attacker)->ai->ChatMessageAttributeCritical();
            }
            hitRate = 100;
            acFlag = -1;
        }
        dmgRate = acFlag ? 2.0f : 1.0f;
        damage = CalcBattleDamage__6ccCharFP6ccCharP12ccSkillParamfi(attacker, target, skillParam, dmgRate, hitRate);
        target->EntryAffect(attacker, 1, damage, sid, 0);
        if ((attacker->base->type & 6) && attacker->base->id && ((ccSpcChar*)attacker)->partyFlag) {
            if (((ccSpcChar*)attacker)->ai && (target->base->type & 0xE0)) {
                ((ccSpcChar*)attacker)->ai->ChatMessageAttack(target, damage, sid);
            }
        }
        result = 1;
    }
    ccSys->spadAdrs = (unsigned int)s;
    return result;
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/skill", ccSkillDamage__FP6ccCharP6ccCharP12ccSkillParamRsi);
#endif

int ccSkillDamage(ccChar* attacker, float* tPos, int tType, int skillID)
{
    return ccSkillDamage(attacker, tPos, tType, ccGetSkillParam(skillID), skillID);
}

#ifdef NON_MATCHING
int ccSkillDamage(ccChar* attacker, float* tPos, int tType, ccSkillParam* skillParam, int sid)
{
    struct S {
        float dist;
        sceVu0FVECTOR pos0;
        sceVu0FVECTOR pos1;
    };
    float range;
    int result;
    ccChar* cmnd;
    S* s;

    s = (S*)ccSpadAlloc(sizeof(S));
    result = 0;
    if (!ccCheckTarget(attacker) || (attacker->condition.dead != 0 && attacker->condition.dead != 1)) {
        ccSys->spadAdrs = (unsigned int)s;
        return 0;
    }
    range = skillParam->targetRange;
    if (!(range <= 0.0f)) {
        if (skillParam->type & 0x2000) {
            sceVu0CopyVector(s->pos0, attacker->posP);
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
            ccSys->spadAdrs = (unsigned int)s;
            return 0;
        }
        while (cmnd) {
            if ((tType & cmnd->base->type) && !cmnd->condition.dead) {
                sceVu0CopyVector(s->pos1, cmnd->posP);
                sceVu0SubVector(s->pos1, s->pos1, s->pos0);
                s->pos1[2] = 0.0f;
                s->pos1[3] = 1.0f;
                s->dist = sqrtf(sceVu0InnerProduct(s->pos1, s->pos1)) - cmnd->base->width;
                if (s->dist <= range) {
                    cmnd->EntryAffect(
                        attacker,
                        1,
                        CalcBattleDamage__6ccCharFP6ccCharP12ccSkillParamfi(attacker, cmnd, skillParam, (skillParam->type & 0x8000) ? 0.5f : 1.0f, -1),
                        sid,
                        0
                    );
                    result++;
                }
            }
            cmnd = cmnd->cmndLink;
        }
    }
    ccSys->spadAdrs = (unsigned int)s;
    return result;
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/skill", ccSkillDamage__FP6ccCharPfiP12ccSkillParami);
#endif

int ccSkillDamage2(ccChar* attacker, ccChar* target, float* tPos, int tType, short& acFlag, int skillID)
{
    return ccSkillDamage2(attacker, target, tPos, tType, ccGetSkillParam(skillID), acFlag, skillID);
}

#ifdef NON_MATCHING
int ccSkillDamage2(ccChar* attacker, ccChar* target, float* tPos, int tType, ccSkillParam* skillParam, short& acFlag, int sid)
{
    struct S {
        float dist;
        sceVu0FVECTOR pos0;
        sceVu0FVECTOR pos1;
    };
    short damage;
    float dmgRate;
    float range;
    int hitRate;
    int halfDmgFlag;
    int result;
    int rType;
    ccChar* cmnd;
    S* s;
    s = (S*)ccSpadAlloc(sizeof(S));
    result = 0;
    hitRate = -1;
    if (!ccCheckTarget(attacker) || (attacker->condition.dead != 0 && attacker->condition.dead != 1)) {
        ccSys->spadAdrs = (unsigned int)s;
        return 0;
    }
    halfDmgFlag = skillParam->type & 0x8000;
    range = skillParam->targetRange;
    if (!(range <= 0.0f)) {
        if (skillParam->type & 0x2000) {
            sceVu0CopyVector(s->pos0, attacker->posP);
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
            ccSys->spadAdrs = (unsigned int)s;
            return 0;
        }
        while (cmnd) {
            if ((tType & cmnd->base->type) && !cmnd->condition.dead) {
                sceVu0CopyVector(s->pos1, cmnd->posP);
                sceVu0SubVector(s->pos1, s->pos1, s->pos0);
                s->pos1[2] = 0.0f;
                s->pos1[3] = 1.0f;
                s->dist = sqrtf(sceVu0InnerProduct(s->pos1, s->pos1)) - cmnd->base->width;
                if (s->dist <= range) {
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
                    damage = CalcBattleDamage__6ccCharFP6ccCharP12ccSkillParamfi(attacker, cmnd, skillParam, dmgRate, hitRate);
                    cmnd->EntryAffect(attacker, 1, damage, sid, 0);
                    if (target == cmnd) {
                        if ((attacker->base->type & 6) && attacker->base->id && ((ccSpcChar*)attacker)->partyFlag) {
                            if (((ccSpcChar*)attacker)->ai && (target->base->type & 0xE0)) {
                                ((ccSpcChar*)attacker)->ai->ChatMessageAttack(target, damage, sid);
                            }
                        }
                    }
                    result++;
                }
            }
            cmnd = cmnd->cmndLink;
        }
    }
    else if (ccCheckTarget(target)) {
        if (acFlag == 1) {
            ccParticleAttributeCritical(target);
            if (attacker->base->id) {
                ((ccSpcChar*)attacker)->ai->ChatMessageAttributeCritical();
            }
            hitRate = 100;
            acFlag = -1;
        }
        dmgRate = acFlag ? 2.0f : 1.0f;
        damage = CalcBattleDamage__6ccCharFP6ccCharP12ccSkillParamfi(attacker, target, skillParam, dmgRate, hitRate);
        target->EntryAffect(attacker, 1, damage, sid, 0);
        if ((attacker->base->type & 6) && attacker->base->id && ((ccSpcChar*)attacker)->partyFlag) {
            if (((ccSpcChar*)attacker)->ai && (target->base->type & 0xE0)) {
                ((ccSpcChar*)attacker)->ai->ChatMessageAttack(target, damage, sid);
            }
        }
        result = 1;
    }
    ccSys->spadAdrs = (unsigned int)s;
    return result;
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/skill", ccSkillDamage2__FP6ccCharP6ccCharPfiP12ccSkillParamRsi);
#endif

#ifdef NON_MATCHING
int ccSkillRecovery(ccChar* creator, ccChar* target, int id, int param)
{
    struct S {
        float dist;
        sceVu0FVECTOR pos0;
        sceVu0FVECTOR pos1;
    };
    float range;
    int result;
    int tType;
    int rType;
    int recovery;
    ccSkillParam* skillParam;
    ccChar* cmnd;
    S* s;

    s = (S*)ccSpadAlloc(sizeof(S));
    result = 0;
    if (!creator || !ccCheckTarget(creator) || creator->condition.dead) {
        ccSys->spadAdrs = (unsigned int)s;
        return 0;
    }
    skillParam = ccGetSkillParam(id);
    tType = creator->base->type;
    range = skillParam->targetRange;
    if (!(range <= 0.0f)) {
        if (skillParam->type & 0x2000) {
            sceVu0CopyVector(s->pos0, creator->posP);
        }
        else {
            sceVu0CopyVector(s->pos0, target->posP);
        }
        if (tType & 6) {
            cmnd = cmndPcRoot;
        }
        else if (tType & 0xE0) {
            cmnd = cmndEneRoot;
        }
        else {
            ccSys->spadAdrs = (unsigned int)s;
            return 0;
        }
        while (cmnd) {
            if ((tType & cmnd->base->type) && !cmnd->condition.dead) {
                sceVu0CopyVector(s->pos1, cmnd->posP);
                sceVu0SubVector(s->pos1, s->pos1, s->pos0);
                s->pos1[2] = 0.0f;
                s->pos1[3] = 1.0f;
                s->dist = sqrtf(sceVu0InnerProduct(s->pos1, s->pos1)) - cmnd->base->width;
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
            cmnd = cmnd->cmndLink;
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
    ccSys->spadAdrs = (unsigned int)s;
    return result;
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/skill", ccSkillRecovery__FP6ccCharP6ccCharii);
#endif

#ifdef NON_MATCHING
int ccSkillRecovery(ccChar* creator, float* tPos, int id, int param)
{
    struct S {
        float dist;
        sceVu0FVECTOR pos0;
        sceVu0FVECTOR pos1;
    };
    float range;
    int result;
    int tType;
    int rType;
    int recovery;
    ccSkillParam* skillParam;
    ccChar* cmnd;
    S* s;

    s = (S*)ccSpadAlloc(sizeof(S));
    result = 0;
    if (!creator || !ccCheckTarget(creator) || creator->condition.dead) {
        ccSys->spadAdrs = (unsigned int)s;
        return 0;
    }
    skillParam = ccGetSkillParam(id);
    tType = creator->base->type;
    range = skillParam->targetRange;
    if (!(range <= 0.0f)) {
        if (skillParam->type & 0x2000) {
            sceVu0CopyVector(s->pos0, creator->posP);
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
            ccSys->spadAdrs = (unsigned int)s;
            return 0;
        }
        while (cmnd) {
            if ((tType & cmnd->base->type) && !cmnd->condition.dead) {
                sceVu0CopyVector(s->pos1, cmnd->posP);
                sceVu0SubVector(s->pos1, s->pos1, s->pos0);
                s->pos1[2] = 0.0f;
                s->pos1[3] = 1.0f;
                s->dist = sqrtf(sceVu0InnerProduct(s->pos1, s->pos1)) - cmnd->base->width;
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
            cmnd = cmnd->cmndLink;
        }
    }
    ccSys->spadAdrs = (unsigned int)s;
    return result;
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/skill", ccSkillRecovery__FP6ccCharPfii);
#endif

int ccSkillHold(ccChar* attacker, ccChar* target, int skillID)
{
    return ccSkillHold(attacker, target, ccGetSkillParam(skillID));
}

#ifdef NON_MATCHING
int ccSkillHold(ccChar* attacker, ccChar* target, ccSkillParam* skillParam)
{
    struct S {
        float dist;
        sceVu0FVECTOR pos0;
        sceVu0FVECTOR pos1;
    };
    float range;
    int result;
    int tType;
    ccChar* cmnd;
    S* s;

    s = (S*)ccSpadAlloc(sizeof(S));
    result = 0;
    tType = target->base->type;
    range = skillParam->targetRange;
    if (!(range <= 0.0f)) {
        if (skillParam->type & 0x2000) {
            sceVu0CopyVector(s->pos0, attacker->posP);
        }
        else {
            sceVu0CopyVector(s->pos0, target->posP);
        }
        if (tType & 6) {
            cmnd = cmndPcRoot;
        }
        else if (tType & 0xE0) {
            cmnd = cmndEneRoot;
        }
        else {
            ccSys->spadAdrs = (unsigned int)s;
            return 0;
        }
        while (cmnd) {
            if ((tType & cmnd->base->type) && !cmnd->condition.dead) {
                sceVu0CopyVector(s->pos1, cmnd->posP);
                sceVu0SubVector(s->pos1, s->pos1, s->pos0);
                s->pos1[2] = 0.0f;
                s->pos1[3] = 1.0f;
                s->dist = sqrtf(sceVu0InnerProduct(s->pos1, s->pos1)) - cmnd->base->width;
                if (s->dist <= range) {
                    cmnd->EntryAffect(attacker, 5, 0, 0, 0);
                    result++;
                }
            }
            cmnd = cmnd->cmndLink;
        }
    }
    else {
        target->EntryAffect(attacker, 5, 0, 0, 0);
        result = 1;
    }
    ccSys->spadAdrs = (unsigned int)s;
    return result;
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/skill", ccSkillHold__FP6ccCharP6ccCharP12ccSkillParam);
#endif

int ccSkillHold(ccChar* caster, float* tPos, int tType, int skillID)
{
    return ccSkillHold(caster, tPos, tType, ccGetSkillParam(skillID));
}

#ifdef NON_MATCHING
int ccSkillHold(ccChar* caster, float* tPos, int tType, ccSkillParam* skillParam)
{
    struct S {
        float dist;
        sceVu0FVECTOR pos0;
        sceVu0FVECTOR pos1;
    };
    float range;
    int result;
    ccChar* cmnd;
    S* s;

    s = (S*)ccSpadAlloc(sizeof(S));
    result = 0;
    range = skillParam->targetRange;
    if (!(range <= 0.0f)) {
        if (skillParam->type & 0x2000) {
            sceVu0CopyVector(s->pos0, caster->posP);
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
            ccSys->spadAdrs = (unsigned int)s;
            return 0;
        }
        while (cmnd) {
            if ((tType & cmnd->base->type) && !cmnd->condition.dead) {
                sceVu0CopyVector(s->pos1, cmnd->posP);
                sceVu0SubVector(s->pos1, s->pos1, s->pos0);
                s->pos1[2] = 0.0f;
                s->pos1[3] = 1.0f;
                s->dist = sqrtf(sceVu0InnerProduct(s->pos1, s->pos1)) - cmnd->base->width;
                if (s->dist <= range) {
                    cmnd->EntryAffect(caster, 5, 0, 0, 0);
                    result++;
                }
            }
            cmnd = cmnd->cmndLink;
        }
    }
    ccSys->spadAdrs = (unsigned int)s;
    return result;
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/skill", ccSkillHold__FP6ccCharPfiP12ccSkillParam);
#endif

#ifdef NON_MATCHING
int ccSkillModifyCondition(ccChar* caster, ccChar* target, int skillID, int item, int successFlag)
{
    struct S {
        float dist;
        sceVu0FVECTOR pos0;
        sceVu0FVECTOR pos1;
    };
    float range;
    int result;
    int tType;
    int eType;
    ccChar* cmnd;
    S* s;

    s = (S*)ccSpadAlloc(sizeof(S));
    result = 0;
    tType = target->base->type;
    range = ccGetSkillParam(skillID)->targetRange;
    eType = item == 2 ? 1 : 0;
    if (!(range <= 0.0f)) {
        sceVu0CopyVector(s->pos0, target->posP);
        if (tType & 6) {
            cmnd = cmndPcRoot;
        }
        else if (tType & 0xE0) {
            cmnd = cmndEneRoot;
        }
        else {
            ccSys->spadAdrs = (unsigned int)s;
            return 0;
        }
        while (cmnd) {
            if ((tType & cmnd->base->type) && !cmnd->condition.dead) {
                sceVu0CopyVector(s->pos1, cmnd->posP);
                sceVu0SubVector(s->pos1, s->pos1, s->pos0);
                s->pos1[2] = 0.0f;
                s->pos1[3] = 1.0f;
                s->dist = sqrtf(sceVu0InnerProduct(s->pos1, s->pos1)) - cmnd->base->width;
                if (s->dist <= range) {
                    if (successFlag || (item == 1 && (skillID == 156 || skillID == 162)) || ccCheckConditionSkillSuccess(cmnd, skillID)) {
                        _ccSkillModifyCondition(caster, cmnd, skillID);
                        effSkillStart(cmnd, skillID, eType, 1);
                        result++;
                    }
                    else {
                        sceVu0CopyVector(s->pos1, cmnd->pos);
                        ccEntryFlyFontNew(2, -1, s->pos1, cmnd, 1.0f, 1.0f);
                    }
                }
            }
            cmnd = cmnd->cmndLink;
        }
    }
    else {
        if (successFlag || (item == 1 && (skillID == 156 || skillID == 162)) || ccCheckConditionSkillSuccess(target, skillID)) {
            _ccSkillModifyCondition(caster, target, skillID);
            effSkillStart(target, skillID, eType, 1);
            result = 1;
        }
        else {
            sceVu0CopyVector(s->pos1, target->pos);
            ccEntryFlyFontNew(2, -1, s->pos1, target, 1.0f, 1.0f);
        }
    }
    ccSys->spadAdrs = (unsigned int)s;
    return result;
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/skill", ccSkillModifyCondition__FP6ccCharP6ccChariii);
#endif

#ifdef NON_MATCHING
int ccSkillModifyCondition(ccChar* caster, float* tPos, int tType, int skillID, int item, int successFlag)
{
    struct S {
        float dist;
        sceVu0FVECTOR pos0;
        sceVu0FVECTOR pos1;
    };
    float range;
    int result;
    int eType;
    ccChar* cmnd;
    S* s;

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
        }
        else {
            ccSys->spadAdrs = (unsigned int)s;
            return 0;
        }
        while (cmnd) {
            if ((tType & cmnd->base->type) && !cmnd->condition.dead) {
                sceVu0CopyVector(s->pos1, cmnd->posP);
                sceVu0SubVector(s->pos1, s->pos1, s->pos0);
                s->pos1[2] = 0.0f;
                s->pos1[3] = 1.0f;
                s->dist = sqrtf(sceVu0InnerProduct(s->pos1, s->pos1)) - cmnd->base->width;
                if (s->dist <= range) {
                    if (successFlag || (item == 1 && (skillID == 156 || skillID == 162)) || ccCheckConditionSkillSuccess(cmnd, skillID)) {
                        _ccSkillModifyCondition(caster, cmnd, skillID);
                        effSkillStart(cmnd, skillID, eType, 1);
                        result++;
                    }
                    else {
                        sceVu0CopyVector(s->pos1, cmnd->pos);
                        ccEntryFlyFontNew(2, -1, s->pos1, cmnd, 1.0f, 1.0f);
                    }
                }
            }
            cmnd = cmnd->cmndLink;
        }
    }
    ccSys->spadAdrs = (unsigned int)s;
    return result;
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/skill", ccSkillModifyCondition__FP6ccCharPfiiii);
#endif

#ifdef NON_MATCHING
void _ccSkillModifyCondition(ccChar* creator, ccChar* target, int ID)
{
    int charType;
    ccCharParamElement* baTime;
    ccCharParamElement* baTemp;
    ccCondition* cp;

    cp = &target->condition;
    if (cp->dead == 0) {
        charType = target->base->type;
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
        case 0x9C:
            cp->poison = 0x1518;
            target->conditionNum = 0;
            target->EntryAffect(creator, 0x12, 0, ID, 0);
            return;
        case 0x9D:
            if (cp->paralysis != 0) {
                target->EntryAffect(creator, 3, -1, ID, 0);
                return;
            }
            if (charType & 0xE0) {
                cp->paralysis = 0x384;
            }
            else {
                cp->paralysis = 0x1C2;
            }
            target->conditionNum = 1;
            target->EntryAffect(creator, 0x12, 0, ID, 0);
            return;
        case 0x9E:
            if (charType & 0xE0) {
                cp->speed = 0x708;
            }
            else {
                cp->speed = 0x384;
            }
            cp->speedValue = 0.5f;
            target->conditionNum = 2;
            target->EntryAffect(creator, 0x12, 0, ID, 0);
            return;
        case 0xB1:
            cp->speed = 0x2328;
            cp->speedValue = 1.75f;
            target->conditionNum = 0x16;
            target->EntryAffect(creator, 0x11, 0, ID, 0);
            return;
        case 0x9F:
            if (cp->charm != 0) {
                target->EntryAffect(creator, 3, -1, ID, 0);
                return;
            }
            if (charType & 0xE0) {
                cp->charm = 0x258;
            }
            else {
                cp->charm = 0x12C;
            }
            target->conditionNum = 3;
            target->EntryAffect(creator, 0x12, 0, ID, 0);
            return;
        case 0xA1:
            if (cp->confusion != 0) {
                target->EntryAffect(creator, 3, -1, ID, 0);
                return;
            }
            if (charType & 0xE0) {
                cp->confusion = 0x258;
            }
            else {
                cp->confusion = 0x12C;
            }
            target->conditionNum = 4;
            target->EntryAffect(creator, 0x12, 0, ID, 0);
            return;
        case 0xA0:
            if (cp->sleep != 0) {
                target->EntryAffect(creator, 3, -1, ID, 0);
                return;
            }
            if (charType & 0xE0) {
                cp->sleep = 0x384;
            }
            else {
                cp->sleep = 0x1C2;
            }
            target->conditionNum = 5;
            target->EntryAffect(creator, 0x12, 0, ID, 0);
            return;
        case 0xA2:
            cp->curse = 0x1518;
            target->conditionNum = 6;
            target->EntryAffect(creator, 0x12, 0, ID, 0);
            return;
        case 0xA3:
            if (charType & 0xE0) {
                baTime->battleAbility.pAtk = 0x708;
            }
            else {
                baTime->battleAbility.pAtk = 0x384;
            }
            baTemp->battleAbility.pAtk = ccGetSkillParam(ID)->atk;
            target->conditionNum = 7;
            target->EntryAffect(creator, 0x12, 0, ID, 0);
            return;
        case 0x12A:
        case 0xB5:
            baTemp->battleAbility.pAtk = ccGetSkillParam(ID)->atk;
            baTime->battleAbility.pAtk = 0x2328;
            target->conditionNum = 0x17;
            target->EntryAffect(creator, 0x11, 0, ID, 0);
            return;
        case 0xA4:
            if (charType & 0xE0) {
                baTime->battleAbility.pDef = 0x708;
            }
            else {
                baTime->battleAbility.pDef = 0x384;
            }
            baTemp->battleAbility.pDef = ccGetSkillParam(ID)->atk;
            target->conditionNum = 8;
            target->EntryAffect(creator, 0x12, 0, ID, 0);
            return;
        case 0x12B:
        case 0xB6:
            baTemp->battleAbility.pDef = ccGetSkillParam(ID)->atk;
            baTime->battleAbility.pDef = 0x2328;
            target->conditionNum = 0x18;
            target->EntryAffect(creator, 0x11, 0, ID, 0);
            return;
        case 0xA5:
            if (charType & 0xE0) {
                baTime->battleAbility.pHit = 0x708;
            }
            else {
                baTime->battleAbility.pHit = 0x384;
            }
            baTemp->battleAbility.pHit = ccGetSkillParam(ID)->hit;
            target->conditionNum = 9;
            target->EntryAffect(creator, 0x12, 0, ID, 0);
            return;
        case 0x12C:
        case 0xB7:
            baTemp->battleAbility.pHit = ccGetSkillParam(ID)->hit;
            baTime->battleAbility.pHit = 0x2328;
            target->conditionNum = 0x19;
            target->EntryAffect(creator, 0x11, 0, ID, 0);
            return;
        case 0xA6:
            if (charType & 0xE0) {
                baTime->battleAbility.mAtk = 0x708;
            }
            else {
                baTime->battleAbility.mAtk = 0x384;
            }
            baTemp->battleAbility.mAtk = ccGetSkillParam(ID)->atk;
            target->conditionNum = 0xA;
            target->EntryAffect(creator, 0x12, 0, ID, 0);
            return;
        case 0x12D:
        case 0xB8:
            baTemp->battleAbility.mAtk = ccGetSkillParam(ID)->atk;
            baTime->battleAbility.mAtk = 0x2328;
            target->conditionNum = 0x1A;
            target->EntryAffect(creator, 0x11, 0, ID, 0);
            return;
        case 0xA7:
            if (charType & 0xE0) {
                baTime->battleAbility.mDef = 0x708;
            }
            else {
                baTime->battleAbility.mDef = 0x384;
            }
            baTemp->battleAbility.mDef = ccGetSkillParam(ID)->atk;
            target->conditionNum = 0xB;
            target->EntryAffect(creator, 0x12, 0, ID, 0);
            return;
        case 0x12E:
        case 0xB9:
            baTemp->battleAbility.mDef = ccGetSkillParam(ID)->atk;
            baTime->battleAbility.mDef = 0x2328;
            target->conditionNum = 0x1B;
            target->EntryAffect(creator, 0x11, 0, ID, 0);
            return;
        case 0xA8:
            if (charType & 0xE0) {
                baTime->battleAbility.mHit = 0x708;
            }
            else {
                baTime->battleAbility.mHit = 0x384;
            }
            baTemp->battleAbility.mHit = ccGetSkillParam(ID)->hit;
            target->conditionNum = 0xC;
            target->EntryAffect(creator, 0x12, 0, ID, 0);
            return;
        case 0x12F:
        case 0xBA:
            baTemp->battleAbility.mHit = ccGetSkillParam(ID)->hit;
            baTime->battleAbility.mHit = 0x2328;
            target->conditionNum = 0x1C;
            target->EntryAffect(creator, 0x11, 0, ID, 0);
            return;
        case 0xA9:
            if (charType & 0xE0) {
                baTime->attribute.soil = 0x708;
            }
            else {
                baTime->attribute.soil = 0x384;
            }
            baTemp->attribute.soil = ccGetSkillParam(ID)->attribute.soil;
            target->conditionNum = 0xD;
            target->EntryAffect(creator, 0x12, 0, ID, 0);
            return;
        case 0xBB:
            baTemp->attribute.soil = ccGetSkillParam(ID)->attribute.soil;
            baTime->attribute.soil = 0x2328;
            target->conditionNum = 0x1D;
            target->EntryAffect(creator, 0x11, 0, ID, 0);
            return;
        case 0xAA:
            if (charType & 0xE0) {
                baTime->attribute.water = 0x708;
            }
            else {
                baTime->attribute.water = 0x384;
            }
            baTemp->attribute.water = ccGetSkillParam(ID)->attribute.water;
            target->conditionNum = 0xE;
            target->EntryAffect(creator, 0x12, 0, ID, 0);
            return;
        case 0xBC:
            baTemp->attribute.water = ccGetSkillParam(ID)->attribute.water;
            baTime->attribute.water = 0x2328;
            target->conditionNum = 0x1E;
            target->EntryAffect(creator, 0x11, 0, ID, 0);
            return;
        case 0xAB:
            if (charType & 0xE0) {
                baTime->attribute.fire = 0x708;
            }
            else {
                baTime->attribute.fire = 0x384;
            }
            baTemp->attribute.fire = ccGetSkillParam(ID)->attribute.fire;
            target->conditionNum = 0xF;
            target->EntryAffect(creator, 0x12, 0, ID, 0);
            return;
        case 0xBD:
            baTemp->attribute.fire = ccGetSkillParam(ID)->attribute.fire;
            baTime->attribute.fire = 0x2328;
            target->conditionNum = 0x1F;
            target->EntryAffect(creator, 0x11, 0, ID, 0);
            return;
        case 0xAC:
            if (charType & 0xE0) {
                baTime->attribute.wind = 0x708;
            }
            else {
                baTime->attribute.wind = 0x384;
            }
            baTemp->attribute.wind = ccGetSkillParam(ID)->attribute.wind;
            target->conditionNum = 0x10;
            target->EntryAffect(creator, 0x12, 0, ID, 0);
            return;
        case 0xBE:
            baTemp->attribute.wind = ccGetSkillParam(ID)->attribute.wind;
            baTime->attribute.wind = 0x2328;
            target->conditionNum = 0x20;
            target->EntryAffect(creator, 0x11, 0, ID, 0);
            return;
        case 0xAD:
            if (charType & 0xE0) {
                baTime->attribute.thunder = 0x708;
            }
            else {
                baTime->attribute.thunder = 0x384;
            }
            baTemp->attribute.thunder = ccGetSkillParam(ID)->attribute.thunder;
            target->conditionNum = 0x11;
            target->EntryAffect(creator, 0x12, 0, ID, 0);
            return;
        case 0xBF:
            baTemp->attribute.thunder = ccGetSkillParam(ID)->attribute.thunder;
            baTime->attribute.thunder = 0x2328;
            target->conditionNum = 0x21;
            target->EntryAffect(creator, 0x11, 0, ID, 0);
            return;
        case 0xAE:
            if (charType & 0xE0) {
                baTime->attribute.dark = 0x708;
            }
            else {
                baTime->attribute.dark = 0x384;
            }
            baTemp->attribute.dark = ccGetSkillParam(ID)->attribute.dark;
            target->conditionNum = 0x12;
            target->EntryAffect(creator, 0x12, 0, ID, 0);
            return;
        case 0xC0:
            baTemp->attribute.dark = ccGetSkillParam(ID)->attribute.dark;
            baTime->attribute.dark = 0x2328;
            target->conditionNum = 0x22;
            target->EntryAffect(creator, 0x11, 0, ID, 0);
            return;
        case 0x128:
        case 0xAF:
            cp->regeneHP = 0x1518;
            target->conditionNum = 0x14;
            target->EntryAffect(creator, 0x11, 0, ID, 0);
            return;
        case 0x129:
        case 0xB0:
            cp->regeneSP = 0x1518;
            target->conditionNum = 0x15;
            target->EntryAffect(creator, 0x11, 0, ID, 0);
            break;
        }
    }
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/skill", _ccSkillModifyCondition__FP6ccCharP6ccChari);
#endif

#ifdef NON_MATCHING
void ccSkill::ConditionModifySystem()
{
    int n;
    if (ccCheckTarget(target) && (!target->condition.dead || ID == 180) && count == 0 && (type == 1 || (ccCheckTarget(creator) && !creator->condition.dead))) {
        if (ccCheckTarget(target)) {
            ccSkillModifyCondition(creator, target, ID, type, successFlag);
        }
        else {
            ccSkillModifyCondition(creator, tPos, tType, ID, type, successFlag);
        }
        if (ccCheckTarget(creator) && type == 0) {
            if ((creator->base->type & 5) && (skillType & 0x50000)) {
                n = creator->SP - ccGetSkillParam(ID)->cost;
                if (n < 0) {
                    n = 0;
                }
                creator->SP = n;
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
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/skill", ConditionModifySystem__7ccSkillFv);
#endif

#ifdef NON_MATCHING
void ccSkill::HealingSystem()
{
    int n;
    int START;
    START = 75;
    if (type == 1 || count == START) {
        if (target && ccCheckTarget(target)) {
            ccSeOn3D(75, tPos);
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
                n = creator->SP - ccGetSkillParam(ID)->cost;
                if (n < 0) {
                    n = 0;
                }
                creator->SP = n;
            }
            creator->skillID = 0;
            creator->skillStatus = 0;
        }
        endFlag = 1;
    }
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/skill", HealingSystem__7ccSkillFv);
#endif

#ifdef NON_MATCHING
void ccSkill::RecoverySystem()
{
    int n;
    int affect;
    int charType;
    ccCharParamElement* baTime;
    ccCharParamElement* baTemp;
    ccCondition* cp;
    affect = 0;
    if (ccCheckTarget(target) && (!target->condition.dead || ID == 180)) {
        if (count == 0 && ccCheckConditionSkillSuccess(target, ID)) {
            charType = target->base->type;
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
            cp = &target->condition;
            switch (ID) {
            case 0xB2:
                if (cp->poison != 0) {
                    cp->poison = 0;
                    affect = 1;
                }
                if (cp->paralysis != 0) {
                    cp->paralysis = 0;
                    affect += 1;
                }
                if (cp->speedValue < 1.0f) {
                    cp->speed = 0;
                    cp->speedValue = 1.0f;
                    affect += 1;
                }
                if (baTemp->battleAbility.pAtk < 0) {
                    baTemp->battleAbility.pAtk = 0;
                    baTime->battleAbility.pAtk = 0;
                    affect += 1;
                }
                if (baTemp->battleAbility.pDef < 0) {
                    baTemp->battleAbility.pDef = 0;
                    baTime->battleAbility.pDef = 0;
                    affect += 1;
                }
                if (baTemp->battleAbility.pHit < 0) {
                    baTemp->battleAbility.pHit = 0;
                    baTime->battleAbility.pHit = 0;
                    affect += 1;
                }
                if (baTemp->attribute.soil < 0) {
                    baTemp->attribute.soil = 0;
                    baTime->attribute.soil = 0;
                    affect += 1;
                }
                if (baTemp->attribute.water < 0) {
                    baTemp->attribute.water = 0;
                    baTime->attribute.water = 0;
                    affect += 1;
                }
                if (baTemp->attribute.fire < 0) {
                    baTemp->attribute.fire = 0;
                    baTime->attribute.fire = 0;
                    affect += 1;
                }
                if (baTemp->attribute.wind < 0) {
                    baTemp->attribute.wind = 0;
                    baTime->attribute.wind = 0;
                    affect += 1;
                }
                if (baTemp->attribute.thunder < 0) {
                    baTemp->attribute.thunder = 0;
                    baTime->attribute.thunder = 0;
                    affect += 1;
                }
                if (baTemp->attribute.dark < 0) {
                    baTemp->attribute.dark = 0;
                    baTime->attribute.dark = 0;
                    affect += 1;
                }
                effCure(target);
                if (affect > 0) {
                    target->EntryAffect(creator, 0x10, 0, ID, 0);
                }
                break;
            case 0xB3:
                if (cp->charm != 0) {
                    cp->charm = 0;
                    affect = 1;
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
                if (baTemp->battleAbility.mAtk < 0) {
                    baTemp->battleAbility.mAtk = 0;
                    baTime->battleAbility.mAtk = 0;
                    affect += 1;
                }
                if (baTemp->battleAbility.mDef < 0) {
                    baTemp->battleAbility.mDef = 0;
                    baTime->battleAbility.mDef = 0;
                    affect += 1;
                }
                if (baTemp->battleAbility.mHit < 0) {
                    baTemp->battleAbility.mHit = 0;
                    baTime->battleAbility.mHit = 0;
                    affect += 1;
                }
                effSanity(target);
                if (affect > 0) {
                    target->EntryAffect(creator, 0x10, 0, ID, 0);
                }
                break;
            case 0xB4:
                if (!(checkPartyAnnihilation())) {
                    target->HP = target->maxHP;
                    target->SP = 0;
                    effResurrect(target);
                    target->EntryAffect(creator, 0x14, 0, ID, 0);
                }
                break;
            }
            if (creator && (creator->base->type & 5) && type == 0) {
                n = creator->SP - ccGetSkillParam(ID)->cost;
                if (n < 0) {
                    n = 0;
                }
                creator->SP = n;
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
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/skill", RecoverySystem__7ccSkillFv);
#endif

#ifdef NON_MATCHING
void ccSkill::TornadoSystem()
{
    sceVu0FVECTOR offset;
    int TC9;
    int TC8;
    int TC7;
    int TC6;
    int TC5;
    int TC4;
    int TC3;
    int TC2;
    int TC1;
    int LAG;
    int BLUR;
    BLUR = 40;
    LAG = 30;
    TC1 = 35;
    TC2 = 40;
    TC3 = 45;
    TC4 = 50;
    TC5 = 55;
    TC6 = 60;
    TC7 = 65;
    TC8 = 70;
    TC9 = 75;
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
            if (creator && (type == 0 || type == 2)) {
                creator->skillID = 0;
                creator->skillStatus = 0;
            }
        }
    }
    if (m_effElm && level >= 3) {
        if (m_effElm->m_delFlag) {
            m_effElm = 0;
            holdFlag = 0;
            endFlag = 1;
            if (creator && (type == 0 || type == 2)) {
                creator->skillID = 0;
                creator->skillStatus = 0;
            }
        }
    }
    else {
        if (count == 20) {
            ZERO_VECTOR(offset);
            effSkillTornadeSmoke(tPos, offset, param->type & 0xFC, level);
        }
        else if (count == LAG) {
            int sndcode[4] = { 59, 59, 60, 61 };
            ccSeOn3D(sndcode[level - 1], tPos);
            effSkillTornadeRingsPos(tPos, param->type & 0xFC, level);
            if (creator && (type == 0 || type == 2)) {
                creator->skillID = 0;
                creator->skillStatus = 0;
            }
        }
        else if (count == TC1 || count == TC2 || count == TC3 || count == TC4 || count == TC5 || count == TC6 || count == TC7 || count == TC8 || count == TC9) {
            if (ccCheckTarget(target) && !target->condition.dead) {
                ccSkillDamage(creator, target, acFlag, ID);
            }
            else {
                ccSkillDamage(creator, tPos, tType, ID);
            }
        }
        if (count == BLUR && checkCameraShakeRange(tPos)) {
            ccMenu->menuNoiz->SetNoizBs(20);
            cameraShake(0, 2, 20, 2);
        }
        if (count > TC9) {
            holdFlag = 0;
            endFlag = 1;
        }
    }
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/skill", TornadoSystem__7ccSkillFv);
#endif

#ifdef NON_MATCHING
void ccSkill::FallSystem()
{
    int i;
    float zz;
    float r;
    float rr;
    float f;
    int n;
    sceVu0FVECTOR p;
    int TC2;
    int TC1;
    TC1 = 20;
    TC2 = 21;
    if (count == 0) {
        if (ccCheckTarget(target)) {
            effMagicAttackSign(target, param->type & 0xFC);
            if (param->type & 0x10) {
                startParticleEffect(target, 38);
            }
        }
        else {
            endFlag = 1;
        }
        if (creator && (type == 0 || type == 2)) {
            creator->skillID = 0;
            creator->skillStatus = 0;
        }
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
    if (count >= TC1) {
        if (step < FallSystemLevelTbl[level - 1]) {
            if (level >= 3) {
                if (!m_effElm) {
                    m_effElm = ccFallElementGenerate(this, param->type & 0xFC, level);
                    m_effElm->m_skillPtr = this;
                }
            }
            else if ((count - TC1) % fsDelay[level - 1] == 0) {
                if (target && ccCheckTarget(target)) {
                    sceVu0CopyVector(p, tPos);
                    zz = p[2];
                    n = rand() >> 3;
                    r = target->base->width;
                    if (r < 200.0f) {
                        r *= 1.6f;
                    }
                    r = r - 0.8f * r * (n % 101) / 100.0f;
                    rr = DEG2RAD((n & 0x3F00) - 0x1000);
                    p[2] = r * sinf(rr);
                    r *= cosf(rr);
                    rr = DEG2RAD((n << 8) & 0xFF00);
                    p[0] = r * sinf(rr);
                    p[1] = -r * cosf(rr);
                    p[3] = 1.0f;
                    p[2] += 500.0f + (zz + target->base->height);
                    if (!(p[2] < 900.0f) && ((worldman->GetFieldType() == 4 && game->dungeon == 0) || game->area == 2)) {
                        p[2] = 890.0f;
                    }
                    effPtr[effNum] = effMeteoFireBall2(p, target, param->type & 0xFC);
                    effNum++;
                    step++;
                    ccSeOn3D(57, tPos);
                }
                else {
                    endFlag = 1;
                }
            }
        }
    }
    if (level >= 3) {
        if (m_effElm && m_effElm->m_delFlag) {
            m_effElm = 0;
            holdFlag = 0;
            endFlag = 1;
        }
    }
    else if (count >= TC2) {
        for (i = 0; i < 8; i++) {
            if (effPtr[i] && effPtr[i]->endFlag) {
                effPtr[i] = 0;
                tempCnt--;
                ccSkillDamage2(creator, target, tPos, tType, acFlag, ID);
            }
        }
        if (tempCnt == 0 && step >= FallSystemLevelTbl[level - 1]) {
            holdFlag = 0;
            endFlag = 1;
        }
    }
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/skill", FallSystem__7ccSkillFv);
#endif

#ifdef NON_MATCHING
void ccSkill::ConvergenceSystem()
{
    int maxChargeObjTbl[4] = { 8, 16, 24, 32 };
    int maxSmokeObjTbl[4] = { 6, 8, 10, 12 };
    int maxFragmentTbl[4] = { 6, 8, 10, 12 };
    sceVu0FVECTOR sp;
    sceVu0FVECTOR tp;
    int FIRE;
    int MOVE;
    int START;
    FIRE = 45;
    MOVE = 40;
    START = 20;
    switch (count) {
    case 0:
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
        break;
    case 20:
        if (target && ccCheckTarget(target)) {
            sceVu0CopyVector(tp, target->pos);
            sceVu0CopyVector(tPos, target->pos);
            if (level >= 3) {
                m_effElm = ccConvergenceElementGenerate(this, param->type & 0xFC, level);
            }
            else {
                effPtr[0] = effSkillChargeObject(target, param->type, level);
                ccSeOn3D(63, tPos);
            }
        }
        else {
            endFlag = 1;
            if (creator && (type == 0 || type == 2)) {
                creator->skillID = 0;
                creator->skillStatus = 0;
            }
        }
        break;
    case 45:
        if (level < 3) {
            ccSeOn3D(64, tPos);
        }
        break;
    case 40:
        atkCnt = 1;
        if (level < 3 && effPtr[0]) {
            effPtr[0]->temp[0].i = 1;
        }
        if (creator && (type == 0 || type == 2)) {
            creator->skillID = 0;
            creator->skillStatus = 0;
        }
        break;
    default:
        if (level >= 3) {
            if (m_effElm && m_effElm->m_delFlag) {
                endFlag = 1;
                if (ccCheckTarget(target)) {
                    ccSkillDamage(creator, target, acFlag, ID);
                }
            }
        }
        else if (effPtr[0] && effPtr[0]->temp[0].i >= 2) {
            if (tempCnt == 0) {
                if (target && ccCheckTarget(target)) {
                    sceVu0CopyVector(tp, target->pos);
                    tp[2] += 0.5f * target->base->height;
                    __asm__ volatile("sq $zero, 0x0(%0)" : : "r"(sp));
                    sp[0] = DEG2RAD(-0x4000);
                    effRadiateSomething(tp, sp, 30.0f, param->type & 0xFC, maxFragmentTbl[level - 1]);
                    switch (param->type & 0xFC) {
                    case 8:
                        effSmokeIce(tp, sp, 30.0f, 0.5f, maxSmokeObjTbl[level - 1]);
                        break;
                    case 16:
                        effSmokeSparks(tp, sp, 30.0f, 2.0f, maxSmokeObjTbl[level - 1]);
                        break;
                    case 32:
                        effSmokeLeaf(tp, sp, 30.0f, 1.0f, maxSmokeObjTbl[level - 1]);
                        break;
                    case 64:
                        effSmokeElectric(tp, sp, 30.0f, 1.0f, maxSmokeObjTbl[level - 1]);
                        break;
                    case 128:
                        effSmokeSmoke(tp, sp, 30.0f, 2.0f, maxSmokeObjTbl[level - 1]);
                        break;
                    }
                    ccSkillDamage(creator, target, acFlag, ID);
                    if (checkCameraShakeRange(tPos)) {
                        ccMenu->menuNoiz->SetNoizBs(10);
                        cameraShake(0, 2, 10, 0);
                    }
                    if ((param->type & 0xFC) == 8) {
                        ccSeOn3DNote(66, tPos, 52);
                    }
                    else {
                        effSkillBreakSE(tp, param->type & 0xFC);
                    }
                }
                tempCnt = maxChargeObjTbl[level - 1] + 1;
            }
            if (effPtr[0] && effPtr[0]->temp[0].i >= tempCnt) {
                holdFlag = 0;
                endFlag = 1;
            }
        }
        break;
    }
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/skill", ConvergenceSystem__7ccSkillFv);
#endif

#ifdef NON_MATCHING
void ccSkill::UpheavalSystem()
{
    sceVu0FVECTOR rr;
    sceVu0FVECTOR pp;
    float r;
    float d;
    int p;
    ccEffect* eff;
    ccParticleGenerator* gp;
    int sc;
    int s1;
    int dmg;
    int s;
    int TE;
    int TS;
    int TC4;
    int TC3;
    int TC2;
    int TC1;
    int START;
    START = 20;
    TC1 = 35;
    TC2 = 55;
    TC3 = 75;
    TC4 = 95;
    TS = 2;
    TE = 36;
    s = 0;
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
        switch (param->type & 0xFC) {
        case 4:
            sc = 144;
            break;
        case 8:
            sc = 145;
            break;
        case 32:
            sc = 144;
            break;
        case 128:
            sc = 146;
            break;
        }
        if (level >= 3) {
            m_effElm = ccUpheavalElementGenerate(this, level);
        }
        gp = new ccParticleGenerator(&particleGeneratorTbl[sc], 0, 0, 0, 0);
        __asm__ volatile("sq $zero, 0x0(%0)" : : "r"(pp));
        pp[2] = 40.0f;
        sceVu0CopyVector(gp->offset, pp);
        sceVu0CopyVector(gp->pos, tPos);
        startParticleGenerator(gp);
    }
    if (level > 0 && (count == TC1 || count == TC1 + 2 || count == TC1 + 4 || count == TC1 + 6)) {
        s = (count - TC1) / TS + 1;
    }
    if (level >= 2 && (count == TC2 || count == TC2 + 2 || count == TC2 + 4 || count == TC2 + 6)) {
        s = (count - TC2) / TS + 5;
    }
    if (level >= 3 && (count == TC3 || count == TC3 + 2 || count == TC3 + 4 || count == TC3 + 6)) {
        s = (count - TC3) / TS + 9;
    }
    if (level >= 4 && (count == TC4 || count == TC4 + 2 || count == TC4 + 4 || count == TC4 + 6)) {
        s = (count - TC4) / TS + 13;
    }
    if (level < 3 && s) {
        short pillarDegTbl[16] = { 0, -32768, 16384, -16384, 24576, -8192, 8192, -24576, -16384, 16384, 0, -32768, 8192, -24576, 24576, -8192 };
        switch (param->type & 0xFC) {
        case 4:
            p = s % 4 + 29;
            break;
        case 8:
            p = s % 4 + 33;
            break;
        case 32:
            p = s % 4 + 37;
            break;
        case 128:
            p = 41;
            break;
        }
        eff = ccNewEffect(p);
        if (eff) {
            eff->lifeTime = 80;
            if (s < 5) {
                d = 150.0f;
            }
            else if (s < 9) {
                d = 200.0f;
            }
            else if (s < 13) {
                d = 300.0f;
            }
            else {
                d = 400.0f;
            }
            r = DEG2RAD(pillarDegTbl[s - 1]);
            sceVu0CopyVector(pp, tPos);
            pp[0] += d * cosf(r);
            pp[1] += d * sinf(r);
            sceVu0CopyVector(eff->offset, pp);
            __asm__ volatile("sq $zero, 0x0(%0)" : : "r"(rr));
            rr[2] = DEG2RAD(RAD2DEG(r) + 0x7FFF + 0x4001);
            sceVu0CopyVector(eff->rot, rr);
            ((ccClump*)eff->effPtr)->SetFogSw(1);
        }
    }
    if ((level < 3 && count == 49) || (level == 2 && count == 69)) {
        ccSkillDamage2(creator, target, tPos, tType, acFlag, ID);
        ccSeOn3DNote(56, tPos, 67);
        if (checkCameraShakeRange(tPos)) {
            cameraShake(0, 2, 10, 0);
        }
    }
    if (count == TC1 && creator && (type == 0 || type == 2)) {
        creator->skillID = 0;
        creator->skillStatus = 0;
    }
    if ((level == 1 && count == TC1 + TE) || (level == 2 && count == TC2 + TE) || (level >= 3 && m_effElm && m_effElm->m_delFlag)) {
        holdFlag = 0;
        endFlag = 1;
    }
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/skill", UpheavalSystem__7ccSkillFv);
#endif

#ifdef NON_MATCHING
void ccSkill::SummonsSystem()
{
    int s;
    sceVu0FVECTOR vp;
    int FREE;
    int sp;
    int END;
    int DAMAGE;
    int START;
    DAMAGE = 52;
    END = 62;
    sp = 0;
    START = 30;
    if (ID == 289) {
        DAMAGE = 150;
        END = 190;
    }
    if (ID == 290) {
        DAMAGE = 115;
        END = 125;
    }
    if (count == 0) {
        if (target && ccCheckTarget(target)) {
            ccSeOn3D(62, tPos);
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
            if (ID >= 291) {
                level = ID - 290;
            }
            else {
                level = 1;
            }
            break;
        }
    }
    else if (count == START) {
        ccSeOn3D(62, tPos);
        if (ID == 289) {
            sp = 1;
        }
        if (ID == 290) {
            sp = 2;
            sceVu0CopyVector(vp, tPos);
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
                    break;
                case 3:
                    s = 1;
                    break;
                case 1:
                    s = 2;
                    break;
                }
            }
            effTCDrillMissile(cPos, tPos, s);
        }
        if (level >= 3 && ID != 289 && ID != 290) {
            m_effElm = ccSummonsElementGenerate(this, param->type & 0xFC, level);
        }
    }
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
            if (m_effElm && m_effElm->m_delFlag) {
                holdFlag = 0;
                if (ccCheckTarget(creator) && (type == 0 || type == 2)) {
                    creator->skillID = 0;
                    creator->skillStatus = 0;
                }
                endFlag = 1;
            }
        }
        else {
            if (count == DAMAGE) {
                ccSkillDamage2(creator, target, tPos, tType, acFlag, ID);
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
            if (count == END) {
                holdFlag = 0;
                endFlag = 1;
                if (ccCheckTarget(creator) && (type == 0 || type == 2)) {
                    creator->skillID = 0;
                    creator->skillStatus = 0;
                }
            }
        }
    }
    else {
        if (count == DAMAGE) {
            ccSkillDamage2(creator, target, tPos, tType, acFlag, ID);
        }
        if (count == END) {
            holdFlag = 0;
            endFlag = 1;
            if (ccCheckTarget(creator) && (type == 0 || type == 2)) {
                creator->skillID = 0;
                creator->skillStatus = 0;
            }
        }
    }
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/skill", SummonsSystem__7ccSkillFv);
#endif

#ifdef NON_MATCHING
int ccCheckTargetConditionBySkill(ccChar* tp, int sid)
{
    ccAttribute* at;
    ccBattleAbility* ba;
    ccCondition* cd;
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
    cd = &tp->condition;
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
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/skill", ccCheckTargetConditionBySkill__FP6ccChari);
#endif
