#line 2 "D:\\usr\\RpgUS\\prog\\source\\stfroll4.cpp"
#include "libvu0.h"
#include "math.h"
#include "msl_vector.h"
#include "stdlib.h"
#include "source/calc.h"
#include "source/camera.h"
#include "source/effect2.h"
#include "source/particle.h"
#include "source/sndlib.h"
#include "source/srdata4.h"
#include "source/stfroll.h"
#include "source/vector.h"
#include "system/font.h"
#include "system/libccs.h"
#include "system/libccs2.h"
#include "system/sprite.h"
#include "system/syslayer.h"
#include "system/sysview.h"
#include "system/thread.h"

class StfRoll4Spline {
public:
    /* 0x00 */ sceVu0FVECTOR pt[4];
    /* 0x40 */ float t;
    /* 0x44 */ int seg;
    /* 0x48 */ float speed;
    /* 0x4C */ int delay;
    /* 0x50 */ int active;
    /* 0x54 */ int done;
    /* 0x58 */ int killMode;
    /* 0x5C */ int waitCnt;
    /* 0x60 */ ccParticleGenerator* mainGen;
    /* 0x64 */ std::vector<ccParticleGenerator*> subGens;
    /* 0x70 */ sceVu0FVECTOR curPos;

    StfRoll4Spline()
    {
        Reset();
    }

    ~StfRoll4Spline()
    {
        KillGenerators();
    }

    void SetSpeed(float s)
    {
        speed = s;
    }

    void SetWaitCnt(int c)
    {
        waitCnt = c;
    }

    void SetMainGen(ccParticleGenerator* gp)
    {
        mainGen = gp;
        active = 1;
    }

    void SetPoint(int idx, float* pos);
    void AddSubGen(ccParticleGenerator* gp);
    void Reset();
    void Init();
    void KillGenerators();
    void Update();
    void CalcCatmullRom(float* p0, float* p1, float* p2, float* p3);
}; /* size 0x80 */
typedef char check_size_StfRoll4Spline[sizeof(StfRoll4Spline) == 0x80 ? 1 : -1];

class StfRoll4Ctrl {
public:
    /* 0x000 */ std::vector<StfRoll4Text*> creditList;
    /* 0x00C */ std::vector<StfRoll4Spline*> splineList;
    /* 0x018 */ std::vector<std::vector<StfRoll4Spline*>::iterator> delList;
    /* 0x024 */ StfRoll4Spline* bookSpline;
    /* 0x028 */ float scrollSpeed;
    /* 0x02C */ int holdTimer;
    /* 0x030 */ int bookDelay;
    /* 0x034 */ int bookReady;
    /* 0x038 */ ccMask* logoMask;
    /* 0x03C */ ccLayer* logoLayer;
    /* 0x040 */ ccLayer* textLayer;
    /* 0x044 */ ccKanji* kanji;
    /* 0x048 */ ccAnm* anm;
    /* 0x04C */ ccCam* cam;
    /* 0x050 */ sceVu0FVECTOR camView;
    /* 0x060 */ sceVu0FVECTOR camPos;
    /* 0x070 */ sceVu0FVECTOR anmPos;
    /* 0x080 */ sceVu0FVECTOR anmRot;
    /* 0x090 */ sceVu0FMATRIX workMat;
    /* 0x0D0 */ ccParticleGenerator* bgGen[2];
    /* 0x0D8 */ ccParticleGenerator* reservedGen[10];
    /* 0x100 */ int creditIdx;
    /* 0x104 */ int kanjiNum;
    /* 0x108 */ unsigned char exitFlag;
    /* 0x10C */ int fontHeight;
    /* 0x110 */ int lineSpace;
    /* 0x114 */ unsigned char creditEnd;
    /* 0x118 */ int textPhase;
    /* 0x11C */ int scenePhase;
    /* 0x120 */ float fadeStep;
    /* 0x124 */ float fadeAlpha;
    /* 0x128 */ int sceneTimer;
    /* 0x12C */ int addTimer;
    /* 0x130 */ int addCount;
    /* 0x134 */ int addMax;
    /* 0x138 */ int ringDone;
    /* 0x13C */ int logoDelay;
    /* 0x140 */ int endTimer;

    StfRoll4Ctrl()
    {
        Reset();
    }

    ~StfRoll4Ctrl()
    {
        Release();
    }

    void Reset();
    void Release();
    void Init(int mode);
    void SetSplineRoute(StfRoll4Spline* obj, int type);
    void Main();
    void ParticleAdd();
    void ParticleUpdate();
    void AnmAlphaUpdate();
    void EffectUpdate();
    void AnmUpdate();
    void SceneCheck();
    void ScrollCredits();
    void FadeUpdate();
    void DrawCreditsAndLogo();
    void PhaseCheck();
    void PopCredit();
    void PushCredit(StfRoll4Text* line);
}; /* size 0x150 */
typedef char check_size_StfRoll4Ctrl[sizeof(StfRoll4Ctrl) == 0x150 ? 1 : -1];

