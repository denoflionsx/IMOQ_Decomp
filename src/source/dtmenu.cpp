#line 2 "D:\\usr\\RpgUS\\prog\\source\\dtmenu.cpp"
#include "source/camera.h"
#include "source/ccSaveData.h"
#include "source/dtmenu.h"
#include "source/event.h"
#include "source/filelib.h"
#include "source/menumsg.h"
#include "source/menuwin.h"
#include "source/message.h"
#include "source/mother.h"
#include "source/save_menu.h"
#include "source/sdmng.h"
#include "source/sndlib.h"
#include "system/fade.h"
#include "system/font.h"
#include "system/libccs.h"
#include "system/sprite.h"
#include "system/syslayer.h"
#include "system/system.h"
#include "system/thread.h"
#include "system/thread_cleanup.h"

#ifdef VERSION_PAL
// A setting was chosen: its message stays up for a second, then the menu closes
static int settingEndFlag;
static int settingEndCnt;
enum { SETTING_END_WAIT = 30 * 5 / 6 };
#endif

ccDtMenu* dtMenu;

#ifdef VERSION_PAL
// What cancel restores
static short screenXOld;
static short screenYOld;
static int soundOld[4];
#endif

static void ccThControllerMenu(ccTscb* tscb);

static inline void SetScreenOffset(ccSaveData* sd, int x, int y)
{
    sd->screenX = x;
    sd->screenY = y;
}

static inline void SetThreadParam(ccTscb* t, int p)
{
    t->param[0] = p;
}

static inline ccMenuList* CurList(ccDtMenu* m)
{
    return &m->menuListDt[m->menu];
}

static inline char* NextName(ccDtMenu* m, short*& d)
{
    ccMenuList* l = &m->menuListDt[*d];

    d++;
    return l->element->str;
}

// Layout: disp type, width, item count, then item pages
#ifdef VERSION_JP
static signed short defOptionMenu[8] = { 7, 9, 5, 2, 3, 4, 5, 6 };
static signed short defTitleOptionMenu[7] = { 5, 9, 4, 2, 3, 4, 5 };
#elif defined(VERSION_PAL)
static signed short defOptionMenuAll[10] = { 7, 9, 7, 2, 3, 4, 5, 10, 11, 6 };
static signed short defTitleOptionMenuAll[9] = { 5, 9, 6, 2, 3, 4, 5, 10, 11 };
static signed short defOptionMenu[9] = { 7, 9, 6, 2, 3, 4, 5, 11, 6 };
static signed short defTitleOptionMenu[8] = { 5, 9, 5, 2, 3, 4, 5, 11 };
#else
static signed short defOptionMenu[10] = { 7, 9, 7, 2, 3, 4, 5, 10, 11, 6 };
static signed short defTitleOptionMenu[9] = { 5, 9, 6, 2, 3, 4, 5, 10, 11 };
#endif
static signed short defDialogMenu[5] = { 11, 6, 2, -1, -1 };
static signed short defNothingMenu[3] = { 4, 0, 0 };

#ifdef VERSION_JP
static ccMenuElement dtMenuElementData[11] = {
    { "オプション", "OPTION", defOptionMenu },
    { "オプション", 0, defTitleOptionMenu },
    { "コントローラ", 0, defNothingMenu },
    { "バイブレーション", 0, defNothingMenu },
    { "画面位置調整", 0, defNothingMenu },
    { "サウンド", 0, defNothingMenu },
    { "タイトルに戻る", 0, defDialogMenu },
    { "フェード", 0, defNothingMenu },
    { "セーブ選択", 0, defDialogMenu },
    { "セーブ", 0, defNothingMenu },
    { 0, 0, defNothingMenu },
};
#elif defined(VERSION_KR)
static ccMenuElement dtMenuElementData[13] = {
    { "옵션", "OPTION", defOptionMenu },
    { "옵션", 0, defTitleOptionMenu },
    { "컨트롤러", 0, defNothingMenu },
    { "진동", 0, defNothingMenu },
    { "화면위치조절", 0, defNothingMenu },
    { "사운드", 0, defNothingMenu },
    { "타이틀로 돌아간다", 0, defDialogMenu },
    { "\x83\x74\x83\x46\x81\x5B\x83\x68", 0, defNothingMenu },
    { "\x83\x5A\x81\x5B\x83\x75\x91\x49\x91\xF0", 0, defDialogMenu },
    { "\x83\x5A\x81\x5B\x83\x75", 0, defNothingMenu },
    { "음성", 0, defNothingMenu },
    { "영상자막", 0, defNothingMenu },
    { 0, 0, defNothingMenu },
};
#elif defined(VERSION_PAL)
#include "source/dtmenu_text.inc"

// Splits a help string into up to three lines and opens the window with them
void ccOpenInfoStr(char* str)
{
    char* str0;
    char* str1;
    char* str2;
    slong n;

    n = 1;
    str0 = ccKanjiStrSeparate(str, 0);
    str1 = ccKanjiStrSeparate(str, 1);
    str2 = ccKanjiStrSeparate(str, 2);

    if (str1 && *str1) {
        n++;
    }
    if (str2 && *str2) {
        n++;
    }

    if (n == 1) {
        ccMsg->OpenInfo(str0, 0, 0, 0, -1, -1);
    }
    else if (n == 2) {
        ccMsg->OpenInfo(str0, str1, 0, 0, -1, -1);
    }
    else {
        ccMsg->OpenInfo(str0, str1, str2, 0, -1, -1);
    }
}

void ccOpenInfoStr(char* str, int grp, int msgnum)
{
    char* str0;
    char* str1;
    char* str2;
    slong n;

    n = 1;
    str0 = ccKanjiStrSeparate(str, 0);
    str1 = ccKanjiStrSeparate(str, 1);
    str2 = ccKanjiStrSeparate(str, 2);

    if (str1 && *str1) {
        n++;
    }
    if (str2 && *str2) {
        n++;
    }

    if (n == 1) {
        ccMsg->OpenInfo(str0, 0, 0, 0, grp, msgnum);
    }
    else if (n == 2) {
        ccMsg->OpenInfo(str0, str1, 0, 0, grp, msgnum);
    }
    else {
        ccMsg->OpenInfo(str0, str1, str2, 0, grp, msgnum);
    }
}

void ccChangeInfoStr(char* str)
{
    char* str0;
    char* str1;
    char* str2;
    slong n;

    n = 1;
    str0 = ccKanjiStrSeparate(str, 0);
    str1 = ccKanjiStrSeparate(str, 1);
    str2 = ccKanjiStrSeparate(str, 2);

    if (str1 && *str1) {
        n++;
    }
    if (str2 && *str2) {
        n++;
    }

    if (n == 1) {
        ccMsg->ChangeInfo(str0, 0, 0, 0, -1, -1);
    }
    else if (n == 2) {
        ccMsg->ChangeInfo(str0, str1, 0, 0, -1, -1);
    }
    else {
        ccMsg->ChangeInfo(str0, str1, str2, 0, -1, -1);
    }
}
#else
static ccMenuElement dtMenuElementData[13] = {
    { "Options", "OPTION", defOptionMenu },
    { "Options", 0, defTitleOptionMenu },
    { "Controller", 0, defNothingMenu },
    { "Vibrate", 0, defNothingMenu },
    { "Adjust Screen", 0, defNothingMenu },
    { "Sound", 0, defNothingMenu },
    { "Title Screen", 0, defDialogMenu },
    { "\x83\x74\x83\x46\x81\x5B\x83\x68", 0, defNothingMenu },
    { "\x83\x5A\x81\x5B\x83\x75\x91\x49\x91\xF0", 0, defDialogMenu },
    { "\x83\x5A\x81\x5B\x83\x75", 0, defNothingMenu },
    { "Voiceover", 0, defNothingMenu },
    { "Movie Text", 0, defNothingMenu },
    { 0, 0, defNothingMenu },
};
#endif
static void ccThDtMenuDelete(void* p)
{
    delete (ccDtMenu*)p;
    dtMenu = 0;
}

static void ccThDtMenuDeleteInstant(void* p)
{
    if (((ccDtMenu*)p)->still) {
        ((ccDtMenu*)p)->StillOff();
    }
}

static ccFileList flContMenu = { 5, "XCONTROL.CCS" };

ccDtMenu::ccDtMenu()
{
    int i;

    menuNext = menu = -1;
    menuStatus = 0;
    proccess = 0;
    waitCount = 0;
    externFlag = 0;
    openReqNum = -1;
    still = 0;
    alpha = 0;
    noiz = 0;
    fade = -1;
    forbid = 0;
    dispFlag = 1;
    menuLayer = new ccLayer(0xF2, 0);
    ccLayer::active = menuLayer;
    {
        ccLayer* layer = menuLayer;
        float origin = 0.0f;
        float width = 512.0f;
#ifndef VERSION_JP
        float height = 384.0f;
#endif
        float centerX = 256.0f;
#ifndef VERSION_JP
        float centerY = 192.0f;
#endif
        float scaleX = 1.0f;

#ifdef VERSION_JP
        layer->SetFrame(origin, origin, width, 384.0f, centerX, 192.0f, scaleX, 0.85714287f);
#else
        layer->SetFrame(origin, origin, width, height, centerX, centerY, scaleX, 0.85714287f);
#endif
    }

    ccInitMenuWindow(menuLayer);
    menuWindow = new ccMenuWindow;
    menuWindow->SetPrim(0xC0, 0);
    menuWindow->SetDrawLayer(menuLayer);
    menuWindowA = new ccSprite;
    menuWindowA->SetPrim(0x30, 0);
    menuWindowA->CopyTex(menuWin);
    menuWindowA->SetDrawLayer(menuLayer);
    SetAlphaBlendType(menuWindowA, 1);
    menuKanji = new ccKanji(3, 0x18);
    menuKanji->SetDrawLayer(menuLayer);
    for (i = 0; i < 4; i++) {
        settingKanji[i] = new ccKanji(3, 0x20);
        settingKanji[i]->SetDrawLayer(menuLayer);
    }

    menuFont = new ccFont;
    menuFont->SetPrim(0x140, 0);
    menuFont->CopyTex(fontTex);
    menuFont->SetDrawLayer(menuLayer);
    menuFade = new ccScFade;
    menuFade->SetDrawLayer(menuLayer);
    menuMask = new ccSprite;
    menuMask->SetPrim(0x40, 0);
    menuMask->SetDrawLayer(menuLayer);
    menuNoiz = new ccNoiz;
    ccMsg = new ccMessage;
    ccMsg->layer = menuLayer;
    InitMenuList();
}

ccDtMenu::~ccDtMenu()
{
    int i;

    delete ccMsg;
    delete menuNoiz;
    delete menuMask;
    delete menuFade;
    delete menuFont;
    for (i = 0; i < 4; i++) {
        delete settingKanji[i];
    }

    delete menuKanji;
    delete menuWindowA;
    delete menuWindow;
    delete menuWin;
    delete menuLayer;
}

void ccDtMenu::InitMenuList()
{
    int i;

#ifdef VERSION_JP
    for (i = 0; i < 11; i++) {
        INIT_MENU_LIST_ENTRY(menuListDt[i], dtMenuElementData[i]);
    }
#elif defined(VERSION_PAL)
    for (i = 0; i < 13; i++) {
        if (!volumeClearFlag) {
            INIT_MENU_LIST_ENTRY(menuListDt[i], dtMenuElementData[i]);
        }
        else {
            INIT_MENU_LIST_ENTRY(menuListDt[i], dtMenuElementDataAll[i]);
        }
    }
#else
    for (i = 0; i < 13; i++) {
        INIT_MENU_LIST_ENTRY(menuListDt[i], dtMenuElementData[i]);
    }
#endif
}

