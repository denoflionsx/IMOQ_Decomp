#line 2 "D:\\usr\\RpgUS\\prog\\source\\enemy.h"
#ifndef ENEMY_H
#define ENEMY_H

#include "source/enesub.h"
#include "source/entctrl.h"
#include "source/skillparam.h"

class ccAnmNote;

class ccEnemyThinkParam {
public:
    /* 0x00 */ float area;
    /* 0x04 */ float territory;
    /* 0x08 */ float viewRange;
    /* 0x0C */ float atkRangeA;
    /* 0x10 */ float atkRangeB;
    /* 0x14 */ float atkRangeC;
    /* 0x18 */ int attackDelay;
    /* 0x1C */ float maxSpd;
    /* 0x20 */ float anmSpd;
    /* 0x24 */ int targetType;
}; /* size 0x28 */
typedef char check_size_ccEnemyThinkParam[sizeof(ccEnemyThinkParam) == 0x28 ? 1 : -1];

class ccEnemySkillParam {
public:
    /* 0x00 */ ccSkillParam atc0;
    /* 0x38 */ ccSkillParam atc1;
    /* 0x70 */ int mag0;
    /* 0x74 */ int mag1;
    /* 0x78 */ ccSkillParam ski0;
    /* 0xB0 */ ccSkillParam ski1;
}; /* size 0xe8 */
typedef char check_size_ccEnemySkillParam[sizeof(ccEnemySkillParam) == 0xe8 ? 1 : -1];

class ccEnemyParam {
public:
    /* 0x00 */ ccCharParamElement real;
    /* 0x20 */ ccCharParamElement temp;
    /* 0x40 */ ccCharParamElement time;
    /* 0x60 */ signed short PP;
    /* 0x62 */ signed short PPcount;
}; /* size 0x64 */
typedef char check_size_ccEnemyParam[sizeof(ccEnemyParam) == 0x64 ? 1 : -1];

class ccEnemySkill {
public:
    /* 0x00 bit 0 */ unsigned char atkFlag : 1;
    /* 0x00 bit 1 */ unsigned char intFlag : 1;
    /* 0x00 bit 2 */ unsigned char rangeFlag : 1;
    /* 0x00 bit 3 */ unsigned char costFlag : 1;
#ifdef VERSION_JP
    /* 0x04 */ int atkId;
    /* 0x08 */ int skiId;
#else
    /* 0x01 */ char atkId;
    /* 0x02 */ signed short skiId;
    /* 0x04 */ float percentage;
#endif
    /* 0x08, JP 0x0C */ ccSkillParam* skiParam;
    /* 0x0C, JP 0x10 */ ccChar* skiTarget;
}; /* size 0x10, JP 0x14 */
#ifdef VERSION_JP
typedef char check_size_ccEnemySkill[sizeof(ccEnemySkill) == 0x14 ? 1 : -1];
#else
typedef char check_size_ccEnemySkill[sizeof(ccEnemySkill) == 0x10 ? 1 : -1];
#endif

