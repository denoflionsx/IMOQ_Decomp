#include "include_asm.h"
#include "source/DataControl.h"
#include "source/ccSaveData.h"
#include "source/dtmenu.h"
#include "source/mother.h"
#include "source/opening.h"
#include "source/sdmng.h"
#include "source/sndlib.h"
#include "source/stream.h"
#include "system/fade.h"
#include "system/libcc3d.h"
#include "system/libccs.h"
#include "system/libccs2.h"
#include "system/sprite.h"
#include "system/syslayer.h"
#include "system/syslayer_ctor.h"
#include "system/sysview.h"
#include "system/system.h"
#include "system/thread.h"

#include "source/namemsg.h"

// The VU0 zero register, stored as a vector clear.
#define ZERO_VECTOR(v) __asm__ volatile("sqc2 $vf0, 0x0(%0)" : : "r"(v))

int ccDecodeMpeg(char* name, unsigned int flag);
unsigned int ccGetStreamFrame();

static inline void SetParodyFlag(ccSaveData* data)
{
    data->parodyFlag = 1;
}

// Data_Control::CurRepeat without its OK/cancel exclusion: true on a press, then repeating after 30 frames held
// and every 9 after that.
static inline unsigned char CurRepeat(ccOpening_Control* p, unsigned int key)
{
    if (ccSys->pad[0].push & key) {
        p->m_Pushflg = 1;
        return 1;
    }
    else if (ccSys->pad[0].unpush & key) {
        p->m_RepeatCount = 30;
        p->m_Pushflg = 0;
        return 0;
    }
    else if (ccSys->pad[0].repeat & key) {
        p->m_Pushcnt++;
        if (p->m_Pushcnt == p->m_RepeatCount) {
            p->m_RepeatCount = 9;
            p->m_Pushcnt = 2;
            return 1;
        }
    }
    return 0;
}

// The names are ours.
inline ccCoord* GetObjCoord(ccAnm* a, char* name)
{
    return (ccCoord*)a->GetSubstAdrsF(name, 0);
}

inline void GetWorldPos(float* pos, ccCoord* c)
{
    c->UpdateLWMatrix();
    sceVu0CopyVector(pos, c->lwMatrix[3]);
}

// Places a coordinate frame at pos. The name is ours.
inline void SetCoordPos(ccCoord* c, float* pos)
{
    sceVu0UnitMatrix(c->matrix);
    sceVu0TransMatrix(c->matrix, c->matrix, pos);
    c->matCalcSW = 1;
}

inline void AddLight(ccLight* light)
{
    cc3d->lightGrp.AddGrp(light);
}

inline void DelLight(ccLight* light)
{
    cc3d->lightGrp.DelGrp(light);
}

inline void SetActiveView(const ccCam& cam)
{
    ccLayer::active->view->SetView(cam, 0);
}

