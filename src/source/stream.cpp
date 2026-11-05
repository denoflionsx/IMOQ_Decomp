// D:\usr\RpgUS\prog\source\stream.cpp
// Streamed scene playback: the threads that read, unpack and decode a list of
// CCS streams from the disc, and the requests that start them.

#include "cchalt.h"
#include "string.h"
#include "source/ccSaveData.h"
#include "source/desktop.h"
#include "source/mother.h"
#include "source/sndlib.h"
#include "source/stream.h"
#include "system/cdvd.h"
#include "system/libcc3d.h"
#include "system/libccs.h"
#include "system/ringbuff.h"
#include "system/syslayer.h"
#include "system/syslayer_ctor.h"
#include "system/syspcm.h"
#include "system/system.h"
#include "system/thread.h"
#include "system/ungzip.h"

class STREAMDATA {  // size 0x14
public:
    /* 0x00 */ char* name;
    /* 0x04 */ int ofs;
    /* 0x08 */ int size;
    /* 0x0C */ signed short type;
    /* 0x0E */ signed short flag;
    /* 0x10 */ unsigned int gzip;
};
typedef char check_size_STREAMDATA[sizeof(STREAMDATA) == 0x14 ? 1 : -1];

class ccStreamLoadTbl {  // size 0x18
public:
    /* 0x00 */ char* name;
    /* 0x04 */ ccStream* adrs;
    /* 0x08 */ signed short type;
    /* 0x0A */ signed short flag;
    /* 0x0C */ unsigned int gzip;
    /* 0x10 */ int ofs;
    /* 0x14 */ int size;
};
typedef char check_size_ccStreamLoadTbl[sizeof(ccStreamLoadTbl) == 0x18 ? 1 : -1];

class ccStreamLoadOnmTbl {  // size 0x24
public:
    /* 0x00 */ int* param;
    /* 0x04 */ STREAMDATA* sd;
    /* 0x08 */ ccRingBufferTh* rb0;
    /* 0x0C */ ccStreamReader* rb1;
    /* 0x10 */ ccUngzip* ungzip;
    /* 0x14 */ ccTscb* ungzipTscb;
    /* 0x18 */ void* buff;
    /* 0x1C */ unsigned char rend;
    /* 0x1D */ unsigned char gend;
    /* 0x20 */ ccStream* ccs;
};
typedef char check_size_ccStreamLoadOnmTbl[sizeof(ccStreamLoadOnmTbl) == 0x24 ? 1 : -1];

class ccGateHackOut {  // size 0x4
public:
    /* 0x00 */ signed short areaNum;
    /* 0x02 */ signed short tblNum;
};

static signed short ccCheckReadBlock();
static void ccReadThread(ccTscb* tsm);
static void ccGzipThread(ccTscb* tsm);
static void ccDecodeThread(ccTscb* tsm);
static void ccLoadStreamOnMemReadTh(ccTscb* tsm);
static void ccLoadStreamOnMemGzipTh(ccTscb* tsm);
class ccStreamLoadOnmTbl;
static void ccLoadStreamOnMemDelete(ccStreamLoadOnmTbl* onm);

class ccStreamLoadPlay {  // size 0x334
public:
    /* 0x000 */ ccStreamReader reader;
    /* 0x040 */ ccStreamLoadTbl ccsTbl[16];
    /* 0x1C0 */ signed short ccsNum;
    /* 0x1C2 */ signed short readNum;
    /* 0x1C4 */ signed short sceneNum;
    /* 0x1C6 */ signed short decodeNum;
    /* 0x1C8 */ void* adrs;
    /* 0x1CC */ int blocksize;
    /* 0x1D0 */ signed short blocknum;
    /* 0x1D2 */ signed short hsync;
    /* 0x1D4 */ signed short pri;
    /* 0x1D6 */ unsigned char exitScene;
    /* 0x1D7 */ unsigned char flag;
    /* 0x1D8 */ ccTscb* tsm0;
    /* 0x1DC */ ccTscb* tsm1;
    /* 0x1E0 */ ccStream* ccs0;
    /* 0x1E4 */ ccStreamLoadOnmTbl* onmTbl[4];
    /* 0x1F4 */ int onmNum;
    /* 0x1F8 */ STREAMDATA* sd;
    /* 0x1FC */ STREAMDATA ccsPreRead[4];
    /* 0x24C */ int fd;
    /* 0x250 */ unsigned int binOfs;
    /* 0x254 */ int skip;
    /* 0x258 */ unsigned int frameStart;
    /* 0x25C */ int strcode;
    /* 0x260 */ unsigned char pauseFlag;
    /* 0x261 */ unsigned char canselFlag;
    /* 0x262 */ unsigned char readFlag;
    /* 0x263 */ unsigned char readStop;
    /* 0x264 */ unsigned char testFlag;
    /* 0x265 */ unsigned char stPause;
    /* 0x266 */ signed char gateHackTown;
    /* 0x268 */ unsigned int fileSize[16];
    /* 0x2A8 */ ccTscb* tsm2;
    /* 0x2AC */ ccStreamReader reader2;
    /* 0x2EC */ void* adrs2;
    /* 0x2F0 */ ccUngzip ungzip;

