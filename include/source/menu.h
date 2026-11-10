#ifndef MENU_H
#define MENU_H

#include "source/common.h"

class ccChar;
class ccFont;
class ccKanji;
class ccLayer;
class ccMenuWindow;
class ccNoiz;
class ccScFade;
class ccSprite;
class ccTscb;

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
    /* 0xA0 */ signed short settingKanjiSend[8];
    /* 0xB0 */ ccFont* menuFont;
    /* 0xB4 */ ccFont* flyFont;
    /* 0xB8 */ ccScFade* menuFade;
    /* 0xBC */ ccSprite* menuFace[4];
    /* 0xCC */ ccSprite* menuIcon;
    /* 0xD0 */ ccSprite* itemIcon;
    /* 0xD4 */ ccSprite* conIcon;
    /* 0xD8 */ ccSprite* menuBg;
    /* 0xDC */ ccSprite* menuDrain;
    /* 0xE0 */ ccSprite* menuProtect;
    /* 0xE4 */ ccSprite* menuMask;
    /* 0xE8 */ ccNoiz* menuNoiz;
    /* 0xEC */ int reverseHead;
    /* 0xF0 */ signed short streamFlag;
    /* 0xF2 */ signed short streamNum;
    /* 0xF4 */ signed short plAttack;
    /* 0xF6 */ signed short talkNum;
    /* 0xF8 */ signed short firstTime;
    /* 0xFA */ signed short talkTradeFlag;
    /* 0xFC */ signed short talkLoopCnt;
    /* 0xFE */ signed short forbid;
    /* 0x100 */ signed short forbidChatExcept;
    /* 0x102 */ signed short targetForbid;
    /* 0x104 */ signed short interNoiz;
    /* 0x106 */ signed short chatMember;
    /* 0x108 */ signed short chatAction;
    /* 0x10A */ signed short chatSkill;
    /* 0x10C */ signed short equipSpcNum;
    /* 0x10E */ signed short chatEquipStatus[2];
    /* 0x112 */ ccEquipment chatEquip[2];
    /* 0x12A */ signed short mailCnt;
    /* 0x12C */ signed short protect[12];
    /* 0x144 */ signed short protectCnt[12];
    /* 0x15C */ ccChar* protectChar[12];
    /* 0x18C */ int temp[8];
    /* 0x1AC */ int drainItem[17];
    /* 0x1F0 */ int drainItemCnt;
    /* 0x1F4 */ ccChar* subTarget[16];
    /* 0x234 */ ccChar* dummyTarget;
    /* 0x238 */ int itemNum;
    /* 0x23C */ int trapNum;

    void Disp();
    void CloseMenuDisp();
    void ChangeMenu(int m);
    void StillOn();
    void StillOff();
    int CheckMenuType();
#ifdef GAMECTRL_IMPL
    void CloseMenu();
#endif
#ifdef EVMNG_IMPL
    void SetMenuFace(int code);
    int AddSpcItem(ccChar* spc, int ca, int id, int num, int tf);
#endif
#ifdef CCMENU_PANEL_BURE
    // Provisional header boundary: extra declarations change MWCC literal ordering.
    void SetPanelBure(int n, short t);
#endif
#ifdef CCMENU_SET_PROTECT
    // Provisional header boundary: extra declarations change MWCC literal ordering.
    void SetProtect(int sw, ccChar* ch);
#endif
}; /* size 0x240 */
typedef char check_size_ccMenuCtrl[sizeof(ccMenuCtrl) == 0x240 ? 1 : -1];

extern ccMenuCtrl* ccMenu;

void ccOpenGameOverMenu();

#endif