int ccOpening_Control::Main()
{
    switch (m_MainAct) {
    case 2:
        SetNeutral();
        break;
    case 3:
        PlayNeutral();
        break;
    case 4:
        SetNewGame();
        break;
    case 5:
        PlayNewGame();
        break;
    case 6:
        SetDataLoad();
        break;
    case 7:
        PlayDataLoad();
        break;
    case 10:
        SetNextData(0);
        break;
    case 11:
        PlayNextData();
        break;
    case 8:
        SetOption(0);
        break;
    case 9:
        PlayOption();
        break;
    case 12:
        SetParodyGame();
        break;
    case 13:
        PlayParodyGame();
        break;
    case 15:
        m_Nut_CurNo = 1;
        SetNeutral();
        return m_StartMode;
    }
    if (!(m_Mask & 1)) {
        AllAnimate();
    }
    if (!(m_Mask & 2)) {
        AllTransparency();
    }
    AllDraw();
    MOVEcount();
    m_Mask = 0;
    return 0;
}
int ccOpening_Control::LogoMain()
{
    static const char openingFile[12] = "opening.pss";
    int br;

    switch (m_LogoAct) {
    case 0:
        if (ccDecodeMpeg("logo_b.pss", 0) == 0) {
            m_LogoAct = 1;
        }
        else {
            m_LogoAct = 4;
        }
        break;
    case 1:
        if (ccDecodeMpeg("logo_c.pss", 0) == 0) {
            m_LogoAct = 2;
        }
        else {
            m_LogoAct = 4;
        }
        break;
    case 2:
        if (ccDecodeMpeg("logo_h.pss", 0) == 0) {
            m_LogoAct = 3;
        }
        else {
            m_LogoAct = 4;
        }
        break;
    case 3:
        if (ccDecodeMpeg((char*)openingFile, 1) == 0) {
            m_LogoAct = 4;
        }
        else {
            m_LogoAct = 4;
        }
        break;
    case 4:
        ccSetMainVol(saveData->mainVol);
        ccSqPlay(0);
        m_LogoAct = 0;
        return 1;
    }
    if (m_LogoAct == 4) {
        for (br = 0; br < 60; br++) {
            ccBreathThread(1);
        }
    }
    return 0;
}
void ccOpening_Control::MOVEcount()
{
    switch (m_MainAct) {
    case 14:
    case 3:
        m_DemoCount++;
        break;
    }
    if (m_DemoCount == 2380) {
        m_MainAct = 14;
        scFadeDef->EntryFlash3(20, 1, 1, 0x80000000);
    }
    if (m_DemoCount == 2400) {
        m_MainAct = 15;
        m_StartMode = 5;
    }
}
INCLUDE_ASM("asm/demo/nonmatchings/source/opening", AllAnimate__17ccOpening_ControlFv);
void ccOpening_Control::AllTransparency()
{
    switch (m_MainAct) {
    case 3:
        break;
    case 5:
        break;
    case 7:
        if (m_DatAct == 0) {
            m_Transparency -= m_Alpha;
            if (m_Transparency < 0.0f) {
                m_Transparency = 0.0f;
            }
            m_Transparency_ico = m_Transparency;
        }
        else if (m_Trans_Wait++ >= 30 && m_DatAct == 3) {
            m_Transparency_ico += m_Alpha;
            if (m_Transparency_ico > 1.0f) {
                m_Transparency_ico = 1.0f;
            }
            m_Transparency += m_Alpha;
            if (m_Transparency > 1.0f) {
                m_Transparency = 1.0f;
            }
        }
        m_A_ICO[0].localtp = m_Transparency_ico;
        m_A_ICO[2].localtp = m_Transparency_ico;
        m_A_APP[0].localtp = m_Transparency;
        m_A_APP[2].localtp = m_Transparency;
        break;
    case 9:
        if (m_OptAct == 0) {
            m_Transparency -= m_Alpha;
            if (m_Transparency < 0.0f) {
                m_Transparency = 0.0f;
            }
            m_Transparency_ico = m_Transparency;
        }
        else if (m_OptAct == 2) {
            if (dtMenu->CheckMenuType() == 1) {
                m_Transparency_win += 2.0f * m_Alpha;
                if (m_Transparency_win > 1.0f) {
                    m_Transparency_win = 1.0f;
                }
            }
            else {
                m_Transparency_win -= 2.0f * m_Alpha;
                if (m_Transparency_win < 0.0f) {
                    m_Transparency_win = 0.0f;
                }
            }
        }
        else if (m_Trans_Wait++ >= 30 && m_OptAct == 4) {
            m_Transparency_ico += m_Alpha;
            if (m_Transparency_ico > 1.0f) {
                m_Transparency_ico = 1.0f;
            }
            m_Transparency += m_Alpha;
            if (m_Transparency > 1.0f) {
                m_Transparency = 1.0f;
            }
            m_Transparency_win = 1.0f;
        }
        m_A_ICO[0].localtp = m_Transparency_ico;
        m_A_ICO[1].localtp = m_Transparency_ico;
        m_A_WIN->localtp = m_Transparency_win;
        m_A_APP[0].localtp = m_Transparency;
        m_A_APP[1].localtp = m_Transparency;
        break;
    case 11:
        if (m_NextAct == 0) {
            m_Transparency -= m_Alpha;
            if (m_Transparency < 0.0f) {
                m_Transparency = 0.0f;
            }
            m_Transparency_ico = m_Transparency;
        }
        else if (m_Trans_Wait++ >= 30 && m_NextAct == 3) {
            m_Transparency_ico += m_Alpha;
            if (m_Transparency_ico > 1.0f) {
                m_Transparency_ico = 1.0f;
            }
            m_Transparency += m_Alpha;
            if (m_Transparency > 1.0f) {
                m_Transparency = 1.0f;
            }
        }
        m_A_ICO[0].localtp = m_Transparency_ico;
        m_A_ICO[1].localtp = m_Transparency_ico;
        m_A_ICO[2].localtp = m_Transparency_ico;
        m_A_APP[0].localtp = m_Transparency;
        m_A_APP[1].localtp = m_Transparency;
        m_A_APP[2].localtp = m_Transparency;
        break;
    }
    switch (m_NowVol) {
    case 1:
        if (m_ParoFLG) {
            m_A_ICO[3].localtp = m_Transparency_ico;
            m_A_APP[3].localtp = m_Transparency;
        }
        break;
    case 2:
        if (m_MainAct != 11) {
            m_A_ICO[3].localtp = m_Transparency_ico;
            m_A_APP[3].localtp = m_Transparency;
        }
        if (m_ParoFLG) {
            m_A_ICO[4].localtp = m_Transparency_ico;
            m_A_APP[4].localtp = m_Transparency;
        }
        break;
    case 3:
        if (m_MainAct != 11) {
            m_A_ICO[3].localtp = m_Transparency_ico;
            m_A_APP[3].localtp = m_Transparency;
        }
        if (m_ParoFLG) {
            m_A_ICO[4].localtp = m_Transparency_ico;
            m_A_APP[4].localtp = m_Transparency;
        }
        break;
    case 4:
        if (m_MainAct != 11) {
            m_A_ICO[3].localtp = m_Transparency_ico;
            m_A_APP[3].localtp = m_Transparency;
        }
        if (m_ParoFLG) {
            m_A_ICO[4].localtp = m_Transparency_ico;
            m_A_APP[4].localtp = m_Transparency;
        }
        break;
    }
}
void ccOpening_Control::AllDraw()
{
    ccLayer::active = &sysLayer;
    m_A_BACK[0].Draw();
    m_A_BACK[1].Draw();
    m_A_BACK[2].Draw();
    m_A_APP[0].Draw();
    m_A_APP[1].Draw();
    m_A_APP[2].Draw();
    m_A_ICO[0].Draw();
    m_A_ICO[1].Draw();
    m_A_ICO[2].Draw();
    switch (m_NowVol) {
    case 1:
        if (m_ParoFLG) {
            m_A_ICO[3].Draw();
        }
        if (m_ParoFLG) {
            m_A_APP[3].Draw();
        }
        break;
    case 2:
        m_A_ICO[3].Draw();
        m_A_APP[3].Draw();
        if (m_ParoFLG) {
            m_A_ICO[4].Draw();
        }
        if (m_ParoFLG) {
            m_A_APP[4].Draw();
        }
        break;
    case 3:
        m_A_ICO[3].Draw();
        m_A_APP[3].Draw();
        if (m_ParoFLG) {
            m_A_ICO[4].Draw();
        }
        if (m_ParoFLG) {
            m_A_APP[4].Draw();
        }
        break;
    case 4:
        m_A_ICO[3].Draw();
        m_A_APP[3].Draw();
        if (m_ParoFLG) {
            m_A_ICO[4].Draw();
        }
        if (m_ParoFLG) {
            m_A_APP[4].Draw();
        }
        break;
    }
    switch (m_MainAct) {
    case 2:
    case 3:
        break;
    case 4:
    case 5:
        m_A_BACK[3].Draw();
        break;
    case 6:
    case 7:
        m_A_BACK[3].Draw();
        if (m_MainAct == 7) {
            m_A_WIN->Draw();
        }
        break;
    case 8:
    case 9:
        m_A_BACK[3].Draw();
        if (m_MainAct == 9) {
            m_A_WIN->Draw();
        }
        break;
    case 10:
    case 11:
        m_A_BACK[3].Draw();
        if (m_MainAct == 11) {
            m_A_WIN->Draw();
        }
        break;
    case 12:
    case 13:
        m_A_BACK[3].Draw();
        break;
    case 15:
        m_A_BACK[3].Draw();
        break;
    }
}
void ccOpening_Control::ChangeMainAct(int mode)
{
    switch (m_NowVol) {
    case 1:
        switch (mode) {
        case 0:
            m_MainAct = 4;
            break;
        case 1:
            m_MainAct = 6;
            break;
        case 2:
            m_MainAct = 8;
            break;
        case 3:
        case 4:
            m_MainAct = 12;
            break;
        case 5:
            m_MainAct = 2;
            break;
        case 6:
            m_MainAct = 15;
            break;
        }
        break;
    case 2:
    case 3:
    case 4:
        switch (mode) {
        case 0:
            m_MainAct = 4;
            break;
        case 1:
            m_MainAct = 6;
            break;
        case 2:
            m_MainAct = 8;
            break;
        case 3:
            m_MainAct = 10;
            break;
        case 4:
            m_MainAct = 12;
            break;
        case 5:
            m_MainAct = 2;
            break;
        case 6:
            m_MainAct = 15;
            break;
        }
        break;
    }
    m_FlashFlg = 1;
}
void ccOpening_Control::SetVolCcs()
{
    ccStream* ccs;

    switch (m_NowVol) {
    case 1:
        ccs = ccStream::GetCCSAdrs("title1");
        break;
    case 2:
        ccs = ccStream::GetCCSAdrs("title2");
        break;
    case 3:
        ccs = ccStream::GetCCSAdrs("title3");
        break;
    case 4:
        ccs = ccStream::GetCCSAdrs("title4");
        break;
    }
    SetStream(ccs);
}
#ifdef NON_MATCHING
void ccOpening_Control::Init()
{
    sceVu0FVECTOR tepos;

    m_ParoFLG = 0;
    m_Pushflg = 0;
    m_Pushcnt = 0;
    m_Alpha = 0.05f;
    m_Transparency = 1.0f;
    m_Transparency_ico = 1.0f;
    m_Transparency_win = 1.0f;
    m_RepeatCount = 30;
    m_MainAct = 2;
    m_NutAct = 0;
    m_DatAct = 0;
    m_OptAct = 0;
    m_NextAct = 0;
    m_BootAct = 0;
    m_LoadSW = 0;
    m_Nut_CurNo = 1;
    m_Trans_Wait = 0;
    m_Mask = 0;
    m_OptSW = 0;
    m_FlashFlg = 0;
    m_LogoAct = 0;
    m_StartMode = 2;
    m_A_BOOT = 0;
    m_Max_CurNO = 3;
    m_A_APP = new ccAnm[5];
    m_A_ICO = new ccAnm[5];
    m_A_BACK = new ccAnm[4];
    m_A_WIN = new ccAnm;
    m_A_ICO_D = new ccAnm[5];
    m_A_APP_D = new ccAnm[5];
    m_Camera = new ccAnm;
    m_APP_DataLoad = new DataLoad_Control;
    m_APP_BootMem = new BootMem_Control;
    m_APP_NextDataLoad = new NextDataLoad_Control;
    m_NutLock = 1;
    saveSys->StartReq(1);
    m_Layer = new ccLayer(0x82, 0);
    m_Layer->view->SetFrame(0.0f, 0.0f, 512.0f, 384.0f, 256.0f, 192.0f, 1.0f, 0.85714287f);
    m_Cur = new ccMask(10, 0);
    m_Cur->layer = m_Layer;
    switch (m_NowVol) {
    case 1:
        m_Cur->SetTex("title1", "TEX_xgtcur00", 1);
        break;
    case 2:
        m_Cur->SetTex("title2", "TEX_xgtcur00", 1);
        break;
    case 3:
        m_Cur->SetTex("title3", "TEX_xgtcur00", 1);
        break;
    case 4:
        m_Cur->SetTex("title4", "TEX_xgtcur00", 1);
        break;
    }
    ZERO_VECTOR(m_Rot_ICO);
    ZERO_VECTOR(testPOS);
    float amb[4] = { 0.4f, 0.4f, 0.4f, 1.0f };
    ZERO_VECTOR(tepos);
    tepos[0] = -8500.0f;
    tepos[2] = 6500.0f;
    m_O_light = new ccOmniLight;
    AddLight(m_O_light);
    ccSetColor(m_O_light->color, 0xFFFFFF, 1.0f);
    SetCoordPos(m_O_light, tepos);
}
#else
INCLUDE_RODATA("asm/demo/nonmatchings/source/opening", lit1777_40E380);
INCLUDE_ASM("asm/demo/nonmatchings/source/opening", Init__17ccOpening_ControlFv);
#endif
void ccOpening_Control::Delete()
{
    if (m_A_APP) {
        delete[] m_A_APP;
        m_A_APP = 0;
    }
    if (m_A_ICO) {
        delete[] m_A_ICO;
        m_A_ICO = 0;
    }
    if (m_A_BACK) {
        delete[] m_A_BACK;
        m_A_BACK = 0;
    }
    if (m_A_WIN) {
        delete m_A_WIN;
        m_A_WIN = 0;
    }
    if (m_A_BOOT) {
        delete m_A_BOOT;
        m_A_BOOT = 0;
    }
    if (m_A_ICO_D) {
        delete[] m_A_ICO_D;
        m_A_ICO_D = 0;
    }
    if (m_A_APP_D) {
        delete[] m_A_APP_D;
        m_A_APP_D = 0;
    }
    delete m_Cur;
    delete m_Layer;
    if (m_Camera) {
        delete m_Camera;
        m_Camera = 0;
    }
    delete m_APP_DataLoad;
    delete m_APP_NextDataLoad;
    if (m_APP_BootMem) {
        delete m_APP_BootMem;
    }
    DelLight(m_O_light);
    delete m_O_light;
}
ccOpening_Control::ccOpening_Control()
{
    m_NowVol = volumeNum;
    Init();
}
ccOpening_Control::~ccOpening_Control()
{
    Delete();
}
#ifdef NON_MATCHING
void ccOpening_Control::PlayOpeningStream()
{
    int MaxFlame;
    int fn;
    int FlashFlg;
    ccStream* ccs;
    ccTscb* tsmStrm;

    tsmStrm = ccStartThread((void (*)(void*))ccThExecuteStream, 0x21, 0x1000);
    switch (m_NowVol) {
    case 1:
        if (m_ParoFLG) {
            tsmStrm->param[0] = 1;
            MaxFlame = 450;
        }
        else {
            tsmStrm->param[0] = 0;
            MaxFlame = 410;
        }
        break;
    case 2:
        if (m_ParoFLG) {
            tsmStrm->param[0] = 22;
            MaxFlame = 490;
        }
        else {
            tsmStrm->param[0] = 21;
            MaxFlame = 450;
        }
        break;
    case 3:
        if (m_ParoFLG) {
            tsmStrm->param[0] = 51;
            MaxFlame = 490;
        }
        else {
            tsmStrm->param[0] = 50;
            MaxFlame = 450;
        }
        break;
    case 4:
        if (m_ParoFLG) {
            tsmStrm->param[0] = 76;
            MaxFlame = 490;
        }
        else {
            tsmStrm->param[0] = 75;
            MaxFlame = 450;
        }
        break;
    }
    while ((ccs = ccGetStreamAdrs()) == 0) {
        ccBreathThread(1);
    }
    while (!(ccs->state & 8)) {
        ccBreathThread(1);
    }
    FlashFlg = 1;
    while (1) {
        if ((ccSys->pad[0].push & saveData->assignPADcancel) && FlashFlg == 1) {
            scFadeDef->EntryFlash(50, 0x80FFFFFF, 0.0f, 0.0f, 512.0f, 384.0f);
            FlashFlg = 0;
        }
        if (tsmStrm->param[0] == -1) {
            break;
        }
        fn = ccGetStreamFrame();
        if (fn == MaxFlame - 20 && FlashFlg == 1) {
            scFadeDef->EntryFlash3(20, 20, 5, 0x80FFFFFF);
            FlashFlg = 0;
        }
        ccBreathThread(1);
    }
    ccDeleteThread(tsmStrm);
}
#else
INCLUDE_ASM("asm/demo/nonmatchings/source/opening", PlayOpeningStream__17ccOpening_ControlFv);
#endif
int ccOpening_Control::PlayBootMemCard()
{
    int checkSW = 0;

    switch (m_BootAct) {
    case 0:
        SetBootMemCard();
        m_BootAct++;
        break;
    case 1:
        checkSW = m_APP_BootMem->Main_Control();
        if (checkSW == 1) {
            m_BootAct = 3;
            m_ErrFlg = 1;
        }
        if (checkSW == 2) {
            m_BootAct++;
            m_ErrFlg = 2;
        }
        if (checkSW == 0) {
            m_ErrFlg = 0;
        }
        break;
    case 2:
        checkSW = m_A_BACK[3].AnimateForward();
        if (checkSW) {
            m_BootAct++;
        }
        break;
    case 3:
        if (m_A_BOOT) {
            delete m_A_BOOT;
            m_A_BOOT = 0;
        }
        return 1;
    }
    if (m_ErrFlg == 0 || m_ErrFlg == 2) {
        m_A_BACK[0].AnimateForward();
        m_A_BACK[1].AnimateForward();
        m_A_BACK[2].AnimateForward();
        m_A_BACK[0].Draw();
        m_A_BACK[1].Draw();
        m_A_BACK[2].Draw();
        m_A_BACK[3].Draw();
        m_A_BOOT->Draw();
    }
    return 0;
}
void ccOpening_Control::PlayNeutral()
{
    switch (m_NutAct) {
    case 0:
        MoveCurNut();
        if (ccSys->pad[0].push & saveData->assignPADok) {
            m_NutAct++;
            ccSeOn(4);
        }
        break;
    case 1:
        ChangeMainAct(m_Nut_CurNo);
        m_NutAct = 0;
        break;
    }
}
void ccOpening_Control::PlayNewGame()
{
    if (m_Ne_SW) {
        m_MainAct = 15;
        m_NewGameSW = 0;
        m_StartMode = 2;
    }
}
void ccOpening_Control::PlayParodyGame()
{
    if (m_Ne_SW) {
        m_MainAct = 15;
        m_NewGameSW = 4;
        m_StartMode = 2;
    }
    SetParodyFlag(saveData);
}
void ccOpening_Control::PlayDataLoad()
{
    int ret;

    switch (m_DatAct) {
    case 0:
        if (m_Dat_SW) {
            ret = m_APP_DataLoad->Main_Control();
            if (ret == -1) {
                m_DatAct = 1;
            }
            if (ret == 1) {
                m_DatAct = 2;
                m_FlashCount = 0;
                scFadeDef->EntryFlash3(20, 1, 1, 0x80000000);
            }
        }
        break;
    case 1:
        SetDataLoad();
        m_DatAct = 3;
        m_Dat_SW = 0;
        m_LoadSW = 0;
        break;
    case 2:
        if (m_FlashCount++ == 20) {
            m_DatAct = 3;
            m_Dat_SW = 1;
            m_LoadSW = 1;
        }
        break;
    case 3:
        if (m_Dat_SW == 1) {
            m_DatAct = 0;
            EndDataLoad();
            if (m_LoadSW) {
                ChangeMainAct(6);
            }
            else {
                ChangeMainAct(5);
            }
            m_LoadSW = 0;
        }
        break;
    }
}
void ccOpening_Control::PlayOption()
{
    switch (m_OptAct) {
    case 0:
        if (m_OptSW) {
            m_OptAct = 1;
        }
        break;
    case 1:
        dtMenu->openReqNum = 1;
        m_OptAct++;
        break;
    case 2:
        if (dtMenu->CheckMenuType() == 1 && (ccSys->pad[0].push & saveData->assignPADcancel)) {
            m_OptAct++;
        }
        break;
    case 3:
        if (dtMenu->CheckMenuType() == -1) {
            m_OptAct++;
            SetOption(1);
        }
        break;
    case 4:
        if (m_OptSW) {
            m_OptAct = 0;
            ChangeMainAct(5);
            m_Transparency = m_Transparency_ico = 1.0f;
            m_Mask |= 2;
        }
        break;
    }
}
void ccOpening_Control::PlayNextData()
{
    int ret;

    switch (m_NextAct) {
    case 0:
        if (m_NextSW) {
            ret = m_APP_NextDataLoad->Main_Control();
            if (ret == -1) {
                m_NextAct = 1;
            }
            if (ret == 1) {
                m_NextAct = 2;
                m_LoadSW = 1;
                m_FlashCount = 0;
                scFadeDef->EntryFlash3(20, 1, 1, 0x80000000);
            }
        }
        break;
    case 1:
        SetNextData(1);
        m_NextAct = 3;
        m_NextSW = 0;
        m_LoadSW = 0;
        break;
    case 2:
        if (m_FlashCount++ == 20) {
            m_NextAct = 3;
            m_NextSW = 0;
            m_LoadSW = 1;
        }
        break;
    case 3:
        if (m_NextSW == 1) {
            m_NextAct = 0;
            if (m_LoadSW) {
                ChangeMainAct(6);
            }
            else {
                ChangeMainAct(5);
            }
            m_StartMode = 4;
            m_LoadSW = 0;
        }
        break;
    }
}
void ccOpening_Control::MoveCurNut()
{
    int moved = 0;

    if (CurRepeat(this, 0x1000)) {
        m_Nut_CurNo--;
        moved = 1;
        m_DemoCount = 0;
    }
    if (CurRepeat(this, 0x4000)) {
        m_Nut_CurNo++;
        moved = 1;
        m_DemoCount = 0;
    }
    if (m_Nut_CurNo < 0) {
        m_Nut_CurNo = 0;
        moved = 0;
    }
    if (m_Nut_CurNo > m_Max_CurNO - 1) {
        m_Nut_CurNo = m_Max_CurNO - 1;
        moved = 0;
    }
    if (moved) {
        SwitchCur(m_Nut_CurNo);
        ccSeOn(2);
    }
}
void ccOpening_Control::SwitchCur(int cur)
{
    switch (m_NowVol) {
    case 1:
        switch (cur) {
        case 0:
            m_A_APP[0].SetAnm(m_ccsc, m_menu_Sel[0], 0);
            m_A_APP[1].SetAnm(m_ccsc, m_menu[1], 0);
            break;
        case 1:
            m_A_APP[0].SetAnm(m_ccsc, m_menu[0], 0);
            m_A_APP[1].SetAnm(m_ccsc, m_menu_Sel[1], 0);
            m_A_APP[2].SetAnm(m_ccsc, m_menu[2], 0);
            break;
        case 2:
            m_A_APP[1].SetAnm(m_ccsc, m_menu[1], 0);
            m_A_APP[2].SetAnm(m_ccsc, m_menu_Sel[2], 0);
            if (m_ParoFLG) {
                m_A_APP[3].SetAnm(m_ccsc, m_menu[3], 0);
            }
            break;
        case 3:
        case 4:
            m_A_APP[2].SetAnm(m_ccsc, m_menu[2], 0);
            m_A_APP[3].SetAnm(m_ccsc, m_menu_Sel[3], 0);
            break;
        }
        break;
    case 2:
    case 3:
    case 4:
        switch (cur) {
        case 0:
            m_A_APP[0].SetAnm(m_ccsc, m_menu_Sel[0], 0);
            m_A_APP[1].SetAnm(m_ccsc, m_menu[1], 0);
            break;
        case 1:
            m_A_APP[0].SetAnm(m_ccsc, m_menu[0], 0);
            m_A_APP[1].SetAnm(m_ccsc, m_menu_Sel[1], 0);
            m_A_APP[2].SetAnm(m_ccsc, m_menu[2], 0);
            break;
        case 2:
            m_A_APP[1].SetAnm(m_ccsc, m_menu[1], 0);
            m_A_APP[2].SetAnm(m_ccsc, m_menu_Sel[2], 0);
            m_A_APP[3].SetAnm(m_ccsc, m_menu[3], 0);
            break;
        case 3:
            m_A_APP[2].SetAnm(m_ccsc, m_menu[2], 0);
            m_A_APP[3].SetAnm(m_ccsc, m_menu_Sel[3], 0);
            if (m_ParoFLG) {
                m_A_APP[4].SetAnm(m_ccsc, m_menu[4], 0);
            }
            break;
        case 4:
            m_A_APP[3].SetAnm(m_ccsc, m_menu[3], 0);
            m_A_APP[4].SetAnm(m_ccsc, m_menu_Sel[4], 0);
            break;
        }
        break;
    }
}
void ccOpening_Control::EndDataLoad()
{
    m_Transparency = m_Transparency_ico = 1.0f;
    m_Mask |= 2;
    m_StartMode = 3;
}
void ccOpening_Control::SetStream(ccStream* ccs)
{
    m_ccsc = ccs;
    m_Camera->SetAnm(m_ccsc, "ANM_xdtcam00", 0);
    m_Camera->AnimateForward();
    SetActiveView(*m_Camera->cam);
}
void ccOpening_Control::SetBootMemCard()
{
    int no;
    sceVu0FVECTOR Pos;
    sceVu0FVECTOR Rot;
    sceVu0FVECTOR Sca;

    ccLayer::active = &sysLayer;
    ZERO_VECTOR(Pos);
    ZERO_VECTOR(Rot);
    ZERO_VECTOR(Sca);
    m_back[2] = "ANM_xdt_ne09";
    m_back[3] = "ANM_xdt_ou00";
    m_BootAct = 0;
    m_ErrFlg = 1;
    m_A_BOOT = new ccAnm;
    switch (m_NowVol) {
    case 1:
        m_back[0] = "ANM_xdt_ne01";
        m_back[1] = "ANM_xdt_ne00";
        break;
    case 2:
        m_back[0] = "ANM_xdt_ne11";
        m_back[1] = "ANM_xdt_ne10";
        break;
    case 3:
        m_back[0] = "ANM_xdt_ne21";
        m_back[1] = "ANM_xdt_ne20";
        break;
    case 4:
        m_back[0] = "ANM_xdt_ne31";
        m_back[1] = "ANM_xdt_ne30";
        break;
    }
    Sca[0] = 1.0f;
    Sca[1] = 0.5f;
    Sca[2] = 1.0f;
    m_A_BACK[0].SetAnm(m_ccsc, m_back[0], 0);
    m_A_BACK[1].SetAnm(m_ccsc, m_back[1], 0);
    m_A_BACK[2].SetAnm(m_ccsc, m_back[2], 0);
    m_A_BACK[3].SetAnm(m_ccsc, m_back[3], 0);
    m_A_BOOT->SetAnm(m_ccsc, m_back[3], 0);
    m_A_BOOT->SetMatrix_PosRotXYZScale(Pos, Rot, Sca);
    for (no = 0; no < 30; no++) {
        m_A_BACK[3].AnimateForward();
        m_A_BOOT->AnimateForward();
    }
}
void ccOpening_Control::SetNeutral()
{
    char* TestChar[5];
    int n;
    int MaxNum;
    int StartSel;
    sceVu0FVECTOR Dummy;

    MaxNum = 3;
    StartSel = 1;
    ZERO_VECTOR(Dummy);
    m_menu[0] = "ANM_xdt_ne02";
    m_menu[1] = "ANM_xdt_ne03";
    m_menu[2] = "ANM_xdt_ne04";
    m_menu_Sel[0] = "ANM_xdt_ch00";
    m_menu_Sel[1] = "ANM_xdt_ch01";
    m_menu_Sel[2] = "ANM_xdt_ch02";
    m_ico[0] = "ANM_xdt_ic00";
    m_ico[1] = "ANM_xdt_ic01";
    m_ico[2] = "ANM_xdt_ic02";
    m_ico_D[0] = "ANM_xdt_dn00";
    m_ico_D[1] = "ANM_xdt_dn01";
    m_ico_D[2] = "ANM_xdt_dn02";
    TestChar[0] = "OBJ_dam_ico_00_";
    TestChar[1] = "OBJ_dam_ico_10_";
    TestChar[2] = "OBJ_dam_ico_20_";
    m_back[2] = "ANM_xdt_ne09";
    m_back[3] = "ANM_xdt_ou00";
    m_DemoCount = 0;
    switch (m_NowVol) {
    case 1:
        m_back[0] = "ANM_xdt_ne01";
        m_back[1] = "ANM_xdt_ne00";
        m_menu[3] = "ANM_xdt_ne05";
        m_menu[4] = 0;
        m_menu_Sel[3] = "ANM_xdt_ch03";
        m_menu_Sel[4] = 0;
        m_ico[3] = "ANM_xdt_ic03";
        m_ico[4] = 0;
        m_ico_D[3] = "ANM_xdt_dn03";
        m_ico_D[4] = 0;
        TestChar[3] = "OBJ_dam_ico_30_";
        TestChar[4] = "OBJ_dam_ico_40_";
        if (m_ParoFLG) {
            MaxNum = 4;
        }
        break;
    case 2:
        m_back[0] = "ANM_xdt_ne11";
        m_back[1] = "ANM_xdt_ne10";
        m_menu[3] = "ANM_xdt_ne06";
        m_menu[4] = "ANM_xdt_ne15";
        m_menu_Sel[3] = "ANM_xdt_ch04";
        m_menu_Sel[4] = "ANM_xdt_ch13";
        m_ico[3] = "ANM_xdt_ic04";
        m_ico[4] = "ANM_xdt_ic03";
        m_ico_D[3] = "ANM_xdt_dn04";
        m_ico_D[4] = "ANM_xdt_dn13";
        TestChar[3] = "OBJ_dam_ico_40_";
        TestChar[4] = "OBJ_dam_ico_30_";
        if (m_ParoFLG) {
            MaxNum = 5;
        }
        else {
            MaxNum = 4;
        }
        break;
    case 3:
        m_back[0] = "ANM_xdt_ne21";
        m_back[1] = "ANM_xdt_ne20";
        m_menu[3] = "ANM_xdt_ne06";
        m_menu[4] = "ANM_xdt_ne15";
        m_menu_Sel[3] = "ANM_xdt_ch04";
        m_menu_Sel[4] = "ANM_xdt_ch13";
        m_ico[3] = "ANM_xdt_ic04";
        m_ico[4] = "ANM_xdt_ic03";
        m_ico_D[3] = "ANM_xdt_dn04";
        m_ico_D[4] = "ANM_xdt_dn13";
        TestChar[3] = "OBJ_dam_ico_40_";
        TestChar[4] = "OBJ_dam_ico_30_";
        if (m_ParoFLG) {
            MaxNum = 5;
        }
        else {
            MaxNum = 4;
        }
        break;
    case 4:
        m_back[0] = "ANM_xdt_ne31";
        m_back[1] = "ANM_xdt_ne30";
        m_menu[3] = "ANM_xdt_ne06";
        m_menu[4] = "ANM_xdt_ne15";
        m_menu_Sel[3] = "ANM_xdt_ch04";
        m_menu_Sel[4] = "ANM_xdt_ch13";
        m_ico[3] = "ANM_xdt_ic04";
        m_ico[4] = "ANM_xdt_ic03";
        m_ico_D[3] = "ANM_xdt_dn04";
        m_ico_D[4] = "ANM_xdt_dn13";
        TestChar[3] = "OBJ_dam_ico_40_";
        TestChar[4] = "OBJ_dam_ico_30_";
        if (m_ParoFLG) {
            MaxNum = 5;
        }
        else {
            MaxNum = 4;
        }
        break;
    }
    m_MainAct = 3;
    m_A_ICO[0].localtp = m_Transparency_ico;
    m_A_ICO[2].localtp = m_Transparency_ico;
    m_A_APP[0].localtp = m_Transparency;
    m_A_APP[2].localtp = m_Transparency;
    if (m_NutLock) {
        m_A_BACK[1].SetAnm(m_ccsc, m_back[1], 0);
        m_A_BACK[2].SetAnm(m_ccsc, m_back[2], 0);
        for (n = 0; n < MaxNum; n++) {
            m_A_ICO[n].SetAnm(m_ccsc, m_ico[n], 0);
        }
        m_NutLock = 0;
    }
    m_A_BACK[0].SetAnm(m_ccsc, m_back[0], 0);
    m_A_BACK[3].SetAnm(m_ccsc, m_back[3], 0);
    for (n = 0; n < MaxNum; n++) {
        SetCoordPos(&m_A_APP[n], Dummy);
        if (m_Nut_CurNo != n) {
            m_A_APP[n].SetAnm(m_ccsc, m_menu[n], 0);
        }
        else {
            m_A_APP[n].SetAnm(m_ccsc, m_menu_Sel[n], 0);
        }
    }
    if (m_ParoFLG) {
        m_A_APP[MaxNum - 1].SetAnm(m_ccsc, m_menu[MaxNum - 1], 0);
    }
    for (n = 0; n < MaxNum; n++) {
        m_A_ICO_D[n].SetAnm(m_ccsc, m_ico_D[n], 0);
        m_A_ICO_D[n].AnimateForward();
        m_coord[n] = GetObjCoord(&m_A_ICO_D[n], TestChar[n]);
        GetWorldPos(m_ico_Dvec[n], m_coord[n]);
        SetCoordPos(&m_A_ICO[n], m_ico_Dvec[n]);
    }
    switch (m_NowVol) {
    case 1:
        switch (m_Nut_CurNo) {
        case 0:
            m_A_APP[0]._AnimateFrame(0x1E00);
            break;
        case 1:
            m_A_APP[1]._AnimateFrame(0x1E00);
            break;
        case 2:
            m_A_APP[2]._AnimateFrame(0x1E00);
            break;
        case 3:
        case 4:
            m_A_APP[4]._AnimateFrame(0x1E00);
            break;
        }
        break;
    case 2:
    case 3:
    case 4:
        switch (m_Nut_CurNo) {
        case 0:
            m_A_APP[0]._AnimateFrame(0x1E00);
            break;
        case 1:
            m_A_APP[1]._AnimateFrame(0x1E00);
            break;
        case 2:
            m_A_APP[2]._AnimateFrame(0x1E00);
            break;
        case 3:
            m_A_APP[3]._AnimateFrame(0x1E00);
            break;
        case 4:
            m_A_APP[4]._AnimateFrame(0x1E00);
            break;
        }
        break;
    }
}
void ccOpening_Control::SetNewGame()
{
    m_MainAct = 5;
    switch (m_NowVol) {
    case 1:
    case 2:
    case 3:
    case 4:
        m_A_APP->SetAnm(m_ccsc, "ANM_xdt_de00", 0);
        break;
    }
}
INCLUDE_RODATA("asm/demo/nonmatchings/source/opening", lit2430_40F260);
INCLUDE_RODATA("asm/demo/nonmatchings/source/opening", lit2431_40F270);
INCLUDE_RODATA("asm/demo/nonmatchings/source/opening", lit2432_40F280);
INCLUDE_RODATA("asm/demo/nonmatchings/source/opening", lit2433_40F290);
INCLUDE_RODATA("asm/demo/nonmatchings/source/opening", lit2434_40F2A0);
INCLUDE_RODATA("asm/demo/nonmatchings/source/opening", lit2435_40F2B0);
INCLUDE_RODATA("asm/demo/nonmatchings/source/opening", lit2436_40F2C0);
INCLUDE_RODATA("asm/demo/nonmatchings/source/opening", lit2437_40F2D0);
INCLUDE_RODATA("asm/demo/nonmatchings/source/opening", lit2438_40F2E0);
INCLUDE_RODATA("asm/demo/nonmatchings/source/opening", lit2439_40F2F0);
INCLUDE_RODATA("asm/demo/nonmatchings/source/opening", lit2440_40F300);
INCLUDE_RODATA("asm/demo/nonmatchings/source/opening", lit2441_40F310);
INCLUDE_RODATA("asm/demo/nonmatchings/source/opening", lit2442_40F320);
INCLUDE_RODATA("asm/demo/nonmatchings/source/opening", lit2443_40F330);
INCLUDE_RODATA("asm/demo/nonmatchings/source/opening", lit2444_40F340);
INCLUDE_ASM("asm/demo/nonmatchings/source/opening", SetDataLoad__17ccOpening_ControlFv);
INCLUDE_RODATA("asm/demo/nonmatchings/source/opening", lit2446_40F360);
INCLUDE_RODATA("asm/demo/nonmatchings/source/opening", lit2447_40F370);
INCLUDE_RODATA("asm/demo/nonmatchings/source/opening", lit2448_40F380);
INCLUDE_RODATA("asm/demo/nonmatchings/source/opening", lit2449_40F390);
INCLUDE_RODATA("asm/demo/nonmatchings/source/opening", lit2450_40F3A0);
INCLUDE_RODATA("asm/demo/nonmatchings/source/opening", lit2451_40F3B0);
INCLUDE_RODATA("asm/demo/nonmatchings/source/opening", lit2452_40F3C0);
INCLUDE_RODATA("asm/demo/nonmatchings/source/opening", lit2453_40F3D0);
INCLUDE_RODATA("asm/demo/nonmatchings/source/opening", lit2454_40F3E0);
INCLUDE_RODATA("asm/demo/nonmatchings/source/opening", lit2455_40F3F0);
INCLUDE_RODATA("asm/demo/nonmatchings/source/opening", lit2456_40F400);
INCLUDE_RODATA("asm/demo/nonmatchings/source/opening", lit2457_40F410);
INCLUDE_RODATA("asm/demo/nonmatchings/source/opening", lit2458_40F420);
INCLUDE_RODATA("asm/demo/nonmatchings/source/opening", lit2459_40F430);
INCLUDE_RODATA("asm/demo/nonmatchings/source/opening", lit2460_40F440);
INCLUDE_RODATA("asm/demo/nonmatchings/source/opening", lit2461_40F450);
INCLUDE_RODATA("asm/demo/nonmatchings/source/opening", lit2462_40F460);
INCLUDE_RODATA("asm/demo/nonmatchings/source/opening", lit2463_40F470);
INCLUDE_RODATA("asm/demo/nonmatchings/source/opening", lit2464_40F480);
INCLUDE_RODATA("asm/demo/nonmatchings/source/opening", lit2465_40F490);
INCLUDE_RODATA("asm/demo/nonmatchings/source/opening", lit2466_40F4A0);
INCLUDE_RODATA("asm/demo/nonmatchings/source/opening", lit2467);
INCLUDE_RODATA("asm/demo/nonmatchings/source/opening", lit2468);
INCLUDE_RODATA("asm/demo/nonmatchings/source/opening", lit2469);
INCLUDE_RODATA("asm/demo/nonmatchings/source/opening", lit2470);
INCLUDE_RODATA("asm/demo/nonmatchings/source/opening", lit2471);
INCLUDE_RODATA("asm/demo/nonmatchings/source/opening", lit2472_40F500);
INCLUDE_RODATA("asm/demo/nonmatchings/source/opening", lit2473);
INCLUDE_RODATA("asm/demo/nonmatchings/source/opening", lit2474);
INCLUDE_RODATA("asm/demo/nonmatchings/source/opening", lit2475);
INCLUDE_ASM("asm/demo/nonmatchings/source/opening", SetOption__17ccOpening_ControlFi);
INCLUDE_RODATA("asm/demo/nonmatchings/source/opening", lit2564);
INCLUDE_RODATA("asm/demo/nonmatchings/source/opening", lit2565);
INCLUDE_ASM("asm/demo/nonmatchings/source/opening", SetNextData__17ccOpening_ControlFi);
void ccOpening_Control::SetParodyGame()
{
    m_MainAct = 13;
    switch (m_NowVol) {
    case 1:
        m_A_APP[3].SetAnm(m_ccsc, "ANM_xdt_de03", 0);
        break;
    case 2:
    case 3:
    case 4:
        m_A_APP[4].SetAnm(m_ccsc, "ANM_xdt_de13", 0);
        break;
    }
}