    ccStreamLoadPlay();
    // Inline: the game has no out-of-line copy.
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

    // Inline helpers: the game repeats these bodies. The names are ours.
    int IsAllEnd()
    {
        return readNum == ccsNum && decodeNum == ccsNum ? 1 : 0;
    }
    void SetBuffers()
    {
        flag = 1;
        adrs = ccMemalignB(0x80, 0x20000);
        adrs2 = ccMemalignB(0x80, 0x20000);
        reader.SetStreamBuffer(adrs, 0x8000, 4, ccCheckReadBlock, 0);
        reader2.SetStreamBuffer(adrs2, 0x8000, 4, ccCheckReadBlock, 0);
    }
    void AddStream(STREAMDATA* d)
    {
        ccsTbl[ccsNum].adrs = 0;
        ccsTbl[ccsNum].name = d->name;
        ccsTbl[ccsNum].type = d->type;
        ccsTbl[ccsNum].flag = d->flag;
        ccsTbl[ccsNum].gzip = d->gzip;
        ccsTbl[ccsNum].ofs = d->ofs;
        ccsTbl[ccsNum].size = d->size;
        ccsNum++;
        ccsTbl[ccsNum].name = 0;
        ccsTbl[ccsNum].type = 0;
        ccsTbl[ccsNum].flag = 0;
        ccsTbl[ccsNum].gzip = 0;
        ccsTbl[ccsNum].ofs = 0;
        ccsTbl[ccsNum].size = 0;
    }
    static void SetName(ccTscb* t, char* n)
    {
        t->name = n;
    }
    void StartThreads();
    void DeleteStreams()
    {
        int i;

        for (i = 0; i < ccsNum; i++) {
            if (ccsTbl[i].type == -1) {
                delete ccsTbl[i].adrs;
            }
        }
        for (i = 0; i < onmNum; i++) {
            if (onmTbl[i]) {
                ccLoadStreamOnMemDelete(onmTbl[i]);
                delete onmTbl[i];
                onmTbl[i] = 0;
            }
        }
    }
};
typedef char check_size_ccStreamLoadPlay[sizeof(ccStreamLoadPlay) == 0x334 ? 1 : -1];

extern ccLayer* strEffLayer;
extern int eventMsg;
extern int strEffectStopFlag;
extern STREAMDATA str7000TblPre[];
extern STREAMDATA str7000TblTown[];
extern STREAMDATA str7000TblTownC[];
extern STREAMDATA str7000TblAfter[];
extern STREAMDATA* streamTbl[];
extern ccGateHackOut str7000Out[];
extern STREAMDATA str7000TblPreE[];
extern STREAMDATA str7000TblTownE[];
extern STREAMDATA str7000TblTownCE[];
extern STREAMDATA str7000TblAfterE[];
extern STREAMDATA* streamTblE[];

ccStreamLoadPlay* strPtr;
int streamEndFlag;

void ccThParticle(void*);
void ccThEffectStr(void*);
void ccInitStreamDemoThread();
void ccEndStreamDemoThread();
void ccSetStreamDemoThread(ccStream* s);
void ccSndStreamCtrl(int code, STREAMDATA* sd, int mode);
ccStreamLoadPlay* ccStreamInit(int code);

static signed short ccCheckReadBlock()
{
    return 0;
}

