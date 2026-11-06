// Characters (source/common.cpp). Layouts from the game's DWARF info
// (docs/dwarf/source/common.h).
#ifndef COMMON_H
#define COMMON_H

#include "libvu0.h"

#ifdef CCCHAR_BOSS_PARAM
class ccBossParam;
class ccBossParamData;
#endif
class ccNpcParam;
class ccAnm;
class ccClump;
class ccSpcParam;
class ccStream;

// Character parameters. Generated from the game's DWARF info by
// tools/dwarf_class.py; each class checks its size.
class ccCharBaseParam {  // size 0x24
public:
    /* 0x00 */ char *name;
    /* 0x04 */ char *ccsname;
    /* 0x08 */ int type;
    /* 0x0C */ signed short id;
    /* 0x0E */ signed short level;
    /* 0x10 */ signed short exp;
    /* 0x14 */ int gold;
    /* 0x18 */ float height;
    /* 0x1C */ float width;
    /* 0x20 */ void *msg;
};
typedef char check_size_ccCharBaseParam[sizeof(ccCharBaseParam) == 0x24 ? 1 : -1];

class ccBattleAbility {  // size 0x10
public:
    /* 0x00 */ signed short pAtk;
    /* 0x02 */ signed short pDef;
    /* 0x04 */ signed short pHit;
    /* 0x06 */ signed short pEva;
    /* 0x08 */ signed short mAtk;
    /* 0x0A */ signed short mDef;
    /* 0x0C */ signed short mHit;
    /* 0x0E */ signed short mEva;
};
typedef char check_size_ccBattleAbility[sizeof(ccBattleAbility) == 0x10 ? 1 : -1];

class ccAttribute {  // size 0xc
public:
    /* 0x00 */ signed short soil;
    /* 0x02 */ signed short water;
    /* 0x04 */ signed short fire;
    /* 0x06 */ signed short wind;
    /* 0x08 */ signed short thunder;
    /* 0x0A */ signed short dark;
};
typedef char check_size_ccAttribute[sizeof(ccAttribute) == 0xc ? 1 : -1];

class ccTolerance {  // size 0x4
public:
    /* 0x00 */ signed short spirit;
    /* 0x02 */ signed short body;
};
typedef char check_size_ccTolerance[sizeof(ccTolerance) == 0x4 ? 1 : -1];

class ccCharParamElement {  // size 0x20
public:
    /* 0x00 */ ccBattleAbility battleAbility;
    /* 0x10 */ ccAttribute attribute;
    /* 0x1C */ ccTolerance tolerance;
};
typedef char check_size_ccCharParamElement[sizeof(ccCharParamElement) == 0x20 ? 1 : -1];

class ccEquipment {  // size 0xc
public:
    /* 0x00 */ signed short head;
    /* 0x02 */ signed short body;
    /* 0x04 */ signed short arm;
    /* 0x06 */ signed short leg;
    /* 0x08 */ signed short weapon;
    /* 0x0A */ signed short shield;
};
typedef char check_size_ccEquipment[sizeof(ccEquipment) == 0xc ? 1 : -1];

class ccSpcParam {  // size 0xdc
public:
    /* 0x00 */ ccCharBaseParam base;
    /* 0x24 */ signed short maxHP;
    /* 0x26 */ signed short maxSP;
    /* 0x28 */ ccCharParamElement elm;
    /* 0x48 */ ccCharParamElement real;
    /* 0x68 */ ccCharParamElement tune;
    /* 0x88 */ ccCharParamElement temp;
    /* 0xA8 */ ccCharParamElement time;
    /* 0xC8 */ ccEquipment equipment;
    /* 0xD4 */ float velocity;
    /* 0xD8 */ signed short job;
    /* 0xDA */ signed short friendship;
};
typedef char check_size_ccSpcParam[sizeof(ccSpcParam) == 0xdc ? 1 : -1];

class ccCondition {  // size 0x24
public:
    /* 0x00 */ signed short dead;
    /* 0x02 */ signed short hold;
    /* 0x04 */ signed short drainHP;
    /* 0x06 */ signed short drainSP;
    /* 0x08 */ signed short critical;
    /* 0x0A */ signed short dying;
    /* 0x0C */ signed short invincible;
    /* 0x0E */ signed short regeneSP;
    /* 0x10 */ signed short curse;
    /* 0x12 */ signed short sleep;
    /* 0x14 */ signed short confusion;
    /* 0x16 */ signed short charm;
    /* 0x18 */ signed short regeneHP;
    /* 0x1A */ signed short poison;
    /* 0x1C */ signed short paralysis;
    /* 0x1E */ signed short speed;
    /* 0x20 */ float speedValue;
};

