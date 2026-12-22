#line 2 "D:\\usr\\RpgUS\\prog\\source\\fellow15.cpp"
#include "source/fellow.h"
#include "system/thread.h"
#include "system/thread_cleanup.h"

class ccFellow15 : public ccFellow {
public:
    ccFellow15(int listNum);
}; /* size 0x250 */

static ccFellow15* fw;

static char* fellowAnimTbl[22] = {
    "ANM_chb1nut0", "ANM_chb1nut1", "ANM_chb1nut2", "ANM_chb1nut3", "ANM_chb1nut4", "ANM_chb1run0", "ANM_chb1wal0", "ANM_chb1dmg0",
    "ANM_chb1dmg1", "ANM_chb1dwn0", "ANM_chb1dwn0", "ANM_chb1nut2", "ANM_chb1nut2", "ANM_chb1nut2", "ANM_chb1nut2", "ANM_chb1atc0",
    "ANM_chb1atc1", "ANM_chb1mag0", "ANM_chb1mag1", "ANM_chb1ski2", "ANM_chb1ski3", "ANM_chb1ski4",
};

void ccThFellow15Delete(void*);

void ccThFellow15(void* data)
{
    ccTscb* tsm;
    int cmd;

    tsm = (ccTscb*)data;
    cmd = tsm->param[0];
    tsm->name = "SPC_15";
    SetDeleteFunc(tsm, ccThFellow15Delete, 0);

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

ccSpcChar* ccFellow15Start(int listNum, int cmd)
{
    ccTscb* fTscb;

    fw = new ccFellow15(listNum);
    fTscb = ccStartThread(ccThFellow15, 50, 0x1000);
    fTscb->param[0] = cmd;

    return fw;
}

void ccThFellow15Delete(void*)
{
#ifdef VERSION_JP
    ccFellow15* const fellow = fw;
    int num = fellow->SpcListNum;
    int del;
    int pf = fellow->partyFlag;

    delete fellow;
    fw = 0;

    if ((del = pf) != 1) {
        ccSpcManager.DelSpc(num);
    }
#elif defined(VERSION_US)
    int num;
    int del;
    int pf;
    int recall;

    num = fw->SpcListNum;
    del = fw->exitFlag; // FAKEMATCH: forces byte 0xE1 load before partyFlag
    pf = fw->partyFlag;
    recall = fw->recallFlag;

    delete fw;
    fw = 0;

    if ((del = pf) != 1 && !recall) {
        ccSpcManager.DelSpc(num);
    }
#else
    int num;
    int pf;
    int rf;

    num = fw->SpcListNum;
    pf = fw->partyFlag;
    rf = fw->recallFlag;

    delete fw;
    fw = 0;

    if (pf != 1 && !rf) {
        ccSpcManager.DelSpc(num);
    }
#endif
}

ccFellow15::ccFellow15(int listNum)
{
    SetBaseParam(ccGetCharParam(15));

    SpcListNum = listNum;

    Initialize((char**)fellowAnimTbl);

    consecutiveCnt = 100;
}
