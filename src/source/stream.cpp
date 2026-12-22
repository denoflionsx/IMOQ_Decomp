#line 2 "D:\\usr\\RpgUS\\prog\\source\\stream.cpp"
#include "source/stream.h"
#include "cchalt.h"
#include "string.h"
#include "source/ccSaveData.h"
#include "source/desktop.h"
#include "source/mother.h"
#include "source/sndlib.h"
#include "source/strdemo.h"
#include "system/cdvd.h"
#include "system/libcc3d.h"
#include "system/libccs.h"
#include "system/ringbuff.h"
#include "system/syslayer.h"
#include "system/syspcm.h"
#include "system/system.h"
#include "system/thread.h"
#include "system/ungzip.h"
#include "source/effect.h"
#include "source/particle.h"

enum {
    StreamPauseRequested = 0x01,
    StreamScenePaused = 0x20,
};

static signed short ccCheckReadBlock();
static void ccReadThread(ccTscb* tsm);
static void ccGzipThread(ccTscb* tsm);
static void ccDecodeThread(ccTscb* tsm);
static void ccLoadStreamOnMemReadTh(ccTscb* tsm);
static void ccLoadStreamOnMemGzipTh(ccTscb* tsm);
static void ccLoadStreamOnMemDelete(ccStreamLoadOnmTbl* onm);

ccStreamLoadPlay* strPtr;
static int streamEndFlag;

static signed short ccCheckReadBlock()
{
    return 0;
}

ccStreamLoadPlay::ccStreamLoadPlay()
{
    decodeNum = 0;
    sceneNum = 0;
    readNum = 0;
    ccsNum = 0;
    blocksize = 0x8000;
    blocknum = 4;
    hsync = 200;

#ifndef VERSION_JP
    adrs = 0;
    adrs2 = 0;
#endif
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

    for (int i = 0; i < 16; i++) {
        ccsTbl[i].adrs = 0;
    }
    for (int i = 0; i < 4; i++) {
        ccsTbl[i].adrs = 0;
    }
    for (int i = 0; i < 16; i++) {
        fileSize[i] = 0;
    }
}

#if defined(VERSION_KR) || defined(VERSION_PAL)
// These were header inlines; retail calls both.
#pragma auto_inline off // FAKEMATCH: keeps 3.0b38 from inlining AddCCS into its callers
void ccStreamLoadPlay::AddCCS(STREAMDATA* data)
{
    ccsTbl[ccsNum].adrs = 0;
    ccsTbl[ccsNum].name = data->name;
    ccsTbl[ccsNum].type = data->type;
    ccsTbl[ccsNum].flag = data->flag;
    ccsTbl[ccsNum].gzip = data->gzip;
    ccsTbl[ccsNum].ofs = data->ofs;
    ccsTbl[ccsNum].size = data->size;
    ccsNum++;
    AddCCSEnd();
}

void ccStreamLoadPlay::AddCCSEnd()
{
    ccsTbl[ccsNum].name = 0;
    ccsTbl[ccsNum].type = 0;
    ccsTbl[ccsNum].flag = 0;
    ccsTbl[ccsNum].gzip = 0;
    ccsTbl[ccsNum].ofs = 0;
    ccsTbl[ccsNum].size = 0;
}
#pragma auto_inline reset
#endif

void ccStreamLoadPlay::StartThreads()
{
    tsm0 = ccStartThread((void (*)(void*))ccReadThread, pri + 2, 0x800);
    SetName(tsm0, "Read");
    tsm0->param[0] = (spointer)this;
    tsm0->param[1] = 0;
    tsm2 = ccStartThread((void (*)(void*))ccGzipThread, pri + 3, 0x10000);
    SetName(tsm2, "Gzip");
    tsm2->param[0] = (spointer)this;
    tsm1 = ccStartThread((void (*)(void*))ccDecodeThread, pri + 4, 0x1000);
    SetName(tsm1, "Decode");
    tsm1->param[0] = (spointer)this;
    tsm1->param[1] = 0;
}

