// D:\usr\RpgUS\prog\source\gimmick.cpp
// Map gimmicks: entry objects that react when a character affects them.

#include "source/gimmick.h"

ccGimmick::ccGimmick()
{
    gimId = actNum = actCnt = anmFlag = 0;
    skillID = skillStatus = 0;
    affectFunc = ccGimmickAffect;
}

// affectFunc of every gimmick: mark it as affected.
void ccGimmickAffect(ccChar* p)
{
    ccGimmick* lgm;

    lgm = (ccGimmick*)p;
    lgm->affectFlag = 1;
}
