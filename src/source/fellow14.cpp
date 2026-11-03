// D:\usr\RpgUS\prog\source\fellow14.cpp
// Party member 14: a ccFellow with its own animations, run by its own thread.
// Status: 2 of 4 functions match (ccThFellow14 and the constructor are
// NONMATCHING), so the file is not linked yet. INCLUDE_ASM doesn't help here:
// ccThFellow14 owns the "SPC_14" literal and the constructor reads the
// file-static fellowAnimTbl, which a separate assembly object can't reach.

#include "source/spcchar.h"
#include "system/thread.h"

class ccFellow14 : public ccFellow {  // size 0x250
public:
    ccFellow14(int listNum);
};

static char* fellowAnimTbl[22] = {
    "ANM_cha2nut0",
    "ANM_cha2nut1",
    "ANM_cha2nut2",
    "ANM_cha2nut3",
    "ANM_cha2nut4",
    "ANM_cha2run0",
    "ANM_cha2wal0",
    "ANM_cha2dmg0",
    "ANM_cha2dmg1",
    "ANM_cha2dwn0",
    "ANM_cha2dwn0",
    "ANM_cha2nut2",
    "ANM_cha2nut2",
    "ANM_cha2nut2",
    "ANM_cha2nut2",
    "ANM_cha2atc0",
    "ANM_cha2atc1",
    "ANM_cha2mag0",
    "ANM_cha2mag1",
    "ANM_cha2ski2",
    "ANM_cha2ski3",
    "ANM_cha2ski4",
};

static ccFellow14* fw;

void ccThFellow14Delete(void*);

// NONMATCHING: the game has one more nop at the loop exit (before reading
// fw->SpcListNum). Loop shapes, other uses of cmd (the debug info shows it was
// used), an inline exit test and re-reading fw after the loop don't produce it.
void ccThFellow14(void* data)
{
    ccTscb* tsm;
    int cmd;

    tsm = (ccTscb*)data;
    cmd = tsm->param[0];
    tsm->name = "SPC_14";
    tsm->func = ccThFellow14Delete;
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

ccSpcChar* ccFellow14Start(int listNum, int cmd)
{
    ccTscb* fTscb;

    fw = new ccFellow14(listNum);
    fTscb = ccStartThread(ccThFellow14, 50, 0x1000);
    fTscb->param[0] = cmd;
    return fw;
}

void ccThFellow14Delete(void*)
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
ccFellow14::ccFellow14(int listNum)
{
    SetBaseParam(ccGetCharParam(14));
    SpcListNum = listNum;
    Initialize(fellowAnimTbl);
}