ccStreamLoadPlay::ccStreamLoadPlay()
{
    int i;

    decodeNum = 0;
    sceneNum = 0;
    readNum = 0;
    ccsNum = 0;
    blocksize = 0x8000;
    blocknum = 4;
    hsync = 200;
    adrs = 0;
    adrs2 = 0;
    pri = 23;
    exitScene = 0;
    tsm0 = 0;
    tsm1 = 0;
    tsm2 = 0;
    onmNum = 0;
    pauseFlag = 0;
    canselFlag = 0;
    readFlag = 0;
    readStop = 0;
    testFlag = 0;
    stPause = 0;
    gateHackTown = -1;
    frameStart = 0;
    for (i = 0; i < 16; i++) {
        ccsTbl[i].adrs = 0;
    }
    for (i = 0; i < 4; i++) {
        ccsTbl[i].adrs = 0;
    }
    for (i = 0; i < 16; i++) {
        fileSize[i] = 0;
    }
}

// Not in the game's text: it is only ever inlined, and its copy is dropped at
// link. Compiling it here puts its strings ahead of WaitEnd's table in .rodata.
void ccStreamLoadPlay::StartThreads()
{
    tsm0 = ccStartThread((void (*)(void*))ccReadThread, pri + 2, 0x800);
    SetName(tsm0, "Read");
    tsm0->param[0] = (int)this;
    tsm0->param[1] = 0;
    tsm2 = ccStartThread((void (*)(void*))ccGzipThread, pri + 3, 0x10000);
    SetName(tsm2, "Gzip");
    tsm2->param[0] = (int)this;
    tsm1 = ccStartThread((void (*)(void*))ccDecodeThread, pri + 4, 0x1000);
    SetName(tsm1, "Decode");
    tsm1->param[0] = (int)this;
    tsm1->param[1] = 0;
}

void ccStreamLoadPlay::WaitEnd()
{
    static const signed short spdTbl[4] = { 0x100, 0x200, 0x300, 0x400 };
    static signed short spdNum;
    static signed char init __attribute__((aligned(4)));
    int f;

    while (!IsAllEnd()) {
        if (game->status == 7) {
            if ((ccSys->pad[0].push & 0x20) && frameStart == 1) {
                goto cancel;
            }
            if (!init) {
                spdNum = 0;
                init = 1;
            }
            if (ccSys->pad[0].push & 0x10) {
                if ((unsigned int)++spdNum >= 4) {
                    spdNum = 0;
                }
                ccsTbl[readNum].adrs->frameSpd = spdTbl[spdNum];
            }
        } else if (game->status == 2 && DESKTOP_FLG == 1) {
            if ((ccSys->pad[0].push & saveData->assignPADcancel) && frameStart == 1) {
                goto cancel;
            }
        } else if (CheckPause()) {
            while (ccsTbl[readNum].flag & 0x20) {
                ccBreathThread(1);
            }
            goto cancel;
        } else {
            f = ccsTbl[decodeNum].flag;
            if (!(f & 0x80) && frameStart == 1) {
                if ((~f & 0x40) && (ccSys->pad[0].push & saveData->assignPADcancel)) {
                    goto cancel;
                }
                if ((f & 0x40) && (ccSys->pad[0].push & 0x800)) {
                    goto cancel;
                }
            }
        }
        goto next;
cancel:
        canselFlag = 1;
        if (decodeNum == readNum) {
            ResetPause();
        }
        ExitScene();
        eventMsg = -1;
        strEffectStopFlag = 1;
next:
        PrtBlock(5, 6);
        ccBreathThread(1);
    }
}

void ccStreamLoadPlay::ResetPause()
{
    ccsTbl[readNum].flag = (int)ccsTbl[readNum].flag & -0x21;
}

ccStream* ccStreamLoadPlay::CheckPause()
{
    if ((ccsTbl[readNum].flag & 0x20) && readNum == sceneNum) {
        return ccsTbl[sceneNum].adrs;
    }
    return 0;
}

void ccStreamLoadPlay::PrtBlock(int, int)
{
}

void ccStreamLoadPlay::ExitScene()
{
    if (ccsTbl[sceneNum].type == -2) {
        exitScene = 1;
    }
    exitScene = 1;
}

static void ccReadThread(ccTscb* tsm)
{
    ((ccStreamLoadPlay*)tsm->param[0])->ReadThread(tsm);
}

