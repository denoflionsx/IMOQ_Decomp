#line 2 "D:\\usr\\RpgUS\\prog\\source\\fellow05.cpp"
#include "source/fellow.h"
#include "system/thread.h"
#include "system/thread_cleanup.h"

class ccFellow05 : public ccFellow {
public:
    ccFellow05(int listNum);
}; /* size 0x250 */

static ccFellow05* fw;

static char* fellowAnimTbl[22] = {
    "ANM_cla1nut0", "ANM_cla1nut1", "ANM_cla1nut2", "ANM_cla1nut3", "ANM_cla1nut4", "ANM_cla1run0", "ANM_cla1wal0", "ANM_cla1dmg0",
    "ANM_cla1dmg1", "ANM_cla1dwn0", "ANM_cla1dwn0", "ANM_cla1nut2", "ANM_cla1nut2", "ANM_cla1nut2", "ANM_cla1nut2", "ANM_cla1atc0",
    "ANM_cla1atc1", "ANM_cla1mag0", "ANM_cla1mag1", "ANM_cla1ski2", "ANM_cla1ski3", "ANM_cla1ski4",
};

void ccThFellow05Delete(void*);

void ccThFellow05(void* data)
{
    ccTscb* tsm;
    int cmd;

    tsm = (ccTscb*)data;
    cmd = tsm->param[0];
    tsm->name = "SPC_05";
    SetDeleteFunc(tsm, ccThFellow05Delete, 0);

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

ccSpcChar* ccFellow05Start(int listNum, int cmd)
{
    ccTscb* fTscb;

    fw = new ccFellow05(listNum);
    fTscb = ccStartThread(ccThFellow05, 50, 0x1000);
    fTscb->param[0] = cmd;

    return fw;
}

void ccThFellow05Delete(void*)
{
    int num;
#ifdef VERSION_JP
    int del;
#endif
    int pf;
    int rf;

    num = fw->SpcListNum;
#ifdef VERSION_JP
    del = fw->exitFlag; // FAKEMATCH: forces byte 0xE1 load before partyFlag
#endif
    pf = fw->partyFlag;
    rf = fw->recallFlag;

    delete fw;
    fw = 0;

#ifdef VERSION_JP
    if ((del = pf) != 1 && !rf) {
        ccSpcManager.DelSpc(num);
    }
#else
    if (pf != 1 && !rf) {
        ccSpcManager.DelSpc(num);
    }
#endif
}

ccFellow05::ccFellow05(int listNum)
{
    SetBaseParam(ccGetCharParam(5));

    SpcListNum = listNum;

    Initialize((char**)fellowAnimTbl);
}
