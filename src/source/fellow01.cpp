#line 2 "D:\\usr\\RpgUS\\prog\\source\\fellow01.cpp"
// The compiler numbers of retail's private names (#pragma name_counter, see docs).
#pragma name_counter 900000
#pragma name_counter 766 after 85
#pragma name_counter 798 after 115
#line 2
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

#line 63
void ccThFellow01(void* data)
{
    ccTscb* tsm;
    int cmd;


    tsm = (ccTscb*)data; cmd = tsm->param[0];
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

#line 99
ccSpcChar* ccFellow01Start(int listNum, int cmd)
{

    ccTscb* fTscb;

    fw = new ccFellow01(listNum);
    fTscb = ccStartThread(ccThFellow01, 50, 0x1000);
    fTscb->param[0] = cmd;

    return fw;
}

#line 115
void ccThFellow01Delete(void*)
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
ccFellow01::ccFellow01(int listNum)
{



    SetBaseParam(ccGetCharParam(1));


    SpcListNum = listNum;


    Initialize((char**)fellowAnimTbl);

}