void ccStreamLoadPlay::ReadThread(ccTscb* tsm)
{
    int loopNum;
    int rest;
    char* readBuff;
    int filesize;
    unsigned int sect;
    unsigned int lsn;
    ccStreamReader* rp;
    char* radrs;
    unsigned int rsize;

    while (readNum < ccsNum) {
        tsm->mask = tsm->mask & ~4U;
        if (ccsTbl[readNum].flag & 1) {
            ccsTbl[readNum].flag |= 0x20;
            while (ccsTbl[readNum].flag & 0x20) {
                tsm->Breath(1);
            }
        }
        tsm->mask |= 4;
        if (ccsTbl[readNum].type == -2) {
            readNum++;
            continue;
        }
        if (!saveData->parodyFlag) {
            if (!saveData->voice) {
                lsn = ccCd->fpStream[sd->type].lsn + ((binOfs + 0x7FF) >> 11);
            } else {
                lsn = ccCd->fpStreamP[sd->type].lsn + ((binOfs + 0x7FF) >> 11);
            }
        } else {
            lsn = ccCd->fpStreamP[sd->type].lsn + ((binOfs + 0x7FF) >> 11);
        }
        lsn += (ccsTbl[readNum].ofs + 0x7FF) / 0x800;
        ccCd->StStart(lsn);
        if (ccsTbl[readNum].gzip) {
            rp = &reader2;
        } else {
            rp = &reader;
        }
        rest = ccsTbl[readNum].size;
        fileSize[readNum] = rest;
        while (rest) {
            if (rp->CheckCancelWriteBlock()) {
                break;
            }
            rsize = rp->CheckWriteBlock(&radrs);
            if (rsize) {
                if (blocksize != rsize) {
                    ccHalt();
                }
                rsize = rsize < rest ? rsize : rest;
                sect = (rsize + 0x7FF) >> 11;
                if (!testFlag) {
                    ccCd->Read2(lsn, sect, radrs);
                } else {
                    ccCd->ReadSt(sect, radrs);
                }
                rp->SetWriteBlock(rsize);
                rest -= rsize;
            }
        }
        rp->EndWriteBlock();
        readNum++;
        if (testFlag) {
            sceCdStStop();
        }
    }
    if (testFlag) {
        sceCdStStop();
    }
    tsm->mask = tsm->mask & ~4U;
    rp->EndWriteBlock();
    tsm->param[1] = 1;
    while (1) {
        tsm->Breath(1);
    }
}

static void ccGzipThread(ccTscb* tsm)
{
    ((ccStreamLoadPlay*)tsm->param[0])->GzipDecodeThread(tsm);
}

void ccStreamLoadPlay::GzipDecodeThread(ccTscb* tsm)
{
    int rnum;
    int rest;

    rnum = 0;
    ungzip.SetBuffer(&reader2, &reader);
    while (rnum < ccsNum) {
        if (ccsTbl[rnum].type == -2) {
            rnum++;
            continue;
        }
        if (!ccsTbl[rnum].gzip) {
            rnum++;
            continue;
        }
        while (!fileSize[rnum]) {
            tsm->Breath(1);
        }
        ungzip.Decode(fileSize[rnum]);
        rnum++;
    }
    ccDeleteThread(tsm);
    tsm->Breath(1);
}

static void ccDecodeThread(ccTscb* tsm)
{
    ((ccStreamLoadPlay*)tsm->param[0])->DecodeThread(tsm);
}

