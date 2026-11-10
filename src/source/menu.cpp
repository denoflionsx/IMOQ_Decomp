#include "include_asm.h"

#define MENU_IMPL
#include "source/menu.h"
#include "source/ccSaveData.h"
#include "source/common.h"
#include "source/dtmenu.h"
#include "source/mother.h"
#include "source/party.h"
#include "source/menuwin.h"
#include "system/font.h"
#include "system/libcc3d.h"
#include "system/libccs2.h"
#include "system/sprite.h"
#include "system/syslayer.h"
#include "system/system.h"
#include "system/thread.h"

class ccStrParty {
public:
    /* 0x00 */ ccClump* cmp[3];
    /* 0x0C */ ccAnm* anm[3];
}; /* size 0x18 */

extern ccMenuList menuList[89];

void fontOnFlip();
void fontOffFlip();
char** ccCheckMenuFaceName(int n);
static void ccThStrPartyDelete(void* t);

// Inferred inline API; the name is ours. Releases one flip hold on a layer.
static inline void OnFlip(ccLayer* l)
{
    if (--l->flipFlag < 0) {
        l->flipFlag = 0;
    }
}

static void ccThMenuDelete(void* m);
static void ccThMenuDeleteInstant(void* m);

INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", defPersonalTownMenu);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", defPersonalFieldMenu);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", defPersonalDungeonMenu);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", defOptionMenu_650E40);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", defPartyMenu);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", defSkillMenu);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", defItemMenu);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", defSellMenu);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", defContMenu);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", defSpcMenu);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", defPcMenu);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", defVenderMenu);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", defRecorderMenu);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", defFairyshopMenu);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", defBreederMenu);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", defGateMenu);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", defOtonainuMenu);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", defInuMenu);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", defDialogMenu_650F70);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", defPersonalMenuT);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", defPartyMenuT);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", defGateMenuT);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", defPersonalMenuTS);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", defSkillMenuT);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", menuElementData);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", dataDrainErosionTbl);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", virusCol);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", lit4694);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", lit4839_6516B0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", btInChatAct);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", timeIdolItem);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", lit20704);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", hackCrystalOn);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", hackCrystalOnF);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", hackCrystalOff);

