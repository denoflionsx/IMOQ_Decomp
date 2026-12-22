#line 2 "D:\\usr\\RpgUS\\prog\\source\\fellow08.cpp"
#include "source/fellow.h"
#include "system/thread.h"
#include "system/thread_cleanup.h"

class ccFellow08 : public ccFellow {
public:
    ccFellow08(int listNum);
}; /* size 0x250 */

static ccFellow08* fw;

static char* fellowAnimTbl[22] = {
    "ANM_cha1nut0", "ANM_cha1nut1", "ANM_cha1nut2", "ANM_cha1nut3", "ANM_cha1nut4", "ANM_cha1run0", "ANM_cha1wal0", "ANM_cha1dmg0",
    "ANM_cha1dmg1", "ANM_cha1dwn0", "ANM_cha1dwn0", "ANM_cha1nut2", "ANM_cha1nut2", "ANM_cha1nut2", "ANM_cha1nut2", "ANM_cha1atc0",
    "ANM_cha1atc1", "ANM_cha1mag0", "ANM_cha1mag1", "ANM_cha1ski2", "ANM_cha1ski3", "ANM_cha1ski4",
};

void ccThFellow08Delete(void*);

void ccThFellow08(void* data)
{
    ccTscb* tsm;
    int cmd;

    tsm = (ccTscb*)data;
    cmd = tsm->param[0];
    tsm->name = "SPC_08";
    SetDeleteFunc(tsm, ccThFellow08Delete, 0);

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

ccSpcChar* ccFellow08Start(int listNum, int cmd)
{
    ccTscb* fTscb;

    fw = new ccFellow08(listNum);
    fTscb = ccStartThread(ccThFellow08, 50, 0x1000);
    fTscb->param[0] = cmd;

    return fw;
}

void ccThFellow08Delete(void*)
{
#ifdef VERSION_JP
    ccFellow08* const fellow = fw;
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

ccFellow08::ccFellow08(int listNum)
{
    SetBaseParam(ccGetCharParam(8));

    SpcListNum = listNum;

    Initialize((char**)fellowAnimTbl);
}
