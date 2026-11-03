// D:\usr\RpgUS\prog\source\fellow02.cpp
// Party member 2: a ccFellow with its own animations, run by its own thread.
// Status: 2 of 4 functions match (ccThFellow02 and the constructor are
// NONMATCHING), so the file is not linked yet. INCLUDE_ASM doesn't help here:
// ccThFellow02 owns the "SPC_02" literal and the constructor reads the
// file-static fellowAnimTbl, which a separate assembly object can't reach.

#include "source/spcchar.h"
#include "system/thread.h"

class ccFellow02 : public ccFellow {  // size 0x250
public:
    ccFellow02(int listNum);
};

static char* fellowAnimTbl[22] = {
    "ANM_cbu4nut0",
    "ANM_cbu4nut1",
    "ANM_cbu4nut2",
    "ANM_cbu4nut3",
    "ANM_cbu4nut4",
    "ANM_cbu4run0",
    "ANM_cbu4wal0",
    "ANM_cbu4dmg0",
    "ANM_cbu4dmg1",
    "ANM_cbu4dwn0",
    "ANM_cbu4dwn0",
    "ANM_cbu4nut2",
    "ANM_cbu4nut2",
    "ANM_cbu4nut2",
    "ANM_cbu4nut2",
    "ANM_cbu4atc0",
    "ANM_cbu4atc1",
    "ANM_cbu4mag0",
    "ANM_cbu4mag1",
    "ANM_cbu4ski2",
    "ANM_cbu4ski3",
    "ANM_cbu4ski4",
};

static ccFellow02* fw;

void ccThFellow02Delete(void*);

// NONMATCHING: the game has one more nop at the loop exit (before reading
// fw->SpcListNum). Loop shapes, other uses of cmd (the debug info shows it was
// used), an inline exit test and re-reading fw after the loop don't produce it.
void ccThFellow02(void* data)
{
    ccTscb* tsm;
    int cmd;

    tsm = (ccTscb*)data;
    cmd = tsm->param[0];
    tsm->name = "SPC_02";
    tsm->func = ccThFellow02Delete;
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

ccSpcChar* ccFellow02Start(int listNum, int cmd)
{
    ccTscb* fTscb;

    fw = new ccFellow02(listNum);
    fTscb = ccStartThread(ccThFellow02, 50, 0x1000);
    fTscb->param[0] = cmd;
    return fw;
}

void ccThFellow02Delete(void*)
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
ccFellow02::ccFellow02(int listNum)
{
    SetBaseParam(ccGetCharParam(2));
    SpcListNum = listNum;
    Initialize(fellowAnimTbl);
}
