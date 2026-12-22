#line 2 "D:\\usr\\RpgUS\\prog\\source\\fellow13.cpp"
#include "source/fellow.h"
#include "system/thread.h"
#include "system/thread_cleanup.h"

class ccFellow13 : public ccFellow {
public:
    ccFellow13(int listNum);
}; /* size 0x250 */

static ccFellow13* fw;

static char* fellowAnimTbl[22] = {
    "ANM_cla2nut0", "ANM_cla2nut1", "ANM_cla2nut2", "ANM_cla2nut3", "ANM_cla2nut4", "ANM_cla2run0", "ANM_cla2wal0", "ANM_cla2dmg0",
    "ANM_cla2dmg1", "ANM_cla2dwn0", "ANM_cla2dwn0", "ANM_cla2nut2", "ANM_cla2nut2", "ANM_cla2nut2", "ANM_cla2nut2", "ANM_cla2atc0",
    "ANM_cla2atc1", "ANM_cla2mag0", "ANM_cla2mag1", "ANM_cla2ski2", "ANM_cla2ski3", "ANM_cla2ski4",
};

void ccThFellow13Delete(void*);

void ccThFellow13(void* data)
{
    ccTscb* tsm;
    int cmd;

    tsm = (ccTscb*)data;
    cmd = tsm->param[0];
    tsm->name = "SPC_13";
    SetDeleteFunc(tsm, ccThFellow13Delete, 0);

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

ccSpcChar* ccFellow13Start(int listNum, int cmd)
{
    ccTscb* fTscb;

    fw = new ccFellow13(listNum);
    fTscb = ccStartThread(ccThFellow13, 50, 0x1000);
    fTscb->param[0] = cmd;

    return fw;
}

void ccThFellow13Delete(void*)
{
#ifdef VERSION_JP
    ccFellow13* const fellow = fw;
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

ccFellow13::ccFellow13(int listNum)
{
    SetBaseParam(ccGetCharParam(13));

    SpcListNum = listNum;

    Initialize((char**)fellowAnimTbl);
}
