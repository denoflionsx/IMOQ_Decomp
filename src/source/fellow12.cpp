#line 2 "D:\\usr\\RpgUS\\prog\\source\\fellow12.cpp"
#include "source/fellow.h"
#include "system/thread.h"
#include "system/thread_cleanup.h"

class ccFellow12 : public ccFellow {
public:
    ccFellow12(int listNum);
}; /* size 0x250 */

static ccFellow12* fw;

static char* fellowAnimTbl[22] = {
    "ANM_cbu5nut0", "ANM_cbu5nut1", "ANM_cbu5nut2", "ANM_cbu5nut3", "ANM_cbu5nut4", "ANM_cbu5run0", "ANM_cbu5wal0", "ANM_cbu5dmg0",
    "ANM_cbu5dmg1", "ANM_cbu5dwn0", "ANM_cbu5dwn0", "ANM_cbu5nut2", "ANM_cbu5nut2", "ANM_cbu5nut2", "ANM_cbu5nut2", "ANM_cbu5atc0",
    "ANM_cbu5atc1", "ANM_cbu5mag0", "ANM_cbu5mag1", "ANM_cbu5ski2", "ANM_cbu5ski3", "ANM_cbu5ski4",
};

void ccThFellow12Delete(void*);

void ccThFellow12(void* data)
{
    ccTscb* tsm;
    int cmd;

    tsm = (ccTscb*)data;
    cmd = tsm->param[0];
    tsm->name = "SPC_12";
    SetDeleteFunc(tsm, ccThFellow12Delete, 0);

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

ccSpcChar* ccFellow12Start(int listNum, int cmd)
{
    ccTscb* fTscb;

    fw = new ccFellow12(listNum);
    fTscb = ccStartThread(ccThFellow12, 50, 0x1000);
    fTscb->param[0] = cmd;

    return fw;
}

void ccThFellow12Delete(void*)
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

ccFellow12::ccFellow12(int listNum)
{
    SetBaseParam(ccGetCharParam(12));

    SpcListNum = listNum;

    Initialize((char**)fellowAnimTbl);
}
