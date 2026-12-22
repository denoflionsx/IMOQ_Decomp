#line 2 "D:\\usr\\RpgUS\\prog\\source\\fellow02.cpp"
#include "source/fellow.h"
#include "system/thread.h"
#include "system/thread_cleanup.h"

class ccFellow02 : public ccFellow {
public:
    ccFellow02(int listNum);
}; /* size 0x250 */

static ccFellow02* fw;

static char* fellowAnimTbl[22] = {
    "ANM_cbu4nut0", "ANM_cbu4nut1", "ANM_cbu4nut2", "ANM_cbu4nut3", "ANM_cbu4nut4", "ANM_cbu4run0", "ANM_cbu4wal0", "ANM_cbu4dmg0",
    "ANM_cbu4dmg1", "ANM_cbu4dwn0", "ANM_cbu4dwn0", "ANM_cbu4nut2", "ANM_cbu4nut2", "ANM_cbu4nut2", "ANM_cbu4nut2", "ANM_cbu4atc0",
    "ANM_cbu4atc1", "ANM_cbu4mag0", "ANM_cbu4mag1", "ANM_cbu4ski2", "ANM_cbu4ski3", "ANM_cbu4ski4",
};

void ccThFellow02Delete(void*);

void ccThFellow02(void* data)
{
    ccTscb* tsm;
    int cmd;

    tsm = (ccTscb*)data;
    cmd = tsm->param[0];
    tsm->name = "SPC_02";
    SetDeleteFunc(tsm, ccThFellow02Delete, 0);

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

ccSpcChar* ccFellow02Start(int listNum, int cmd)
{
    ccTscb* fTscb;

    fw = new ccFellow02(listNum);
    fTscb = ccStartThread(ccThFellow02, 50, 0x1000);
    fTscb->param[0] = cmd;

    return fw;
}

void ccThFellow02Delete(void*)
{
#ifdef VERSION_JP
    ccFellow02* const fellow = fw;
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

ccFellow02::ccFellow02(int listNum)
{
    SetBaseParam(ccGetCharParam(2));

    SpcListNum = listNum;

    Initialize((char**)fellowAnimTbl);
}
