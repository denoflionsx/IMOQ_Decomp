// D:\usr\RpgUS\prog\source\fellow16.cpp
// Party member 16: a ccFellow with its own animations, run by its own thread.
// Status: 2 of 4 functions match (ccThFellow16 and the constructor are
// NONMATCHING), so the file is not linked yet. INCLUDE_ASM doesn't help here:
// ccThFellow16 owns the "SPC_16" literal and the constructor reads the
// file-static fellowAnimTbl, which a separate assembly object can't reach.

#include "source/spcchar.h"
#include "system/thread.h"

class ccFellow16 : public ccFellow {  // size 0x250
public:
    ccFellow16(int listNum);
};

static char* fellowAnimTbl[22] = {
    "ANM_cwm4nut0",
    "ANM_cwm4nut1",
    "ANM_cwm4nut2",
    "ANM_cwm4nut3",
    "ANM_cwm4nut4",
    "ANM_cwm4run0",
    "ANM_cwm4wal0",
    "ANM_cwm4dmg0",
    "ANM_cwm4dmg1",
    "ANM_cwm4dwn0",
    "ANM_cwm4dwn0",
    "ANM_cwm4nut2",
    "ANM_cwm4nut2",
    "ANM_cwm4nut2",
    "ANM_cwm4nut2",
    "ANM_cwm4atc0",
    "ANM_cwm4atc1",
    "ANM_cwm4mag0",
    "ANM_cwm4mag1",
    "ANM_cwm4mag2",
    "ANM_cwm4mag3",
    "ANM_cwm4mag3",
};

static ccFellow16* fw;

void ccThFellow16Delete(void*);

// NONMATCHING: the game has one more nop at the loop exit (before reading
// fw->SpcListNum). Loop shapes, other uses of cmd (the debug info shows it was
// used), an inline exit test and re-reading fw after the loop don't produce it.
void ccThFellow16(void* data)
{
    ccTscb* tsm;
    int cmd;

    tsm = (ccTscb*)data;
    cmd = tsm->param[0];
    tsm->name = "SPC_16";
    tsm->func = ccThFellow16Delete;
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

ccSpcChar* ccFellow16Start(int listNum, int cmd)
{
    ccTscb* fTscb;

    fw = new ccFellow16(listNum);
    fTscb = ccStartThread(ccThFellow16, 50, 0x1000);
    fTscb->param[0] = cmd;
    return fw;
}

void ccThFellow16Delete(void*)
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
ccFellow16::ccFellow16(int listNum)
{
    SetBaseParam(ccGetCharParam(16));
    SpcListNum = listNum;
    Initialize(fellowAnimTbl);
}
