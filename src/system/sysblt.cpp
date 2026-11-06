#include "include_asm.h"
#include "eekernel.h"
#include "libgraph.h"
#include "system/sysblt.h"
#include "system/sysframe.h"
#include "system/system.h"

void ccBltData::Init(unsigned char type, unsigned char psm, unsigned short w, unsigned short h)
{
    unsigned short bw;

    bw = ccGetTexTransW(psm, w);
    this->type = type;
    dataSize = ccGetTexTransSize(psm, w, h);
    buffSize = ccGetTexBuffSizeSub(psm, w, h);
    dataAdrs = (u_long128*)_ccMalloc(0, dataSize << 4, 0, 0);
    flag = 0;
    dupFlag = 1;
    *(unsigned long*)&bitbltbuf = ((unsigned long)bw << 16) | ((unsigned long)psm << 24) | ((unsigned long)bw << 48) | ((unsigned long)psm << 56);
    *(unsigned long*)&trxreg = (unsigned long)w | ((unsigned long)h << 32);
}

void ccBltData::MakePacketLoadDataSub(ccLayer* layer, int num, _sceDmaTag* tag)
{
    int i;

    for (i = 0; i < num; i++) {
        this[i].MakePacketLoadDataSub(layer, tag);
    }
}

INCLUDE_ASM("asm/main/nonmatchings/system/system", MakePacketLoadDataSub__9ccBltDataFP7ccLayerP10_sceDmaTag);

void ccBltData::LoadData()
{
    sceGsLoadImage gsLdImage;

    sceGsSetDefLoadImage(&gsLdImage, bitbltbuf.DBP, bitbltbuf.DBW, bitbltbuf.DPSM, 0, 0, trxreg.RRW, trxreg.RRH);
    FlushCache(0);
    sceGsExecLoadImage(&gsLdImage, dataAdrs);
    sceGsSyncPath(0, 0);
}

void ccBltData::SetDataAdrs(u_long128* dataAdrs)
{
    if (dupFlag) {
        _ccFree(this->dataAdrs);
    }
    dupFlag = 0;
    this->dataAdrs = dataAdrs;
}

ccBltGrp::ccBltGrp()
{
    infoRoot = 0;
    infoEnd = 0;
}

ccBltGrp::~ccBltGrp()
{
    ccBltData* now;
    ccBltData* nxt;

    for (now = infoRoot; now; now = nxt) {
        nxt = now->next;
        delete now;
    }
}

void ccBltGrp::SetBuffAdrs(short adrs)
{
    ccBltData* now;

    for (now = infoRoot; now; now = now->next) {
        now->bitbltbuf.DBP = now->bitbltbuf.SBP = adrs;
        adrs += now->buffSize;
    }
}

void ccBltGrp::AddBltInfo(ccBltData* blt)
{
    if (!infoRoot) {
        infoRoot = blt;
    }
    else {
        infoEnd->next = blt;
    }
    infoEnd = blt;
    blt->next = 0;
}

INCLUDE_ASM("asm/main/nonmatchings/system/system", AddLoadImageDL__8ccBltGrpFP7ccLayer);
