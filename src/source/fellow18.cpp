#line 2 "D:\\usr\\RpgUS\\prog\\source\\fellow18.cpp"
#include "source/fellow.h"
#include "system/thread.h"
#include "system/thread_cleanup.h"

class ccFellow18 : public ccFellow {
public:
    ccFellow18(int listNum);
}; /* size 0x250 */

static ccFellow18* fw;

static char* fellowAnimTbl[22] = {
    "ANM_cwm5nut0", "ANM_cwm5nut1", "ANM_cwm5nut2", "ANM_cwm5nut3", "ANM_cwm5nut4", "ANM_cwm5run0", "ANM_cwm5wal0", "ANM_cwm5dmg0",
    "ANM_cwm5dmg1", "ANM_cwm5dwn0", "ANM_cwm5dwn0", "ANM_cwm5nut2", "ANM_cwm5nut2", "ANM_cwm5nut2", "ANM_cwm5nut2", "ANM_cwm5atc0",
    "ANM_cwm5atc1", "ANM_cwm5mag0", "ANM_cwm5mag1", "ANM_cwm5ski2", "ANM_cwm5ski3", "ANM_cwm5ski4",
};

void ccThFellow18Delete(void*);

#line 63
void ccThFellow18(void* data)
{
    ccTscb* tsm;
    int cmd;


    tsm = (ccTscb*)data; cmd = tsm->param[0];
    tsm->name = "SPC_18";
    SetDeleteFunc(tsm, ccThFellow18Delete, 0);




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

#line 99
ccSpcChar* ccFellow18Start(int listNum, int cmd)
{

    ccTscb* fTscb;

    fw = new ccFellow18(listNum);
    fTscb = ccStartThread(ccThFellow18, 50, 0x1000);
    fTscb->param[0] = cmd;

    return fw;
}

#line 115
void ccThFellow18Delete(void*)
{
    int num;
    int del;
    int pf;
    int recall;
    num = fw->SpcListNum;
    del = fw->exitFlag; // FAKEMATCH: retail loads the 0xE1 flag byte before partyFlag; which flag is unknown
    pf = fw->partyFlag;
    recall = fw->recallFlag;

    delete fw;
    fw = 0;


    if ((del = pf) != 1 && !recall) ccSpcManager.DelSpc(num);
}

#line 135
ccFellow18::ccFellow18(int listNum)
{



    SetBaseParam(ccGetCharParam(18));


    SpcListNum = listNum;


    Initialize((char**)fellowAnimTbl);

}