void ccStreamLoadPlay::DecodeThread(ccTscb* tsm)
{
    int i;
    int onmem;
    int t;
    unsigned int sceneFlag;
    char name[32];
    ccStream* ccsadrs;

    tsm->mask |= 0x10;
    onmem = 0;
    sceneFlag = 0;
    ccInitStreamDemoThread();
    while (decodeNum < ccsNum) {
        if (ccsTbl[decodeNum].type != -2) {
            ccsTbl[decodeNum].adrs = new ccStream(&reader);
            tsm->mask |= 4;
            ccsTbl[decodeNum].adrs->DecodeSetup();
            tsm->mask = tsm->mask & ~4U;
            if (onmem) {
                while (!exitScene && !(ccsTbl[sceneNum].adrs->state & 0x20)) {
                    tsm->Breath(1);
                }
            }
            onmem = 0;
        } else {
            strcpy((char*)name, ccsTbl[decodeNum].name);
            ccsTbl[decodeNum].adrs = ccStream::GetCCSAdrs(name);
            onmem = 1;
            if (gateHackTown != -1) {
                ccLoadStreamOnMemDelete(onmTbl[gateHackTown]);
                delete onmTbl[gateHackTown];
                onmTbl[gateHackTown] = 0;
            }
        }
        if (exitScene) {
            frameStart = 0;
            ccEndStreamDemoThread();
            ccsTbl[sceneNum].adrs->EndScene();
        } else if (sceneFlag & 4) {
            frameStart = 0;
            ccEndStreamDemoThread();
            ccsTbl[sceneNum].adrs->EndScene();
            while (!(ccsTbl[sceneNum].adrs->state & 0x20)) {
                tsm->Breath(1);
            }
        }
        sceneFlag = !ccsTbl[decodeNum].type || decodeNum + 1 >= ccsNum ? 0 : 4;
        ccsTbl[decodeNum].adrs->InitScene(&sysLayer, 0);
        ccsTbl[decodeNum].adrs->PlayScene(pri + 1, 0, sceneFlag);
        ccSetStreamDemoThread(ccsTbl[decodeNum].adrs);
        sceneNum = decodeNum;
        exitScene = 0;
        ccDrawEnv::active = ccsTbl[decodeNum].adrs->drawEnv;
        frameStart = 1;
        pauseFlag = 0;
        canselFlag = 0;
        ccsadrs = ccsTbl[decodeNum].adrs;
        while (!(ccsadrs->state & 0x20)) {
            if ((sceneFlag & 4) && (ccsadrs->state & 0x10)) {
                ccsadrs->reader->EndReadBlock();
                goto clean;
            }
            if ((ccsTbl[decodeNum].type == -2 && pauseFlag) || canselFlag) {
                ccsadrs->EndScene();
                while (!(ccsadrs->state & 0x20)) {
                    tsm->Breath(1);
                }
                ccsadrs->reader->CancelReadBlock();
                break;
            }
            tsm->Breath(1);
        }
        frameStart = 0;
        ccsadrs->reader->EndReadBlock();
        ccEndStreamDemoThread();
clean:
        for (i = 0; i <= decodeNum; i++) {
            t = ccsTbl[i].type;
            if (!t) {
                delete ccsTbl[i].adrs;
                ccsTbl[i].type = -3;
            } else if (t > 0) {
                ccsTbl[i].type = t - 1;
            }
        }
        canselFlag = 0;
        decodeNum++;
    }
    tsm->Breath(1);
    tsm->param[1] = 1;
    while (1) {
        tsm->Breath(1);
    }
}

void ccRequestLoadStream(int code)
{
    ccStreamLoadPlay* slp;

    ccPcmSound::active->Open();
    strPtr = 0;
    slp = ccStreamInit(code);
    ccSndStreamCtrl(code, slp->sd, 0);
    slp->RequestStrPlay(0);
    ccSndStreamCtrl(code, slp->sd, 1);
    ccSnd->strSeEnd();
    ccPcmSound::active->Close();
    ccBreathThread(1);
    delete slp;
    strPtr = 0;
}

ccStreamLoadPlay* ccStreamInit(int code)
{
    STREAMDATA* sdata;

    ccCd->cdMode.spindlctrl = 0;
    if (!saveData->parodyFlag) {
        if (!saveData->voice) {
            sdata = streamTbl[code];
        } else {
            sdata = streamTblE[code];
        }
    }
    ccSnd->strSeInit(code);
    strPtr = new ccStreamLoadPlay;
    strPtr->sd = sdata;
    streamEndFlag = 1;
    strPtr->testFlag = 1;
    ccCd->StInit();
    return strPtr;
}

