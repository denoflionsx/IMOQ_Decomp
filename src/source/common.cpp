#define CCMENU_SET_PROTECT
#define COMMON_IMPL
#define CCCHAR_BOSS_PARAM
#define CCCHAR_ENEMY_PARAM
#define CCCHAR_CHECK_LEVEL_UP
#define CCCHAR_CONDITION_EFFECT

#include "include_asm.h"
#include "stdlib.h"
#include "math.h"
#include "source/calc.h"
#include "source/common.h"
#include "source/ccSaveData.h"
#include "source/enetable.h"
#include "source/enemy.h"
#include "source/skillparam.h"
#include "source/spcchar.h"
#include "source/gamectrl.h"
#include "source/mother.h"
#include "source/party.h"
#include "source/world_man.h"
#include "source/camera.h"
#include "source/menu.h"
#include "system/libccs2.h"
#include "system/libcc3d.h"
#include "system/system.h"

class ccStoreCondition {
public:
    /* 0x00 */ ccCondition condition;
    /* 0x24 */ ccCharParamElement temp;
    /* 0x44 */ ccCharParamElement time;
    /* 0x64 */ short HP;
    /* 0x66 */ short SP;
    /* 0x68 */ short maxHP;
    /* 0x6A */ short maxSP;
    /* 0x6C */ int conditionNum;
}; /* size 0x70 */

extern ccStoreCondition storeCondition[18];

class ccLevelUpTbl {
public:
    /* 0x00 */ short maxHP;
    /* 0x02 */ short maxSP;
    /* 0x04 */ ccBattleAbility battleAbility;
    /* 0x14 */ ccAttribute attribute;
    /* 0x20 */ ccTolerance tolerance;
}; /* size 0x24 */

extern ccLevelUpTbl LevelUpParamTbl[];

extern "C" void SetRemoteCmd__4ccAIFi(ccAI*, int);
void ccSpcConditionEffectOFF();

ccEnemyParamData* ccGetEnemyParam(int);
void ccSetBeffToCondition(ccCondition*, ccBattleEffect*);
ccEquipmentParam* ccGetEquipHeadParam(int);
ccEquipmentParam* ccGetEquipBodyParam(int);
ccEquipmentParam* ccGetEquipArmParam(int);
ccEquipmentParam* ccGetEquipLegParam(int);
ccEquipmentParam* ccGetEquipWeapon1Param(int);
ccEquipmentParam* ccGetEquipWeapon2Param(int);
ccEquipmentParam* ccGetEquipWeapon3Param(int);
ccEquipmentParam* ccGetEquipWeapon4Param(int);
ccEquipmentParam* ccGetEquipWeapon5Param(int);
ccEquipmentParam* ccGetEquipWeapon6Param(int);

class ccDamUprStr;
ccDamUprStr* ccEntryFlyFontNewExp(int, int, float*, ccChar*);
extern short expCalcTbl[21];
void ccMulBattleAbility(ccBattleAbility*, ccBattleAbility*, int);
void ccMulAttribute(ccAttribute*, ccAttribute*, int);

class ccEffect;
ccEffect* effHitMark(float*);
ccEffect* effHitRing(float*, float*);
ccEffect* effHitPhoton(float*, float*);

ccEffect* effProtect(ccChar*, int, int);
unsigned char ccSpcConditionEffectSW();
ccEquipmentParam* ccGetJobWeaponParam(int, int);
void ccAddParamElement(ccCharParamElement*, ccCharParamElement*, int, int);

class ccParticleGenerator;
unsigned char ccCheckDrainEnemy(int);
void ccEntryRecoveryReq(ccChar*, int);
void ccParticleAttributeGuard(ccChar*, ccChar*);
void ccParticleCritical(ccChar*);
void ccParticleDying(ccChar*);
void ccParticleNoDamage(ccChar*);
ccEffect* effDrainCtrl(ccChar*, ccChar*, int, int, int);

class ccConditionEffect {
public:
    /* 0x00 */ ccParticleGenerator* gene[5];
    /* 0x14 */ void* eff;
    /* 0x18 */ unsigned int effSN;
    /* 0x1C */ int now;
}; /* size 0x20 */

void killConditionEffect(ccConditionEffect*);
ccConditionEffect* setConditionEffect(ccChar*);
void deleteConditionEffect(ccConditionEffect*);
void ccStoreSpcConditionOne(ccChar*);
ccSkillParam* ccGetSkillParam(int);
void ccDeleteCmnd(ccChar*);
void ccClearParamElement(ccCharParamElement*);

void ccAddBattleAbility(ccBattleAbility*, ccBattleAbility*, int, int);
void ccAddAttribute(ccAttribute*, ccAttribute*, int, int);
void ccAddTolerance(ccTolerance*, ccTolerance*, int, int);

extern ccItemParam itemTblR[];
extern ccItemParam itemTblD[];
extern ccItemParam itemTblU[];
extern ccItemParam itemTblX[];
extern ccItemParam itemTblT[];
extern ccItemParam itemTblE[];
extern ccSkillParam skillTbl[];
extern ccBossParamData bossTbl[];
extern ccEquipmentParam equipmentHeadTbl[];
extern ccEquipmentParam equipmentBodyTbl[];
extern ccEquipmentParam equipmentArmTbl[];
extern ccEquipmentParam equipmentLegTbl[];
extern ccEquipmentParam equipmentWeapon1Tbl[];
extern ccEquipmentParam equipmentWeapon2Tbl[];
extern ccEquipmentParam equipmentWeapon3Tbl[];
extern ccEquipmentParam equipmentWeapon4Tbl[];
extern ccEquipmentParam equipmentWeapon5Tbl[];
extern ccEquipmentParam equipmentWeapon6Tbl[];

ccChar::ccChar()
{
    cmndLink = 0;
    cmndSort = 0;
    affectFunc = 0;
    affectPerson = 0;
    affectType = 0;
    affectColorFix = 0;
    affectColorRate = 0;
    affectParam[0] = 0;
    affectParam[1] = 0;
    affectParam[2] = 0;
    affectHoldNest = 0;
    affectMask = 0;
    ccsc = 0;
    clump = 0;
    anm = 0;
    base = 0;
    personality = 0;
    ClearCondition();
    condition.dead = 0;
    conditionEffect = 0;
    conditionNum = -1;
    targetChar = 0;
    skillID = 0;
    skillStatus = -1;
    hitAttribute = 0;
    transparency = 1.0f;
    setTransparency = 1.0f;
    transDist = 1;
}

ccChar::~ccChar()
{
    ccDeleteCmnd(this);
    if (conditionEffect) {
        delete conditionEffect;
    }
}

