#ifndef SYSDL_H
#define SYSDL_H

#include "types.h"
#include "libdma.h"

// Header of a block in a packet work area; the block's data follows it.
class ccDrawPacketTag {
public:
    /* 0x00 */ ccDrawPacketTag* next;
    /* 0x04 */ ccDrawPacketTag** grpRootPtr; // group list the block is on; 0 = free
    /* 0x08 */ unsigned int size; // including this header
} __attribute__((aligned(16))); /* sizeof = 0x10 */

class ccDrawPacket {
public:
    /* 0x00 */ ccDrawPacket* next;
    /* 0x04 */ ccDrawPacketTag* searchTop;
    /* 0x08 */ ccDrawPacketTag* workTop;
    /* 0x0C */ ccDrawPacketTag* workEnd;

    ccDrawPacket()
    {
    }
    ccDrawPacket(int size)
    {
        Init(size);
    }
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
}; /* size 0x10 */

class ccDrawPacketGrp {
public:
    /* 0x00 */ ccDrawPacketTag* grpRoot;
    /* 0x04 */ sceDmaTag* dtag0;
    /* 0x08 */ sceDmaTag* dtag1;
}; /* size 0xc */

class ccDrawPacketCtrl {
public:
    /* 0x00 */ ccDrawPacketGrp* useGrp;
    /* 0x04 */ ccDrawPacketGrp* drawGrp;
    /* 0x08 */ ccDrawPacketGrp grp[2];

    ccDrawPacketCtrl();
    ~ccDrawPacketCtrl();
    void* GetWork(int size);
    void AddPacketBack(sceDmaTag*, sceDmaTag*);
}; /* size 0x20 */

#ifdef CC_SYSTEM_INLINE_API
// A DMA tag pair whose second tag holds a function to call when the chain
// reaches it.
class ccDmaFuncTag {
public:
    /* 0x00 */ sceDmaTag dmaTag;
    /* 0x10 */ sceDmaTag dmaTag2;
}; /* size 0x20 */

inline ccDrawPacketCtrl::~ccDrawPacketCtrl()
{
    ccDrawPacketTag* tag;
    ccDrawPacketTag** root;

    for (tag = useGrp->grpRoot; tag; tag = tag->next) {
        tag->grpRootPtr = 0;
    }
    tag = drawGrp->grpRoot;
    if (tag) {
        root = &ccDrawPacket::delGrpTbl[ccDrawPacket::delGrpNum];
        *root = tag;
        for (; tag; tag = tag->next) {
            tag->grpRootPtr = root;
        }
        ccDrawPacket::delGrpNum++;
    }
}

// Inferred packet-group swap API; the name is ours.
inline void FlipPacketGroups(ccDrawPacketCtrl* ctrl)
{
    ccDrawPacketTag* tag;

    ctrl->drawGrp->dtag0 = 0;
    ctrl->drawGrp->dtag1 = 0;
    for (tag = ctrl->drawGrp->grpRoot; tag; tag = tag->next) {
        tag->grpRootPtr = 0;
    }
    ctrl->drawGrp->grpRoot = 0;
    ctrl->useGrp = ctrl->drawGrp;
    ctrl->drawGrp = ctrl->drawGrp == &ctrl->grp[0] ? &ctrl->grp[1] : &ctrl->grp[0];
}

#endif

// Included before optimization_level 4 so this body retains -O2.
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
    }
    else {
        useGrp->dtag0 = head;
        useGrp->dtag1 = tail;
    }
}

#endif