void ccStreamLoadPlay::RequestStrPlay(int param)
{
    int i;
    STREAMDATA* strtbl;
    ccTscb* effTscb1;
    ccTscb* effTscb2;
    ccLayer* saveLayer;
    ccDrawEnv* saveDrawEnv;

    skip = param;
    SetBuffers();
    searchPreLoad();
    strtbl = sd + 1;
    while (strtbl->name) {
        if (strtbl->flag == 2) {
            strtbl += skip;
            AddStream(strtbl);
            strtbl++;
            while (strtbl->flag == 4) {
                strtbl++;
            }
        } else if (strtbl->flag != 0x10) {
            AddStream(strtbl);
            strtbl++;
        } else {
            strtbl++;
        }
    }
    strEffLayer = new ccLayer(20, sysLayer.view);
    effTscb1 = ccStartThread(ccThEffectStr, 0x50, 0x1000);
    effTscb2 = ccStartThread(ccThParticle, 0x62, 0x800);
    effTscb2->param[0] = 1;
    saveLayer = ccLayer::active;
    saveDrawEnv = ccDrawEnv::active;
    StartThreads();
    WaitEnd();
    if (effTscb1) {
        ccDeleteThread(effTscb1);
    }
    if (effTscb2) {
        ccDeleteThread(effTscb2);
    }
    while (!tsm1->param[1]) {
        ccBreathThread(1);
    }
    ccLayer::active = saveLayer;
    ccDrawEnv::active = saveDrawEnv;
    DeleteStreams();
    do {
        ccBreathThread(1);
    } while (!tsm0->param[1] || !tsm1->param[1]);
    if (strEffLayer) {
        delete strEffLayer;
        strEffLayer = 0;
    }
    streamEndFlag = 0;
}

void ccStreamLoadPlay::searchPreLoad()
{
    int* param;
    STREAMDATA* data;

    binOfs = sd->ofs;
    param = (int*)&binOfs;
    for (data = sd + 1; data->name; data++) {
        if (data->type == -2) {
            ccLoadStreamOnMem(data, param);
        }
    }
    for (data = sd + 1; data->name; data++) {
        if (data->flag == 0x10) {
            ccLoadStreamOnMem(data, param);
        }
    }
}

static inline unsigned int MinU(unsigned int a, unsigned int b)
{
    if (a < b) {
        return a;
    }
    return b;
}

static void ccLoadStreamOnMemReadTh(ccTscb* tsm)
{
    ccStreamLoadOnmTbl* onm;
    STREAMDATA* sdata;
    int* param;
    unsigned int sect;
    unsigned int lsn;
    unsigned int rest;
    ccRingBufferTh* rp;
    unsigned int blocksize;
    char* radrs;
    unsigned int rsize;

    onm = (ccStreamLoadOnmTbl*)tsm->param[0];
    sdata = onm->sd;
    param = onm->param;
    if (sdata->gzip) {
        rp = onm->rb0;
    } else {
        rp = onm->rb1;
    }
    tsm->mask |= 4;
    tsm->name = "StreamRead";
    blocksize = rp->blockSize;
    if (!saveData->parodyFlag) {
        if (!saveData->voice) {
            lsn = ccCd->fpStream[strPtr->sd->type].lsn + (*param + 0x7FF) / 0x800;
        } else {
            lsn = ccCd->fpStreamP[strPtr->sd->type].lsn + (*param + 0x7FF) / 0x800;
        }
    } else {
        lsn = ccCd->fpStreamP[strPtr->sd->type].lsn + (*param + 0x7FF) / 0x800;
    }
    lsn += (sdata->ofs + 0x7FF) / 0x800;
    ccCd->StStart(lsn);
    rest = sdata->size;
    while (rest) {
        rsize = rp->CheckWriteBlock(&radrs);
        if (rsize) {
            if (blocksize != rsize) {
                ccHalt();
            }
            rsize = MinU(rsize, rest);
            ccCd->ReadSt((rsize + 0x7FF) >> 11, radrs);
            rp->SetWriteBlock(rsize);
            rest -= rsize;
        }
    }
    rp->EndWriteBlock();
    sceCdStStop();
    onm->rend = 1;
    while (1) {
        tsm->Breath(1);
    }
}

static void ccLoadStreamOnMemGzipTh(ccTscb* tsm)
{
    ccStreamLoadOnmTbl* onm;

    onm = (ccStreamLoadOnmTbl*)tsm->param[0];
    tsm->mask |= 4;
    tsm->name = "StreamGzip";
    onm->ungzip->Decode(0);
    onm->gend = 1;
    while (1) {
        tsm->Breath(1);
    }
}

