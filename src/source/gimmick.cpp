#line 2 "D:\\usr\\RpgUS\\prog\\source\\gimmick.cpp"
#include "source/gimmick.h"

#line 23
ccGimmick::ccGimmick()
{


    gimId = actNum = actCnt = anmFlag = 0;





    skillID = skillStatus = 0;




    affectFunc = ccGimmickAffect;
}

ccGimmick::~ccGimmick()
{
}

#line 55
void ccGimmickAffect(ccChar* p)
{
    ccGimmick* lgm;

    lgm = (ccGimmick*)p;
    lgm->affectFlag = 1;
}
