// D:\usr\RpgUS\prog\source\fellow07.cpp
// Party member 7: a ccFellow with its own animations, run by its own thread.
// Status: 2 of 4 functions match (ccThFellow07 and the constructor are
// NONMATCHING), so the file is not linked yet. INCLUDE_ASM doesn't help here:
// ccThFellow07 owns the "SPC_07" literal and the constructor reads the
// file-static fellowAnimTbl, which a separate assembly object can't reach.

#include "source/spcchar.h"
#include "system/thread.h"

class ccFellow07 : public ccFellow {  // size 0x250
public:
    ccFellow07(int listNum);
};

static char* fellowAnimTbl[22] = {
    "ANM_ctu3nut0",
    "ANM_ctu3nut1",
    "ANM_ctu3nut2",
    "ANM_ctu3nut3",
    "ANM_ctu3nut4",
    "ANM_ctu3run0",
    "ANM_ctu3wal0",
    "ANM_ctu3dmg0",
    "ANM_ctu3dmg1",
    "ANM_ctu3dwn0",
    "ANM_ctu3dwn0",
    "ANM_ctu3nut2",
    "ANM_ctu3nut2",
    "ANM_ctu3nut2",
    "ANM_ctu3nut2",
    "ANM_ctu3atc0",
    "ANM_ctu3atc1",
    "ANM_ctu3mag0",
    "ANM_ctu3mag1",
    "ANM_ctu3ski2",
    "ANM_ctu3ski3",
    "ANM_ctu3ski4",
};

static ccFellow07* fw;

void ccThFellow07Delete(void*);

// NONMATCHING: the game has one more nop at the loop exit (before reading
// fw->SpcListNum). Loop shapes, other uses of cmd (the debug info shows it was
// used), an inline exit test and re-reading fw after the loop don't produce it.
void ccThFellow07(void* data)
{
    ccTscb* tsm;
    int cmd;

    tsm = (ccTscb*)data;
    cmd = tsm->param[0];
    tsm->name = "SPC_07";
    tsm->func = ccThFellow07Delete;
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

ccSpcChar* ccFellow07Start(int listNum, int cmd)
{
    ccTscb* fTscb;

    fw = new ccFellow07(listNum);
    fTscb = ccStartThread(ccThFellow07, 50, 0x1000);
    fTscb->param[0] = cmd;
    return fw;
}

void ccThFellow07Delete(void*)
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
ccFellow07::ccFellow07(int listNum)
{
    SetBaseParam(ccGetCharParam(7));
    SpcListNum = listNum;
    Initialize(fellowAnimTbl);
}
