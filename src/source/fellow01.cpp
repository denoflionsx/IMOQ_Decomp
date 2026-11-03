// D:\usr\RpgUS\prog\source\fellow01.cpp
// Party member 1: a ccFellow with its own animations, run by its own thread.
// Status: 2 of 4 functions match (ccThFellow01 and the constructor are
// NONMATCHING), so the file is not linked yet. INCLUDE_ASM doesn't help here:
// ccThFellow01 owns the "SPC_01" literal and the constructor reads the
// file-static fellowAnimTbl, which a separate assembly object can't reach.

#include "source/spcchar.h"
#include "system/thread.h"

class ccFellow01 : public ccFellow {  // size 0x250
public:
    ccFellow01(int listNum);
};

static char* fellowAnimTbl[22] = {
    "ANM_cwm2nut0",
    "ANM_cwm2nut1",
    "ANM_cwm2nut2",
    "ANM_cwm2nut3",
    "ANM_cwm2nut4",
    "ANM_cwm2run0",
    "ANM_cwm2wal0",
    "ANM_cwm2dmg0",
    "ANM_cwm2dmg1",
    "ANM_cwm2dwn0",
    "ANM_cwm2dwn0",
    "ANM_cwm2nut2",
    "ANM_cwm2nut2",
    "ANM_cwm2nut2",
    "ANM_cwm2nut2",
    "ANM_cwm2atc0",
    "ANM_cwm2atc1",
    "ANM_cwm2mag0",
    "ANM_cwm2mag1",
    "ANM_cwm2mag2",
    "ANM_cwm2mag3",
    "ANM_cwm2mag3",
};

static ccFellow01* fw;

void ccThFellow01Delete(void*);

// NONMATCHING: the game has one more nop at the loop exit (before reading
// fw->SpcListNum). Loop shapes, other uses of cmd (the debug info shows it was
// used), an inline exit test and re-reading fw after the loop don't produce it.
void ccThFellow01(void* data)
{
    ccTscb* tsm;
    int cmd;

    tsm = (ccTscb*)data;
    cmd = tsm->param[0];
    tsm->name = "SPC_01";
    tsm->func = ccThFellow01Delete;
    tsm->tmng = 0;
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
    int num;
    int del;
    int pf;

    num = fw->SpcListNum;
    pf = fw->partyFlag;
    delete fw;
    fw = 0;
    if ((del = pf) != 1) {
        ccSpcManager.DelSpc(num);
    }
}

// NONMATCHING: the game keeps a copy of `this` in $s0 for the ccFellow vtable
// store after the ccSpcChar() call (listNum in $s1); ours reloads `this` from
// its stack slot. ccFellow's constructor written implicit, empty inline, inline
// outside the class or with a base initializer all compile the same.
ccFellow01::ccFellow01(int listNum)
{
    SetBaseParam(ccGetCharParam(1));
    SpcListNum = listNum;
    Initialize(fellowAnimTbl);
}
