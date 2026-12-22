#ifndef PGBREED_H
#define PGBREED_H

#include "libvu0.h"
#include "source/ccSaveData.h"
#include "source/gimmick.h"

class ccAnm;
class ccClump;
class ccEntry;
class ccStream;

// A food's effect on grunty growth
class FOOD_PARAM {
public:
    /* 0x0 */ signed short size;
    /* 0x2 */ signed short smell;
    /* 0x4 */ signed short crooked;
    /* 0x6 */ signed short cruel;
    /* 0x8 */ signed short iq;
    /* 0xA */ signed short pure;
}; /* size 0xc */

// Grunty on the ranch or, once grown, in a field
class ccPGuso : public ccGimmick {
public:
    /* 0x1CC */ ccClump* clumpB;
    /* 0x1D0 */ ccAnm* anmB;
    /* 0x1D4 */ ccStream* ccscB;
    /* 0x1D8 */ ccClump* clumpC;
    /* 0x1DC */ ccAnm* anmC;
    /* 0x1E0 */ ccStream* ccscC;
    /* 0x1F0 */ sceVu0FVECTOR nextPos;
    /* 0x200 */ sceVu0FVECTOR oldPos;
    /* 0x210 */ sceVu0FVECTOR scale;
    /* 0x220 */ sceVu0FVECTOR plPos;
    /* 0x230 */ sceVu0FVECTOR plDir;
    /* 0x240 */ sceVu0FVECTOR camPos;
    /* 0x250 */ sceVu0FVECTOR camView;
    /* 0x260 */ int inuID;
    /* 0x264 */ int localID;
    /* 0x268 */ int actNum;
    /* 0x26C */ int actNumOld;
    /* 0x270 */ int actChange;
    /* 0x274 */ int actProcess;
    /* 0x278 */ int actCnt;
    /* 0x27C */ int anmNum;
    /* 0x280 */ int discNum;
    /* 0x284 */ signed short bodyHitFlag;
    /* 0x286 */ signed short bodyHitCnt;
    /* 0x288 */ signed short posCnt;
    /* 0x28A */ signed short foodKind;
    /* 0x28C */ signed short foodNum;
    /* 0x28E */ signed short gpSub[5];
    /* 0x298 */ signed short adultType;
    /* 0x29A */ signed short dmylevel;
    /* 0x29C */ unsigned short spdeg;
    /* 0x29E */ char growthNum;
    /* 0x29F */ char msgNum;
    /* 0x2A0 */ float dist;
    /* 0x2A4 */ float speed;
    /* 0x2A8 */ float pgScale;
    /* 0x2AC */ float camdist;
    /* 0x2B0 */ float camdeg;
    /* 0x2B4 */ const char** markPos;
    /* 0x2B8 */ const char** markPosRes;
    /* 0x2BC */ const char** anmTbl;
    /* 0x2C0 */ GROWTH_PARAM grow;
    /* 0x2D8 */ GROWTH_PARAM* gSaveParam;
    /* 0x2DC */ int camFlag;
    /* 0x2E0 */ int delFlag;
    /* 0x2E4 */ int evolevel;
    /* 0x2E8 */ int evonum;
    /* 0x2EC */ int evocnt;
    /* 0x2F0 */ int chatcnt;
    /* 0x2F4 */ unsigned char evoflag;
    /* 0x2F5 */ unsigned char exist;
    /* 0x2F6 */ unsigned char chatFlag;
    /* 0x2F7 */ unsigned char foodMode;
    /* 0x2F8 */ float transrate[2];
    /* 0x300 */ int selFood;
    /* 0x304 */ float testScale;
    /* 0x310 */ sceVu0FVECTOR testpos;

    ccPGuso(ccEntry* ent);
    unsigned char main();
    void adultMain();
    void move();
    void JudgeGrowth(GROWTH_PARAM* gp, short (&judge)[6]);
    void paramCalc();
    void evoAct();
    void evoActChibi2();
    void evoActPon1();
    void evoActPon2();
    void evoActAdult();
    void runAway();
    void pgDead();
    void adultSetup();
    void changeAnmPG(int anmNo, int level);
    void burpEff();
    void evoEff();
    void effect();
    void moveCam();
    void testDisp();
}; /* size 0x320 */
static_assert(sizeof(ccPGuso) == 0x320);

extern FOOD_PARAM foodTbl[];

void ccRegisterInu();
void ccSetChibiGuso();
int ccPgAdultCheck(int townNum, int pgType);

void ccAddRequestFileListInu();

#endif
