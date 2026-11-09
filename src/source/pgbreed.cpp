#include "include_asm.h"
#include "libvu0.h"
#include "math.h"
#include "stdlib.h"
#include "source/calc.h"
#include "source/effect.h"
#include "source/entctrl.h"
#include "source/gimmick.h"
#include "source/hit.h"
#include "source/sndlib.h"
#include "source/world_man.h"
#include "system/libcc3d.h"
#include "system/libccs.h"
#include "system/libccs2.h"

class GROWTH_PARAM {
public:
    /* 0x00 */ signed short level;
    /* 0x02 */ signed short size;
    /* 0x04 */ signed short smell;
    /* 0x06 */ signed short crooked;
    /* 0x08 */ signed short cruel;
    /* 0x0A */ signed short iq;
    /* 0x0C */ signed short pure;
    /* 0x0E */ signed short type[3];
    /* 0x14 */ int foodNum;
}; /* size 0x18 */

class ccPGuso : public ccGimmick {
public:
    /* 0x1E0 */ ccClump* clumpB;
    /* 0x1E4 */ ccAnm* anmB;
    /* 0x1E8 */ ccStream* ccscB;
    /* 0x1EC */ ccClump* clumpC;
    /* 0x1F0 */ ccAnm* anmC;
    /* 0x1F4 */ ccStream* ccscC;
    /* 0x200 */ sceVu0FVECTOR nextPos;
    /* 0x210 */ sceVu0FVECTOR oldPos;
    /* 0x220 */ sceVu0FVECTOR scale;
    /* 0x230 */ sceVu0FVECTOR plPos;
    /* 0x240 */ sceVu0FVECTOR plDir;
    /* 0x250 */ sceVu0FVECTOR camPos;
    /* 0x260 */ sceVu0FVECTOR camView;
    /* 0x270 */ int inuID;
    /* 0x274 */ int localID;
    /* 0x278 */ int actNum;
    /* 0x27C */ int actNumOld;
    /* 0x280 */ int actChange;
    /* 0x284 */ int actProcess;
    /* 0x288 */ int actCnt;
    /* 0x28C */ int anmNum;
    /* 0x290 */ int discNum;
    /* 0x294 */ signed short bodyHitFlag;
    /* 0x296 */ signed short bodyHitCnt;
    /* 0x298 */ signed short posCnt;
    /* 0x29A */ signed short foodKind;
    /* 0x29C */ signed short foodNum;
    /* 0x29E */ signed short gpSub[5];
    /* 0x2A8 */ signed short adultType;
    /* 0x2AA */ signed short dmylevel;
    /* 0x2AC */ unsigned short spdeg;
    /* 0x2AE */ char growthNum;
    /* 0x2AF */ char msgNum;
    /* 0x2B0 */ float dist;
    /* 0x2B4 */ float speed;
    /* 0x2B8 */ float pgScale;
    /* 0x2BC */ float camdist;
    /* 0x2C0 */ float camdeg;
    /* 0x2C4 */ char** markPos;
    /* 0x2C8 */ char** markPosRes;
    /* 0x2CC */ char** anmTbl;
    /* 0x2D0 */ GROWTH_PARAM grow;
    /* 0x2E8 */ GROWTH_PARAM* gSaveParam;
    /* 0x2EC */ int camFlag;
    /* 0x2F0 */ int delFlag;
    /* 0x2F4 */ int evolevel;
    /* 0x2F8 */ int evonum;
    /* 0x2FC */ int evocnt;
    /* 0x300 */ int chatcnt;
    /* 0x304 */ unsigned char evoflag;
    /* 0x305 */ unsigned char exist;
    /* 0x306 */ unsigned char chatFlag;
    /* 0x307 */ unsigned char foodMode;
    /* 0x308 */ float transrate[2];
    /* 0x310 */ int selFood;
    /* 0x314 */ float testScale;
    /* 0x320 */ sceVu0FVECTOR testpos;

    ccPGuso(ccEntry* ent);
    unsigned char main();
    void adultMain();
    void move();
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
}; /* size 0x330 */
typedef char check_size_ccPGuso[sizeof(ccPGuso) == 0x330 ? 1 : -1];

static ccPGuso* pgPtr;

INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", lit968_6AE0C0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", lit969_6AE0D0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", lit970_6AE0E0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", lit971_6AE0F0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", lit972_6AE100);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", pgAnmTblA);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", lit973_6AE110);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", lit974_6AE120);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", lit975_6AE130);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", lit976_6AE140);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", lit977_6AE150);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", pgAnmTblB);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", lit978_6AE160);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", lit979_6AE170);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", lit980_6AE180);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", lit981_6AE190);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", pgAnmTbl0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", lit982_6AE1A0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", lit983_6AE1B0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", lit984_6AE1C0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", lit985_6AE1D0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", pgAnmTbl2);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", lit986_6AE1E0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", lit987_6AE1F0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", lit988_6AE200);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", lit989_6AE210);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", pgAnmTbl3);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", lit990_6AE220);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", lit991_6AE230);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", lit992_6AE240);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", lit993_6AE250);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", pgAnmTbl4);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", lit994_6AE260);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", lit995_6AE270);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", lit996_6AE280);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", lit997_6AE290);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", pgAnmTbl5);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", lit998_6AE2A0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", lit999_6AE2B0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", lit1000_6AE2C0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", lit1001_6AE2D0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", pgAnmTbl6);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", lit1002_6AE2E0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", lit1003_6AE2F0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", lit1004_6AE300);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", lit1005_6AE310);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", pgAnmTbl7);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", lit1006_6AE320);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", lit1007_6AE330);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", lit1008_6AE340);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", lit1009_6AE350);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", pgAnmTbl8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", lit1010_6AE360);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", lit1011_6AE370);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", lit1012_6AE380);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", lit1013_6AE390);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", pgAnmTbl9);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", pgAnmPtr);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", pgAnmPtrAdult);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", lit1016_6AE3A0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", lit1017_6AE3B0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", lit1018_6AE3C0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", lit1019_6AE3D0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", lit1020_6AE3E0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", lit1021_6AE3F0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", lit1022_6AE400);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", lit1023_6AE410);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", lit1024_6AE420);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", ccsTblPG);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", lit1025_6AE430);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", lit1026_6AE440);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", lit1027_6AE450);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", markerTbl1_5EE370);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", lit1028_6AE460);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", lit1029_6AE470);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", lit1030_6AE480);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", markerTbl2_5EE380);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", lit1031_6AE490);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", lit1032_6AE4A0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", lit1033_6AE4B0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", markerTbl3_5EE390);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", lit1034_6AE4C0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", lit1035_6AE4D0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", lit1036_6AE4E0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", markerTbl4_5EE3A0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", lit1037_6AE4F0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", lit1038_6AE500);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", lit1039_6AE510);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", markerTblAdult);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", markPosTbl_5EE3C0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", adultGusoParam);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", pgSizeParam);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", foodTbl);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", needFoodTbl1);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", needFoodTbl2);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", camPosDef);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", camViewDef);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", inuPos);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", playerPos);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", lit1041_6AE520);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", lit1042_6AE550);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", lit1043_6AE580);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", lit1044_6AE5A0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", lit1045_6AE5C0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", lit1046_6AE5E0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", lit1047_6AE610);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", lit1048_6AE640);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", lit1049_6AE660);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", lit1050_6AE680);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", lit1051_6AE6A0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", lit1052_6AE6C0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", lit1053_6AE6E0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", lit1054_6AE700);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", lit1055_6AE730);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", lit1056_6AE750);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", pgChatTbl);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", lit1057_6AE770);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", lit1058_6AE780);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", lit1059_6AE790);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", chibiFileList);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", lit1899_5EE6B0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", lit2143_5EE6E0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", lit2321_5EE6F0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", lit2323_5EE700);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", lit2325_5EE710);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", lit2327_5EE720);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", lit2329_5EE730);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", lit2331_5EE740);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", lit2333_5EE750);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", lit2335_5EE760);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", lit2337_5EE770);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", lit2358_5EE780);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", lit2360_5EE790);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", lit2362_5EE7A0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", lit2364_5EE7B0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", lit2366_5EE7C0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", lit2368_5EE7D0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", lit2370_5EE7E0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", lit2372_5EE7F0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", lit2374_5EE800);

