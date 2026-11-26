#line 2 "D:\\usr\\RpgUS\\prog\\source\\fellow20.cpp"
#include "source/fellow.h"
#include "system/thread.h"
#include "system/thread_cleanup.h"

class ccFellow20 : public ccFellow {
public:
    ccFellow20(int listNum);
}; /* size 0x250 */

static ccFellow20* fw;

static char* fellowAnimTbl[22] = {
    "ANM_ctu4nut0", "ANM_ctu4nut1", "ANM_ctu4nut2", "ANM_ctu4nut3", "ANM_ctu4nut4", "ANM_ctu4run0", "ANM_ctu4wal0", "ANM_ctu4dmg0",
    "ANM_ctu4dmg1", "ANM_ctu4dwn0", "ANM_ctu4dwn0", "ANM_ctu4nut2", "ANM_ctu4nut2", "ANM_ctu4nut2", "ANM_ctu4nut2", "ANM_ctu4atc0",
    "ANM_ctu4atc1", "ANM_ctu4mag0", "ANM_ctu4mag1", "ANM_ctu4ski2", "ANM_ctu4ski3", "ANM_ctu4ski4",
};

void ccThFellow20Delete(void*);

#line 63
void ccThFellow20(void* data)
{
    ccTscb* tsm;
    int cmd;


    tsm = (ccTscb*)data; cmd = tsm->param[0];
    tsm->name = "SPC_20";
    SetDeleteFunc(tsm, ccThFellow20Delete, 0);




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
ccSpcChar* ccFellow20Start(int listNum, int cmd)
{

    ccTscb* fTscb;

    fw = new ccFellow20(listNum);
    fTscb = ccStartThread(ccThFellow20, 50, 0x1000);
    fTscb->param[0] = cmd;

    return fw;
}

#line 115
void ccThFellow20Delete(void*)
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
ccFellow20::ccFellow20(int listNum)
{



    SetBaseParam(ccGetCharParam(20));


    SpcListNum = listNum;


    Initialize((char**)fellowAnimTbl);

}