static void ccLoadStreamOnMemDelete(ccStreamLoadOnmTbl* onm)
{
    if (onm) {
        if (onm->ccs) {
            delete onm->ccs;
        }
        if (onm->rb0) {
            delete onm->rb0;
        }
        if (onm->rb1) {
            delete onm->rb1;
        }
        if (onm->ungzip) {
            delete onm->ungzip;
        }
        if (onm->ungzipTscb) {
            ccDeleteThread(onm->ungzipTscb);
        }
        if (onm->buff) {
            ccFree(onm->buff);
        }
        onm->rb0 = 0;
        onm->rb0 = 0;
        onm->ungzip = 0;
        onm->ungzipTscb = 0;
        onm->rend = 0;
        onm->gend = 0;
    }
}

void ccStreamLoadPlay::ccLoadStreamOnMem(STREAMDATA* sd, int* param)
{
    ccTscb* tsm1;
    ccTscb* tsm2;
    unsigned int buffsize;
    unsigned int buffnum;
    unsigned int blnum;
    unsigned int bsize;
    ccStreamLoadOnmTbl* onm;

    buffsize = 0x8000;
    buffnum = 4;
    if (onmNum > 4) {
        ccHalt();
    }
    blnum = ((unsigned int)sd->size + 0x7FFF) >> 15;
    bsize = blnum << 15;
    onm = new ccStreamLoadOnmTbl;
    onm->param = param;
    onm->sd = sd;
    onm->rend = 0;
    onm->rb0 = 0;
    onm->rb1 = 0;
    onm->ungzip = 0;
    onm->ungzipTscb = 0;
    onm->ccs = 0;
    onmTbl[onmNum++] = onm;
    if (sd->gzip) {
        if (sd->type == -2) {
            blnum = (sd->gzip + 0x7FFF) >> 15;
            bsize = blnum << 15;
            onm->buff = ccMemalignB(0x80, bsize);
            onm->rb0 = new ccRingBufferTh;
            onm->rb1 = new ccStreamReader;
            onm->rb0->OpenBuffer(buffsize, buffnum);
            onm->rb1->OpenBufferData(onm->buff, bsize, 0x8000U);
        } else {
            onm->buff = ccMemalignB(0x80, 0x20000);
            onm->rb0 = new ccRingBufferTh;
            onm->rb1 = new ccStreamReader;
            onm->rb0->OpenBuffer(onm->buff, buffsize, buffnum);
            onm->rb1->OpenBuffer(buffsize, buffnum);
        }
        onm->ungzip = new ccUngzip;
        onm->ungzip->SetBuffer(onm->rb0, onm->rb1);
        tsm1 = ccStartThread((void (*)(void*))ccLoadStreamOnMemGzipTh, 0x11, 0x10000);
        tsm1->param[0] = (int)onm;
        onm->ungzipTscb = tsm1;
    } else {
        onm->buff = ccMemalignB(0x80, bsize);
        onm->rb1 = new ccStreamReader;
        onm->rb1->OpenBufferData(onm->buff, bsize, 0x8000U);
    }
    tsm2 = ccStartThread((void (*)(void*))ccLoadStreamOnMemReadTh, 0x10, 0x1000);
    tsm2->param[0] = (int)onm;
    ccBreathThread(1);
    onm->ccs = new ccStream(onm->rb1);
    onm->ccs->DecodeSetup();
    while (!onm->rend) {
        ccBreathThread(1);
    }
    ccDeleteThread(tsm2);
    if (sd->type != -2) {
        ccFree(onm->buff);
        delete onm->rb1;
        onm->buff = 0;
        onm->rb1 = 0;
        if (sd->gzip) {
            while (!onm->gend) {
                ccBreathThread(1);
            }
            ccDeleteThread(onm->ungzipTscb);
            delete onm->ungzip;
            delete onm->rb0;
            onm->ungzipTscb = 0;
            onm->ungzip = 0;
            onm->rb0 = 0;
        }
    }
}

