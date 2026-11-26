#line 2 "D:\\usr\\RpgUS\\prog\\source\\fellow10.cpp"
// The compiler numbers of retail's private names (#pragma name_counter, see docs).
#pragma name_counter 900000
#pragma name_counter 767 after 85
#pragma name_counter 799 after 115
#line 2
#include "source/fellow.h"
#include "system/thread.h"
#include "system/thread_cleanup.h"

class ccFellow10 : public ccFellow {
public:
    ccFellow10(int listNum);
}; /* size 0x250 */

static ccFellow10* fw;

static char* fellowAnimTbl[22] = {
    "ANM_cwm1nut0", "ANM_cwm1nut1", "ANM_cwm1nut2", "ANM_cwm1nut3", "ANM_cwm1nut4", "ANM_cwm1run0", "ANM_cwm1wal0", "ANM_cwm1dmg0",
    "ANM_cwm1dmg1", "ANM_cwm1dwn0", "ANM_cwm1dwn0", "ANM_cwm1nut2", "ANM_cwm1nut2", "ANM_cwm1nut2", "ANM_cwm1nut2", "ANM_cwm1atc0",
    "ANM_cwm1atc1", "ANM_cwm1mag0", "ANM_cwm1mag1", "ANM_cwm1ski2", "ANM_cwm1ski3", "ANM_cwm1ski4",
};

void ccThFellow10Delete(void*);

#line 70
void ccThFellow10(void* data)
{
    ccTscb* tsm;
    int cmd;


    tsm = (ccTscb*)data; cmd = tsm->param[0];
    tsm->name = "SPC_10";
    SetDeleteFunc(tsm, ccThFellow10Delete, 0);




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

#line 106
ccSpcChar* ccFellow10Start(int listNum, int cmd)
{

    ccTscb* fTscb;

    fw = new ccFellow10(listNum);
    fTscb = ccStartThread(ccThFellow10, 50, 0x1000);
    fTscb->param[0] = cmd;

    return fw;
}

#line 122
void ccThFellow10Delete(void*)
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

#line 142
ccFellow10::ccFellow10(int listNum)
{



    SetBaseParam(ccGetCharParam(10));


    SpcListNum = listNum;


    Initialize((char**)fellowAnimTbl);

}
