#line 2 "D:\\usr\\RpgUS\\prog\\source\\menu.h"
#ifndef MENU_H
#define MENU_H

#include "source/common.h"
#include "source/menuwin.h"

class ccFont;
class ccKanji;
class ccLayer;
class ccScFade;
class ccSprite;
class ccTscb;
class ccItemList;

class ccMenuCtrl {
public:
    /* 0x00 */ unsigned char panelBure[3];
    /* 0x03 */ unsigned char panelFlash[3];
    /* 0x06 */ signed short menu;
    /* 0x08 */ signed short menuNext;
    /* 0x0A */ signed short menuStatus;
    /* 0x0C */ signed short panelStatus;
    /* 0x0E */ signed short bgStatus;
    /* 0x10 */ signed short mapStatus;
    /* 0x12 */ signed short drainStatus;
    /* 0x14 */ signed short openReqNum;
    /* 0x16 */ signed short mode;
    /* 0x18 */ signed short still;
    /* 0x1A */ signed short proccess;
    /* 0x1C */ signed short waitCount;
    /* 0x1E */ signed short exceptionDisp;
    /* 0x20 */ signed short battleCnt;
    /* 0x22 */ signed short teachCnt;
    /* 0x24 */ signed short cursolInit;
    /* 0x26 */ signed short cursolOff;
    /* 0x28 */ signed short fade;
    /* 0x2A */ signed short bgCol;
    /* 0x2C */ signed short faceNum;
    /* 0x30 */ ccTscb* tscb;
    /* 0x34 */ int alpha;
    /* 0x38 */ int kanjiAlpha;
    /* 0x3C */ int targetAlpha;
    /* 0x40 */ int panelAlpha;
    /* 0x44 */ int bgAlpha;
    /* 0x48 */ int mapAlpha;
    /* 0x4C */ int cursolAlpha;
    /* 0x50 */ int drainAlpha;
    /* 0x54 */ ccChar* cursolTarget;
    /* 0x58 */ ccLayer* menuLayer;
    /* 0x5C */ ccMenuWindow* menuWindow;
    /* 0x60 */ ccMenuWindow* menuWindowPr;
    /* 0x64 */ ccSprite* menuWindowA;
    /* 0x68 */ ccSprite* eneLife;
    /* 0x6C */ ccSprite* targetCursol;
    /* 0x70 */ ccKanji* menuKanji;
    /* 0x74 */ ccKanji* menuKanjiPr;
    /* 0x78 */ ccKanji* nameKanji;
    /* 0x7C */ ccKanji* nameKanjiPr;
    /* 0x80 */ ccKanji* settingKanji[8];
#ifndef VERSION_JP
    /* 0xA0 */ signed short settingKanjiSend[8];
#endif
    /* 0xB0, JP 0xA0 */ ccFont* menuFont;
    /* 0xB4, JP 0xA4 */ ccFont* flyFont;
    /* 0xB8, JP 0xA8 */ ccScFade* menuFade;
    /* 0xBC, JP 0xAC */ ccSprite* menuFace[4];
    /* 0xCC, JP 0xBC */ ccSprite* menuIcon;
    /* 0xD0, JP 0xC0 */ ccSprite* itemIcon;
    /* 0xD4, JP 0xC4 */ ccSprite* conIcon;
    /* 0xD8, JP 0xC8 */ ccSprite* menuBg;
    /* 0xDC, JP 0xCC */ ccSprite* menuDrain;
    /* 0xE0, JP 0xD0 */ ccSprite* menuProtect;
    /* 0xE4, JP 0xD4 */ ccSprite* menuMask;
    /* 0xE8, JP 0xD8 */ ccNoiz* menuNoiz;
    /* 0xEC, JP 0xDC */ int reverseHead;
    /* 0xF0, JP 0xE0 */ signed short streamFlag;
    /* 0xF2, JP 0xE2 */ signed short streamNum;
    /* 0xF4, JP 0xE4 */ signed short plAttack;
    /* 0xF6, JP 0xE6 */ signed short talkNum;
    /* 0xF8, JP 0xE8 */ signed short firstTime;
#ifndef VERSION_JP
    /* 0xFA */ signed short talkTradeFlag;
    /* 0xFC */ signed short talkLoopCnt;
#endif
    /* 0xFE, JP 0xEA */ signed short forbid;
    /* 0x100, JP 0xEC */ signed short forbidChatExcept;
    /* 0x102, JP 0xEE */ signed short targetForbid;
    /* 0x104, JP 0xF0 */ signed short interNoiz;
    /* 0x106, JP 0xF2 */ signed short chatMember;
    /* 0x108, JP 0xF4 */ signed short chatAction;
    /* 0x10A, JP 0xF6 */ signed short chatSkill;
    /* 0x10C, JP 0xF8 */ signed short equipSpcNum;
    /* 0x10E, JP 0xFA */ signed short chatEquipStatus[2];
    /* 0x112, JP 0xFE */ ccEquipment chatEquip[2];
    /* 0x12A, JP 0x116 */ signed short mailCnt;
#ifndef VERSION_JP
    // Adult grunties counted when the menu opens in town
    /* 0x12C */ signed short pgRaceAdult;
#endif
    /* 0x12E, JP 0x118 */ signed short protect[12];
    /* 0x146, JP 0x130 */ signed short protectCnt[12];
    /* 0x160, JP 0x148 */ ccChar* protectChar[12];
    /* 0x190, JP 0x178 */ int temp[8];
    /* 0x1B0, JP 0x198 */ int drainItem[17];
    /* 0x1F4, JP 0x1DC */ int drainItemCnt;
    /* 0x1F8, JP 0x1E0 */ ccChar* subTarget[16];
#ifndef VERSION_JP
    /* 0x238 */ ccChar* dummyTarget;
#ifndef VERSION_US
    // Set while an idol is used from the menu; party chat commands wait for it
    /* 0x23C */ int boxOpen;
#endif
#endif
    /* 0x240, US 0x23C, JP 0x220 */ int itemNum;
    /* 0x244, US 0x240, JP 0x224 */ int trapNum;

