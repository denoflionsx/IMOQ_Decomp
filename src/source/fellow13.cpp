#line 2 "D:\\usr\\RpgUS\\prog\\source\\fellow13.cpp"
// The compiler numbers of retail's private names (#pragma name_counter, see docs).
#pragma name_counter 900000
#pragma name_counter 766 after 85
#pragma name_counter 798 after 115
#line 2
#include "source/fellow.h"
#include "system/thread.h"
#include "system/thread_cleanup.h"

class ccFellow13 : public ccFellow {
public:
    ccFellow13(int listNum);
}; /* size 0x250 */

static ccFellow13* fw;

static char* fellowAnimTbl[22] = {
    "ANM_cla2nut0", "ANM_cla2nut1", "ANM_cla2nut2", "ANM_cla2nut3", "ANM_cla2nut4", "ANM_cla2run0", "ANM_cla2wal0", "ANM_cla2dmg0",
    "ANM_cla2dmg1", "ANM_cla2dwn0", "ANM_cla2dwn0", "ANM_cla2nut2", "ANM_cla2nut2", "ANM_cla2nut2", "ANM_cla2nut2", "ANM_cla2atc0",
    "ANM_cla2atc1", "ANM_cla2mag0", "ANM_cla2mag1", "ANM_cla2ski2", "ANM_cla2ski3", "ANM_cla2ski4",
};

void ccThFellow13Delete(void*);

#line 63
void ccThFellow13(void* data)
{
    ccTscb* tsm;
    int cmd;


    tsm = (ccTscb*)data; cmd = tsm->param[0];
    tsm->name = "SPC_13";
    SetDeleteFunc(tsm, ccThFellow13Delete, 0);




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
ccSpcChar* ccFellow13Start(int listNum, int cmd)
{

    ccTscb* fTscb;

    fw = new ccFellow13(listNum);
    fTscb = ccStartThread(ccThFellow13, 50, 0x1000);
    fTscb->param[0] = cmd;

    return fw;
}

#line 115
void ccThFellow13Delete(void*)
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
ccFellow13::ccFellow13(int listNum)
{



    SetBaseParam(ccGetCharParam(13));


    SpcListNum = listNum;


    Initialize((char**)fellowAnimTbl);

}
