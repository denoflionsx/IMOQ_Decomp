// D:\usr\RpgUS\prog\source\fellow06.cpp
// Party member 6: a ccFellow with its own animations, run by its own thread.
// Status: 2 of 4 functions match (ccThFellow06 and the constructor are
// NONMATCHING), so the file is not linked yet. INCLUDE_ASM doesn't help here:
// ccThFellow06 owns the "SPC_06" literal and the constructor reads the
// file-static fellowAnimTbl, which a separate assembly object can't reach.

#include "source/spcchar.h"
#include "system/thread.h"

class ccFellow06 : public ccFellow {  // size 0x250
public:
    ccFellow06(int listNum);
};

static char* fellowAnimTbl[22] = {
    "ANM_cbu1nut0",
    "ANM_cbu1nut1",
    "ANM_cbu1nut2",
    "ANM_cbu1nut3",
    "ANM_cbu1nut4",
    "ANM_cbu1run0",
    "ANM_cbu1wal0",
    "ANM_cbu1dmg0",
    "ANM_cbu1dmg1",
    "ANM_cbu1dwn0",
    "ANM_cbu1dwn0",
    "ANM_cbu1nut2",
    "ANM_cbu1nut2",
    "ANM_cbu1nut2",
    "ANM_cbu1nut2",
    "ANM_cbu1atc0",
    "ANM_cbu1atc1",
    "ANM_cbu1mag0",
    "ANM_cbu1mag1",
    "ANM_cbu1ski2",
    "ANM_cbu1ski3",
    "ANM_cbu1ski4",
};

static ccFellow06* fw;

void ccThFellow06Delete(void*);

// NONMATCHING: the game has one more nop at the loop exit (before reading
// fw->SpcListNum). Loop shapes, other uses of cmd (the debug info shows it was
// used), an inline exit test and re-reading fw after the loop don't produce it.
void ccThFellow06(void* data)
{
    ccTscb* tsm;
    int cmd;

    tsm = (ccTscb*)data;
    cmd = tsm->param[0];
    tsm->name = "SPC_06";
    tsm->func = ccThFellow06Delete;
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

ccSpcChar* ccFellow06Start(int listNum, int cmd)
{
    ccTscb* fTscb;

    fw = new ccFellow06(listNum);
    fTscb = ccStartThread(ccThFellow06, 50, 0x1000);
    fTscb->param[0] = cmd;
    return fw;
}

void ccThFellow06Delete(void*)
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
ccFellow06::ccFellow06(int listNum)
{
    SetBaseParam(ccGetCharParam(6));
    SpcListNum = listNum;
    Initialize(fellowAnimTbl);
}
