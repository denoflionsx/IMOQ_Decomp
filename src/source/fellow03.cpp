#line 2 "D:\\usr\\RpgUS\\prog\\source\\fellow03.cpp"
#include "source/fellow.h"
#include "system/thread.h"
#include "system/thread_cleanup.h"

class ccFellow03 : public ccFellow {
public:
    ccFellow03(int listNum);
}; /* size 0x250 */

static ccFellow03* fw;

static char* fellowAnimTbl[22] = {
    "ANM_cbu2nut0", "ANM_cbu2nut1", "ANM_cbu2nut2", "ANM_cbu2nut3", "ANM_cbu2nut4", "ANM_cbu2run0", "ANM_cbu2wal0", "ANM_cbu2dmg0",
    "ANM_cbu2dmg1", "ANM_cbu2dwn0", "ANM_cbu2dwn0", "ANM_cbu2nut2", "ANM_cbu2nut2", "ANM_cbu2nut2", "ANM_cbu2nut2", "ANM_cbu2atc0",
    "ANM_cbu2atc1", "ANM_cbu2mag0", "ANM_cbu2mag1", "ANM_cbu2ski2", "ANM_cbu2ski3", "ANM_cbu2ski4",
};

void ccThFellow03Delete(void*);

void ccThFellow03(void* data)
{
    ccTscb* tsm;
    int cmd;

    tsm = (ccTscb*)data;
    cmd = tsm->param[0];
    tsm->name = "SPC_03";
    SetDeleteFunc(tsm, ccThFellow03Delete, 0);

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

ccSpcChar* ccFellow03Start(int listNum, int cmd)
{
    ccTscb* fTscb;

    fw = new ccFellow03(listNum);
    fTscb = ccStartThread(ccThFellow03, 50, 0x1000);
    fTscb->param[0] = cmd;

    return fw;
}

void ccThFellow03Delete(void*)
{
#ifdef VERSION_JP
    ccFellow03* const fellow = fw;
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

ccFellow03::ccFellow03(int listNum)
{
    SetBaseParam(ccGetCharParam(3));

    SpcListNum = listNum;

    Initialize((char**)fellowAnimTbl);
}