void ccStreamLoadPlay::WaitEnd()
{
#ifndef VERSION_JP
    static const signed short spdTbl[4] = { 0x100, 0x200, 0x300, 0x400 };
#endif

    while (!IsAllEnd()) {
        if (game->status == 7) {
            if ((ccSys->pad[0].push & SCE_PADRright) && frameStart == 1) {
                goto cancel;
            }

#ifndef VERSION_JP
            static signed short spdNum = 0;
            if (ccSys->pad[0].push & SCE_PADRup) {
                if ((unsigned int)++spdNum >= 4) {
                    spdNum = 0;
                }
                ccsTbl[readNum].adrs->frameSpd = spdTbl[spdNum];
            }
#endif
        }

        else if (game->status == 2 && DESKTOP_FLG == 1) {
            if ((ccSys->pad[0].push & saveData->assignPADcancel) && frameStart == 1) {
                goto cancel;
            }
        }

        else if (CheckPause()) {
            while (ccsTbl[readNum].flag & StreamScenePaused) {
                ccBreathThread(1);
            }
            goto cancel;
        }
        else {
            if (!(ccsTbl[decodeNum].flag & 0x80) && frameStart == 1) {
                if (((~ccsTbl[decodeNum].flag & 0x40) && (ccSys->pad[0].push & saveData->assignPADcancel))
                    || ((ccsTbl[decodeNum].flag & 0x40) && (ccSys->pad[0].push & SCE_PADstart))) {
                    goto cancel;
                }
            }
        }
        goto next;
    cancel:
        canselFlag = 1;
#ifdef VERSION_JP
        ResetPause();
#else
        if (decodeNum == readNum) {
            ResetPause();
        }
#endif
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
    ccsTbl[readNum].flag &= ~StreamScenePaused;
}

ccStream* ccStreamLoadPlay::CheckPause()
{
    if (ccsTbl[readNum].flag & StreamScenePaused) {
        if (readNum == sceneNum) {
            return ccsTbl[sceneNum].adrs;
        }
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

        if (ccsTbl[readNum].flag & StreamPauseRequested) {
            ccsTbl[readNum].flag |= StreamScenePaused;
            while (ccsTbl[readNum].flag & StreamScenePaused) {
                tsm->Breath(1);
            }
        }

        tsm->mask |= 4;

        if (ccsTbl[readNum].type == -2) {
            readNum++;
            continue;
        }

#ifdef VERSION_JP
        if (!saveData->parodyFlag) {
            lsn = ccCd->fpStream[sd->type].lsn + ((binOfs + 0x7FF) >> 11);
        }
        else {
            lsn = ccCd->fpStreamP[sd->type].lsn + ((binOfs + 0x7FF) >> 11);
        }
#elif defined(VERSION_PAL)
        lsn = ccCd->fpStream[sd->type].lsn + ((binOfs + 0x7FF) >> 11);
#else
        if (!saveData->parodyFlag) {
            // Both KR voice settings use English files.
            if (!saveData->voice) {
#ifdef VERSION_KR
                lsn = ccCd->fpStreamP[sd->type].lsn + ((binOfs + 0x7FF) >> 11);
#else
                lsn = ccCd->fpStream[sd->type].lsn + ((binOfs + 0x7FF) >> 11);
#endif
            }
            else {
                lsn = ccCd->fpStreamP[sd->type].lsn + ((binOfs + 0x7FF) >> 11);
            }
        }
        else {
            lsn = ccCd->fpStreamP[sd->type].lsn + ((binOfs + 0x7FF) >> 11);
        }
#endif

        lsn += (ccsTbl[readNum].ofs + 0x7FF) / 0x800;

        ccCd->StStart(lsn);

        if (ccsTbl[readNum].gzip) {
            rp = &reader2;
        }
        else {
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
                }
                else {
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

        rest = fileSize[rnum];
        ungzip.Decode(rest);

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
    ccTscb* t;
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
        }
        else {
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
        }
        else if (sceneFlag & 4) {
            frameStart = 0;

            ccEndStreamDemoThread();
            ccsTbl[sceneNum].adrs->EndScene();
            while (!(ccsTbl[sceneNum].adrs->state & 0x20)) {
                tsm->Breath(1);
            }
        }

#if defined(VERSION_KR) || defined(VERSION_PAL)
        sceneFlag = ccsTbl[decodeNum].type == 0 || decodeNum + 1 >= ccsNum ? 0 : 4;
#else
        sceneFlag = !ccsTbl[decodeNum].type || decodeNum + 1 >= ccsNum ? 0 : 4;
#endif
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
            if (sceneFlag & 4) {
                if (ccsadrs->state & 0x10) {
                    ccsadrs->reader->EndReadBlock();
                    goto clean;
                }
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
            if (!ccsTbl[i].GetType()) {
                delete ccsTbl[i].adrs;
                ccsTbl[i].type = -3;
            }
            else if (ccsTbl[i].GetType() > 0) {
                ccsTbl[i].type = ccsTbl[i].GetType() - 1;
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

#if defined(VERSION_KR) || defined(VERSION_PAL)
    ccPcmSound::active->Open(saveData->voice);
#else
    ccPcmSound::active->Open();
#endif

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

#ifdef VERSION_JP
    if (!saveData->parodyFlag) {
        sdata = streamTbl[code];
    }
    else {
        sdata = streamTblp[code];
    }
#elif defined(VERSION_KR)
    if (!saveData->parodyFlag) {
        // A single stream table.
        if (!saveData->voice) {
            sdata = streamTblE[code];
        }
        else {
            sdata = streamTblE[code];
        }
    }
#elif defined(VERSION_PAL)
    sdata = streamTblE[code];
#else
    if (!saveData->parodyFlag) {
        if (!saveData->voice) {
            sdata = streamTbl[code];
        }
        else {
            sdata = streamTblE[code];
        }
    }
#endif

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
    flag = 1;
    adrs = ccMemalignB(0x80, 0x20000);
    adrs2 = ccMemalignB(0x80, 0x20000);
    reader.SetStreamBuffer(adrs, 0x8000, 4, ccCheckReadBlock, 0);
    reader2.SetStreamBuffer(adrs2, 0x8000, 4, ccCheckReadBlock, 0);
    searchPreLoad();
#if defined(VERSION_KR) || defined(VERSION_PAL)
    strtbl = sd;
    strtbl++;
#else
    strtbl = sd + 1;
#endif
    while (strtbl->name) {
        if (strtbl->flag == 2) {
            strtbl += skip;
            AddCCS(strtbl);
            strtbl++;
            while (strtbl->flag == 4) {
                strtbl++;
            }
        }
        else if (strtbl->flag != 0x10) {
            AddCCS(strtbl);
            strtbl++;
        }
        else {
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
    return a < b ? a : b;
}

static void ccLoadStreamOnMemReadTh(ccTscb* tsm)
{
    ccStreamLoadOnmTbl* onm;
    STREAMDATA* sdata;
    int* param;
    ccRingBufferTh* rp;
    unsigned int sect;
    unsigned int lsn;
    unsigned int rest;
    unsigned int blocksize;
    char* radrs;
    unsigned int rsize;
    onm = (ccStreamLoadOnmTbl*)tsm->GetParamValue(0);
    sdata = onm->sd;
    param = onm->param;
    rp = sdata->gzip ? onm->rb0 : onm->rb1;

    tsm->mask |= 4;
    tsm->name = "StreamRead";

    blocksize = rp->GetBlockSize();

#ifdef VERSION_JP
    if (!saveData->parodyFlag) {
        lsn = ccCd->fpStream[strPtr->sd->type].lsn + (*param + 0x7FF) / 0x800;
    }
    else {
        lsn = ccCd->fpStreamP[strPtr->sd->type].lsn + (*param + 0x7FF) / 0x800;
    }
#elif defined(VERSION_PAL)
    lsn = ccCd->fpStream[strPtr->sd->type].lsn + (*param + 0x7FF) / 0x800;
#else
    if (!saveData->parodyFlag) {
        if (!saveData->voice) {
#ifdef VERSION_KR
            lsn = ccCd->fpStreamP[strPtr->sd->type].lsn + (*param + 0x7FF) / 0x800;
#else
            lsn = ccCd->fpStream[strPtr->sd->type].lsn + (*param + 0x7FF) / 0x800;
#endif
        }
        else {
            lsn = ccCd->fpStreamP[strPtr->sd->type].lsn + (*param + 0x7FF) / 0x800;
        }
    }
    else {
        lsn = ccCd->fpStreamP[strPtr->sd->type].lsn + (*param + 0x7FF) / 0x800;
    }
#endif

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

            sect = (rsize + 0x7FF) >> 11;
            ccCd->ReadSt(sect, radrs);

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
    ccStreamLoadOnmTbl* onm = (ccStreamLoadOnmTbl*)tsm->GetParamValue(0);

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
        }
        else {
            onm->buff = ccMemalignB(0x80, 0x20000);
            onm->rb0 = new ccRingBufferTh;
            onm->rb1 = new ccStreamReader;
            onm->rb0->OpenBuffer(onm->buff, buffsize, buffnum);
            onm->rb1->OpenBuffer(buffsize, buffnum);
        }

        onm->ungzip = new ccUngzip;
        onm->ungzip->SetBuffer(onm->rb0, onm->rb1);
        tsm1 = ccStartThread(ccLoadStreamOnMemGzipTh, 0x11, 0x10000);
        tsm1->param[0] = (spointer)onm;
        onm->ungzipTscb = tsm1;
    }
    else {
        onm->buff = ccMemalignB(0x80, bsize);
        onm->rb1 = new ccStreamReader;
        onm->rb1->OpenBufferData(onm->buff, bsize, 0x8000U);
    }

    tsm2 = ccStartThread(ccLoadStreamOnMemReadTh, 0x10, 0x1000);
    tsm2->param[0] = (spointer)onm;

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

#if defined(VERSION_KR) || defined(VERSION_PAL)
    ccPcmSound::active->Open(saveData->voice);
#else
    ccPcmSound::active->Open();
#endif

    strPtr = 0;

#ifdef VERSION_JP
    sdata = streamTbl[code];
#elif defined(VERSION_US)
    if (!saveData->voice) {
        sdata = streamTbl[code];
    }
    else {
        sdata = streamTblE[code];
    }
#else
    if (!saveData->voice) {
        sdata = streamTblE[code];
    }
    else {
        sdata = streamTblE[code];
    }
#endif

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

    delete strPtr;

    strPtr = 0;
}

#if defined(VERSION_US) || defined(VERSION_JP)
static inline STREAMDATA* GetAfterArea(int area, ccGateHackOut*& outTbl, int& offset)
{
#ifdef VERSION_JP
    STREAMDATA* tbl = str7000TblAfter;
#else
    STREAMDATA* tbl;

    if (!saveData->voice) {
        tbl = str7000TblAfter;
    }
    else {
        tbl = str7000TblAfterE;
    }
#endif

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
#endif

void ccStreamLoadPlay::RequestStrPlayGH(int nowArea, int afterArea)
{
    int i;
    STREAMDATA* strtbl;
    STREAMDATA* nowtown;
    STREAMDATA* afterEventArea;
    STREAMDATA* data;
    int offset;
    ccGateHackOut* outTbl;
    ccTscb* tsm01;
    ccLayer* saveLayer;
    ccDrawEnv* saveDrawEnv;

    flag = 1;
    adrs = ccMemalignB(0x80, 0x20000);
    adrs2 = ccMemalignB(0x80, 0x20000);
    reader.SetStreamBuffer(adrs, 0x8000, 4, ccCheckReadBlock, 0);
    reader2.SetStreamBuffer(adrs2, 0x8000, 4, ccCheckReadBlock, 0);
    if (nowArea < 0) {
        nowArea = 0;
    }

#ifdef VERSION_JP
    ccsPreRead[0] = str7000TblPre[0];
    nowtown = &str7000TblTown[nowArea * 2];
#elif defined(VERSION_US)
    if (!saveData->voice) {
        nowtown = str7000TblPre;
    }
    else {
        nowtown = str7000TblPreE;
    }

    ccsPreRead[0] = *nowtown;
    if (!saveData->crisis) {
        if (!saveData->voice) {
            nowtown = &str7000TblTown[nowArea * 2];
        }
        else {
            nowtown = &str7000TblTownE[nowArea * 2];
        }
    }
    else {
        if (!saveData->voice) {
            nowtown = &str7000TblTownC[nowArea * 2];
        }
        else {
            nowtown = &str7000TblTownCE[nowArea * 2];
        }
    }
#else
    if (!saveData->voice) {
        nowtown = str7000TblPreE;
    }
    else {
        nowtown = str7000TblPreE;
    }

    ccsPreRead[0] = *nowtown;
    if (saveData->crisis == 0) {
        nowtown = &str7000TblTownE[nowArea * 2];
    }
    else {
        nowtown = &str7000TblTownCE[nowArea * 2];
    }
#endif

    ccsPreRead[1] = *nowtown;
    strPtr->gateHackTown = 1;
#if defined(VERSION_KR) || defined(VERSION_PAL)
    nowtown++;
    AddCCS(nowtown);
    if (!saveData->voice) {
        afterEventArea = str7000TblAfterE;
    }
    else {
        afterEventArea = str7000TblAfterE;
    }

    outTbl = str7000Out;
    while (1) {
        if (outTbl->areaNum < 0) {
            offset = 0;
            break;
        }

        if (outTbl->areaNum == afterArea) {
            offset = outTbl->tblNum * 2;
            break;
        }

        outTbl++;
    }

    afterEventArea += offset;
#else
    AddCCS(nowtown + 1);
    afterEventArea = GetAfterArea(afterArea, outTbl, offset);
#endif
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
#if defined(VERSION_KR) || defined(VERSION_PAL)
    strtbl = sd;
    strtbl++;
#else
    strtbl = sd + 1;
#endif
    for (; strtbl->name; strtbl++) {
        AddCCS(strtbl);
    }

#if defined(VERSION_KR) || defined(VERSION_PAL)
    afterEventArea++;
    AddCCS(afterEventArea);
#else
    AddCCS(afterEventArea + 1);
#endif
    saveLayer = ccLayer::active;
    saveDrawEnv = ccDrawEnv::active;
    StartThreads();
    WaitEnd();
#ifndef VERSION_JP
    while (!tsm1->param[1]) {
        ccBreathThread(1);
    }
#endif

    ccLayer::active = saveLayer;
    ccDrawEnv::active = saveDrawEnv;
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

#if defined(VERSION_US) || defined(VERSION_JP)
        return 0;
#endif
    }

#if defined(VERSION_KR) || defined(VERSION_PAL)
    else {
        return 0;
    }
#endif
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
    if (strPtr && streamEndFlag && strPtr->ccsTbl[strPtr->decodeNum].adrs) {
        return strPtr->ccsTbl[strPtr->decodeNum].adrs;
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