ccParticleGeneratorParam stfRoll4GenParam[11] = {
    { 0, 0, 5, 1, 1, 1, 0, 150, 1.0f, 90, 190, 0, 16384, 0.0f, 5.0f, 0.1f, 0.1f, 0.0f, -32768, 0, 256, 256, { -1, -1, -1, -1 } },
    { 0, 0, 5, 1, 1, 1, 0, 155, 1.0f, 30, 195, 0, 16384, 0.0f, 10.0f, 0.1f, 0.5f, 0.0f, -32768, 0, 256, 256, { -1, -1, -1, -1 } },
    { 0, 1, 0, 1, 1, 0, 0, -1, 300.0f, 180, 104, 0, 12288, 1.5f, 2.0f, 0.6f, 0.0f, 0.2f, 0, 0, 256, 16, { -1, -1, -1, -1 } },
    { 0, 1, 0, 1, 1, 0, 0, -1, 300.0f, 180, 108, 0, 12288, 1.5f, 2.0f, 0.6f, 0.0f, 0.2f, 0, 0, 256, 16, { -1, -1, -1, -1 } },
    { 0, 2, 0, 1, 0, 0, 0, 215, 10.0f, 130, 109, 0, 12288, 1.0f, 2.0f, 0.6f, 0.0f, 0.0f, 0, 0, 256, 16, { -1, -1, -1, -1 } },
    { 0, 2, 0, 1, 0, 0, 0, 215, 10.0f, 160, 112, 0, 12288, 1.0f, 5.0f, 0.6f, 0.0f, 0.0f, 0, 0, 256, 16, { -1, -1, -1, -1 } },
    { 0, 2, 0, 1, 1, 1, 6, -1, 10.0f, 20, 101, 0, 12288, 0.02f, 10.0f, 0.6f, 0.0f, 0.0f, 0, 0, 160, 16, { -1, -1, -1, -1 } },
    { 0, 0, 5, 1, 1, 1, 0, -1, 1.0f, 30, 190, 0, 16384, 0.0f, 2.0f, 0.1f, 0.1f, 0.0f, -32768, 0, 144, 144, { -1, -1, -1, -1 } },
    { 0, 2, 2, 1, 1, 1, 0, 100, 90.0f, 60, 103, 0, 0, 0.5f, 30.0f, 0.1f, 0.1f, 0.0f, 0, 0, 144, 144, { -1, -1, -1, -1 } },
    { 0, 2, 2, 1, 1, 1, 6, 100, 40.0f, 180, 125, 0, 0, 0.2f, 20.0f, 0.1f, 0.1f, 0.0f, 0, 0, 144, 16, { -1, -1, -1, -1 } },
    { 0, 2, 1, 1, 0, 1, 0, -1, 20.0f, 120, 101, 0, 0, 0.2f, 20.0f, 0.1f, 0.1f, 0.0f, 0, 0, 144, 16, { -1, -1, -1, -1 } },
};

ccParticleForceFieldParam stfRoll4FfParam[11] = {
    { 0, 0, 6, 0, 0.0f, { 1.0f, 1.8f, 180.0f, 1.0f } }, { 0, 0, 13, 0, 0.0f, { 1.0f, 0.0f, 0.0f, 1.0f } },  { 0, 0, 1, 0, 0.0f, { 0.0f, 0.0f, 0.5f, 1.0f } },
    { 0, 0, 6, 0, 0.0f, { 3.0f, 0.1f, 120.0f, 1.0f } }, { 0, 0, 6, 0, 0.0f, { 0.5f, 1.0f, 180.0f, 1.0f } }, { 0, 0, 3, 0, 0.0f, { 0.01f, 0.0f, 0.01f, 1.0f } },
    { 0, 0, 6, 0, 0.0f, { 5.0f, 7.5f, 120.0f, 1.0f } }, { 0, 0, 6, 0, 0.0f, { 0.1f, 0.1f, 180.0f, 1.0f } }, { 0, 0, 2, 512, 0.0f, { 0.01f, 0.0f, 0.08f, 1.0f } },
    { 0, 0, 6, 0, 0.0f, { 0.5f, 0.1f, 120.0f, 1.0f } }, { 0, 0, 1, 0, 0.0f, { 0.0f, 0.0f, -0.01f, 1.0f } },
};

#ifndef VERSION_JP
// FAKEMATCH
#pragma inline_depth(1)
#endif
void ccThStaffRoll4Delete(void* data)
{
    delete (StfRoll4Ctrl*)data;
}

#ifndef VERSION_JP
#pragma inline_depth(8)
#endif

void ccThStaffRoll4(void* data)
{
    ccTscb* tscb = (ccTscb*)data;
    tscb->name = "STFROLL_VOL4";
    StfRoll4Ctrl* ctrl = new StfRoll4Ctrl;
    tscb->func = ccThStaffRoll4Delete;
    tscb->tmng = ctrl;
    tscb->param[1] = (spointer)ctrl;
    ctrl->Init(0);
    do {
        tscb->Breath(1);
        ctrl->Main();
    } while (ctrl->exitFlag == 0);
    tscb->param[0] = 1;
    for (;;) {
        tscb->Breath(1);
    }
}

