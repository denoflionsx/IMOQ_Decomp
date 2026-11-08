#include "include_asm.h"
#include "string.h"
#include "source/common.h"
#include "source/uprollstr.h"

class ccRecoveryReq {
public:
    /* 0x00 */ ccChar* cmnd;
    /* 0x04 */ int recovery;
    /* 0x08 */ int cnt;
}; /* size 0xc */

class ccFlyFont {
public:
    /* 0x00 */ int color;
    /* 0x04 */ int cnt;
    /* 0x08 */ int num;
    /* 0x10 */ sceVu0FVECTOR pos;
    /* 0x20 */ char str[16];
    /* 0x30 */ int xofs;
    /* 0x34 */ float sx;
    /* 0x38 */ float sy;
}; /* size 0x40 */

extern ccRecoveryReq recoveryReq[16];
extern ccFlyFont flyFontCtrl[16];

int Int2StrFF(char* str, int num, int clm);

INCLUDE_ASM("asm/gcmn/nonmatchings/source/gamectrl", ccThGameCtrl__FP6ccTscb);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/gamectrl", ccSortCmnd__FP6ccChar);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/gamectrl", ccSelectTarget__Fi);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/gamectrl", ccCheckTargetRange__FP6ccChar);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/gamectrl", ccEntryCmnd__FP6ccChar);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/gamectrl", ccDeleteCmnd__FP6ccChar);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/gamectrl", ccChangeCmndTarget__FP6ccChar);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/gamectrl", ccCheckTarget__FP6ccChar);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/gamectrl", ccCheckTargetTypeId__Fii);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/gamectrl", ccSearchNearPerson__FP6ccChariif);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/gamectrl", ccCheckInAreaCmnd__FP6ccChariif);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/gamectrl", ccCalcTagPosChar__FP6ccCharRA4_iPfi);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/gamectrl", ccCalcTagPos__FRA4_fRA4_iPf);
void ccInitRecoveryReq()
{
    ccRecoveryReq* rr;
    int i;

    for (rr = recoveryReq, i = 0; i < 16; i++, rr++) {
        rr->cmnd = 0;
    }
}

INCLUDE_ASM("asm/gcmn/nonmatchings/source/gamectrl", ccEntryRecoveryReq__FP6ccChari);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/gamectrl", ccCtrlRecoveryReq__Fv);
void ccInitFlyFont()
{
    ccFlyFont* ff;
    int i;

    for (ff = flyFontCtrl, i = 0; i < 16; i++, ff++) {
        ff->cnt = 0;
    }
}

INCLUDE_ASM("asm/gcmn/nonmatchings/source/gamectrl", ccEntryFlyFontNum__FiiPfffi);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/gamectrl", ccCtrlFlyFont__Fi);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/gamectrl", Int2StrFF__FPcii);
// Glyph indices in the fly-font sheet; the strings have no terminator.
// Retail tables have eight-byte alignment.
#pragma align(8)
static const char ffstrLEVELDOWN[10] = { '1', '.', '2', '.', '1', ' ', '3', '4', '5', '6' };
static const char ffstrMISS[4] = { '+', ',', '-', '-' };
static const char ffstrEXP[3] = { '.', '/', '0' };
#pragma align

ccDamUprStr* ccEntryFlyFontNewExp(int col, int exp, float*, ccChar* ch)
{
    int i;
    char str[16];

    i = Int2StrFF(str, exp, 5);
    strcat(&str[i], ffstrEXP);
    return ccDamUprStr::AddStr(str, col, 3, ch, 1.0f, 1.0f);
}

ccDamUprStr* ccEntryFlyFontNewLevelDown(int col, float*, ccChar* ch)
{
    return ccDamUprStr::AddStr(ffstrLEVELDOWN, col, 3, ch, 1.0f, 1.0f);
}

ccDamUprStr* ccEntryFlyFontNewMiss(float*, ccChar* ch)
{
    return ccDamUprStr::AddStr(ffstrMISS, 0, 3, ch, 1.0f, 1.0f);
}

INCLUDE_ASM("asm/gcmn/nonmatchings/source/gamectrl", ccEntryFlyFontNew__FiiPfP6ccCharff);