static void ccThMenuDelete(void* m)
{
    delete (ccMenuCtrl*)m;
    ccMenu = 0;
}
static void ccThMenuDeleteInstant(void* m)
{
    ccMenuCtrl* mc;

    mc = (ccMenuCtrl*)m;
    if (mc->still) {
        mc->StillOff();
    }
}
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", lit1053_6DFF48);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", lit1054_6DFF58);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", lit1055_6DFF60);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", lit1056_6DFF68);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", lit1057_6DFF70);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", lit1058_6DFF78);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", lit1059_6DFF88);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", lit1060_6DFF98);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", lit1061_6DFFA0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", lit1062_6DFFA8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", lit1063_6DFFB0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", lit1064_6DFFC0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", lit1065_6DFFC8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", lit1066_6DFFD0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", lit1067_6DFFE0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", lit1068_6DFFF0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", lit1069_6DFFF8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", lit1070_6E0008);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", lit1071_6E0010);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", lit1072_6E0018);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", lit1073_6E0028);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", lit1074_6E0038);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", lit1075_6E0048);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", lit1076_6E0058);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", lit1077_6E0060);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", lit1078_6E0068);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", lit1079_6E0070);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", lit1080_6E0078);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", lit1081_6E0080);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", lit1082_6E0088);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", lit1083_6E0098);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", lit1084_6E00A8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", lit1085_6E00B8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", lit1086_6E00C0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", lit1087_6E00C8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", lit1088_6E00D8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", lit1089_6E00E8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", lit1090_6E00F8);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", lit1091_6E0108);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", lit1092_6E0110);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", lit1093_6E0120);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", lit1094_6E0128);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", lit1095_6E0130);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", lit1096_6E0140);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", lit1097_6E0158);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", lit1098_6E0168);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", __ct__10ccMenuCtrlFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", __dt__10ccMenuCtrlFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", InitMenuList__10ccMenuCtrlFv);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", panelFlashTbl);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", lit3233);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", Disp__10ccMenuCtrlFv);
void ccMenuCtrl::SetPanelBure(int id, short bure)
{
    if (id >= 0 && id < 3) {
        panelBure[id] = bure;
    }
    panelFlash[id] = 4;
}
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", ExceptionDisp__10ccMenuCtrlFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", ConditionIconDisp__10ccMenuCtrlFP6ccCharffi);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", FacePanelDisp__10ccMenuCtrlFffiiiiiiiii);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", LevelDisp__10ccMenuCtrlFffii);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", ParameterDisp__10ccMenuCtrlFffP15ccBattleAbilityP15ccBattleAbilityP11ccAttributeP11ccAttributeP11ccToleranceP11ccTolerance);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", SkillDisp__10ccMenuCtrlFffPs);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", BeffDisp__10ccMenuCtrlFffP11ccConditionP11ccCondition);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", BeffDisp__10ccMenuCtrlFffP14ccBattleEffectP14ccBattleEffect);
void ccMenuCtrl::StillOff()
{
    still = 0;
    fontOnFlip();
    menuLayer->OnFlipExcept();
}
// Freezes the scene behind the menu: stops layer flipping except for the menu's own layers.
void ccMenuCtrl::StillOn()
{
    still = 1;
    fontOffFlip();
    menuLayer->OffFlipExcept();
    OnFlip(menuNoiz->noizLayer);
    OnFlip(&ccSys->stillLayer);
    OnFlip(game->layer);
}
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", OpenMenu__10ccMenuCtrlFi);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", OpenMenuNWD__10ccMenuCtrlFi);
void ccMenuCtrl::CloseMenu()
{
    menuNext = -1;
    menuStatus = 3;
    bgStatus = 3;
    if (still == 1) {
        ccWakeAllThread();
        Disp();
        ccBreathThread(1);
        StillOff();
    }
    else {
        Disp();
        ccBreathThread(1);
    }
    firstTime = 0;
}
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", CloseMenuDisp__10ccMenuCtrlFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", ChangeMenu__10ccMenuCtrlFv);
void ccMenuCtrl::ChangeMenu(int m)
{
    menuNext = m;
    menuList[menuNext].prev = menu;
    proccess = 0;
    waitCount = 0;
    menuStatus = 3;
    firstTime = 0;
    menuWindow->InitCursol(1);
    menuWindowPr->InitCursol(1);
}
// The open menu, or 88 while a menu change is pending.
int ccMenuCtrl::CheckMenuType()
{
    int n;

    n = menu;
    if (n != menuNext) {
        n = 88;
    }
    return n;
}
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", Select__10ccMenuCtrlFiii);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", SelectScr__10ccMenuCtrlFiii);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", SelectXY__10ccMenuCtrlFiiiiiii);
void ccMenuCtrl::SetMenuFace(int code)
{
    int num;
    char** strC;

    num = ccPartyManager.CheckMemberID(code);
    if (num != -1) {
        strC = ccCheckMenuFaceName(code);
        if (strC) {
            menuFace[num]->SetTex(strC[0], strC[1], 1);
        }
    }
}
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", SetMerchantCamera__10ccMenuCtrlFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", SetFountainCamera__10ccMenuCtrlFv);
// Shows protect marker pn on c for 60 frames, in the first free slot.
void ccMenuCtrl::SetProtect(int pn, ccChar* c)
{
    int i;

    if (!c->condition.dead) {
        for (i = 0; i < 12; i++) {
            if (!protectCnt[i]) {
                protectCnt[i] = 60;
                protect[i] = pn;
                protectChar[i] = c;
                break;
            }
        }
    }
}
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", SetSkillList__10ccMenuCtrlFiiPsi);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", SetItemList__10ccMenuCtrlFiiP10ccItemListi);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", SetImportantItemList__10ccMenuCtrlFiP10ccItemListi);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", SetPlItemList__10ccMenuCtrlFiP10ccItemListi);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", lit3724);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", AddSpcItem__10ccMenuCtrlFP6ccChariiii);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", AddSpcItemSub__10ccMenuCtrlFP6ccChariii);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", ccThMenu__FPv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", SystemMenu__10ccMenuCtrlFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", ChatMenu__10ccMenuCtrlFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", ChatMenuDisp__10ccMenuCtrlFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", ChatMenu1__10ccMenuCtrlFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", ChatMenu2__10ccMenuCtrlFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", ChatMenu3__10ccMenuCtrlFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", SkillMenu__10ccMenuCtrlFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", SkillMenuDisp__10ccMenuCtrlFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", ItemMenu__10ccMenuCtrlFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", ItemMenuDisp__10ccMenuCtrlFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", ImportantItemMenu__10ccMenuCtrlFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", ImportantItemMenuDisp__10ccMenuCtrlFv);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", lit7961);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", lit7962);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", ThrowItemMenu__10ccMenuCtrlFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", ThrowItemMenuDisp__10ccMenuCtrlFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", TargetMenu__10ccMenuCtrlFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", DataDrainMenu__10ccMenuCtrlFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", DataDrainSubMenu__10ccMenuCtrlFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", StreamMenu__10ccMenuCtrlFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", StatusMenu__10ccMenuCtrlFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", StatusMenuDisp__10ccMenuCtrlFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", EquipmentMenu__10ccMenuCtrlFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", EquipmentMenuDisp__10ccMenuCtrlFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", ccThEquipMenu__FP6ccTscb);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", ccEquipChangeMenuSub__FiP11ccConditionP18ccCharParamElementPsii);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", EquipStatusMenu__10ccMenuCtrlFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", EquipStatusMenuDisp__10ccMenuCtrlFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", PartyMenu__10ccMenuCtrlFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", PartyInMenu__10ccMenuCtrlFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", PartyInMenuDisp__10ccMenuCtrlFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", ccThPartyAdd__FP6ccTscb);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", PartyOutMenu__10ccMenuCtrlFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", PartyDisbandMenu__10ccMenuCtrlFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", GateoutMenu__10ccMenuCtrlFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", LogoutMenu__10ccMenuCtrlFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", ControllerMenu__10ccMenuCtrlFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", ccThControllerMenu__FP6ccTscb_53D500);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", ControllerMenuDisp__10ccMenuCtrlFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", VibrationMenu__10ccMenuCtrlFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", VibrationMenuDisp__10ccMenuCtrlFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", ScreenMenu__10ccMenuCtrlFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", ScreenMenuDisp__10ccMenuCtrlFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", SoundMenu__10ccMenuCtrlFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", SoundMenuDisp__10ccMenuCtrlFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", ResetMenu__10ccMenuCtrlFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", DataDrainDemoMenu__10ccMenuCtrlFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", DataDrainDemoMenuDisp__10ccMenuCtrlFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", VoiceMenu__10ccMenuCtrlFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", VoiceMenuDisp__10ccMenuCtrlFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", StrwinMenu__10ccMenuCtrlFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", StrwinMenuDisp__10ccMenuCtrlFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", SpcMenu__10ccMenuCtrlFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", PcMenu__10ccMenuCtrlFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", NpcMenu__10ccMenuCtrlFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", VenderMenu__10ccMenuCtrlFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", RecorderMenu__10ccMenuCtrlFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", FairyshopMenu__10ccMenuCtrlFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", BreederMenu__10ccMenuCtrlFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", GetItemMenu__10ccMenuCtrlFv);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", lit12317);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", lit12318);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", lit13687);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", lit13688);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", AreaItem__10ccMenuCtrlFii);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", ReplaceItemMenu__10ccMenuCtrlFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", ItemStatusMenu__10ccMenuCtrlFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", ItemStatusMenuDisp__10ccMenuCtrlFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", ItemBoxMenu__10ccMenuCtrlFv);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", lit13904);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", TrapBoxMenu__10ccMenuCtrlFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", SymbolMenu__10ccMenuCtrlFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", VirusMenu__10ccMenuCtrlFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", ItemObjMenu__10ccMenuCtrlFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", TrapObjMenu__10ccMenuCtrlFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", ItemIdolMenu__10ccMenuCtrlFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", TimeIdolMenu__10ccMenuCtrlFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", FountainMenu__10ccMenuCtrlFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", FountainMenu2__10ccMenuCtrlFv);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", lit14442);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", FountainMenu3__10ccMenuCtrlFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", FountainMenuDisp2__10ccMenuCtrlFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", FountainMenuDisp3__10ccMenuCtrlFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", FoodMenu__10ccMenuCtrlFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", NorainuMenu__10ccMenuCtrlFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", OtonainuMenu__10ccMenuCtrlFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", InuMenu__10ccMenuCtrlFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", InuMenuDisp__10ccMenuCtrlFv);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", lit15433);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", BreedingMenu__10ccMenuCtrlFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", BreedingMenuDisp__10ccMenuCtrlFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", TalkMenu__10ccMenuCtrlFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", TradeMenu__10ccMenuCtrlFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", TradeSubMenu__10ccMenuCtrlFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", TradeMenuDisp__10ccMenuCtrlFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", PresentMenu__10ccMenuCtrlFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", PresentMenuDisp__10ccMenuCtrlFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", SellMenu__10ccMenuCtrlFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", SellMenuDisp__10ccMenuCtrlFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", BuyMenu__10ccMenuCtrlFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", BuyMenuDisp__10ccMenuCtrlFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", RecordMenu__10ccMenuCtrlFv);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", lit19316);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", RecordMenuDisp__10ccMenuCtrlFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", ItemDepositMenu__10ccMenuCtrlFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", ItemDepositMenuDisp__10ccMenuCtrlFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", ItemDrawMenu__10ccMenuCtrlFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", ItemDrawMenuDisp__10ccMenuCtrlFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", GateMenu__10ccMenuCtrlFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", GtRandomMenu__10ccMenuCtrlFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", GtNewMenu__10ccMenuCtrlFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", ccGetGtNewColor__Fiiiiiii);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", GtNewMenuDisp__10ccMenuCtrlFv);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", lit20392);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", lit20393);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", lit21514);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", GtListMenu__10ccMenuCtrlFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", GtListMenuDisp__10ccMenuCtrlFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", GtRecordMenu__10ccMenuCtrlFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", GtRecordMenuDisp__10ccMenuCtrlFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", GtTownMenu__10ccMenuCtrlFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", GtTownMenuDisp__10ccMenuCtrlFv);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", lit22201);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", lit22202);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", lit22203);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", lit22204);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", lit22205);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", lit22206);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", lit22207);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", lit22208);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", lit22209);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", lit22210);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", lit22211);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", lit22212);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", lit22213);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", lit22214);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", lit22215);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", lit22216);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", lit22217);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", lit22218);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", lit22219);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", lit22220);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", lit22221);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", lit22222);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", lit22223);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", lit22224);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", lit22225);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", lit22226);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", lit22227);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", lit22228);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", lit22229);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", lit22230);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", lit22231);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", lit22232);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", lit22233);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", lit22234);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", lit22235);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", lit22236);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", lit22237);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", lit22238);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", lit22239);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", lit22240);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", lit22241);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", lit22242);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", lit22243);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", lit22244);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", lit22245);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", lit22246);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", lit22247);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", lit22248);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", __ct__10ccHackMenuFP8ccStream);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", lit22357);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", lit22358);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", lit22359);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", lit22360);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/menu", lit22361);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", Draw__10ccHackMenuFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", Select__10ccHackMenuFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", GtHackMenu__10ccMenuCtrlFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", ccThGtHackMenu__FP6ccTscb);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", GtHackMenuDisp__10ccMenuCtrlFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", PersonalMenuT__10ccMenuCtrlFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", PartyMenuT__10ccMenuCtrlFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", PartyInMenuT__10ccMenuCtrlFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", GateMenuT__10ccMenuCtrlFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", GtNewMenuT__10ccMenuCtrlFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", PersonalMenuTS__10ccMenuCtrlFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", SkillMenuT__10ccMenuCtrlFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", TargetMenuT__10ccMenuCtrlFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", ChatMenuT__10ccMenuCtrlFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", ItemBoxMenuT__10ccMenuCtrlFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", TransFieldMenu__10ccMenuCtrlFv);
void ccOpenGameOverMenu()
{
    game->ChangeRequest(1, 7);
}
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", AreaInfoMenu__10ccMenuCtrlFv);
// Face-panel stream and clump names per character; row 18 is the alternate player set.
static char* menuFaceCcsList[38] = {
    "xwin_f00", "TEX_xwin_f00",
    "xwin_f00", "TEX_xwin_f01",
    "xwin_f00", "TEX_xwin_f02",
    "xwin_f00", "TEX_xwin_f03",
    "xwin_f00", "TEX_xwin_f04",
    "xwin_f00", "TEX_xwin_f05",
    "xwin_f00", "TEX_xwin_f06",
    "xwin_f00", "TEX_xwin_f07",
    "xwin_f00", "TEX_xwin_f08",
    "xwin_f00", "TEX_xwin_f09",
    "xwin_f00", "TEX_xwin_f10",
    "xwin_f00", "TEX_xwin_f11",
    "xwin_f00", "TEX_xwin_f12",
    "xwin_f00", "TEX_xwin_f13",
    "xwin_f00", "TEX_xwin_f14",
    "xwin_f00", "TEX_xwin_f15",
    "xwin_f00", "TEX_xwin_f16",
    "xwin_f00", "TEX_xwin_f17",
    "xwin_f00", "TEX_xwin_f18",
};
// Retail keeps both tables static; they stay visible until ccThStrParty links from C.
char* spcAnmTbl[18] = {
    "ANM_ctu1nut2",
    "ANM_cbu3nut2",
    "ANM_cbu4nut2",
    "ANM_cbu2nut2",
    "ANM_chb2nut2",
    "ANM_cla1nut2",
    "ANM_cbu1nut2",
    "ANM_ctu3nut2",
    "ANM_cha1nut2",
    "ANM_cwm3nut2",
    "ANM_cwm1nut2",
    "ANM_ctu2nut2",
    "ANM_cbu5nut2",
    "ANM_cla2nut2",
    "ANM_cha2nut2",
    "ANM_chb1nut2",
    "ANM_cwm4nut2",
    "ANM_cwm2nut2",
};
char* spcDmyTbl[3] = {
    "OBJ_dmy_spc0",
    "OBJ_dmy_spc1",
    "OBJ_dmy_spc2",
};
// Character 0 uses the alternate face set (row 18) until the player colour is chosen.
char** ccCheckMenuFaceName(int n)
{
    if (n == 0 && !saveData->plcol) {
        n = 18;
    }
    return &menuFaceCcsList[n * 2];
}
char** ccCheckMenuFaceNameParty(int n)
{
    int id;

    id = ccPartyManager.memberID[n];
    if (id == -1) {
        return 0;
    }
    if (id == 0 && !saveData->plcol) {
        id = 18;
    }
    return &menuFaceCcsList[id * 2];
}
// Colour for a stat shown against its base: 20 when raised, 23 when lowered, 7 when equal.
int ccGetParamColor(int n0, int n1)
{
    if (n0 > 990) {
        n0 = 990;
    }
    if (n1 > 990) {
        n1 = 990;
    }
    if (n0 > n1) {
        return 20;
    }
    if (n0 < n1) {
        return 23;
    }
    return 7;
}
// Gauge colour by the percentage n is of m.
int ccGetNowMaxColor(int n, int m)
{
    int col;

    n = n * 100 / m;
    if (n < 20) {
        col = 2;
    }
    else if (n < 40) {
        col = 23;
    }
    else if (n < 60) {
        col = 6;
    }
    else {
        col = 22;
    }
    return col;
}
static void ccThStrPartyDelete(void* t)
{
    ccStrParty* wk;
    int i;

    wk = (ccStrParty*)t;
    for (i = 0; i < 3; i++) {
        delete wk->anm[i];
        delete wk->cmp[i];
    }
    delete wk;
}
INCLUDE_ASM("asm/gcmn/nonmatchings/source/menu", ccThStrParty__FP6ccTscb);
