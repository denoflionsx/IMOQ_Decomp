#include "include_asm.h"
#include "source/ccSaveData.h"
#include "source/mother.h"
#include "source/opening.h"
#include "system/libccs2.h"
#include "system/syslayer.h"
#include "system/sysview.h"

#include "source/namemsg.h"

static inline void SetParodyFlag(ccSaveData* data)
{
    data->parodyFlag = 1;
}

inline void SetActiveView(const ccCam& cam)
{
    ccLayer::active->view->SetView(cam, 0);
}

INCLUDE_ASM("asm/demo/nonmatchings/source/opening", Main__17ccOpening_ControlFv);
INCLUDE_ASM("asm/demo/nonmatchings/source/opening", LogoMain__17ccOpening_ControlFv);
INCLUDE_ASM("asm/demo/nonmatchings/source/opening", MOVEcount__17ccOpening_ControlFv);
INCLUDE_ASM("asm/demo/nonmatchings/source/opening", AllAnimate__17ccOpening_ControlFv);
INCLUDE_ASM("asm/demo/nonmatchings/source/opening", AllTransparency__17ccOpening_ControlFv);
INCLUDE_ASM("asm/demo/nonmatchings/source/opening", AllDraw__17ccOpening_ControlFv);
INCLUDE_ASM("asm/demo/nonmatchings/source/opening", ChangeMainAct__17ccOpening_ControlFi);
INCLUDE_ASM("asm/demo/nonmatchings/source/opening", SetVolCcs__17ccOpening_ControlFv);
INCLUDE_RODATA("asm/demo/nonmatchings/source/opening", lit1777_40E380);
INCLUDE_RODATA("asm/demo/nonmatchings/source/opening", lit1758_40EFB0);
INCLUDE_RODATA("asm/demo/nonmatchings/source/opening", lit1759_40EFB8);
INCLUDE_RODATA("asm/demo/nonmatchings/source/opening", lit1760_40EFC0);
INCLUDE_RODATA("asm/demo/nonmatchings/source/opening", lit1761_40EFC8);
INCLUDE_ASM("asm/demo/nonmatchings/source/opening", Init__17ccOpening_ControlFv);
INCLUDE_ASM("asm/demo/nonmatchings/source/opening", Delete__17ccOpening_ControlFv);
ccOpening_Control::ccOpening_Control()
{
    m_NowVol = volumeNum;
    Init();
}
ccOpening_Control::~ccOpening_Control()
{
    Delete();
}
INCLUDE_ASM("asm/demo/nonmatchings/source/opening", PlayOpeningStream__17ccOpening_ControlFv);
INCLUDE_ASM("asm/demo/nonmatchings/source/opening", PlayBootMemCard__17ccOpening_ControlFv);
INCLUDE_ASM("asm/demo/nonmatchings/source/opening", PlayNeutral__17ccOpening_ControlFv);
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
INCLUDE_ASM("asm/demo/nonmatchings/source/opening", PlayDataLoad__17ccOpening_ControlFv);
INCLUDE_ASM("asm/demo/nonmatchings/source/opening", PlayOption__17ccOpening_ControlFv);
INCLUDE_ASM("asm/demo/nonmatchings/source/opening", PlayNextData__17ccOpening_ControlFv);
INCLUDE_ASM("asm/demo/nonmatchings/source/opening", MoveCurNut__17ccOpening_ControlFv);
INCLUDE_ASM("asm/demo/nonmatchings/source/opening", SwitchCur__17ccOpening_ControlFi);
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
INCLUDE_ASM("asm/demo/nonmatchings/source/opening", SetBootMemCard__17ccOpening_ControlFv);
INCLUDE_RODATA("asm/demo/nonmatchings/source/opening", lit2190_40EFF0);
INCLUDE_RODATA("asm/demo/nonmatchings/source/opening", lit2191_40F000);
INCLUDE_RODATA("asm/demo/nonmatchings/source/opening", lit2192_40F010);
INCLUDE_RODATA("asm/demo/nonmatchings/source/opening", lit2193_40F020);
INCLUDE_RODATA("asm/demo/nonmatchings/source/opening", lit2194_40F030);
INCLUDE_RODATA("asm/demo/nonmatchings/source/opening", lit2195_40F040);
INCLUDE_RODATA("asm/demo/nonmatchings/source/opening", lit2196_40F050);
INCLUDE_RODATA("asm/demo/nonmatchings/source/opening", lit2197_40F060);
INCLUDE_RODATA("asm/demo/nonmatchings/source/opening", lit2198_40F070);
INCLUDE_RODATA("asm/demo/nonmatchings/source/opening", lit2199_40F080);
INCLUDE_ASM("asm/demo/nonmatchings/source/opening", SetNeutral__17ccOpening_ControlFv);
INCLUDE_RODATA("asm/demo/nonmatchings/source/opening", lit2318_40F150);
INCLUDE_RODATA("asm/demo/nonmatchings/source/opening", lit2319_40F160);
INCLUDE_RODATA("asm/demo/nonmatchings/source/opening", lit2320_40F170);
INCLUDE_RODATA("asm/demo/nonmatchings/source/opening", lit2321_40F180);
INCLUDE_RODATA("asm/demo/nonmatchings/source/opening", lit2322_40F190);
INCLUDE_RODATA("asm/demo/nonmatchings/source/opening", lit2323_40F1A0);
INCLUDE_RODATA("asm/demo/nonmatchings/source/opening", lit2324_40F1B0);
INCLUDE_RODATA("asm/demo/nonmatchings/source/opening", lit2325_40F1C0);
INCLUDE_RODATA("asm/demo/nonmatchings/source/opening", lit2326_40F1D0);
INCLUDE_RODATA("asm/demo/nonmatchings/source/opening", lit2327_40F1E0);
INCLUDE_RODATA("asm/demo/nonmatchings/source/opening", lit2328_40F1F0);
INCLUDE_RODATA("asm/demo/nonmatchings/source/opening", lit2329_40F200);
INCLUDE_RODATA("asm/demo/nonmatchings/source/opening", lit2330_40F210);
INCLUDE_RODATA("asm/demo/nonmatchings/source/opening", lit2331_40F220);
INCLUDE_RODATA("asm/demo/nonmatchings/source/opening", lit2332_40F230);
INCLUDE_RODATA("asm/demo/nonmatchings/source/opening", lit2333_40F240);
INCLUDE_ASM("asm/demo/nonmatchings/source/opening", SetNewGame__17ccOpening_ControlFv);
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
INCLUDE_ASM("asm/demo/nonmatchings/source/opening", SetParodyGame__17ccOpening_ControlFv);