void ccRequestLoadStreamGateHack(int code, int nowArea, int afterArea)
{
    STREAMDATA* sdata;
    ccStreamLoadPlay* slp;

    ccPcmSound::active->Open();
    strPtr = 0;
    if (!saveData->voice) {
        sdata = streamTbl[code];
    } else {
        sdata = streamTblE[code];
    }
    ccSnd->strSeInit(code);
    strPtr = new ccStreamLoadPlay;
    strPtr->sd = sdata;
    streamEndFlag = 1;
    strPtr->testFlag = 1;
    ccCd->StInit();
    ccSndStreamCtrl(code, sdata, 0);
    strPtr->RequestStrPlayGH(nowArea, afterArea);
    ccSndStreamCtrl(code, sdata, 1);
    ccSnd->strSeEnd();
    ccPcmSound::active->Close();
    slp = strPtr;
    delete slp;
    strPtr = 0;
}

// The name is ours.
static inline STREAMDATA* GetAfterArea(int area)
{
    STREAMDATA* tbl;
    ccGateHackOut* outTbl;
    int offset;

    if (!saveData->voice) {
        tbl = str7000TblAfter;
    } else {
        tbl = str7000TblAfterE;
    }
    outTbl = str7000Out;
    while (1) {
        if (outTbl->areaNum < 0) {
            offset = 0;
            break;
        }
        if (outTbl->areaNum == area) {
            offset = outTbl->tblNum * 2;
            break;
        }
        outTbl++;
    }
    tbl += offset;
    return tbl;
}

void ccStreamLoadPlay::RequestStrPlayGH(int nowArea, int afterArea)
{
    int i;
    STREAMDATA* strtbl;
    STREAMDATA* nowtown;
    STREAMDATA* afterEventArea;
    STREAMDATA* data;
    ccTscb* tsm01;
    ccLayer* saveLayer;
    ccDrawEnv* saveDrawEnv;

    SetBuffers();
    if (nowArea < 0) {
        nowArea = 0;
    }
    if (!saveData->voice) {
        nowtown = str7000TblPre;
    } else {
        nowtown = str7000TblPreE;
    }
    ccsPreRead[0] = *nowtown;
    if (!saveData->crisis) {
        if (!saveData->voice) {
            nowtown = &str7000TblTown[nowArea * 2];
        } else {
            nowtown = &str7000TblTownE[nowArea * 2];
        }
    } else {
        if (!saveData->voice) {
            nowtown = &str7000TblTownC[nowArea * 2];
        } else {
            nowtown = &str7000TblTownCE[nowArea * 2];
        }
    }
    ccsPreRead[1] = *nowtown;
    strPtr->gateHackTown = 1;
    AddStream(nowtown + 1);
    afterEventArea = GetAfterArea(afterArea);
    ccsPreRead[2] = *afterEventArea;
    ccsPreRead[3].name = 0;
    tsm01 = ccCheckThreadMoving(GetThreadId());
    tsm01->mask |= 0x10;
    data = ccsPreRead;
    binOfs = sd->ofs;
    while (data->name) {
        ccLoadStreamOnMem(data, (int*)&binOfs);
        data++;
    }
    searchPreLoad();
    tsm01->mask = tsm01->mask & ~0x10U;
    for (strtbl = sd + 1; strtbl->name; strtbl++) {
        AddStream(strtbl);
    }
    AddStream(afterEventArea + 1);
    saveLayer = ccLayer::active;
    saveDrawEnv = ccDrawEnv::active;
    StartThreads();
    WaitEnd();
    while (!tsm1->param[1]) {
        ccBreathThread(1);
    }
    ccLayer::active = saveLayer;
    ccDrawEnv::active = saveDrawEnv;
    DeleteStreams();
    do {
        ccBreathThread(1);
    } while (!tsm0->param[1] || !tsm1->param[1]);
    if (testFlag) {
        sceCdStStop();
    }
    streamEndFlag = 0;
}

unsigned int ccGetStreamFrame()
{
    if (strPtr) {
        if (strPtr->frameStart) {
            return strPtr->ccsTbl[strPtr->decodeNum].adrs->frameNow;
        }
        return 0;
    }
    return 0;
}

signed short ccGetStreamNum()
{
    if (strPtr) {
        return strPtr->sceneNum;
    }
    return 0;
}

ccStream* ccGetStreamAdrs()
{
    ccStream* s;

    if (strPtr && streamEndFlag && (s = strPtr->ccsTbl[strPtr->decodeNum].adrs)) {
        return s;
    }
    return 0;
}

int ccGetStreamCode()
{
    if (strPtr) {
        return strPtr->strcode;
    }
    return -1;
}
