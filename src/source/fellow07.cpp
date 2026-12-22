#line 2 "D:\\usr\\RpgUS\\prog\\source\\fellow07.cpp"
#include "source/fellow.h"
#include "system/thread.h"
#include "system/thread_cleanup.h"

class ccFellow07 : public ccFellow {
public:
    ccFellow07(int listNum);
}; /* size 0x250 */

static ccFellow07* fw;

static char* fellowAnimTbl[22] = {
    "ANM_ctu3nut0", "ANM_ctu3nut1", "ANM_ctu3nut2", "ANM_ctu3nut3", "ANM_ctu3nut4", "ANM_ctu3run0", "ANM_ctu3wal0", "ANM_ctu3dmg0",
    "ANM_ctu3dmg1", "ANM_ctu3dwn0", "ANM_ctu3dwn0", "ANM_ctu3nut2", "ANM_ctu3nut2", "ANM_ctu3nut2", "ANM_ctu3nut2", "ANM_ctu3atc0",
    "ANM_ctu3atc1", "ANM_ctu3mag0", "ANM_ctu3mag1", "ANM_ctu3ski2", "ANM_ctu3ski3", "ANM_ctu3ski4",
};

void ccThFellow07Delete(void*);

void ccThFellow07(void* data)
{
    ccTscb* tsm;
    int cmd;

    tsm = (ccTscb*)data;
    cmd = tsm->param[0];
    tsm->name = "SPC_07";
    SetDeleteFunc(tsm, ccThFellow07Delete, 0);

    fw->tptr = tsm;
    for (;;) {
        tsm->Breath(1);

        if (fw->exitFlag) {
            break;
        }
        fw->Main();
    }

    expulsionSpc(fw->SpcListNum);

    ccDeleteThread(tsm);
}

ccSpcChar* ccFellow07Start(int listNum, int cmd)
{
    ccTscb* fTscb;

    fw = new ccFellow07(listNum);
    fTscb = ccStartThread(ccThFellow07, 50, 0x1000);
    fTscb->param[0] = cmd;

    return fw;
}

void ccThFellow07Delete(void*)
{
#ifdef VERSION_JP
    ccFellow07* const fellow = fw;
    int num = fellow->SpcListNum;
    int del;
    int pf = fellow->partyFlag;

    delete fellow;
#elif defined(VERSION_US)
    int num;
    int del;
    int pf;
    num = fw->SpcListNum;

    pf = fw->partyFlag;

    delete fw;
#else
    int num;
    int pf;
    int rf;

    num = fw->SpcListNum;
    pf = fw->partyFlag;
    rf = fw->recallFlag;

    delete fw;
#endif
    fw = 0;

#if defined(VERSION_KR) || defined(VERSION_PAL)
    if (pf != 1 && !rf) {
        ccSpcManager.DelSpc(num);
    }
#else
    if ((del = pf) != 1) {
        ccSpcManager.DelSpc(num);
    }
#endif
}

ccFellow07::ccFellow07(int listNum)
{
    SetBaseParam(ccGetCharParam(7));

    SpcListNum = listNum;

    Initialize((char**)fellowAnimTbl);
}
