#ifndef RTOWNNPC_H
#define RTOWNNPC_H

#include "source/ccnavi.h"
#include "source/gimmick.h"
#include "system/libcc3d.h"

class ccRtownPC : public ccGimmick {
public:
    /* 0x1CC */ unsigned char thinkMode;
    /* 0x1D0 */ ccNavi navi;
    /* 0x240 */ sceVu0FVECTOR nextPos;
    /* 0x250 */ sceVu0FVECTOR oldPos;
    /* 0x260 */ sceVu0FVECTOR evNextPos;
    /* 0x270 */ ccRtpcGroup chatGp;
    /* 0x274 */ float transrate;
    /* 0x278 */ float merchanDeg;
    /* 0x27C */ int npcNum;
    /* 0x280 */ int ccsType;
    /* 0x284 */ short actNum;
    /* 0x286 */ short actProcess;
    /* 0x288 */ short evActNum;
    /* 0x28A */ short evActProcess;
    /* 0x28C */ int actCnt;
    /* 0x290 */ short bodyHitFlag;
    /* 0x292 */ short bodyHitCnt;
    /* 0x294 */ short posCnt;
    /* 0x296 */ short changeRouteCnt;
    /* 0x298 */ short chatCnt;
    /* 0x29A */ short shopNum;
    // signMode's fade phase
    /* 0x29C */ short transDeg;
    // Row in the SIGN character's marker table
    /* 0x29E */ short signRandPosNum;
    /* 0x2A0 */ float dist;
    /* 0x2A4 */ float walkSpd;
    /* 0x2A8 */ char markPos[4];
    /* 0x2AC */ char targetNum;
    /* 0x2AD */ char targetNumOld;
    /* 0x2AE */ char targetNumStart;
    /* 0x2B0 */ const char** anmTbl;
    /* 0x2B4 */ unsigned char thinkType;
    /* 0x2B5 */ unsigned char changeRouteFlag;
    // Placed by ccSetRtownSIGN
    /* 0x2B6 */ unsigned char signFlag;
    // Leaves while the PG music plays
    /* 0x2B7 */ unsigned char pgRaceFlag;
    /* 0x2B8 */ ccObj* objHandL;
    /* 0x2BC */ ccObj* objHandR;
    /* 0x2C0 */ ccModel* weaponL;
    /* 0x2C4 */ ccModel* weaponR;
    /* 0x2C8 */ ccStream* ccsWeapon;

    ccRtownPC(ccEntry* ent);
    void move();
    unsigned char main();
    int normalMode();
    int signMode();
    int eventMode();
    int whatShop();
    void changeRoute(int changetype);
    void returnRoute();
}; /* size 0x2d0 */

void ccAddRtpcWeapon(int id);
ccChar* ccSetRtownPC(int npcId, int marker);
// Enters an event NPC at the position its event status selects
ccChar* ccSetRtownSIGN(int signID);

#endif