void ccDtMenu::Disp()
{
    ccMenuList* ml = &menuListDt[menu];
    int i;
    int x;
    int y;
    int w;
    char* str;

    font = menuFont;
    switch (menuStatus) {
    case 0:
        alpha = 0;
        break;
    case 1:
        alpha += 12;
        if (alpha >= 128) {
            alpha = 128;
            menuStatus = 2;
        }
        break;
    case 2:
        alpha = 128;
        break;
    case 3:
        alpha -= 14;
        if (alpha <= 0) {
            alpha = 0;
            menuStatus = 0;
        }
        break;
    }

    menuWindow->SetAlpha(alpha);
    menuWindow->SetType(1);
    if (exceptionDisp) {
        ExceptionDisp();
    }

    if (alpha) {
        switch (ml->disp) {
        case 4:
            break;
        case 5:
            x = 0xC1;
            y = 0x98;
            if (game->status == 1) {
#ifdef VERSION_JP
                y += 24;
#else
                y += 12;
#endif
            }

            w = ml->x;
            break;
        case 7:
            x = 0xC1;
            y = 0x98;
            w = ml->x;
            menuWindow->SetPos(179.0f, 136.0f);
            str = ml->element->strT;
            menuWindow->DispSquare(ml->x, ml->y, str);
            break;
        case 11:
            x = 0xD6;
            y = 0x108;
            w = ml->x;
            menuWindow->SetPos(200.0f, 248.0f);
            menuWindow->DispSquare(ml->x, ml->y, 0);
            break;
        }

        if (ml->disp != 4) {
            menuKanji->SetClm(MENU_TEXT_COLUMNS, 0, 0, 1);
            for (i = 0; i < ml->y; i++) {
                menuKanji->SetColor(7);
                if (ml->select == i) {
                    if (ml->disp != 5) {
                        menuWindow->DispSelectCursol(x - 14, y + i * 20, w, ml->select, alpha, 3);
                    }

                    if (game->status == 1) {
                        menuKanji->SetColor(20);
                    }
                }

                menuKanji->SetAlpha(alpha);
                if (game->status == 1) {
                    menuKanji->SetPos(x, y + i * 24);
                }
                else if (ml->disp == 10) {
                    menuKanji->SetPos(x + 14, y + i * 20);
                }
                else {
                    menuKanji->SetPos(x, y + i * 20);
                }

                menuKanji->MakePacket(i, 1);
            }
        }
    }

    ccMsg->Disp();
    menuKanji->SendPacket();
    for (i = 0; i < 4; i++) {
        settingKanji[i]->SendPacket();
    }

    menuFont->SendPacket();
    menuWindowA->SendPacket();
    menuWindow->SendPacket();
    menuMask->SendPacket();
    menuWin->Trans();
    menuFade->SendPacket();
    menuNoiz->Draw();
    font = fontDef;
}

void ccDtMenu::ExceptionDisp()
{
    switch (menu) {
    case 2:
        ControllerMenuDisp();
        break;
    case 3:
        VibrationMenuDisp();
        break;
    case 4:
        ScreenMenuDisp();
        break;
    case 5:
        SoundMenuDisp();
        break;
    case 9:
        SaveMenuDisp();
        break;
#ifndef VERSION_JP
    case 10:
        VoiceMenuDisp();
        break;
    case 11:
        StrwinMenuDisp();
        break;
#endif
    }
}

void ccDtMenu::StillOff()
{
    still = 0;
    fontOnFlip();
    menuLayer->OnFlipExcept();
}

void ccDtMenu::OpenMenu(short n)
{
    openReqNum = -1;
    menu = menuNext = n;
    menuListDt[menu].prev = -1;
    menuStatus = 1;
    proccess = 0;
    waitCount = 0;
    if (game->GetStatus() != 1) {
        if (!still) {
            ccSleepAllThread();
            still = 1;
            fontOffFlip();
            menuLayer->OffFlipExcept();
            DecFlip(menuNoiz->noizLayer);
            DecFlip(&ccSys->stillLayer);
            DecFlip(game->layer);
        }

        if (menu != 7) {
            ccSeOn(0x10);
        }
    }

    menuWindow->InitCursol(0);
    externFlag = 0;
}

int ccDtMenu::CheckMenuType()
{
#ifdef VERSION_JP
    return menu != menuNext ? 10 : menu;
#else
    return menu != menuNext ? 12 : menu;
#endif
}

// Flag bit 1: clamp instead of wrap
void ccDtMenu::Select(int a, int flag)
{
    ccMenuList* ml = &menuListDt[menu];

    if (ml->y > 0) {
        if (ccSys->pad[0].repeat & 0x1000) {
            ml->select--;
            ccSeOn(0x11);
        }
        else if (ccSys->pad[0].repeat & 0x4000) {
            ml->select++;
            ccSeOn(0x11);
        }

        if (ml->select < 0) {
            if (flag & 2) {
                ml->select = 0;
            }
            else {
                ml->select = ml->y - 1;
            }
        }
        else if (ml->select >= ml->y) {
            if (flag & 2) {
                ml->select = ml->y - 1;
            }
            else {
                ml->select = 0;
            }
        }
    }
}

// Flag bit 0 clamps x, bit 1 clamps y, instead of wrapping
void ccDtMenu::SelectXY(int xmin, int xmax, int ymin, int ymax, int flag, int dx, int dy)
{
    ccMenuList* ml = &menuListDt[menu];

    if (ccSys->pad[0].repeat & 0x4000) {
        ccSeOn(0x11);
        ml->sy += dy;
        if (ml->sy > ymax) {
            if (flag & 2) {
                ml->sy = ymax;
            }
            else {
                ml->sy = ymin;
            }
        }
    }
    else if (ccSys->pad[0].repeat & 0x1000) {
        ccSeOn(0x11);
        ml->sy -= dy;
        if (ml->sy < ymin) {
            if (flag & 2) {
                ml->sy = ymin;
            }
            else {
                ml->sy = ymax;
            }
        }
    }

    if (ccSys->pad[0].repeat & 0x2000) {
        ccSeOn(0x11);
        ml->sx += dx;
        if (ml->sx > xmax) {
            if (flag & 1) {
                ml->sx = xmax;
            }
            else {
                ml->sx = xmin;
            }
        }
    }
    else if (ccSys->pad[0].repeat & 0x8000) {
        ccSeOn(0x11);
        ml->sx -= dx;
        if (ml->sx < xmin) {
            if (flag & 1) {
                ml->sx = xmin;
            }
            else {
                ml->sx = xmax;
            }
        }
    }
}

