#ifndef STREAM_H
#define STREAM_H

#include "msl_vector.h"
#include "source/strtbl.h"
#include "system/ringbuff.h"
#include "system/sysmem.h"
#include "system/thread.h"
#include "system/ungzip.h"

class ccStream;
class ccStreamLoadPlay;

extern ccStreamLoadPlay* strPtr;

int ccGetStreamCode();
void ccThExecuteStream(ccTscb* tsm);
ccStream* ccGetStreamAdrs();

class ccStreamLoadTbl {
public:
    /* 0x00 */ char* name = nullptr;
    /* 0x04 */ ccStream* adrs = nullptr;
    /* 0x08 */ signed short type = 0;
    /* 0x0A */ signed short flag = 0;
    /* 0x0C */ unsigned int gzip = 0;
    /* 0x10 */ int ofs = 0;
    /* 0x14 */ int size = 0;

    int GetType() const
    {
        return type;
    }
}; /* size 0x18 */
static_assert(sizeof(ccStreamLoadTbl) == 0x18);

class ccStreamLoadOnmTbl {
public:
    /* 0x00 */ int* param = nullptr;
    /* 0x04 */ STREAMDATA* sd = nullptr;
    /* 0x08 */ ccRingBufferTh* rb0 = nullptr;
    /* 0x0C */ ccStreamReader* rb1 = nullptr;
    /* 0x10 */ ccUngzip* ungzip = nullptr;
    /* 0x14 */ ccTscb* ungzipTscb = nullptr;
    /* 0x18 */ void* buff = nullptr;
    /* 0x1C */ unsigned char rend = 0;
    /* 0x1D */ unsigned char gend = 0;
    /* 0x20 */ ccStream* ccs = nullptr;
}; /* size 0x24 */
static_assert(sizeof(ccStreamLoadOnmTbl) == 0x24);

class ccStreamLoadPlay {
public:
    ccStreamReader reader;
    std::vector<ccStreamLoadTbl> ccsTbl;
    signed short ccsNum;
    signed short readNum;
    signed short sceneNum;
    signed short decodeNum;
    void* adrs;
    int blocksize;
    signed short blocknum;
    signed short hsync;
    signed short pri;
    unsigned char exitScene;
    unsigned char flag;
    ccTscb* tsm0;
    ccTscb* tsm1;
    ccStream* ccs0;
    std::vector<ccStreamLoadOnmTbl*> onmTbl;
    int onmNum;
    STREAMDATA* sd;
    std::vector<STREAMDATA> ccsPreRead;
    int fd;
    unsigned int binOfs;
    int skip;
    unsigned int frameStart;
    int strcode;
    unsigned char pauseFlag;
    unsigned char canselFlag;
    unsigned char readFlag;
    unsigned char readStop;
    unsigned char testFlag;
    unsigned char stPause;
    signed char gateHackTown;
    std::vector<unsigned int> fileSize;
    ccTscb* tsm2;
    ccStreamReader reader2;
    void* adrs2;
    ccUngzip ungzip;

    ccStreamLoadPlay();

    ~ccStreamLoadPlay()
    {
        if (tsm0) {
            ccDeleteThread(tsm0);
        }

        if (tsm1) {
            ccDeleteThread(tsm1);
        }

        if (flag) {
            ccFree(adrs);
            ccFree(adrs2);
        }
    }

    void WaitEnd();
    void ResetPause();
    ccStream* CheckPause();
    void PrtBlock(int, int);
    void ExitScene();
    void ReadThread(ccTscb* tsm);
    void GzipDecodeThread(ccTscb* tsm);
    void DecodeThread(ccTscb* tsm);
    void RequestStrPlay(int param);
    void searchPreLoad();
    void ccLoadStreamOnMem(STREAMDATA* sd, int* param);
    void RequestStrPlayGH(int nowArea, int afterArea);

    int IsAllEnd() const
    {
        return readNum == ccsNum && decodeNum == ccsNum ? 1 : 0;
    }

    void AddStream(STREAMDATA* d);
    void ClearStream();

    static void SetName(ccTscb* t, char* n)
    {
        t->name = n;
    }

    void StartThreads();
};

void ccRequestLoadStream(int code);
void ccRequestLoadStreamGateHack(int code, int nowArea, int afterArea);
unsigned int ccGetStreamFrame();
signed short ccGetStreamNum();

ccStreamLoadPlay* ccStreamInit(int code);

#endif