    ccMenuCtrl();
    ~ccMenuCtrl();

#ifndef VERSION_US
    void OpenMenuReq(int n, int m)
    {
        openReqNum = n;
        mode = m;
        firstTime = 1;
    }
#endif
    void InitMenuList();
    void Disp();
    void SetPanelBure(int id, short bure);
    void ExceptionDisp();
    void ConditionIconDisp(ccChar* cmnd, float x, float y, int a);
    void FacePanelDisp(float x, float y, int a, int cnum, int id, int hp, int mhp, int sp, int msp, int fcol, int fcol2);
    void LevelDisp(float x, float y, int cnum, int wf);
    void ParameterDisp(float x, float y, ccBattleAbility* btr, ccBattleAbility* bto, ccAttribute* atr, ccAttribute* ato, ccTolerance* tor, ccTolerance* too);
    void SkillDisp(float x, float y, short* sklist);
    void BeffDisp(float x, float y, ccCondition* cono, ccCondition* con);
    void BeffDisp(float x, float y, ccBattleEffect* cono, ccBattleEffect* con);
    void StillOff();
    void StillOn();
    void OpenMenu(int t);
    void OpenMenuNWD(int t);
    void CloseMenu();
    void CloseMenuDisp();
    void ChangeMenu();
    void ChangeMenu(int m);
    int CheckMenuType();
#ifdef VERSION_JP
    int Select(int pn, int lim);
#else
    int Select(int pn, int lim, int af);
#endif
    int SelectScr(int pn, int lim, int ofs);
    int SelectXY(int x0, int x1, int y0, int y1, int lim, int xs, int ys);
    void SetMenuFace(int code);
    void SetMerchantCamera();
    void SetFountainCamera();
    void SetProtect(int pn, ccChar* c);
    void SetSkillList(int sid, int ca, short* sklist, int flag);
    void SetItemList(int sid, int ca, ccItemList* itlist, int flag);
    void SetImportantItemList(int ca, ccItemList* itlist, int flag);
    void SetPlItemList(int ca, ccItemList* itlist, int flag);
    int AddSpcItem(ccChar* spc, int ca, int id, int num, int tf);
    void AddSpcItemSub(ccChar* spc, int ca, int id, int num);
    void SystemMenu();
    void ChatMenu();
    void ChatMenuDisp();
    void ChatMenu1();
    void ChatMenu2();
    void ChatMenu3();
    void SkillMenu();
    void SkillMenuDisp();
    void ItemMenu();
    void ItemMenuDisp();
    void ImportantItemMenu();
    void ImportantItemMenuDisp();
    void ThrowItemMenu();
    void ThrowItemMenuDisp();
    void TargetMenu();
    void DataDrainMenu();
    void DataDrainSubMenu();
    void StreamMenu();
    void StatusMenu();
    void StatusMenuDisp();
    void EquipmentMenu();
    void EquipmentMenuDisp();
    void EquipStatusMenu();
    void EquipStatusMenuDisp();
    void PartyMenu();
    void PartyInMenu();
    void PartyInMenuDisp();
    void PartyOutMenu();
    void PartyDisbandMenu();
    void GateoutMenu();
    void LogoutMenu();
    void ControllerMenu();
    void ControllerMenuDisp();
    void VibrationMenu();
    void VibrationMenuDisp();
    void ScreenMenu();
    void ScreenMenuDisp();
    void SoundMenu();
    void SoundMenuDisp();
    void ResetMenu();
    void DataDrainDemoMenu();
    void DataDrainDemoMenuDisp();
#ifndef VERSION_JP
    void VoiceMenu();
    void VoiceMenuDisp();
    void StrwinMenu();
    void StrwinMenuDisp();
#endif
    void SpcMenu();
    void PcMenu();
    void NpcMenu();
    void VenderMenu();
    void RecorderMenu();
    void FairyshopMenu();
    void BreederMenu();
    void GetItemMenu();
    int AreaItem(int in, int ltype);
    void ReplaceItemMenu();
    void ItemStatusMenu();
    void ItemStatusMenuDisp();
    void ItemBoxMenu();
    void TrapBoxMenu();
    void SymbolMenu();
    void VirusMenu();
    void ItemObjMenu();
    void TrapObjMenu();
    void ItemIdolMenu();
    void TimeIdolMenu();
    void FountainMenu();
    void FountainMenu2();
    void FountainMenu3();
    void FountainMenuDisp2();
    void FountainMenuDisp3();
    void FoodMenu();
    void NorainuMenu();
    void OtonainuMenu();
    void InuMenu();
    void InuMenuDisp();
    void BreedingMenu();
    void BreedingMenuDisp();
    void TalkMenu();
    void TradeMenu();
    void TradeSubMenu();
    void TradeMenuDisp();
    void PresentMenu();
    void PresentMenuDisp();
    void SellMenu();
    void SellMenuDisp();
    void BuyMenu();
    void BuyMenuDisp();
    void RecordMenu();
    void RecordMenuDisp();
    void ItemDepositMenu();
    void ItemDepositMenuDisp();
    void ItemDrawMenu();
    void ItemDrawMenuDisp();
    void GateMenu();
    void GtRandomMenu();
    void GtNewMenu();
    void GtNewMenuDisp();
    void GtListMenu();
    void GtListMenuDisp();
    void GtRecordMenu();
    void GtRecordMenuDisp();
    void GtTownMenu();
    void GtTownMenuDisp();
    void GtHackMenu();
    void GtHackMenuDisp();
    void PersonalMenuT();
    void PartyMenuT();
    void PartyInMenuT();
    void GateMenuT();
    void GtNewMenuT();
    void PersonalMenuTS();
    void SkillMenuT();
    void TargetMenuT();
    void ChatMenuT();
    void ItemBoxMenuT();
    void TransFieldMenu();
    void AreaInfoMenu();
#ifndef VERSION_JP
    void PgRaceMenu();
    void PgRaceMenuDisp();
    void PgRaceRankMenu();
    void PgRaceRankMenuDisp();
    void ItemCompleteMenu();
    void ItemListMenu();
    void ItemListMenuDisp();
#endif

