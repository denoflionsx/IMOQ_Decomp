#define ENEMY_CPP
#define CCENEMY_INIT_SKILL_LIST
#define ENEMY_ACT_ESCAPE_TYPE
#define ENEMY_ACT_MOVE
#define CCCHAR_ENEMY_PARAM
#include "include_asm.h"
#include "source/enemy.h"
#include "source/enethink.h"
#include "system/libccs2.h"

static ccEnemy* ccEnemyNoteChar;

int ccCheckActiveEnemy();

INCLUDE_ASM("asm/gcmn/nonmatchings/source/enemy", ccEnemyInfluence__FP6ccChar);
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
INCLUDE_ASM("asm/gcmn/nonmatchings/source/enemy", routineEnemy__7ccEnemyFv);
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
INCLUDE_ASM("asm/gcmn/nonmatchings/source/enemy", entryDrainEnemy__7ccEnemyFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/enemy", startSkill__7ccEnemyFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/enemy", affectSkill__7ccEnemyFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/enemy", clearSkillList__7ccEnemyFv);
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