class ccGimmickParam {  // size 0x24
public:
    /* 0x00 */ ccCharBaseParam base;
};
typedef char check_size_ccGimmickParam[sizeof(ccGimmickParam) == 0x24 ? 1 : -1];

class ccChar {  // size 0xe0
public:
    /* 0x00 */ ccCharBaseParam* base;
    /* 0x04 */ void* personality;
    /* 0x08 */ ccCondition condition;
    /* 0x2C */ void* conditionEffect;
    /* 0x30 */ int conditionNum;
    /* 0x40 */ sceVu0FVECTOR pos;
    /* 0x50 */ sceVu0FVECTOR posP;
    /* 0x60 */ sceVu0FVECTOR dirc;
    /* 0x70 */ signed short HP;
    /* 0x72 */ signed short SP;
    /* 0x74 */ signed short maxHP;
    /* 0x76 */ signed short maxSP;
    /* 0x78 */ ccChar* targetChar;
    /* 0x7C */ signed short skillID;
    /* 0x7E */ signed short skillStatus;
    /* 0x80 */ int hitAttribute;
    /* 0x84 */ unsigned char hitFlip;
    /* 0x88 */ float transparency;
    /* 0x8C */ float setTransparency;
    /* 0x90 */ int transDist;
    /* 0x94 */ void (*affectFunc)(ccChar*);
    /* 0x98 */ ccChar* affectPerson;
    /* 0x9C */ signed short affectType;
    /* 0x9E */ signed short affectParam[3];
    /* 0xA4 */ signed short affectHoldNest;
    /* 0xA6 */ signed short affectColorFix;
    /* 0xA8 */ signed short affectColorCnt;
    /* 0xAA */ signed short affectColorRate;
    /* 0xAC */ unsigned int affectColor;
    /* 0xB0 */ int affectMask;
    /* 0xB4 */ signed short conditionColorCnt;
    /* 0xB6 */ signed short conditionColorRate;
    /* 0xB8 */ unsigned int conditionColor;
    /* 0xBC */ ccChar* cmndLink;
    /* 0xC0 */ ccChar* cmndSort;
    /* 0xC4 */ float cmndDist;
    /* 0xC8 */ float cmndDirc;
    /* 0xCC */ ccStream* ccsc;
    /* 0xD0 */ ccClump* clump;
    /* 0xD4 */ ccAnm* anm;

    ccChar();
    ~ccChar();
    void ClearConditionEffect();
    void SetBaseParam(ccSpcParam* b);
    void SetBaseParam(ccGimmickParam* b);
    void SetBaseParam(ccNpcParam* b);
#ifdef CCCHAR_BOSS_PARAM
    // Only for the boss files (they define CCCHAR_BOSS_PARAM before their
    // includes): one more declaration here shifts the stale float-order bytes
    // of knob-tuned files that include this header (gmcircle's main).
    void SetBaseParam(ccBossParamData* b, ccBossParam* p);
#endif
    int Draw();
    int CalcBattleDamage(ccChar* t, int s, float mag, int h);
    void EntryAffect(ccChar* ch, short t, short p0, short p1, short p2);
};

class ccCharHit {  // size 0x50
public:
    /* 0x00 */ int hitSW;
    /* 0x04 */ int mask;
    /* 0x08 */ int mask2;
    /* 0x0C */ int type;
    /* 0x10 */ ccCharHit* next;
    /* 0x14 */ float radius;
    /* 0x18 */ float height;
    /* 0x20 */ sceVu0FVECTOR pos;
    /* 0x30 */ sceVu0FVECTOR offset;
    /* 0x40 */ unsigned int attlibute;

    ccCharHit();
    ~ccCharHit();
    void SetHitSW(int sw);
    void HitEnable();
    void HitDisable();
    int CollisionDetection();
};

ccGimmickParam* ccGetGimmickParam(int i);
ccNpcParam* ccGetNpcParam(int i);

#endif
