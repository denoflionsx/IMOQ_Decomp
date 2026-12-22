#line 2 "D:\\usr\\RpgUS\\prog\\source\\fellow09.cpp"
#include "source/fellow.h"
#include "system/thread.h"
#include "system/thread_cleanup.h"

class ccFellow09 : public ccFellow {
public:
    ccFellow09(int listNum);
}; /* size 0x250 */

static ccFellow09* fw;

static char* fellowAnimTbl[22] = {
    "ANM_cwm3nut0", "ANM_cwm3nut1", "ANM_cwm3nut2", "ANM_cwm3nut3", "ANM_cwm3nut4", "ANM_cwm3run0", "ANM_cwm3wal0", "ANM_cwm3dmg0",
    "ANM_cwm3dmg1", "ANM_cwm3dwn0", "ANM_cwm3dwn0", "ANM_cwm3nut2", "ANM_cwm3nut2", "ANM_cwm3nut2", "ANM_cwm3nut2", "ANM_cwm3atc0",
    "ANM_cwm3atc1", "ANM_cwm3mag0", "ANM_cwm3mag1", "ANM_cwm3mag2", "ANM_cwm3mag3", "ANM_cwm3mag3",
};

void ccThFellow09Delete(void*);

void ccThFellow09(void* data)
{
    ccTscb* tsm;
    int cmd;

    tsm = (ccTscb*)data;
    cmd = tsm->param[0];
    tsm->name = "SPC_09";
    SetDeleteFunc(tsm, ccThFellow09Delete, 0);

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

ccSpcChar* ccFellow09Start(int listNum, int cmd)
{
    ccTscb* fTscb;

    fw = new ccFellow09(listNum);
    fTscb = ccStartThread(ccThFellow09, 50, 0x1000);
    fTscb->param[0] = cmd;

    return fw;
}

void ccThFellow09Delete(void*)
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

ccFellow09::ccFellow09(int listNum)
{
    SetBaseParam(ccGetCharParam(9));

    SpcListNum = listNum;

    Initialize((char**)fellowAnimTbl);
}
