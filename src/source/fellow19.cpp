#line 2 "D:\\usr\\RpgUS\\prog\\source\\fellow19.cpp"
#include "source/fellow.h"
#include "system/thread.h"
#include "system/thread_cleanup.h"

class ccFellow19 : public ccFellow {
public:
    ccFellow19(int listNum);
}; /* size 0x250 */

static ccFellow19* fw;

static char* fellowAnimTbl[22] = {
    "ANM_cha3nut0", "ANM_cha3nut1", "ANM_cha3nut2", "ANM_cha3nut3", "ANM_cha3nut4", "ANM_cha3run0", "ANM_cha3wal0", "ANM_cha3dmg0",
    "ANM_cha3dmg1", "ANM_cha3dwn0", "ANM_cha3dwn0", "ANM_cha3nut2", "ANM_cha3nut2", "ANM_cha3nut2", "ANM_cha3nut2", "ANM_cha3atc0",
    "ANM_cha3atc1", "ANM_cha3mag0", "ANM_cha3mag1", "ANM_cha3ski2", "ANM_cha3ski3", "ANM_cha3ski4",
};

void ccThFellow19Delete(void*);

void ccThFellow19(void* data)
{
    ccTscb* tsm;
    int cmd;

    tsm = (ccTscb*)data;
    cmd = tsm->param[0];
    tsm->name = "SPC_19";
    SetDeleteFunc(tsm, ccThFellow19Delete, 0);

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

ccSpcChar* ccFellow19Start(int listNum, int cmd)
{
    ccTscb* fTscb;

    fw = new ccFellow19(listNum);
    fTscb = ccStartThread(ccThFellow19, 50, 0x1000);
    fTscb->param[0] = cmd;

    return fw;
}

void ccThFellow19Delete(void*)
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

ccFellow19::ccFellow19(int listNum)
{
    SetBaseParam(ccGetCharParam(19));

    SpcListNum = listNum;

    Initialize((char**)fellowAnimTbl);
}
