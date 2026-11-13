#line 2 "D:\\usr\\RpgUS\\prog\\source\\skill.h"
#ifndef SKILL_H
#define SKILL_H

class ccSkillParam;

class ccChar;

int ccSkillCheck(ccChar* cp);

void ccItemSkillRequest(ccChar* cp, ccChar* tp, int id, int anm);

int ccSkillCostConsume(ccChar* cp, ccSkillParam* param);
int ccSkillRecoveryCheck(int sid);
void ccSkillRequest(ccChar* cp, ccChar* tp, int id);
void ccItemSkillCompel(ccChar* cp, ccChar* tp, int id, int anm);
void ccItemSkillRequestParam(ccChar* cp, ccChar* tp, int id, int param, int anm);
void ccSkillRequestParam(ccChar* cp, ccChar* tp, int id, int param);
int ccSkillCheckTypeAttribute(int type);
int ccGetArmsEffectAttribute(int a);
int ccCheckTargetConditionBySkill(ccChar* tp, int sid);

int _ccSkillCheckType(int);
void _ccSkillModifyCondition(ccChar*, ccChar*, int);
void ccThSkill(void*);
void ccThSkillDelete(void*);

#endif
