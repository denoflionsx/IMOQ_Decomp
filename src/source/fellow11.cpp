// D:\usr\RpgUS\prog\source\fellow11.cpp
// Party member 11: a ccFellow with its own animations, run by its own thread.
// Status: 2 of 4 functions match (ccThFellow11 and the constructor are
// NONMATCHING), so the file is not linked yet. INCLUDE_ASM doesn't help here:
// ccThFellow11 owns the "SPC_11" literal and the constructor reads the
// file-static fellowAnimTbl, which a separate assembly object can't reach.

#include "source/spcchar.h"
#include "system/thread.h"

class ccFellow11 : public ccFellow {  // size 0x250
public:
    ccFellow11(int listNum);
};

static char* fellowAnimTbl[22] = {
    "ANM_ctu2nut0",
    "ANM_ctu2nut1",
    "ANM_ctu2nut2",
    "ANM_ctu2nut3",
    "ANM_ctu2nut4",
    "ANM_ctu2run0",
    "ANM_ctu2wal0",
    "ANM_ctu2dmg0",
    "ANM_ctu2dmg1",
    "ANM_ctu2dwn0",
    "ANM_ctu2dwn0",
    "ANM_ctu2nut2",
    "ANM_ctu2nut2",
    "ANM_ctu2nut2",
    "ANM_ctu2nut2",
    "ANM_ctu2atc0",
    "ANM_ctu2atc1",
    "ANM_ctu2mag0",
    "ANM_ctu2mag1",
    "ANM_ctu2ski2",
    "ANM_ctu2ski3",
    "ANM_ctu2ski4",
};

static ccFellow11* fw;

void ccThFellow11Delete(void*);

// NONMATCHING: the game has one more nop at the loop exit (before reading
// fw->SpcListNum). Loop shapes, other uses of cmd (the debug info shows it was
// used), an inline exit test and re-reading fw after the loop don't produce it.
void ccThFellow11(void* data)
{
    ccTscb* tsm;
    int cmd;

    tsm = (ccTscb*)data;
    cmd = tsm->param[0];
    tsm->name = "SPC_11";
    tsm->func = ccThFellow11Delete;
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

ccSpcChar* ccFellow11Start(int listNum, int cmd)
{
    ccTscb* fTscb;

    fw = new ccFellow11(listNum);
    fTscb = ccStartThread(ccThFellow11, 50, 0x1000);
    fTscb->param[0] = cmd;
    return fw;
}

void ccThFellow11Delete(void*)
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
ccFellow11::ccFellow11(int listNum)
{
    SetBaseParam(ccGetCharParam(11));
    SpcListNum = listNum;
    Initialize(fellowAnimTbl);
}
