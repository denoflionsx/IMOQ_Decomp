#line 2 "D:\\usr\\RpgUS\\prog\\system\\sysdl.cpp"
#include "system/sysdl.h"

ccDrawPacket* ccDrawPacket::root;
unsigned char* ccDrawPacket::checkAdrs;
int ccDrawPacket::checkSize;
ccDrawPacketTag* ccDrawPacket::checkTag;
ccDrawPacketTag** ccDrawPacket::checkRoot;
ccDrawPacketTag* ccDrawPacket::delGrpTbl[64];
unsigned short ccDrawPacket::delGrpNum;

void ccDrawPacket::Init(int size)
{
    ccDrawPacket* p;

    workTop = (ccDrawPacketTag*)ccMalloc(size);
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
    }
    else {
        next = root;
        root = this;
    }
}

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

inline void Unify(ccDrawPacket* p)
{
    ccDrawPacketTag* tag;
    ccDrawPacketTag* ntag;
    ccDrawPacketTag** use;
    ccDrawPacketTag** nuse;
    int f;

    tag = p->workTop;
    use = tag->grpRootPtr;
    for (ntag = (ccDrawPacketTag*)((unsigned char*)tag + tag->size); ntag != p->workEnd; ntag = (ccDrawPacketTag*)((unsigned char*)ntag + ntag->size)) {
        nuse = ntag->grpRootPtr;
        f = (spointer)use | (spointer)nuse;
        if (f == 0) {
            tag->size += ntag->size;
        }
        else {
            use = nuse;
            tag = ntag;
        }
    }
}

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
        i = checkSize + sizeof(ccDrawPacketTag);

        checkTag->size -= i;

        ntag = (ccDrawPacketTag*)checkAdrs;
        ntag->size = i;
        ntag->grpRootPtr = 0;
        checkSize = 0;

        checkTag = 0;
    }

    for (now = root; now; now = now->next) {
        Unify(now);
    }
}

ccDrawPacketTag* ccDrawPacket::GetFreeWork(int size, ccDrawPacketTag*& grpRoot)
{
    ccDrawPacketTag* ctag = checkTag;
    ccDrawPacketTag* tag;
    ccDrawPacketTag* stag;

    stag = searchTop;
    tag = stag;
    while (tag != workEnd) {
        if (tag->size > size && tag->grpRootPtr == 0 && tag != ctag) {
            goto found;
        }

        tag = (ccDrawPacketTag*)((unsigned char*)tag + tag->size);
    }

    tag = workTop;
    while (tag != stag) {
        if (tag->size > size && tag->grpRootPtr == 0 && tag != ctag) {
            goto found;
        }

        tag = (ccDrawPacketTag*)((unsigned char*)tag + tag->size);
    }

    return 0;

found:
    stag = (ccDrawPacketTag*)((unsigned char*)tag + tag->size);
    searchTop = stag == workEnd ? stag : workTop;
    return tag;
}

// Reuses the largest unused tail; frees the smaller remainder
#line 418
INCLUDE_ASM("asm/main/nonmatchings/system/system", SearchFreeWork__12ccDrawPacketFiRP15ccDrawPacketTagi);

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

inline void* GetWorkSub(int size, ccDrawPacketTag*& grpRoot, int csize)
{
    if (csize == 0 || csize < size) {
        return ccDrawPacket::SearchFreeWork(size, grpRoot, csize);
    }

    if (ccDrawPacket::checkRoot != &grpRoot) {
        // Tail belongs to another group; split it off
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
        }
        else {
            ccDrawPacket::checkAdrs = next;
            ccDrawPacket::checkSize = csize - sizeof(ccDrawPacketTag);
            ccDrawPacket::checkTag = tag;
            ccDrawPacket::checkRoot = &grpRoot;
        }

        return tag + 1;
    }
    else {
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
