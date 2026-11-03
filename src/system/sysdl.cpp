// D:\usr\RpgUS\prog\system\sysdl.cpp
// Draw-packet work areas: blocks for DMA packets, handed out to draw groups.

#include "system/sysdl.h"

// sysmem.cpp's allocator. Called directly here, so ccMalloc was probably
// inline in the original header.
void* _ccMalloc(unsigned int align, unsigned int size, unsigned int, int flag);

ccDrawPacket* ccDrawPacket::root;

// Allocate a work area of size bytes as one free block and add it to the end
// of the list.
void ccDrawPacket::Init(int size)
{
    ccDrawPacket* p;

    workTop = (ccDrawPacketTag*)_ccMalloc(0, size, 0, 0);
    workTop->size = size;
    workTop->next = 0;
    workTop->grpRootPtr = 0;
    workEnd = (ccDrawPacketTag*)((unsigned char*)workTop + size);
    searchTop = workTop;
    if (root) {
        for (p = root; p->next; p = p->next) {
        }
        next = 0;
        p->next = this;
    } else {
        next = root;
        root = this;
    }
}

// The helpers below are inline: the game's debug info omits locals of inlined
// functions, and the code needs more temporaries than the callers declare.

// Give the unused tail back to the block it was cut from.
inline void ReturnCheck()
{
    unsigned int size = ccDrawPacket::checkSize + sizeof(ccDrawPacketTag);
    ccDrawPacketTag* tag;
    ccDrawPacket::checkTag->size -= size;
    tag = (ccDrawPacketTag*)ccDrawPacket::checkAdrs;
    tag->size = size;
    tag->grpRootPtr = 0;
    ccDrawPacket::checkSize = 0;
    ccDrawPacket::checkTag = 0;
}

// Merge runs of free blocks in one work area. The test is written as an int
// OR because the game tests both pointers with a single `or`.
inline void Unify(ccDrawPacket* p)
{
    ccDrawPacketTag* tag;
    ccDrawPacketTag* ntag;
    ccDrawPacketTag** use;
    ccDrawPacketTag** nuse;
    int f;

    tag = p->workTop;
    use = tag->grpRootPtr;
    for (ntag = (ccDrawPacketTag*)((unsigned char*)tag + tag->size); ntag != p->workEnd;
         ntag = (ccDrawPacketTag*)((unsigned char*)ntag + ntag->size)) {
        nuse = ntag->grpRootPtr;
        f = (int)use | (int)nuse;
        if (f == 0) {
            tag->size += ntag->size;
        } else {
            use = nuse;
            tag = ntag;
        }
    }
}

// Free the blocks of every deleted group, give back the unused tail, then
// merge neighbouring free blocks in every work area.
void ccDrawPacket::UnifyFreeWorkAll()
{
    int i;
    int delNum;
    ccDrawPacketTag* ntag;
    ccDrawPacket* now;

    delNum = delGrpNum;
    for (i = 0; i < delNum; i++) {
        for (ntag = delGrpTbl[i]; ntag; ntag = ntag->next) {
            ntag->grpRootPtr = 0;
        }
    }
    delGrpNum = 0;
    if (checkSize) {
        ReturnCheck();
    }
    for (now = root; now; now = now->next) {
        Unify(now);
    }
}

// Find a free block bigger than size, searching on from searchTop and then
// from the start. The tag holding the unused tail is skipped.
ccDrawPacketTag* ccDrawPacket::GetFreeWork(int size, ccDrawPacketTag*& grpRoot)
{
    ccDrawPacketTag* ctag;
    ccDrawPacketTag* tag;
    ccDrawPacketTag* stag;

    stag = searchTop;
    ctag = checkTag;
    for (tag = stag; tag != workEnd; tag = (ccDrawPacketTag*)((unsigned char*)tag + tag->size)) {
        if (tag->size > size && tag->grpRootPtr == 0 && tag != ctag) {
            goto found;
        }
    }
    for (tag = workTop; tag != stag; tag = (ccDrawPacketTag*)((unsigned char*)tag + tag->size)) {
        if (tag->size > size && tag->grpRootPtr == 0 && tag != ctag) {
            goto found;
        }
    }
    return 0;
found:
    // Note: resumes at the start unless the block found was the last one.
    searchTop = (ccDrawPacketTag*)((unsigned char*)tag + tag->size) == workEnd
                    ? (ccDrawPacketTag*)((unsigned char*)tag + tag->size)
                    : workTop;
    return tag;
}