// Switches pages once the old one has closed
#ifdef VERSION_JP
static inline void ChangeMenu(ccDtMenu* m)
{
    if (m->CheckMenuType() == 10) {
#else
static inline void ChangeMenu()
{
    if (dtMenu->CheckMenuType() == 12) {
        ccDtMenu* m = dtMenu;
#endif
        if (m->menuStatus == 0) {
            m->menu = m->menuNext;
            if (m->menu != -1) {
                m->menuStatus = 1;
            }
        }

        m->menuWindow->InitCursol(1);
    }
}

void ccThDtMenu(void* data)
{
    ccTscb* tscb = (ccTscb*)data;

    tscb->name = "DT MENU";
    tscb->mask |= 2;
#ifdef VERSION_PAL
    while (!bootCheckEndFlag) {
        tscb->Breath(1);
    }
#endif
    dtMenu = new ccDtMenu;
    SetDeleteFunc(tscb, ccThDtMenuDelete, dtMenu);
    SetInstantFunc(tscb, ccThDtMenuDeleteInstant, dtMenu);
    while (1) {
        tscb->Breath(1);
        if (dtMenu->openReqNum >= 0) {
            dtMenu->OpenMenu(dtMenu->GetOpenReqNum());
        }

#ifdef VERSION_JP
        ChangeMenu(dtMenu);
#else
        ChangeMenu();
#endif
        switch (dtMenu->CheckMenuType()) {
        case -1:
            if (game->enableReset && game->GetStatus() != 1 && (ccSys->pad[0].push & SCE_PADstart) && !dtMenu->forbid && eventMng->CheckOperate(11, 0)
                && eventMng->CheckOperate(0x1C, 0)) {
                dtMenu->OpenMenu(0);
            }
            break;
        case 0:
            dtMenu->SystemMenu();
            break;
        case 1:
            dtMenu->SystemMenu();
            break;
        case 2:
            dtMenu->ControllerMenu();
            break;
        case 3:
            dtMenu->VibrationMenu();
            break;
        case 4:
            dtMenu->ScreenMenu();
            break;
        case 5:
            dtMenu->SoundMenu();
            break;
        case 6:
            dtMenu->ResetMenu();
            break;
#ifndef VERSION_JP
        case 10:
            dtMenu->VoiceMenu();
            break;
        case 11:
            dtMenu->StrwinMenu();
            break;
#endif
        case 7:
            dtMenu->FadeMenu();
            break;
        case 8:
            dtMenu->SaveSelMenu();
            break;
        case 9:
            dtMenu->SaveMenu();
            break;
#ifdef VERSION_JP
        case 10:
#else
        case 12:
#endif
            break;
        }

        if (dtMenu->dispFlag) {
            dtMenu->Disp();
#ifdef VERSION_PAL
            ccCheckPadLost();
#endif
        }
    }
}

void ccDtMenu::SystemMenu()
{
    ccMenuList* ml = &menuListDt[menu];
#ifdef VERSION_JP
    int key;
    int i;
    short n;
#endif
    char* str;
    short* data;
#ifndef VERSION_JP
    short n;
    int i;
    int key;
#endif

    switch (proccess) {
    case 0:
        str = (char*)ccSys->spadAdrs;
        ccSys->spadAdrs += 0xC0;
        data = CurList(this)->data;
        n = CurList(this)->y;
        str[0] = 0;
        for (i = 0; i < n; i++) {
            ccKanjiStrcat(str, NextName(this, data), MENU_TEXT_COLUMNS);
        }

        menuKanji->Extract(str);
        ccSys->spadAdrs = (upointer)str;
        if (game->GetStatus() != 1) {
            if (fade == -1) {
                fade = menuFade->EntryFade(6, 0, 0x60000000, 0.0f, 0.0f, LAYER_W, 448.0f);
            }
        }
        else {
            fade = -1;
        }

        if (ml->select >= ml->y) {
            ml->select = ml->y - 1;
        }

        if (ml->select < 0) {
            ml->select = 0;
        }

        proccess++;
        break;
    case 1:
        Select(0, 0);
        if (ccSys->pad[0].push & saveData->assignPADcancel) {
            if (game->status != 1) {
                ccSeOn(0x13);
            }
            else {
                ccSeOn(7);
            }

            key = saveData->assignPADcancel;
        }
        else if (ccSys->pad[0].push & saveData->assignPADok) {
            if (game->status != 1) {
                ccSeOn(0x12);
            }
            else {
                ccSeOn(4);
            }

            key = saveData->assignPADok;
        }
        else {
            key = 0;
        }

        if (key == saveData->assignPADcancel) {
            menuWindow->InitCursol(1);
            if (fade != -1) {
                menuFade->ContinueFade(fade, 6, 0);
                proccess++;
            }
            else {
                menuNext = -1;
                menuStatus = 3;
                if (still == 1) {
                    ccWakeAllThread();
                    Disp();
                    ccBreathThread(1);
                    still = 0;
                    fontOnFlip();
                    menuLayer->OnFlipExcept();
                }
            }
        }
        else if (key == saveData->assignPADok) {
            menuWindow->InitCursol(1);
            if ((menuNext = CurList(this)->data[CurList(this)->select]) != -1) {
                menuListDt[menuNext].prev = menu;
                proccess = 0;
                waitCount = 0;
            }

            menuStatus = 3;
        }
        break;
    case 2:
        if (!menuFade->CheckFade(fade)) {
            menuFade->DeleteFade(fade);
            fade = -1;
            menuNext = -1;
            menuStatus = 3;
            if (still == 1) {
                ccWakeAllThread();
                Disp();
                ccBreathThread(1);
                still = 0;
                fontOnFlip();
                menuLayer->OnFlipExcept();
            }
        }
        break;
    }
}

void ccDtMenu::ControllerMenu()
{
    ccMenuList* ml = &menuListDt[menu];
    int key;
    char* str;
#ifndef VERSION_PAL
    char* m1;
#endif

    switch (proccess) {
    case 0:
        exceptionDisp = 0;
        menuStatus = 3;
        str = ctrlMenuStr;
        menuKanji->Extract(str);
        ml->select = saveData->camType;
        ml->index = ml->select;
        ml->x = 6;
        ml->y = 4;
        proccess++;
        break;
    case 1:
        tscb = ccStartThread(ccThControllerMenu, 0x22, 0x800);
        SetThreadParam(tscb, 1);
        for (;;) {
            if (!tscb->param[0]) {
                ccDeleteThread(tscb);
                break;
            }

            Disp();
            ccBreathThread(1);
        }

        ccStream::GetCCSAdrs("xcontrol");
        menuMask->SetTex("xcontrol", "TEX_xcontrol", 1);
        menuStatus = 1;
        exceptionDisp = 1;
#ifdef VERSION_PAL
        ccMsg->ChangeInfo(ctrlMenuHelp[ml->index], ctrlMenuCameraHelp[ml->index], 0, 0, -1, -1);
#else
        str = ctrlMenuHelp[ml->index];
        m1 = ccKanjiStrSeparate(str, 1);
        ccMsg->ChangeInfo(ccKanjiStrSeparate(str, 0), m1, 0, 0, -1, -1);
#endif
        ccMsg->SetDispPos(39.0f, 444.0f);
#ifdef VERSION_PAL
        settingEndFlag = 0;
        settingEndCnt = 0;
#endif
        proccess++;
        break;
    case 2:
#ifdef VERSION_PAL
        if (!settingEndFlag) {
            Select(0, 0);
            if (ccSys->pad[0].push & saveData->assignPADcancel) {
                if (game->status != 1) {
                    ccSeOn(0x13);
                }
                else {
                    ccSeOn(7);
                }

                key = saveData->assignPADcancel;
            }
            else if (ccSys->pad[0].push & saveData->assignPADok) {
                if (game->status != 1) {
                    ccSeOn(0x12);
                }
                else {
                    ccSeOn(4);
                }

                key = saveData->assignPADok;
            }
            else {
                key = 0;
            }

            if (key == saveData->assignPADcancel) {
                menuWindow->InitCursol(1);
                ccMsg->Close();
                menuStatus = 3;
                proccess++;
            }
            else if (key == saveData->assignPADok) {
                menuWindow->InitCursol(1);
                ml->index = ml->select;
                SetCamType(saveData, ml->select);
                setCameraCtrlType(ml->select);
                ccMsg->ChangeInfo(ctrlMenuHelp[ml->index], ctrlMenuCameraHelp[ml->index], 0, 0, -1, -1);
                ccMsg->SetDispPos(39.0f, 444.0f);
                settingEndCnt = 0;
                settingEndFlag = 1;
            }
        }
        else if (settingEndCnt > SETTING_END_WAIT) {
            settingEndCnt = 0;
            settingEndFlag = 0;
            ccMsg->Close();
            menuStatus = 3;
            proccess++;
        }
#else
        Select(0, 0);
        if (ccSys->pad[0].push & saveData->assignPADcancel) {
            if (game->status != 1) {
                ccSeOn(0x13);
            }
            else {
                ccSeOn(7);
            }

            key = saveData->assignPADcancel;
        }
        else if (ccSys->pad[0].push & saveData->assignPADok) {
            if (game->status != 1) {
                ccSeOn(0x12);
            }
            else {
                ccSeOn(4);
            }

            key = saveData->assignPADok;
        }
#endif
        else {
#ifdef VERSION_PAL
            settingEndCnt++;
#else
            key = 0;
#endif
        }

#ifndef VERSION_PAL
        if (key == saveData->assignPADcancel) {
            menuWindow->InitCursol(1);
            ccMsg->Close();
            menuStatus = 3;
            proccess++;
        }
        else if (key == saveData->assignPADok) {
            menuWindow->InitCursol(1);
            ml->index = ml->select;
            SetCamType(saveData, ml->select);
            setCameraCtrlType(ml->select);
            {
                char* help = ctrlMenuHelp[ml->index];
                char* line1 = ccKanjiStrSeparate(help, 1);

                ccMsg->ChangeInfo(ccKanjiStrSeparate(help, 0), line1, 0, 0, -1, -1);
            }

            ccMsg->SetDispPos(39.0f, 444.0f);
        }
#endif
        break;
    case 3:
        if (!menuStatus) {
            exceptionDisp = 0;
            Disp();
            ccBreathThread(1);
            Disp();
            ccBreathThread(1);
            ccFileListDeleteOne(&flContMenu);
            menuNext = menuListDt[menu].prev;
            menuStatus = 3;
            proccess = 0;
            waitCount = 0;
            menuWindow->InitCursol(1);
        }
        break;
    }
}

static void ccThControllerMenu(ccTscb* tscb)
{
    tscb->mask |= 2;
    tscb->name = "CONTROLLER LOAD";
    ccLoadFLAddOne(&flContMenu);
    tscb->param[0] = 0;
    for (;;) {
        tscb->Breath(1);
    }
}

void ccDtMenu::ControllerMenuDisp()
{
    ccMenuList* ml = &menuListDt[menu];
    float x;
    float y;
    int i;
    char* str;
#ifdef VERSION_PAL
    slong dx;
    slong dy;
#endif

    menuWindow->SetColor(7);
    menuWindow->SetAlpha(alpha);
    x = 39.0f;
    y = 56.0f;
    menuWindow->SetPos(x, y);
    str = ml->element->strT;
    menuWindow->DispSquare(ml->x, ml->y, str);
    menuKanji->SetClm(MENU_TEXT_COLUMNS, 0, 0, 1);
    y += 16.0f;
    for (i = 0; i < ml->y; i++) {
        if (game->status == 1) {
            if (ml->select == i) {
                menuKanji->SetColor(20);
            }
            else {
                menuKanji->SetColor(7);
            }
        }
        else {
            if (ml->select == i) {
                menuWindow->DispSelectCursol(x, y + i * 20, ml->x, ml->select, alpha, 3);
            }

            // Highlight the current layout
            if (ml->index == i) {
                menuKanji->SetColor(6);
            }
            else {
                menuKanji->SetColor(7);
            }
        }

        menuKanji->SetAlpha(alpha);
        menuKanji->SetPos(14.0f + x, y + i * 20);
        menuKanji->MakePacket(i, 1);
    }

    x = 88.0f;
    y = 168.0f;
    menuMask->SetColor(7);
    menuMask->SetAlpha(alpha);
    menuMask->SetTexPos(0, 0, 1);
    menuMask->SetTexelSize(256, 128);
    menuMask->SetDrawSize(256.0f, 128.0f);
    menuMask->SetPos(x, y);
    menuMask->MakePacket(0, 1);

    x = 320.0f;
    y = 128.0f;
    menuWindow->SetColor(0);
    menuWindow->SetAlpha(alpha);
    menuWindow->SetType(1);
    menuWindow->SetPos(x, y);
    menuWindow->DispSquare(9, 4, 0);
    menuWindow->SetColor(7);
    menuWindow->SetAlpha(alpha);
    settingKanji[0]->Extract(ctrlMenuStrBtn);
    settingKanji[0]->SetClm(MENU_TEXT_COLUMNS, 0, 0, 1);
    settingKanji[0]->SetColor(7);
    settingKanji[0]->SetAlpha(alpha);
    menuWindow->SetType(2);
    x += 6.0f;
    y += 16.0f;
    menuWindow->SetPos(x, y);
#ifdef VERSION_PAL
    menuWindow->MakePacket(0x10, 1);
#else
    menuWindow->MakePacket(0x11, 1);
#endif
    settingKanji[0]->SetPos(16.0f + x, y);
    settingKanji[0]->MakePacket(0, 1);
    y += 20.0f;
    menuWindow->SetPos(x, y);
    menuWindow->MakePacket(0x12, 1);
    settingKanji[0]->SetPos(16.0f + x, y);
    settingKanji[0]->MakePacket(1, 1);
    y += 20.0f;
    menuWindow->SetPos(x, y);
#ifdef VERSION_PAL
    menuWindow->MakePacket(0x11, 1);
#else
    menuWindow->MakePacket(0x10, 1);
#endif
    settingKanji[0]->SetPos(16.0f + x, y);
#if defined(VERSION_JP) || defined(VERSION_KR)
    settingKanji[0]->MakePacket(2, 1);
#else
    settingKanji[0]->MakePacket(3, 1);
#endif
    y += 20.0f;
    menuWindow->SetPos(x, y);
    menuWindow->MakePacket(0x13, 1);
    settingKanji[0]->SetPos(16.0f + x, y);
#if defined(VERSION_JP) || defined(VERSION_KR)
    settingKanji[0]->MakePacket(3, 1);
#else
    settingKanji[0]->MakePacket(2, 1);
#endif

    x = 179.0f;
    y = 300.0f;
    menuWindow->SetColor(0);
    menuWindow->SetAlpha(alpha);
    menuWindow->SetType(1);
    menuWindow->SetPos(x, y);
    menuWindow->DispSquare(10, 2, 0);
    menuWindow->SetColor(7);
    menuWindow->SetAlpha(alpha);
    menuWindow->SetType(2);
    menuWindow->SetType(2);
    x += 8.0f;
    y += 13.0f;
    menuWindow->SetPos(x, y);
    menuWindow->MakePacket(8, 1);
    settingKanji[0]->SetPos(22.0f + x, y - 6.0f);
    settingKanji[0]->MakePacket(4, 1);
    menuWindow->SetTexPos(0x70, 0xEC, 1);
    menuWindow->SetTexelSize(39, 12);
    menuWindow->SetDrawSize(39.0f, 12.0f);
    menuWindow->SetPos(6.0f + x, 10.0f + y);
    menuWindow->MakePacket(0, 1);
    menuWindow->SetType(2);
    y += 27.0f;
    menuWindow->SetPos(x, y);
    menuWindow->MakePacket(9, 1);
    settingKanji[0]->SetPos(22.0f + x, y - 6.0f);
    settingKanji[0]->MakePacket(5, 1);
    menuWindow->SetTexPos(0x40, 0xEC, 1);
    menuWindow->SetTexelSize(48, 12);
    menuWindow->SetDrawSize(48.0f, 12.0f);
    menuWindow->SetPos(6.0f + x, 10.0f + y);
    menuWindow->MakePacket(0, 1);

    x = 39.0f;
    y = 300.0f;
    menuWindow->SetColor(0);
    menuWindow->SetAlpha(alpha);
    menuWindow->SetType(1);
    menuWindow->SetPos(x, y);
    menuWindow->DispSquare(8, 2, 0);
    menuWindow->SetColor(7);
    menuWindow->SetAlpha(alpha);
    settingKanji[1]->Extract(ctrlMenuStrMov);
    settingKanji[1]->SetClm(MENU_TEXT_COLUMNS, 0, 0, 1);
    settingKanji[1]->SetColor(7);
    settingKanji[1]->SetAlpha(alpha);
    menuWindow->SetType(3);
    x += 8.0f;
    y += 16.0f;
    menuWindow->SetPos(x, y);
    menuWindow->MakePacket(0, 1);
    x += 24.0f;
    settingKanji[1]->SetPos(x, y);
    settingKanji[1]->MakePacket(0, 1);
    y += 20.0f;
    settingKanji[1]->SetPos(x, y);
    settingKanji[1]->MakePacket(1, 1);

    settingKanji[2]->Extract(ctrlMenuStrCam);
    settingKanji[2]->SetClm(MENU_TEXT_COLUMNS, 0, 0, 1);
    settingKanji[2]->SetColor(7);
    settingKanji[2]->SetAlpha(alpha);
    x = 347.0f;
    y = 300.0f;
    menuWindow->SetType(1);
    menuWindow->SetPos(x, y);
    menuWindow->DispSquare(7, 2, 0);
    menuWindow->SetType(3);
    x += 12.0f;
    y += 16.0f;
#ifdef VERSION_PAL
    dx = 0;
    dy = 0;
    if (ml->select == 2 || ml->select == 3) {
        dx = 12;
        dy = 20;
    }
    menuWindow->SetPos(x + dx, y + dy);
#else
    menuWindow->SetPos(x, y);
#endif
    menuWindow->MakePacket(1, 1);
    x += 24.0f;
#ifdef VERSION_PAL
    switch (ml->select) {
#else
    switch (GetCamType(saveData)) {
#endif
    case 0:
    case 1:
        settingKanji[2]->SetPos(x, y);
        settingKanji[2]->MakePacket(0, 1);
        y += 20.0f;
        settingKanji[2]->SetPos(x, y);
        settingKanji[2]->MakePacket(1, 1);
        break;
    case 2:
    case 3:
        y += 10.0f;
#ifdef VERSION_PAL
        x += 30.0f;
#endif
        settingKanji[2]->SetPos(x, y);
        settingKanji[2]->MakePacket(2, 1);
        break;
    }

    x = 165.0f;
    y = 56.0f;
    menuWindow->SetType(1);
    menuWindow->SetPos(x, y);
    menuWindow->DispSquare(20, 2, 0);
    menuWindow->SetType(2);
    x += 14.0f;
    y += 16.0f;
#ifdef VERSION_PAL
    x += 10.0f;
#endif
    menuWindow->SetPos(x, y);
    menuWindow->MakePacket(0x20, 1);
    menuWindow->MakePacket(0x21, 1);
    settingKanji[2]->SetPos(32.0f + x, y);
#ifdef VERSION_PAL
    switch (ml->select) {
#else
    switch (saveData->camType) {
#endif
    case 0:
    case 1:
        settingKanji[2]->MakePacket(2, 1);
        break;
    case 2:
    case 3:
        settingKanji[2]->MakePacket(4, 1);
        break;
    }

    y += 20.0f;
    menuWindow->SetPos(x, y);
    menuWindow->MakePacket(0x22, 1);
    menuWindow->MakePacket(0x23, 1);
    settingKanji[2]->SetPos(32.0f + x, y);
#ifdef VERSION_PAL
    switch (ml->select) {
#else
    switch (saveData->camType) {
#endif
    case 0:
    case 1:
        settingKanji[2]->MakePacket(3, 1);
        break;
    case 2:
    case 3:
        settingKanji[2]->MakePacket(3, 1);
        break;
    }

    x = 323.0f;
    y = 56.0f;
#ifdef VERSION_PAL
    x += 10.0f;
#endif
    y += 16.0f;
    menuWindow->SetPos(x, y);
    menuWindow->MakePacket(0x24, 1);
    menuWindow->MakePacket(0x25, 1);
#ifdef VERSION_PAL
    switch (ml->select) {
    case 0:
    case 1:
        settingKanji[2]->SetPos(20.0f + (-20.0f + (32.0f + x)), y);
#else
    switch (saveData->camType) {
    case 0:
    case 1:
#ifdef VERSION_US
        settingKanji[2]->SetPos(52.0f + x, y);
#else
        settingKanji[2]->SetPos(46.0f + x, y);
#endif
#endif
        settingKanji[2]->MakePacket(2, 1);
        break;
    case 2:
    case 3:
        settingKanji[2]->SetPos(32.0f + x, y);
        settingKanji[2]->MakePacket(0, 1);
        break;
    }

    y += 20.0f;
    menuWindow->SetPos(x, y);
    menuWindow->MakePacket(0x26, 1);
    menuWindow->MakePacket(0x27, 1);
    settingKanji[2]->SetPos(32.0f + x, y);
#ifdef VERSION_PAL
    switch (ml->select) {
#else
    switch (saveData->camType) {
#endif
    case 0:
    case 1:
        settingKanji[2]->MakePacket(4, 1);
        break;
    case 2:
    case 3:
        settingKanji[2]->MakePacket(1, 1);
        break;
    }

    // Camera-type button arrows; ctrl 0x40/0x20 flip them
    menuWindow->SetType(1);
#ifdef VERSION_PAL
    switch (ml->select) {
    case 0:
        x = 165.0f;
        y = 60.0f;
        x += 10.0f;
        y += 6.0f;
        menuWindow->OnCtrl(0x20);
        menuWindow->SetPos(x, y);
        menuWindow->MakePacket(0xE, 1);
        menuWindow->SetPos(x, 16.0f + y);
        menuWindow->MakePacket(0x20, 1);
        menuWindow->OffCtrl(0x20);
        x = 355.0f;
        y = 60.0f;
        x += -40.0f;
        y += 6.0f;
        menuWindow->SetPos(x, y);
        menuWindow->MakePacket(0xE, 1);
        menuWindow->SetPos(x, 16.0f + y);
        menuWindow->MakePacket(0x20, 1);
        break;
    case 1:
        x = 165.0f;
        y = 56.0f;
        x += 10.0f;
        y += 6.0f;
        menuWindow->OnCtrl(0x40);
        menuWindow->OnCtrl(0x20);
        menuWindow->SetPos(x, y);
        menuWindow->MakePacket(0x20, 1);
        menuWindow->SetPos(x, 16.0f + y);
        menuWindow->MakePacket(0xE, 1);
        menuWindow->OffCtrl(0x20);
        x = 355.0f;
        y = 56.0f;
        x += -40.0f;
        y += 6.0f;
        menuWindow->SetPos(x, y);
        menuWindow->MakePacket(0x20, 1);
        menuWindow->SetPos(x, 16.0f + y);
        menuWindow->MakePacket(0xE, 1);
        menuWindow->OffCtrl(0x40);
        break;
    case 2:
        x = 345.0f;
        y = 290.0f;
        x += 12.0f;
        y += 22.0f;
        menuWindow->OnCtrl(0x20);
        menuWindow->SetPos(x, y);
        menuWindow->MakePacket(0xE, 1);
        menuWindow->SetPos(x, 16.0f + y);
        menuWindow->MakePacket(0x20, 1);
        menuWindow->OffCtrl(0x20);
        x = 375.0f;
        y = 290.0f;
        x += 12.0f;
        y += 22.0f;
        menuWindow->SetPos(x, y);
        menuWindow->MakePacket(0xE, 1);
        menuWindow->SetPos(x, 16.0f + y);
        menuWindow->MakePacket(0x20, 1);
        break;
    case 3:
        x = 345.0f;
        y = 286.0f;
        x += 12.0f;
        y += 22.0f;
        menuWindow->OnCtrl(0x40);
        menuWindow->OnCtrl(0x20);
        menuWindow->SetPos(x, y);
        menuWindow->MakePacket(0x20, 1);
        menuWindow->SetPos(x, 16.0f + y);
        menuWindow->MakePacket(0xE, 1);
        menuWindow->OffCtrl(0x20);
        x = 375.0f;
        y = 286.0f;
        x += 12.0f;
        y += 22.0f;
        menuWindow->SetPos(x, y);
        menuWindow->MakePacket(0x20, 1);
        menuWindow->SetPos(x, 16.0f + y);
        menuWindow->MakePacket(0xE, 1);
        menuWindow->OffCtrl(0x40);
        break;
    }
#else
    switch (saveData->camType) {
    case 0:
        x = 165.0f;
        y = 60.0f;
        menuWindow->OnCtrl(0x20);
        menuWindow->SetPos(x, y);
        menuWindow->MakePacket(0xE, 1);
        menuWindow->SetPos(165.0f, 76.0f);
        menuWindow->MakePacket(0x20, 1);
        menuWindow->OffCtrl(0x20);
        x = 355.0f;
        y = 60.0f;
        menuWindow->SetPos(x, y);
        menuWindow->MakePacket(0xE, 1);
        menuWindow->SetPos(355.0f, 76.0f);
        menuWindow->MakePacket(0x20, 1);
        break;
    case 1:
        x = 165.0f;
        y = 56.0f;
        menuWindow->OnCtrl(0x40);
        menuWindow->OnCtrl(0x20);
        menuWindow->SetPos(x, y);
        menuWindow->MakePacket(0x20, 1);
        menuWindow->SetPos(165.0f, 72.0f);
        menuWindow->MakePacket(0xE, 1);
        menuWindow->OffCtrl(0x20);
        x = 355.0f;
        y = 56.0f;
        menuWindow->SetPos(x, y);
        menuWindow->MakePacket(0x20, 1);
        menuWindow->SetPos(355.0f, 72.0f);
        menuWindow->MakePacket(0xE, 1);
        menuWindow->OffCtrl(0x40);
        break;
    case 2:
        x = 345.0f;
        y = 290.0f;
        menuWindow->OnCtrl(0x20);
        menuWindow->SetPos(x, y);
        menuWindow->MakePacket(0xE, 1);
        menuWindow->SetPos(345.0f, 306.0f);
        menuWindow->MakePacket(0x20, 1);
        menuWindow->OffCtrl(0x20);
        x = 375.0f;
        y = 290.0f;
        menuWindow->SetPos(x, y);
        menuWindow->MakePacket(0xE, 1);
        menuWindow->SetPos(375.0f, 306.0f);
        menuWindow->MakePacket(0x20, 1);
        break;
    case 3:
        x = 345.0f;
        y = 286.0f;
        menuWindow->OnCtrl(0x40);
        menuWindow->OnCtrl(0x20);
        menuWindow->SetPos(x, y);
        menuWindow->MakePacket(0x20, 1);
        menuWindow->SetPos(345.0f, 302.0f);
        menuWindow->MakePacket(0xE, 1);
        menuWindow->OffCtrl(0x20);
        x = 375.0f;
        y = 286.0f;
        menuWindow->SetPos(x, y);
        menuWindow->MakePacket(0x20, 1);
        menuWindow->SetPos(375.0f, 302.0f);
        menuWindow->MakePacket(0xE, 1);
        menuWindow->OffCtrl(0x40);
        break;
    }
#endif
}

void ccDtMenu::VibrationMenu()
{
    ccMenuList* ml = &menuListDt[menu];
    int key;
    char* str;

    switch (proccess) {
    case 0:
        str = dialogOnOff;
        menuKanji->Extract(str);
        ml->select = saveData->vibration ? 0 : 1;
        ml->x = 6;
        ml->y = 2;
        if (saveData->vibration) {
            str = ccKanjiStrSeparate(vibrationMenuInfo[0], 0);
        }
        else {
            str = ccKanjiStrSeparate(vibrationMenuInfo[1], 0);
        }

        ccMsg->OpenInfo(str, 0, 0, 0, -1, -1);
        exceptionDisp = 1;
        proccess++;
#ifdef VERSION_PAL
        settingEndFlag = 0;
        settingEndCnt = 0;
#endif
    case 1:
#ifdef VERSION_PAL
        if (!settingEndFlag) {
            Select(0, 0);
            if (ccSys->pad[0].push & saveData->assignPADcancel) {
                if (game->status != 1) {
                    ccSeOn(0x13);
                }
                else {
                    ccSeOn(7);
                }

                key = saveData->assignPADcancel;
            }
            else if (ccSys->pad[0].push & saveData->assignPADok) {
                if (game->status != 1) {
                    ccSeOn(0x12);
                }
                else {
                    ccSeOn(4);
                }

                key = saveData->assignPADok;
            }
            else {
                key = 0;
            }

            if (key == saveData->assignPADcancel) {
                menuWindow->InitCursol(1);
                ccMsg->Close();
                menuNext = menuListDt[menu].prev;
                menuStatus = 3;
                proccess = 0;
                waitCount = 0;
                menuWindow->InitCursol(1);
            }
            else if (key == saveData->assignPADok) {
                menuWindow->InitCursol(1);

                // Short rumble as feedback
                if (ml->select == 0) {
                    ccPad::actuaterSw = saveData->vibration = 1;
                    ccSys->pad[0].SetActuater(1, 160, 200);
                    str = ccKanjiStrSeparate(vibrationMenuInfo[0], 0);
                }
                else {
                    ccPad::actuaterSw = saveData->vibration = 0;
                    str = ccKanjiStrSeparate(vibrationMenuInfo[1], 0);
                }

                ccMsg->ChangeInfo(str, 0, 0, 0, -1, -1);
                menuWindow->InitCursol(1);
                settingEndCnt = 0;
                settingEndFlag = 1;
            }
        }
        else if (settingEndCnt > SETTING_END_WAIT) {
            settingEndCnt = 0;
            settingEndFlag = 0;
            ccMsg->Close();
            menuNext = menuListDt[menu].prev;
            menuStatus = 3;
            proccess = 0;
            waitCount = 0;
            menuWindow->InitCursol(1);
            settingEndCnt = 0;
            settingEndFlag = 1;
        }
#else
        Select(0, 0);
        if (ccSys->pad[0].push & saveData->assignPADcancel) {
            if (game->status != 1) {
                ccSeOn(0x13);
            }
            else {
                ccSeOn(7);
            }

            key = saveData->assignPADcancel;
        }
        else if (ccSys->pad[0].push & saveData->assignPADok) {
            if (game->status != 1) {
                ccSeOn(0x12);
            }
            else {
                ccSeOn(4);
            }

            key = saveData->assignPADok;
        }
#endif
        else {
#ifdef VERSION_PAL
            settingEndCnt++;
#else
            key = 0;
#endif
        }

#ifndef VERSION_PAL
        if (key == saveData->assignPADcancel) {
            menuWindow->InitCursol(1);
            ccMsg->Close();
            menuNext = menuListDt[menu].prev;
            menuStatus = 3;
            proccess = 0;
            waitCount = 0;
            menuWindow->InitCursol(1);
        }
        else if (key == saveData->assignPADok) {
            menuWindow->InitCursol(1);

            // Short rumble as feedback
            if (ml->select == 0) {
                ccPad::actuaterSw = saveData->vibration = 1;
                ccSys->pad[0].SetActuater(1, 160, 200);
                str = ccKanjiStrSeparate(vibrationMenuInfo[0], 0);
            }
            else {
                ccPad::actuaterSw = saveData->vibration = 0;
                str = ccKanjiStrSeparate(vibrationMenuInfo[1], 0);
            }

            ccMsg->ChangeInfo(str, 0, 0, 0, -1, -1);
            menuWindow->InitCursol(1);
        }
#endif
        break;
    }
}

void ccDtMenu::VibrationMenuDisp()
{
    ccMenuList* ml = &menuListDt[menu];
    int w = ml->x;
    int i;

    menuWindow->SetPos(200.0f, 248.0f);
    menuWindow->DispSquare(ml->x, ml->y, 0);
    menuKanji->SetClm(MENU_TEXT_COLUMNS, 0, 0, 1);
    for (i = 0; i < ml->y; i++) {
        if (game->status == 1) {
            if (ml->select == i) {
                menuKanji->SetColor(20);
            }
            else {
                menuKanji->SetColor(7);
            }
        }
        else {
            if (ml->select == i) {
                float x = 200.0f;

                menuWindow->DispSelectCursol(x, i * 20 + 264, w, ml->select, alpha, 3);
            }

            // Highlight the current setting
            if (i == 0) {
                if (saveData->vibration) {
                    menuKanji->SetColor(6);
                }
                else {
                    menuKanji->SetColor(7);
                }
            }
            else {
                if (!saveData->vibration) {
                    menuKanji->SetColor(6);
                }
                else {
                    menuKanji->SetColor(7);
                }
            }
        }

        menuKanji->SetAlpha(alpha);
        menuKanji->SetPos(214.0f, i * 20 + 264);
        menuKanji->MakePacket(i, 1);
    }
}

// Display offset; the cursor is biased by (48, 16)
void ccDtMenu::ScreenMenu()
{
    ccMenuList* ml = &menuListDt[menu];
    int key;

    switch (proccess) {
    case 0:
        ml->sx = saveData->screenX + 48;
        ml->sy = saveData->screenY + 16;
#ifdef VERSION_PAL
        screenXOld = ml->sx;
        screenYOld = ml->sy;
#endif
        exceptionDisp = 1;
        waitCount = 0;
        proccess++;
        break;
    case 1:
        waitCount++;
        waitCount %= 60;
        SelectXY(0, 96, 0, 32, 3, 3, 1);
        ccSys->SetDisplayOffset(ml->sx - 48, ml->sy - 16);
#ifndef VERSION_PAL
        SetScreenOffset(saveData, ml->sx - 48, ml->sy - 16);
#endif
        if (ccSys->pad[0].push & saveData->assignPADcancel) {
            if (game->status != 1) {
                ccSeOn(0x13);
            }
            else {
                ccSeOn(7);
            }

            key = saveData->assignPADcancel;
        }

#ifdef VERSION_PAL
        else if (ccSys->pad[0].push & saveData->assignPADok) {
            if (game->status != 1) {
                ccSeOn(0x12);
            }
            else {
                ccSeOn(4);
            }

            key = saveData->assignPADok;
        }
#endif
        else {
            key = 0;
        }

        if (key == saveData->assignPADcancel) {
#ifdef VERSION_PAL
            SelectXY(0, 96, 0, 32, 3, 3, 1);
            ccSys->SetDisplayOffset(screenXOld - 48, screenYOld - 16);
#endif
            menuNext = menuListDt[menu].prev;
            menuStatus = 3;
            proccess = 0;
            waitCount = 0;
            menuWindow->InitCursol(1);
        }

#ifdef VERSION_PAL
        if (key == saveData->assignPADok) {
            SetScreenOffset(saveData, ml->sx - 48, ml->sy - 16);
            menuNext = menuListDt[menu].prev;
            menuStatus = 3;
            proccess = 0;
            waitCount = 0;
            menuWindow->InitCursol(1);
        }
#endif
        break;
    }
}

void ccDtMenu::ScreenMenuDisp()
{
    ccMenuList* ml = &menuListDt[menu];
    int n;
    char* str;
    float x;
    float y;

    menuWindow->SetType(1);
    menuWindow->SetColor(7);
    menuWindow->SetAlpha(alpha);
    menuWindow->SetPos(200.0f, 188.0f);
    menuWindow->DispSquare(6, 2, 0);
    font = menuFont;
    font->SetColor(7);
    font->SetType(1);
    font->ctrl |= 0x10;
    font->SetAlpha(alpha);
    font->SetPos(216.0f, 204.0f);
#ifdef VERSION_JP
    str = "X :";
    font->MakePacketStr(str, 0);
#else
    font->MakePacketStr("X :", 0);
#endif
    font->MakeSignedNum(3, ml->sx / 3 - 16);
    font->SetPos(216.0f, 224.0f);
#ifdef VERSION_JP
    str = "Y :";
    font->MakePacketStr(str, 0);
#else
    font->MakePacketStr("Y :", 0);
#endif
    font->MakeSignedNum(3, ml->sy - 16);
    font = fontDef;
    menuWindowA->SetColor(10);
    n = waitCount;
    if (n > 30) {
        n = 60 - n;
    }

    n = n * 128 / 15;
    n += 16;
    if (alpha < n) {
        n = alpha;
    }

    menuWindowA->SetAlpha(n);
    menuWindowA->SetTexPos(0x54, 0x81, 1);
    menuWindowA->SetTexelSize(1, 1);
    menuWindowA->SetCenter(0.0f, 0.0f);
    menuWindowA->SetDrawSize(10.0f, 80.0f);
    menuWindowA->SetPos(0.0f, 0.0f);
    menuWindowA->MakePacket(0, 1);
    menuWindowA->SetDrawSize(70.0f, 10.0f);
    menuWindowA->SetPos(10.0f, 0.0f);
    menuWindowA->MakePacket(0, 1);
    x = 0.0f;
    y = 368.0f;
    menuWindowA->SetDrawSize(10.0f, 80.0f);
    menuWindowA->SetPos(x, y);
    menuWindowA->MakePacket(0, 1);
    menuWindowA->SetDrawSize(70.0f, 10.0f);
    menuWindowA->SetPos(10.0f, 438.0f);
    menuWindowA->MakePacket(0, 1);
    x = 502.0f;
    y = 0.0f;
    menuWindowA->SetDrawSize(10.0f, 80.0f);
    menuWindowA->SetPos(x, y);
    menuWindowA->MakePacket(0, 1);
    menuWindowA->SetDrawSize(70.0f, 10.0f);
    menuWindowA->SetPos(432.0f, 0.0f);
    menuWindowA->MakePacket(0, 1);
    x = 502.0f;
    y = 368.0f;
    menuWindowA->SetDrawSize(10.0f, 80.0f);
    menuWindowA->SetPos(x, y);
    menuWindowA->MakePacket(0, 1);
    menuWindowA->SetDrawSize(70.0f, 10.0f);
    menuWindowA->SetPos(432.0f, 438.0f);
    menuWindowA->MakePacket(0, 1);
    x = 251.0f;
    y = 112.0f;
    menuWindowA->SetDrawSize(10.0f, 48.0f);
    menuWindowA->SetPos(x, y);
    menuWindowA->MakePacket(0, 1);
    x = 251.0f;
    y = 288.0f;
    menuWindowA->SetDrawSize(10.0f, 48.0f);
    menuWindowA->SetPos(x, y);
    menuWindowA->MakePacket(0, 1);
    x = 128.0f;
    y = 219.0f;
    menuWindowA->SetDrawSize(48.0f, 10.0f);
    menuWindowA->SetPos(x, y);
    menuWindowA->MakePacket(0, 1);
    x = 336.0f;
    y = 219.0f;
    menuWindowA->SetDrawSize(48.0f, 10.0f);
    menuWindowA->SetPos(x, y);
    menuWindowA->MakePacket(0, 1);
}

// temp[0..2]: main, BGM, SE volume (0-32); temp[3]: output mode
void ccDtMenu::SoundMenu()
{
    ccMenuList* ml = &menuListDt[menu];
    int changed;
    int max;
    int key;

    switch (proccess) {
    case 0:
        exceptionDisp = 1;
        ml->y = 4;
        temp[0] = saveData->mainVol * 32 / 256;
        temp[1] = saveData->bgmVol * 32 / 256;
        temp[2] = saveData->seVol * 32 / 256;
        temp[3] = saveData->output;
#ifdef VERSION_PAL
        soundOld[0] = saveData->mainVol * 32 / 256;
        soundOld[1] = saveData->bgmVol * 32 / 256;
        soundOld[2] = saveData->seVol * 32 / 256;
        soundOld[3] = saveData->output;
#endif
        proccess++;
        break;
    case 1:
        Select(0, 0);
        changed = 0;
        if (ccSys->pad[0].repeat & 0x8000) {
            if (temp[ml->select] > 0) {
                temp[ml->select]--;
                if (temp[ml->select] < 0) {
                    temp[ml->select] = 0;
                }

                ccSeOn(0x11);
                changed++;
            }
            else {
                temp[ml->select] = 0;
            }
        }
        else if (ccSys->pad[0].repeat & 0x2000) {
            max = 0;
            switch (ml->select) {
            case 0:
                max = 32;
                break;
            case 1:
                max = 32;
                break;
            case 2:
                max = 32;
                break;
            case 3:
                max = 1;
                break;
            }

            if (temp[ml->select] < max) {
                temp[ml->select]++;
                ccSeOn(0x11);
                changed++;
            }
            else {
                temp[ml->select] = max;
            }
        }

        if (ccSys->pad[0].push & saveData->assignPADcancel) {
            if (game->status != 1) {
                ccSeOn(0x13);
            }
            else {
                ccSeOn(7);
            }

            key = saveData->assignPADcancel;
        }

#ifdef VERSION_PAL
        else if (ccSys->pad[0].push & saveData->assignPADok) {
            if (game->status != 1) {
                ccSeOn(0x12);
            }
            else {
                ccSeOn(4);
            }

            key = saveData->assignPADok;
        }
#endif
        else {
            key = 0;
        }

        if (key == saveData->assignPADcancel) {
#ifdef VERSION_PAL
            saveData->mainVol = soundOld[0] * 256 / 32;
            saveData->bgmVol = soundOld[1] * 256 / 32;
            saveData->seVol = soundOld[2] * 256 / 32;
            saveData->output = soundOld[3];
            saveData->SetSoundEnv();
#endif
            menuWindow->InitCursol(1);
            menuNext = menuListDt[menu].prev;
            menuStatus = 3;
            proccess = 0;
            waitCount = 0;
            menuWindow->InitCursol(1);
        }

        if (changed) {
            saveData->mainVol = temp[0] * 256 / 32;
            saveData->bgmVol = temp[1] * 256 / 32;
            saveData->seVol = temp[2] * 256 / 32;
            saveData->output = temp[3];
            saveData->SetSoundEnv();
        }

#ifdef VERSION_PAL
        if (key == saveData->assignPADok) {
            menuWindow->InitCursol(1);
            menuNext = menuListDt[menu].prev;
            menuStatus = 3;
            proccess = 0;
            waitCount = 0;
            menuWindow->InitCursol(1);
        }
#endif
        break;
    }
}

// Three volume bars, then mono/stereo
void ccDtMenu::SoundMenuDisp()
{
    ccMenuList* ml = &menuListDt[menu];
    float x;
    float y;

    menuWindow->SetType(1);
    menuWindow->SetColor(7);
    menuWindow->SetAlpha(alpha);
    x = 152.0f;
    y = 96.0f;
    menuWindow->SetPos(x, y);
    menuWindow->DispSquare(12, 10, 0);
    x += 14.0f;
    menuKanji->Extract(soundMenuStr);
    menuKanji->SetClm(MENU_TEXT_COLUMNS, 0, 0, 1);
    y += 20.0f;
    menuWindow->SetPos(12.0f + x, 16.0f + y);
    menuWindow->DispSlideBar(8, temp[0], 32);
    menuKanji->SetPos(x, y);
    menuKanji->SetColor(7);
    if (ml->select == 0) {
        if (game->status != 1) {
            menuWindow->DispSelectCursol(x - 14.0f, y, 12, ml->select, alpha, 3);
        }
        else {
            menuKanji->SetColor(20);
        }
    }

    menuKanji->SetAlpha(alpha);
    menuKanji->MakePacket(0, 1);
    y += 50.0f;
    menuWindow->SetPos(12.0f + x, 16.0f + y);
    menuWindow->DispSlideBar(8, temp[1], 32);
    menuKanji->SetPos(x, y);
    menuKanji->SetColor(7);
    if (ml->select == 1) {
        if (game->GetStatus() != 1) {
            menuWindow->DispSelectCursol(x - 14.0f, y, 12, ml->select, alpha, 3);
        }
        else {
            menuKanji->SetColor(20);
        }
    }

    menuKanji->SetAlpha(alpha);
    menuKanji->MakePacket(1, 1);
    y += 50.0f;
    menuWindow->SetPos(12.0f + x, 16.0f + y);
    menuWindow->DispSlideBar(8, temp[2], 32);
    menuKanji->SetPos(x, y);
    menuKanji->SetColor(7);
    if (ml->select == 2) {
        if (game->status != 1) {
            menuWindow->DispSelectCursol(x - 14.0f, y, 12, ml->select, alpha, 3);
        }
        else {
            menuKanji->SetColor(20);
        }
    }

    menuKanji->SetAlpha(alpha);
    menuKanji->MakePacket(2, 1);
    y += 48.0f;
    menuKanji->SetPos(x, y);
    menuKanji->SetColor(7);
    if (ml->select == 3 && game->status == 1) {
        menuKanji->SetColor(20);
    }

    menuKanji->SetAlpha(alpha);
    menuKanji->MakePacket(3, 1);
#ifdef VERSION_PAL
    if (temp[3] == 0) {
        menuKanji->SetColor(22);
        if (ml->select == 3 && game->GetStatus() != 1) {
            menuWindow->DispSelectCursol(12.0f + x - 14.0f, 16.0f + y, 4, ml->select + saveData->output, alpha, 3);
        }
    }
#else
    if (saveData->output == 0) {
        menuKanji->SetColor(22);
        if (ml->select == 3 && game->GetStatus() != 1) {
            menuWindow->DispSelectCursol(12.0f + x - 14.0f, 16.0f + y, 4, ml->select + saveData->output, alpha, 3);
        }
    }
#endif
    else {
        menuKanji->SetColor(16);
    }

    menuKanji->SetAlpha(alpha);
    menuKanji->SetPos(12.0f + x, 16.0f + y);
    menuKanji->MakePacket(4, 1);
#ifdef VERSION_PAL
    if (temp[3] == 1) {
        menuKanji->SetColor(22);
        if (ml->select == 3 && game->status != 1) {
            menuWindow->DispSelectCursol(72.0f + (12.0f + x) - 14.0f, 16.0f + y, 4, ml->select + saveData->output, alpha, 3);
        }
    }
#else
    if (saveData->output == 1) {
        menuKanji->SetColor(22);
        if (ml->select == 3 && game->status != 1) {
            menuWindow->DispSelectCursol(72.0f + (12.0f + x) - 14.0f, 16.0f + y, 4, ml->select + saveData->output, alpha, 3);
        }
    }
#endif
    else {
        menuKanji->SetColor(16);
    }

    menuKanji->SetAlpha(alpha);
    menuKanji->SetPos(72.0f + (12.0f + x), 16.0f + y);
    menuKanji->MakePacket(5, 1);
}

// Two confirmations, then back to the title
void ccDtMenu::ResetMenu()
{
    ccMenuList* ml = &menuListDt[menu];
    int key;
    char* str;
    char* m1;

    switch (proccess) {
    case 0:
        str = dialogDefault;
        menuKanji->Extract(str);
        ml->select = 1;
        waitCount = 0;
#ifdef VERSION_PAL
        ccOpenInfoStr(resetMenuInfo[0]);
#else
        str = resetMenuInfo[0];
        ccMsg->OpenInfo(str, 0, 0, 0, -1, -1);
#endif
        proccess++;
        break;
    case 1:
        Select(0, 0);
        if (ccSys->pad[0].push & saveData->assignPADcancel) {
            if (game->status != 1) {
                ccSeOn(0x13);
            }
            else {
                ccSeOn(7);
            }

            key = saveData->assignPADcancel;
        }
        else if (ccSys->pad[0].push & saveData->assignPADok) {
            if (game->status != 1) {
                ccSeOn(0x12);
            }
            else {
                ccSeOn(4);
            }

            key = saveData->assignPADok;
        }
        else {
            key = 0;
        }

        if (key == saveData->assignPADok) {
            ccMsg->Close();
            if (ml->select == 1) {
                menuNext = menuListDt[menu].prev;
                menuStatus = 3;
                proccess = 0;
                waitCount = 0;
                menuWindow->InitCursol(1);
            }
            else {
                menuStatus = 3;
                proccess++;
            }
        }
        else if (key == saveData->assignPADcancel) {
            ccMsg->Close();
            menuNext = menuListDt[menu].prev;
            menuStatus = 3;
            proccess = 0;
            waitCount = 0;
            menuWindow->InitCursol(1);
        }
        break;
    case 2:
        if (menuStatus == 0) {
            menuStatus = 1;
            m1 = ccKanjiStrSeparate(resetMenuInfo[1], 1);
            ccMsg->OpenInfo(ccKanjiStrSeparate(resetMenuInfo[1], 0), m1, 0, 0, -1, -1);
            ml->select = 1;
            waitCount = 0;
            proccess++;
        }
        break;
    case 3:
        Select(0, 0);
        if (ccSys->pad[0].push & saveData->assignPADcancel) {
            if (game->status != 1) {
                ccSeOn(0x13);
            }
            else {
                ccSeOn(7);
            }

            key = saveData->assignPADcancel;
        }
        else if (ccSys->pad[0].push & saveData->assignPADok) {
            if (game->status != 1) {
                ccSeOn(0x12);
            }
            else {
                ccSeOn(4);
            }

            key = saveData->assignPADok;
        }
        else {
            key = 0;
        }

        if (key == saveData->assignPADok) {
            ccMsg->Close();
            if (ml->select == 1) {
                menuNext = menuListDt[menu].prev;
                menuStatus = 3;
                proccess = 0;
                waitCount = 0;
                menuWindow->InitCursol(1);
            }
            else {
                game->ChangeRequest(1, 7);
                proccess++;
            }
        }
        else if (key == saveData->assignPADcancel) {
            ccMsg->Close();
            menuNext = menuListDt[menu].prev;
            menuStatus = 3;
            proccess = 0;
            waitCount = 0;
            menuWindow->InitCursol(1);
        }
        break;
    }
}

// Dims, waits for externFlag, then fades back in
void ccDtMenu::FadeMenu()
{
    switch (proccess) {
    case 0:
        if (fade == -1) {
            fade = menuFade->EntryFade(6, 0, 0x60000000, 0.0f, 0.0f, LAYER_W, 448.0f);
        }

        menuStatus = 0;
        proccess++;
        break;
    case 1:
        if (externFlag) {
#ifdef VERSION_JP
            menuFade->ContinueFade(fade, 6, 0);
#else
            menuFade->ContinueFade(fade, 10, 0);
#endif
            proccess++;
        }
        break;
    case 2:
        if (!menuFade->CheckFade(fade)) {
            menuFade->DeleteFade(fade);
            fade = -1;
            menuNext = -1;
            menuStatus = 3;
            if (still == 1) {
                ccWakeAllThread();
                Disp();
                ccBreathThread(1);
                still = 0;
                fontOnFlip();
                menuLayer->OnFlipExcept();
            }
        }
        break;
    }
}

// Asks whether to save before leaving
void ccDtMenu::SaveSelMenu()
{
    ccMenuList* ml = &menuListDt[menu];
    int key;
    char* str;
    int n;
    char* m1;
#if defined(VERSION_US) || defined(VERSION_PAL)
    char* m2;
#endif

    switch (proccess) {
    case 0:
        str = dialogDefault;
        menuKanji->Extract(str);
        ml->select = 0;
        proccess++;
        break;
    case 1:
        Select(0, 0);
        if (ccSys->pad[0].push & saveData->assignPADcancel) {
            if (game->status != 1) {
                ccSeOn(0x13);
            }
            else {
                ccSeOn(7);
            }

            key = saveData->assignPADcancel;
        }
        else if (ccSys->pad[0].push & saveData->assignPADok) {
            if (game->status != 1) {
                ccSeOn(0x12);
            }
            else {
                ccSeOn(4);
            }

            key = saveData->assignPADok;
        }
        else {
            key = 0;
        }

        if (key == saveData->assignPADok) {
            if (ml->select == 1) {
                menuNext = -1;
                menuStatus = 3;
                if (still == 1) {
                    ccWakeAllThread();
                    Disp();
                    ccBreathThread(1);
                    still = 0;
                    fontOnFlip();
                    menuLayer->OnFlipExcept();
                }
            }
            else {
                menuNext = 9;
                menuListDt[menuNext].prev = menu;
                proccess = 0;
                waitCount = 0;
                menuStatus = 3;
                menuWindow->InitCursol(1);
            }
        }
        else if (key == saveData->assignPADcancel) {
            menuNext = -1;
            menuStatus = 3;
            if (still == 1) {
                ccWakeAllThread();
                Disp();
                ccBreathThread(1);
                still = 0;
                fontOnFlip();
                menuLayer->OnFlipExcept();
            }
        }
        break;
    }

    n = volumeNum - 1;
    if (n < 0) {
        n = 0;
    }

    str = clearFlagStr[n];
#if defined(VERSION_US) || defined(VERSION_PAL)
    m2 = ccKanjiStrSeparate(str, 2);
#endif
    m1 = ccKanjiStrSeparate(str, 1);
#if defined(VERSION_JP) || defined(VERSION_KR)
    ccMsg->DispInfo(ccKanjiStrSeparate(str, 0), m1, 0, 0);
#else
    ccMsg->DispInfo(ccKanjiStrSeparate(str, 0), m1, m2, 0);
#endif
}

void ccDtMenu::SaveMenu()
{
    ccMenuList* ml = &menuListDt[menu];
    int key;
    char* msg;
    char* m0;
    char* m1;
    char* m2;
    char* m3;
    ccMsgData m;

    switch (proccess) {
    case 0:
        saveSys->StartReq(3);
        menuStatus = 0;
        ml->disp = 4;
        ml->index = saveSys->GetPort();
        ml->page = saveSys->GetFileNum();
        ml->select = ml->index;
        ml->sx = 4;
        waitCount = 0;
#ifdef VERSION_PAL
        mcFormatted = 0;
#endif
        proccess++;
    case 1:
        if (menuStatus == 0 && waitCount == 0) {
            exceptionDisp = 1;
            menuStatus = 1;
            ml->disp = 4;
#ifdef VERSION_JP
            ml->x = 9;
#elif defined(VERSION_KR)
            ml->x = 16;
#else
            ml->x = 11;
#endif
            ml->y = 2;
            saveSys->SlotSelectReq();
            menuWindow->InitCursol(1);
            proccess++;
        }
        break;
    case 2:
        ml->select = ml->index;
        Select(0, 0);
        ml->index = ml->select;
        if (ccSys->pad[0].push & saveData->assignPADcancel) {
            if (game->status != 1) {
                ccSeOn(0x13);
            }
            else {
                ccSeOn(7);
            }

            key = saveData->assignPADcancel;
        }
        else if (ccSys->pad[0].push & saveData->assignPADok) {
            if (game->status != 1) {
                ccSeOn(0x12);
            }
            else {
                ccSeOn(4);
            }

            key = saveData->assignPADok;
        }
        else {
            key = 0;
        }

        if (key == saveData->assignPADok) {
            menuWindow->InitCursol(1);
            saveSys->LoadInfoReq(ml->index);
            menuStatus = 3;
            ml->select = 0;
            waitCount = 10;
            proccess++;
        }
        else if (key == saveData->assignPADcancel) {
            menuWindow->InitCursol(1);
            proccess = 100;
        }
        break;
    case 3:
        if (saveSys->result == 1) {
            proccess++;
        }
        break;
    case 4:
        if (menuStatus == 0 && waitCount == 0) {
            exceptionDisp = 0;
            ml->disp = 4;
            ml->x = 24;
            ml->y = 12;
            ml->select = ml->page;
            menuWindow->InitCursol(1);
            saveSys->SaveSelectReq();
            proccess++;
        }
        break;
    case 5:
#ifdef VERSION_JP
        if (saveSys->result == 0x16) {
#else
        if (saveSys->result == 0x19) {
#endif
            exceptionDisp = 2;
            menuStatus = 1;
            ml->select = ml->page;
            Select(0, 0);
            ml->page = ml->select;
            if (ccSys->pad[0].push & saveData->assignPADcancel) {
                if (game->status != 1) {
                    ccSeOn(0x13);
                }
                else {
                    ccSeOn(7);
                }

                key = saveData->assignPADcancel;
            }
            else if (ccSys->pad[0].push & saveData->assignPADok) {
                if (game->status != 1) {
                    ccSeOn(0x12);
                }
                else {
                    ccSeOn(4);
                }

                key = saveData->assignPADok;
            }
            else {
                key = 0;
            }

            if (key == saveData->assignPADok) {
                menuWindow->InitCursol(1);
                saveSys->SaveDataReq(ml->page);
                menuStatus = 3;
                ml->select = 0;
                waitCount = 10;
                proccess++;
            }
            else if (key == saveData->assignPADcancel) {
                menuWindow->InitCursol(1);
                menuStatus = 3;
                waitCount = 10;
                proccess = 1;
            }
        }
        break;
    case 6:
        if (saveSys->result == 1) {
            proccess++;
        }
        break;
    case 7:
        if (waitCount == 0 && saveSys->result == 1) {
            proccess = 4;
        }
        break;
    case 100:
        saveSys->EndReq();
        menuStatus = 3;
        proccess++;
        break;
    case 101:
        if (menuStatus == 0) {
            exceptionDisp = 0;
            menuNext = -1;
            menuStatus = 3;
            if (still == 1) {
                ccWakeAllThread();
                Disp();
                ccBreathThread(1);
                still = 0;
                fontOnFlip();
                menuLayer->OnFlipExcept();
            }
        }
        break;
    }

    if (waitCount > 0) {
        waitCount--;
    }
    else {
        waitCount = 0;
    }

    if (proccess < 100) {
        int result;
        int status;
        int code;
        int ask;

        result = saveSys->result;
        status = result & 0xFFF;
        if (status == 0 && proccess != 1) {
            saveSys->NextProccess(0);
            menuStatus = 3;
            waitCount = 10;
            proccess = 1;
        }

        if (status == 2) {
            saveSys->LoadInfoReq(ml->index);
        }

        if (status == SAVE_WRITE_DONE) {
            ConfirmSave(result, ml->sx, waitCount);
        }
        else if (status == SAVE_DIRECTORY_CREATED) {
            ConfirmSave(result, ml->sx, waitCount);
        }
        else if (status == SAVE_CARD_FORMATTED) {
            ConfirmSave(result, ml->sx, waitCount);
        }

        code = result & 0x3000;
        if (code) {
            if (menuStatus != 0 && menuStatus != 3) {
                menuStatus = 3;
                waitCount = 10;
            }

            if (waitCount == 0) {
#ifdef VERSION_PAL
                if (mcFormatted == 1) {
                    if (status == 0x22) {
                        saveSys->NextProccess(0);
                        waitCount = 10;
                        ccMsg->cursol = 0;
                    }
                    else if (status == 0x26) {
                        saveSys->NextProccess(0);
                        waitCount = 10;
                        ccMsg->cursol = 0;
                        mcFormatted = 0;
                    }
                    else {
                        int ok;

                        if (ccSys->pad[0].push & saveData->assignPADok) {
                            if (game->GetStatus() != 1) {
                                ccSeOn(0x12);
                            }
                            else {
                                ccSeOn(4);
                            }

                            ok = saveData->assignPADok;
                        }
                        else {
                            ok = 0;
                        }

                        if (ok) {
                            saveSys->NextProccess(0);
                            waitCount = 10;
                            ccMsg->cursol = 0;
                        }
                    }
                }
#else
                int ok;

                if (ccSys->pad[0].push & saveData->assignPADok) {
                    if (game->status != 1) {
                        ccSeOn(0x12);
                    }
                    else {
                        ccSeOn(4);
                    }

                    ok = saveData->assignPADok;
                }
#endif
                else {
#ifdef VERSION_PAL
                    int ok;

                    if (ccSys->pad[0].push & saveData->assignPADok) {
                        if (game->GetStatus() != 1) {
                            ccSeOn(0x12);
                        }
                        else {
                            ccSeOn(4);
                        }

                        ok = saveData->assignPADok;
                    }
                    else {
                        ok = 0;
                    }

                    if (ok) {
                        saveSys->NextProccess(0);
                        waitCount = 10;
                        ccMsg->cursol = 0;
                    }
#else
                    ok = 0;
#endif
                }

#ifndef VERSION_PAL
                if (ok) {
                    saveSys->NextProccess(0);
                    waitCount = 10;
                    ccMsg->cursol = 0;
                }
#endif
            }
        }

        ask = result & 0x8000;
        if (ask) {
            if (menuStatus == 0 && waitCount == 0) {
                exceptionDisp = 0;
                menuStatus = 1;
                ml->disp = 11;
                ml->x = 6;
                ml->y = 2;
                ml->select = 1;
                menuWindow->InitCursol(1);
                msg = dialogDefault;
                menuKanji->Extract(msg);
            }

            if (waitCount == 0) {
                Select(0, 0);
                if (ccSys->pad[0].push & saveData->assignPADcancel) {
                    if (game->status != 1) {
                        ccSeOn(0x13);
                    }
                    else {
                        ccSeOn(7);
                    }

                    key = saveData->assignPADcancel;
                }
                else if (ccSys->pad[0].push & saveData->assignPADok) {
                    if (game->status != 1) {
                        ccSeOn(0x12);
                    }
                    else {
                        ccSeOn(4);
                    }

                    key = saveData->assignPADok;
                }
                else {
                    key = 0;
                }

                if (key == saveData->assignPADok) {
                    saveSys->NextProccess(1 - ml->select);
                    menuStatus = 3;
                    waitCount = 10;
                }
                else if (key == saveData->assignPADcancel) {
                    saveSys->NextProccess(0);
                    menuStatus = 3;
                    waitCount = 10;
                }
            }
        }

        ml->sx = result;
        if (waitCount == 0) {
            msg = saveSys->GetMessage(result);
            if (msg) {
                if (result & 0x1B000) {
                    m0 = ccKanjiStrSeparate(msg, 0);
                    m1 = ccKanjiStrSeparate(msg, 1);
                    m2 = ccKanjiStrSeparate(msg, 2);
                    m3 = ccKanjiStrSeparate(msg, 3);
                    if (!*m0) {
                        m0 = 0;
                    }

                    if (!*m1) {
                        m1 = 0;
                    }

                    if (!*m2) {
                        m2 = 0;
                    }

                    if (!*m3) {
                        m3 = 0;
                    }

                    ccMsg->DispInfo(m0, m1, m2, m3);
                    if (code) {
                        SetCursol(ccMsg, 1);
                    }
                    else if (!ask) {
                        SetCursol(ccMsg, 3);
                    }
                }
                else if (menuStatus) {
                    m.emode = 0x100;
                    m.str[0] = 0;
                    m.str[1] = ccKanjiStrSeparate(msg, 0);
                    m.str[2] = ccKanjiStrSeparate(msg, 1);
                    m.str[3] = ccKanjiStrSeparate(msg, 2);
                    ccMsg->DispMsg(&m, 0);
                }
            }
        }
    }
}

// exceptionDisp 1: card slots; 2: file list
void ccDtMenu::SaveMenuDisp()
{
    ccMenuList* ml = &menuListDt[menu];
    int i;
#ifdef VERSION_KR
    int x;
#endif
    int k;
    ccSaveDataInfo* info;
#ifdef VERSION_JP
    int col;
    int x;
#elif defined(VERSION_US) || defined(VERSION_PAL)
    int x;
#endif
    int t;
    int h;
    int m;
    int sec;
    ccSaveSys* ss;
#ifndef VERSION_JP
    int col;
#endif
    char buf[192];

    switch (exceptionDisp) {
    case 1:
        menuKanji->Extract(recordMenuStr);
#ifdef VERSION_KR
        menuKanji->SetClm(MENU_TEXT_COLUMNS, 0, 0, 1);
        x = 256 - ml->x * 7;
#else
        menuKanji->SetClm(MENU_TEXT_COLUMNS, 0, 0, 1);
#endif
        menuWindow->SetType(1);
        menuWindow->SetColor(7);
        menuWindow->SetAlpha(alpha);
#ifdef VERSION_KR
        menuWindow->SetPos(x, 136.0f);
        menuWindow->DispSquare(ml->x, ml->y, 0);
        menuKanji->SetColor(7);
        menuKanji->SetAlpha(alpha);
#elif defined(VERSION_PAL)
        menuWindow->SetPos(179.0f, 136.0f);
        menuWindow->DispSquare(LOCALIZED(ml->x, 14, 13, 12, 13), ml->y, 0);
#else
        menuWindow->SetPos(179.0f, 136.0f);
        menuWindow->DispSquare(ml->x, ml->y, 0);
#endif
        for (i = 0; i < ml->y; i++) {
            if (ml->index == i) {
#ifdef VERSION_JP
                menuWindow->DispSelectCursol(179.0f, i * 20 + 152, 9, ml->index, alpha, 3);
#elif defined(VERSION_KR)
                menuWindow->DispSelectCursol(x, i * 20 + 152, ml->x, ml->index, alpha, 3);
#elif defined(VERSION_PAL)
                menuWindow->DispSelectCursol(179.0f, i * 20 + 152, LOCALIZED(11, 14, 13, 12, 13), ml->index, alpha, 3);
#else
                menuWindow->DispSelectCursol(179.0f, i * 20 + 152, 11, ml->index, alpha, 3);
#endif
            }

#ifdef VERSION_KR
            menuKanji->SetPos(x + 18, i * 20 + 152);
            menuKanji->MakePacket(4, 1);
            menuKanji->SetPos(x + 84, i * 20 + 152);
            menuKanji->MakePacket(5, 1);
            menuKanji->SetPos(x + 188, i * 20 + 152);
#else
            menuKanji->SetColor(7);
            menuKanji->SetAlpha(alpha);
            menuKanji->SetPos(193.0f, i * 20 + 152);
#ifdef VERSION_PAL
            menuKanji->MakePacket(4, 1);
            menuKanji->SetPos(LOCALIZED(289.0f, 313.0f, 289.0f, 313.0f, 281.0f), i * 20 + 152);
#elif defined(VERSION_US)
            menuKanji->MakePacket(4, 1);
            menuKanji->SetPos(289.0f, i * 20 + 152);
#endif
#endif
            menuKanji->MakePacket(i, 1);
        }
        break;
    case 2:
        x = 256 - (ml->x + 2) * 14 / 2;
        menuWindow->SetType(1);
        menuWindow->SetColor(7);
        menuWindow->SetAlpha(alpha);
        menuWindow->SetPos(x, 80.0f);
        menuWindow->DispSquare(ml->x, ml->y, 0);
        font->SetType(1);
        font->ctrl &= ~0x10;

        // Eight file names per settingKanji
        k = 0;
        for (i = 0; i < 12; i++) {
            col = i % 8;
            if (col == 0) {
                buf[0] = 0;
                settingKanji[k]->SetClm(MENU_TEXT_COLUMNS, 0, 0, 1);
            }

            if (ml->page == i) {
                menuWindow->DispSelectCursol(x, i * 20 + 96, ml->x, ml->page, alpha, 3);
            }

            ss = saveSys;
            info = &ss->info[i];
            if (info->clearFlag >= volumeNum) {
                settingKanji[k]->SetColor(6);
                font->SetColor(6);
            }
            else if (info->parodyFlag) {
                settingKanji[k]->SetColor(18);
                font->SetColor(18);
            }
            else {
                settingKanji[k]->SetColor(7);
                font->SetColor(7);
            }

            settingKanji[k]->SetAlpha(alpha);
            font->SetAlpha(alpha);
            font->SetPos(x + 14, i * 20 + 96);
            font->MakeNum(0, 2, i + 1);
            font->MakePacketStr((char*)":", 0);
            if (info->status) {
                ccKanjiStrcat(buf, info->name, MENU_TEXT_COLUMNS);
                settingKanji[k]->SetPos(x + 56, i * 20 + 96);
                settingKanji[k]->MakePacket(col, 1);
                font->SetPos(x + 182, i * 20 + 96);
                font->MakePacketStr((char*)"LV", 0);
                if (info->level < 10) {
                    font->MakeNum(0, 1, info->level);
                }
                else {
                    font->MakeNum(0, 2, info->level);
                }

                font->SetPos(x + 238, i * 20 + 96);

                // Play time is in frames (60/s); +100 forces a leading zero
                if (info->playtime < 999 * 216000 + 59 * 3600 + 59 * 60) {
                    t = info->playtime;
                    h = t / 216000;
                    t -= h * 216000;
                    m = t / 3600;
                    t -= m * 3600;
                    sec = t / 60;
                    if (m < 10) {
                        m += 100;
                    }

                    if (sec < 10) {
                        sec += 100;
                    }

                    font->MakeNum(0, 3, h);
                    font->MakePacketStr((char*)":", 0);
                    font->MakeNum(0, 2, m);
                    font->MakePacketStr((char*)":", 0);
                    font->MakeNum(0, 2, sec);
                }
                else {
                    font->MakePacketStr((char*)"999:59:59", 0);
                }
            }
            else {
#if defined(VERSION_JP) || defined(VERSION_KR)
                ccKanjiStrcat(buf, recordMenuStr + 36, MENU_TEXT_COLUMNS);
#else
                ccKanjiStrcat(buf, recordMenuStr + 32, MENU_TEXT_COLUMNS);
#endif
                settingKanji[k]->SetPos(x + 56, i * 20 + 96);
                settingKanji[k]->MakePacket(col, 1);
            }

            if (col == 7) {
                settingKanji[k]->Extract(buf);
                k++;
            }
        }

        if (i % 8) {
            settingKanji[k]->Extract(buf);
        }
        break;
    }
}

#ifndef VERSION_JP
void ccDtMenu::VoiceMenu()
{
    ccMenuList* ml = &menuListDt[menu];
    int key;
    char* str;

    switch (proccess) {
    case 0:
        str = dialogVoice;
        menuKanji->Extract(str);
        ml->select = saveData->voice == 1 ? 0 : 1;
        ml->x = 6;
        ml->y = 2;
        if (saveData->voice == 1) {
            str = ccKanjiStrSeparate(voiceMenuInfo[0], 0);
        }
        else {
            str = ccKanjiStrSeparate(voiceMenuInfo[1], 0);
        }

        ccMsg->OpenInfo(str, 0, 0, 0, -1, -1);
        exceptionDisp = 1;
        proccess++;
#ifdef VERSION_PAL
        settingEndFlag = 0;
        settingEndCnt = 0;
#endif
    case 1:
#ifdef VERSION_PAL
        if (!settingEndFlag) {
            Select(0, 0);
            if (ccSys->pad[0].push & saveData->assignPADcancel) {
                if (game->status != 1) {
                    ccSeOn(0x13);
                }
                else {
                    ccSeOn(7);
                }

                key = saveData->assignPADcancel;
            }
            else if (ccSys->pad[0].push & saveData->assignPADok) {
                if (game->status != 1) {
                    ccSeOn(0x12);
                }
                else {
                    ccSeOn(4);
                }

                key = saveData->assignPADok;
            }
            else {
                key = 0;
            }

            if (key == saveData->assignPADcancel) {
                ccMsg->Close();
                menuNext = menuListDt[menu].prev;
                menuStatus = 3;
                proccess = 0;
                waitCount = 0;
                menuWindow->InitCursol(1);
            }
            else if (key == saveData->assignPADok) {
                if (ml->select == 0) {
                    saveData->voice = 1;
                    str = ccKanjiStrSeparate(voiceMenuInfo[0], 0);
                }
                else {
                    saveData->voice = 0;
                    str = ccKanjiStrSeparate(voiceMenuInfo[1], 0);
                }

                ccMsg->ChangeInfo(str, 0, 0, 0, -1, -1);
                menuWindow->InitCursol(1);
                settingEndCnt = 0;
                settingEndFlag = 1;
            }
        }
        else if (settingEndCnt > SETTING_END_WAIT) {
            settingEndCnt = 0;
            settingEndFlag = 0;
            ccMsg->Close();
            menuNext = menuListDt[menu].prev;
            menuStatus = 3;
            proccess = 0;
            waitCount = 0;
            menuWindow->InitCursol(1);
        }
#else
        Select(0, 0);
        if (ccSys->pad[0].push & saveData->assignPADcancel) {
            if (game->status != 1) {
                ccSeOn(0x13);
            }
            else {
                ccSeOn(7);
            }

            key = saveData->assignPADcancel;
        }
        else if (ccSys->pad[0].push & saveData->assignPADok) {
            if (game->status != 1) {
                ccSeOn(0x12);
            }
            else {
                ccSeOn(4);
            }

            key = saveData->assignPADok;
        }
#endif
        else {
#ifdef VERSION_PAL
            settingEndCnt++;
#else
            key = 0;
#endif
        }

#ifndef VERSION_PAL
        if (key == saveData->assignPADcancel) {
            ccMsg->Close();
            menuNext = menuListDt[menu].prev;
            menuStatus = 3;
            proccess = 0;
            waitCount = 0;
            menuWindow->InitCursol(1);
        }
        else if (key == saveData->assignPADok) {
            if (ml->select == 0) {
                saveData->voice = 1;
                str = ccKanjiStrSeparate(voiceMenuInfo[0], 0);
            }
            else {
                saveData->voice = 0;
                str = ccKanjiStrSeparate(voiceMenuInfo[1], 0);
            }

            ccMsg->ChangeInfo(str, 0, 0, 0, -1, -1);
            menuWindow->InitCursol(1);
        }
#endif
        break;
    }
}

void ccDtMenu::VoiceMenuDisp()
{
    ccMenuList* ml = &menuListDt[menu];
    int w = ml->x;
    int i;

    menuWindow->SetPos(200.0f, 248.0f);
    menuWindow->DispSquare(ml->x, ml->y, 0);
    menuKanji->SetClm(MENU_TEXT_COLUMNS, 0, 0, 1);
    for (i = 0; i < ml->y; i++) {
        if (game->status == 1) {
            if (ml->select == i) {
                menuKanji->SetColor(20);
            }
            else {
                menuKanji->SetColor(7);
            }
        }
        else {
            if (ml->select == i) {
                menuWindow->DispSelectCursol(200, i * 20 + 264, w, ml->select, alpha, 3);
            }

            // Highlight the current setting
            if (i == 0) {
                if (saveData->voice == 1) {
                    menuKanji->SetColor(6);
                }
                else {
                    menuKanji->SetColor(7);
                }
            }
            else {
                if (!saveData->voice) {
                    menuKanji->SetColor(6);
                }
                else {
                    menuKanji->SetColor(7);
                }
            }
        }

        menuKanji->SetAlpha(alpha);
        menuKanji->SetPos(214.0f, i * 20 + 264);
        menuKanji->MakePacket(i, 1);
    }
}

void ccDtMenu::StrwinMenu()
{
    ccMenuList* ml = &menuListDt[menu];
    int key;
    char* str;

    switch (proccess) {
    case 0:
        str = dialogOnOff;
        menuKanji->Extract(str);
        ml->select = saveData->strWinMode ? 0 : 1;
        ml->x = 6;
        ml->y = 2;
        if (saveData->strWinMode) {
            str = ccKanjiStrSeparate(strwinMenuInfo[0], 0);
        }
        else {
            str = ccKanjiStrSeparate(strwinMenuInfo[1], 0);
        }

        ccMsg->OpenInfo(str, 0, 0, 0, -1, -1);
        exceptionDisp = 1;
        proccess++;
#ifdef VERSION_PAL
        settingEndFlag = 0;
        settingEndCnt = 0;
#endif
    case 1:
#ifdef VERSION_PAL
        if (!settingEndFlag) {
            Select(0, 0);
            if (ccSys->pad[0].push & saveData->assignPADcancel) {
                if (game->status != 1) {
                    ccSeOn(0x13);
                }
                else {
                    ccSeOn(7);
                }

                key = saveData->assignPADcancel;
            }
            else if (ccSys->pad[0].push & saveData->assignPADok) {
                if (game->status != 1) {
                    ccSeOn(0x12);
                }
                else {
                    ccSeOn(4);
                }

                key = saveData->assignPADok;
            }
            else {
                key = 0;
            }

            if (key == saveData->assignPADcancel) {
                ccMsg->Close();
                menuNext = menuListDt[menu].prev;
                menuStatus = 3;
                proccess = 0;
                waitCount = 0;
                menuWindow->InitCursol(1);
            }
            else if (key == saveData->assignPADok) {
                if (ml->select == 0) {
                    saveData->strWinMode = 1;
                    str = ccKanjiStrSeparate(strwinMenuInfo[0], 0);
                }
                else {
                    saveData->strWinMode = 0;
                    str = ccKanjiStrSeparate(strwinMenuInfo[1], 0);
                }

                ccMsg->ChangeInfo(str, 0, 0, 0, -1, -1);
                menuWindow->InitCursol(1);
                settingEndCnt = 0;
                settingEndFlag = 1;
            }
        }
        else if (settingEndCnt > SETTING_END_WAIT) {
            settingEndCnt = 0;
            settingEndFlag = 0;
            ccMsg->Close();
            menuNext = menuListDt[menu].prev;
            menuStatus = 3;
            proccess = 0;
            waitCount = 0;
            menuWindow->InitCursol(1);
        }
#else
        Select(0, 0);
        if (ccSys->pad[0].push & saveData->assignPADcancel) {
            if (game->status != 1) {
                ccSeOn(0x13);
            }
            else {
                ccSeOn(7);
            }

            key = saveData->assignPADcancel;
        }
        else if (ccSys->pad[0].push & saveData->assignPADok) {
            if (game->status != 1) {
                ccSeOn(0x12);
            }
            else {
                ccSeOn(4);
            }

            key = saveData->assignPADok;
        }
#endif
        else {
#ifdef VERSION_PAL
            settingEndCnt++;
#else
            key = 0;
#endif
        }

#ifndef VERSION_PAL
        if (key == saveData->assignPADcancel) {
            ccMsg->Close();
            menuNext = menuListDt[menu].prev;
            menuStatus = 3;
            proccess = 0;
            waitCount = 0;
            menuWindow->InitCursol(1);
        }
        else if (key == saveData->assignPADok) {
            if (ml->select == 0) {
                saveData->strWinMode = 1;
                str = ccKanjiStrSeparate(strwinMenuInfo[0], 0);
            }
            else {
                saveData->strWinMode = 0;
                str = ccKanjiStrSeparate(strwinMenuInfo[1], 0);
            }

            ccMsg->ChangeInfo(str, 0, 0, 0, -1, -1);
            menuWindow->InitCursol(1);
        }
#endif
        break;
    }
}

void ccDtMenu::StrwinMenuDisp()
{
    ccMenuList* ml = &menuListDt[menu];
    int w = ml->x;
    int i;

    menuWindow->SetPos(200.0f, 248.0f);
    menuWindow->DispSquare(ml->x, ml->y, 0);
    menuKanji->SetClm(MENU_TEXT_COLUMNS, 0, 0, 1);
    for (i = 0; i < ml->y; i++) {
        if (game->status == 1) {
            if (ml->select == i) {
                menuKanji->SetColor(20);
            }
            else {
                menuKanji->SetColor(7);
            }
        }
        else {
            if (ml->select == i) {
                menuWindow->DispSelectCursol(200, i * 20 + 264, w, ml->select, alpha, 3);
            }

            // Highlight the current setting
            if (i == 0) {
                if (saveData->strWinMode) {
                    menuKanji->SetColor(6);
                }
                else {
                    menuKanji->SetColor(7);
                }
            }
            else {
                if (!saveData->strWinMode) {
                    menuKanji->SetColor(6);
                }
                else {
                    menuKanji->SetColor(7);
                }
            }
        }

        menuKanji->SetAlpha(alpha);
        menuKanji->SetPos(214.0f, i * 20 + 264);
        menuKanji->MakePacket(i, 1);
    }
}
#endif
