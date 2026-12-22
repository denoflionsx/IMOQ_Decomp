#line 2 "D:\\usr\\RpgUS\\prog\\source\\rtownnpc.h"
#ifndef RTOWNNPC_H
#define RTOWNNPC_H

#include "source/ccnavi.h"
#include "source/gimmick.h"
#include "system/libcc3d.h"

class ccRtownPC : public ccGimmick {
public:
    /* 0x1E0 */ unsigned char thinkMode;
    /* 0x1F0 */ ccNavi navi;
    /* 0x260 */ sceVu0FVECTOR nextPos;
    /* 0x270 */ sceVu0FVECTOR oldPos;
    /* 0x280 */ sceVu0FVECTOR evNextPos;
    /* 0x290 */ ccRtpcGroup chatGp;
    /* 0x294 */ float transrate;
    /* 0x298 */ float merchanDeg;
    /* 0x29C */ int npcNum;
    /* 0x2A0 */ int ccsType;
    /* 0x2A4 */ short actNum;
    /* 0x2A6 */ short actProcess;
    /* 0x2A8 */ short evActNum;
    /* 0x2AA */ short evActProcess;
    /* 0x2AC */ int actCnt;
    /* 0x2B0 */ short bodyHitFlag;
    /* 0x2B2 */ short bodyHitCnt;
    /* 0x2B4 */ short posCnt;
    /* 0x2B6 */ short changeRouteCnt;
    /* 0x2B8 */ short chatCnt;
#ifndef VERSION_JP
    /* 0x2BA */ short shopNum;
#ifndef VERSION_US
    // signMode's fade phase
    /* 0x2BC */ short transDeg;
    // Row in the SIGN character's marker table
    /* 0x2BE */ short signRandPosNum;
#endif
#endif
    /* 0x2BC, KR/PAL 0x2C0 */ float dist;
    /* 0x2C0, KR/PAL 0x2C4 */ float walkSpd;
    /* 0x2C4, KR/PAL 0x2C8 */ char markPos[4];
    /* 0x2C8, KR/PAL 0x2CC */ char targetNum;
    /* 0x2C9, KR/PAL 0x2CD */ char targetNumOld;
    /* 0x2CA, KR/PAL 0x2CE */ char targetNumStart;
    /* 0x2CC, KR/PAL 0x2D0 */ char** anmTbl;
    /* 0x2D0, KR/PAL 0x2D4 */ unsigned char thinkType;
    /* 0x2D1, KR/PAL 0x2D5 */ unsigned char changeRouteFlag;
#if defined(VERSION_KR) || defined(VERSION_PAL)
    // Placed by ccSetRtownSIGN
    /* 0x2D6 */ unsigned char signFlag;
    // Leaves while the PG music plays
    /* 0x2D7 */ unsigned char pgRaceFlag;
#endif
    /* 0x2D4, KR/PAL 0x2D8 */ ccObj* objHandL;
    /* 0x2D8, KR/PAL 0x2DC */ ccObj* objHandR;
    /* 0x2DC, KR/PAL 0x2E0 */ ccModel* weaponL;
    /* 0x2E0, KR/PAL 0x2E4 */ ccModel* weaponR;
    /* 0x2E4, KR/PAL 0x2E8 */ ccStream* ccsWeapon;

    ccRtownPC(ccEntry* ent);
    void move();
    unsigned char main();
    int normalMode();
#ifndef VERSION_US
    int signMode();
#endif
    int eventMode();
    int whatShop();
    void changeRoute(int changetype);
    void returnRoute();
}; /* size 0x2f0 */

void ccAddRtpcWeapon(int id);
ccChar* ccSetRtownPC(int npcId, int marker);
#ifndef VERSION_US
// Enters an event NPC at the position its event status selects
ccChar* ccSetRtownSIGN(int signID);
#endif

#endif
