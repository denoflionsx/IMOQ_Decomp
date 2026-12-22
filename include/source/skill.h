#line 2 "D:\\usr\\RpgUS\\prog\\source\\skill.h"
#ifndef SKILL_H
#define SKILL_H

class ccSkill;

class ccSkillParam;

class ccChar;

int ccSkillCheck(ccChar* cp);

void ccItemSkillRequest(ccChar* cp, ccChar* tp, int id, int anm);

int ccSkillCostConsume(ccChar* cp, ccSkillParam* param);
int ccSkillRecoveryCheck(int sid);
void ccSkillRequest(ccChar* cp, ccChar* tp, int id);
#ifndef VERSION_JP
void ccItemSkillCompel(ccChar* cp, ccChar* tp, int id, int anm);
void ccItemSkillRequestParam(ccChar* cp, ccChar* tp, int id, int param, int anm);
void ccSkillRequestParam(ccChar* cp, ccChar* tp, int id, int param);
#endif
int ccSkillCheckTypeAttribute(int type);
int ccGetArmsEffectAttribute(int a);
int ccCheckTargetConditionBySkill(ccChar* tp, int sid);

int _ccSkillCheckType(int type);
void _ccSkillModifyCondition(ccChar* creator, ccChar* target, int ID);
void ccThSkill(void* data);
void ccThSkillDelete(void*);

int ccSkillCostCheck(ccChar* cp, int id);
int ccSkillCostCheck(ccChar* cp, ccSkillParam* param);
#ifdef VERSION_JP
int ccSkillCostCheckMax(ccChar* cp, int id);
int ccSkillCostCheckMax(ccChar* cp, ccSkillParam* param);
#elif defined(VERSION_US)
int ccSkillAttributeCheck(int id);
int ccSkillAttributeCheck(ccSkillParam* param);
#else
int ccSkillCostCheckMax(ccChar* cp, int id);
int ccSkillCostCheckMax(ccChar* cp, ccSkillParam* param);
int ccSkillAttributeCheck(int id);
int ccSkillAttributeCheck(ccSkillParam* param);
#endif
int ccSkillRangeCheck(int id, float dist);
int ccSkillRangeCheck(ccSkillParam* param, float dist);
ccSkill* _ccSkillRequest(ccChar* cp, ccChar* tp, int id, int type);
void ccSkillCheckNote(ccAnmNote* note);
int ccSkillCheckType(int id);
int ccSkillCheckType(ccSkillParam* param);
#ifdef VERSION_JP
int ccSkillDamage(ccChar* attacker, ccChar* target, int skillID);
int ccSkillDamage(ccChar* attacker, ccChar* target, ccSkillParam* skillParam);
int ccSkillDamage(ccChar* attacker, float* tPos, int tType, int skillID);
int ccSkillDamage(ccChar* attacker, float* tPos, int tType, ccSkillParam* skillParam);
int ccSkillDamage2(ccChar* attacker, ccChar* target, float* tPos, int tType, ccSkillParam* skillParam);
#else
int ccSkillDamage(ccChar* attacker, ccChar* target, ccSkillParam* skillParam, int skillID);
int ccSkillDamage(ccChar* attacker, ccChar* target, short& acFlag, int skillID);
int ccSkillDamage(ccChar* attacker, ccChar* target, ccSkillParam* skillParam, short& acFlag, int sid);
int ccSkillDamage(ccChar* attacker, float* tPos, int tType, ccSkillParam* skillParam, int sid);
int ccSkillDamage2(ccChar* attacker, ccChar* target, float* tPos, int tType, ccSkillParam* skillParam, short& acFlag, int sid);
#endif
int ccSkillRecovery(ccChar* creator, ccChar* target, int id, int param);
int ccSkillRecovery(ccChar* creator, float* tPos, int id, int param);
int ccSkillHold(ccChar* attacker, ccChar* target, int skillID);
int ccSkillHold(ccChar* attacker, ccChar* target, ccSkillParam* skillParam);
int ccSkillHold(ccChar* caster, float* tPos, int tType, int skillID);
int ccSkillHold(ccChar* caster, float* tPos, int tType, ccSkillParam* skillParam);
#ifdef VERSION_JP
int ccSkillModifyCondition(ccChar* caster, ccChar* target, int skillID, int item);
int ccSkillModifyCondition(ccChar* caster, float* tPos, int tType, int skillID, int item);
#else
int ccSkillModifyCondition(ccChar* caster, ccChar* target, int skillID, int item, int successFlag);
int ccSkillModifyCondition(ccChar* caster, float* tPos, int tType, int skillID, int item, int successFlag);
#endif

#endif
