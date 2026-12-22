#line 2 "D:\\usr\\RpgUS\\prog\\source\\fellow01.cpp"
#include "source/fellow.h"
#include "system/thread.h"
#include "system/thread_cleanup.h"

class ccFellow01 : public ccFellow {
public:
    ccFellow01(int listNum);
}; /* size 0x250 */

static ccFellow01* fw;

static char* fellowAnimTbl[22] = {
    "ANM_cbu3nut0", "ANM_cbu3nut1", "ANM_cbu3nut2", "ANM_cbu3nut3", "ANM_cbu3nut4", "ANM_cbu3run0", "ANM_cbu3wal0", "ANM_cbu3dmg0",
    "ANM_cbu3dmg1", "ANM_cbu3dwn0", "ANM_cbu3dwn0", "ANM_cbu3nut2", "ANM_cbu3nut2", "ANM_cbu3nut2", "ANM_cbu3nut2", "ANM_cbu3atc0",
    "ANM_cbu3atc1", "ANM_cbu3mag0", "ANM_cbu3mag1", "ANM_cbu3ski2", "ANM_cbu3ski3", "ANM_cbu3ski4",
};

void ccThFellow01Delete(void*);

void ccThFellow01(void* data)
{
    ccTscb* tsm;
    int cmd;

    tsm = (ccTscb*)data;
    cmd = tsm->param[0];
    tsm->name = "SPC_01";
    SetDeleteFunc(tsm, ccThFellow01Delete, 0);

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

ccSpcChar* ccFellow01Start(int listNum, int cmd)
{
    ccTscb* fTscb;

    fw = new ccFellow01(listNum);
    fTscb = ccStartThread(ccThFellow01, 50, 0x1000);
    fTscb->param[0] = cmd;

    return fw;
}

void ccThFellow01Delete(void*)
{
#ifdef VERSION_JP
    ccFellow01* const fellow = fw;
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

ccFellow01::ccFellow01(int listNum)
{
    SetBaseParam(ccGetCharParam(1));

    SpcListNum = listNum;

    Initialize((char**)fellowAnimTbl);
}
