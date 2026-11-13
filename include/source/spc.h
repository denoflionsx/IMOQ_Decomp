#line 2 "D:\\usr\\RpgUS\\prog\\source\\spc.h"
#ifndef SPC_H
#define SPC_H

class ccChar;

ccChar* inviteSpc(int spcID);
void disbandSpc(int spcID);
void ccSpcMessageOpenTrapBox();
void ccSpcSleep();
void ccSpcWakeup();
ccChar* ccSpcGetCharPtr(int i);

class STPOS {
public:
    /* 0x00 */ float type;
    /* 0x04 */ float xp;
    /* 0x08 */ float yp;
    /* 0x0C */ float zp;
    /* 0x10 */ float rot_z;
    /* 0x20 */ sceVu0FVECTOR pos;
    /* 0x30 */ sceVu0FVECTOR dirc;
}; /* size 0x40 */

class ccLevelUpTbl {
public:
    /* 0x00 */ short maxHP;
    /* 0x02 */ short maxSP;
    /* 0x04 */ ccBattleAbility battleAbility;
    /* 0x14 */ ccAttribute attribute;
    /* 0x20 */ ccTolerance tolerance;
}; /* size 0x24 */

char* ccGateHackOutCcsName();

#endif
