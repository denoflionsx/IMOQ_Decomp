#line 2 "D:\\usr\\RpgUS\\prog\\source\\fellow16.cpp"
#include "source/fellow.h"
#include "system/thread.h"
#include "system/thread_cleanup.h"

class ccFellow16 : public ccFellow {
public:
    ccFellow16(int listNum);
}; /* size 0x250 */

static ccFellow16* fw;

static char* fellowAnimTbl[22] = {
    "ANM_cwm4nut0", "ANM_cwm4nut1", "ANM_cwm4nut2", "ANM_cwm4nut3", "ANM_cwm4nut4", "ANM_cwm4run0", "ANM_cwm4wal0", "ANM_cwm4dmg0",
    "ANM_cwm4dmg1", "ANM_cwm4dwn0", "ANM_cwm4dwn0", "ANM_cwm4nut2", "ANM_cwm4nut2", "ANM_cwm4nut2", "ANM_cwm4nut2", "ANM_cwm4atc0",
    "ANM_cwm4atc1", "ANM_cwm4mag0", "ANM_cwm4mag1", "ANM_cwm4mag2", "ANM_cwm4mag3", "ANM_cwm4mag3",
};

void ccThFellow16Delete(void*);

void ccThFellow16(void* data)
{
    ccTscb* tsm;
    int cmd;

    tsm = (ccTscb*)data;
    cmd = tsm->param[0];
    tsm->name = "SPC_16";
    SetDeleteFunc(tsm, ccThFellow16Delete, 0);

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

ccSpcChar* ccFellow16Start(int listNum, int cmd)
{
    ccTscb* fTscb;

    fw = new ccFellow16(listNum);
    fTscb = ccStartThread(ccThFellow16, 50, 0x1000);
    fTscb->param[0] = cmd;

    return fw;
}

void ccThFellow16Delete(void*)
{
#ifdef VERSION_JP
    ccFellow16* const fellow = fw;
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

ccFellow16::ccFellow16(int listNum)
{
    SetBaseParam(ccGetCharParam(16));

    SpcListNum = listNum;

    Initialize((char**)fellowAnimTbl);
}