extern "C" void ccStartStaffRoll4()
{
    ccTscb* tscb = ccStartThread(ccThStaffRoll4, 0x42, 0x1000);
    tscb->param[0] = 0;
    while (tscb->param[0] == 0) {
        ccBreathThread(1);
    }
}

void StfRoll4Ctrl::Reset()
{
    int i;

    creditList.clear();
    splineList.clear();
    scrollSpeed = 0.0f;
    holdTimer = 0;
    textLayer = 0;
    kanji = 0;
    creditIdx = 0;
    exitFlag = 0;
    lineSpace = 0;
    fontHeight = 0;
    creditEnd = 0;
    textPhase = 0;
    scenePhase = 0;
    fadeStep = 0.0f;
    fadeAlpha = 0.0f;
    anm = 0;
    cam = 0;
    ringDone = 0;
    logoMask = 0;
    logoLayer = 0;
    addTimer = 0;
    addCount = 0;
    addMax = 0;
    bookSpline = 0;
    logoDelay = 0;
    bookDelay = 0;
    endTimer = 0;
    for (i = 0; i < 2; i++) {
        bgGen[i] = 0;
    }
    for (i = 0; i < 10; i++) {
        reservedGen[i] = 0;
    }
    sceVu0UnitVector(anmPos);
    sceVu0UnitVector(anmRot);
    sceVu0UnitMatrix(workMat);
    sceVu0UnitVector(camView);
    sceVu0UnitVector(camPos);
}

void StfRoll4Ctrl::Release()
{
    std::vector<StfRoll4Spline*>::iterator it;

    if (logoMask) {
        delete logoMask;
    }
    if (logoLayer) {
        delete logoLayer;
    }
    if (textLayer) {
        delete textLayer;
    }
    if (kanji) {
        delete[] kanji;
    }
    if (anm) {
        delete[] anm;
    }
    if (cam) {
        delete cam;
    }
    for (it = splineList.begin(); it != splineList.end(); ++it) {
        delete *it;
    }
    Reset();
}

void StfRoll4Ctrl::Init(int mode)
{
    int i;

    switch (mode) {
    case 0:
        kanjiNum = 17;
#if defined(VERSION_JP) || defined(VERSION_KR)
        scrollSpeed = -0.52f;
#else
        scrollSpeed = -0.55f;
#endif
        holdTimer = 0;
        textLayer = 0;
        lineSpace = 5;
        fontHeight = 20;
        textPhase = 0;
        scenePhase = 0;
        creditIdx = 0;
        creditEnd = 0;
        fadeStep = 0.025f;
        fadeAlpha = 0.0f;
        holdTimer = 240;

        textLayer = new ccLayer(0x81, sysLayer.view);
        kanji = new ccKanji[kanjiNum];
        anm = new ccAnm[2];
        anm[0].SetAnm(ccStream::GetCCSAdrs("ending"), "ANM_ring_anm_2", 0);
        anm[0].AnimateForward();
        anm[0].frameSpd = 25;
        anm[1].SetAnm(ccStream::GetCCSAdrs("ending"), "ANM_book_anm2", 0);
        anm[1].AnimateForward();
        anmPos[2] = 75.0f;
        anmPos[1] = -50.0f;
        for (i = 0; i < kanjiNum; i++) {
            if (i != 0) {
                creditIdx++;
            }

#if defined(VERSION_JP) || defined(VERSION_KR)
            SetKanjiType(&kanji[i], 2);
#else
            SetKanjiType(&kanji[i], 4);
#endif
            kanji[i].SetDrawLayer(textLayer);
            kanji[i].SetColor(7);
            PushCredit(&stfRoll4Credits[creditIdx]);
        }
        changeCamera(3);
        camPos[1] = -350.0f;
        cameraSetPos(camPos, 3);
        cameraSetView(camView, 3);
        logoLayer = new ccLayer(100, 0);
        logoLayer->SetFrame(0.0f, 0.0f, 512.0f, 384.0f, 256.0f, 192.0f, 1.0f, 1.0f);
        logoMask = new ccMask(1, 0);
        logoMask->SetDrawLayer(&sysLayer);
        logoMask->SetTex("ending", "TEX_hackrogo", 1);
        break;

    case 1:
        ccBgmPlay(2);
        textPhase = 1;
        scenePhase = 1;
        sceneTimer = 0;
        fadeStep = 0.025f;
        fadeAlpha = 0.0f;
        holdTimer = 240;
        endTimer = 480;
        addMax = 1;
        addCount = 1;
        logoMask->SetTex("ending", "TEX_hackrogo_2", 1);
        break;

    case 2:
        textPhase = 2;
        creditIdx = 0;
        creditEnd = 0;
        fadeStep = 0.025f;
        fadeAlpha = 0.0f;
        holdTimer = 240;
        creditList.clear();
        PushCredit(&stfRoll4EndMsg[0]);
        break;

    case 3:
        textPhase = 3;
        addTimer = 300;
        break;
    }
}

