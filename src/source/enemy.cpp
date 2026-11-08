#define ENEMY_CPP
#define CCENEMY_INIT_SKILL_LIST
#define ENEMY_ACT_ESCAPE_TYPE
#define ENEMY_ACT_MOVE
#define CCCHAR_ENEMY_PARAM
#include "include_asm.h"
#include "source/effect.h"
#include "source/enemy.h"
#include "source/enethink.h"
#include "source/entctrl.h"
#include "source/event.h"
#include "system/libccs2.h"

static ccEnemy* ccEnemyNoteChar;

int ccCheckActiveEnemy();
int ccGetDrainId(int id);
unsigned char ccCheckDrainEnemy(int id);
ccEffect* effAfterDrain(ccChar* target, int size);

void ccEnemyInfluence(ccChar* ch)
{
    ccEnemy* ene = (ccEnemy*)ch;

    ene->affectFlag = 1;
    if (ene->affectEnemy()) {
        ene->drainFlag = 1;
    }
}

INCLUDE_ASM("asm/gcmn/nonmatchings/source/enemy", ccEnemyCheckNote__FP9ccAnmNote);
void ccEnemy::note(ccAnmNote* note)
{
}

INCLUDE_ASM("asm/gcmn/nonmatchings/source/enemy", __ct__7ccEnemyFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/enemy", main__7ccEnemyFv);
void ccEnemy::exclusive()
{
}

void ccEnemy::action()
{
}

void ccEnemy::think()
{
}

unsigned char ccEnemy::freeze()
{
    return freezeFlag != 0;
}

INCLUDE_ASM("asm/gcmn/nonmatchings/source/enemy", initEnemyCCS__7ccEnemyFP7ccEntry);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/enemy", initEnemy__7ccEnemyFP7ccEntry);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/enemy", setAct__7ccEnemyFi);
void ccEnemy::clearConditionEnemy()
{
    ClearCondition(&eParam);
    ClearConditionEffect();
}

INCLUDE_ASM("asm/gcmn/nonmatchings/source/enemy", checkCrisisRate__7ccEnemyFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/enemy", checkEnemy__7ccEnemyFv);
void ccEnemy::routineEnemy()
{
    CalcReal(0);
    lifeRate = (float)HP / maxHP;
    maxSpd = mycon->speedValue * (tParam->maxSpd * hitSpd);
    if (atkDellay > 0) {
        atkDellay--;
    }
    if (eventMng->puppetShow && atkDellay > 0) {
        atkDellay--;
    }
    if (actNum != 7 && damageCnt > 0) {
        damageCnt--;
    }
}

INCLUDE_ASM("asm/gcmn/nonmatchings/source/enemy", affectEnemy__7ccEnemyFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/enemy", moveEnemy__7ccEnemyFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/enemy", animEnemy__7ccEnemyFv);
void ccEnemy::noteEnemy()
{
    ccEnemyNoteChar = this;
    anm->NoteProcess();
}

INCLUDE_ASM("asm/gcmn/nonmatchings/source/enemy", dispEnemy__7ccEnemyFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/enemy", defaultThink__7ccEnemyFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/enemy", interruptThink__7ccEnemyFv);
// Spawns the drained form of this enemy at its position.
void ccEnemy::entryDrainEnemy()
{
    ccChar* ch;
    ccEntry* ent;
    ccEntryParam ep;
    int lid;
    ccCondition* lc;
    short dc;

    lid = ccGetDrainId(eneId);
    ccEntryParamCopy(&ep, &entParam);
    sceVu0CopyVector(ep.pos, pos);
    sceVu0CopyVector(ep.dirc, dirc);
    ep.type = 0;
    ep.id = lid;
    ch = g_entCtrl->entryObject(&ep, 1);
    ch->transparency = 1.0f;
    ch->setTransparency = 1.0f;
    fadeFlag = 0;
    lc = &ch->condition;
    lc->dead = 1;
    dc = ccCheckDrainEnemy(lid) ? 60 : 30;
    ((ccEnemy*)ch)->drainCnt = dc;
    effAfterDrain(ch, -1);
}

INCLUDE_ASM("asm/gcmn/nonmatchings/source/enemy", startSkill__7ccEnemyFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/enemy", affectSkill__7ccEnemyFv);
void ccEnemy::clearSkillList()
{
    int i;

    for (i = 0; i < 6; i++) {
        skillList[i].atkFlag = 0;
        skillList[i].intFlag = 0;
        skillList[i].rangeFlag = 0;
        skillList[i].costFlag = 0;
        skillList[i].atkId = -1;
        skillList[i].skiId = -1;
        skillList[i].percentage = 0.0f;
        skillList[i].skiParam = 0;
        skillList[i].skiTarget = 0;
    }
    skillNum = 0;
}

INCLUDE_ASM("asm/gcmn/nonmatchings/source/enemy", initSkillList__7ccEnemyFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/enemy", setSkillRate__7ccEnemyFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/enemy", checkSkillList__7ccEnemyFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/enemy", checkSkillRange__7ccEnemyFP6ccCharf);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/enemy", selectSkillTarget__7ccEnemyFiP12ccSkillParam);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/enemy", selectAttack__7ccEnemyFv);
void ccEnemy::setInterval()
{
    atkDellay = tParam->attackDelay + ccCheckActiveEnemy() * 8;
}

void ccEnemy::clearTarget()
{
    targetFlag = 0;
    targetDirc = mdirc[2] = dirc[2];
}

INCLUDE_ASM("asm/gcmn/nonmatchings/source/enemy", selectTarget__7ccEnemyFi);
unsigned char ccEnemy::selectTarget()
{
    return selectTarget(tParam->targetType);
}

INCLUDE_ASM("asm/gcmn/nonmatchings/source/enemy", actMove__7ccEnemyFfffffff);
void ccEnemy::actFollow(float tMd, float pMd, float tSpd, float pSpd, float pRed)
{
    actMove(tMd, pMd, tMd, pMd, tSpd, pSpd, pRed);
}

void ccEnemy::actSlide(float tMd, float pMd, float tSpd, float pSpd, float pRed)
{
    actMove(dirc[2], pMd, tMd, pMd, tSpd, pSpd, pRed);
}

INCLUDE_ASM("asm/gcmn/nonmatchings/source/enemy", actEscape__7ccEnemyFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/enemy", actEscape__7ccEnemyFif);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/enemy", actEscapeX__7ccEnemyFv);