INCLUDE_ASM("asm/gcmn/nonmatchings/source/pgbreed", ccAddRequestFileListInu__Fv);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", lit1078_6AE800);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", lit1079_6AE810);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/pgbreed", ccRegisterInu__Fv);
ccChar* ccEntryChibiGuso(ccEntry* ent)
{
    ccPGuso* inu;

    inu = new ccPGuso(ent);
    return inu;
}
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/pgbreed", lit1327_6AE820);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/pgbreed", __ct__7ccPGusoFP7ccEntry);
static void ccDestPGuso(ccEntryObj* obj)
{
    ccPGuso* pg;

    pg = (ccPGuso*)obj;
    delete pg->anmB;
    delete pg->clumpB;
    if (pg->delFlag) {
        delete pg->anmC;
        delete pg->clumpC;
    }
}
INCLUDE_ASM("asm/gcmn/nonmatchings/source/pgbreed", main__7ccPGusoFv);
void ccPGuso::adultMain()
{
    sceVu0CopyVector(bodyHit.pos, pos);
    if (bodyHit.CollisionDetection()) {
        sceVu0AddVector(pos, pos, bodyHit.offset);
        sceVu0AddVector(posP, posP, bodyHit.offset);
        sceVu0CopyVector(bodyHit.pos, pos);
        bodyHitFlag = 1;
        bodyHitCnt++;
    }
    else {
        bodyHitFlag = 0;
        bodyHitCnt = 0;
    }
    anm->NoteProcess();
    anm->AnimateForward();
    anm->SetMatrix_PosRotZYX(pos, dirc);
    Draw();
    worldman->SetActiveLayer(0);
}
INCLUDE_ASM("asm/gcmn/nonmatchings/source/pgbreed", move__7ccPGusoFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/pgbreed", paramCalc__7ccPGusoFv);
void ccPGuso::evoAct()
{
    switch (evolevel) {
    case 1:
        evoActChibi2();
        break;
    case 2:
        evoActPon1();
        break;
    case 3:
        evoActPon2();
        break;
    }
}
INCLUDE_ASM("asm/gcmn/nonmatchings/source/pgbreed", evoActChibi2__7ccPGusoFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/pgbreed", evoActPon1__7ccPGusoFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/pgbreed", evoActPon2__7ccPGusoFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/pgbreed", evoActAdult__7ccPGusoFv);
// Flees toward nextPos, bouncing on a half sine wave.
void ccPGuso::runAway()
{
    float ds;
    float deg;
    float deg3;
    unsigned short deg0;
    unsigned short deg1;

    ds = ccGetDist3D(pos, nextPos);
    deg = ccGetDirc(pos, nextPos);
    deg0 = RAD2DEG(dirc[2]);
    deg1 = RAD2DEG(deg);
    deg0 += (unsigned short)ccGetDircChg(deg0, deg1, 0x100);
    dirc[2] = DEG2RAD(deg0);
    pos[0] += 12.0f * sinf(deg);
    pos[1] -= 12.0f * cosf(deg);
    pos[2] += 20.0f * sinf(DEG2RAD(spdeg));
    spdeg += 0x40;
    if (spdeg > 0x8000) {
        spdeg = 0x8000;
    }
    hitAttribute = checkHitResultAttlibute();
}
void ccPGuso::pgDead()
{
    float p[4];
    float s[4];
    float m[4][4];

    sceVu0UnitMatrix(m);
    sceVu0RotMatrixZ(m, m, dirc[2]);
    sceVu0CopyVector(p, pos);
    p[2] += 40.0f;
    p[3] = 1.0f;
    __asm__ volatile("sqc2 $vf0, 0x0(%0)" : : "r"(s));
    s[1] = 0.1f * (0.075f * (-1.0f * speed) * (10 - rand() % 5));
    sceVu0ApplyMatrix(s, m, s);
    effSmoke(p, s, 10.0f, 30, 1, 0x200, 0x20);
}
INCLUDE_ASM("asm/gcmn/nonmatchings/source/pgbreed", adultSetup__7ccPGusoFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/pgbreed", changeAnmPG__7ccPGusoFii);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/pgbreed", setDog__Fi);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/pgbreed", ccSetChibiGuso__Fv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/pgbreed", dogAction__FP6ccChar_50F390);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/pgbreed", dogAction2__FP6ccChar);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/pgbreed", dogActionAdult__FP6ccChar);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/pgbreed", inuCheckNote__FP9ccAnmNote_50FEC0);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/pgbreed", burpEff__7ccPGusoFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/pgbreed", evoEff__7ccPGusoFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/pgbreed", effect__7ccPGusoFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/pgbreed", moveCam__7ccPGusoFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/pgbreed", ccPgAdultCheck__Fii);
void ccPGuso::testDisp()
{
}