class ccEnemy : public ccEntryObj {
public:
    /* 0x1D0 */ ccEnemyParam eParam;
    /* 0x234 */ ccCharBaseParam* bParam;
    /* 0x238 */ ccCondition* mycon;
    /* 0x23C */ ccEnemyThinkParam* tParam;
    /* 0x240 */ ccEnemySkillParam* sParam;
    /* 0x244 */ int eneId;
    /* 0x248 */ int race;
    /* 0x24C */ int raceId;
#ifdef VERSION_JP
    /* 0x250 */ int part;
    /* 0x254 bit 0 */ signed short pauseSW : 1;
    /* 0x254 bit 1 */ signed short targetFlag : 1;
    /* 0x254 bit 2 */ signed short actionFlag : 1;
    /* 0x254 bit 3 */ signed short moveFlag : 1;
    /* 0x254 bit 4 */ signed short madFlag : 1;
    /* 0x254 bit 5 */ signed short optFlag0 : 1;
    /* 0x254 bit 6 */ signed short optFlag1 : 1;
    /* 0x256 */ signed short eneType;
    /* 0x258 */ signed short eneRand;
    /* 0x25A */ signed short eneSmoke;
    /* 0x25C */ ccChar* targetPtr;
    /* 0x260 */ float targetDirc;
    /* 0x264 */ float targetDist;
    /* 0x270 */ sceVu0FVECTOR bpos;
    /* 0x280 */ float baseDirc;
    /* 0x284 */ float baseDist;
    /* 0x288 */ float maxSpd;
    /* 0x28C */ float radCnt;
    /* 0x290 */ int hitCnt;
    /* 0x294 */ float hitSpd;
    /* 0x298 */ float speed;
    /* 0x2A0 */ sceVu0FVECTOR mdirc;
    /* 0x2B0 */ signed short actNum;
    /* 0x2B2 */ signed short actCnt;
    /* 0x2B4 */ signed short atkNum;
    /* 0x2B6 */ signed short atkCnt;
    /* 0x2B8 */ signed short atkDellay;
    /* 0x2BA */ signed short cnt;
    /* 0x2BC */ float yoffs;
    /* 0x2C0 */ float zoffs;
    /* 0x2C4 */ signed short anmNum;
    /* 0x2C6 */ signed short anmNumOld;
    /* 0x2C8 */ unsigned short frameNum;
    /* 0x2CA */ signed short anmFlag;
    /* 0x2CC */ int skillId;
    /* 0x2D0 */ ccSkillParam* skillParam;
    /* 0x2D4 */ ccChar* skillTarget;
#else
    /* 0x250 bit 0 */ unsigned short targetFlag : 1;
    /* 0x250 bit 1 */ unsigned short actionFlag : 1;
    /* 0x250 bit 2 */ unsigned short drainFlag : 1;
    /* 0x250 bit 3 */ unsigned short moveFlag : 2;
    /* 0x250 bit 5 */ unsigned short madFlag : 1;
    /* 0x250 bit 6 */ unsigned short virusFlag : 1;
    /* 0x250 bit 7 */ unsigned short optFlag0 : 1;
    /* 0x250 bit 8 */ unsigned short optFlag1 : 1;
    /* 0x252 */ signed short eneType;
    /* 0x254 */ signed short eneRand;
    /* 0x256 */ signed short eneSmoke;
    /* 0x258 */ signed short enePart;
    /* 0x25A */ signed short actNum;
    /* 0x25C */ signed short actCnt;
    /* 0x25E */ signed short atkNum;
    /* 0x260 */ signed short atkCnt;
    /* 0x262 */ signed short atkDellay;
    /* 0x264 */ signed short drainCnt;
    /* 0x266 */ signed short damageCnt;
    /* 0x268 */ ccChar* targetPtr;
    /* 0x26C */ float targetDirc;
    /* 0x270 */ float targetDist;
    /* 0x274 */ float crisisRate;
    /* 0x278 */ float baseDirc;
    /* 0x27C */ float baseDist;
    /* 0x280 */ sceVu0FVECTOR bpos;
    /* 0x290 */ sceVu0FVECTOR mdirc;
    /* 0x2A0 */ float maxSpd;
    /* 0x2A4 */ float radCnt;
    /* 0x2A8 */ int hitCnt;
    /* 0x2AC */ float hitSpd;
    /* 0x2B0 */ float speed;
    /* 0x2B4 */ float yoffs;
    /* 0x2B8 */ float zoffs;
    /* 0x2BC */ signed short anmNum;
    /* 0x2BE */ signed short anmNumOld;
    /* 0x2C0 */ unsigned short frameNum;
    /* 0x2C2 */ signed short anmFlag;
    /* 0x2C4 */ float lifeRate;
    /* 0x2C8 */ int skillId;
    /* 0x2CC */ ccSkillParam* skillParam;
    /* 0x2D0 */ ccChar* skillTarget;
    /* 0x2D4 */ int skillNum;
#endif
    /* 0x2D8 */ ccEnemySkill skillList[6];
#ifdef VERSION_JP
    /* 0x350 */ int skillNum;
#endif

    // Virtuals in vtable order
    ccEnemy();
    unsigned char main();

#ifdef VERSION_US
    virtual unsigned char freeze()
    {
        return freezeFlag != 0;
    }
#elif defined(VERSION_KR) || defined(VERSION_PAL)
    virtual unsigned char freeze()
    {
        return freezeFlag;
    }
#endif
    virtual void think()
    {
    }
    virtual void action()
    {
    }
    virtual void exclusive()
    {
    }
    virtual void note(ccAnmNote* note)
    {
    }

