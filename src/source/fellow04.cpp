#line 2 "D:\\usr\\RpgUS\\prog\\source\\fellow04.cpp"
#include "source/fellow.h"
#include "system/thread.h"
#include "system/thread_cleanup.h"

class ccFellow04 : public ccFellow {
public:
    ccFellow04(int listNum);
}; /* size 0x250 */

static ccFellow04* fw;

static char* fellowAnimTbl[22] = {
    "ANM_chb2nut0", "ANM_chb2nut1", "ANM_chb2nut2", "ANM_chb2nut3", "ANM_chb2nut4", "ANM_chb2run0", "ANM_chb2wal0", "ANM_chb2dmg0",
    "ANM_chb2dmg1", "ANM_chb2dwn0", "ANM_chb2dwn0", "ANM_chb2nut2", "ANM_chb2nut2", "ANM_chb2nut2", "ANM_chb2nut2", "ANM_chb2atc0",
    "ANM_chb2atc1", "ANM_chb2mag0", "ANM_chb2mag1", "ANM_chb2ski2", "ANM_chb2ski3", "ANM_chb2ski4",
};

void ccThFellow04Delete(void*);

void ccThFellow04(void* data)
{
    ccTscb* tsm;
    int cmd;

    tsm = (ccTscb*)data;
    cmd = tsm->param[0];
    tsm->name = "SPC_04";
    SetDeleteFunc(tsm, ccThFellow04Delete, 0);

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

ccSpcChar* ccFellow04Start(int listNum, int cmd)
{
    ccTscb* fTscb;

    fw = new ccFellow04(listNum);
    fTscb = ccStartThread(ccThFellow04, 50, 0x1000);
    fTscb->param[0] = cmd;

    return fw;
}

void ccThFellow04Delete(void*)
{
#ifdef VERSION_JP
    ccFellow04* const fellow = fw;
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

ccFellow04::ccFellow04(int listNum)
{
    SetBaseParam(ccGetCharParam(4));

    SpcListNum = listNum;

    Initialize((char**)fellowAnimTbl);
}