// Take a block of size bytes from any work area and put it on grpRoot's list.
// csize1 is the current unused tail's size. A leftover at least that big
// becomes the new tail (the old tail goes back as a free block); a smaller one
// is split off as a free block if it is worth it.
sceDmaTag* ccDrawPacket::SearchFreeWork(int size, ccDrawPacketTag*& grpRoot, int csize1)
{
    ccDrawPacket* now;
    ccDrawPacketTag* tag;
    unsigned char* cadrs1;
    unsigned char* cadrs2;
    int csize2;

    for (now = root; now; now = now->next) {
        tag = now->GetFreeWork(size + sizeof(ccDrawPacketTag), grpRoot);
        if (tag) {
            tag->grpRootPtr = &grpRoot;
            tag->next = grpRoot;
            grpRoot = tag;
            size += sizeof(ccDrawPacketTag);
            csize1 += sizeof(ccDrawPacketTag);
            cadrs1 = checkAdrs;
            cadrs2 = (unsigned char*)tag + size;
            csize2 = tag->size - size;
            if (csize2 < csize1) {
                if (csize2 > sizeof(ccDrawPacketTag) * 2) {
                    tag->size = size;
                    ((ccDrawPacketTag*)cadrs2)->size = csize2;
                    ((ccDrawPacketTag*)cadrs2)->grpRootPtr = 0;
                }
            } else {
                checkAdrs = cadrs2;
                checkSize = csize2 - sizeof(ccDrawPacketTag);
                checkRoot = &grpRoot;
                checkTag = tag;
                if (csize1 != sizeof(ccDrawPacketTag)) {
                    ((ccDrawPacketTag*)cadrs1)->size = csize1;
                    ((ccDrawPacketTag*)cadrs1)->grpRootPtr = 0;
                }
            }
            return (sceDmaTag*)(tag + 1);
        }
    }
    return 0;
}

ccDrawPacketCtrl::ccDrawPacketCtrl()
{
    grp[0].grpRoot = 0;
    grp[0].dtag0 = 0;
    grp[0].dtag1 = 0;
    grp[1].grpRoot = 0;
    grp[1].dtag0 = 0;
    grp[1].dtag1 = 0;
    useGrp = &grp[0];
    drawGrp = &grp[1];
}

// Get size bytes for the group being built: from the unused tail when it is
// big enough, otherwise from a fresh block.
inline void* GetWorkSub(int size, ccDrawPacketTag*& grpRoot, int csize)
{
    if (csize == 0 || csize < size) {
        return ccDrawPacket::SearchFreeWork(size, grpRoot, csize);
    }
    if (ccDrawPacket::checkRoot != &grpRoot) {
        // The tail belongs to another group: split it off as a block of its own.
        ccDrawPacketTag* ctag;
        ccDrawPacketTag* tag;
        unsigned char* next;

        size += sizeof(ccDrawPacketTag);
        ctag = ccDrawPacket::checkTag;
        tag = (ccDrawPacketTag*)ccDrawPacket::checkAdrs;
        csize += sizeof(ccDrawPacketTag);
        ctag->size = (unsigned char*)tag - (unsigned char*)ctag;
        next = (unsigned char*)tag + size;
        tag->size = csize;
        csize -= size;
        tag->grpRootPtr = &grpRoot;
        tag->next = grpRoot;
        grpRoot = tag;
        if (csize <= sizeof(ccDrawPacketTag) * 2) {
            ccDrawPacket::checkSize = 0;
        } else {
            ccDrawPacket::checkAdrs = next;
            ccDrawPacket::checkSize = csize - sizeof(ccDrawPacketTag);
            ccDrawPacket::checkRoot = &grpRoot;
            ccDrawPacket::checkTag = tag;
        }
        return tag + 1;
    } else {
        unsigned char* adrs = ccDrawPacket::checkAdrs;

        ccDrawPacket::checkSize = csize - size;
        ccDrawPacket::checkAdrs = adrs + size;
        return adrs;
    }
}

void* ccDrawPacketCtrl::GetWork(int size)
{
    return GetWorkSub(size, useGrp->grpRoot, ccDrawPacket::checkSize);
}
