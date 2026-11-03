// D:\usr\RpgUS\prog\source\fellow10.cpp
// Party member 10: a ccFellow with its own animations, run by its own thread.
// Status: 2 of 4 functions match (ccThFellow10 and the constructor are
// NONMATCHING), so the file is not linked yet. INCLUDE_ASM doesn't help here:
// ccThFellow10 owns the "SPC_10" literal and the constructor reads the
// file-static fellowAnimTbl, which a separate assembly object can't reach.

#include "source/spcchar.h"
#include "system/thread.h"

class ccFellow10 : public ccFellow {  // size 0x250
public:
    ccFellow10(int listNum);
};

static char* fellowAnimTbl[22] = {
    "ANM_cwm1nut0",
    "ANM_cwm1nut1",
    "ANM_cwm1nut2",
    "ANM_cwm1nut3",
    "ANM_cwm1nut4",
    "ANM_cwm1run0",
    "ANM_cwm1wal0",
    "ANM_cwm1dmg0",
    "ANM_cwm1dmg1",
    "ANM_cwm1dwn0",
    "ANM_cwm1dwn0",
    "ANM_cwm1nut2",
    "ANM_cwm1nut2",
    "ANM_cwm1nut2",
    "ANM_cwm1nut2",
    "ANM_cwm1atc0",
    "ANM_cwm1atc1",
    "ANM_cwm1mag0",
    "ANM_cwm1mag1",
    "ANM_cwm1ski2",
    "ANM_cwm1ski3",
    "ANM_cwm1ski4",
};

static ccFellow10* fw;

void ccThFellow10Delete(void*);

// NONMATCHING: the game has one more nop at the loop exit (before reading
// fw->SpcListNum). Loop shapes, other uses of cmd (the debug info shows it was
// used), an inline exit test and re-reading fw after the loop don't produce it.
void ccThFellow10(void* data)
{
    ccTscb* tsm;
    int cmd;

    tsm = (ccTscb*)data;
    cmd = tsm->param[0];
    tsm->name = "SPC_10";
    tsm->func = ccThFellow10Delete;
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

ccSpcChar* ccFellow10Start(int listNum, int cmd)
{
    ccTscb* fTscb;

    fw = new ccFellow10(listNum);
    fTscb = ccStartThread(ccThFellow10, 50, 0x1000);
    fTscb->param[0] = cmd;
    return fw;
}

void ccThFellow10Delete(void*)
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
ccFellow10::ccFellow10(int listNum)
{
    SetBaseParam(ccGetCharParam(10));
    SpcListNum = listNum;
    Initialize(fellowAnimTbl);
}
