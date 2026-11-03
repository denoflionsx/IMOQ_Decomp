// D:\usr\RpgUS\prog\source\fellow13.cpp
// Party member 13: a ccFellow with its own animations, run by its own thread.
// Status: 2 of 4 functions match (ccThFellow13 and the constructor are
// NONMATCHING), so the file is not linked yet. INCLUDE_ASM doesn't help here:
// ccThFellow13 owns the "SPC_13" literal and the constructor reads the
// file-static fellowAnimTbl, which a separate assembly object can't reach.

#include "source/spcchar.h"
#include "system/thread.h"

class ccFellow13 : public ccFellow {  // size 0x250
public:
    ccFellow13(int listNum);
};

static char* fellowAnimTbl[22] = {
    "ANM_cla2nut0",
    "ANM_cla2nut1",
    "ANM_cla2nut2",
    "ANM_cla2nut3",
    "ANM_cla2nut4",
    "ANM_cla2run0",
    "ANM_cla2wal0",
    "ANM_cla2dmg0",
    "ANM_cla2dmg1",
    "ANM_cla2dwn0",
    "ANM_cla2dwn0",
    "ANM_cla2nut2",
    "ANM_cla2nut2",
    "ANM_cla2nut2",
    "ANM_cla2nut2",
    "ANM_cla2atc0",
    "ANM_cla2atc1",
    "ANM_cla2mag0",
    "ANM_cla2mag1",
    "ANM_cla2ski2",
    "ANM_cla2ski3",
    "ANM_cla2ski4",
};

static ccFellow13* fw;

void ccThFellow13Delete(void*);

// NONMATCHING: the game has one more nop at the loop exit (before reading
// fw->SpcListNum). Loop shapes, other uses of cmd (the debug info shows it was
// used), an inline exit test and re-reading fw after the loop don't produce it.
void ccThFellow13(void* data)
{
    ccTscb* tsm;
    int cmd;

    tsm = (ccTscb*)data;
    cmd = tsm->param[0];
    tsm->name = "SPC_13";
    tsm->func = ccThFellow13Delete;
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

ccSpcChar* ccFellow13Start(int listNum, int cmd)
{
    ccTscb* fTscb;

    fw = new ccFellow13(listNum);
    fTscb = ccStartThread(ccThFellow13, 50, 0x1000);
    fTscb->param[0] = cmd;
    return fw;
}

void ccThFellow13Delete(void*)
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
ccFellow13::ccFellow13(int listNum)
{
    SetBaseParam(ccGetCharParam(13));
    SpcListNum = listNum;
    Initialize(fellowAnimTbl);
}
