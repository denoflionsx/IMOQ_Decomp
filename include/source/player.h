#ifndef PLAYER_H
#define PLAYER_H

#include "libvu0.h"
#include "source/spcchar.h"

class ccAnm;

class ccPlayer : public ccSpcChar {
public:
    /* 0x1E4 bit 0 */ unsigned char cameraFlag : 1;
    /* 0x1E4 bit 1 */ unsigned char inactiveSW : 1;
    /* 0x1E4 bit 2 */ unsigned char installSW : 1;
    /* 0x1E8 */ int ctrlType;
    /* 0x1EC */ int progCtrlFlag;
    /* 0x1F0 */ float angleL;
    /* 0x1F4 */ float speedZ;
    /* 0x1F8 */ float speedRate2;
    /* 0x1FC */ float camRotX;
    /* 0x200 */ float camRotZ;
    /* 0x204 */ float camDist;
    /* 0x208 */ float camOfsZ;
    /* 0x20C */ int camStep;
    /* 0x210 */ int camRotSpeedX;
    /* 0x214 */ int camRotSpeedZ;
    /* 0x218 */ float camDistSpeed;
    /* 0x21C */ int distTg;
    /* 0x220 */ float dircTg;
    /* 0x230 */ sceVu0FVECTOR posView;
    /* 0x240 */ sceVu0FVECTOR posCam;
    /* 0x250 */ sceVu0FVECTOR posEye;
    /* 0x260 */ sceVu0FVECTOR angle;
    /* 0x270 */ sceVu0FVECTOR* posTarget;
    /* 0x280 */ sceVu0FVECTOR movePos;
    /* 0x290 */ sceVu0FVECTOR startPos;
    /* 0x2A0 */ sceVu0FVECTOR goalPos;
    /* 0x2B0 */ sceVu0FVECTOR offsetPos;
    /* 0x2C0 */ sceVu0FVECTOR diskOffset;
    /* 0x2D0 */ ccAnm* skillAnm;
    /* 0x2D4 */ signed short targetCount;
    /* 0x2D6 */ signed short actOneTwoCnt;
    /* 0x2D8 */ signed short stressMeter;

    ccPlayer(int listNum);
    ~ccPlayer();
    void Main();
    int ControlMove();
    float PadLeverPower(float p);
    void AnimCtrl();
    void SetTargetDirc();
    void SetTargetDist();
    void CollisionTest();
    void MapLoopAdjustPos();
    int W2MPos(float* mp, float* wp);
    int W2PPos(float* pp, float* wp);
    int P2WPos(float* wp, float* pp);
    void CameraPosCalc();
    void CameraPosSet();
    void GateHackingOut();
    void ResultOfConditions();
    void CheckNote(ccAnmNote* note);
    int Attack(ccChar* tp, int);
    void DamageActuate(int dmg);
    void AttackCancel();
    void BreakSomething(ccChar* tp);
}; /* size 0x2e0 */
static_assert(sizeof(ccPlayer) == 0x2e0);

class PLWORK {
public:
    /* 0x00 bit 0 */ unsigned char pauseSW : 1;
    /* 0x04 */ int skill;
    /* 0x08 */ int attack;
    /* 0x10 */ sceVu0FVECTOR camPos;
    /* 0x20 */ ccPlayer* pw;
}; /* size 0x30 */
static_assert(sizeof(PLWORK) == 0x30);

extern PLWORK plw;
extern sceVu0FVECTOR spp;
extern int dneFlag;
extern int pgRideFlag;

int ccTransPosW2M(float* m, float* w);
float ccSetGroundHeight(float x, float y);
int ccTransPosW2P(float* p, float* w);
int ccTransPosFW2LW(float* lw, float* fw);
int ccTransPosP2W(float* w, float* p);
int ccCheckGtHackAnm();

ccSpcChar* ccPlayerStart(int listNum, int cmd);
int ccPlayerMenuCheck();

void ccPlayerCheckNote(ccAnmNote* note);
void ccThPlayerDelete(void*);

#endif