    void BackMenu();

    void SetMenuForbid(short f)
    {
        forbid = f;
    }

    void RequestStreamMenu(int n, int flag)
    {
        streamNum = n;
        streamFlag = flag;
#ifdef VERSION_JP
        openReqNum = 0x1048;
#else
        openReqNum = 0x104A;
#endif
        mode = 0;
        firstTime = 1;
    }

    ccLayer* GetMenuLayer()
    {
        return menuLayer;
    }

    ccScFade* GetMenuFade()
    {
        return menuFade;
    }
}; /* size 0x248, US 0x244, JP 0x228 */
#ifdef VERSION_JP
typedef char check_size_ccMenuCtrl[sizeof(ccMenuCtrl) == 0x228 ? 1 : -1];
#elif defined(VERSION_US)
typedef char check_size_ccMenuCtrl[sizeof(ccMenuCtrl) == 0x244 ? 1 : -1];
#else
typedef char check_size_ccMenuCtrl[sizeof(ccMenuCtrl) == 0x248 ? 1 : -1];
#endif

extern ccMenuCtrl* ccMenu;

void ccOpenGameOverMenu();

int ccGetNowMaxColor(int n, int m);
int ccGetParamColor(int n0, int n1);

void ccThMenu(void* data);

inline void SetPlAttack(short f, ccMenuCtrl* m)
{
    m->plAttack = f;
}

inline void SetForbid(short f, ccMenuCtrl* m)
{
    m->forbid = f;
}

inline void SetPanelStatus(ccMenuCtrl* m, short st)
{
    m->panelStatus = st;
}

inline void SetPanelStatus(short st, ccMenuCtrl* m)
{
    m->panelStatus = st;
}

inline void SetMapStatus(short st, ccMenuCtrl* m)
{
    m->mapStatus = st;
}

#endif