    void initEnemy(ccEntry* ent);
    void defaultThink();
    unsigned char selectAttack();
    void setInterval();
    unsigned char selectTarget(int lttype);
    unsigned char selectTarget();
#ifdef VERSION_JP
    void makeSkillList();
#else
    void initSkillList();
    void setSkillRate();
#endif
    void actFollow(float tMd, float pMd, float tSpd, float pSpd, float pRed);
    void actEscape();

#ifdef VERSION_JP
    void actEscape(float zoom);
#else
    void actEscape(int escType, float escReduce);
#endif

    void actMove(float targetMd, float paramMd, float targetDd, float paramDd, float targetSpd, float paramSpd, float paramReduce);
    void actSlide(float tMd, float pMd, float tSpd, float pSpd, float pRed);
    void dispEnemy();
    void initEnemyCCS(ccEntry* ent);
    void checkEnemy();
    void moveEnemy();
    void animEnemy();
    void interruptThink();
    int checkSkillList();
#ifndef VERSION_JP
    void actEscapeX();
#endif
    void setAct(int act);
    unsigned char checkSkillTarget(ccChar* t);
#ifndef VERSION_JP
    void checkCrisisRate();
#endif
    void startSkill();
    void affectSkill();
    unsigned char checkSkillRange(ccChar* ch, float range);
#ifdef VERSION_JP
    ccChar* selectSkillTarget(ccSkillParam* spp);
#else
    ccChar* selectSkillTarget(int sid, ccSkillParam* spp);
#endif
    unsigned char affectEnemy();
#ifndef VERSION_JP
    void routineEnemy();
#endif
    void entryDrainEnemy();
    void clearSkillList();
    void clearTarget();
    void noteEnemy();
    void clearConditionEnemy();
}; /* size 0x340, JP 0x360 */
#ifdef VERSION_JP
typedef char check_size_ccEnemy[sizeof(ccEnemy) == 0x360 ? 1 : -1];
#else
typedef char check_size_ccEnemy[sizeof(ccEnemy) == 0x340 ? 1 : -1];
#endif

class ccEnemyWpInfo {
public:
    /* 0x00 */ char* dmyName;
    /* 0x04 */ char* objName;
    /* 0x08 */ int type;
    /* 0x0C */ float scale;
    /* 0x10 */ float inpAlpha;
    /* 0x14 */ unsigned short inpNum;
    /* 0x16 */ unsigned short life;
    /* 0x18 */ unsigned short edgeNum;
    /* 0x20 */ sceVu0FVECTOR pos[4];
}; /* size 0x60 */
typedef char check_size_ccEnemyWpInfo[sizeof(ccEnemyWpInfo) == 0x60 ? 1 : -1];

class ccEnemyWeaponCtrl {
public:
    /* 0x00 */ int wpNum;
    /* 0x04 */ ccEnemyWeapon* wpTop;

    ccEnemyWeaponCtrl(int wn, ccEnemyWpInfo* wi, ccEntryObj* op);
    ~ccEnemyWeaponCtrl();
    void ctrl(ccEntryObj* lobj);
    void note(ccEntryObj* lobj, ccAnmNote* note);
}; /* size 0x8 */
typedef char check_size_ccEnemyWeaponCtrl[sizeof(ccEnemyWeaponCtrl) == 0x8 ? 1 : -1];

class ccEnemyDustInfo {
public:
    /* 0x00 */ unsigned char anmNum;
    /* 0x01 */ unsigned char div;
    /* 0x02 */ unsigned char life;
    /* 0x03 */ unsigned char blank;
    /* 0x04 */ signed short frame0;
    /* 0x06 */ signed short frame1;
    /* 0x08 */ float scale;
    /* 0x0C */ float radius;
    /* 0x10 */ sceVu0FVECTOR opos;
}; /* size 0x20 */
typedef char check_size_ccEnemyDustInfo[sizeof(ccEnemyDustInfo) == 0x20 ? 1 : -1];

#ifdef VERSION_JP
void ccEnemyGenerateDust(int num, ccEnemyDustInfo* info, ccEntryObj* chr);
#else
class ccEnemyDustCtrl {
public:
    /* 0x00 */ int dsNum;
    /* 0x04 */ ccEnemyDust* dsTop;

    ccEnemyDustCtrl(int dn, ccEnemyDustInfo* di, ccEntryObj* op);
    ~ccEnemyDustCtrl();
    void ctrl(ccEntryObj* lobj, int note);
}; /* size 0x8 */
typedef char check_size_ccEnemyDustCtrl[sizeof(ccEnemyDustCtrl) == 0x8 ? 1 : -1];
#endif

void ccEnemyInfluence(ccChar* p);

#endif
