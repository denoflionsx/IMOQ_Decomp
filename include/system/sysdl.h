// Draw-packet work areas (system/sysdl.cpp). Layouts from the game's DWARF info
// (docs/dwarf/system/sysdl.h).
#ifndef SYSDL_H
#define SYSDL_H

#include "types.h"
#include "libdma.h"

// Header of a block in a packet work area; the block's data follows it.
class ccDrawPacketTag {
public:
    /* 0x00 */ ccDrawPacketTag* next;
    /* 0x04 */ ccDrawPacketTag** grpRootPtr;  // group list the block is on; 0 = free
    /* 0x08 */ unsigned int size;             // including this header
} /* sizeof = 0x10 */ __attribute__((aligned(16)));

class ccDrawPacket {  // size 0x10
public:
    /* 0x00 */ ccDrawPacket* next;
    /* 0x04 */ ccDrawPacketTag* searchTop;
    /* 0x08 */ ccDrawPacketTag* workTop;
    /* 0x0C */ ccDrawPacketTag* workEnd;

    void Init(int size);
    static void UnifyFreeWorkAll();
    ccDrawPacketTag* GetFreeWork(int size, ccDrawPacketTag*& grpRoot);
    static sceDmaTag* SearchFreeWork(int size, ccDrawPacketTag*& grpRoot, int csize1);

    static ccDrawPacket* root;
    // The unused tail of the last block handed out, kept for quick reuse.
    static unsigned char* checkAdrs;
    static int checkSize;
    static ccDrawPacketTag* checkTag;
    static ccDrawPacketTag** checkRoot;
    static unsigned short delGrpNum;
    static ccDrawPacketTag* delGrpTbl[64];
};

class ccDrawPacketGrp {  // size 0xc
public:
    /* 0x00 */ ccDrawPacketTag* grpRoot;
    /* 0x04 */ sceDmaTag* dtag0;
    /* 0x08 */ sceDmaTag* dtag1;
};

class ccDrawPacketCtrl {  // size 0x20
public:
    /* 0x00 */ ccDrawPacketGrp* useGrp;
    /* 0x04 */ ccDrawPacketGrp* drawGrp;
    /* 0x08 */ ccDrawPacketGrp grp[2];

    ccDrawPacketCtrl(); ~ccDrawPacketCtrl();  // the destructor is inline (see ~ccLayer)
    void* GetWork(int size);
    void AddPacketBack(sceDmaTag*, sceDmaTag*);
};

// Inline, and included by system.cpp before its optimization_level 4 pragma:
// the body keeps the command line's -O2 (no delay-slot filling, as in the
// game), and its out-of-line copy follows StoreDLNode, its first caller.
inline void ccDrawPacketCtrl::AddPacketBack(sceDmaTag* head, sceDmaTag* tail)
{
    sceDmaTag* t;

    t = useGrp->dtag1;
    if (t) {
        if ((1 << (t->id >> 4)) & 0x39) {
            t = (sceDmaTag*)((char*)t + (t->qwc + 1) * 16);
        }
        t->next = head;
        useGrp->dtag1 = tail;
    } else {
        useGrp->dtag0 = head;
        useGrp->dtag1 = tail;
    }
}

#endif
