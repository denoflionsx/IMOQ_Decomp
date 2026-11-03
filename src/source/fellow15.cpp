// D:\usr\RpgUS\prog\source\fellow15.cpp
// Party member 15: a ccFellow with its own animations, run by its own thread.
// Status: 2 of 4 functions match (ccThFellow15 and the constructor are
// NONMATCHING), so the file is not linked yet. INCLUDE_ASM doesn't help here:
// ccThFellow15 owns the "SPC_15" literal and the constructor reads the
// file-static fellowAnimTbl, which a separate assembly object can't reach.

#include "source/spcchar.h"
#include "system/thread.h"

class ccFellow15 : public ccFellow {  // size 0x250
public:
    ccFellow15(int listNum);
};

static char* fellowAnimTbl[22] = {
    "ANM_chb1nut0",
    "ANM_chb1nut1",
    "ANM_chb1nut2",
    "ANM_chb1nut3",
    "ANM_chb1nut4",
    "ANM_chb1run0",
    "ANM_chb1wal0",
    "ANM_chb1dmg0",
    "ANM_chb1dmg1",
    "ANM_chb1dwn0",
    "ANM_chb1dwn0",
    "ANM_chb1nut2",
    "ANM_chb1nut2",
    "ANM_chb1nut2",
    "ANM_chb1nut2",
    "ANM_chb1atc0",
    "ANM_chb1atc1",
    "ANM_chb1mag0",
    "ANM_chb1mag1",
    "ANM_chb1ski2",
    "ANM_chb1ski3",
    "ANM_chb1ski4",
};

static ccFellow15* fw;

void ccThFellow15Delete(void*);

// NONMATCHING: the game has one more nop at the loop exit (before reading
// fw->SpcListNum). Loop shapes, other uses of cmd (the debug info shows it was
// used), an inline exit test and re-reading fw after the loop don't produce it.
void ccThFellow15(void* data)
{
    ccTscb* tsm;
    int cmd;

    tsm = (ccTscb*)data;
    cmd = tsm->param[0];
    tsm->name = "SPC_15";
    tsm->func = ccThFellow15Delete;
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

ccSpcChar* ccFellow15Start(int listNum, int cmd)
{
    ccTscb* fTscb;

    fw = new ccFellow15(listNum);
    fTscb = ccStartThread(ccThFellow15, 50, 0x1000);
    fTscb->param[0] = cmd;
    return fw;
}

void ccThFellow15Delete(void*)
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
ccFellow15::ccFellow15(int listNum)
{
    SetBaseParam(ccGetCharParam(15));
    SpcListNum = listNum;
    Initialize(fellowAnimTbl);
    consecutiveCnt = 100;
}