void StfRoll4Ctrl::SetSplineRoute(StfRoll4Spline* obj, int type)
{
    sceVu0FVECTOR pos;
    sceVu0UnitVector(pos);
    float tbl0[6] = { 50.0f, 80.0f, 90.0f, 70.0f, 60.0f, 60.0f };
    float tbl1[6] = { 60.0f, 80.0f, 90.0f, 45.0f, 100.0f, 50.0f };
    float tbl2[6] = { 30.0f, 60.0f, 50.0f, 45.0f, 20.0f, 50.0f };
    int i;

    switch (type) {
    case 0:
        for (i = 0; i < 4; i++) {
            sceVu0UnitVector(pos);
            if (i != 3) {
                pos[0] = ccRandF(tbl0[abs(ccRand() % 6)]);
                pos[1] = ccRandF(tbl1[abs(ccRand() % 6)]);
            }
            pos[2] = 130 - i * 90;
            obj->SetPoint(i, pos);
            if (i == 0) {
                obj->SetPoint(-1, pos);
            }
        }
        break;

    case 1:
        for (i = 0; i < 4; i++) {
            sceVu0UnitVector(pos);
            if (i != 3 && i != 0) {
                pos[0] = ccRandF(tbl0[abs(ccRand() % 6)]);
                pos[1] = ccRandF(tbl2[abs(ccRand() % 6)]);
            }
            pos[2] = i * 90 - 60;
            obj->SetPoint(i, pos);
            if (i == 0) {
                obj->SetPoint(-1, pos);
            }
        }
        break;

    case 2:
        pos[0] = ccRandF(tbl0[abs(ccRand() % 6)]);
        pos[1] = ccRandF(tbl1[abs(ccRand() % 6)]);
        pos[2] = 200.0f;
        obj->SetPoint(0, pos);
        obj->SetPoint(-1, pos);

        pos[0] = ccRandF(tbl0[abs(ccRand() % 6)]);
        pos[1] = ccRandF(tbl1[abs(ccRand() % 6)]);
        pos[2] = 120.0f;
        obj->SetPoint(1, pos);

        pos[0] = ccRandF(tbl0[abs(ccRand() % 6)]);
        pos[1] = ccRandF(tbl1[abs(ccRand() % 6)]);
        pos[2] = 60.0f;
        obj->SetPoint(2, pos);

        sceVu0UnitVector(pos);
        pos[2] = -15.0f;
        pos[1] = -60.0f;
        obj->SetPoint(3, pos);
        break;

    case 3:
        sceVu0UnitVector(pos);
        obj->SetPoint(0, anmPos);
        obj->SetPoint(-1, anmPos);

        sceVu0UnitVector(pos);
        pos[2] = -40.0f;
        sceVu0AddVector(pos, pos, anmPos);
        obj->SetPoint(1, pos);

        sceVu0UnitVector(pos);
        pos[2] = -45.0f;
        obj->SetPoint(2, pos);

        sceVu0UnitVector(pos);
        pos[2] = 420.0f;
        obj->SetPoint(3, pos);
        break;
    }
}

void StfRoll4Ctrl::Main()
{
#ifdef VERSION_PAL
    if (ccSys->pad[0].push & 0x800) {
        exitFlag = 1;
    }
#endif
    ScrollCredits();
    FadeUpdate();
    DrawCreditsAndLogo();
    PhaseCheck();
    AnmAlphaUpdate();
    AnmUpdate();
    EffectUpdate();
    SceneCheck();
    ParticleAdd();
    ParticleUpdate();
}

void StfRoll4Ctrl::ParticleAdd()
{
    switch (textPhase) {
    case 1:
    case 2:
        break;

    case 3:
        if (scenePhase == 1 && addMax > addCount) {
            addTimer++;
            if (addTimer >= 250) {
                StfRoll4Spline* sp = new StfRoll4Spline;
                sp->Init();
                SetSplineRoute(sp, 0);
                ccParticleGenerator* gp = new ccParticleGenerator(&stfRoll4GenParam[6], 0, 0, 0, 0);
                gp->SyncPos(sp->curPos);
                startParticleGenerator(gp);
                sp->SetMainGen(gp);
                sp->killMode = 1;
                splineList.push_back(sp);
                addTimer = 0;
                addCount++;
            }
        }
        break;
    }
}

#ifndef VERSION_JP
// FAKEMATCH
static inline bool NotEnd(StfRoll4Spline** it, std::vector<StfRoll4Spline*>& list)
{
    return std::vector<StfRoll4Spline*>::iterator(it) != list.end();
}
#endif

