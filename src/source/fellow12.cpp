// D:\usr\RpgUS\prog\source\fellow12.cpp
// Party member 12: a ccFellow with its own animations, run by its own thread.
// Status: 2 of 4 functions match (ccThFellow12 and the constructor are
// NONMATCHING), so the file is not linked yet. INCLUDE_ASM doesn't help here:
// ccThFellow12 owns the "SPC_12" literal and the constructor reads the
// file-static fellowAnimTbl, which a separate assembly object can't reach.

#include "source/spcchar.h"
#include "system/thread.h"

class ccFellow12 : public ccFellow {  // size 0x250
public:
    ccFellow12(int listNum);
};

static char* fellowAnimTbl[22] = {
    "ANM_cbu5nut0",
    "ANM_cbu5nut1",
    "ANM_cbu5nut2",
    "ANM_cbu5nut3",
    "ANM_cbu5nut4",
    "ANM_cbu5run0",
    "ANM_cbu5wal0",
    "ANM_cbu5dmg0",
    "ANM_cbu5dmg1",
    "ANM_cbu5dwn0",
    "ANM_cbu5dwn0",
    "ANM_cbu5nut2",
    "ANM_cbu5nut2",
    "ANM_cbu5nut2",
    "ANM_cbu5nut2",
    "ANM_cbu5atc0",
    "ANM_cbu5atc1",
    "ANM_cbu5mag0",
    "ANM_cbu5mag1",
    "ANM_cbu5ski2",
    "ANM_cbu5ski3",
    "ANM_cbu5ski4",
};

static ccFellow12* fw;

void ccThFellow12Delete(void*);

// NONMATCHING: the game has one more nop at the loop exit (before reading
// fw->SpcListNum). Loop shapes, other uses of cmd (the debug info shows it was
// used), an inline exit test and re-reading fw after the loop don't produce it.
void ccThFellow12(void* data)
{
    ccTscb* tsm;
    int cmd;

    tsm = (ccTscb*)data;
    cmd = tsm->param[0];
    tsm->name = "SPC_12";
    tsm->func = ccThFellow12Delete;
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

ccSpcChar* ccFellow12Start(int listNum, int cmd)
{
    ccTscb* fTscb;

    fw = new ccFellow12(listNum);
    fTscb = ccStartThread(ccThFellow12, 50, 0x1000);
    fTscb->param[0] = cmd;
    return fw;
}

void ccThFellow12Delete(void*)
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
ccFellow12::ccFellow12(int listNum)
{
    SetBaseParam(ccGetCharParam(12));
    SpcListNum = listNum;
    Initialize(fellowAnimTbl);
}