#ifdef NON_MATCHING
void ccChar::EntryAffect(ccChar* ch, short t, short p0, short p1, short p2)
{
    if (ccCheckTarget(this) && (!(base->type & 0xE0) || affectType != 13)) {
        if (t == 5) {
            condition.hold = 1;
            return;
        }
        if (t != 6 && affectFunc) {
            affectPerson = ch;
            affectType = t;
            affectParam[0] = p0;
            affectParam[1] = p1;
            affectParam[2] = p2;
            affectColor = 0;
            switch (t) {
            case 1:
            case 2:
            case 3:
            case 4:
                affectColorCnt = -10;
                affectColorRate = 70;
                affectColor = 0xFF;
                break;
            case 7:
            case 8:
            case 9:
            case 10:
                affectColorCnt = -5;
                affectColorRate = 65;
                affectColor = 0xD0FF60;
                break;
            }
            if (affectColor) {
                conditionColor = 0;
                conditionColorRate = 0;
                conditionColorCnt = 12;
            }
            if (!(affectMask & (1 << t))) {
                affectFunc(this);
            }
        }
    }
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/common", EntryAffect__6ccCharFP6ccCharssss);
#endif

#ifdef NON_MATCHING
int ccChar::Draw()
{
    int result;
    float rate;
    short conCol;
    int near;
    float limit;
    sceVu0FVECTOR amb;
    sceVu0FVECTOR ambs;
    result = 0;
    worldman->SetActiveLayer(5);
    if (condition.dead && condition.dead != 1) {
        if (condition.dead == 4) {
            ccDrawEnv::active->SetFogBlend(60.0f, 0xC0C060);
        }
        else if (condition.dead == 5) {
            if (!affectColorFix) {
                affectColorRate = 0;
                affectColor = 0;
            }
        }
        else if (condition.dead != 5) {
            ccDrawEnv::active->SetFogBlend(60.0f, 0);
        }
    }
    else if (affectColorFix) {
        ccDrawEnv::active->SetFogBlend(affectColorRate, affectColor);
    }
    else if (affectColorRate) {
        affectColorRate += affectColorCnt;
        if (affectColorRate <= 0) {
            affectColorRate = 0;
            affectColor = 0;
        }
        ccDrawEnv::active->SetFogBlend(affectColorRate, affectColor);
    }
    else {
        conditionColor = 0;
        if (conditionNum != -1 && ccSpcConditionEffectSW()) {
            switch (conditionNum) {
            case 0:
                conditionColor = 0x7000E0;
                break;
            case 1:
                conditionColor = 0xE0E0;
                break;
            case 3:
                conditionColor = 0xB070E0;
                break;
            case 4:
                conditionColor = 0xE0;
                break;
            case 5:
                conditionColor = 0xE0E0;
                break;
            case 6:
                conditionColor = 0x100010;
                break;
            }
        }
        if (conditionColor) {
            conditionColorRate += conditionColorCnt;
            if (conditionColorRate >= 60) {
                conditionColorRate = 60;
                conditionColorCnt = -2;
            }
            else if (conditionColorRate <= 0) {
                conditionColorRate = 0;
                conditionColorCnt = 12;
            }
            ccDrawEnv::active->SetFogBlend(conditionColorRate, conditionColor);
        }
    }
    near = 0;
    if (!transDist || checkCameraType() == 1) {
        near = 1;
    }
    if (!game->area) {
        rate = ccGetCameraTransparency(pos, base->width, base->height, 4000.0f, 400.0f, near);
    }
    else {
        rate = ccGetCameraTransparency(pos, base->width, base->height, 7000.0f, 600.0f, near);
    }
    transparency = setTransparency * rate;
    if (near) {
        ccDrawEnv::active->shadowAlpha = ((int)(256.0f * setTransparency) + 1) >> 1;
    }
    else {
        ccDrawEnv::active->shadowAlpha = ((int)(256.0f * transparency) + 1) >> 1;
    }
    anm->localtp = transparency;
    if (!(transparency < 0.05f) || near) {
        ccDrawEnv::active->shadowLength = base->height + 2.0f * base->height;
        if (hitAttribute & 0x40000) {
            ccDrawEnv::active->GetAmbient(amb);
            ambs[0] = amb[0];
            ambs[1] = amb[1];
            ambs[2] = amb[2];
            ccDrawEnv::active->SetAmbient(ambs);
            worldman->SleepDistantLight();
            anm->Draw();
            worldman->AwakeDistantLight();
            ccDrawEnv::active->SetAmbient(amb);
        }
        else {
            anm->Draw();
        }
        result = 1;
    }
    ccDrawEnv::active->shadowAlpha = 128;
    ccDrawEnv::active->ResetFogBlend();
    worldman->SetActiveLayer(0);
    return result;
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/common", Draw__6ccCharFv);
#endif

void ccChar::SetBaseParam(ccSpcParam* b)
{
    base = &b->base;
    personality = b;
    b->real = b->elm;
    ccClearParamElement(&b->tune);
    ccClearParamElement(&b->temp);
    ccClearParamElement(&b->time);
    maxHP = b->maxHP;
    maxSP = b->maxSP;
    HP = maxHP;
    SP = maxSP;
    ClearCondition();
    condition.dead = 0;
}

void ccChar::SetBaseParam(ccEnemyParamData* d, ccEnemyParam* b)
{
    base = &d->base;
    personality = b;
    b->real = d->elm;
    ccClearParamElement(&b->temp);
    ccClearParamElement(&b->time);
    maxHP = d->maxHP;
    maxSP = d->maxSP;
    HP = maxHP;
    SP = maxSP;
    b->PP = 0;
    b->PPcount = 0;
    ClearCondition();
    condition.dead = 0;
}

void ccChar::SetBaseParam(ccNpcParam* b)
{
    base = &b->base;
    ClearCondition();
    condition.dead = 0;
}

void ccChar::SetBaseParam(ccGimmickParam* b)
{
    base = &b->base;
    ClearCondition();
    condition.dead = 0;
}

void ccChar::SetBaseParam(ccBossParamData* d, ccBossParam* b)
{
    base = &d->base;
    personality = b;
    b->real = d->elm;
    ccClearParamElement(&b->temp);
    ccClearParamElement(&b->time);
    maxHP = d->maxHP;
    maxSP = d->maxSP;
    HP = maxHP;
    SP = maxSP;
    b->PP = 0;
    b->PPcount = 0;
    b->PPrestore = 0;
    ClearCondition();
    condition.dead = 0;
}

#ifdef NON_MATCHING
void ccChar::CalcReal(int flag)
{
    if (base->type & 7) {
        ccSpcParam* b = (ccSpcParam*)personality;
        ccEquipmentParam* eq;
        ccCharParamElement* elm = &b->elm;
        ccCharParamElement* real = &b->real;
        ccCharParamElement* tune = &b->tune;
        *real = *elm;
        eq = &equipmentHeadTbl[b->equipment.head];
        *tune = eq->elm;
        ccAddParamElement(tune, &equipmentBodyTbl[b->equipment.body].elm, 999, -999);
        ccAddParamElement(tune, &equipmentLegTbl[b->equipment.leg].elm, 999, -999);
        ccAddParamElement(tune, &equipmentArmTbl[b->equipment.arm].elm, 999, -999);
        ccAddParamElement(tune, &ccGetJobWeaponParam(b->job, b->equipment.weapon)->elm, 999, -999);
        ccAddParamElement(&b->real, &b->tune, 999, -999);
        maxHP = b->maxHP;
        maxSP = b->maxSP;
        if (!flag) {
            ConditionTimeCount();
        }
        ConditionBattleEffect();
        ccAddParamElement(&b->real, &b->temp, 999, -999);
    }
    else if (base->type & 0x60) {
        ccEnemyParamData* dt = ccGetEnemyParam(base->id);
        ccEnemyParam* b = (ccEnemyParam*)personality;
        b->real = dt->elm;
        maxHP = dt->maxHP;
        maxSP = dt->maxSP;
        if (!flag) {
            ConditionTimeCount();
        }
        ConditionBattleEffect();
        ccAddParamElement(&b->real, &b->temp, 32767, 0);
        if (!flag && b->PPcount) {
            b->PPcount--;
            if (b->PPcount <= 0) {
                b->PPcount = 0;
                b->PP = dt->maxPP / 2;
                effProtect(this, 1, -1);
                ccMenu->SetProtect(1, this);
            }
        }
    }
    else if (base->type & 0x80) {
        ccBossParamData* dt = ccGetBossParam(base->id);
        ccBossParam* b = (ccBossParam*)personality;
        b->real = dt->elm;
        if (!flag) {
            ConditionTimeCount();
        }
        ConditionBattleEffect();
        ccAddParamElement(&b->real, &b->temp, 32767, 0);
        if (!flag && b->PPcount && b->PP >= 0) {
            b->PPcount--;
            if (b->PPcount <= 0) {
                b->PPcount = 0;
                b->PPrestore++;
                if (b->PPrestore >= 2) {
                    b->PPrestore = 2;
                    b->PP = dt->maxPP * 3 / 4;
                }
                else {
                    b->PP = dt->maxPP / 2;
                }
                effProtect(this, 1, base->id == 0 ? 1 : 2);
                ccMenu->SetProtect(1, this);
            }
        }
    }
    if (flag <= 0 && game->area) {
        DispConditionEffect();
    }
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/common", CalcReal__6ccCharFi);
#endif

#ifdef NON_MATCHING
void ccChar::ConditionTimeCount()
{
    ccCharParamElement* time;
    ccCharParamElement* temp;
    int t;
    int sv;
    t = base->type;
    if (t & 7) {
        ccSpcParam* b = (ccSpcParam*)personality;
        temp = &b->temp;
        time = &b->time;
    }
    else if (t & 0x60) {
        ccEnemyParam* b = (ccEnemyParam*)personality;
        temp = &b->temp;
        time = &b->time;
    }
    else if (t & 0x80) {
        ccBossParam* b = (ccBossParam*)personality;
        temp = &b->temp;
        time = &b->time;
    }
    else {
        return;
    }
    if (time->battleAbility.pAtk > 0) {
        time->battleAbility.pAtk--;
        if (!time->battleAbility.pAtk) {
            temp->battleAbility.pAtk = 0;
        }
    }
    else if (time->battleAbility.pAtk < 0) {
        time->battleAbility.pAtk = 0;
        temp->battleAbility.pAtk = 0;
    }
    if (time->battleAbility.pDef > 0) {
        time->battleAbility.pDef--;
        if (!time->battleAbility.pDef) {
            temp->battleAbility.pDef = 0;
        }
    }
    else if (time->battleAbility.pDef < 0) {
        time->battleAbility.pDef = 0;
        temp->battleAbility.pDef = 0;
    }
    if (time->battleAbility.pHit > 0) {
        time->battleAbility.pHit--;
        if (!time->battleAbility.pHit) {
            temp->battleAbility.pHit = 0;
        }
    }
    else if (time->battleAbility.pHit < 0) {
        time->battleAbility.pHit = 0;
        temp->battleAbility.pHit = 0;
    }
    if (time->battleAbility.mAtk > 0) {
        time->battleAbility.mAtk--;
        if (!time->battleAbility.mAtk) {
            temp->battleAbility.mAtk = 0;
        }
    }
    else if (time->battleAbility.mAtk < 0) {
        time->battleAbility.mAtk = 0;
        temp->battleAbility.mAtk = 0;
    }
    if (time->battleAbility.mDef > 0) {
        time->battleAbility.mDef--;
        if (!time->battleAbility.mDef) {
            temp->battleAbility.mDef = 0;
        }
    }
    else if (time->battleAbility.mDef < 0) {
        time->battleAbility.mDef = 0;
        temp->battleAbility.mDef = 0;
    }
    if (time->battleAbility.mHit > 0) {
        time->battleAbility.mHit--;
        if (!time->battleAbility.mHit) {
            temp->battleAbility.mHit = 0;
        }
    }
    else if (time->battleAbility.mHit < 0) {
        time->battleAbility.mHit = 0;
        temp->battleAbility.mHit = 0;
    }
    if (time->attribute.soil > 0) {
        time->attribute.soil--;
        if (!time->attribute.soil) {
            temp->attribute.soil = 0;
        }
    }
    else if (time->attribute.soil < 0) {
        time->attribute.soil = 0;
        temp->attribute.soil = 0;
    }
    if (time->attribute.water > 0) {
        time->attribute.water--;
        if (!time->attribute.water) {
            temp->attribute.water = 0;
        }
    }
    else if (time->attribute.water < 0) {
        time->attribute.water = 0;
        temp->attribute.water = 0;
    }
    if (time->attribute.fire > 0) {
        time->attribute.fire--;
        if (!time->attribute.fire) {
            temp->attribute.fire = 0;
        }
    }
    else if (time->attribute.fire < 0) {
        time->attribute.fire = 0;
        temp->attribute.fire = 0;
    }
    if (time->attribute.wind > 0) {
        time->attribute.wind--;
        if (!time->attribute.wind) {
            temp->attribute.wind = 0;
        }
    }
    else if (time->attribute.wind < 0) {
        time->attribute.wind = 0;
        temp->attribute.wind = 0;
    }
    if (time->attribute.thunder > 0) {
        time->attribute.thunder--;
        if (!time->attribute.thunder) {
            temp->attribute.thunder = 0;
        }
    }
    else if (time->attribute.thunder < 0) {
        time->attribute.thunder = 0;
        temp->attribute.thunder = 0;
    }
    if (time->attribute.dark > 0) {
        time->attribute.dark--;
        if (!time->attribute.dark) {
            temp->attribute.dark = 0;
        }
    }
    else if (time->attribute.dark < 0) {
        time->attribute.dark = 0;
        temp->attribute.dark = 0;
    }
    if (condition.sleep > 0) {
        condition.sleep--;
    }
    else if (condition.sleep < 0) {
        condition.sleep = 0;
    }
    if (condition.confusion > 0) {
        condition.confusion--;
    }
    else if (condition.confusion < 0) {
        condition.confusion = 0;
    }
    if (condition.charm > 0) {
        condition.charm--;
    }
    else if (condition.charm < 0) {
        condition.charm = 0;
    }
    if (condition.paralysis > 0) {
        condition.paralysis--;
    }
    else if (condition.paralysis < 0) {
        condition.paralysis = 0;
    }
    if (condition.speed > 0) {
        condition.speed--;
        if (!condition.speed) {
            condition.speedValue = 1.0f;
        }
    }
    else if (condition.speed < 0) {
        condition.speed = 0;
        condition.speedValue = 1.0f;
    }
    if (condition.regeneHP) {
        condition.regeneHP--;
        if (!(condition.regeneHP % 60)) {
            sv = maxHP / 50;
            if (!sv) {
                sv = 1;
            }
            EntryAffect(this, 9, sv, 0, 0);
        }
    }
    if (condition.poison && ccMenu && ccMenu->CheckMenuType() == -1) {
        condition.poison--;
        if (!(condition.poison % 90)) {
            if (!((t & 7) && ((ccSpcChar*)this)->noDeathFlag)) {
                sv = maxHP / 100;
                if (!sv) {
                    sv = 1;
                }
                EntryAffect(this, 3, sv, 0, 0);
            }
        }
    }
    if (!condition.curse) {
        if (t & 7) {
            ccSpcChar* spc = (ccSpcChar*)this;
            if (spc->CheckSpRegeneSpeed()) {
                if (game->inBattle) {
                    if (!(ccSys->count % 60)) {
                        sv = maxSP / 50;
                        if (!sv) {
                            sv = 1;
                        }
                        SP += sv;
                    }
                }
                else {
                    if (!(ccSys->count % 60)) {
                        sv = maxSP / 20;
                        if (!sv) {
                            sv = 1;
                        }
                        SP += sv;
                    }
                }
            }
            else {
                if (game->inBattle) {
                    if (!(ccSys->count % 60)) {
                        sv = maxSP / 100;
                        if (!sv) {
                            sv = 1;
                        }
                        SP += sv;
                    }
                }
                else {
                    if (!(ccSys->count % 60)) {
                        sv = maxSP / 33;
                        if (!sv) {
                            sv = 1;
                        }
                        SP += sv;
                    }
                }
            }
            if (SP > maxSP) {
                SP = maxSP;
            }
        }
        else if (!(ccSys->count % 60)) {
            sv = maxSP / 50;
            if (!sv) {
                sv = 1;
            }
            SP += sv;
            if (SP > maxSP) {
                SP = maxSP;
            }
        }
    }
    if (condition.regeneSP) {
        condition.regeneSP--;
        if (!(condition.regeneSP % 60)) {
            sv = maxSP / 50;
            if (!sv) {
                sv = 1;
            }
            EntryAffect(this, 10, sv, 0, 0);
        }
    }
    if (condition.curse) {
        condition.curse--;
        if (!(condition.curse % 90)) {
            sv = maxSP / 100;
            if (!sv) {
                sv = 1;
            }
            EntryAffect(this, 4, sv, 0, 0);
        }
    }
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/common", ConditionTimeCount__6ccCharFv);
#endif

#ifdef NON_MATCHING
void ccChar::ConditionBattleEffect()
{
    ccEquipmentParam* eqp;
    ccEquipment* eq;
    int t;
    condition.drainHP = 0;
    condition.drainSP = 0;
    condition.critical = 0;
    condition.dying = 0;
    condition.invincible = 0;
    t = base->type;
    if (t & 7) {
        eq = &((ccSpcParam*)personality)->equipment;
        ccSetBeffToCondition(&condition, &ccGetEquipHeadParam(eq->head)->beff);
        ccSetBeffToCondition(&condition, &ccGetEquipBodyParam(eq->body)->beff);
        ccSetBeffToCondition(&condition, &ccGetEquipArmParam(eq->arm)->beff);
        eqp = ccGetEquipLegParam(eq->leg);
        ccSetBeffToCondition(&condition, &eqp->beff);
        switch (((ccSpcParam*)personality)->job) {
        case 0:
            eqp = ccGetEquipWeapon1Param(eq->weapon);
            break;
        case 1:
            eqp = ccGetEquipWeapon2Param(eq->weapon);
            break;
        case 2:
            eqp = ccGetEquipWeapon3Param(eq->weapon);
            break;
        case 3:
            eqp = ccGetEquipWeapon4Param(eq->weapon);
            break;
        case 4:
            eqp = ccGetEquipWeapon5Param(eq->weapon);
            break;
        case 5:
            eqp = ccGetEquipWeapon6Param(eq->weapon);
            break;
        }
        ccSetBeffToCondition(&condition, &eqp->beff);
    }
    else if (t & 0x60) {
        ccEnemyParamData* dt = ccGetEnemyParam(base->id);
        ccSetBeffToCondition(&condition, &dt->beff);
    }
    else if (t & 0x80) {
        ccBossParamData* dt = ccGetBossParam(base->id);
        ccSetBeffToCondition(&condition, &dt->beff);
    }
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/common", ConditionBattleEffect__6ccCharFv);
#endif

void ccChar::ClearCondition()
{
    condition.curse = 0;
    condition.sleep = 0;
    condition.confusion = 0;
    condition.charm = 0;
    condition.poison = 0;
    condition.paralysis = 0;
    condition.regeneHP = 0;
    condition.regeneSP = 0;
    condition.speed = 0;
    condition.speedValue = 1.0f;
    condition.hold = 0;
    condition.drainHP = 0;
    condition.drainSP = 0;
    condition.critical = 0;
    condition.dying = 0;
    condition.invincible = 0;
}

void ccChar::ClearCondition(ccSpcParam* sp)
{
    ClearCondition();
    ccClearParamElement(&sp->temp);
    ccClearParamElement(&sp->time);
}

void ccChar::ClearCondition(ccEnemyParam* ep)
{
    ClearCondition();
    ccClearParamElement(&ep->temp);
    ccClearParamElement(&ep->time);
    ep->PP = 0;
    ep->PPcount = 0;
}

void ccStoreSpcCondition()
{
    ccChar* ch;
    int id;
    int i;
    for (i = 0; i < 18; i++) {
        id = ccSpcManager.CheckSpc(i);
        if (id >= 0) {
            ch = ccSpcManager.registry[id].charPtr;
            if (ch) {
                ccStoreSpcConditionOne(ch);
            }
        }
    }
}

#ifdef NON_MATCHING
void ccStoreSpcConditionOne(ccChar* ch)
{
    ccStoreCondition* con;
    ccSpcParam* param;
    int i;
    param = (ccSpcParam*)ch->personality;
    i = ch->base->id;
    con = storeCondition;
    con[i].condition.dead = ch->condition.dead;
    con[i].condition.hold = ch->condition.hold;
    con[i].condition.drainHP = ch->condition.drainHP;
    con[i].condition.drainSP = ch->condition.drainSP;
    con[i].condition.critical = ch->condition.critical;
    con[i].condition.dying = ch->condition.dying;
    con[i].condition.invincible = ch->condition.invincible;
    con[i].condition.regeneSP = ch->condition.regeneSP;
    con[i].condition.curse = ch->condition.curse;
    con[i].condition.sleep = ch->condition.sleep;
    con[i].condition.confusion = ch->condition.confusion;
    con[i].condition.charm = ch->condition.charm;
    con[i].condition.regeneHP = ch->condition.regeneHP;
    con[i].condition.poison = ch->condition.poison;
    con[i].condition.paralysis = ch->condition.paralysis;
    con[i].condition.speed = ch->condition.speed;
    con[i].condition.speedValue = ch->condition.speedValue;
    con[i].temp = param->temp;
    con[i].time = param->time;
    con[i].HP = ch->HP;
    con[i].SP = ch->SP;
    con[i].maxHP = ch->maxHP;
    con[i].maxSP = ch->maxSP;
    con[i].conditionNum = ch->conditionNum;
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/common", ccStoreSpcConditionOne__FP6ccChar);
#endif

#ifdef NON_MATCHING
void ccRestoreSpcCondition(ccChar* ch)
{
    int i;
    ccStoreCondition* con;
    ccSpcParam* param;
    if ((game->area != 1 || game->field != 13 || saveData->eventStatus[39] != 1) && game->area != 0 && game->areaPrev != -1) {
        i = ch->base->id;
        param = (ccSpcParam*)ch->personality;
        con = storeCondition;
        ch->condition.dead = con[i].condition.dead;
        ch->condition.hold = con[i].condition.hold;
        ch->condition.drainHP = con[i].condition.drainHP;
        ch->condition.drainSP = con[i].condition.drainSP;
        ch->condition.critical = con[i].condition.critical;
        ch->condition.dying = con[i].condition.dying;
        ch->condition.invincible = con[i].condition.invincible;
        ch->condition.regeneSP = con[i].condition.regeneSP;
        ch->condition.curse = con[i].condition.curse;
        ch->condition.sleep = con[i].condition.sleep;
        ch->condition.confusion = con[i].condition.confusion;
        ch->condition.charm = con[i].condition.charm;
        ch->condition.regeneHP = con[i].condition.regeneHP;
        ch->condition.poison = con[i].condition.poison;
        ch->condition.paralysis = con[i].condition.paralysis;
        ch->condition.speed = con[i].condition.speed;
        ch->condition.speedValue = con[i].condition.speedValue;
        param->temp = con[i].temp;
        param->time = con[i].time;
        ch->HP = con[i].HP;
        ch->SP = con[i].SP;
        ch->maxHP = con[i].maxHP;
        ch->maxSP = con[i].maxSP;
        ch->conditionNum = con[i].conditionNum;
    }
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/common", ccRestoreSpcCondition__FP6ccChar);
#endif

#ifdef NON_MATCHING
void ccClearSpcCondition()
{
    int i;
    int id;
    ccSpcChar* ch;
    ccCondition* con;
    int df;
    ccSpcConditionEffectOFF();
    for (i = 0; i < 18; i++) {
        id = ccSpcManager.CheckSpc(i);
        if (id >= 0) {
            ch = ccSpcManager.registry[id].charPtr;
            if (ch) {
                con = &ch->condition;
                df = con->dead;
                ch->ManualModeAI(1);
                SetRemoteCmd__4ccAIFi(ch->ai, 0);
                ch->noDeathFlag = 1;
                ccDeleteCmnd(ch);
                ch->ClearCondition((ccSpcParam*)ch->personality);
                con->dead = df;
            }
        }
    }
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/common", ccClearSpcCondition__Fv);
#endif

int ccChar::CheckLevelUp()
{
    int c;
    ccLevelUpTbl* tbl;
    ccSpcParam* p;
    ccCharParamElement* elm;
    c = 0;
    tbl = &LevelUpParamTbl[base->id];
    p = (ccSpcParam*)personality;
    elm = &p->elm;
    while (base->exp - 999 > 0) {
        base->exp -= 1000;
        base->level++;
        ccAddBattleAbility(&elm->battleAbility, &tbl->battleAbility, 999, 0);
        ccAddAttribute(&elm->attribute, &tbl->attribute, 999, 0);
        ccAddTolerance(&elm->tolerance, &tbl->tolerance, 999, 0);
        p->maxHP += tbl->maxHP;
        p->maxSP += tbl->maxSP;
        if (p->maxHP <= 0) {
            p->maxHP = 1;
        }
        if (p->maxHP > 9999) {
            p->maxHP = 9999;
        }
        if (p->maxSP <= 0) {
            p->maxSP = 1;
        }
        if (p->maxSP > 999) {
            p->maxSP = 999;
        }
        maxHP = p->maxHP;
        maxSP = p->maxSP;
        HP += tbl->maxHP;
        SP += tbl->maxSP;
        if (HP > 9999) {
            HP = 9999;
        }
        if (SP > 999) {
            SP = 999;
        }
        c++;
        if (base->level >= 99) {
            base->level = 99;
            base->exp = 0;
            break;
        }
    }
    return c;
}

void ccChar::LevelDown()
{
    base->level--;
    ccLevelUpTbl* tbl;
    ccSpcParam* p;
    ccCharParamElement* elm;
    ccBattleAbility ba;
    ccAttribute atr;
    ccTolerance tol;
    if (base->level <= 0) {
        base->level = 1;
        return;
    }
    tbl = &LevelUpParamTbl[base->id];
    p = (ccSpcParam*)personality;
    elm = &p->elm;
    ba.pAtk = -tbl->battleAbility.pAtk;
    ba.pDef = -tbl->battleAbility.pDef;
    ba.pHit = -tbl->battleAbility.pHit;
    ba.pEva = -tbl->battleAbility.pEva;
    ba.mAtk = -tbl->battleAbility.mAtk;
    ba.mDef = -tbl->battleAbility.mDef;
    ba.mHit = -tbl->battleAbility.mHit;
    ba.mEva = -tbl->battleAbility.mEva;
    ccAddBattleAbility(&elm->battleAbility, &ba, 999, 0);
    atr.soil = -tbl->attribute.soil;
    atr.water = -tbl->attribute.water;
    atr.fire = -tbl->attribute.fire;
    atr.wind = -tbl->attribute.wind;
    atr.thunder = -tbl->attribute.thunder;
    atr.dark = -tbl->attribute.dark;
    ccAddAttribute(&elm->attribute, &atr, 999, 0);
    tol.spirit = -tbl->tolerance.spirit;
    tol.body = -tbl->tolerance.body;
    ccAddTolerance(&elm->tolerance, &tol, 999, 0);
    p->maxHP -= tbl->maxHP;
    p->maxSP -= tbl->maxSP;
    if (p->maxHP <= 0) {
        p->maxHP = 1;
    }
    if (p->maxHP > 9999) {
        p->maxHP = 9999;
    }
    if (p->maxSP <= 0) {
        p->maxSP = 1;
    }
    if (p->maxSP > 999) {
        p->maxSP = 999;
    }
    maxHP = p->maxHP;
    maxSP = p->maxSP;
    if (HP > p->maxHP) {
        HP = p->maxHP;
    }
    if (SP > p->maxSP) {
        SP = p->maxSP;
    }
}

int ccChar::CalcBattleDamage(ccChar* t, int s, float mag, int h)
{
    return CalcBattleDamage(t, ccGetSkillParam(s), mag, h);
}

#ifdef NON_MATCHING
int ccChar::CalcBattleDamage(ccChar* t, ccSkillParam* sk, float mag, int h)
{
    int dmg;
    int pdmg;
    int hit;
    int rec;
    int rectemp;
    ccAttribute* sat;
    int charType;
    ccBattleAbility* bbt;
    ccAttribute* bat;
    ccBattleAbility bbtd;
    ccAttribute batd;
    int npd;
    ccBattleAbility* tbt;
    ccBattleAbility* tbtElm;
    ccAttribute* tat;
    ccAttribute* tatElm;
    int adef;
    int d0;
    int d1;
    int asodmg;
    int awadmg;
    int afidmg;
    int awidmg;
    int athdmg;
    int adadmg;
    if (!ccCheckTarget(this)) {
        return -1;
    }
    if (condition.dead && condition.dead != 1) {
        return -1;
    }
    if (!ccCheckTarget(t) || t->condition.dead) {
        return -1;
    }
    dmg = -1;
    hit = h;
    if (hit < 0) {
        hit = rand() % 101;
    }
    else if (!hit) {
        hit = 100;
    }
    else {
        h = -1;
    }
    rec = 0;
    sat = &sk->attribute;
    charType = base->type;
    if (charType & 7) {
        ccSpcParam* b = (ccSpcParam*)personality;
        bbt = &b->real.battleAbility;
        bat = &b->real.attribute;
    }
    else if (charType & 0x60) {
        ccEnemyParam* b = (ccEnemyParam*)personality;
        bbt = &b->real.battleAbility;
        bat = &b->real.attribute;
    }
    else if (charType & 0x80) {
        ccBossParam* b = (ccBossParam*)personality;
        bbt = &b->real.battleAbility;
        bat = &b->real.attribute;
    }
    else {
        bbt = &bbtd;
        bat = &batd;
        bbtd.pAtk = 0;
        bbtd.pHit = 999;
        bbtd.pDef = 0;
        bbtd.pEva = 0;
        bbtd.mAtk = 0;
        bbtd.mHit = 999;
        bbtd.mDef = 0;
        bbtd.mEva = 0;
        batd.soil = 0;
        batd.water = 0;
        batd.fire = 0;
        batd.wind = 0;
        batd.thunder = 0;
        batd.dark = 0;
        hit = 100;
    }
    npd = 0;
    if ((charType & 7) && ((ccSpcChar*)this)->noDeathFlag) {
        npd = 1;
    }
    if (ccMenu->forbid) {
        npd = 1;
    }
    charType = t->base->type;
    tbtElm = 0;
    tatElm = 0;
    adef = 0;
    if (charType & 7) {
        ccSpcParam* b = (ccSpcParam*)t->personality;
        tbt = &b->real.battleAbility;
        tat = &b->real.attribute;
    }
    else if (charType & 0x60) {
        ccEnemyParam* b = (ccEnemyParam*)t->personality;
        tbt = &b->real.battleAbility;
        tbtElm = &ccGetEnemyParam(t->base->id)->elm.battleAbility;
        tat = &b->real.attribute;
        tatElm = &ccGetEnemyParam(t->base->id)->elm.attribute;
        adef = ccGetEnemyParam(t->base->id)->Exdefense;
    }
    else if (charType & 0x80) {
        ccBossParam* b = (ccBossParam*)t->personality;
        tbt = &b->real.battleAbility;
        tbtElm = &ccGetBossParam(t->base->id)->elm.battleAbility;
        tat = &b->real.attribute;
        tatElm = &ccGetBossParam(t->base->id)->elm.attribute;
        adef = ccGetBossParam(t->base->id)->Exdefense;
    }
    else {
        return -1;
    }
    if (!adef
        || (!((adef & 1) && (sk->type & 1) && tbt->pDef >= tbtElm->pDef) && !((adef & 2) && (sk->type & 2) && tbt->mDef >= tbtElm->mDef)
            && !((adef & 0x4) && (sk->type & 0x4) && tat->soil >= tatElm->soil) && !((adef & 0x8) && (sk->type & 0x8) && tat->water >= tatElm->water)
            && !((adef & 0x10) && (sk->type & 0x10) && tat->fire >= tatElm->fire) && !((adef & 0x20) && (sk->type & 0x20) && tat->wind >= tatElm->wind)
            && !((adef & 0x40) && (sk->type & 0x40) && tat->thunder >= tatElm->thunder) && !((adef & 0x80) && (sk->type & 0x80) && tat->dark >= tatElm->dark))) {
        adef = 0;
    }
    asodmg = 0;
    awadmg = 0;
    afidmg = 0;
    awidmg = 0;
    athdmg = 0;
    adadmg = 0;
    if (sk->type & 1) {
        if (hit < 5) {
            dmg = -1;
        }
        else if (hit >= 95) {
            dmg = 1;
            hit = 100;
        }
        else {
            hit += (bbt->pHit + sk->hit - tbt->pEva * 2 / 3) / 10;
            if (hit < 50) {
                dmg = -1;
                if (hit < 0) {
                    hit = 0;
                }
            }
            else {
                dmg = 1;
                if (hit > 100) {
                    hit = 100;
                }
            }
        }
        if (dmg > 0) {
            int guard = adef & 0xFD;
            if (!guard) {
                d0 = bbt->pAtk + sk->atk;
                d1 = tbt->pDef;
                if (d0 <= 0) {
                    d0 = 1;
                }
                if (d1 <= 0) {
                    d1 = 1;
                }
                pdmg = d0 * d0 / (d1 * 2) * hit / 100;
                if (pdmg <= 0) {
                    pdmg = 1;
                }
                if (sk->type & 0x4) {
                    if (sat->soil) {
                        d0 = (sat->soil + bat->soil) / 10;
                        d1 = tat->soil / 10;
                        if (d0 <= 0) {
                            d0 = 1;
                        }
                        if (d1 <= 0) {
                            d1 = 1;
                        }
                        asodmg = d0 * d0 / (d1 * 2);
                    }
                    if (asodmg < 0) {
                        asodmg = 0;
                    }
                    else if (tat->soil >= 999) {
                        rectemp = asodmg / 10;
                        if (rectemp <= 0) {
                            rectemp = 1;
                        }
                        rec = rectemp;
                    }
                }
                if (sk->type & 0x8) {
                    if (sat->water) {
                        d0 = (sat->water + bat->water) / 10;
                        d1 = tat->water / 10;
                        if (d0 <= 0) {
                            d0 = 1;
                        }
                        if (d1 <= 0) {
                            d1 = 1;
                        }
                        awadmg = d0 * d0 / (d1 * 2);
                    }
                    if (awadmg < 0) {
                        awadmg = 0;
                    }
                    else if (tat->water >= 999) {
                        rectemp = awadmg / 10;
                        if (rectemp <= 0) {
                            rectemp = 1;
                        }
                        rec += rectemp;
                    }
                }
                if (sk->type & 0x10) {
                    if (sat->fire) {
                        d0 = (sat->fire + bat->fire) / 10;
                        d1 = tat->fire / 10;
                        if (d0 <= 0) {
                            d0 = 1;
                        }
                        if (d1 <= 0) {
                            d1 = 1;
                        }
                        afidmg = d0 * d0 / (d1 * 2);
                    }
                    if (afidmg < 0) {
                        afidmg = 0;
                    }
                    else if (tat->fire >= 999) {
                        rectemp = afidmg / 10;
                        if (rectemp <= 0) {
                            rectemp = 1;
                        }
                        rec += rectemp;
                    }
                }
                if (sk->type & 0x20) {
                    if (sat->wind) {
                        d0 = (sat->wind + bat->wind) / 10;
                        d1 = tat->wind / 10;
                        if (d0 <= 0) {
                            d0 = 1;
                        }
                        if (d1 <= 0) {
                            d1 = 1;
                        }
                        awidmg = d0 * d0 / (d1 * 2);
                    }
                    if (awidmg < 0) {
                        awidmg = 0;
                    }
                    else if (tat->wind >= 999) {
                        rectemp = awidmg / 10;
                        if (rectemp <= 0) {
                            rectemp = 1;
                        }
                        rec += rectemp;
                    }
                }
                if (sk->type & 0x40) {
                    if (sat->thunder) {
                        d0 = (sat->thunder + bat->thunder) / 10;
                        d1 = tat->thunder / 10;
                        if (d0 <= 0) {
                            d0 = 1;
                        }
                        if (d1 <= 0) {
                            d1 = 1;
                        }
                        athdmg = d0 * d0 / (d1 * 2);
                    }
                    if (athdmg < 0) {
                        athdmg = 0;
                    }
                    else if (tat->thunder >= 999) {
                        rectemp = athdmg / 10;
                        if (rectemp <= 0) {
                            rectemp = 1;
                        }
                        rec += rectemp;
                    }
                }
                if (sk->type & 0x80) {
                    if (sat->dark) {
                        d0 = (sat->dark + bat->dark) / 10;
                        d1 = tat->dark / 10;
                        if (d0 <= 0) {
                            d0 = 1;
                        }
                        if (d1 <= 0) {
                            d1 = 1;
                        }
                        adadmg = d0 * d0 / (d1 * 2);
                    }
                    if (adadmg < 0) {
                        adadmg = 0;
                    }
                    else if (tat->dark >= 999) {
                        rectemp = adadmg / 10;
                        if (rectemp <= 0) {
                            rectemp = 1;
                        }
                        rec += rectemp;
                    }
                }
                dmg = (int)((float)((pdmg + adadmg + athdmg + awidmg + afidmg + awadmg + asodmg) * sk->dmgRate / 100) * mag);
                if (dmg > 9999) {
                    dmg = 9999;
                }
            }
            else {
                if (h < 0 && !(adef & ~0xFC)) {
                    ccParticleAttributeGuard(t, this);
                }
                dmg = 0;
            }
            if (h < 0 && saveData->plcol && !guard) {
                if (charType & 0x60) {
                    if (!ccCheckDrainEnemy(t->base->id)) {
                        ccEnemyParam* ep = (ccEnemyParam*)t->personality;
                        ccEnemyParamData* epd = ccGetEnemyParam(t->base->id);
                        if (!ep->PPcount && ep->PP >= 0 && epd->maxPP >= 0 && !npd) {
                            if (!adef) {
                                d0 = bbt->pAtk + sk->atk;
                                d1 = epd->pDefPP;
                                if (d0 <= 0) {
                                    d0 = 1;
                                }
                                if (d1 <= 0) {
                                    d1 = 1;
                                }
                                pdmg = d0 * d0 / (d1 * 2) * hit / 100;
                                if (pdmg <= 0) {
                                    pdmg = 1;
                                }
                                pdmg = (int)((float)((pdmg + adadmg + athdmg + awidmg + afidmg + awadmg + asodmg) * sk->dmgRate / 100) * mag);
                                if (pdmg > 9999) {
                                    pdmg = 9999;
                                }
                            }
                            else {
                                pdmg = 0;
                            }
                            ep->PP += pdmg;
                            if (ep->PP >= epd->maxPP) {
                                ep->PP = epd->maxPP;
                                if (t->HP - dmg > 0) {
                                    ep->PPcount = 300;
                                    ep->PP = 0;
                                    effProtect(t, 0, -1);
                                    ccMenu->SetProtect(0, t);
                                }
                            }
                        }
                    }
                }
                else if (charType & 0x80) {
                    ccBossParam* ep = (ccBossParam*)t->personality;
                    ccBossParamData* epd = ccGetBossParam(t->base->id);
                    if (!ep->PPcount && ep->PP >= 0 && epd->maxPP >= 0 && !npd) {
                        if (!adef) {
                            d0 = bbt->pAtk + sk->atk;
                            d1 = epd->pDefPP;
                            if (d0 <= 0) {
                                d0 = 1;
                            }
                            if (d1 <= 0) {
                                d1 = 1;
                            }
                            pdmg = d0 * d0 / (d1 * 2) * hit / 80;
                            if (pdmg <= 0) {
                                pdmg = 1;
                            }
                            pdmg = (pdmg + adadmg + athdmg + awidmg + afidmg + awadmg + asodmg) * sk->dmgRate / 100;
                            if (pdmg > 9999) {
                                pdmg = 9999;
                            }
                            pdmg = (int)((float)pdmg * mag);
                        }
                        else {
                            pdmg = 0;
                        }
                        ep->PP += pdmg;
                        if (ep->PP >= epd->maxPP) {
                            ep->PPcount = 300;
                            ep->PP = 0;
                            int siz = base->id == 0 ? 1 : 2;
                            effProtect(t, 0, siz);
                            ccMenu->SetProtect(0, t);
                        }
                    }
                }
            }
            if (h < 0 && !sk->cost && !guard) {
                if (condition.critical && condition.critical >= rand() % 100) {
                    dmg *= 2;
                    ccParticleCritical(t);
                }
                if (condition.dying && !(charType & 0x80) && ((ccEnemy*)t)->entParam.entRoot && condition.dying >= rand() % 100) {
                    int hp = t->HP * 3 / 4;
                    if (dmg < hp) {
                        dmg = hp;
                        ccParticleDying(t);
                    }
                }
                if (condition.drainHP && condition.drainHP >= rand() % 100) {
                    int dhp = (dmg + 1) / 2;
                    if (t->HP < dmg) {
                        dhp = (t->HP + 1) / 2;
                    }
                    EntryAffect(t, 9, dhp, 0, 0);
                    effDrainCtrl(this, t, 0, 5, 5);
                }
                if (condition.drainSP && condition.drainSP >= rand() % 100) {
                    int dsp = (dmg + 1) / 2;
                    if (t->HP < dmg) {
                        dsp = (t->HP + 1) / 2;
                    }
                    if (t->SP < dsp) {
                        dsp = t->SP;
                    }
                    EntryAffect(t, 10, dsp, 0, 0);
                    t->EntryAffect(this, 4, dsp, 0, 0);
                    effDrainCtrl(this, t, 1, 5, 5);
                }
                // Retail tests the target's flag but uses the attacker's chance.
                if (t->condition.invincible && condition.invincible >= rand() % 100) {
                    dmg = 0;
                    ccParticleNoDamage(t);
                }
            }
        }
    }
    else if (sk->type & 2) {
        if (hit < 5) {
            dmg = -1;
        }
        else if (hit >= 95) {
            dmg = 1;
            hit = 100;
        }
        else {
            hit += (bbt->mHit + sk->hit - tbt->mEva * 2 / 3) / 10;
            if (hit < 50) {
                dmg = -1;
                if (hit < 0) {
                    hit = 0;
                }
            }
            else {
                dmg = 1;
                if (hit > 100) {
                    hit = 100;
                }
            }
        }
        if (dmg > 0) {
            int guard = adef & 0xFE;
            if (!guard) {
                d0 = bbt->mAtk + sk->atk;
                d1 = tbt->mDef;
                if (d0 <= 0) {
                    d0 = 1;
                }
                if (d1 <= 0) {
                    d1 = 1;
                }
                pdmg = d0 * d0 / (d1 * 2) * hit / 100;
                if (pdmg <= 0) {
                    pdmg = 1;
                }
                if (sk->type & 0x4) {
                    if (sat->soil) {
                        d0 = (sat->soil + bat->soil) / 10;
                        d1 = tat->soil / 10;
                        if (d0 <= 0) {
                            d0 = 1;
                        }
                        if (d1 <= 0) {
                            d1 = 1;
                        }
                        asodmg = d0 * d0 / (d1 * 2);
                    }
                    if (asodmg < 0) {
                        asodmg = 0;
                    }
                    else if (tat->soil >= 999) {
                        rectemp = asodmg / 10;
                        if (rectemp <= 0) {
                            rectemp = 1;
                        }
                        rec = rectemp;
                    }
                }
                if (sk->type & 0x8) {
                    if (sat->water) {
                        d0 = (sat->water + bat->water) / 10;
                        d1 = tat->water / 10;
                        if (d0 <= 0) {
                            d0 = 1;
                        }
                        if (d1 <= 0) {
                            d1 = 1;
                        }
                        awadmg = d0 * d0 / (d1 * 2);
                    }
                    if (awadmg < 0) {
                        awadmg = 0;
                    }
                    else if (tat->water >= 999) {
                        rectemp = awadmg / 10;
                        if (rectemp <= 0) {
                            rectemp = 1;
                        }
                        rec += rectemp;
                    }
                }
                if (sk->type & 0x10) {
                    if (sat->fire) {
                        d0 = (sat->fire + bat->fire) / 10;
                        d1 = tat->fire / 10;
                        if (d0 <= 0) {
                            d0 = 1;
                        }
                        if (d1 <= 0) {
                            d1 = 1;
                        }
                        afidmg = d0 * d0 / (d1 * 2);
                    }
                    if (afidmg < 0) {
                        afidmg = 0;
                    }
                    else if (tat->fire >= 999) {
                        rectemp = afidmg / 10;
                        if (rectemp <= 0) {
                            rectemp = 1;
                        }
                        rec += rectemp;
                    }
                }
                if (sk->type & 0x20) {
                    if (sat->wind) {
                        d0 = (sat->wind + bat->wind) / 10;
                        d1 = tat->wind / 10;
                        if (d0 <= 0) {
                            d0 = 1;
                        }
                        if (d1 <= 0) {
                            d1 = 1;
                        }
                        awidmg = d0 * d0 / (d1 * 2);
                    }
                    if (awidmg < 0) {
                        awidmg = 0;
                    }
                    else if (tat->wind >= 999) {
                        rectemp = awidmg / 10;
                        if (rectemp <= 0) {
                            rectemp = 1;
                        }
                        rec += rectemp;
                    }
                }
                if (sk->type & 0x40) {
                    if (sat->thunder) {
                        d0 = (sat->thunder + bat->thunder) / 10;
                        d1 = tat->thunder / 10;
                        if (d0 <= 0) {
                            d0 = 1;
                        }
                        if (d1 <= 0) {
                            d1 = 1;
                        }
                        athdmg = d0 * d0 / (d1 * 2);
                    }
                    if (athdmg < 0) {
                        athdmg = 0;
                    }
                    else if (tat->thunder >= 999) {
                        rectemp = athdmg / 10;
                        if (rectemp <= 0) {
                            rectemp = 1;
                        }
                        rec += rectemp;
                    }
                }
                if (sk->type & 0x80) {
                    if (sat->dark) {
                        d0 = (sat->dark + bat->dark) / 10;
                        d1 = tat->dark / 10;
                        if (d0 <= 0) {
                            d0 = 1;
                        }
                        if (d1 <= 0) {
                            d1 = 1;
                        }
                        adadmg = d0 * d0 / (d1 * 2);
                    }
                    if (adadmg < 0) {
                        adadmg = 0;
                    }
                    else if (tat->dark >= 999) {
                        rectemp = adadmg / 10;
                        if (rectemp <= 0) {
                            rectemp = 1;
                        }
                        rec += rectemp;
                    }
                }
                dmg = (int)((float)((pdmg + adadmg + athdmg + awidmg + afidmg + awadmg + asodmg) * sk->dmgRate / 100) * mag);
                if (dmg > 9999) {
                    dmg = 9999;
                }
            }
            else {
                if (h < 0 && !(adef & ~0xFC)) {
                    ccParticleAttributeGuard(t, this);
                }
                dmg = 0;
            }
            if (h < 0 && saveData->plcol && !guard) {
                if (charType & 0x60) {
                    if (!ccCheckDrainEnemy(t->base->id)) {
                        ccEnemyParam* ep = (ccEnemyParam*)t->personality;
                        ccEnemyParamData* epd = ccGetEnemyParam(t->base->id);
                        if (!ep->PPcount && ep->PP >= 0 && epd->maxPP >= 0 && !npd) {
                            if (!adef) {
                                d0 = bbt->mAtk + sk->atk;
                                d1 = epd->mDefPP;
                                if (d0 <= 0) {
                                    d0 = 1;
                                }
                                if (d1 <= 0) {
                                    d1 = 1;
                                }
                                pdmg = d0 * d0 / (d1 * 2) * hit / 100;
                                if (pdmg <= 0) {
                                    pdmg = 1;
                                }
                                pdmg = (int)((float)((pdmg + adadmg + athdmg + awidmg + afidmg + awadmg + asodmg) * sk->dmgRate / 100) * mag);
                                if (pdmg > 9999) {
                                    pdmg = 9999;
                                }
                            }
                            else {
                                pdmg = 0;
                            }
                            ep->PP += pdmg;
                            if (ep->PP >= epd->maxPP) {
                                ep->PP = epd->maxPP;
                                if (t->HP - dmg > 0) {
                                    ep->PPcount = 300;
                                    ep->PP = 0;
                                    effProtect(t, 0, -1);
                                    ccMenu->SetProtect(0, t);
                                }
                            }
                        }
                    }
                }
                else if (charType & 0x80) {
                    ccBossParam* ep = (ccBossParam*)t->personality;
                    ccBossParamData* epd = ccGetBossParam(t->base->id);
                    if (!ep->PPcount && ep->PP >= 0 && epd->maxPP >= 0 && !npd) {
                        if (!adef) {
                            d0 = bbt->mAtk + sk->atk;
                            d1 = epd->mDefPP;
                            if (d0 <= 0) {
                                d0 = 1;
                            }
                            if (d1 <= 0) {
                                d1 = 1;
                            }
                            pdmg = d0 * d0 / (d1 * 2) * hit / 80;
                            if (pdmg <= 0) {
                                pdmg = 1;
                            }
                            pdmg = (int)((float)((pdmg + adadmg + athdmg + awidmg + afidmg + awadmg + asodmg) * sk->dmgRate / 100) * mag);
                            if (pdmg > 9999) {
                                pdmg = 9999;
                            }
                        }
                        else {
                            pdmg = 0;
                        }
                        ep->PP += pdmg;
                        if (ep->PP >= epd->maxPP) {
                            ep->PPcount = 300;
                            ep->PP = 0;
                            int siz = base->id == 0 ? 1 : 2;
                            effProtect(t, 0, siz);
                            ccMenu->SetProtect(0, t);
                        }
                    }
                }
            }
        }
    }
    if (h < 0 && rec > 0) {
        ccEntryRecoveryReq(t, rec);
    }
    return dmg;
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/common", CalcBattleDamage__6ccCharFP6ccCharP12ccSkillParamfi);
#endif

#ifdef NON_MATCHING
void ccChar::DispConditionEffect()
{
    int selectEffect;
    ccConditionEffect* cep;
    ccCharParamElement* temp;
    ccCharParamElement* time;
    selectEffect = -1;
    cep = (ccConditionEffect*)conditionEffect;
    if (condition.dead && condition.dead != 1) {
        if (cep) {
            killConditionEffect(cep);
            conditionEffect = 0;
            conditionNum = -1;
        }
        return;
    }
    if ((base->type & 4) && (!ccSpcConditionEffectSW() || (base->id == 0 && checkCameraType() == 1))) {
        if (cep) {
            deleteConditionEffect(cep);
            conditionEffect = 0;
            conditionNum = -1;
        }
        return;
    }
    if (condition.paralysis) {
        if (conditionNum == 1) {
            goto keepEffect;
        }
        if (selectEffect == -1) {
            selectEffect = 1;
        }
    }
    if (condition.sleep) {
        if (conditionNum == 5) {
            goto keepEffect;
        }
        if (selectEffect == -1) {
            selectEffect = 5;
        }
    }
    if (condition.confusion) {
        if (conditionNum == 4) {
            goto keepEffect;
        }
        if (selectEffect == -1) {
            selectEffect = 4;
        }
    }
    if (condition.charm) {
        if (conditionNum == 3) {
            goto keepEffect;
        }
        if (selectEffect == -1) {
            selectEffect = 3;
        }
    }
    if (condition.speed) {
        if (!(condition.speedValue <= 1.0f)) {
            if (conditionNum == 22) {
                goto keepEffect;
            }
            if (selectEffect == -1) {
                selectEffect = 22;
            }
        }
        if (condition.speedValue < 1.0f) {
            if (conditionNum == 2) {
                goto keepEffect;
            }
            if (selectEffect == -1) {
                selectEffect = 2;
            }
        }
    }
    if (base->type & 7) {
        ccSpcParam* b = (ccSpcParam*)personality;
        temp = &b->temp;
        time = &b->time;
    }
    else if (base->type & 0x60) {
        ccEnemyParam* b = (ccEnemyParam*)personality;
        temp = &b->temp;
        time = &b->time;
    }
    else if (base->type & 0x80) {
        ccBossParam* b = (ccBossParam*)personality;
        temp = &b->temp;
        time = &b->time;
    }
    if (time->battleAbility.pAtk) {
        if (temp->battleAbility.pAtk > 0) {
            if (conditionNum == 23) {
                goto keepEffect;
            }
            if (selectEffect == -1) {
                selectEffect = 23;
            }
        }
        if (temp->battleAbility.pAtk < 0) {
            if (conditionNum == 7) {
                goto keepEffect;
            }
            if (selectEffect == -1) {
                selectEffect = 7;
            }
        }
    }
    if (time->battleAbility.pDef) {
        if (temp->battleAbility.pDef > 0) {
            if (conditionNum == 24) {
                goto keepEffect;
            }
            if (selectEffect == -1) {
                selectEffect = 24;
            }
        }
        if (temp->battleAbility.pDef < 0) {
            if (conditionNum == 8) {
                goto keepEffect;
            }
            if (selectEffect == -1) {
                selectEffect = 8;
            }
        }
    }
    if (time->battleAbility.pHit) {
        if (temp->battleAbility.pHit > 0) {
            if (conditionNum == 25) {
                goto keepEffect;
            }
            if (selectEffect == -1) {
                selectEffect = 25;
            }
        }
        if (temp->battleAbility.pHit < 0) {
            if (conditionNum == 9) {
                goto keepEffect;
            }
            if (selectEffect == -1) {
                selectEffect = 9;
            }
        }
    }
    if (time->battleAbility.mAtk) {
        if (temp->battleAbility.mAtk > 0) {
            if (conditionNum == 26) {
                goto keepEffect;
            }
            if (selectEffect == -1) {
                selectEffect = 26;
            }
        }
        if (temp->battleAbility.mAtk < 0) {
            if (conditionNum == 10) {
                goto keepEffect;
            }
            if (selectEffect == -1) {
                selectEffect = 10;
            }
        }
    }
    if (time->battleAbility.mDef) {
        if (temp->battleAbility.mDef > 0) {
            if (conditionNum == 27) {
                goto keepEffect;
            }
            if (selectEffect == -1) {
                selectEffect = 27;
            }
        }
        if (temp->battleAbility.mDef < 0) {
            if (conditionNum == 11) {
                goto keepEffect;
            }
            if (selectEffect == -1) {
                selectEffect = 11;
            }
        }
    }
    if (time->battleAbility.mHit) {
        if (temp->battleAbility.mHit > 0) {
            if (conditionNum == 28) {
                goto keepEffect;
            }
            if (selectEffect == -1) {
                selectEffect = 28;
            }
        }
        if (temp->battleAbility.mHit < 0) {
            if (conditionNum == 12) {
                goto keepEffect;
            }
            if (selectEffect == -1) {
                selectEffect = 12;
            }
        }
    }
    if (time->attribute.soil) {
        if (temp->attribute.soil > 0) {
            if (conditionNum == 29) {
                goto keepEffect;
            }
            if (selectEffect == -1) {
                selectEffect = 29;
            }
        }
        if (temp->attribute.soil < 0) {
            if (conditionNum == 13) {
                goto keepEffect;
            }
            if (selectEffect == -1) {
                selectEffect = 13;
            }
        }
    }
    if (time->attribute.water) {
        if (temp->attribute.water > 0) {
            if (conditionNum == 30) {
                goto keepEffect;
            }
            if (selectEffect == -1) {
                selectEffect = 30;
            }
        }
        if (temp->attribute.water < 0) {
            if (conditionNum == 14) {
                goto keepEffect;
            }
            if (selectEffect == -1) {
                selectEffect = 14;
            }
        }
    }
    if (time->attribute.fire) {
        if (temp->attribute.fire > 0) {
            if (conditionNum == 31) {
                goto keepEffect;
            }
            if (selectEffect == -1) {
                selectEffect = 31;
            }
        }
        if (temp->attribute.fire < 0) {
            if (conditionNum == 15) {
                goto keepEffect;
            }
            if (selectEffect == -1) {
                selectEffect = 15;
            }
        }
    }
    if (time->attribute.wind) {
        if (temp->attribute.wind > 0) {
            if (conditionNum == 32) {
                goto keepEffect;
            }
            if (selectEffect == -1) {
                selectEffect = 32;
            }
        }
        if (temp->attribute.wind < 0) {
            if (conditionNum == 16) {
                goto keepEffect;
            }
            if (selectEffect == -1) {
                selectEffect = 16;
            }
        }
    }
    if (time->attribute.thunder) {
        if (temp->attribute.thunder > 0) {
            if (conditionNum == 33) {
                goto keepEffect;
            }
            if (selectEffect == -1) {
                selectEffect = 33;
            }
        }
        if (temp->attribute.thunder < 0) {
            if (conditionNum == 17) {
                goto keepEffect;
            }
            if (selectEffect == -1) {
                selectEffect = 17;
            }
        }
    }
    if (time->attribute.dark) {
        if (temp->attribute.dark > 0) {
            if (conditionNum == 34) {
                goto keepEffect;
            }
            if (selectEffect == -1) {
                selectEffect = 34;
            }
        }
        if (temp->attribute.dark < 0) {
            if (conditionNum == 18) {
                goto keepEffect;
            }
            if (selectEffect == -1) {
                selectEffect = 18;
            }
        }
    }
    if (condition.regeneHP) {
        if (conditionNum == 20) {
            goto keepEffect;
        }
        if (selectEffect == -1) {
            selectEffect = 20;
        }
    }
    if (condition.regeneSP) {
        if (conditionNum == 21) {
            goto keepEffect;
        }
        if (selectEffect == -1) {
            selectEffect = 21;
        }
    }
    if (condition.poison) {
        if (conditionNum == 0) {
            goto keepEffect;
        }
        if (selectEffect == -1) {
            selectEffect = 0;
        }
    }
    if (condition.curse) {
        if (conditionNum == 6) {
            goto keepEffect;
        }
        if (selectEffect == -1) {
            selectEffect = 6;
        }
    }
    if (conditionNum != -1) {
        killConditionEffect(cep);
        conditionEffect = 0;
        conditionNum = -1;
    }
    if (selectEffect != -1) {
        conditionNum = selectEffect;
        goto createEffect;
    }
    return;

keepEffect:
    if (cep) {
        if (conditionNum == cep->now) {
            return;
        }
        killConditionEffect(cep);
    }
createEffect:
    conditionEffect = setConditionEffect(this);
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/common", DispConditionEffect__6ccCharFv);
#endif

void ccChar::ClearConditionEffect()
{
    if (conditionEffect) {
        deleteConditionEffect((ccConditionEffect*)conditionEffect);
        conditionEffect = 0;
    }
    conditionNum = -1;
}

#ifdef NON_MATCHING
int ccChar::CheckCharAttribute(int flag)
{
    ccAttribute* att;
    int mn;
    int an;
    if (base->type & 4) {
        att = &ccGetCharParam(base->id)->elm.attribute;
    }
    else if (base->type & 0x60) {
        att = &ccGetEnemyParam(base->id)->elm.attribute;
    }
    else if (base->type & 0x80) {
        att = &ccGetBossParam(base->id)->elm.attribute;
    }
    else {
        return -1;
    }
    mn = att->soil;
    an = 2;
    if (mn < att->water) {
        mn = att->water;
        an = 3;
    }
    else if (mn == att->water) {
        an = -1;
    }
    if (mn < att->fire) {
        mn = att->fire;
        an = 4;
    }
    else if (mn == att->fire) {
        an = -1;
    }
    if (mn < att->wind) {
        mn = att->wind;
        an = 5;
    }
    else if (mn == att->wind) {
        an = -1;
    }
    if (mn < att->thunder) {
        mn = att->thunder;
        an = 6;
    }
    else if (mn == att->thunder) {
        an = -1;
    }
    if (mn < att->dark) {
        mn = att->dark;
        an = 7;
    }
    else if (mn == att->dark) {
        an = -1;
    }
    if (an >= 0 && flag) {
        switch (an) {
        case 2:
            an = 5;
            break;
        case 5:
            an = 2;
            break;
        case 3:
            an = 4;
            break;
        case 4:
            an = 3;
            break;
        case 6:
            an = 7;
            break;
        case 7:
            an = 6;
            break;
        }
    }
    return an;
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/common", CheckCharAttribute__6ccCharFi);
#endif

void ccClearParamElement(ccCharParamElement* p)
{
    p->battleAbility.pAtk = 0;
    p->battleAbility.pDef = 0;
    p->battleAbility.pHit = 0;
    p->battleAbility.pEva = 0;
    p->battleAbility.mAtk = 0;
    p->battleAbility.mDef = 0;
    p->battleAbility.mHit = 0;
    p->battleAbility.mEva = 0;
    p->attribute.soil = 0;
    p->attribute.water = 0;
    p->attribute.fire = 0;
    p->attribute.wind = 0;
    p->attribute.thunder = 0;
    p->attribute.dark = 0;
    p->tolerance.spirit = 0;
    p->tolerance.body = 0;
}

void ccAddParamElement(ccCharParamElement* d, ccCharParamElement* s, int limMax, int limMin)
{
    ccAddBattleAbility(&d->battleAbility, &s->battleAbility, limMax, limMin);
    ccAddAttribute(&d->attribute, &s->attribute, limMax, limMin);
    ccAddTolerance(&d->tolerance, &s->tolerance, limMax, limMin);
}

void ccAddBattleAbility(ccBattleAbility* d, ccBattleAbility* s, int limMax, int limMin)
{
    d->pAtk += s->pAtk;
    if (d->pAtk > limMax) {
        d->pAtk = limMax;
    }
    else if (d->pAtk < limMin) {
        d->pAtk = limMin;
    }
    d->pDef += s->pDef;
    if (d->pDef > limMax) {
        d->pDef = limMax;
    }
    else if (d->pDef < limMin) {
        d->pDef = limMin;
    }
    d->pHit += s->pHit;
    if (d->pHit > limMax) {
        d->pHit = limMax;
    }
    else if (d->pHit < limMin) {
        d->pHit = limMin;
    }
    d->pEva += s->pEva;
    if (d->pEva > limMax) {
        d->pEva = limMax;
    }
    else if (d->pEva < limMin) {
        d->pEva = limMin;
    }
    d->mAtk += s->mAtk;
    if (d->mAtk > limMax) {
        d->mAtk = limMax;
    }
    else if (d->mAtk < limMin) {
        d->mAtk = limMin;
    }
    d->mDef += s->mDef;
    if (d->mDef > limMax) {
        d->mDef = limMax;
    }
    else if (d->mDef < limMin) {
        d->mDef = limMin;
    }
    d->mHit += s->mHit;
    if (d->mHit > limMax) {
        d->mHit = limMax;
    }
    else if (d->mHit < limMin) {
        d->mHit = limMin;
    }
    d->mEva += s->mEva;
    if (d->mEva > limMax) {
        d->mEva = limMax;
    }
    else if (d->mEva < limMin) {
        d->mEva = limMin;
    }
}

void ccAddAttribute(ccAttribute* d, ccAttribute* s, int limMax, int limMin)
{
    d->soil += s->soil;
    if (d->soil > limMax) {
        d->soil = limMax;
    }
    else if (d->soil < limMin) {
        d->soil = limMin;
    }
    d->water += s->water;
    if (d->water > limMax) {
        d->water = limMax;
    }
    else if (d->water < limMin) {
        d->water = limMin;
    }
    d->fire += s->fire;
    if (d->fire > limMax) {
        d->fire = limMax;
    }
    else if (d->fire < limMin) {
        d->fire = limMin;
    }
    d->wind += s->wind;
    if (d->wind > limMax) {
        d->wind = limMax;
    }
    else if (d->wind < limMin) {
        d->wind = limMin;
    }
    d->thunder += s->thunder;
    if (d->thunder > limMax) {
        d->thunder = limMax;
    }
    else if (d->thunder < limMin) {
        d->thunder = limMin;
    }
    d->dark += s->dark;
    if (d->dark > limMax) {
        d->dark = limMax;
    }
    else if (d->dark < limMin) {
        d->dark = limMin;
    }
}

void ccAddTolerance(ccTolerance* d, ccTolerance* s, int limMax, int limMin)
{
    d->spirit += s->spirit;
    if (d->spirit > limMax) {
        d->spirit = limMax;
    }
    else if (d->spirit < limMin) {
        d->spirit = limMin;
    }
    d->body += s->body;
    if (d->body > limMax) {
        d->body = limMax;
    }
    else if (d->body < limMin) {
        d->body = limMin;
    }
}

void ccMulBattleAbility(ccBattleAbility* d, ccBattleAbility* s, int m)
{
    d->pAtk += s->pAtk * m;
    if (d->pAtk > 999) {
        d->pAtk = 999;
    }
    else if (d->pAtk < 0) {
        d->pAtk = 0;
    }
    d->pDef += s->pDef * m;
    if (d->pDef > 999) {
        d->pDef = 999;
    }
    else if (d->pDef < 0) {
        d->pDef = 0;
    }
    d->pHit += s->pHit * m;
    if (d->pHit > 999) {
        d->pHit = 999;
    }
    else if (d->pHit < 0) {
        d->pHit = 0;
    }
    d->pEva += s->pEva * m;
    if (d->pEva > 999) {
        d->pEva = 999;
    }
    else if (d->pEva < 0) {
        d->pEva = 0;
    }
    d->mAtk += s->mAtk * m;
    if (d->mAtk > 999) {
        d->mAtk = 999;
    }
    else if (d->mAtk < 0) {
        d->mAtk = 0;
    }
    d->mDef += s->mDef * m;
    if (d->mDef > 999) {
        d->mDef = 999;
    }
    else if (d->mDef < 0) {
        d->mDef = 0;
    }
    d->mHit += s->mHit * m;
    if (d->mHit > 999) {
        d->mHit = 999;
    }
    else if (d->mHit < 0) {
        d->mHit = 0;
    }
    d->mEva += s->mEva * m;
    if (d->mEva > 999) {
        d->mEva = 999;
    }
    else if (d->mEva < 0) {
        d->mEva = 0;
    }
}

void ccMulAttribute(ccAttribute* d, ccAttribute* s, int m)
{
    d->soil += s->soil * m;
    if (d->soil > 999) {
        d->soil = 999;
    }
    else if (d->soil < 0) {
        d->soil = 0;
    }
    d->water += s->water * m;
    if (d->water > 999) {
        d->water = 999;
    }
    else if (d->water < 0) {
        d->water = 0;
    }
    d->fire += s->fire * m;
    if (d->fire > 999) {
        d->fire = 999;
    }
    else if (d->fire < 0) {
        d->fire = 0;
    }
    d->wind += s->wind * m;
    if (d->wind > 999) {
        d->wind = 999;
    }
    else if (d->wind < 0) {
        d->wind = 0;
    }
    d->thunder += s->thunder * m;
    if (d->thunder > 999) {
        d->thunder = 999;
    }
    else if (d->thunder < 0) {
        d->thunder = 0;
    }
    d->dark += s->dark * m;
    if (d->dark > 999) {
        d->dark = 999;
    }
    else if (d->dark < 0) {
        d->dark = 0;
    }
}

void ccSetBeffToCondition(ccCondition* d, ccBattleEffect* s)
{
    if (d->drainHP < s->drainHP) {
        d->drainHP = s->drainHP;
    }
    if (d->drainSP < s->drainSP) {
        d->drainSP = s->drainSP;
    }
    if (d->critical < s->critical) {
        d->critical = s->critical;
    }
    if (d->dying < s->dying) {
        d->dying = s->dying;
    }
    if (d->invincible < s->invincible) {
        d->invincible = s->invincible;
    }
}

ccSpcParam* ccGetCharParam(int i)
{
    return &saveData->spcParam[i];
}

ccEnemyParamData* ccGetEnemyParam(int i)
{
    return &enemyTbl[i].param;
}

ccNpcParam* ccGetNpcParam(int i)
{
    return &npcTbl[i].param;
}

ccGimmickParam* ccGetGimmickParam(int i)
{
    return &gimmickTbl[i].param;
}

ccSkillParam* ccGetSkillParam(int i)
{
    return &skillTbl[i];
}

#ifdef NON_MATCHING
ccItemParam* ccGetItemParam(int i)
{
    ccItemParam* it;
    int low;
    int hi;
    low = i & 0xFFFF;
    hi = i >> 16;
    switch (hi) {
    case 10:
        it = itemTblR;
        break;
    case 11:
        it = itemTblD;
        break;
    case 12:
        it = itemTblU;
        break;
    case 13:
        it = itemTblX;
        break;
    case 14:
        it = itemTblT;
        break;
    case 15:
        it = itemTblE;
        break;
    }
    return &it[low];
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/common", ccGetItemParam__Fi);
#endif

ccEquipmentParam* ccGetEquipHeadParam(int i)
{
    return &equipmentHeadTbl[i];
}

ccEquipmentParam* ccGetEquipBodyParam(int i)
{
    return &equipmentBodyTbl[i];
}

ccEquipmentParam* ccGetEquipArmParam(int i)
{
    return &equipmentArmTbl[i];
}

ccEquipmentParam* ccGetEquipLegParam(int i)
{
    return &equipmentLegTbl[i];
}

ccEquipmentParam* ccGetEquipWeapon1Param(int i)
{
    return &equipmentWeapon1Tbl[i];
}

ccEquipmentParam* ccGetEquipWeapon2Param(int i)
{
    return &equipmentWeapon2Tbl[i];
}

ccEquipmentParam* ccGetEquipWeapon3Param(int i)
{
    return &equipmentWeapon3Tbl[i];
}

ccEquipmentParam* ccGetEquipWeapon4Param(int i)
{
    return &equipmentWeapon4Tbl[i];
}

ccEquipmentParam* ccGetEquipWeapon5Param(int i)
{
    return &equipmentWeapon5Tbl[i];
}

ccEquipmentParam* ccGetEquipWeapon6Param(int i)
{
    return &equipmentWeapon6Tbl[i];
}

ccEquipmentParam* ccGetEquipParam(int type, int i)
{
    ccEquipmentParam* eq;
    eq = 0;
    switch (type) {
    case 6:
        eq = &equipmentHeadTbl[i];
        break;
    case 7:
        eq = &equipmentBodyTbl[i];
        break;
    case 8:
        eq = &equipmentArmTbl[i];
        break;
    case 9:
        eq = &equipmentLegTbl[i];
        break;
    case 0:
        eq = &equipmentWeapon1Tbl[i];
        break;
    case 1:
        eq = &equipmentWeapon2Tbl[i];
        break;
    case 2:
        eq = &equipmentWeapon3Tbl[i];
        break;
    case 3:
        eq = &equipmentWeapon4Tbl[i];
        break;
    case 4:
        eq = &equipmentWeapon5Tbl[i];
        break;
    case 5:
        eq = &equipmentWeapon6Tbl[i];
        break;
    }
    return eq;
}

#ifdef NON_MATCHING
ccEquipmentParam* ccGetEquipParam(int i)
{
    int low;
    int hi;
    low = i & 0xFFFF;
    hi = i >> 16;
    return ccGetEquipParam(hi, low);
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/common", ccGetEquipParam__Fi);
#endif

ccEquipmentParam* ccGetJobWeaponParam(int job, int i)
{
    ccEquipmentParam* ep;
    ep = 0;
    switch (job) {
    case 0:
        ep = &equipmentWeapon1Tbl[i];
        break;
    case 1:
        ep = &equipmentWeapon2Tbl[i];
        break;
    case 2:
        ep = &equipmentWeapon3Tbl[i];
        break;
    case 3:
        ep = &equipmentWeapon4Tbl[i];
        break;
    case 4:
        ep = &equipmentWeapon5Tbl[i];
        break;
    case 5:
        ep = &equipmentWeapon6Tbl[i];
        break;
    }
    return ep;
}

int ccGetJobWeaponCategory(int job)
{
    int wt;
    wt = 0;
    switch (job) {
    case 0:
        wt = 0;
        break;
    case 1:
        wt = 1;
        break;
    case 2:
        wt = 2;
        break;
    case 3:
        wt = 3;
        break;
    case 4:
        wt = 4;
        break;
    case 5:
        wt = 5;
        break;
    }
    return wt;
}

ccBossParamData* ccGetBossParam(int i)
{
    return &bossTbl[i];
}

#ifdef NON_MATCHING
void ccExpDistributor(short lv)
{
    ccSpcParam* sp;
    ccChar* pc;
    int i;
    int n;
    int dlv;
    int exp;
    sceVu0FVECTOR pos;
    saveData->erosion -= ccSys->count % 3 + 2;
    if (saveData->erosion < 0) {
        saveData->erosion = 0;
    }
    for (i = 0; i < 18; i++) {
        n = checkPartyMenberNum(i);
        if (n != -1) {
            pc = ccPartyManager.memberChar[n];
            if (!pc->condition.dead && pc->base->level < 99) {
                dlv = lv - pc->base->level;
                if (dlv < -10) {
                    dlv = -10;
                }
                else if (dlv > 10) {
                    dlv = 10;
                }
                exp = expCalcTbl[10 + dlv];
                pc->base->exp += exp;
                sceVu0CopyVector(pos, pc->pos);
                ccEntryFlyFontNewExp(19, exp, pos, pc);
            }
        }
        else if ((saveData->partyMemberFlag & (1 << i)) && (saveData->partyMemberExp & (1 << i))) {
            sp = &saveData->spcParam[i];
            if (sp->base.level < 99) {
                dlv = lv - sp->base.level;
                if (dlv < -10) {
                    dlv = -10;
                }
                else if (dlv > 10) {
                    dlv = 10;
                }
                exp = expCalcTbl[10 + dlv];
                sp->base.exp += exp * 60 / 100;
            }
        }
    }
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/common", ccExpDistributor__Fs);
#endif

#ifdef NON_MATCHING
void ccHitMarkDisp(ccChar* v, ccChar* p)
{
    sceVu0FVECTOR pos;
    sceVu0FVECTOR rot;
    sceVu0FVECTOR a;
    sceVu0FVECTOR b;
    short flip;
    if (!v || !ccCheckTarget(v)) {
        return;
    }
    if (!p || !ccCheckTarget(p)) {
        return;
    }
    sceVu0CopyVector(a, v->pos);
    a[2] += 0.5f * v->base->height;
    sceVu0CopyVector(b, p->pos);
    b[2] += 0.5f * p->base->height;
    sceVu0SubVector(pos, b, a);
    sceVu0Normalize(pos, pos);
    sceVu0ScaleVector(pos, pos, v->base->width);
    sceVu0AddVector(pos, pos, a);
    effHitMark(pos);
    rot[0] = 0.0f;
    v->hitFlip = !v->hitFlip;
    flip = v->hitFlip ? 0x1000 : -0x1000;
    rot[1] = DEG2RAD(flip);
    if (v == p) {
        sceVu0CopyVector(b, v->dirc);
        rot[2] = b[2];
    }
    else {
        sceVu0CopyVector(a, v->pos);
        a[2] = 0.0f;
        sceVu0CopyVector(b, p->pos);
        b[2] = 0.0f;
        sceVu0SubVector(b, b, a);
        rot[2] = DEG2RAD(RAD2DEG(atan2f(b[1], b[0])) + 0x4000);
    }
    effHitRing(pos, rot);
    if (v == p) {
        sceVu0CopyVector(b, v->dirc);
        rot[2] = b[2];
        if (v->hitFlip) {
            rot[2] = DEG2RAD(RAD2DEG(b[2]) - 0x4000);
        }
        else {
            rot[2] = DEG2RAD(RAD2DEG(b[2]) + 0x4000);
        }
    }
    else if (v->hitFlip) {
        rot[2] = atan2f(b[1], b[0]);
    }
    else {
        rot[2] = DEG2RAD(RAD2DEG(atan2f(b[1], b[0])) - 0x8000);
    }
    rot[0] = DEG2RAD(-0x1000);
    effHitPhoton(pos, rot);
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/common", ccHitMarkDisp__FP6ccCharP6ccChar);
#endif

#ifdef NON_MATCHING
int ccCheckConditionSkillSuccess(ccChar* t, int s)
{
    ccTolerance* tot;
    int ret;
    int charType;
    ccSkillParam* sk;
    if (!ccCheckTarget(t)) {
        return 0;
    }
    ret = 1;
    charType = t->base->type;
    if (charType & 7) {
        tot = &((ccSpcParam*)t->personality)->real.tolerance;
    }
    else if (charType & 0x60) {
        tot = &((ccEnemyParam*)t->personality)->real.tolerance;
    }
    else if (charType & 0x80) {
        tot = &((ccBossParam*)t->personality)->real.tolerance;
    }
    else {
        return 0;
    }
    if ((s >= 156 && s <= 158) || (s >= 163 && s <= 165) || (s >= 169 && s <= 173) || s == 174) {
        if (tot->body >= 1000) {
            ret = 0;
        }
        else if (rand() % 1000 + 100 < tot->body) {
            ret = 0;
        }
    }
    if ((s >= 159 && s <= 162) || (s >= 166 && s <= 167) || s == 168) {
        if (tot->spirit >= 1000) {
            ret = 0;
        }
        else if (rand() % 1000 + 100 < tot->spirit) {
            ret = 0;
        }
    }
    return ret;
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/common", ccCheckConditionSkillSuccess__FP6ccChari);
#endif

#ifdef NON_MATCHING
void ccSetLevelParam(ccSpcParam* p, int lvs)
{
    ccCharBaseParam* base;
    ccCharParamElement* elm;
    ccLevelUpTbl* tbl;
    int lv;
    int i;
    ccBattleAbility ba;
    ccAttribute atr;
    elm = &p->elm;
    tbl = &LevelUpParamTbl[p->base.id];
    lv = lvs - p->base.level;
    if (lv > 0) {
        ccMulBattleAbility(&elm->battleAbility, &tbl->battleAbility, lv);
        ccMulAttribute(&elm->attribute, &tbl->attribute, lv);
        elm->tolerance.spirit += tbl->tolerance.spirit * lv;
        if (elm->tolerance.spirit > 999) {
            elm->tolerance.spirit = 999;
        }
        else if (elm->tolerance.spirit < 0) {
            elm->tolerance.spirit = 0;
        }
        elm->tolerance.body += tbl->tolerance.body * lv;
        if (elm->tolerance.body > 999) {
            elm->tolerance.body = 999;
        }
        else if (elm->tolerance.body < 0) {
            elm->tolerance.body = 0;
        }
        p->maxHP += tbl->maxHP * lv;
        p->maxSP += tbl->maxSP * lv;
    }
    else if (lv < 0) {
        for (i = 0; i < -lv; i++) {
            p->base.level--;
            if (p->base.level <= 0) {
                p->base.level = 1;
                break;
            }
            ba.pAtk = -tbl->battleAbility.pAtk;
            ba.pDef = -tbl->battleAbility.pDef;
            ba.pHit = -tbl->battleAbility.pHit;
            ba.pEva = -tbl->battleAbility.pEva;
            ba.mAtk = -tbl->battleAbility.mAtk;
            ba.mDef = -tbl->battleAbility.mDef;
            ba.mHit = -tbl->battleAbility.mHit;
            ba.mEva = -tbl->battleAbility.mEva;
            ccAddBattleAbility(&elm->battleAbility, &ba, 999, 0);
            atr.soil = -tbl->attribute.soil;
            atr.water = -tbl->attribute.water;
            atr.fire = -tbl->attribute.fire;
            atr.wind = -tbl->attribute.wind;
            atr.thunder = -tbl->attribute.thunder;
            atr.dark = -tbl->attribute.dark;
            ccAddAttribute(&elm->attribute, &atr, 999, 0);
            elm->tolerance.spirit += (short)-tbl->tolerance.spirit;
            if (elm->tolerance.spirit > 999) {
                elm->tolerance.spirit = 999;
            }
            else if (elm->tolerance.spirit < 0) {
                elm->tolerance.spirit = 0;
            }
            elm->tolerance.body += (short)-tbl->tolerance.body;
            if (elm->tolerance.body > 999) {
                elm->tolerance.body = 999;
            }
            else if (elm->tolerance.body < 0) {
                elm->tolerance.body = 0;
            }
            p->maxHP -= tbl->maxHP;
            p->maxSP -= tbl->maxSP;
        }
    }
    if (p->maxHP <= 0) {
        p->maxHP = 1;
    }
    if (p->maxHP > 9999) {
        p->maxHP = 9999;
    }
    if (p->maxSP <= 0) {
        p->maxSP = 1;
    }
    if (p->maxSP > 999) {
        p->maxSP = 999;
    }
    p->base.level = lvs;
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/common", ccSetLevelParam__FP10ccSpcParami);
#endif