void StfRoll4Ctrl::ParticleUpdate()
{
    std::vector<StfRoll4Spline*>::iterator it;
    StfRoll4Spline* sp;
    int delNum = 0;

    if (splineList.size() != 0) {
#ifdef VERSION_JP
        for (it = splineList.begin(); it != splineList.end(); ++it) {
#else
        for (it = splineList.begin(); NotEnd(it.base(), splineList); ++it) {
#endif
            sp = *it;
            sp->Update();
            if (sp->done == 1) {
                delList.push_back(it);
                delNum++;
            }
        }

        while (delNum != 0) {
            it = *delList.begin();
#ifdef VERSION_JP
            if (!it) {
                break;
            }
#endif
            sp = *it;
            delete sp;
            splineList.erase(it);
            delList.erase(delList.begin());
            delNum = delList.size();
        }
        delList.clear();
    }
}

void StfRoll4Ctrl::AnmAlphaUpdate()
{
    switch (scenePhase) {
    case 1:
        if (ringDone != 0 && sceneTimer > 0) {
            float tp = anm[0].localtp;
            tp -= 0.01f;
            anm[0].localtp = tp;
        }
        break;

    case 2:
        break;

    case 3:
        if (sceneTimer == 0) {
            anm[1].localtp = 0.0f;
        }
        if (sceneTimer > 0) {
            float tp = anm[1].localtp;
            tp += 0.002f;
            anm[1].localtp = tp;
        }
        break;

    case 4:
        break;
    }
}

void StfRoll4Ctrl::EffectUpdate()
{
    sceVu0FVECTOR pos;
    sceVu0UnitVector(pos);
    ccParticleGenerator* gp = 0;

    switch (scenePhase) {
    case 1:
        if (ringDone == 0) {
            switch (sceneTimer) {
            case 1:
                pos[2] = -200.0f;
                bgGen[0] = new ccParticleGenerator(&stfRoll4GenParam[2], 0, 0, 0, 0);
                sceVu0CopyVector(bgGen[0]->pos, pos);
                startParticleGenerator(bgGen[0]);
                bgGen[1] = new ccParticleGenerator(&stfRoll4GenParam[3], 0, 0, 0, 0);
                sceVu0CopyVector(bgGen[1]->pos, pos);
                startParticleGenerator(bgGen[1]);
                break;
            }
            if (sceneTimer < 31) {
                sceneTimer++;
            }
        }
        else {
            if (sceneTimer < 31) {
                sceneTimer++;
            }
            switch (sceneTimer) {
            case 1: {
                StfRoll4Spline* sp = new StfRoll4Spline;
                sp->Init();
                sp->SetSpeed(0.002f);
                SetSplineRoute(sp, 1);

                gp = new ccParticleGenerator(&stfRoll4GenParam[7], &stfRoll4FfParam[4], &stfRoll4FfParam[5], 0, 0);
                gp->SyncPos(sp->curPos);
                startParticleGenerator(gp);
                sp->SetMainGen(gp);

                gp = new ccParticleGenerator(&stfRoll4GenParam[6], &stfRoll4FfParam[6], 0, 0, 0);
                gp->SyncPos(sp->curPos);
                startParticleGenerator(gp);
                sp->AddSubGen(gp);
                sp->SetWaitCnt(-60);
                splineList.push_back(sp);

                pos[2] = -60.0f;
                gp = new ccParticleGenerator(&stfRoll4GenParam[4], &stfRoll4FfParam[3], 0, 0, 0);
                gp->SyncPos(sp->curPos);
                startParticleGenerator(gp);

                pos[2] -= 10.0f;
                gp = new ccParticleGenerator(&stfRoll4GenParam[5], &stfRoll4FfParam[3], 0, 0, 0);
                gp->SyncPos(sp->curPos);
                startParticleGenerator(gp);
            } break;
            }
        }
        break;

    case 2:
        break;

    case 3:
        switch (sceneTimer) {
        case 0:
            gp = new ccParticleGenerator(&stfRoll4GenParam[8], &stfRoll4FfParam[8], 0, 0, 0);
            sceVu0CopyVector(gp->pos, anmPos);
            startParticleGenerator(gp);

            pos[1] = -20.0f;
            gp = new ccParticleGenerator(&stfRoll4GenParam[9], &stfRoll4FfParam[9], 0, 0, 0);
            sceVu0AddVector(pos, pos, anmPos);
            sceVu0CopyVector(gp->pos, pos);
            startParticleGenerator(gp);
            break;

        case 2: {
            StfRoll4Spline* sp = new StfRoll4Spline;
            sp->Init();
            sp->SetSpeed(0.005f);
            sp->SetWaitCnt(-60);
            SetSplineRoute(sp, 2);

            gp = new ccParticleGenerator(&stfRoll4GenParam[7], &stfRoll4FfParam[4], &stfRoll4FfParam[5], 0, 0);
            gp->SyncPos(sp->curPos);
            startParticleGenerator(gp);
            sp->SetMainGen(gp);

            gp = new ccParticleGenerator(&stfRoll4GenParam[6], &stfRoll4FfParam[6], 0, 0, 0);
            gp->SyncPos(sp->curPos);
            startParticleGenerator(gp);
            sp->AddSubGen(gp);
            splineList.push_back(sp);
        } break;
        }
        if (sceneTimer < 31) {
            sceneTimer++;
        }
        break;

    case 4:
        if (sceneTimer < 31) {
            sceneTimer++;
        }
        switch (sceneTimer) {
        case 1:
            bookSpline = new StfRoll4Spline;
            bookSpline->Init();
            bookSpline->SetSpeed(0.004f);
            SetSplineRoute(bookSpline, 3);

            gp = new ccParticleGenerator(&stfRoll4GenParam[10], &stfRoll4FfParam[0], &stfRoll4FfParam[10], 0, 0);
            gp->SyncPos(bookSpline->curPos);
            startParticleGenerator(gp);
            bookSpline->SetMainGen(gp);
            splineList.push_back(bookSpline);
            break;
        }
        break;
    }
}

#ifdef VERSION_JP
#pragma stale_helper_args(a0, a1)
#endif

void StfRoll4Ctrl::AnmUpdate()
{
#ifdef VERSION_PAL
    switch (scenePhase) {
#else
    int phase = scenePhase;

    switch (phase) {
#endif
    case 1:
        if (ringDone == 0) {
            if (fabs(anmPos[1]) < 180.0) {
                anmPos[1] -= 0.05f;
            }
            anmPos[2] -= 0.013f;
            anmRot[0] += 0.002f;
            if (anmRot[0] < -3.1415927f) {
                anmRot[0] += 6.2831855f;
            }
            if (anmRot[0] > 3.1415927f) {
                anmRot[0] -= 6.2831855f;
            }
            if (anm[0].frameNow == 720) {
                anm[0].frameSpd = 144;
            }
            anmRot[2] = anmRot[0];
            anm[0].SetMatrix_PosRotXYZ(anmPos, anmRot);
            ringDone = anm[0].AnimateForward();
            if (ringDone != 0) {
                sceneTimer = 0;
            }
        }
        else {
            anmRot[0] += 0.002f;
            anmRot[2] = anmRot[0];
            anm[0].SetMatrix_PosRotXYZ(anmPos, anmRot);
        }
        anm[0].Draw();
        break;

    case 2:
        break;

    case 3:
        if (anm[1].localtp >= 0.8f) {
            anmRot[0] -= 0.009f;
        }
        if (bookDelay == 300) {
            if (anm[1].frameNow < 341) {
                anm[1].AnimateForward();
            }
        }
        else {
            bookDelay++;
        }
        if (anmRot[0] < 0.0f) {
            anmRot[0] = 0.0f;
        }
        anm[1].SetMatrix_PosRotZYX(anmPos, anmRot);
        anm[1].Draw();
        break;

    case 4:
        anm[1].SetMatrix_PosRotZYX(anmPos, anmRot);
        bookReady = 1;
        anm[1].Draw();
        break;

    case 5:
        anmRot[1] -= 0.019f;
        anmRot[0] += 0.009f;
        if (anmRot[0] > 1.5707964f) {
            anmRot[0] = 1.5707964f;
        }
        if (anmRot[1] < -3.1415927f) {
            anmRot[1] += 6.2831855f;
        }
        if (anmRot[1] > 3.1415927f) {
            anmRot[1] -= 6.2831855f;
        }
        anm[1].SetMatrix_PosRotZYX(bookSpline->curPos, anmRot);
        anm[1].AnimateForward();
        anm[1].Draw();
        break;
    }
}

void StfRoll4Ctrl::SceneCheck()
{
    std::vector<StfRoll4Spline*>::iterator it;
    StfRoll4Spline* sp;
    int i;

    switch (scenePhase) {
    case 1:
        if (sceneTimer != 0 && ringDone != 0 && addCount == addMax) {
            for (it = splineList.begin(); it != splineList.end(); it++) {
                sp = *it;
                if (sp->done != 1) {
                    return;
                }
            }
            scenePhase = 2;
            sceneTimer = 0;
            for (it = splineList.begin(); it != splineList.end(); it++) {
                sp = *it;
                if (sp->done == 1) {
                    delete sp;
                }
            }
            splineList.clear();
        }
        break;

    case 2:
        for (it = splineList.begin(); it != splineList.end(); it++) {
            sp = *it;
            if (sp->done != 1) {
                return;
            }
        }
        for (i = 0; i < 2; i++) {
            if (ccCheckParticleGenerator(bgGen[i])) {
                bgGen[i]->ParticleKill();
            }
        }
        anmPos[1] = 0.0f;
        scenePhase = 3;
        sceneTimer = 0;
        sceVu0UnitVector(anmRot);
        anmRot[0] = 1.0f;
        break;

    case 3:
        for (it = splineList.begin(); it != splineList.end(); it++) {
            sp = *it;
            if (sp->done != 1) {
                return;
            }
        }
        if (anm[1].frameNow >= 339 && anm[1].localtp > 1.0f) {
            scenePhase = 4;
            sceneTimer = 0;
            sceVu0UnitVector(anmRot);
        }
        break;

    case 4:
        if (bookReady != 0) {
            scenePhase = 5;
            sceneTimer = 0;
            sceVu0UnitVector(anmRot);
        }
        break;

    case 5:
        for (it = splineList.begin(); it != splineList.end(); it++) {
            sp = *it;
            if (sp->done != 1) {
                return;
            }
        }
        if (endTimer-- <= 0) {
            ccBgmStop();
            exitFlag = 1;
        }
        break;
    }
}

void StfRoll4Ctrl::ScrollCredits()
{
    std::vector<StfRoll4Text*>::iterator it;

    switch (textPhase) {
    case 1:
        if (creditList.size() != 0) {
            for (it = creditList.begin(); it != creditList.end(); ++it) {
                StfRoll4Text* p = *it;
                p->y += scrollSpeed;
                if (p->str == 0) {
                    break;
                }
            }
        }
        break;

    case 2:
    case 3:
        break;
    }
}

void StfRoll4Ctrl::FadeUpdate()
{
#ifdef VERSION_JP
    int lines = 0;
    std::vector<StfRoll4Text*>::iterator it;
#endif
    switch (textPhase) {
    case 0:
        if (fadeAlpha <= 1.0f) {
            fadeAlpha += fadeStep;
        }
        if (fadeAlpha > 1.0f) {
            fadeAlpha = 1.0f;
        }
        if (fadeAlpha <= 0.0f) {
            fadeAlpha = 0.0f;
        }

    case 1:
        if (creditList.size() != 0) {
#ifdef VERSION_JP
            for (it = creditList.begin(); it != creditList.end(); ++it) {
            }
#else
            for (std::vector<StfRoll4Text*>::iterator it = creditList.begin(); it != creditList.end(); ++it) {
            }
#endif
        }
        break;

    case 2:
        if (creditList.size() != 0) {
#ifdef VERSION_JP
            for (it = creditList.begin(); it != creditList.end(); ++it) {
                lines++;
            }
#else
            for (std::vector<StfRoll4Text*>::iterator it = creditList.begin(); it != creditList.end(); ++it) {
            }
#endif
            if (logoDelay == 0) {
                if (fadeAlpha <= 1.0f) {
                    fadeAlpha += fadeStep;
                }
                if (fadeAlpha > 1.0f) {
                    fadeAlpha = 1.0f;
                }
                if (fadeAlpha <= 0.0f) {
                    fadeAlpha = 0.0f;
                }
            }
        }
        break;

    case 3:
        if (creditList.size() == 0) {
            return;
        }
        break;
    }
}

void StfRoll4Ctrl::DrawCreditsAndLogo()
{
    std::vector<StfRoll4Text*>::iterator it;
    int i = 0;

    switch (textPhase) {
    case 1:
        if (creditList.size() != 0) {
            for (it = creditList.begin(); it != creditList.end(); ++it) {
                StfRoll4Text* p = *it;
                if (p->str == 0) {
                    break;
                }
                kanji[i].SetPos(p->x, p->y);
                kanji[i].Disp(p->str, -1, 1.0f, 1.0f);
                i++;
            }
        }
        break;

    case 0:
    case 2:
        if (logoDelay == 0) {
            logoMask->transp = fadeAlpha;
            logoMask->SetTexPos(0, 0, 1);
            logoMask->SetDrawSize(512.0f, 384.0f);
            logoMask->SetTexelSize(512, 512);
            logoMask->SetPos(0.0f, 0.0f);
            logoMask->MakePacket(0, 1);
            logoMask->SendPacket();
        }
        else {
            logoDelay--;
        }
        break;

    case 3:
        break;
    }
}

void StfRoll4Ctrl::PhaseCheck()
{
    std::vector<StfRoll4Text*>::iterator it;

    if (creditList.size() != 0) {
        switch (textPhase) {
        case 0:
            if (fadeAlpha >= 1.0f) {
                holdTimer--;
            }
            if (fadeAlpha >= 1.0f && holdTimer == 0) {
                fadeStep *= -1.0f;
            }
            else if (holdTimer == 0 && fadeAlpha <= 0.0f) {
                Init(1);
            }
            break;

        case 1:
            for (it = creditList.begin(); it != creditList.end(); ++it) {
                if ((*it)->str == 0) {
                    if ((*it)->y < 0.0f) {
                        Init(2);
                        break;
                    }
                }
                else if ((*it)->y < -fontHeight) {
                    creditIdx++;
                    PopCredit();
                    PushCredit(&stfRoll4Credits[creditIdx]);
                }
            }
            break;

        case 2:
            if (fadeAlpha >= 1.0f) {
                holdTimer--;
            }
            if (fadeAlpha >= 1.0f && holdTimer == 0) {
                fadeStep *= -1.0f;
            }
            else if (holdTimer == 0 && fadeAlpha <= 0.0f) {
                fadeStep *= -1.0f;
                creditIdx++;
                fadeAlpha = 0.0f;
                holdTimer = 240;
                logoDelay = 180;
                PopCredit();
                PushCredit(&stfRoll4EndMsg[creditIdx]);
                logoMask->SetTex("ending", "TEX_hack_url", 1);
                if (creditEnd != 0) {
                    Init(3);
                }
            }
            break;

        case 3:
            break;
        }
    }
}

void StfRoll4Ctrl::PopCredit()
{
    if (creditList.size() != 0 && creditEnd == 0) {
        creditList.erase(creditList.begin());
    }
}

void StfRoll4Ctrl::PushCredit(StfRoll4Text* line)
{
    if (creditEnd == 0) {
        if (line->str == 0) {
            creditEnd = 1;
        }
        if (creditList.size() != 0) {
            StfRoll4Text* back = creditList.back();
            line->y = back->y + fontHeight + lineSpace;
            creditList.push_back(line);
        }
        else {
            line->y = 400.0f;
            creditList.push_back(line);
        }
    }
}

void StfRoll4Spline::SetPoint(int idx, float* pos)
{
    if (idx == -1) {
        sceVu0CopyVector(curPos, pos);
    }
    else {
        sceVu0CopyVector(pt[idx], pos);
    }
}

void StfRoll4Spline::AddSubGen(ccParticleGenerator* gp)
{
    subGens.push_back(gp);
}

void StfRoll4Spline::Reset()
{
    subGens.clear();
    sceVu0UnitVector(pt[0]);
    sceVu0UnitVector(pt[1]);
    sceVu0UnitVector(pt[2]);
    sceVu0UnitVector(pt[3]);
    sceVu0UnitVector(curPos);
    speed = 0.0f;
    t = 0.0f;
    seg = 0;
    delay = 0;
    active = 0;
    done = 0;
    waitCnt = 0;
    killMode = 0;
}

void StfRoll4Spline::Init()
{
    speed = fabs(ccRandF(0.0045f));
    if (speed <= 0.003f) {
        speed = 0.003f;
    }
    delay = 0;
    mainGen = 0;
    active = 0;
    killMode = 0;
}

void StfRoll4Spline::KillGenerators()
{
    std::vector<ccParticleGenerator*>::iterator it;

    if (ccCheckParticleGenerator(mainGen)) {
        switch (killMode) {
        case 0:
            mainGen->ParticleKill();
            break;
        case 1:
            mainGen->ParticleDelete();
            break;
        }
    }
    for (it = subGens.begin(); it != subGens.end(); ++it) {
        ccParticleGenerator* gp = *it;
        if (ccCheckParticleGenerator(gp)) {
            switch (killMode) {
            case 0:
                gp->ParticleKill();
                break;
            case 1:
                gp->ParticleDelete();
                break;
            }
        }
    }
    subGens.clear();
}

void StfRoll4Spline::Update()
{
    std::vector<ccParticleGenerator*>::iterator it;

    if (delay != 0) {
        delay--;
        return;
    }
    if (seg != 4 && t > 1.0f) {
        t = 0.0f;
        seg++;
    }
    switch (seg) {
    case 0:
        CalcCatmullRom(pt[0], pt[0], pt[1], pt[2]);
        break;
    case 1:
        CalcCatmullRom(pt[0], pt[1], pt[2], pt[3]);
        break;
    case 2:
        CalcCatmullRom(pt[1], pt[2], pt[3], pt[3]);
        break;
    case 3:
        if (active == 1 && ccCheckParticleGenerator(mainGen)) {
            switch (killMode) {
            case 0:
                mainGen->ParticleKill();
                break;
            }
        }
        for (it = subGens.begin(); it != subGens.end(); ++it) {
            ccParticleGenerator* gp = *it;
            if (ccCheckParticleGenerator(gp)) {
                switch (killMode) {
                case 0:
                    gp->ParticleKill();
                    break;
                case 1:
                    gp->ParticleDelete();
                    break;
                }
            }
        }
        seg = 4;
        break;
    case 4:
        if (waitCnt++ >= 90) {
            done = 1;
        }
        break;
    }
    t += speed;
}

void StfRoll4Spline::CalcCatmullRom(float* p0, float* p1, float* p2, float* p3)
{
    sceVu0FVECTOR vec;
    sceVu0FMATRIX mat;
    float t2 = t * t;
    float t3 = t2 * t;

    sceVu0UnitMatrix(mat);
    vec[0] = -0.5f * t3 + t2 - 0.5f * t;
    vec[1] = 1.5f * t3 + -2.5f * t2 + 1.0f;
    vec[2] = -1.5f * t3 + 2.0f * t2 + 0.5f * t;
    vec[3] = 0.5f * t3 - 0.5f * t2;
    sceVu0CopyVector(mat[0], p0);
    sceVu0CopyVector(mat[1], p1);
    sceVu0CopyVector(mat[2], p2);
    sceVu0CopyVector(mat[3], p3);
    sceVu0ApplyMatrix(curPos, mat, vec);
    curPos[3] = 1.0f;
}
