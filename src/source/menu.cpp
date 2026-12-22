#line 2 "D:\\usr\\RpgUS\\prog\\source\\menu.cpp"
#include "source/menu.h"
#include "source/dtmenu.h"
#include "source/menuwin.h"
#include "source/message.h"
#include "source/timing.h"

#include "libvu0.h"
#include "math.h"
#include "stdlib.h"
#ifdef VERSION_PAL
#include "stdio.h"
#endif
#include "string.h"

#include "source/effect.h"
#include "source/evmng.h"
#include "source/itemlist.h"
#include "source/shoplist.h"
#include "source/skill.h"
#ifndef VERSION_JP
#include "source/trapitemlist.h"
#endif
#include "source/useitem.h"
#include "source/boss.h"
#include "source/calc.h"
#include "source/camera.h"
#include "source/ccSaveData.h"
#include "source/enemy.h"
#include "source/enetable.h"
#include "source/entctrl.h"
#include "source/event.h"
#include "source/filelib.h"
#include "source/gamectrl.h"
#include "source/gimmick.h"
#include "source/mother.h"
#include "source/party.h"
#include "source/personal.h"
#include "source/pgbreed.h"
#ifndef VERSION_US
#include "source/pgrace.h"
#endif
#include "source/save_menu.h"
#include "source/sdmng.h"
#include "source/skillparam.h"
#include "source/player.h"
#include "source/sndlib.h"
#include "source/spcchar.h"
#include "source/stream.h"
#include "source/condition_icon.h"
#ifndef VERSION_JP
#include "source/uprollstr.h"
#endif
#include "source/world_man.h"
#include "source/spc.h"
#include "source/merchan.h"
#include "source/evmsg.h"
#include "source/fetbl.h"
#include "source/menumsg.h"
#include "source/msgtbl.h"
#ifndef VERSION_US
#include "source/strdemo.h"
#include "source/strmsg.h"
#include "source/book.h"
#include "source/desktop_flags.h"
#endif

#include "system/fade.h"
#include "system/font.h"
#include "system/libcc3d.h"
#include "system/libccs.h"
#include "system/libccs2.h"
#include "system/sprite.h"
#include "system/syslayer.h"
#include "system/system.h"
#include "system/thread.h"
#include "system/thread_cleanup.h"

class ccStrParty {
public:
    /* 0x00 */ ccClump* cmp[3];
    /* 0x0C */ ccAnm* anm[3];
}; /* size 0x18 */

// Gate hacking: four virus core counts set against the area's protect
class ccHackMenu {
public:
    /* 0x00 */ int crystal;
    /* 0x04 */ int frame;
    /* 0x08 */ int complete;
    /* 0x0C */ int fontStatus;
    /* 0x10 */ int fontAlpha;
    /* 0x14 */ int select;
    /* 0x18 */ int selectCnt;
    /* 0x1C */ int selectOld;
    /* 0x20 */ int setNum[4];
    /* 0x30 */ sceVu0FMATRIX mat;
    /* 0x70 */ ccStream* ccs;
    /* 0x74 */ ccLayer* layer;
    /* 0x78 */ ccLayer* maskLayer;
    /* 0x7C */ ccAnm* camAnm;
    /* 0x80 */ ccAnm* backAnm;
    /* 0x84 */ ccAnm* crystalAnm;
    /* 0x88 */ ccAnm* frameAnm;
    /* 0x8C */ ccAnm* compAnm;
    /* 0x90 */ ccSprite* hackMask;

    ccHackMenu(ccStream* c);
    ~ccHackMenu()
    {
        delete hackMask;
        delete compAnm;
        delete frameAnm;
        delete crystalAnm;
        delete backAnm;
        delete camAnm;
        delete maskLayer;
        delete layer;
    }

    void SetView(ccLayer* l)
    {
        ccAnm* a;
        ccCam* c;

        ccLayer::active = l;
        a = camAnm;
        c = a->cam;
        l->view->SetView(*c, 0);
    }

    void CloseFrame()
    {
        frame = 1;
        frameAnm->SetAnm(ccs, "ANM_xdhfram1", 0);
        frameAnm->SetFogSw(0);
        fontStatus = 3;
    }

    void Draw();
    int Select();
}; /* size 0xA0 */
typedef char check_size_ccHackMenu[sizeof(ccHackMenu) == 0xa0 ? 1 : -1];

#if defined(VERSION_JP) || defined(VERSION_KR)
static short defEquipMenu[8];
#endif

static void ccThEquipMenu(ccTscb* tscb);
static void ccThPartyAdd(ccTscb* tscb);
#ifdef VERSION_JP
static void ccEquipChangeMenuSub(ccCondition* con, ccCharParamElement* real, short* sklist, int ca, int sid);
#else
static void ccEquipChangeMenuSub(int spcNum, ccCondition* con, ccCharParamElement* real, short* sklist, int ca, int sid);
#endif
static void ccThStrParty(ccTscb* tscb);
static void ccThGtHackMenu(ccTscb* tscb);
#if defined(VERSION_US) || defined(VERSION_JP)
static inline void SetSpeedValue(ccChar* c, float v)
{
    c->condition.speedValue = v;
}

static inline void SetConditionNum(ccChar* c, int n)
{
    c->conditionNum = n;
}
#endif

static char** ccCheckMenuFaceName(int num);
static char** ccCheckMenuFaceNameParty(int num);
static void ccThStrPartyDelete(void* t);
// Static: the main image has a function of the same name
static void ccThControllerMenu(ccTscb* tscb);

static inline int SelectedEntry(ccMenuList* l)
{
    return l->data[l->select];
}

static inline int CancelPush()
{
    if (ccSys->pad[0].push & saveData->assignPADcancel) {
        ccSeOn(19);
        return saveData->assignPADcancel;
    }

    return 0;
}

static inline int OkPush()
{
    if (ccSys->pad[0].push & saveData->assignPADok) {
        ccSeOn(18);
        return saveData->assignPADok;
    }

    return 0;
}

static inline void SaveScreenOffset(ccSaveData* s, int x, int y)
{
    s->screenX = x;
    s->screenY = y;
}

// Restarts the help text fade-in
static inline void SetKanjiAlpha(ccMessage* m, int a)
{
    m->kanjiAlpha = a;
}

static inline int OkCancelPush()
{
    if (ccSys->pad[0].push & saveData->assignPADcancel) {
        ccSeOn(19);
        return saveData->assignPADcancel;
    }

    if (ccSys->pad[0].push & saveData->assignPADok) {
        ccSeOn(18);
        return saveData->assignPADok;
    }

    return 0;
}

static inline void SetKanji(ccKanji* k, char* str)
{
    k->Extract(str);
}

#if defined(VERSION_KR) || defined(VERSION_PAL)
static inline int CharBaseType(ccChar* c)
{
    int t = c->base->type;
    return t;
}

static inline int Low16(int v)
{
    int r = v & 0xFFFF;
    return r;
}

static inline int CharBaseIdNoCSE(ccChar* c) // FAKEMATCH
{
    return (*(ccCharBaseParam* volatile*)&c->base)->id;
}

static inline char* CharBaseName(ccChar* c)
{
    char* n = c->base->name;
    return n;
}

#ifdef VERSION_KR
static inline ccEvMsgData* EvMsgAt(ccEvMsgData* em, int idx)
{
    ccEvMsgData* m = &em[idx];
    return m;
}
#endif
#endif

static inline void OpenTalk(ccEvMsgData* m, char* name)
{
    ccMsg->Open(m, name, -1, -1);
}

static inline void OpenTalk(ccMsgData* m, char* name)
{
    ccMsg->Open(m, name, -1, -1);
}

#ifndef VERSION_US
static inline void ChangeTalk(ccMsgData* m, char* name)
{
    ccMsg->Change(m, name, -1, -1);
}

static inline void DispTalk(ccMsgData* m, char* name)
{
    ccMsg->DispMsg(m, name);
}

#ifdef VERSION_PAL
static inline ccEvMsgData* EvMsgAt(ccEvMsgData* em, int idx)
{
    ccEvMsgData* m = &em[idx];
    return m;
}
#endif
#endif

static inline void OpenEvMsg(ccEvMsgData* m, char* name, int grp, int msgnum)
{
    ccMsg->Open(m, name, grp, msgnum);
}

static inline void ChangeEvMsg(ccEvMsgData* m, char* name, int grp, int msgnum)
{
    ccMsg->Change(m, name, grp, msgnum);
}

static inline void OpenInfo1(char* m0)
{
    ccMsg->OpenInfo(m0, 0, 0, 0, -1, -1);
}

static inline void OpenInfo2(char* m0, char* m1)
{
    ccMsg->OpenInfo(m0, m1, 0, 0, -1, -1);
}

static inline void OpenInfo3(char* m0, char* m1, char* m2, int grp, int msgnum)
{
    ccMsg->OpenInfo(m0, m1, m2, 0, grp, msgnum);
}

static inline void ChangeInfo3(char* m0, char* m1, char* m2)
{
    ccMsg->ChangeInfo(m0, m1, m2, 0, -1, -1);
}

#ifndef VERSION_PAL
static inline void DispInfo2(char* m0, char* m1)
{
    ccMsg->DispInfo(m0, m1, 0, 0);
}
#endif

static inline void ChangeInfo3(char* m0, char* m1, char* m2, int grp, int msgnum)
{
    ccMsg->ChangeInfo(m0, m1, m2, 0, grp, msgnum);
}

static inline void ChangeInfo2(char* m0, char* m1)
{
    ccMsg->ChangeInfo(m0, m1, 0, 0, -1, -1);
}

#ifdef VERSION_JP
static short f_limitTbl[20] = { 5, 15, 26, 38, 51, 11, 21, 36, 52, 69, 9, 19, 30, 42, 55, 15, 25, 40, 56, 73 };
static short* feTbl[10] = { feTbl1, feTbl2, feTbl3, feTbl4, feTbl5, feTbl6, feTblH, feTblA, feTblG, feTblB };

static short defPersonalTownMenu[11] = { 7, 9, 8, 4, 5, 6, 7, 8, 61, 9, 11 };
static short defPersonalFieldMenu[10] = { 7, 9, 7, 4, 5, 6, 7, 8, 61, 10 };
static short defPersonalDungeonMenu[9] = { 7, 9, 6, 4, 5, 6, 7, 8, 61 };
static short defOptionMenu[9] = { 7, 9, 6, 13, 14, 15, 16, 18, 17 };
static short defPartyMenu[6] = { 7, 9, 3, 66, 67, 68 };
#else
#ifndef VERSION_US
#include "source/condition_time.inc"
static const short ABILITY_DOWN_TIME = CONDITION_TIME(15.0f);
static const int WIN_ICON_XS = 32.0f;
static const int WIN_ICON_YS = 32.0f;
static const int WIN_ICON_YP = 352 - WIN_ICON_YS;
#endif

static short defPersonalTownMenu[11] = { 7, 9, 8, 4, 5, 6, 7, 8, 63, 9, 11 };
static short defPersonalFieldMenu[11] = { 7, 9, 8, 4, 5, 6, 7, 8, 63, 87, 10 };
static short defPersonalDungeonMenu[10] = { 7, 9, 7, 4, 5, 6, 7, 8, 63, 87 };
#ifdef VERSION_PAL
// The All tables are for a finished game: they have the voice option
static short defOptionMenuAll[11] = { 7, 9, 8, 13, 14, 15, 16, 18, 19, 20, 17 };
static short defOptionMenu[10] = { 7, 9, 7, 13, 14, 15, 16, 18, 20, 17 };
#else
static short defOptionMenu[11] = { 7, 9, 8, 13, 14, 15, 16, 18, 19, 20, 17 };
#endif
static short defPartyMenu[6] = { 7, 9, 3, 68, 69, 70 };
#endif
static short defSkillMenu[11] = { 4, 16, 8, -1, -1, -1, -1, -1, -1, -1, -1 };
static short defItemMenu[11] = { 4, 16, 8, -1, -1, -1, -1, -1, -1, -1, -1 };
static short defSellMenu[11] = { 4, 18, 8, -1, -1, -1, -1, -1, -1, -1, -1 };
static short defContMenu[7] = { 4, 6, 4, -1, -1, -1, -1 };
#ifdef VERSION_JP
static short defSpcMenu[6] = { 6, 9, 3, 45, 46, 48 };
static short defPcMenu[5] = { 6, 9, 2, 45, 46 };
static short defVenderMenu[6] = { 6, 9, 3, 45, 50, 49 };
static short defRecorderMenu[5] = { 6, 9, 2, 45, 51 };
static short defFairyshopMenu[6] = { 6, 9, 3, 45, 52, 53 };
static short defBreederMenu[7] = { 6, 9, 4, 45, -1, -1, -1 };
static short defGateMenu[8] = { 6, 9, 5, 55, 56, 57, 58, 59 };

static short defNorainuMenu[4] = { 6, 9, 1, 45 };
static short defOtonainuMenu[5] = { 6, 9, 2, 45, 46 };
static short defInuMenu[5] = { 6, 9, 2, 45, 54 };
#else
static short defSpcMenu[6] = { 6, 9, 3, 47, 48, 50 };
static short defPcMenu[5] = { 6, 9, 2, 47, 48 };
static short defVenderMenu[6] = { 6, 9, 3, 47, 52, 51 };
static short defRecorderMenu[5] = { 6, 9, 2, 47, 53 };
static short defFairyshopMenu[6] = { 6, 9, 3, 47, 54, 55 };
static short defBreederMenu[7] = { 6, 9, 4, 47, -1, -1, -1 };
static short defGateMenu[8] = { 6, 9, 5, 57, 58, 59, 60, 61 };

static short defNorainuMenu[4] = { 6, 9, 1, 47 };
static short defOtonainuMenu[5] = { 6, 9, 2, 47, 48 };
static short defInuMenu[5] = { 6, 9, 2, 47, 56 };
#ifdef VERSION_US
// Unused
static short defEquipMenu[8];
#endif
#endif
static short defTargetMenu[3] = { 4, 9, 0 };
static short defDialogMenu[5] = { 11, 6, 2, -1, -1 };
static short defNothingMenu[3] = { 4, 0, 0 };
#ifdef VERSION_JP
static short defPersonalMenuT[11] = { 7, 9, 8, 4, 5, 6, 7, 8, 61, 74, 11 };
static short defPartyMenuT[6] = { 7, 9, 3, 75, 67, 68 };
static short defGateMenuT[8] = { 6, 9, 5, 55, 77, 57, 58, 59 };
static short defPersonalMenuTS[10] = { 7, 9, 7, 79, 5, 6, 7, 8, 61, 10 };
#else
static short defPersonalMenuT[11] = { 7, 9, 8, 4, 5, 6, 7, 8, 63, 76, 11 };
static short defPartyMenuT[6] = { 7, 9, 3, 77, 69, 70 };
static short defGateMenuT[8] = { 6, 9, 5, 57, 79, 59, 60, 61 };
static short defPersonalMenuTS[11] = { 7, 9, 8, 81, 5, 6, 7, 8, 63, 87, 10 };
#endif
static short defSkillMenuT[11] = { 4, 16, 8, -1, -1, -1, -1, -1, -1, -1, -1 };
#ifdef VERSION_PAL
static short defItemCompleteMenu[5] = { 6, 9, 2, 47, 91 };
#include "source/menu_text.inc"
#else
#ifdef VERSION_KR
static short defItemCompleteMenu[5] = { 6, 9, 2, 47, 91 };
#endif
// Per menu: list name, window title, layout data
#ifdef VERSION_JP
static ccMenuElement menuElementData[86] =
#elif defined(VERSION_KR)
static ccMenuElement menuElementData[93] =
#else
static ccMenuElement menuElementData[89] =
#endif
{
    { 0, "PERSONAL", defPersonalTownMenu },
    { 0, "PERSONAL", defPersonalFieldMenu },
    { 0, "PERSONAL", defPersonalDungeonMenu },
#ifdef VERSION_JP
    { "チャット", "CHAT", defTargetMenu },
    { "スキル", 0, defSkillMenu },
    { "アイテム", 0, defItemMenu },
    { "重要アイテム", 0, defItemMenu },
    { "アイテムすてる", 0, defItemMenu },
    { "ステータス", 0, defNothingMenu },
    { "パーティー", "PARTY", defPartyMenu },
    { "ゲートアウト", 0, defDialogMenu },
    { "トップページへ", 0, defDialogMenu },
    { 0, "OPTION", defOptionMenu },
    { "コントローラ", "CONTROLLER", defContMenu },
    { "バイブレーション", 0, defNothingMenu },
    { "画面位置調整", 0, defNothingMenu },
    { "サウンド", "SOUND", defNothingMenu },
    { "タイトルに戻る", 0, defDialogMenu },
    { "データドレインデモ", 0, defNothingMenu },
#elif defined(VERSION_KR)
    { "채트", "CHAT", defTargetMenu },
    { "스킬", 0, defSkillMenu },
    { "아이템", 0, defItemMenu },
    { "중요 아이템", 0, defItemMenu },
    { "아이템을 버린다", 0, defItemMenu },
    { "스테이터스", 0, defNothingMenu },
    { "파티", "PARTY", defPartyMenu },
    { "게이트 아웃", 0, defDialogMenu },
    { "로그아웃", 0, defDialogMenu },
    { 0, "OPTION", defOptionMenu },
    { "컨트롤러", "CONTROLLER", defContMenu },
    { "진동", 0, defNothingMenu },
    { "화면위치조절", 0, defNothingMenu },
    { "사운드", "SOUND", defNothingMenu },
    { "타이틀로 돌아간다", 0, defDialogMenu },
    { "데이터 드레인 데모", 0, defNothingMenu },
    { "음성", 0, defNothingMenu },
    { "영상자막", 0, defNothingMenu },
#else
    { "Chat", "CHAT", defTargetMenu },
    { "Skills", 0, defSkillMenu },
    { "Items", 0, defItemMenu },
    { "Key Items", 0, defItemMenu },
    { "Discard Item", 0, defItemMenu },
    { "Status", 0, defNothingMenu },
    { "Party", "PARTY", defPartyMenu },
    { "Gate Out", 0, defDialogMenu },
    { "Log Out", 0, defDialogMenu },
    { 0, "OPTION", defOptionMenu },
    { "Controller", "CONTROLLER", defContMenu },
    { "Vibrate", 0, defNothingMenu },
    { "Adjust Screen", 0, defNothingMenu },
    { "Sound", "SOUND", defNothingMenu },
    { "Title Screen", 0, defDialogMenu },
    { "Data Drain", 0, defNothingMenu },
    { "Voiceover", 0, defNothingMenu },
    { "Movie Text", 0, defNothingMenu },
#endif
    { 0, 0, defSpcMenu },
    { 0, 0, defPcMenu },
    { 0, 0, defNothingMenu },
    { 0, 0, defVenderMenu },
    { 0, 0, defRecorderMenu },
    { 0, 0, defFairyshopMenu },
    { 0, 0, defBreederMenu },
    { 0, 0, defGateMenu },
    { 0, 0, defDialogMenu },
    { 0, 0, defItemMenu },
    { 0, 0, defItemMenu },
    { 0, 0, defNothingMenu },
    { 0, 0, defNothingMenu },
    { 0, 0, defNothingMenu },
    { 0, 0, defNothingMenu },
    { 0, 0, defNothingMenu },
    { 0, 0, defNothingMenu },
    { 0, 0, defNothingMenu },
    { 0, 0, defNothingMenu },
    { 0, 0, defDialogMenu },
    { 0, 0, defNothingMenu },
    { 0, 0, defDialogMenu },
    { 0, 0, defNothingMenu },
    { 0, 0, defNorainuMenu },
    { 0, 0, defOtonainuMenu },
    { 0, 0, defInuMenu },
#ifdef VERSION_JP
    { "話す", 0, defNothingMenu },
    { "トレード", 0, defNothingMenu },
    { 0, 0, defNothingMenu },
    { "プレゼント", 0, defItemMenu },
    { "売る", 0, defSellMenu },
    { "買う", 0, defNothingMenu },
    { "記録する", 0, defNothingMenu },
    { "アイテムあずける", 0, defItemMenu },
    { "アイテムひきだす", 0, defItemMenu },
    { "食べ物をあたえる", "FOODS", defNothingMenu },
    { "ランダム", 0, defNothingMenu },
    { "新しく入力", 0, defNothingMenu },
    { "ワードリスト", 0, defNothingMenu },
    { "転送履歴", 0, defNothingMenu },
    { "他のサーバーへ転送", "SERVER", defTargetMenu },
    { 0, 0, defNothingMenu },
    { "装備", 0, defNothingMenu },
#elif defined(VERSION_KR)
    { "대화한다", 0, defNothingMenu },
    { "트레이드", 0, defNothingMenu },
    { 0, 0, defNothingMenu },
    { "선물한다", 0, defItemMenu },
    { "팔다", 0, defSellMenu },
    { "사다", 0, defNothingMenu },
    { "기록한다", 0, defNothingMenu },
    { "아이템을 보관한다", 0, defItemMenu },
    { "아이템을 찾는다", 0, defItemMenu },
    { "먹이를 준다", "FOODS", defNothingMenu },
    { "랜덤", 0, defNothingMenu },
    { "새로 입력", 0, defNothingMenu },
    { "워드 리스트", 0, defNothingMenu },
    { "전송이력", 0, defNothingMenu },
    { "다른 서버로 이동", "SERVER", defTargetMenu },
    { 0, 0, defNothingMenu },
    { "장비", 0, defNothingMenu },
#else
    { "Talk", 0, defNothingMenu },
    { "Trade", 0, defNothingMenu },
    { 0, 0, defNothingMenu },
    { "Gift", 0, defItemMenu },
    { "Sell", 0, defSellMenu },
    { "Buy", 0, defNothingMenu },
    { "Save", 0, defNothingMenu },
    { "Store Items", 0, defItemMenu },
    { "Withdraw Items", 0, defItemMenu },
    { "Give Food", "FOODS", defNothingMenu },
    { "Random", 0, defNothingMenu },
    { "New Keyword", 0, defNothingMenu },
    { "Word List", 0, defNothingMenu },
    { "Warp History", 0, defNothingMenu },
    { "Other Servers", "SERVER", defTargetMenu },
    { 0, 0, defNothingMenu },
    { "Equipment", 0, defNothingMenu },
#endif
    { 0, 0, defNothingMenu },
    { 0, 0, defTargetMenu },
    { 0, 0, defNothingMenu },
    { 0, 0, defNothingMenu },
#ifdef VERSION_JP
    { "入れる", "PARTY", defTargetMenu },
    { "はずす", "PARTY", defTargetMenu },
    { "解散する", "PARTY", defDialogMenu },
#elif defined(VERSION_KR)
    { "파티에 넣는다", "PARTY", defTargetMenu },
    { "파티에서 제외한다", "PARTY", defTargetMenu },
    { "해산한다", "PARTY", defDialogMenu },
#else
    { "Add", "PARTY", defTargetMenu },
    { "Remove", "PARTY", defTargetMenu },
    { "Disband", "PARTY", defDialogMenu },
#endif
    { 0, "CHAT", defTargetMenu },
    { 0, "CHAT", defSkillMenu },
    { 0, "CHAT", defTargetMenu },
    { 0, 0, defNothingMenu },
    { 0, "PERSONAL", defPersonalMenuT },
#ifdef VERSION_JP
    { "パーティー", "PARTY", defPartyMenuT },
    { "入れる", "PARTY", defTargetMenu },
    { 0, 0, defGateMenuT },
    { "新しく入力", 0, defNothingMenu },
    { 0, "PERSONAL", defPersonalMenuTS },
    { "スキル", 0, defSkillMenuT },
    { 0, 0, defTargetMenu },
    { "チャット", "CHAT", defTargetMenu },
#elif defined(VERSION_KR)
    { "파티", "PARTY", defPartyMenuT },
    { "파티에 넣는다", "PARTY", defTargetMenu },
    { 0, 0, defGateMenuT },
    { "새로 입력", 0, defNothingMenu },
    { 0, "PERSONAL", defPersonalMenuTS },
    { "스킬", 0, defSkillMenuT },
    { 0, 0, defTargetMenu },
    { "채트", "CHAT", defTargetMenu },
#else
    { "Party", "PARTY", defPartyMenuT },
    { "Add", "PARTY", defTargetMenu },
    { 0, 0, defGateMenuT },
    { "New Keyword", 0, defNothingMenu },
    { 0, "PERSONAL", defPersonalMenuTS },
    { "Skills", 0, defSkillMenuT },
    { 0, 0, defTargetMenu },
    { "Chat", "CHAT", defTargetMenu },
#endif
    { 0, 0, defNothingMenu },
    { 0, 0, defNothingMenu },
    { 0, 0, defNothingMenu },
#ifdef VERSION_KR
    { "에리어 정보", 0, defNothingMenu },
    { 0, 0, defNothingMenu },
    { 0, 0, defNothingMenu },
    { 0, 0, defItemCompleteMenu },
    { "아이템 리스트", 0, defNothingMenu },
#elif defined(VERSION_US)
    { "Area Information", 0, defNothingMenu },
#endif
    { 0, 0, defNothingMenu },
};
#endif
// Side-effect ids per erosion band (erosion / 25); picked at random
static int dataDrainErosionTbl[5][16] = {
    { 0, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 23 },           { 0, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 15, 16, 21, 22, 24 },
    { 0, 7, 8, 9, 10, 11, 12, 14, 15, 16, 15, 20, 19, 21, 22, 25 },    { 0, 8, 12, 15, 19, 14, 15, 16, 17, 18, 19, 20, 21, 22, 26, 28 },
    { 0, 14, 15, 16, 17, 18, 19, 20, 21, 22, 27, 27, 28, 28, 29, 30 },
};
// Gauge colours per erosion band (erosion / 17): two pulsing RGB pairs
static int virusCol[6][4][3] = {
    { { 0, 192, 255 }, { 0, 128, 255 }, { 0, 160, 255 }, { 0, 160, 255 } }, { { 0, 255, 32 }, { 0, 255, 128 }, { 0, 255, 64 }, { 0, 255, 96 } },
    { { 96, 255, 0 }, { 0, 255, 64 }, { 32, 255, 32 }, { 32, 255, 32 } },   { { 255, 64, 0 }, { 96, 255, 0 }, { 160, 128, 0 }, { 128, 160, 0 } },
    { { 255, 32, 0 }, { 255, 192, 0 }, { 255, 128, 0 }, { 255, 160, 0 } },  { { 255, 0, 0 }, { 255, 64, 0 }, { 255, 0, 0 }, { 255, 32, 0 } },
};

#ifdef VERSION_PAL
static ccFileList flGtHackMenu = { 5, "XDHHACK" LANGUAGE_SUFFIX ".CCS" };
#else
static ccFileList flGtHackMenu = { 5, "XDHHACK.CCS" };
#endif
static ccFileList flContMenu = { 5, "XCONTROL.CCS" };

#ifdef VERSION_PAL
// Layout of the parameter display: the PAL names are wider than the US ones
#if LANGUAGE == LANGUAGE_ITALIAN
static slong battleTextLen = 96;
static slong battleTextOfs = -92;
static slong battleStartTexX = 96;
static slong battleStartLen = 80;
static slong battleStateOfs = 15;
static slong battleEndTexX = 96;
static slong battleEndLen = 80;
#elif LANGUAGE == LANGUAGE_SPANISH
static slong battleTextLen = 96;
static slong battleTextOfs = -92;
static slong battleStartTexX = 96;
static slong battleStartOfs = 4;
static slong battleStartLen = 96;
static slong battleEndTextLen = 87;
static slong battleEndLen = 80;
static slong battleEndTexX = 96;
static slong battleEndOfs = -7;
#endif
static slong paramNumOfs = 13;
static slong paramCursolLenOfs = 1;
static slong paramClmOfs = 14;
static slong paramMagicNumOfs = 14;
static slong paramTolOfs = -14;
static slong paramAtrCursolLenOfs = -1;
static slong paramAtrCursolOfs = 32;
static slong paramTolCursolOfs = 20;
static slong paramAtrNumOfs = -7;
static slong paramNameOfs = -1;
static slong skillDispOfs = -2;
#endif

ccMenuCtrl* ccMenu;

#ifdef VERSION_JP
static ccMenuList menuList[86];
#elif defined(VERSION_KR)
static ccMenuList menuList[93];
#elif defined(VERSION_PAL)
// Shifts the player's name plate in the trade menu; always 0
static slong tradeNameOfs;

static ccMenuList menuList[93];
#else
static ccMenuList menuList[89];
#endif

inline void ccMenuCtrl::BackMenu()
{
    menuNext = menuList[menu].prev;
    menuStatus = 3;
    proccess = 0;
    waitCount = 0;
    menuWindow->InitCursol(1);
    menuWindowPr->InitCursol(1);
}

static inline void AddDrainCount(ccSaveData* s)
{
    s->drainCount++;
    if (s->drainCount > 10000) {
        s->drainCount = 10000;
    }
}

static inline void AddSymbolCount(ccSaveData* s)
{
    s->symbolCount++;
    if (s->symbolCount > 10000) {
        s->symbolCount = 10000;
    }
}

static inline void AddItemBoxCount(ccSaveData* s)
{
    s->itemBoxCount++;
    if (s->itemBoxCount > 10000) {
        s->itemBoxCount = 10000;
    }
}

static inline void AddItemIdolCount(ccSaveData* s)
{
    s->itemIdolCount++;
    if (s->itemIdolCount > 10000) {
        s->itemIdolCount = 10000;
    }
}

// Food ids start at 26
static inline void AddFoodCount(ccSaveData* s, int id)
{
    int n;

    n = id - 26;
    s->pucciFoodCount[n]++;
    if (s->pucciFoodCount[n] > 10000) {
        s->pucciFoodCount[n] = 10000;
    }
}

#ifdef VERSION_US
// Total value of gifts given to member id
static inline void AddSpcPresent(ccSaveData* s, int id, int g)
{
    s->spcPresent[id - 1] += g;
    if (s->spcPresent[id - 1] > 9999999) {
        s->spcPresent[id - 1] = 9999999;
    }
}
#endif

static inline int CheckWord(ccSaveData* s, int id)
{
    return s->wordList[id / 32] & (1 << (id % 32));
}

// Whether area code's protect is broken
static inline int CheckProtect(ccSaveData* s, int code)
{
    return s->protectArea[code / 32] & (1 << (code % 32));
}

static inline void AddFountainCount(ccSaveData* s, int n)
{
    s->fountainCount[n]++;
    if (s->fountainCount[n] > 10000) {
        s->fountainCount[n] = 10000;
    }
}

static inline void AddAreaCount(ccSaveData* s)
{
    s->areaCount++;
    if (s->areaCount > 10000) {
        s->areaCount = 10000;
    }
}

static inline void AddItemObjCount(ccSaveData* s)
{
    s->itemObjCount++;
    if (s->itemObjCount > 10000) {
        s->itemObjCount = 10000;
    }
}

static inline int CanInvite(int id)
{
    int ret = 0;

    if (saveData->partyMemberFlag & (1 << id)) {
        if (ccPartyManager.CheckMemberID(id) == -1) {
            ret = 1;
        }
    }

    return ret;
}

static inline void SetItemHelp(ccMsgData* m, int ca, int id)
{
    char* str;

    if (ca >= 0 && id >= 0) {
        str = ccGetItemComment(ca, id);
        m->str[0] = ccGetItemName(ca, id);
        m->str[1] = ccKanjiStrSeparate(str, 0);
        m->str[2] = ccKanjiStrSeparate(str, 1);
        m->str[3] = ccKanjiStrSeparate(str, 2);
    }
    else {
        m->str[0] = 0;
        m->str[1] = 0;
        m->str[2] = 0;
        m->str[3] = 0;
    }
}

static inline int CheckTradeCount(int charType, int id)
{
    return saveData->CheckTradeCount(charType, id);
}

static inline void AddTradeCount(int charType, int id)
{
    saveData->AddTradeCount(charType, id);
}

static inline void SetScale(ccSprite* s, float x, float y)
{
    s->sx = x;
    s->sy = y;
}

// Stock switches of a trader's three lists
static inline int TpcTradeSW(ccSaveData* s, int n, int list)
{
    return s->tpcTradeListSW[n][list];
}

static inline void SetTpcTradeSW(ccSaveData* s, int n, int list, int sw)
{
    s->tpcTradeListSW[n][list] = sw;
}

#if defined(VERSION_US) || defined(VERSION_JP)
// A server's known areas and visit record
static inline short* GateRow(short (*l)[64], int server)
{
    return l[server];
}
#endif

static inline int GateRecord(ccSaveData* s, int server, int n)
{
    return s->gateRecord[server][n];
}

#if defined(VERSION_KR) || defined(VERSION_PAL)
// The three Flag Race times of a course, counted from 1
static inline pgRaceResult* RaceRecord(ccSaveData* s, int course)
{
    return s->pgRaceResultTown[course - 1];
}

// How often a course's prize for a placing has been given; both count from 1
static inline int RacePrizeCount(ccSaveData* s, int course, int rank)
{
    return s->pgRacePrize[course - 1][rank - 1];
}

static inline void AddRacePrizeCount(ccSaveData* s, int course, int rank)
{
    s->pgRacePrize[course - 1][rank - 1]++;
}

// FAKEMATCH: the same count from the global save data, for the prize choice in PgRaceMenu
static inline int RacePrizeCount(int course, int rank)
{
    return saveData->pgRacePrize[course - 1][rank - 1];
}
#endif

static inline int GetGold(ccChar* c)
{
    return c->base->gold;
}

// Capped to the seven digits the gold display shows
static inline void SetGold(ccChar* c, int gold)
{
    if (gold > 9999999) {
        gold = 9999999;
    }

    c->base->gold = gold;
}

static inline void UseItemSelf(int item)
{
#ifdef VERSION_JP
    ccUseItemRequest(plw.pw, plw.pw, item);
#else
    ccUseItemRequest(plw.pw, plw.pw, item, 0);
#endif
}

static inline void SetTactics(ccSaveData* s, int t)
{
    s->tactics = t;
}

static inline char* NameOf(ccChar* c)
{
    return c->base->name;
}

// Reachable by mail
static inline int CanCall(ccSaveData* s, int id)
{
    return s->partyMemberCall & (1 << id);
}

static inline char* TitleOf(ccMenuList* ml)
{
    return ml->element->strT;
}

static inline char* CharName(ccChar* c)
{
    return c->base->name;
}

// Unread mark of gate word n in town t
static inline int GateMark(ccSaveData* s, int t, int n)
{
    return s->gateListMark[t][n / 32] & (1 << (n % 32));
}

// Six field attributes per server
static inline int AreaListIndex(int server)
{
    int attr;

    attr = worldman->GetFieldAttrb();
    return attr + server * 6;
}

static inline char* NextListName(short*& d)
{
    ccMenuList* l = &menuList[*d];

    d++;
    return l->element->str;
}

static inline ccMenuList* CurList(ccMenuCtrl* m)
{
    return &menuList[m->menu];
}

// Joins the list's entry names into the menu text
static inline void ExtractListNames(ccMenuCtrl* m)
{
    class S {
    public:
        char str[177];
    };
#if defined(VERSION_KR) || defined(VERSION_PAL)
    S* s;
    short* data;
#else
    short* data;
    S* s;
#endif
    short n;
    int i;

    s = (S*)ccSys->spadAdrs;
    ccSys->spadAdrs += (sizeof(S) + 15) & ~15;
    data = CurList(m)->data;
    n = CurList(m)->y;
    s->str[0] = 0;
    for (i = 0; i < n; i++) {
        ccKanjiStrcat(s->str, NextListName(data), MENU_TEXT_COLUMNS);
    }

    m->menuKanji->Extract(s->str);
    ccSys->spadAdrs = (upointer)s;
}

static void ccThMenuDelete(void* m);
static void ccThMenuDeleteInstant(void* m);

static void ccThMenuDelete(void* m)
{
    delete (ccMenuCtrl*)m;

#ifndef VERSION_JP
    ccMenu = 0;
#endif
}

static void ccThMenuDeleteInstant(void* m)
{
    ccMenuCtrl* mc;
    mc = (ccMenuCtrl*)m;
    if (mc->still) {
        mc->StillOff();
    }
}

static inline void SetChatTex(ccChatMsg* c, ccSprite* s)
{
    c->window->CopyTex(s);
}

ccMenuCtrl::ccMenuCtrl()
{
#ifdef VERSION_JP
    menuNext = menu = -1;
#elif defined(VERSION_US)
    for (int i = 0; i < 3; i++) {
        panelBure[i] = 0;
        panelFlash[i] = 0;
    }

    menu = -1;
    menuNext = -1;
#else
    for (int i = 0; i < 3; i++) {
        panelBure[i] = 0;
        panelFlash[i] = 0;
    }

    menuNext = menu = -1;
#endif
    menuStatus = 0;
    panelStatus = 1;
    bgStatus = 0;
    mapStatus = 1;
    drainStatus = 0;
    openReqNum = -1;
    still = 0;

    proccess = 0;
    waitCount = 0;
    exceptionDisp = 0;

    fade = 0;
    bgCol = 8;
    faceNum = 0;
    tscb = 0;

    alpha = 0;
    kanjiAlpha = 0;
    targetAlpha = 0;
#ifdef VERSION_JP
    panelAlpha = 0;
#else
    panelAlpha = -48;
#endif
    bgAlpha = 0;
    mapAlpha = 0;
    cursolAlpha = 0;
    drainAlpha = 0;
    cursolInit = 0;
    cursolOff = 0;
    cursolTarget = 0;

    reverseHead = 0;
    plAttack = 0;

    forbid = 0;
    forbidChatExcept = 0;
    targetForbid = 0;
    interNoiz = 0;
    teachCnt = 0;
    battleCnt = 0;

    firstTime = 0;
    talkNum = 0;

    mailCnt = 240;

    for (int i = 0; i < 16; i++) {
        subTarget[i] = 0;
    }

    for (int i = 0; i < 12; i++) {
        protect[i] = 0;
        protectCnt[i] = 0;
        protectChar[i] = 0;
    }

#ifdef VERSION_US
    if (!game->area) {
        game->areaLevel = 0;
    }

    dummyTarget = 0;

    talkTradeFlag = 0;

    talkLoopCnt = 0;
#elif defined(VERSION_KR) || defined(VERSION_PAL)
    if (game->GetArea() == 0) {
        game->areaLevel = 0;
    }

    dummyTarget = 0;
    talkTradeFlag = 0;
    talkLoopCnt = 0;
    pgRaceAdult = 0;
    if (!game->area) {
        for (int i = 0; i < 3; i++) {
            if (ccPgAdultCheck(game->server, i) >= 0) {
                pgRaceAdult++;
            }
        }
    }
#endif

    menuLayer = new ccLayer(0xF2, 0);
    ccLayer::active = menuLayer;
    menuLayer->SetFrame(0.0f, 0.0f, 512.0f, 384.0f, 256.0f, 192.0f, 1.0f, 0.85714287f);

    ccInitMenuWindow(menuLayer);

    menuWindow = new ccMenuWindow;
    menuWindow->SetPrim(0xC0, 0);
    menuWindow->SetDrawLayer(menuLayer);

    menuWindowPr = new ccMenuWindow;
    menuWindowPr->SetPrim(0x40, 0);
    menuWindowPr->SetDrawLayer(menuLayer);

    menuWindowA = new ccSprite;
    menuWindowA->SetPrim(0x30, 0);
    menuWindowA->CopyTex(menuWin);
    menuWindowA->SetDrawLayer(menuLayer);
    SetAlphaBlendType(menuWindowA, 1);

    eneLife = new ccSprite;
    eneLife->SetPrim(0x20, 0);
    eneLife->CopyTex(menuWin);
    eneLife->SetDrawLayer(menuLayer);

    targetCursol = new ccSprite;
    targetCursol->SetPrim(0x20, 1);
    targetCursol->CopyTex(menuWin);
    targetCursol->SetDrawLayer(menuLayer);

    menuKanji = new ccKanji(3, 0x18);
    menuKanji->SetDrawLayer(menuLayer);

    menuKanjiPr = new ccKanji(3, 0x18);
    menuKanjiPr->SetDrawLayer(menuLayer);

    nameKanji = new ccKanji(3, 12);
    nameKanji->SetDrawLayer(menuLayer);
    nameKanjiPr = new ccKanji(3, 12);
    nameKanjiPr->SetDrawLayer(menuLayer);

    for (int i = 0; i < 8; i++) {
        settingKanji[i] = new ccKanji(3, 0x20);
        settingKanji[i]->SetDrawLayer(menuLayer);
#ifndef VERSION_JP
        settingKanjiSend[i] = 1;
#endif
    }

    menuFont = new ccFont;
    menuFont->SetPrim(0x100, 0);
    menuFont->CopyTex(fontTex);
    menuFont->SetDrawLayer(menuLayer);

    flyFont = new ccFont;
    flyFont->SetPrim(0xA0, 0);
    flyFont->CopyTex(fontTex);
    flyFont->SetDrawLayer(menuLayer);

    menuFade = new ccScFade;
    menuFade->SetDrawLayer(menuLayer);
    char** str;

    for (int i = 0; i < 3; i++) {
        menuFace[i] = new ccSprite;
        menuFace[i]->SetPrim(2, 0);
        menuFace[i]->SetDrawLayer(menuLayer);
        str = ccCheckMenuFaceNameParty(i);
        if (str) {
            menuFace[i]->SetTex(str[0], str[1], 1);
        }
        menuFace[i]->SetTexPos(0, 0, 1);
    }
    menuFace[3] = new ccSprite;
    menuFace[3]->SetPrim(2, 0);
    menuFace[3]->SetDrawLayer(menuLayer);
    menuFace[3]->SetTexPos(0, 0, 1);

    menuIcon = new ccSprite;
#ifdef VERSION_PAL
    menuIcon->SetTex("xwindow" LANGUAGE_SUFFIX, "TEX_xicon00", 1);
#else
    menuIcon->SetTex("xwindow", "TEX_xicon00", 1);
#endif
    menuIcon->SetDrawLayer(menuLayer);

    conIcon = new ccSprite;
    conIcon->SetPrim(0x54, 0);
    conIcon->CopyTex(menuIcon);
    conIcon->SetDrawLayer(menuLayer);

    itemIcon = new ccSprite;
    itemIcon->SetPrim(0x28, 0);
    itemIcon->CopyTex(menuIcon);
    itemIcon->SetDrawLayer(menuLayer);

    menuBg = new ccSprite;
    menuBg->SetPrim(8, 0);
    menuBg->SetTex("xwin_bg", "TEX_xwin_bg0", 1);
    menuBg->SetDrawLayer(menuLayer);

    menuBg->SetTexPos(0, 0, 1);
    menuBg->SetTexelSize(64, 64);
    menuBg->SetDrawSize(128.0f, 224.0f);

    menuProtect = new ccSprite;
    menuProtect->SetPrim(0x10, 0);
#ifdef VERSION_PAL
    menuProtect->SetTex("xwin_vir" LANGUAGE_SUFFIX, "TEX_xwin_vir", 1);
#else
    menuProtect->SetTex("xwin_vir", "TEX_xwin_vir", 1);
#endif
    menuProtect->SetDrawLayer(menuLayer);

    menuDrain = new ccSprite;
    menuDrain->SetPrim(8, 2);
#ifdef VERSION_PAL
    menuDrain->SetTex("xwin_vir" LANGUAGE_SUFFIX, "TEX_xwin_vir", 1);
#else
    menuDrain->SetTex("xwin_vir", "TEX_xwin_vir", 1);
#endif

    menuDrain->SetDrawLayer(menuLayer);

    menuMask = new ccSprite;
    menuMask->SetPrim(0x40, 0);
    menuMask->SetDrawLayer(menuLayer);

    menuNoiz = new ccNoiz;

    ccChat = new ccChatMsg;
    ccChat->layer = menuLayer;
    SetChatTex(ccChat, menuIcon);

    ccMsg = new ccMessage;
    ccMsg->layer = menuLayer;

    InitMenuList();
#if defined(VERSION_KR) || defined(VERSION_PAL)
    boxOpen = 0;
#endif
}

ccMenuCtrl::~ccMenuCtrl()
{
#ifndef VERSION_JP
    ccDamUprStr::ResetAll();
#endif

    delete ccMsg;
    delete ccChat;

    delete menuNoiz;
    delete menuMask;
    delete menuDrain;
    delete menuProtect;
    delete menuBg;
    delete itemIcon;
    delete conIcon;
    delete menuIcon;
    for (int i = 0; i < 3; i++) {
        delete menuFace[i];
    }
    delete menuFace[3];
    delete menuFade;
    delete flyFont;
    delete menuFont;
    for (int i = 0; i < 8; i++) {
        delete settingKanji[i];
    }
    delete nameKanjiPr;
    delete nameKanji;
    delete menuKanjiPr;
    delete menuKanji;
    delete targetCursol;
    delete eneLife;
    delete menuWindowA;
    delete menuWindowPr;
    delete menuWindow;
    delete menuWin;
    delete menuLayer;
}

void ccMenuCtrl::InitMenuList()
{
    int i;

#ifdef VERSION_JP
    for (i = 0; i < 86; i++) {
        INIT_MENU_LIST_ENTRY(menuList[i], menuElementData[i]);
    }
#elif defined(VERSION_KR)
    for (i = 0; i < 93; i++) {
        INIT_MENU_LIST_ENTRY(menuList[i], menuElementData[i]);
    }
#elif defined(VERSION_PAL)
    for (i = 0; i < 93; i++) {
        if (volumeClearFlag == 0) {
            INIT_MENU_LIST_ENTRY(menuList[i], menuElementData[i]);
        }
        else {
            INIT_MENU_LIST_ENTRY(menuList[i], menuElementDataAll[i]);
        }
    }
#else
    for (i = 0; i < 89; i++) {
        INIT_MENU_LIST_ENTRY(menuList[i], menuElementData[i]);
    }
#endif
}

#ifndef VERSION_JP
// Added to a hit party panel as its flash fades
static const unsigned int panelFlashTbl[5] = { 0x2A2A2A, 0x3F3F3F, 0x545454, 0x696969, 0x7F7F7F };
static inline ccBattleAbility* EnemyAbility(ccChar* c)
{
    return &((ccEnemyParam*)c->personality)->real.battleAbility;
}

static inline ccBattleAbility* BossAbility(ccChar* c)
{
    return &((ccBossParam*)c->personality)->real.battleAbility;
}

// Menu and HUD (minimap, gauges, party panels), every frame
// Random noise level, 4 to 13
#endif
static inline int NoizRand()
{
    return rand() % 10 + 4;
}

#if defined(VERSION_KR) || defined(VERSION_PAL)
static inline void SetFontAlpha(ccSprite* s, int a)
{
    ulong c = s->color[0][1] & 0xFF;
    s->color[0][1] = c | ((ulong)a << 32);
}
static inline ccCharBaseParam* BaseOfChar(ccChar* c)
{
    return c->base;
}
static inline int EvStatusOf(ccEvent* e)
{
    return e->status;
}
#pragma inline_depth(1)
#endif

#if defined(VERSION_US) || defined(VERSION_JP)
#define CURSOR_TARGET_MASK 0x0FBFDFFF
#define TARGET_HELP_MASK 0x0F001F1F
#else
#define CURSOR_TARGET_MASK 0x1FBFDFFF
#define TARGET_HELP_MASK 0x1F001F1F
#endif

#ifdef VERSION_JP
#define CURSOR_MIN 0
#define CURSOR_RIGHT 512
#define CURSOR_BOTTOM 448
#else
#define CURSOR_MIN 16
#define CURSOR_RIGHT 496
#define CURSOR_BOTTOM 440
#endif

void ccMenuCtrl::Disp()
{
    ccMenuList* ml;
    int i;
    int n0;
    int n1;
    int n2;
#ifndef VERSION_JP
    int exDefX;
#endif
    ccChar* cmnd;
    ccChar* cmndt;
    char nameStr[177];
    int bc;
    int sel;

    ml = &menuList[menu];
#ifndef VERSION_JP
    exDefX = 0;
#endif
    font = menuFont;
    bc = 0;
#ifdef VERSION_JP
    if (InBattle(game) == 1 && game->inBattleCnt == 0) {
        if (menuStatus == 0 && (CheckMenuType() == -1 || CheckMenuType() == 85)) {
            battleCnt++;
            if (battleCnt > 48) {
                battleCnt = 0;
            }

            bc = battleCnt;
            if (bc > 24) {
                bc -= 24;
            }

            if (bc >= 12) {
                bc = (24 - bc) * 96 / 12;
            }
            else {
                bc = bc * 96 / 12;
            }
        }
    }
#elif defined(VERSION_US)
    if (InBattle(game) == 1 && game->inBattleCnt == 0) {
        if (menuStatus == 0 && (CheckMenuType() == -1 || CheckMenuType() == 88)) {
            battleCnt++;
            if (battleCnt > 48) {
                battleCnt = 0;
            }

            bc = battleCnt;
            if (bc > 24) {
                bc -= 24;
            }

            if (bc >= 12) {
                bc = (24 - bc) * 96 / 12;
            }
            else {
                bc = bc * 96 / 12;
            }
        }
    }
#else
    if (InBattle(game) == 1 && game->inBattleCnt == 0 && menuStatus == 0 && (CheckMenuType() == -1 || CheckMenuType() == 92)) {
        battleCnt++;
        if (battleCnt > 48) {
            battleCnt = 0;
        }

        bc = battleCnt;
        if (bc > 24) {
            bc -= 24;
        }

        if (bc >= 12) {
            bc = (24 - bc) * 96 / 12;
        }
        else {
            bc = bc * 96 / 12;
        }
    }
#endif

    cmndt = 0;
    if (ccCheckTarget(cmndTarget) == 0) {
        if (ccCheckTarget(cmndTargetPrev) == 1) {
            cmndt = cmndTargetPrev;
        }

#ifndef VERSION_JP
        else if (dummyTarget) {
            cmndt = dummyTarget;
        }
#endif
    }
    else {
        cmndt = cmndTarget;
    }

    switch (menuStatus) {
    case 0:
        alpha = 0;
        kanjiAlpha = 0;
        break;
    case 1:
        alpha += 24;
        if (alpha >= 128) {
            alpha = 128;
            menuStatus = 2;
        }

        kanjiAlpha += 24;
        if (kanjiAlpha >= 128) {
            kanjiAlpha = 128;
        }
        break;
    case 2:
        alpha = 128;
        kanjiAlpha += 24;
        if (kanjiAlpha >= 128) {
            kanjiAlpha = 128;
        }
        break;
    case 3:
        alpha -= 28;
        if (alpha <= 0) {
            alpha = 0;
            exceptionDisp = 0;
            menuStatus = 0;
        }

        kanjiAlpha -= 28;
        if (kanjiAlpha <= 0) {
            kanjiAlpha = 0;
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
        case 5:
        case 10:
            break;
        case 7:
        case 8:
            n0 = 53;
            n1 = 112;
            n2 = ml->x;
#if defined(VERSION_KR) || defined(VERSION_PAL)
            menuWindow->SetDrawPos(39, 96);
#else
            menuWindow->SetPos(39.0f, 96.0f);
#endif
            if (ml->my > ml->y) {
                menuWindow->DispSquareSB(ml->x, ml->y, ml->dy, ml->my, 0, TitleOf(ml));
            }
            else {
                menuWindow->DispSquare(ml->x, ml->y, TitleOf(ml));
            }
            break;
        case 6:
            if (cmndt) {
                if (cmndt->base->type & 7) {
#if defined(VERSION_KR) || defined(VERSION_PAL)
                    menuWindow->SetDrawPos(39, 129);
#else
                    menuWindow->SetPos(39.0f, 129.0f);
#endif
                    n0 = ml->y + 1;
                    n1 = 169;
                }
                else if (cmndt->base->type & 0xE0) {
#if defined(VERSION_KR) || defined(VERSION_PAL)
                    menuWindow->SetDrawPos(39, 129);
#else
                    menuWindow->SetPos(39.0f, 129.0f);
#endif
                    n0 = ml->y;
                    n1 = 149;
                }
                else {
#if defined(VERSION_KR) || defined(VERSION_PAL)
                    menuWindow->SetDrawPos(39, 114);
#else
                    menuWindow->SetPos(39.0f, 114.0f);
#endif
                    n0 = ml->y;
                    n1 = 130;
                }
            }

            if (ml->my > ml->y) {
                menuWindow->DispSquareSB(ml->x, n0, ml->dy, ml->my, 0, 0);
            }
            else {
                menuWindow->DispSquare(ml->x, n0, 0);
            }

            n0 = 53;
            n2 = ml->x;
            break;
        case 9:
            n0 = 39;
            n1 = 112;
            n2 = ml->x;
#ifdef VERSION_JP
            menuWindow->SetPos(39.0f, 96.0f);
#elif defined(VERSION_US)
#pragma stale_hascall(1)
            menuWindow->SetPos(39.0f, 96.0f);
#else
            menuWindow->SetDrawPos(39, 96);
#endif
            menuWindow->DispSquareTag(ml->x, ml->y, ml->page, ml->pageNum, 8);
            if (ml->y < ml->my) {
#if defined(VERSION_KR) || defined(VERSION_PAL)
                menuWindow->SetDrawPos(39, 96);
#else
                menuWindow->SetPos(39.0f, 96.0f);
#endif
                menuWindow->DispScrollBar(ml->x, ml->y, ml->dy, ml->my);
            }

#if defined(VERSION_KR) || defined(VERSION_PAL)
            menuWindow->SetDXY(55.0f, 64.0f);
            menuWindow->DispButton(4);
            menuWindow->SetDXY((ml->x + 2) * 14 + 23, 64);
#else
            menuWindow->SetPos(55.0f, 64.0f);
            menuWindow->DispButton(4);
            menuWindow->SetDrawPos((ml->x + 2) * 14 + 23, 64);
#endif
            menuWindow->DispButton(6);
            menuWindow->SetColor(7);
            menuWindow->SetAlpha(alpha);
            menuWindow->SetCenter(0.0f, 0.0f);
            menuKanji->SetClm(MENU_TEXT_COLUMNS, 0, 0, 1);
            menuKanji->SetColor(7);
            menuKanji->SetAlpha(kanjiAlpha);
            menuKanji->SetDrawPos((ml->page + 2) * 14 + 39, 84);
            menuKanji->MakePacket(0, 1);
            menuWindow->DispSelectCursol(39.0f, ml->select * 20 + 112, n2, ml->select + (ml->page << 8), alpha, 3);
            break;
        case 11:
#ifdef VERSION_JP
            n0 = 214;
            n1 = 264;
#else
            n0 = 256 - (ml->x + 2) * 7;
            n1 = 248;
            menuWindow->SetDrawPos(n0, 248);
            menuWindow->DispSquare(ml->x, ml->y, 0);
            n0 += 14;
            n1 += 16;
#endif
            n2 = ml->x;
#ifdef VERSION_JP
            menuWindow->SetDrawPos(200, 248);
            menuWindow->DispSquare(ml->x, ml->y, 0);
#endif
            break;
        }

        if (ml->disp != 4 && ml->disp != 9) {
            menuKanji->SetClm(MENU_TEXT_COLUMNS, 0, 0, 1);
            sel = ml->select;
#if defined(VERSION_KR) || defined(VERSION_PAL)
            if (ml->disp != 11 && ml->my > ml->y) {
                sel -= ml->dy;
            }
#else
            if (ml->disp != 11) {
                if (ml->my > ml->y) {
                    sel -= ml->dy;
                }
            }
#endif

            for (i = 0; i < ml->y; i++) {
                if (sel == i) {
                    menuWindow->DispSelectCursol(n0 - 14, n1 + i * 20, n2, ml->select, alpha, 3);
                }

                if (reverseHead & (1 << i)) {
                    menuKanji->SetColor(0);
                }
                else {
                    menuKanji->SetColor(7);
                }

                menuKanji->SetAlpha(kanjiAlpha);
                if (ml->disp == 8 || ml->disp == 10) {
                    menuKanji->SetDrawPos(n0 + 14, n1 + i * 20);
                }
                else {
                    menuKanji->SetDrawPos(n0, n1 + i * 20);
                }

                menuKanji->MakePacket(i, 1);
            }
        }
    }

    switch (bgStatus) {
    case 0:
        bgAlpha = 0;
        break;
    case 1:
        bgAlpha += 15;
        if (bgAlpha >= 104) {
            bgAlpha = 104;
            bgStatus = 2;
        }
        break;
    case 2:
        bgAlpha = 104;
        break;
    case 3:
        bgAlpha -= 28;
        if (bgAlpha <= 0) {
            bgAlpha = 0;
            bgStatus = 0;
        }
        break;
    }

    if (bgAlpha) {
        menuBg->SetColor(bgCol);
        menuBg->SetAlpha(bgAlpha);
        for (i = 0; i < 8; i++) {
#if defined(VERSION_KR) || defined(VERSION_PAL)
            menuBg->SetDXY((i % 4) * 128, (i / 4) * 224);
#else
            menuBg->SetDrawPos((i % 4) * 128, (i / 4) * 224);
#endif
            menuBg->MakePacket(0, 1);
        }
    }

    switch (mapStatus) {
    case 0:
        mapAlpha = 0;
        break;
    case 1:
        mapAlpha += 15;
        if (mapAlpha >= 128) {
            mapAlpha = 128;
            mapStatus = 2;
        }
        break;
    case 2:
        mapAlpha = 128;
        break;
    case 3:
        mapAlpha -= 28;
        if (mapAlpha <= 0) {
            mapAlpha = 0;
            mapStatus = 0;
        }
        break;
    }

#ifdef VERSION_JP
    if (checkCameraType() == 1) {
        worldman->SetMapAlpha(0.0f);
    }
    else {
        worldman->SetMapAlpha(mapAlpha / 128.0f);
    }
#else
    worldman->SetMapAlpha(mapAlpha / 128.0f);
#endif
    switch (drainStatus) {
    case 0:
        drainAlpha = 0;
        break;
    case 1:
        drainAlpha += 15;
        if (drainAlpha >= 128) {
            drainAlpha = 128;
            drainStatus = 2;
        }
        break;
    case 2:
        drainAlpha = 128;
        break;
    case 3:
        drainAlpha -= 28;
        if (drainAlpha <= 0) {
            drainAlpha = 0;
            drainStatus = 0;
        }
        break;
    }

#ifndef VERSION_JP
    if (saveData->eventStatus[40]) {
        drainAlpha = 0;
    }
#endif

    if (drainAlpha) {
#if defined(VERSION_US) || defined(VERSION_JP)
        int alpha;
#endif

        menuDrain->SetTexPos(0x50, 0, 1);
        menuDrain->SetDrawSize(144.0f, 208.0f);
        menuDrain->SetTexelSize(48, 144);
        menuDrain->SetColor4(0);
#if defined(VERSION_KR) || defined(VERSION_PAL)
        menuDrain->SetAlpha4(drainAlpha);
        menuDrain->SetDXY(344.0f, 56.0f);
#else
        alpha = drainAlpha;
        menuDrain->SetAlpha4(alpha);
        menuDrain->SetPos(344.0f, 56.0f);
#endif
        menuDrain->MakePacket(0, 1);
        menuDrain->SetTexPos(0, 0x90, 1);
        menuDrain->SetDrawSize(128.0f, 32.0f);
        menuDrain->SetTexelSize(128, 32);
        menuDrain->SetColor4(2);
#if defined(VERSION_KR) || defined(VERSION_PAL)
        menuDrain->SetAlpha4(drainAlpha);
        menuDrain->SetDXY(352.0f, 64.0f);
#else
        alpha = drainAlpha;
        menuDrain->SetAlpha4(alpha);
        menuDrain->SetPos(352.0f, 64.0f);
#endif
        menuDrain->MakePacket(0, 1);
        if (saveData->erosion >= 60) {
            int cnt;
            float spd;
            int a;

            cnt = ccSys->count % 25;
            if (cnt > 12) {
                cnt = 24 - cnt;
            }

#ifdef VERSION_JP
            menuDrain->SetDrawSize(80.0f, 32.0f);
            menuDrain->SetTexelSize(80, 32);
            menuDrain->SetCenter(-40.0f, -16.0f);
#else
            menuDrain->SetDrawSize(112.0f, 32.0f);
            menuDrain->SetTexelSize(112, 32);
            menuDrain->SetCenter(-56.0f, -16.0f);
#endif
            spd = 1.0f + cnt / 40.0f;
            menuDrain->Scale(spd);
#if defined(VERSION_KR) || defined(VERSION_PAL)
            menuDrain->SetDXY(416.0f, 280.0f);
#else
            menuDrain->SetPos(416.0f, 280.0f);
#endif
            menuDrain->SetColor4(7);
            a = drainAlpha / 3;
            a += drainAlpha * cnt * 2 / 36;
            menuDrain->SetAlpha4(a);
            if (saveData->erosion < 80) {
                menuDrain->SetTexPos(0x80, 0x50, 1);
            }
            else {
                menuDrain->SetTexPos(0x80, 0x70, 1);
            }

            menuDrain->MakePacket(0, 1);
            menuDrain->SetCenter(0.0f, 0.0f);
        }

        {
            int cnt;
            int ero;
            int r;
            int g;
            int b;
            ulong col0;
            ulong col1;

            menuDrain->SetTexPos(0, 0, 2);
            menuDrain->SetDrawSize(40.0f, 72.0f);
            menuDrain->SetTexelSize(40, 72);
            cnt = ccSys->count % 49;
            if (cnt > 24) {
                cnt = 48 - cnt;
            }

            ero = saveData->erosion / 17;
            r = virusCol[ero][2][0] + (virusCol[ero][0][0] - virusCol[ero][2][0]) * cnt / 24;
            g = virusCol[ero][2][1] + (virusCol[ero][0][1] - virusCol[ero][2][1]) * cnt / 24;
            b = virusCol[ero][2][2] + (virusCol[ero][0][2] - virusCol[ero][2][2]) * cnt / 24;
            col0 = (ulong)drainAlpha << 24 | ((ulong)r | (ulong)g << 8 | (ulong)b << 16);
            r = virusCol[ero][3][0] + (virusCol[ero][1][0] - virusCol[ero][3][0]) * cnt / 24;
            g = virusCol[ero][3][1] + (virusCol[ero][1][1] - virusCol[ero][3][1]) * cnt / 24;
            b = virusCol[ero][3][2] + (virusCol[ero][1][2] - virusCol[ero][3][2]) * cnt / 24;
            col1 = (ulong)drainAlpha << 24 | ((ulong)r | (ulong)g << 8 | (ulong)b << 16);
            menuDrain->SetColor4(col1, col1, col1, col0);
#if defined(VERSION_KR) || defined(VERSION_PAL)
            menuDrain->SetAlpha4(drainAlpha);
            menuDrain->SetDXY(376.0f, 112.0f);
#else
            alpha = drainAlpha;
            menuDrain->SetAlpha4(alpha);
            menuDrain->SetPos(376.0f, 112.0f);
#endif
            menuDrain->MakePacket(0, 1);
            menuDrain->SetColor4(col1, col0, col1, col1);
#if defined(VERSION_KR) || defined(VERSION_PAL)
            menuDrain->SetAlpha4(drainAlpha);
            menuDrain->SetDXY(416.0f, 112.0f);
#else
            alpha = drainAlpha;
            menuDrain->SetAlpha4(alpha);
            menuDrain->SetPos(416.0f, 112.0f);
#endif
            menuDrain->MakePacket(1, 1);
            menuDrain->SetColor4(col1, col1, col0, col1);
#if defined(VERSION_KR) || defined(VERSION_PAL)
            menuDrain->SetAlpha4(drainAlpha);
            menuDrain->SetDXY(376.0f, 184.0f);
#else
            alpha = drainAlpha;
            menuDrain->SetAlpha4(alpha);
            menuDrain->SetPos(376.0f, 184.0f);
#endif
            menuDrain->MakePacket(2, 1);
            menuDrain->SetColor4(col0, col1, col1, col1);
#if defined(VERSION_KR) || defined(VERSION_PAL)
            menuDrain->SetAlpha4(drainAlpha);
            menuDrain->SetDXY(416.0f, 184.0f);
#else
            alpha = drainAlpha;
            menuDrain->SetAlpha4(alpha);
            menuDrain->SetPos(416.0f, 184.0f);
#endif
            menuDrain->MakePacket(3, 1);
        }
    }

    nameStr[0] = 0;
    if (cmndt) {
        ccKanjiStrcat(nameStr, NameOf(cmndt), MENU_TEXT_COLUMNS);
    }
    else {
        ccKanjiStrcat(nameStr, 0, MENU_TEXT_COLUMNS);
    }

    if (cmndt) {
        n0 = TypeOf(cmndt);
        if (n0 & TARGET_HELP_MASK) {
            ccKanjiStrcat(nameStr, helpStr[0], MENU_TEXT_COLUMNS);
        }
        else if (n0 & 0xE0) {
            ccKanjiStrcat(nameStr, helpStr[1], MENU_TEXT_COLUMNS);
        }
        else if (n0 & 0x30000) {
            ccKanjiStrcat(nameStr, helpStr[3], MENU_TEXT_COLUMNS);
        }
        else {
            ccKanjiStrcat(nameStr, helpStr[2], MENU_TEXT_COLUMNS);
        }
    }
    else {
        ccKanjiStrcat(nameStr, 0, MENU_TEXT_COLUMNS);
    }

    for (i = 0; i < 3; i++) {
#if defined(VERSION_US) || defined(VERSION_JP)
        cmnd = ccPartyManager.memberChar[i];
        if (cmnd) {
            ccKanjiStrcat(nameStr, NameOf(cmnd), MENU_TEXT_COLUMNS);
        }
#else
        if (ccPartyManager.memberChar[i]) {
            ccKanjiStrcat(nameStr, ccPartyManager.memberChar[i]->base->name, MENU_TEXT_COLUMNS);
        }
#endif
        else {
            ccKanjiStrcat(nameStr, 0, MENU_TEXT_COLUMNS);
        }
    }

    if (game->area == 0) {
        ccKanjiStrcat(nameStr, saveData->GetSpcParam(faceNum)->base.name, MENU_TEXT_COLUMNS);
    }

#ifdef VERSION_JP
    else if (cmndt) {
        n0 = cmndt->base->id;
        if (n0 == 20 || n0 == 22 || n0 == 24 || n0 == 26) {
            ccKanjiStrcat(nameStr, ccKanjiStrSeparate(kyviaStatusStr, 0), MENU_TEXT_COLUMNS);
        }
        else if (n0 == 21 || n0 == 23 || n0 == 25 || n0 == 27 || n0 == 1) {
            ccKanjiStrcat(nameStr, ccKanjiStrSeparate(kyviaStatusStr, 1), MENU_TEXT_COLUMNS);
        }
        else {
            ccKanjiStrcat(nameStr, 0, MENU_TEXT_COLUMNS);
        }
    }
#endif
    else {
#ifdef VERSION_JP
        ccKanjiStrcat(nameStr, 0, MENU_TEXT_COLUMNS);
#else
        char* strDef;
        ccBattleAbility* tbt;
        ccBattleAbility* tbtElm;
        ccAttribute* tat;
        ccAttribute* tatElm;

        strDef = 0;
        if (cmndt) {
            n0 = 0;
            tbt = 0;
            tbtElm = 0;
            tat = 0;
            tatElm = 0;
            if (TypeOf(cmndt) & 0x60) {
                n0 = ccGetEnemyParam(cmndt->base->id)->Exdefense;
                tbt = EnemyAbility(cmndt);
                tbtElm = &ccGetEnemyParam(cmndt->base->id)->elm.battleAbility;
                tat = &((ccEnemyParam*)cmndt->personality)->real.attribute;
                tatElm = &ccGetEnemyParam(cmndt->base->id)->elm.attribute;
            }
            else if (cmndt->base->type & 0x80) {
                n0 = ccGetBossParam(cmndt->base->id)->Exdefense;
                tbt = BossAbility(cmndt);
                tbtElm = &ccGetBossParam(cmndt->base->id)->elm.battleAbility;
                tat = &((ccBossParam*)cmndt->personality)->real.attribute;
                tatElm = &ccGetBossParam(cmndt->base->id)->elm.attribute;
            }

            if (n0) {
#ifdef VERSION_US
                if (n0 & 1) {
                    strDef = ccKanjiStrSeparate(kyviaStatusStr, 0);
                    if (tbt->pDef < tbtElm->pDef) {
                        exDefX = 1;
                    }
                }
#else
                if (n0 & 0x100) {
                    strDef = ccKanjiStrSeparate(kyviaStatusStr, 8);
                    if (tbt->pDef < tbtElm->pDef) {
                        exDefX = 0x100;
                    }
                }
                else if (n0 & 1) {
                    strDef = ccKanjiStrSeparate(kyviaStatusStr, 0);
                    if (tbt->pDef < tbtElm->pDef) {
                        exDefX = 1;
                    }
                }
#endif
                else if (n0 & 2) {
                    strDef = ccKanjiStrSeparate(kyviaStatusStr, 1);
                    if (tbt->mDef < tbtElm->mDef) {
                        exDefX = 2;
                    }
                }
                else if (n0 & 4) {
                    strDef = ccKanjiStrSeparate(kyviaStatusStr, 2);
                    if (tat->soil < tatElm->soil) {
                        exDefX = 4;
                    }
                }
                else if (n0 & 8) {
                    strDef = ccKanjiStrSeparate(kyviaStatusStr, 3);
                    if (tat->water < tatElm->water) {
                        exDefX = 8;
                    }
                }
                else if (n0 & 0x10) {
                    strDef = ccKanjiStrSeparate(kyviaStatusStr, 4);
                    if (tat->fire < tatElm->fire) {
                        exDefX = 0x10;
                    }
                }
                else if (n0 & 0x20) {
                    strDef = ccKanjiStrSeparate(kyviaStatusStr, 5);
                    if (tat->wind < tatElm->wind) {
                        exDefX = 0x20;
                    }
                }
                else if (n0 & 0x40) {
                    strDef = ccKanjiStrSeparate(kyviaStatusStr, 6);
                    if (tat->thunder < tatElm->thunder) {
                        exDefX = 0x40;
                    }
                }
                else if (n0 & 0x80) {
                    strDef = ccKanjiStrSeparate(kyviaStatusStr, 7);
                    if (tat->dark < tatElm->dark) {
                        exDefX = 0x80;
                    }
                }
            }
        }

        ccKanjiStrcat(nameStr, strDef, MENU_TEXT_COLUMNS);
#endif
    }

    strcat(nameStr, newMailStr);
    nameKanji->Extract(nameStr);
    nameKanji->SetClm(MENU_TEXT_COLUMNS, 0, 0, 1);
    nameKanjiPr->Extract(nameStr);
    nameKanjiPr->SetClm(MENU_TEXT_COLUMNS, 0, 0, 1);
#ifdef VERSION_JP
    if (cmndt && checkCameraType() != 1 && !targetForbid) {
        if (cmndt == cmndTarget) {
#else
    if (cmndt && !targetForbid) {
        if (cmndt == cmndTarget || cmndt == dummyTarget) {
#endif
#if defined(VERSION_US) || defined(VERSION_JP)
            n0 = cmndt->base->type;
#else
            n0 = CharBaseType(cmndt);
#endif
            if (n0 & CURSOR_TARGET_MASK) {
                if (!cursolOff) {
                    sceVu0FVECTOR pos;
                    sceVu0IVECTOR hv;
                    float spd;

                    if (n0 & 0xE0) {
                        targetCursol->SetColor(2);
                    }
                    else if (n0 & TARGET_HELP_MASK) {
                        targetCursol->SetColor(17);
                    }
                    else {
                        targetCursol->SetColor(6);
                    }

                    if (plAttack && (n0 & 0xE0) && CheckMenuType() == -1) {
                        cursolAlpha = (cursolAlpha + 2) & 0x1F;
                    }
                    else {
                        cursolAlpha = (cursolAlpha + 1) & 0x1F;
                    }

                    if (cursolTarget != cmndTarget) {
                        cursolTarget = cmndTarget;
                        cursolAlpha = 0;
                        cursolInit = 1;
                    }
                    else if (cursolInit) {
                        if (!cursolAlpha) {
                            cursolInit = 0;
                        }
                    }

                    n1 = 31 - cursolAlpha;
                    if (cursolAlpha < 8) {
                        n2 = cursolAlpha * 16;
                    }
                    else if (cursolAlpha > 11) {
                        n2 = (31 - cursolAlpha) * 6;
                    }
                    else {
                        n2 = 128;
                    }

                    targetCursol->SetAlpha(n2);
                    spd = cursolAlpha;
                    if (cursolInit && cursolAlpha < 8) {
                        spd = 9.0f - spd;
                        spd *= 10.0f;
                    }
                    else {
                        spd = 32.0f - spd;
                        spd /= 3.0f;
                        spd += 8.0f;
                    }

                    spd /= 16.0f;
                    sceVu0CopyVector(pos, FZeroVector);
#ifdef VERSION_JP
                    pos[2] = cmndt->base->height / 2.0f;
#else
                    pos[2] = 0.45f * cmndt->base->height;
#endif
                    if (ccCalcTagPosChar(cmndt, hv, pos, 0)) {
                        if (hv[0] < CURSOR_MIN) {
                            hv[0] = CURSOR_MIN;
                        }
                        else if (hv[0] > CURSOR_RIGHT) {
                            hv[0] = CURSOR_RIGHT;
                        }

                        if (hv[1] < CURSOR_MIN) {
                            hv[1] = CURSOR_MIN;
                        }
                        else if (hv[1] > CURSOR_BOTTOM) {
                            hv[1] = CURSOR_BOTTOM;
                        }

                        targetCursol->SetTexPos(0x63, 0x80, 4);
                        targetCursol->SetTexelSize(14, 16);
                        targetCursol->SetDrawSize(14.0f, 16.0f);
                        targetCursol->SetCenter(0.0f, 0.0f);
                        targetCursol->SetRotate(0.0f);
                        targetCursol->SetDrawPos(hv[0] - 14 - n1, hv[1] - 16 - n1);
                        targetCursol->MakePacket(3, 1);
                        targetCursol->SetDrawPos(hv[0] + n1, hv[1] - 16 - n1);
                        targetCursol->MakePacket(0, 1);
                        targetCursol->SetDrawPos(hv[0] - 14 - n1, hv[1] + n1);
                        targetCursol->MakePacket(2, 1);
                        targetCursol->SetDrawPos(hv[0] + n1, hv[1] + n1);
                        targetCursol->MakePacket(1, 1);
                        if (plAttack && (n0 & 0xE0) && CheckMenuType() == -1) {
                            spd = 32.0f - spd;
                            spd /= 3.5f;
                            spd += 8.0f;
                            spd /= 16.0f;
                            targetCursol->SetTexPos(0xB6, 0x80, 1);
                            targetCursol->SetSize(72, 32);
                            targetCursol->SetCenter(-36.0f, -16.0f);
                            targetCursol->SetRotate(0.0f);
                            targetCursol->Scale(spd);
                            targetCursol->SetDrawPos(hv[0], hv[1]);
                            targetCursol->MakePacket(0, 1);
                        }
                        else {
                            targetCursol->SetTexPos(0x9A, 0x80, 1);
                            targetCursol->SetTexelSize(24, 24);
                            targetCursol->SetDrawSize(32.0f, 32.0f);
                            targetCursol->SetCenter(-16.0f, -16.0f);
                            targetCursol->SetRotate(0.7853982f);
                            targetCursol->Scale(spd);
                            targetCursol->SetDrawPos(hv[0], hv[1]);
                            targetCursol->MakePacket(0, 1);
                        }
                    }

                    targetCursol->SetTexPos(0x9A, 0x80, 1);
                    targetCursol->SetTexelSize(24, 24);
                    targetCursol->SetDrawSize(20.0f, 20.0f);
                    targetCursol->SetCenter(-10.0f, -10.0f);
                    targetCursol->SetRotate(0.0f);
                    targetCursol->Scale(spd);
                    for (int i = 0; i < 16; i++) {
                        if (subTarget[i]) {
                            sceVu0CopyVector(pos, FZeroVector);
#ifdef VERSION_US
                            pos[2] = 0.45f * subTarget[i]->base->height;
#elif defined(VERSION_JP)
                            pos[2] = subTarget[i]->base->height / 2.0f;
#else
                            pos[2] = 0.45f * BaseOfChar(subTarget[i])->height;
#endif
                            if (ccCalcTagPosChar(subTarget[i], hv, pos, 0)) {
                                if (hv[0] < 0) {
                                    hv[0] = 0;
                                }
                                else if (hv[0] > 512) {
                                    hv[0] = 512;
                                }

                                if (hv[1] < CURSOR_MIN) {
                                    hv[1] = CURSOR_MIN;
                                }
                                else if (hv[1] > 448) {
                                    hv[1] = 448;
                                }

                                targetCursol->SetDrawPos(hv[0], hv[1]);
                                targetCursol->MakePacket(0, 1);
                            }
                        }
#ifdef VERSION_JP
                        subTarget[i] = 0;
#endif
                    }
                }
            }

            targetAlpha += 24;
            if (targetAlpha > 128) {
                targetAlpha = 128;
            }
        }
        else {
            targetAlpha -= 28;
            if (targetAlpha < 0) {
                targetAlpha = 0;
            }

            cursolTarget = 0;
        }
    }
    else {
        targetAlpha = 0;
        cursolTarget = 0;
    }

#ifndef VERSION_JP
    for (int i = 0; i < 16; i++) {
        subTarget[i] = 0;
    }
#endif

    if (targetAlpha) {
        menuWindow->SetColor(7);
        menuWindow->SetAlpha(targetAlpha);
#ifdef VERSION_KR
        menuWindow->SetDXY(35.0f, 96.0f);
        menuWindow->DispTarget(ccKanjiStrlen(cmndt->base->name), 0);
#elif defined(VERSION_PAL)
        menuWindow->SetDXY(35.0f, 96.0f);
        menuWindow->DispTarget(ccKanjiStrWidth(cmndt->base->name, 0) / 8, 0);
#else
        menuWindow->SetPos(35.0f, 96.0f);
        menuWindow->DispTarget(ccKanjiStrlen(cmndt->base->name), 0);
#endif
        nameKanji->SetColor(7);
        nameKanji->SetAlpha(targetAlpha);
#if defined(VERSION_KR) || defined(VERSION_PAL)
#ifdef VERSION_KR
        nameKanji->SetDrawPos(60, 101);
#else
        nameKanji->SetDrawPos(60, 102);
#endif
        nameKanji->MakePacket(0, 1);
        if (CheckMenuType() == -1 && !plAttack && !ccSkillCheck(plw.pw) && (plw.pw->restraintSW == 0 & !dummyTarget)) {
            if (cmndt->base->type & 6) {
                menuWindow->SetDXY(47.0f, 176.0f);
#ifdef VERSION_KR
                nameKanji->SetDrawPos(59, 168);
#else
                nameKanji->SetDrawPos(59, 170);
#endif
            }
            else if (cmndt->base->type & 0xE0) {
                menuWindow->SetDXY(47.0f, 156.0f);
#ifdef VERSION_KR
                nameKanji->SetDrawPos(59, 148);
#else
                nameKanji->SetDrawPos(59, 150);
#endif
            }
            else {
                menuWindow->SetDXY(47.0f, 132.0f);
#ifdef VERSION_KR
                nameKanji->SetDrawPos(59, 124);
#else
                nameKanji->SetDrawPos(59, 126);
#endif
            }

            if (saveData->assignPADaction & 0x10) {
                menuWindow->DispButton(1);
            }
            else if (saveData->assignPADaction & 0x80) {
                menuWindow->DispButton(2);
            }
            else if (saveData->assignPADaction & 0x40) {
                menuWindow->DispButton(3);
            }
            else {
                menuWindow->DispButton(0);
            }

            nameKanji->MakePacket(1, 1);
        }
#else
#ifdef VERSION_JP
        nameKanji->SetPos(60.0f, 101.0f);
#else
        nameKanji->SetPos(60.0f, 102.0f);
#endif
        nameKanji->MakePacket(0, 1);
        if (CheckMenuType() == -1 && !plAttack && !ccSkillCheck(plw.pw) && !plw.pw->restraintSW) {
            n0 = cmndt->base->type;
            if (n0 & 6) {
                menuWindow->SetPos(47.0f, 176.0f);
#ifdef VERSION_JP
                nameKanji->SetPos(59.0f, 168.0f);
#else
                nameKanji->SetPos(59.0f, 170.0f);
#endif
            }
            else if (n0 & 0xE0) {
                menuWindow->SetPos(47.0f, 156.0f);
#ifdef VERSION_JP
                nameKanji->SetPos(59.0f, 148.0f);
#else
                nameKanji->SetPos(59.0f, 150.0f);
#endif
            }
            else {
                menuWindow->SetPos(47.0f, 132.0f);
#ifdef VERSION_JP
                nameKanji->SetPos(59.0f, 124.0f);
#else
                nameKanji->SetPos(59.0f, 126.0f);
#endif
            }

            if (saveData->assignPADaction & 0x10) {
                menuWindow->DispButton(1);
            }
            else if (saveData->assignPADaction & 0x80) {
                menuWindow->DispButton(2);
            }
            else if (saveData->assignPADaction & 0x40) {
                menuWindow->DispButton(3);
            }
            else {
                menuWindow->DispButton(0);
            }

            nameKanji->MakePacket(1, 1);
        }
#endif

        if (cmndt->base->type & 0xE7) {
            char str[8];
            int mhp;
            int an;

            menuWindow->SetColor(7);
            menuWindow->SetAlpha(targetAlpha);
            menuWindow->SetTexPos(0, 0x80, 1);
            menuWindow->SetSize(84, 16);
#if defined(VERSION_KR) || defined(VERSION_PAL)
            menuWindow->SetDrawPos(59, 120);
#else
            menuWindow->SetPos(59.0f, 120.0f);
#endif
            menuWindow->MakePacket(0, 1);
            menuWindow->SetTexPos(0x54, 0x80, 1);
            menuWindow->SetTexelSize(8, 8);
            n1 = cmndt->GetHP() * 56 / cmndt->GetMaxHP();
            menuWindow->SetDrawSize(n1, 8.0f);
#if defined(VERSION_KR) || defined(VERSION_PAL)
            menuWindow->SetDrawPos(85, 124);
#else
            menuWindow->SetPos(85.0f, 124.0f);
#endif
            menuWindow->SetColor((ulong)0x80508030);
            menuWindow->SetAlpha(targetAlpha);
            menuWindow->MakePacket(0, 1);
            if (n1 != 56) {
                menuWindow->SetDrawSize(56 - n1, 8.0f);
                menuWindow->SetColor(18);
                menuWindow->SetAlpha(targetAlpha);
                menuWindow->MakePacket(0, 1);
            }

            font->SetType(2);
            font->SetColor(22);
#if defined(VERSION_KR) || defined(VERSION_PAL)
            SetFontAlpha(font, targetAlpha);
#else
            font->SetAlpha(targetAlpha);
#endif
            if (cmndt->maxHP > 9999) {
                mhp = cmndt->HP % 10000;
                str[0] = cheatHpStr[mhp / 1000];
                mhp %= 1000;
                str[1] = cheatHpStr[mhp / 100];
                mhp %= 100;
                str[2] = cheatHpStr[mhp / 10];
                mhp %= 10;
                str[3] = cheatHpStr[mhp];
                str[4] = 0;
#if defined(VERSION_KR) || defined(VERSION_PAL)
                font->ccSprite::SetDXY(55.0f, 132.0f);
                font->MakePacketStr((char*)str, 0);
                font->MakePacketStr("/", 0);
#else
                font->ccSprite::SetPos(55.0f, 132.0f);
                font->MakePacketStr((char*)str, 0);
                font->MakePacketStr((char*)"/", 0);
#endif
                mhp = cmndt->maxHP % 10000;
                str[0] = cheatHpStr[mhp / 1000];
                mhp %= 1000;
                str[1] = cheatHpStr[mhp / 100];
                mhp %= 100;
                str[2] = cheatHpStr[mhp / 10];
                mhp %= 10;
                str[3] = cheatHpStr[mhp];
                str[4] = 0;
                font->MakePacketStr((char*)str, 0);
            }
            else {
                if (cmndt->maxHP > 999) {
                    n1 = 4;
                }
                else if (cmndt->maxHP > 99) {
                    n1 = 3;
                }
                else {
                    n1 = 2;
                }

#if defined(VERSION_KR) || defined(VERSION_PAL)
                font->SetDXY(75 - (n1 - 2) * 10, 132);
                font->MakeNum(0, n1, cmndt->HP);
                font->MakePacketStr("/", 0);
#else
                font->SetDrawPos(75 - (n1 - 2) * 10, 132);
                font->MakeNum(0, n1, cmndt->HP);
                font->MakePacketStr((char*)"/", 0);
#endif
                font->MakeNum(0, n1, cmndt->maxHP);
            }

            if (cmndt->base->type & 7) {
                menuWindow->SetColor(7);
                menuWindow->SetAlpha(targetAlpha);
                menuWindow->SetTexPos(0, 0x80, 1);
                menuWindow->SetSize(84, 16);
#if defined(VERSION_KR) || defined(VERSION_PAL)
                menuWindow->SetDrawPos(59, 142);
#else
                menuWindow->SetPos(59.0f, 142.0f);
#endif
                menuWindow->MakePacket(1, 1);
                menuWindow->SetTexPos(0x54, 0x80, 1);
                menuWindow->SetTexelSize(8, 8);
                n1 = cmndt->GetSP() * 56 / cmndt->GetMaxSP();
                menuWindow->SetDrawSize(n1, 8.0f);
#if defined(VERSION_KR) || defined(VERSION_PAL)
                menuWindow->SetDrawPos(85, 146);
#else
                menuWindow->SetPos(85.0f, 146.0f);
#endif
                menuWindow->SetColor((ulong)0x80805030);
                menuWindow->SetAlpha(targetAlpha);
                menuWindow->MakePacket(0, 1);
                if (n1 != 56) {
                    menuWindow->SetDrawSize(56 - n1, 8.0f);
                    menuWindow->SetColor(18);
                    menuWindow->SetAlpha(targetAlpha);
                    menuWindow->MakePacket(0, 1);
                }

                if (cmndt->maxSP > 999) {
                    n1 = 4;
                }
                else if (cmndt->maxSP > 99) {
                    n1 = 3;
                }
                else {
                    n1 = 2;
                }

#if defined(VERSION_KR) || defined(VERSION_PAL)
                font->SetDXY(75 - (n1 - 2) * 10, 154);
                font->MakeNum(0, n1, cmndt->SP);
                font->MakePacketStr("/", 0);
#else
                font->SetDrawPos(75 - (n1 - 2) * 10, 154);
                font->MakeNum(0, n1, cmndt->SP);
                font->MakePacketStr((char*)"/", 0);
#endif
                font->MakeNum(0, n1, cmndt->maxSP);
            }
            else if (cmndt->base->type & 0xE0) {
#ifdef VERSION_JP
                ccAttribute* att;
                int mn;
                if (cmndt->base->type & 0x80) {
                    att = &ccGetBossParam(cmndt->base->id)->elm.attribute;
                }
                else {
                    att = &ccGetEnemyParam(cmndt->base->id)->elm.attribute;
                }
                mn = att->soil;
                an = 2;
                if (mn < att->water) {
                    mn = att->water;
                    an = 3;
                }
                else if (mn == att->water) {
                    an = -1;
                }
                if (mn < att->fire) {
                    mn = att->fire;
                    an = 4;
                }
                else if (mn == att->fire) {
                    an = -1;
                }
                if (mn < att->wind) {
                    mn = att->wind;
                    an = 5;
                }
                else if (mn == att->wind) {
                    an = -1;
                }
                if (mn < att->thunder) {
                    mn = att->thunder;
                    an = 6;
                }
                else if (mn == att->thunder) {
                    an = -1;
                }
                if (mn < att->dark) {
                    mn = att->dark;
                    an = 7;
                }
                else if (mn == att->dark) {
                    an = -1;
                }
#else
                an = cmndt->CheckCharAttribute(0);
#endif
                if (an >= 0) {
#ifdef VERSION_JP
                    itemIcon->SetTexPos(0, 0x140, 9);
                    itemIcon->SetSize(14, 16);
                    itemIcon->Scale(1.25f);
#else
                    itemIcon->SetTexPos(0x38, 0x150, 4);
                    itemIcon->SetTexelSize(18, 20);
                    itemIcon->SetDrawSize(18.0f, 20.0f);
#endif
                    itemIcon->SetColor(7);
                    itemIcon->SetAlpha(targetAlpha);
#if defined(VERSION_KR) || defined(VERSION_PAL)
                    itemIcon->SetDrawPos(37, 122);
#else
                    itemIcon->SetPos(37.0f, 122.0f);
#endif
                    itemIcon->MakePacket(an - 2, 1);
                }
            }

            menuWindow->SetColor(7);
            ConditionIconDisp(cmndt, 39.0f, 63.0f, targetAlpha);
#ifdef VERSION_JP
            if (game->area && cmndt && (cmndt->base->type & 0x80)) {
                n0 = cmndt->base->id;
                if ((unsigned int)(n0 - 20) < 8 || n0 == 1) {
                    nameKanji->SetColor(23);
                    if (cursolAlpha < 4) {
                        an = cursolAlpha * 32;
                    }
                    else if (cursolAlpha > 23) {
                        an = (31 - cursolAlpha) * 16;
                    }
                    else {
                        an = 128;
                    }

                    if (targetAlpha < an) {
                        an = targetAlpha;
                    }

                    nameKanji->SetAlpha(an);
                    nameKanji->SetPos(145.0f, 120.0f);
                    nameKanji->MakePacket(5, 1);
                }
            }
#elif defined(VERSION_US)
            if (game->area) {
                if (cmndt) {
                    n0 = cmndt->base->id;
                    if (((cmndt->base->type & 0x80) && ccGetBossParam(n0)->Exdefense) || ((cmndt->base->type & 0x60) && ccGetEnemyParam(n0)->Exdefense)) {
                        nameKanji->SetColor(23);
                        if (cursolAlpha < 4) {
                            an = cursolAlpha * 32;
                        }
                        else if (cursolAlpha > 23) {
                            an = (31 - cursolAlpha) * 16;
                        }
                        else {
                            an = 128;
                        }

                        if (targetAlpha < an) {
                            an = targetAlpha;
                        }

                        nameKanji->SetAlpha(an);
                        nameKanji->SetPos(145.0f, 122.0f);
                        nameKanji->MakePacket(5, 1);
                        if (exDefX) {
                            itemIcon->SetTexPos(0, 0x180, 1);
                            itemIcon->SetTexelSize(72, 16);
                            if (exDefX & 1) {
                                itemIcon->SetDrawSize(88.0f, 16.0f);
                            }
                            else if (exDefX & 2) {
                                itemIcon->SetDrawSize(68.0f, 16.0f);
                            }
                            else if (exDefX & 4) {
                                itemIcon->SetDrawSize(72.0f, 16.0f);
                            }
                            else if (exDefX & 8) {
                                itemIcon->SetDrawSize(72.0f, 16.0f);
                            }
                            else if (exDefX & 0x10) {
                                itemIcon->SetDrawSize(60.0f, 16.0f);
                            }
                            else if (exDefX & 0x20) {
                                itemIcon->SetDrawSize(64.0f, 16.0f);
                            }
                            else if (exDefX & 0x40) {
                                itemIcon->SetDrawSize(86.0f, 16.0f);
                            }
                            else if (exDefX & 0x80) {
                                itemIcon->SetDrawSize(94.0f, 16.0f);
                            }
                            else {
                                itemIcon->SetDrawSize(72.0f, 16.0f);
                            }

                            itemIcon->SetColor(7);
                            itemIcon->SetAlpha(targetAlpha);
                            itemIcon->SetPos(145.0f, 122.0f);
                            itemIcon->MakePacket(0, 1);
                        }
                    }
                }
            }
#else
            if (game->area && cmndt) {
                n0 = cmndt->base->id;
                if (((cmndt->base->type & 0x80) && ccGetBossParam(n0)->Exdefense) || ((cmndt->base->type & 0x60) && ccGetEnemyParam(n0)->Exdefense)) {
                    int an2;
                    nameKanji->SetColor(23);
                    if (cursolAlpha < 4) {
                        an2 = cursolAlpha * 32;
                    }
                    else if (cursolAlpha > 23) {
                        an2 = (31 - cursolAlpha) * 16;
                    }
                    else {
                        an2 = 128;
                    }

                    if (targetAlpha < an2) {
                        an2 = targetAlpha;
                    }

                    nameKanji->SetAlpha(an2);
                    nameKanji->SetDXY(145.0f, 122.0f);
                    nameKanji->MakePacket(5, 1);
                    if (exDefX) {
                        itemIcon->SetTexPos(0, 0x180, 1);
                        itemIcon->SetTexelSize(72, 16);
                        if (exDefX & 1) {
                            itemIcon->SetDrawSize(88.0f, 16.0f);
                        }
                        else if (exDefX & 2) {
                            itemIcon->SetDrawSize(68.0f, 16.0f);
                        }
                        else if (exDefX & 4) {
                            itemIcon->SetDrawSize(72.0f, 16.0f);
                        }
                        else if (exDefX & 8) {
                            itemIcon->SetDrawSize(72.0f, 16.0f);
                        }
                        else if (exDefX & 0x10) {
                            itemIcon->SetDrawSize(60.0f, 16.0f);
                        }
                        else if (exDefX & 0x20) {
                            itemIcon->SetDrawSize(64.0f, 16.0f);
                        }
                        else if (exDefX & 0x40) {
                            itemIcon->SetDrawSize(86.0f, 16.0f);
                        }
                        else if (exDefX & 0x80) {
                            itemIcon->SetDrawSize(94.0f, 16.0f);
                        }
                        else {
                            itemIcon->SetDrawSize(72.0f, 16.0f);
                        }

                        itemIcon->SetColor(7);
                        itemIcon->SetAlpha(targetAlpha);
                        itemIcon->SetDXY(145.0f, 122.0f);
                        itemIcon->MakePacket(0, 1);
                    }
                }
            }
#endif
        }
    }

    switch (panelStatus) {
    case 0:
        panelAlpha = 0;
        break;
    case 1:
        panelAlpha += 24;
        if (panelAlpha >= 128) {
            panelAlpha = 128;
            panelStatus = 2;
        }
        break;
    case 2:
        panelAlpha = 128;
        break;
    case 3:
        panelAlpha -= 28;
        if (panelAlpha <= 0) {
            panelAlpha = 0;
            panelStatus = 0;
        }
        break;
    }

#ifdef VERSION_JP
    int a;

    if (panelAlpha && checkCameraType() != 1) {
        int alertSE;
        int fcol;
        nameKanji->SetColor(7);
        nameKanji->SetAlpha(panelAlpha);
        nameKanjiPr->SetColor(7);
        nameKanjiPr->SetAlpha(panelAlpha);
        font->SetType(2);
        alertSE = 0;
        for (i = 0; i < 3; i++) {
            if (ccPartyManager.memberChar[i]) {
                cmnd = ccPartyManager.memberChar[i];
                fcol = 0x80808080;
                if (cmnd->condition.dead) {
                    n1 = (menuFace[i]->GetColor() >> 8) & 0xFF;
                    n1 -= 16;
                    if (n1 < 16) {
                        n1 = 16;
                    }

                    fcol = n1 << 8 | 0x80 | n1 << 16;
                }
                else if (ccGetNowMaxColor(cmnd->GetHP(), cmnd->GetMaxHP()) == 2) {
                    n1 = ccSys->count % 28;
                    if (n1 == 0) {
                        if (!alertSE) {
                            alertSE = 1;
                            ccSeOn(94);
                        }
                    }

                    if (n1 >= 14) {
                        n1 = 28 - n1;
                    }

                    n1 = n1 * 112 / 14 + 16;
                    fcol = n1 << 8 | 0x80 | n1 << 16;
                }

                FacePanelDisp(i * 170, 352, panelAlpha, i, CharacterIDOf(cmnd), cmnd->GetHP(), cmnd->GetMaxHP(), cmnd->GetSP(), cmnd->GetMaxSP(), fcol);
                ConditionIconDisp(cmnd, i * 170 + 12, 320, panelAlpha);
            }
        }
    }
#else
    for (i = 0; i < 3; i++) {
#ifdef VERSION_US
        cmnd = ccPartyManager.memberChar[i];
        if (cmnd) {
#else
        if (ccPartyManager.memberChar[i]) {
#endif
            if (panelBure[i] > 0) {
                panelBure[i]--;
            }
            else {
                panelBure[i] = 0;
            }

            if (panelFlash[i] > 0) {
                panelFlash[i]--;
            }
            else {
                panelFlash[i] = 0;
            }
        }
    }

#ifdef VERSION_US
    int a;
#endif

    if (panelAlpha > 0) {
        int alertSE;
        int fcol;
        int bure;
        int ofsy;
        int flash;

        nameKanji->SetColor(7);
        nameKanji->SetAlpha(panelAlpha);
        nameKanjiPr->SetColor(7);
        nameKanjiPr->SetAlpha(panelAlpha);
        font->SetType(2);
        alertSE = 0;
        for (i = 0; i < 3; i++) {
            if (ccPartyManager.memberChar[i]) {
                cmnd = ccPartyManager.memberChar[i];
                fcol = 0x80808080;
                if (cmnd->condition.dead) {
                    n1 = (menuFace[i]->GetColor() >> 8) & 0xFF;
                    n1 -= 16;
                    if (n1 < 16) {
                        n1 = 16;
                    }

                    fcol = n1 << 8 | 0x80 | n1 << 16;
                }
                else if (ccGetNowMaxColor(cmnd->GetHP(), cmnd->GetMaxHP()) == 2) {
                    n1 = ccSys->count % 28;
#ifdef VERSION_US
                    if (n1 == 0) {
                        if (!alertSE) {
                            alertSE = 1;
                            ccSeOn(95);
                        }
                    }
#else
                    if (n1 == 0 && !alertSE) {
                        alertSE = 1;
                        ccSeOn(95);
                    }
#endif

                    if (n1 >= 14) {
                        n1 = 28 - n1;
                    }

                    n1 = n1 * 112 / 14 + 16;
                    fcol = n1 << 8 | 0x80 | n1 << 16;
                }

                ofsy = panelBure[i];
                bure = 0;
                if (ofsy != 0) {
                    bure = ofsy < 16 ? ofsy : 16;
                    if (ofsy & 1) {
                        bure = -bure;
                    }
                }

                flash = panelFlash[i];
                if (flash) {
                    flash = panelFlashTbl[flash];
                }

                FacePanelDisp(i * 170, bure + 352, panelAlpha, i, CharacterIDOf(cmnd), cmnd->GetHP(), cmnd->GetMaxHP(), cmnd->GetSP(), cmnd->GetMaxSP(), fcol, flash);
#ifdef VERSION_US
                ConditionIconDisp(cmnd, i * 170 + 12, bure + 320, panelAlpha);
#else
                ConditionIconDisp(cmnd, i * 170 + 12, WIN_ICON_YP + bure, panelAlpha);
#endif
            }
        }
    }
#endif

    if (!compulsionGameOver) {
        int ela;
        ccChar* cslist[12];
        sceVu0IVECTOR hvE;
        sceVu0FVECTOR posE;
        int tpc;
#ifdef VERSION_JP
        int a;
#elif defined(VERSION_US)
        sceVu0FVECTOR pos;
        int a;
#else
        sceVu0FVECTOR pos;
#endif

        font = flyFont;
        font->SetType(2);
        font->SetColor(2);
        ela = (int)ccSys->count % 30;
        if (ela > 15) {
            ela = 30 - ela;
        }

        font->SetAlpha(ela * 80 / 15 + 80);
        for (i = 0; i < 12; i++) {
            cslist[i] = 0;
        }

#ifdef VERSION_JP
        if (checkCameraType() != 1 && !targetForbid) {
            cmnd = cmndSortRoot;
            i = 0;
            while (cmnd) {
                if (cmnd->base->type & 0xE0) {
                    if (cmnd->condition.dead == 0) {
                        cslist[i] = cmnd;
                        i++;
                        if (i >= 12) {
                            break;
                        }
                    }
                }

                cmnd = cmnd->cmndSort;
            }

            for (i = 11; i >= 0; i--) {
                cmnd = cslist[i];
                if (cmnd) {
                    sceVu0CopyVector(posE, FZeroVector);
                    tpc = ccCalcTagPosChar(cmnd, hvE, posE, 1);
                    if (tpc == 1) {
                        float d;
                        int pcnt;

                        if (hvE[1] < 0) {
                            hvE[1] = 0;
                        }
                        else if (hvE[1] > 336) {
                            hvE[1] = 336;
                        }

                        a = 128;
                        if (cmnd->cmndDist >= 400.0f) {
                            d = cmnd->cmndDist;
                            if (d >= 2200.0f) {
                                a = 16;
                            }
                            else {
                                a = (int)(112.0f * ((2200.0f - d) / 1800.0f));
                                a += 16;
                            }
                        }

                        n0 = cmnd->GetHP() * 50 / cmnd->GetMaxHP();
                        eneLife->SetTexPos(0x54, 0x80, 1);
                        eneLife->SetTexelSize(8, 8);
                        eneLife->SetDrawSize(n0, 6.0f);
                        eneLife->SetDrawPos(hvE[0] - 20, hvE[1]);
                        eneLife->SetColor((ulong)0x80408020);
                        eneLife->SetAlpha(a * 4 / 5);
                        eneLife->MakePacket(0, 1);
                        if (n0 != 50) {
                            eneLife->SetDrawSize(50 - n0, 6.0f);
                            eneLife->SetColor(18);
                            eneLife->SetAlpha(a * 4 / 5);
                            eneLife->MakePacket(0, 1);
                        }

                        if (cmnd->base->type & 0x60) {
                            ccEnemyParam* ep = (ccEnemyParam*)cmnd->personality;

                            pcnt = ep->PPcount;
                        }
                        else if (cmnd->base->type & 0x80) {
                            ccBossParam* ep = (ccBossParam*)cmnd->personality;

                            pcnt = ep->PPcount;
                        }

                        if (pcnt && pcnt < 240) {
                            sceVu0CopyVector(posE, FZeroVector);
                            posE[2] += 120.0f;
                            if (ccCalcTagPosChar(cmnd, hvE, posE, 0)) {
                                menuProtect->SetTexPos(0, 0xC0, 1);
                                menuProtect->SetDrawSize(96.0f, 32.0f);
                                menuProtect->SetTexelSize(128, 40);
                                menuProtect->SetColor4(7);
                                menuProtect->SetAlpha4(a);
                                menuProtect->SetDrawPos(hvE[0] - 48, hvE[1] + 8);
                                menuProtect->MakePacket(0, 1);
                            }
                        }
                    }
                    else {
                        if (tpc == 0) {
                            sceVu0FVECTOR posP;
                            float rot;

                            sceVu0CopyVector(posP, plw.pw->posP);
                            sceVu0CopyVector(posE, cmnd->posP);
                            rot = ccGetDirc(posP, posE) - activeCamPtr->rot[2];
                            hvE[0] = (int)(256.0f + -384.0f * sinf(rot));
                            hvE[1] = (int)(256.0f + -384.0f * cosf(rot));
                        }

                        if (hvE[0] < 36) {
                            hvE[0] = 36;
                        }
                        else if (hvE[0] > 476) {
                            hvE[0] = 476;
                        }

                        if (hvE[1] < 4) {
                            hvE[1] = 4;
                        }
                        else if (hvE[1] > 336) {
                            hvE[1] = 336;
                        }

                        font->SetDrawPos(hvE[0] - 25, hvE[1]);
                        font->MakePacketStr((char*)"ENEMY", 0);
                        eneLife->SetTexPos(0x9A, 0x80, 1);
                        eneLife->SetTexelSize(24, 24);
                        SetScale(eneLife, 68.0f, 24.0f);
                        eneLife->SetDrawPos(hvE[0] - 33, hvE[1] - 6);
                        eneLife->SetColor(2);
                        eneLife->SetAlpha(80);
                        eneLife->MakePacket(0, 1);
                    }
                }
            }
        }
#else
        if (!targetForbid) {
            cmnd = cmndSortRoot;
            i = 0;
            while (cmnd) {
#ifdef VERSION_US
                if (cmnd->base->type & 0xE0) {
                    if (cmnd->condition.dead == 0) {
                        cslist[i] = cmnd;
                        i++;
                        if (i >= 12) {
                            break;
                        }
                    }
                }
#else
                if ((cmnd->base->type & 0xE0) && cmnd->condition.dead == 0) {
                    cslist[i] = cmnd;
                    i++;
                    if (i >= 12) {
                        break;
                    }
                }
#endif

                cmnd = cmnd->cmndSort;
            }

            for (i = 11; i >= 0; i--) {
                cmnd = cslist[i];
                if (cmnd) {
                    sceVu0CopyVector(posE, FZeroVector);
                    posE[2] = 160.0f;
                    tpc = ccCalcTagPosChar(cmnd, hvE, posE, 1);
                    if (tpc == 1) {
                        float d;
#ifndef VERSION_US
                        int a;
#endif
                        int pcnt;

                        sceVu0CopyVector(pos, cmnd->pos);
                        posE[2] = 0.9f * cmnd->base->height;
                        ccCalcTagPos(pos, hvE, posE);
                        if (hvE[0] < 26) {
                            hvE[0] = 26;
                        }
                        else if (hvE[0] > 486) {
                            hvE[0] = 486;
                        }

                        if (hvE[1] < 90) {
                            hvE[1] = 90;
                        }
                        else if (hvE[1] > 436) {
                            hvE[1] = 436;
                        }

                        a = 128;
                        if (cmnd->cmndDist >= 400.0f) {
                            d = cmnd->cmndDist;
                            if (d >= 2200.0f) {
                                a = 16;
                            }
                            else {
                                a = (int)(112.0f * ((2200.0f - d) / 1800.0f));
                                a += 16;
                            }
                        }

                        n0 = cmnd->GetHP() * 50 / cmnd->GetMaxHP();
                        eneLife->SetTexPos(0x54, 0x80, 1);
                        eneLife->SetTexelSize(8, 8);
                        eneLife->SetDrawSize(n0, 6.0f);
#ifdef VERSION_US
                        eneLife->SetDrawPos(hvE[0] - 20, hvE[1]);
#else
                        eneLife->SetDXY(hvE[0] - 20, hvE[1]);
#endif
                        eneLife->SetColor((ulong)0x80408020);
                        eneLife->SetAlpha(a * 4 / 5);
                        eneLife->MakePacket(0, 1);
                        if (n0 != 50) {
                            eneLife->SetDrawSize(50 - n0, 6.0f);
                            eneLife->SetColor(18);
                            eneLife->SetAlpha(a * 4 / 5);
                            eneLife->MakePacket(0, 1);
                        }

                        if (cmnd->base->type & 0x60) {
                            ccEnemyParam* ep = (ccEnemyParam*)cmnd->personality;

                            pcnt = ep->PPcount;
                        }
                        else if (cmnd->base->type & 0x80) {
                            ccBossParam* ep = (ccBossParam*)cmnd->personality;

                            pcnt = ep->PPcount;
                        }

                        if (pcnt && pcnt < 240) {
                            sceVu0CopyVector(posE, FZeroVector);
                            posE[2] = 0.9f * cmnd->base->height;
                            sceVu0CopyVector(pos, cmnd->pos);
                            ccCalcTagPos(pos, hvE, posE);
                            if (hvE[1] < 94) {
                                hvE[1] = 94;
                            }
                            else if (hvE[1] > 436) {
                                hvE[1] = 436;
                            }

                            menuProtect->SetTexPos(0, 0xC0, 1);
                            menuProtect->SetDrawSize(96.0f, 32.0f);
                            menuProtect->SetTexelSize(128, 40);
                            menuProtect->SetColor4(7);
                            menuProtect->SetAlpha4(a);
                            menuProtect->SetDrawPos(hvE[0] - 48, hvE[1] + 8);
                            menuProtect->MakePacket(0, 1);
                        }
                    }
                    else {
                        if (tpc == 0) {
                            sceVu0FVECTOR posP;
                            float rot;

                            sceVu0CopyVector(posP, plw.pw->posP);
                            sceVu0CopyVector(posE, cmnd->posP);
                            rot = ccGetDirc(posP, posE) - activeCamPtr->rot[2];
                            hvE[0] = (int)(256.0f + -384.0f * sinf(rot));
                            hvE[1] = (int)(256.0f + -384.0f * cosf(rot));
                        }

                        if (hvE[0] < 36) {
                            hvE[0] = 36;
                        }
                        else if (hvE[0] > 476) {
                            hvE[0] = 476;
                        }

                        if (hvE[1] < 4) {
                            hvE[1] = 4;
                        }
                        else if (hvE[1] > 336) {
                            hvE[1] = 336;
                        }

#ifdef VERSION_KR
                        font->SetDXY(hvE[0] - 25, hvE[1]);
                        font->MakePacketStr((char*)"ENEMY", 0);
#elif defined(VERSION_PAL)
                        font->SetDXY(hvE[0] - 25, hvE[1]);
                        font->MakePacketStr((char*)LOCALIZED("ENEMY", "ENNEMI", "FEIND", "NEMICO", "ENEMIGO"), 0);
#else
                        font->SetDrawPos(hvE[0] - 25, hvE[1]);
                        font->MakePacketStr((char*)"ENEMY", 0);
#endif
                        eneLife->SetTexPos(0x9A, 0x80, 1);
                        eneLife->SetTexelSize(24, 24);
#ifdef VERSION_KR
                        SetScale(eneLife, 68.0f, 24.0f);
                        eneLife->SetDXY(hvE[0] - 33, hvE[1] - 6);
#elif defined(VERSION_PAL)
                        SetScale(eneLife, LOCALIZED(68.0f, 80.0f, 68.0f, 80.0f, 90.0f), 24.0f);
                        eneLife->SetDXY(hvE[0] - 33, hvE[1] - 6);
#else
                        SetScale(eneLife, 68.0f, 24.0f);
                        eneLife->SetDrawPos(hvE[0] - 33, hvE[1] - 6);
#endif
                        eneLife->SetColor(2);
                        eneLife->SetAlpha(80);
                        eneLife->MakePacket(0, 1);
                    }
                }
            }
        }
#endif
    }

    for (i = 0; i < 12; i++) {
        if (protectCnt[i]) {
            protectCnt[i]--;
            if (!forbid) {
                if (ccCheckTarget(protectChar[i]) && protectChar[i]->condition.dead == 0) {
                    sceVu0IVECTOR hv;
                    sceVu0FVECTOR pos;
#ifndef VERSION_JP
                    sceVu0FVECTOR pos2;
#endif

                    sceVu0CopyVector(pos, FZeroVector);
#ifdef VERSION_JP
                    pos[2] += 200.0f;
                    if (ccCalcTagPosChar(protectChar[i], hv, pos, 0)) {
                        int a;
                        float d;

#else
                    pos[2] = 160.0f;
                    if (ccCalcTagPosChar(protectChar[i], hv, pos, 1) == 1) {
                        int a;
                        float d;

                        sceVu0CopyVector(pos2, protectChar[i]->pos);
                        pos[2] = 0.9f * protectChar[i]->base->height;
                        ccCalcTagPos(pos2, hv, pos);
#endif
                        a = 128;
                        if (protectChar[i]->cmndDist >= 400.0f) {
                            d = protectChar[i]->cmndDist;
                            if (d >= 2200.0f) {
                                a = 16;
                            }
                            else {
                                a = (int)(112.0f * ((2200.0f - d) / 1800.0f));
                                a += 16;
                            }
                        }

#ifndef VERSION_JP
                        if (hv[1] < 94) {
                            hv[1] = 94;
                        }
                        else if (hv[1] > 436) {
                            hv[1] = 436;
                        }

#endif
                        menuProtect->SetTexPos(0x80, 0, 1);
                        menuProtect->SetDrawSize(128.0f, 40.0f);
                        menuProtect->SetTexelSize(128, 40);
                        menuProtect->SetColor(7);
                        menuProtect->SetAlpha(a);
                        menuProtect->SetDrawPos(hv[0] - 64, hv[1] + 8);
                        menuProtect->MakePacket(protect[i], 1);
                    }
                }
                else {
                    protectCnt[i] = 0;
                }
            }
        }
    }

    font = flyFont;
    i = still ? 1 : 0;
    ccCtrlFlyFont(i);

#if defined(VERSION_KR) || defined(VERSION_PAL)
    if (!still) {
        ccDamUprStr::CtrlAll();
        if (compulsionGameOver < 2) {
            ccDamUprStr::DrawAll();
        }
    }

    if (InBattle(game) && !forbid) {
        ccEvent* e = eventMng;
        int st = EvStatusOf(e);
        if (!st && e->bossEntry < 0) {
            n0 = game->inBattleCnt;
            if (n0) {
                if (n0 > 15) {
                    float xs;
                    float xo;

                    if (n0 > 45) {
                        n1 = (60 - n0) * 96 / 15;
                    }
                    else if (n0 > 25) {
                        n1 = 96;
                    }
                    else {
                        n1 = (n0 - 15) * 96 / 10;
                    }

                    if (n0 == 1) {
                        battleCnt = 0;
                    }

                    xs = 0.0f;
                    xo = 0.0f;
                    if (n0 > 45) {
                        xs = 0.5f;
                        for (i = 0; i < n0 - 45; i++) {
                            xs += xs / 2.75f;
                            xo += xs;
                        }
                    }

                    if (game->inBattle == 1) {
                        eneLife->SetColor(2);
                        i = 0;
                    }
                    else if (game->inBattle == 2) {
                        eneLife->SetColor(17);
                        i = 1;
                    }

                    eneLife->SetAlpha(n1);
#ifdef VERSION_KR
                    eneLife->SetTexPos(0, 0xA0, 1);
                    eneLife->SetSize(144, 32);
                    eneLife->SetCenter(-92.0f, -8.0f);
                    eneLife->Scale(1.8f, 2.0f);
                    eneLife->SetPos(256.0f - xo, 176.0f);
                    eneLife->MakePacket(0, 1);
                    eneLife->SetTexPos(0x90, 0xA0, 2);
                    eneLife->SetSize(48, 32);
                    eneLife->SetCenter(52.0f, -8.0f);
                    eneLife->Scale(1.8f, 2.0f);
                    eneLife->SetPos(256.0f - xo, 176.0f);
                    eneLife->MakePacket(i, 1);
#else
#if LANGUAGE == LANGUAGE_ITALIAN
                    eneLife->SetTexPos(0, 0xA0, 1);
                    eneLife->SetSize(battleTextLen, 32);
                    eneLife->SetCenter(battleTextOfs, -8.0f);
                    eneLife->Scale(1.8f, 2.0f);
                    eneLife->SetPos(256.0f - xo, 176.0f);
                    eneLife->MakePacket(0, 1);
                    if (i == 0) {
                        eneLife->SetTexPos(battleStartTexX, 0xA0, 2);
                        eneLife->SetSize(battleStartLen, 32);
                        eneLife->SetCenter(battleStateOfs, -8.0f);
                        eneLife->Scale(1.8f, 2.0f);
                        eneLife->SetPos(256.0f - xo, 176.0f);
                        eneLife->MakePacket(i, 1);
                    }
                    else {
                        eneLife->SetTexPos(battleEndTexX, 0xA0, 2);
                        eneLife->SetSize(battleEndLen, 32);
                        eneLife->SetCenter(battleStateOfs, -8.0f);
                        eneLife->Scale(1.8f, 2.0f);
                        eneLife->SetPos(256.0f - xo, 176.0f);
                        eneLife->MakePacket(i, 1);
                    }
#elif LANGUAGE == LANGUAGE_SPANISH
                    if (i == 0) {
                        eneLife->SetTexPos(0, 0xA0, 1);
                        eneLife->SetSize(battleTextLen, 32);
                        eneLife->SetCenter(battleTextOfs, -8.0f);
                        eneLife->Scale(1.8f, 2.0f);
                        eneLife->SetPos(256.0f - xo, 176.0f);
                        eneLife->MakePacket(0, 1);
                        eneLife->SetTexPos(battleStartTexX, 0xA0, 2);
                        eneLife->SetSize(battleStartLen, 32);
                        eneLife->SetCenter(battleStartOfs, -8.0f);
                        eneLife->Scale(1.8f, 2.0f);
                        eneLife->SetPos(256.0f - xo, 176.0f);
                        eneLife->MakePacket(i, 1);
                    }
                    else {
                        eneLife->SetTexPos(0, 0xA0, 1);
                        eneLife->SetSize(battleEndTextLen, 32);
                        eneLife->SetCenter(battleTextOfs, -8.0f);
                        eneLife->Scale(1.8f, 2.0f);
                        eneLife->SetPos(256.0f - xo, 176.0f);
                        eneLife->MakePacket(0, 1);
                        eneLife->SetTexPos(battleEndTexX, 0xA0, 2);
                        eneLife->SetSize(battleEndLen, 32);
                        eneLife->SetCenter(battleEndOfs, -8.0f);
                        eneLife->Scale(1.8f, 2.0f);
                        eneLife->SetPos(256.0f - xo, 176.0f);
                        eneLife->MakePacket(i, 1);
                    }
#else
                    eneLife->SetTexPos(0, 0xA0, 1);
                    eneLife->SetSize(144, 32);
                    eneLife->SetCenter(-92.0f, -8.0f);
                    eneLife->Scale(1.8f, 2.0f);
                    eneLife->SetPos(256.0f - xo, 176.0f);
                    eneLife->MakePacket(0, 1);
                    eneLife->SetTexPos(0x90, 0xA0, 2);
                    eneLife->SetSize(48, 32);
                    eneLife->SetCenter(52.0f, -8.0f);
                    eneLife->Scale(1.8f, 2.0f);
                    eneLife->SetPos(256.0f - xo, 176.0f);
                    eneLife->MakePacket(i, 1);
#endif
#endif
                    eneLife->SetColor(7);
                    eneLife->SetCenter(0.0f, 0.0f);
                }
            }
            else if (game->inBattle == 1) {
                eneLife->SetColor(2);
                eneLife->SetAlpha(bc);
                eneLife->SetTexPos(0, 0xA0, 1);
#ifdef VERSION_KR
                eneLife->SetSize(192, 32);
                eneLife->SetCenter(-92.0f, -16.0f);
#else
                eneLife->SetSize(LOCALIZED(192, 192, 192, 176, 192), 32);
                eneLife->SetCenter(LOCALIZED(-92.0f, -92.0f, -92.0f, -108.0f, -92.0f), -16.0f);
#endif
                eneLife->Scale(1.0f);
                eneLife->SetPos(128.0f - 256.0f * battleCnt / 48.0f, 16.0f);
                eneLife->MakePacket(0, 1);
                eneLife->SetPos(384.0f - 256.0f * battleCnt / 48.0f, 16.0f);
                eneLife->MakePacket(0, 1);
                eneLife->SetPos(640.0f - 256.0f * battleCnt / 48.0f, 16.0f);
                eneLife->MakePacket(0, 1);
                eneLife->SetColor(7);
                eneLife->SetCenter(0.0f, 0.0f);
            }
        }
    }
#else
#ifdef VERSION_US
    if (!still) {
        ccDamUprStr::CtrlAll();
        if (!compulsionGameOver) {
            ccDamUprStr::DrawAll();
        }
    }
#endif

    if (InBattle(game) && !forbid && !eventMng->status && eventMng->bossEntry < 0) {
        n0 = game->inBattleCnt;
        if (n0) {
            if (n0 > 15) {
                float xs;
                float xo;

                if (n0 > 45) {
                    n1 = (60 - n0) * 96 / 15;
                }
                else if (n0 > 25) {
                    n1 = 96;
                }
                else {
                    n1 = (n0 - 15) * 96 / 10;
                }

                if (n0 == 1) {
                    battleCnt = 0;
                }

                xs = 0.0f;
                xo = 0.0f;
                if (n0 > 45) {
                    xs = 0.5f;
                    for (i = 0; i < n0 - 45; i++) {
                        xs += xs / 2.75f;
                        xo += xs;
                    }
                }

                if (game->inBattle == 1) {
                    eneLife->SetColor(2);
                    i = 0;
                }
                else if (game->inBattle == 2) {
                    eneLife->SetColor(17);
                    i = 1;
                }

                eneLife->SetAlpha(n1);
#ifdef VERSION_JP
                eneLife->SetTexPos(0xA8, 0xA0, 1);
                eneLife->SetSize(80, 16);
                eneLife->SetCenter(-56.0f, -8.0f);
                eneLife->Scale(2.0f);
#else
                eneLife->SetTexPos(0, 0xA0, 1);
                eneLife->SetSize(144, 32);
                eneLife->SetCenter(-92.0f, -8.0f);
                eneLife->Scale(1.8f, 2.0f);
#endif
                eneLife->SetPos(256.0f - xo, 176.0f);
                eneLife->MakePacket(0, 1);
#ifdef VERSION_JP
                eneLife->SetTexPos(0xA8, 0xB0, 2);
                eneLife->SetSize(32, 16);
                eneLife->SetCenter(24.0f, -8.0f);
                eneLife->Scale(2.0f);
#else
                eneLife->SetTexPos(0x90, 0xA0, 2);
                eneLife->SetSize(48, 32);
                eneLife->SetCenter(52.0f, -8.0f);
                eneLife->Scale(1.8f, 2.0f);
#endif
                eneLife->SetPos(256.0f - xo, 176.0f);
#ifdef VERSION_JP
                eneLife->MakePacket(i, 1);
                eneLife->SetTexPos(0, 0xA0, 1);
                eneLife->SetSize(56, 32);
                eneLife->SetCenter(-56.0f, -16.0f);
                eneLife->Scale(2.0f);
                eneLife->SetPos(256.0f + xo, 240.0f);
                eneLife->MakePacket(0, 1);
                eneLife->SetTexPos(0x38, 0xA0, 2);
                eneLife->SetSize(56, 32);
                eneLife->SetCenter(0.0f, -16.0f);
                eneLife->Scale(2.0f);
                eneLife->SetPos(256.0f + xo, 240.0f);
#endif
                eneLife->MakePacket(i, 1);
                eneLife->SetColor(7);
                eneLife->SetCenter(0.0f, 0.0f);
            }
        }
        else if (game->inBattle == 1) {
            eneLife->SetColor(2);
            eneLife->SetAlpha(bc);
#ifdef VERSION_JP
            eneLife->SetTexPos(0xA8, 0xA0, 1);
            eneLife->SetSize(80, 16);
            eneLife->SetCenter(-40.0f, -8.0f);
            eneLife->Scale(2.0f);
#else
            eneLife->SetTexPos(0, 0xA0, 1);
            eneLife->SetSize(192, 32);
            eneLife->SetCenter(-92.0f, -16.0f);
            eneLife->Scale(1.0f);
#endif
            eneLife->SetPos(128.0f - 256.0f * battleCnt / 48.0f, 16.0f);
            eneLife->MakePacket(0, 1);
            eneLife->SetPos(384.0f - 256.0f * battleCnt / 48.0f, 16.0f);
            eneLife->MakePacket(0, 1);
            eneLife->SetPos(640.0f - 256.0f * battleCnt / 48.0f, 16.0f);
            eneLife->MakePacket(0, 1);
            eneLife->SetColor(7);
            eneLife->SetCenter(0.0f, 0.0f);
        }
    }
#endif

    if (CheckMenuType() == -1 && !game->area && !forbid) {
        n1 = 0;
        for (i = 0; i < 512; i++) {
#if defined(VERSION_KR) || defined(VERSION_PAL)
            {
                char m = saveData->mailList[i];
                if (m == 1 || m == 2) {
                    n1++;
                    break;
                }
            }
#else
            if (saveData->mailList[i] == 1 || saveData->mailList[i] == 2) {
                n1++;
                break;
            }
#endif
        }

        if (n1) {
            if (mailCnt) {
                mailCnt--;
                if (!mailCnt) {
                    ccSeOn(3);
                }
            }

            if (!mailCnt) {
                int a;

                menuWindow->SetType(1);
                menuWindow->SetColor(5);
#ifdef VERSION_KR
                a = ccSys->count % 40;
                if (a > 15) {
                    if (a <= 25) {
                        a = 15;
                    }
                    else {
                        a = 40 - a;
                    }
                }
#else
                a = ccSys->count % 30;
                if (a >= 15) {
                    a = 30 - a;
                }
#endif

                a = a * 96 / 15 + 32;
                menuWindow->SetAlpha(a);
                menuWindow->SetDrawSize(14.0f, 16.0f);
#if defined(VERSION_KR) || defined(VERSION_PAL)
                menuWindow->SetDXY(16.0f, 16.0f);
#else
                menuWindow->SetPos(16.0f, 16.0f);
#endif
                menuWindow->MakePacket(30, 1);
                menuWindow->MakePacket(31, 1);
                nameKanji->SetColor(5);
                nameKanji->SetAlpha(a);
#if defined(VERSION_KR) || defined(VERSION_PAL)
                nameKanji->SetDXY(44.0f, 16.0f);
#else
                nameKanji->SetPos(44.0f, 16.0f);
#endif
                nameKanji->MakePacket(6, 1);
#ifdef VERSION_KR
                nameKanji->SetDXY(160.0f, 16.0f);
#elif defined(VERSION_PAL)
                nameKanji->SetDXY(164.0f, 16.0f);
#elif defined(VERSION_US)
                nameKanji->SetPos(164.0f, 16.0f);
#endif
                nameKanji->MakePacket(7, 1);
            }
        }
    }

    ccMsg->Disp();
    menuFade->SendPacket();
    menuKanjiPr->SendPacket();
    nameKanjiPr->SendPacket();
    menuFont->SendPacket();
    menuWindowPr->SendPacket();
    menuKanji->SendPacket();
    nameKanji->SendPacket();
    for (i = 0; i < 8; i++) {
#ifdef VERSION_JP
        settingKanji[i]->SendPacket();
#else
        if (settingKanjiSend[i]) {
            settingKanji[i]->SendPacket();
        }

        settingKanjiSend[i] = 1;
#endif
    }

    itemIcon->SendPacket();
    menuWindowA->SendPacket();
    for (i = 0; i < 3; i++) {
        if (ccPartyManager.memberChar[i]) {
            menuFace[i]->SendPacket();
        }
    }

    menuFace[3]->SendPacket();
    menuWindow->SendPacket();
    targetCursol->SendPacket();
    conIcon->SendPacket();
    menuMask->SendPacket();
    menuDrain->SendPacket();
    menuBg->SendPacket();
    i = still ? 1 : 0;
    ccChat->Disp(i);
    flyFont->SendPacket();
    menuProtect->SendPacket();
    eneLife->SendPacket();
    menuIcon->Trans();
    menuWin->Trans();
    if (interNoiz) {
        if (interNoiz == 2) {
            menuNoiz->SetNoiz(12, 12, 12);
            interNoiz = 0;
        }

#ifdef VERSION_JP
        else if (!game->area && game->town == 4) {
            if (!(ccSys->count & 0xF)) {
                int r;

                r = NoizRand();
                menuNoiz->SetNoiz(r, 255, NoizRand());
            }
        }
#elif defined(VERSION_US)
        else if (interNoiz == 3 && !game->area && game->town == 4) {
            if (!(ccSys->count & 0xF)) {
                int r;

                r = NoizRand();
                menuNoiz->SetNoiz(r, 255, NoizRand());
            }
        }
#else
        else if (interNoiz == 3) {
            if (!(ccSys->count & 0x3F) && (!(ccSys->count & 0x7F) || (rand() & 1))) {
                int r;
                int g;

                r = rand() % 10 + 10;
                g = rand() % 10 + 15;
                menuNoiz->SetNoiz(r, g, NoizRand());
            }
        }
        else if (interNoiz == 4) {
            if (!(ccSys->count & 0xF)) {
                menuNoiz->SetNoiz(255, 255, 255);
            }
        }
        else if (interNoiz == 5) {
            if (!(ccSys->count & 0x1F)) {
                if (!(ccSys->count & 0x5F) || !(rand() & 3)) {
                    int r;
                    int g;

                    r = rand() % 10 + 10;
                    g = rand() % 10 + 15;
                    menuNoiz->SetNoiz(r, g, NoizRand());
                }
                else {
                    menuNoiz->SetNoiz(255, 255, 255);
                }

                cameraShake(2, 1, 30, 2);
            }

            if (!(ccSys->count & 7)) {
                ccSeOn(0x102);
            }
        }
#endif
        else if (pgRideFlag || (!menuStatus && CheckMenuType() == -1 && !forbid && !eventMng->status)) {
            if (!(ccSys->count & 0x3F) && !(rand() & 3)) {
#if defined(VERSION_KR) || defined(VERSION_PAL)
                int a = rand() % 9 + 4;
#else
                a = rand() % 9 + 4;
#endif
                menuNoiz->SetNoiz(a, a, a);
            }
        }

#ifdef VERSION_JP
        else if (menu != 64) {
            menuNoiz->SetNoiz(0, 0, 0);
        }
#else
        else if (menu != 66 && menu != 62) {
            menuNoiz->SetNoiz(0, 0, 0);
        }
#endif
    }

    menuNoiz->Draw();
    font = fontDef;
}

#ifdef VERSION_US
void ccMenuCtrl::SetPanelBure(int id, short bure)
{
    if (id >= 0 && id < 3) {
        panelBure[id] = bure;
    }

    panelFlash[id] = 4;
}
#elif defined(VERSION_KR) || defined(VERSION_PAL)
#pragma inline_depth(8)

void ccMenuCtrl::SetPanelBure(int id, short bure)
{
    if (id >= 0 && id < 3) {
        panelBure[id] = bure;
    }

    panelFlash[id] = 4;
}
#endif

// Menus with their own display routine
void ccMenuCtrl::ExceptionDisp()
{
    switch (menu) {
    case 3:
        ChatMenuDisp();
        break;
#ifdef VERSION_JP
    case 70:
#else
    case 72:
#endif
        SkillMenuDisp();
        break;
    case 4:
        SkillMenuDisp();
        break;
    case 5:
        ItemMenuDisp();
        break;
    case 6:
        ImportantItemMenuDisp();
        break;
    case 7:
        ThrowItemMenuDisp();
        break;
#ifdef VERSION_JP
    case 28:
#else
    case 30:
#endif
        ItemMenuDisp();
        break;
#ifdef VERSION_JP
    case 29:
#else
    case 31:
#endif
        ItemStatusMenuDisp();
        break;
    case 8:
        StatusMenuDisp();
        break;
#ifdef VERSION_JP
    case 61:
#else
    case 63:
#endif
        EquipmentMenuDisp();
        break;
#ifdef VERSION_JP
    case 62:
#else
    case 64:
#endif
        EquipStatusMenuDisp();
        break;
    case 15:
        ScreenMenuDisp();
        break;
    case 13:
        ControllerMenuDisp();
        break;
    case 14:
        VibrationMenuDisp();
        break;
    case 18:
        DataDrainDemoMenuDisp();
        break;
#ifndef VERSION_JP
    case 19:
        VoiceMenuDisp();
        break;
    case 20:
        StrwinMenuDisp();
        break;
#endif
    case 16:
        SoundMenuDisp();
        break;
#ifdef VERSION_JP
    case 46:
    case 47:
#else
    case 48:
    case 49:
#endif
        TradeMenuDisp();
        break;
#ifdef VERSION_JP
    case 48:
#else
    case 50:
#endif
        PresentMenuDisp();
        break;
#ifdef VERSION_JP
    case 49:
#else
    case 51:
#endif
        SellMenuDisp();
        break;
#ifdef VERSION_JP
    case 50:
#else
    case 52:
#endif
        BuyMenuDisp();
        break;
#ifdef VERSION_JP
    case 51:
#else
    case 53:
#endif
        RecordMenuDisp();
        break;
#ifdef VERSION_JP
    case 52:
#else
    case 54:
#endif
        ItemDepositMenuDisp();
        break;
#ifdef VERSION_JP
    case 53:
#else
    case 55:
#endif
        ItemDrawMenuDisp();
        break;
#ifdef VERSION_JP
    case 39:
#else
    case 41:
#endif
        FountainMenuDisp2();
        break;
#ifdef VERSION_JP
    case 40:
#else
    case 42:
#endif
        FountainMenuDisp3();
        break;
#ifdef VERSION_JP
    case 54:
#else
    case 56:
#endif
        BreedingMenuDisp();
        break;
#ifdef VERSION_JP
    case 44:
#else
    case 46:
#endif
        InuMenuDisp();
        break;
#ifdef VERSION_JP
    case 55:
#else
    case 57:
#endif
        GtNewMenuDisp();
        break;
#ifdef VERSION_JP
    case 56:
#else
    case 58:
#endif
        GtNewMenuDisp();
        break;
#ifdef VERSION_JP
    case 57:
#else
    case 59:
#endif
        GtListMenuDisp();
        break;
#ifdef VERSION_JP
    case 58:
#else
    case 60:
#endif
        GtRecordMenuDisp();
        break;
#ifdef VERSION_JP
    case 59:
#else
    case 61:
#endif
        GtTownMenuDisp();
        break;
#ifdef VERSION_JP
    case 60:
#else
    case 62:
#endif
        GtHackMenuDisp();
        break;
#ifdef VERSION_JP
    case 66:
#else
    case 68:
#endif
        PartyInMenuDisp();
        break;
#ifdef VERSION_JP
    case 75:
#else
    case 77:
#endif
        PartyInMenuDisp();
        break;
#ifdef VERSION_JP
    case 77:
#else
    case 79:
#endif
        GtNewMenuDisp();
        break;
#ifdef VERSION_JP
    case 79:
#else
    case 81:
#endif
        SkillMenuDisp();
        break;
#ifdef VERSION_JP
    case 81:
#else
    case 83:
#endif
        ChatMenuDisp();
#ifdef VERSION_US
        break;
    case 87:
        GtNewMenuDisp();
#elif defined(VERSION_KR) || defined(VERSION_PAL)
        break;
    case 87:
        GtNewMenuDisp();
        break;
    case 88:
        PgRaceMenuDisp();
        break;
    case 89:
        PgRaceRankMenuDisp();
        break;
    case 91:
        ItemListMenuDisp();
#endif
        break;
    }
}

// Five icons per row, growing upwards
void ccMenuCtrl::ConditionIconDisp(ccChar* cmnd, float x, float y, int a)
{
    int n0;
    int n1;
    ccCondition* con;
    ccBattleAbility* bta;
    ccAttribute* atr;
    ccSpcParam* sprm;
    ccEnemyParam* eprm;
    ccBossParam* bprm;
    int i;

    conIcon->SetTexPos(0, 0, 4);
#if defined(VERSION_KR) || defined(VERSION_PAL)
    conIcon->SetDrawSize(WIN_ICON_XS, WIN_ICON_YS);
#else
    conIcon->SetDrawSize(32.0f, 32.0f);
#endif
    conIcon->SetTexelSize(32, 32);
    conIcon->SetColor(7);
    conIcon->SetAlpha(a);
    n1 = 0;
    GetCondition(cmnd, con);
    bta = 0;
    atr = 0;

    n0 = cmnd->base->type;
    if (n0 & 7) {
        sprm = (ccSpcParam*)cmnd->GetPersonality();
        bta = &sprm->temp.battleAbility;
        atr = &sprm->temp.attribute;
    }
    else if (n0 & 0x60) {
        eprm = (ccEnemyParam*)cmnd->GetPersonality();
        bta = &eprm->temp.battleAbility;
        atr = &eprm->temp.attribute;
    }
    else if (n0 & 0x80) {
        bprm = (ccBossParam*)cmnd->GetPersonality();
        bta = &bprm->temp.battleAbility;
        atr = &bprm->temp.attribute;
    }

    for (i = 0; i < CONDITION_ICON_COUNT; i++) {
        n0 = IconNo(i, con, bta, atr);
        if (n0 != -1) {
#if defined(VERSION_KR) || defined(VERSION_PAL)
            conIcon->SetPos(x + WIN_ICON_XS * (n1 % 5), y + (n1 / 5) * -32);
#else
            conIcon->SetPos(x + (n1 % 5) * 32, y + (n1 / 5) * -32);
#endif
            conIcon->MakePacket(n0, 1);
            n1++;
        }
    }
}

#ifndef VERSION_PAL
static inline int NameLength(int id)
{
    return ccKanjiStrlen(saveData->GetSpcParam(id)->base.name);
}
#endif

#if defined(VERSION_US) || defined(VERSION_JP)
static inline int Digits(int v)
{
    if (v > 999) {
        return 4;
    }
    else if (v > 99) {
        return 3;
    }

    return 2;
}

#pragma opt_lifetimes on
#endif

// fcol tints the portrait. When present, fcol2 offsets the panel colors.
#ifdef VERSION_JP
void ccMenuCtrl::FacePanelDisp(float x, float y, int a, int cnum, int id, int hp, int mhp, int sp, int msp, int fcol)
#else
void ccMenuCtrl::FacePanelDisp(float x, float y, int a, int cnum, int id, int hp, int mhp, int sp, int msp, int fcol, int fcol2)
#endif
{
    int n0;
    float hsx;

    menuWindow->SetColor(7);
    menuWindow->SetAlpha(a);
#ifdef VERSION_JP
    menuWindowPr->SetColor(7);
#else
    menuWindowPr->SetColor((ulong)(unsigned int)(fcol2 + 0x80808080));
#endif
    menuWindowPr->SetAlpha(a);
#ifdef VERSION_PAL
    n0 = ccKanjiStrlen(saveData->GetSpcParam(id)->base.name);
#else
    n0 = NameLength(id);
#endif
    nameKanjiPr->SetColor(7);
    nameKanjiPr->SetAlpha(a);
#if defined(VERSION_JP) || defined(VERSION_KR)
    nameKanjiPr->SetPos(50.0f + x, 5.0f + y);
#else
    nameKanjiPr->SetPos(50.0f + x, 6.0f + y);
#endif
    nameKanjiPr->MakePacket(cnum + 2, 1);
    menuWindowPr->SetPos(x, y);
    menuWindowPr->DispTarget(n0, 1);
    hsx = 74.0f + x;
    menuWindowPr->SetTexPos(0x44, 0x80, 2);
    menuWindowPr->SetTexelSize(8, 16);
    menuWindowPr->SetDrawSize(8.0f, 25.0f);
    menuWindowPr->OnCtrl(0x20);
    menuWindowPr->SetPos(hsx, 6.0f + (24.0f + y));
    menuWindowPr->MakePacket(1, 1);
    menuWindowPr->SetPos(10.0f + hsx, 6.0f + (52.0f + y));
    menuWindowPr->MakePacket(1, 1);
    menuWindowPr->OffCtrl(0x20);
    menuWindowPr->SetDrawSize(80.0f, 25.0f);
    menuWindowPr->SetPos(8.0f + hsx, 6.0f + (24.0f + y));
    menuWindowPr->MakePacket(0, 1);
    menuWindowPr->SetDrawSize(60.0f, 25.0f);
    menuWindowPr->SetPos(8.0f + (10.0f + hsx), 6.0f + (52.0f + y));
    menuWindowPr->MakePacket(0, 1);
    menuWindowPr->SetDrawSize(8.0f, 25.0f);
    menuWindowPr->SetPos(80.0f + (8.0f + hsx), 6.0f + (24.0f + y));
    menuWindowPr->MakePacket(1, 1);
    menuWindowPr->SetPos(60.0f + (8.0f + (10.0f + hsx)), 6.0f + (52.0f + y));
    menuWindowPr->MakePacket(1, 1);
    menuWindowPr->SetTexPos(0, 0x80, 1);
    menuWindowPr->SetDrawSize(84.0f, 16.0f);
    menuWindowPr->SetTexelSize(84, 16);
    menuWindowPr->SetPos(6.0f + hsx, 24.0f + y);
    menuWindowPr->MakePacket(0, 1);
    menuWindowPr->SetPos(6.0f + hsx, 52.0f + y);
    menuWindowPr->MakePacket(1, 1);
    menuWindowPr->SetTexPos(0x54, 0x80, 1);
    menuWindowPr->SetTexelSize(8, 8);
    n0 = hp * 56 / mhp;
    menuWindowPr->SetDrawSize(n0, 8.0f);
    menuWindowPr->SetPos(84.0f + (6.0f + hsx) - 56.0f - 2.0f, 4.0f + (24.0f + y));
#ifdef VERSION_JP
    menuWindowPr->SetColor((ulong)(unsigned int)(0x80508030));
#else
    menuWindowPr->SetColor((ulong)(unsigned int)(fcol2 + 0x80508030));
#endif
    menuWindowPr->SetAlpha(a);
    menuWindowPr->MakePacket(0, 1);
    if (n0 < 56) {
        menuWindowPr->SetDrawSize(56 - n0, 8.0f);
        menuWindowPr->SetColor(18);
        menuWindowPr->SetAlpha(a);
        menuWindowPr->MakePacket(0, 1);
    }

    n0 = sp * 56 / msp;
    menuWindowPr->SetDrawSize(n0, 8.0f);
    menuWindowPr->SetPos(84.0f + (6.0f + hsx) - 56.0f - 2.0f, 4.0f + (52.0f + y));
#ifdef VERSION_JP
    menuWindowPr->SetColor((ulong)(unsigned int)(0x80805030));
#else
    menuWindowPr->SetColor((ulong)(unsigned int)(fcol2 + 0x80805030));
#endif
    menuWindowPr->SetAlpha(a);
    menuWindowPr->MakePacket(0, 1);
    if (n0 < 56) {
        menuWindowPr->SetDrawSize(56 - n0, 8.0f);
        menuWindowPr->SetColor(18);
        menuWindowPr->SetAlpha(a);
        menuWindowPr->MakePacket(0, 1);
    }

    menuWindowPr->SetColor(7);
    font->SetType(2);
    font->SetColor(ccGetNowMaxColor(hp, mhp));
    font->SetAlpha(a);
#if defined(VERSION_KR) || defined(VERSION_PAL)
    if (mhp > 999) {
        n0 = 4;
    }
    else if (mhp > 99) {
        n0 = 3;
    }
    else {
        n0 = 2;
    }
#else
    n0 = Digits(mhp);
#endif
    font->ccSprite::SetPos(16.0f + (6.0f + hsx) - 10.0f * (n0 - 2), 38.0f + y);
    font->MakeNum(0, n0, hp);
#if defined(VERSION_KR) || defined(VERSION_PAL)
    font->MakePacketStr("/", 0);
#else
    font->MakePacketStr((char*)"/", 0);
#endif
    font->MakeNum(0, n0, mhp);
    font->SetColor(ccGetNowMaxColor(sp, msp));
    font->SetAlpha(a);
#if defined(VERSION_KR) || defined(VERSION_PAL)
    if (msp > 999) {
        n0 = 4;
    }
    else if (msp > 99) {
        n0 = 3;
    }
    else {
        n0 = 2;
    }
#else
    n0 = Digits(msp);
#endif
    font->ccSprite::SetPos(16.0f + (6.0f + hsx) - 10.0f * (n0 - 2), 66.0f + y);
    font->MakeNum(0, n0, sp);
#if defined(VERSION_KR) || defined(VERSION_PAL)
    font->MakePacketStr("/", 0);
#else
    font->MakePacketStr((char*)"/", 0);
#endif
    font->MakeNum(0, n0, msp);
#ifdef VERSION_JP
    menuFace[cnum]->SetColor((ulong)fcol);
#else
    menuFace[cnum]->SetColor((ulong)(fcol + fcol2));
#endif
    menuFace[cnum]->SetAlpha(a);
    menuFace[cnum]->SetPos(x, y);
    menuFace[cnum]->SetTexelSize(96, 96);
    menuFace[cnum]->SetDrawSize(96.0f, 96.0f);
    menuFace[cnum]->MakePacket(0, 1);
}

#if defined(VERSION_US) || defined(VERSION_JP)
#pragma opt_lifetimes reset
#endif
// Class, level, EXP and GP; wf draws the frame
void ccMenuCtrl::LevelDisp(float x, float y, int cnum, int wf)
{
    ccSpcParam* p;
    ccCharBaseParam* b;
    char str[177];
    int clm;
    int n;
    p = ccGetCharParam(cnum);
    b = &p->base;

    font->SetType(1);
    font->SetColor(7);
    font->SetAlpha(alpha);
    font->ctrl |= 0x10;

    strcpy(str, statusMenuStr[0]);
    ccKanjiStrcat(str, ccKanjiStrSeparate(statusClassStr, p->job), MENU_TEXT_COLUMNS);
    settingKanji[0]->Extract(str);
    settingKanji[0]->SetClm(MENU_TEXT_COLUMNS, 0, 0, 1);
    settingKanji[0]->SetColor(7);
    settingKanji[0]->SetAlpha(kanjiAlpha);

    if (wf) {
        menuWindow->SetPos(x, y);
#ifdef VERSION_PAL
        menuWindow->DispSquare(LOCALIZED(11, 11, 11, 11, 12), 3, 0);
#else
        menuWindow->DispSquare(11, 3, 0);
#endif
    }

    x += 10.0f;
    y += 8.0f;

    settingKanji[0]->SetPos(x, y);
    settingKanji[0]->MakePacket(0, 1);
    font->ccSprite::SetPos(52.0f + x, y);
    if (b->level >= 10) {
        clm = 2;
    }
    else {
        clm = 1;
    }
    font->MakeNum(0, clm, b->level);

    y += 17.0f;
    settingKanji[0]->SetPos(x, y);
    settingKanji[0]->MakePacket(1, 1);
    font->ccSprite::SetPos(52.0f + x, y);
    if (b->exp >= 100) {
        clm = 3;
    }
    else if (b->exp >= 10) {
        clm = 2;
    }
    else {
        clm = 1;
    }
    font->MakeNum(0, clm, b->exp);
    font->MakePacketStr((char*)"/1000", 0);

    y += 17.0f;
    settingKanji[0]->SetPos(x, y);
    settingKanji[0]->MakePacket(2, 1);
    font->ccSprite::SetPos(52.0f + x, y);
    n = b->gold;
    clm = 1;
    while (n) {
        n /= 10;
        if (n) {
            clm++;
        }
    }
    font->MakeNum(0, clm, b->gold);
#ifdef VERSION_PAL
    font->MakePacketStr((char*)LOCALIZED("GP", "PO", "GM", "MO", "PO"), 0);
#else
    font->MakePacketStr((char*)"GP", 0);
#endif

    y += 17.0f;
    settingKanji[0]->SetPos(x, y);
    settingKanji[0]->MakePacket(3, 1);

#if defined(VERSION_JP) || defined(VERSION_KR)
    settingKanji[0]->SetPos(52.0f + x, y);
#else
    settingKanji[0]->SetPos(56.0f + x, y);
#endif

    settingKanji[0]->MakePacket(4, 1);
}

// Tinted against the second set when given
void ccMenuCtrl::ParameterDisp(float x, float y, ccBattleAbility* btr, ccBattleAbility* bto, ccAttribute* atr, ccAttribute* ato, ccTolerance* tor, ccTolerance* too)
{
    int i;
    float xb;
    float yb;
    char str[177];
    if (!bto) {
        bto = btr;
    }
    if (!ato) {
        ato = atr;
    }
    if (!too) {
        too = tor;
    }

#if defined(VERSION_KR) || defined(VERSION_PAL)
    xb = 10.0f + x;
    x = xb;
#else
    x = 10.0f + x;
#endif
    yb = 18.0f + y;

    strcpy(str, statusMenuStr[1]);
    settingKanji[1]->Extract(str);
    settingKanji[1]->SetColor(17);
    settingKanji[1]->SetAlpha(kanjiAlpha);

    settingKanji[1]->SetClm(MENU_TEXT_COLUMNS, 0, 0, 1);
    settingKanji[1]->SetPos(x, y);
#ifdef VERSION_PAL
    settingKanji[1]->MakePacket(0, 1);
    settingKanji[1]->SetPos(80.0f + (46.0f + x) + paramClmOfs, y);
    settingKanji[1]->MakePacket(1, 1);
    settingKanji[1]->SetPos(84.0f + (46.0f + (80.0f + (46.0f + x) + paramClmOfs)) + paramMagicNumOfs, y);
    settingKanji[1]->MakePacket(6, 1);
#elif defined(VERSION_US)
    settingKanji[1]->MakePacket(0, 1);
    settingKanji[1]->SetPos(80.0f + (46.0f + x), y);
    settingKanji[1]->MakePacket(1, 1);
    settingKanji[1]->SetPos(84.0f + (46.0f + (80.0f + (46.0f + x))), y);
    settingKanji[1]->MakePacket(6, 1);
#else
    settingKanji[1]->MakePacket(2, 1);
#endif

    settingKanji[1]->SetColor(7);
    settingKanji[1]->SetAlpha(kanjiAlpha);

#ifdef VERSION_JP
    settingKanji[1]->SetClm(2, 0, 0, 4);
    settingKanji[1]->SetPos(x, yb);
    settingKanji[1]->MakePacket(0, 1);

    x += 28.0f;
#elif defined(VERSION_KR)
    settingKanji[1]->SetClm(2, 0, 0, 4);
    y = yb;
    settingKanji[1]->SetPos(x, y);
    settingKanji[1]->MakePacket(0, 1);

    x += 28.0f;
#elif defined(VERSION_PAL)
    y = yb;
#endif

    for (i = 0; i < 4; i++) {
#ifdef VERSION_JP
        settingKanji[1]->SetPos(x, yb + 17.0f * i);
        settingKanji[1]->MakePacket(i + 4, 1);
#elif defined(VERSION_KR)
        settingKanji[1]->SetPos(x, y + 17.0f * i);
        settingKanji[1]->MakePacket(i + 4, 1);
#elif defined(VERSION_PAL)
        settingKanji[1]->SetPos(x - 1.0f, y + 17.0f * i + paramNameOfs);
        settingKanji[1]->MakePacket(i + 2, 1);
#else
        settingKanji[1]->SetPos(x - 1.0f, yb + 17.0f * i);
        settingKanji[1]->MakePacket(i + 2, 1);
#endif
    }

#ifdef VERSION_PAL
    x += 48.0f;
    x += paramNumOfs;
#elif defined(VERSION_US)
    x += 48.0f;
#else
    x += 20.0f;
#endif
    font->SetAlpha(alpha);
    font->SetColor(ccGetParamColor(btr->pAtk, bto->pAtk));
    font->ccSprite::SetPos(x, yb);
#ifdef VERSION_US
    font->MakeSignedNum(3, btr->pAtk / 10);
#else
    i = btr->pAtk;
    if (i < 0) {
        i -= 9;
    }
    font->MakeSignedNum(3, i / 10);
#endif
    font->SetColor(ccGetParamColor(btr->pDef, bto->pDef));
    font->ccSprite::SetPos(x, 17.0f + yb);
#ifdef VERSION_US
    font->MakeSignedNum(3, btr->pDef / 10);
#else
    i = btr->pDef;
    if (i < 0) {
        i -= 9;
    }
    font->MakeSignedNum(3, i / 10);
#endif
    font->SetColor(ccGetParamColor(btr->pHit, bto->pHit));
    font->ccSprite::SetPos(x, 34.0f + yb);
#ifdef VERSION_US
    font->MakeSignedNum(3, btr->pHit / 10);
#else
    i = btr->pHit;
    if (i < 0) {
        i -= 9;
    }
    font->MakeSignedNum(3, i / 10);
#endif
    font->SetColor(ccGetParamColor(btr->pEva, bto->pEva));
    font->ccSprite::SetPos(x, 51.0f + yb);
#ifdef VERSION_PAL
    i = btr->pEva;
    if (i < 0) {
        i -= 9;
    }
    font->MakeSignedNum(3, i / 10);

    x -= paramNumOfs;
    x += 78.0f + paramClmOfs;

    y = yb;
#elif defined(VERSION_US)
    font->MakeSignedNum(3, btr->pEva / 10);

    x += 78.0f;
#else
    i = btr->pEva;
    if (i < 0) {
        i -= 9;
    }
    font->MakeSignedNum(3, i / 10);

    x += 80.0f;

#ifdef VERSION_JP
    settingKanji[1]->SetPos(x, yb);
#else
    y = yb;
    settingKanji[1]->SetPos(x, y);
#endif
    settingKanji[1]->MakePacket(1, 1);

    x += 28.0f;
#endif

    for (i = 0; i < 4; i++) {
#ifdef VERSION_JP
        settingKanji[1]->SetPos(x, yb + 17.0f * i);
        settingKanji[1]->MakePacket(i + 4, 1);
#elif defined(VERSION_KR)
        settingKanji[1]->SetPos(x, y + 17.0f * i);
        settingKanji[1]->MakePacket(i + 4, 1);
#elif defined(VERSION_PAL)
        settingKanji[1]->SetPos(x - 1.0f, y + 17.0f * i + paramNameOfs);
        settingKanji[1]->MakePacket(i + 2, 1);
#else
        settingKanji[1]->SetPos(x - 1.0f, yb + 17.0f * i);
        settingKanji[1]->MakePacket(i + 2, 1);
#endif
    }

#ifdef VERSION_PAL
    x += 48.0f;
    x += paramNumOfs;
#elif defined(VERSION_US)
    x += 48.0f;
#else
    x += 20.0f;
#endif
    font->SetColor(ccGetParamColor(btr->mAtk, bto->mAtk));
    font->ccSprite::SetPos(x, yb);
#ifdef VERSION_US
    font->MakeSignedNum(3, btr->mAtk / 10);
#else
    i = btr->mAtk;
    if (i < 0) {
        i -= 9;
    }
    font->MakeSignedNum(3, i / 10);
#endif
    font->SetColor(ccGetParamColor(btr->mDef, bto->mDef));
    font->ccSprite::SetPos(x, 17.0f + yb);
#ifdef VERSION_US
    font->MakeSignedNum(3, btr->mDef / 10);
#else
    i = btr->mDef;
    if (i < 0) {
        i -= 9;
    }
    font->MakeSignedNum(3, i / 10);
#endif
    font->SetColor(ccGetParamColor(btr->mHit, bto->mHit));
    font->ccSprite::SetPos(x, 34.0f + yb);
#ifdef VERSION_US
    font->MakeSignedNum(3, btr->mHit / 10);
#else
    i = btr->mHit;
    if (i < 0) {
        i -= 9;
    }
    font->MakeSignedNum(3, i / 10);
#endif
    font->SetColor(ccGetParamColor(btr->mEva, bto->mEva));
    font->ccSprite::SetPos(x, 51.0f + yb);
#ifdef VERSION_PAL
    i = btr->mEva;
    if (i < 0) {
        i -= 9;
    }
    font->MakeSignedNum(3, i / 10);

    x -= paramNumOfs;
    x += 82.0f + paramMagicNumOfs;
#elif defined(VERSION_US)
    font->MakeSignedNum(3, btr->mEva / 10);

    x += 82.0f;
#else
    i = btr->mEva;
    if (i < 0) {
        i -= 9;
    }
    font->MakeSignedNum(3, i / 10);

    x += 84.0f;
#endif

    itemIcon->SetTexPos(0, 320, 9);
    itemIcon->SetSize(14, 16);

    itemIcon->SetPos(x, yb);
    itemIcon->MakePacket(0, 1);
    itemIcon->SetPos(x, 17.0f + yb);
    itemIcon->MakePacket(1, 1);
    itemIcon->SetPos(x, 34.0f + yb);
    itemIcon->MakePacket(2, 1);
    itemIcon->SetPos(x, 51.0f + yb);
    itemIcon->MakePacket(3, 1);

#ifdef VERSION_PAL
    x += 8.0f;
    x += paramAtrNumOfs;
#elif defined(VERSION_US)
    x += 8.0f;
#else
    x += 10.0f;
#endif
    font->SetColor(ccGetParamColor(atr->soil, ato->soil));
    font->ccSprite::SetPos(x, yb);
#ifdef VERSION_US
    font->MakeSignedNum(3, atr->soil / 10);
#else
    i = atr->soil;
    if (i < 0) {
        i -= 9;
    }
    font->MakeSignedNum(3, i / 10);
#endif
    font->SetColor(ccGetParamColor(atr->water, ato->water));
    font->ccSprite::SetPos(x, 17.0f + yb);
#ifdef VERSION_US
    font->MakeSignedNum(3, atr->water / 10);
#else
    i = atr->water;
    if (i < 0) {
        i -= 9;
    }
    font->MakeSignedNum(3, i / 10);
#endif
    font->SetColor(ccGetParamColor(atr->fire, ato->fire));
    font->ccSprite::SetPos(x, 34.0f + yb);
#ifdef VERSION_US
    font->MakeSignedNum(3, atr->fire / 10);
#else
    i = atr->fire;
    if (i < 0) {
        i -= 9;
    }
    font->MakeSignedNum(3, i / 10);
#endif
    font->SetColor(ccGetParamColor(atr->wind, ato->wind));
    font->ccSprite::SetPos(x, 51.0f + yb);
#ifdef VERSION_PAL
    i = atr->wind;
    if (i < 0) {
        i -= 9;
    }
    font->MakeSignedNum(3, i / 10);

    x -= paramAtrNumOfs;
    x += 84.0f + paramTolOfs;
#elif defined(VERSION_US)
    font->MakeSignedNum(3, atr->wind / 10);

    x += 84.0f;
#else
    i = atr->wind;
    if (i < 0) {
        i -= 9;
    }
    font->MakeSignedNum(3, i / 10);

    x += 80.0f;
#endif

    itemIcon->SetPos(x, yb);
    itemIcon->MakePacket(4, 1);
    itemIcon->SetPos(x, 17.0f + yb);
    itemIcon->MakePacket(5, 1);

    itemIcon->SetPos(x, 34.0f + yb);
    itemIcon->MakePacket(6, 1);
    itemIcon->SetPos(x, 51.0f + yb);
    itemIcon->MakePacket(7, 1);

#ifdef VERSION_PAL
    x += 8.0f;
    x += paramAtrNumOfs;
#elif defined(VERSION_US)
    x += 8.0f;
#else
    x += 10.0f;
#endif
    font->SetColor(ccGetParamColor(atr->thunder, ato->thunder));
    font->ccSprite::SetPos(x, yb);
#ifdef VERSION_US
    font->MakeSignedNum(3, atr->thunder / 10);
#else
    i = atr->thunder;
    if (i < 0) {
        i -= 9;
    }
    font->MakeSignedNum(3, i / 10);
#endif
    font->SetColor(ccGetParamColor(atr->dark, ato->dark));
    font->ccSprite::SetPos(x, 17.0f + yb);
#ifdef VERSION_US
    font->MakeSignedNum(3, atr->dark / 10);
#else
    i = atr->dark;
    if (i < 0) {
        i -= 9;
    }
    font->MakeSignedNum(3, i / 10);
#endif

    font->SetColor(ccGetParamColor(tor->spirit, too->spirit));
    font->ccSprite::SetPos(x, 34.0f + yb);
#ifdef VERSION_US
    font->MakeSignedNum(3, tor->spirit / 10);
#else
    i = tor->spirit;
    if (i < 0) {
        i -= 9;
    }
    font->MakeSignedNum(3, i / 10);
#endif
    font->SetColor(ccGetParamColor(tor->body, too->body));
    font->ccSprite::SetPos(x, 51.0f + yb);
#ifdef VERSION_US
    font->MakeSignedNum(3, tor->body / 10);
#else
    i = tor->body;
    if (i < 0) {
        i -= 9;
    }
    font->MakeSignedNum(3, i / 10);
#endif
}

// sklist: (skill, colour) pairs; eight per column
void ccMenuCtrl::SkillDisp(float x, float y, short* sklist)
{
    char str[177];
    int kn;
    int ski;
    int i;

    x += 10.0f;

    strcpy(str, statusMenuStr[2]);
    settingKanji[2]->Extract(str);
    settingKanji[2]->SetColor(17);
    settingKanji[2]->SetAlpha(kanjiAlpha);

    settingKanji[2]->SetClm(MENU_TEXT_COLUMNS, 0, 0, 1);
    settingKanji[2]->SetPos(x, y);
    settingKanji[2]->MakePacket(0, 1);

    y += 18.0f;

    kn = 0;
    ski = 3;
    settingKanji[3]->SetClm(MENU_TEXT_COLUMNS, 0, 0, 1);
    settingKanji[4]->SetClm(MENU_TEXT_COLUMNS, 0, 0, 1);
    str[0] = 0;
    for (i = 0; i < 20; i++) {
        if (sklist[i * 2] >= 0) {
            ccKanjiStrcat(str, ccGetSkillParam(sklist[i * 2])->name, MENU_TEXT_COLUMNS);
            settingKanji[ski]->SetColor(sklist[i * 2 + 1]);
            settingKanji[ski]->SetAlpha(kanjiAlpha);
            settingKanji[ski]->SetPos(x + (ski - 3) * 126, y + (kn % 8) * 17);
            settingKanji[ski]->MakePacket(kn, 1);

            kn++;
            if (kn >= 8) {
                settingKanji[ski]->Extract(str);
                str[0] = 0;
                kn = 0;
                ski++;
            }
            if (ski >= 5) {
                break;
            }
        }
    }
    if (kn) {
        settingKanji[ski]->Extract(str);
    }
}

// Either condition may be null
void ccMenuCtrl::BeffDisp(float x, float y, ccCondition* cono, ccCondition* con)
{
    ccBattleEffect bef;
    ccBattleEffect* befp;
    ccBattleEffect befo;
    ccBattleEffect* befop;
    befp = 0;
    befop = 0;

    if (cono) {
        befop = &befo;
        befo.drainHP = cono->drainHP;
        befo.drainSP = cono->drainSP;
        befo.critical = cono->critical;
        befo.dying = cono->dying;
        befo.invincible = cono->invincible;
    }

    if (con) {
        befp = &bef;
        bef.drainHP = con->drainHP;
        bef.drainSP = con->drainSP;
        bef.critical = con->critical;
        bef.dying = con->dying;
        bef.invincible = con->invincible;
    }

    BeffDisp(x, y, befop, befp);
}

// Old-only effects draw as lost, new-only as gained
void ccMenuCtrl::BeffDisp(float x, float y, ccBattleEffect* cono, ccBattleEffect* con)
{
    char str[177];
    int kn;
    int col;

    x += 10.0f;

    strcpy(str, statusMenuStr[3]);
    settingKanji[5]->SetColor(17);
    settingKanji[5]->SetAlpha(kanjiAlpha);
    settingKanji[5]->SetClm(MENU_TEXT_COLUMNS, 0, 0, 1);
    settingKanji[5]->SetPos(x, y);
    settingKanji[5]->MakePacket(0, 1);

    y += 18.0f;

    settingKanji[5]->SetClm(MENU_TEXT_COLUMNS, 0, 0, 1);

    kn = 0;

    if ((con && con->drainHP) || cono->drainHP) {
#if defined(VERSION_JP) || defined(VERSION_KR)
        ccKanjiStrcat(str, ccKanjiStrSeparate(statusBeffStr[0], 2), MENU_TEXT_COLUMNS);
#else
        ccKanjiStrcat(str, ccKanjiStrSeparate(statusBeffStr[0], 3), MENU_TEXT_COLUMNS);
#endif

        if (cono->drainHP) {
            if (!con || con->drainHP) {
                col = 7;
            }
            else {
                col = 23;
            }
        }
        else {
            col = 20;
        }
        settingKanji[5]->SetColor(col);
        settingKanji[5]->SetAlpha(kanjiAlpha);
        settingKanji[5]->SetPos(x + kn / 3 * 126, y + kn % 3 * 17);
        settingKanji[5]->MakePacket(kn + 1, 1);
        kn++;
    }
    if ((con && con->drainSP) || cono->drainSP) {
#if defined(VERSION_JP) || defined(VERSION_KR)
        ccKanjiStrcat(str, ccKanjiStrSeparate(statusBeffStr[1], 2), MENU_TEXT_COLUMNS);
#else
        ccKanjiStrcat(str, ccKanjiStrSeparate(statusBeffStr[1], 3), MENU_TEXT_COLUMNS);
#endif

        if (cono->drainSP) {
            if (!con || con->drainSP) {
                col = 7;
            }
            else {
                col = 23;
            }
        }
        else {
            col = 20;
        }
        settingKanji[5]->SetColor(col);
        settingKanji[5]->SetAlpha(kanjiAlpha);
        settingKanji[5]->SetPos(x + kn / 3 * 126, y + kn % 3 * 17);
        settingKanji[5]->MakePacket(kn + 1, 1);
        kn++;
    }
    if ((con && con->critical) || cono->critical) {
#if defined(VERSION_JP) || defined(VERSION_KR)
        ccKanjiStrcat(str, ccKanjiStrSeparate(statusBeffStr[2], 2), MENU_TEXT_COLUMNS);
#else
        ccKanjiStrcat(str, ccKanjiStrSeparate(statusBeffStr[2], 3), MENU_TEXT_COLUMNS);
#endif

        if (cono->critical) {
            if (!con || con->critical) {
                col = 7;
            }
            else {
                col = 23;
            }
        }
        else {
            col = 20;
        }
        settingKanji[5]->SetColor(col);
        settingKanji[5]->SetAlpha(kanjiAlpha);
        settingKanji[5]->SetPos(x + kn / 3 * 126, y + kn % 3 * 17);
        settingKanji[5]->MakePacket(kn + 1, 1);
        kn++;
    }
    if ((con && con->dying) || cono->dying) {
#if defined(VERSION_JP) || defined(VERSION_KR)
        ccKanjiStrcat(str, ccKanjiStrSeparate(statusBeffStr[3], 2), MENU_TEXT_COLUMNS);
#else
        ccKanjiStrcat(str, ccKanjiStrSeparate(statusBeffStr[3], 3), MENU_TEXT_COLUMNS);
#endif

        if (cono->dying) {
            if (!con || con->dying) {
                col = 7;
            }
            else {
                col = 23;
            }
        }
        else {
            col = 20;
        }
        settingKanji[5]->SetColor(col);
        settingKanji[5]->SetAlpha(kanjiAlpha);
        settingKanji[5]->SetPos(x + kn / 3 * 126, y + kn % 3 * 17);
        settingKanji[5]->MakePacket(kn + 1, 1);
        kn++;
    }
    if ((con && con->invincible) || cono->invincible) {
#if defined(VERSION_JP) || defined(VERSION_KR)
        ccKanjiStrcat(str, ccKanjiStrSeparate(statusBeffStr[4], 2), MENU_TEXT_COLUMNS);
#else
        ccKanjiStrcat(str, ccKanjiStrSeparate(statusBeffStr[4], 3), MENU_TEXT_COLUMNS);
#endif

        if (cono->invincible) {
            if (!con || con->invincible) {
                col = 7;
            }
            else {
                col = 23;
            }
        }
        else {
            col = 20;
        }
        settingKanji[5]->SetColor(col);
        settingKanji[5]->SetAlpha(kanjiAlpha);
        settingKanji[5]->SetPos(x + kn / 3 * 126, y + kn % 3 * 17);
        settingKanji[5]->MakePacket(kn + 1, 1);
        kn++;
    }

    settingKanji[5]->Extract(str);
}

void ccMenuCtrl::StillOff()
{
    still = 0;
    fontOnFlip();
    menuLayer->OnFlipExcept();
}

// Freezes the scene behind the menu
void ccMenuCtrl::StillOn()
{
    still = 1;
    fontOffFlip();
    menuLayer->OffFlipExcept();
    DecFlip(menuNoiz->noizLayer);
    DecFlip(&ccSys->stillLayer);
    DecFlip(game->layer);
}

void ccMenuCtrl::OpenMenu(int t)
{
    openReqNum = -1;
    menuNext = t;
    menu = t;
    menuList[menu].prev = -1;
    menuStatus = 1;
    panelStatus = 3;
    proccess = 0;
    waitCount = 0;
    reverseHead = 0;
    exceptionDisp = 0;
    if (mode == 0 && !still) {
        ccSleepAllThread();
        StillOn();
    }

#ifdef VERSION_JP
    if (t != 73 && t != 76 && t != 78 && t != 81 && t != 82 && t != 83) {
        ccSeOn(16);
    }
#else
    if (t != 75 && t != 78 && t != 80 && t != 83 && t != 84 && t != 85) {
        ccSeOn(16);
    }
#endif

    menuWindow->InitCursol(0);
    menuWindowPr->InitCursol(0);
}

// OpenMenu without the window animation
void ccMenuCtrl::OpenMenuNWD(int t)
{
    openReqNum = -1;
    menuNext = t;
    menu = t;
    menuList[menu].prev = -1;
    panelStatus = 3;
    proccess = 0;
    waitCount = 0;
    reverseHead = 0;
    exceptionDisp = 0;
    if (mode == 0 && !still) {
        ccSleepAllThread();
        StillOn();
    }

    menuWindow->InitCursol(0);
    menuWindowPr->InitCursol(0);
}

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

void ccMenuCtrl::CloseMenuDisp()
{
    menuStatus = 3;
    bgStatus = 3;
    panelStatus = 1;
    panelAlpha = -24;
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
}

// Opens the selected entry; closes if the event forbids it
void ccMenuCtrl::ChangeMenu()
{
    int ev;
    menuNext = SelectedEntry(&menuList[menu]);

    ev = -1;
    switch (menuNext) {
    case 10:
        ev = 14;
        break;
    }
    if (eventMng->CheckOperate(ev, 0)) {
        if (menuNext != -1) {
            menuList[menuNext].prev = menu;
            proccess = 0;
            waitCount = 0;
        }
        menuStatus = 3;
        firstTime = 0;
    }
    else {
        CloseMenu();
    }

    menuWindow->InitCursol(1);
    menuWindowPr->InitCursol(1);
}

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

int ccMenuCtrl::CheckMenuType()
{
#ifdef VERSION_JP
    return menu != menuNext ? 85 : menu;
#elif defined(VERSION_US)
    return menu != menuNext ? 88 : menu;
#else
    return menu != menuNext ? 92 : menu;
#endif
}

// lim: bit 1 clamps row, bit 0 page; af restarts the help fade
// Returns bit 0 = row moved, bit 1 = page moved
#ifdef VERSION_JP
int ccMenuCtrl::Select(int pn, int lim)
#else
int ccMenuCtrl::Select(int pn, int lim, int af)
#endif
{
    ccMenuList* ml;
    int ret;
#ifndef VERSION_JP
    int msn;
    int mpn;
#endif
    ml = &menuList[menu];
    ret = 0;

#ifndef VERSION_JP
    msn = ml->select;
    mpn = ml->page;
#endif

    if (ml->y > 0) {
        if (ccSys->pad[0].repeat & 0x1000) {
            ml->select--;
            if (ml->select < 0) {
                if (lim & 2) {
                    ml->select = 0;
                }
                else {
                    ml->select = ml->y - 1;
                    ret = 1;
                    ccSeOn(17);
                }
            }
            else {
                ret = 1;
                ccSeOn(17);
            }
        }
        else if (ccSys->pad[0].repeat & 0x4000) {
            ml->select++;
            if (ml->select >= ml->y) {
                if (lim & 2) {
                    ml->select = ml->y - 1;
                }
                else {
                    ml->select = 0;
                    ret = 1;
                    ccSeOn(17);
                }
            }
            else {
                ret = 1;
                ccSeOn(17);
            }
        }
    }

    if (ml->select >= ml->y) {
        ml->select = ml->y - 1;
    }
    if (ml->select < 0) {
        ml->select = 0;
    }

#ifdef VERSION_US
    if (af) {
        if (msn != ml->select) {
            SetKanjiAlpha(ccMsg, -32);
        }
    }
#elif defined(VERSION_KR) || defined(VERSION_PAL)
    if (af && msn != ml->select) {
        SetKanjiAlpha(ccMsg, -32);
    }
#endif

    if (pn < 2) {
        return ret;
    }

    if (ccSys->pad[0].repeat & 0x8004) {
        ml->page--;
        if (ml->page < 0) {
            if (lim & 1) {
                ml->page = 0;
            }
            else {
                ml->page = pn - 1;
                kanjiAlpha = -24;
                ret |= 2;
                ccSeOn(17);
            }
        }
        else {
            kanjiAlpha = -24;
            ret |= 2;
            ccSeOn(17);
        }
    }
    else if (ccSys->pad[0].repeat & 0x2008) {
        ml->page++;
        if (ml->page >= pn) {
            if (lim & 1) {
                ml->page = pn - 1;
            }
            else {
                ml->page = 0;
                kanjiAlpha = -24;
                ret |= 2;
                ccSeOn(17);
            }
        }
        else {
            kanjiAlpha = -24;
            ret |= 2;
            ccSeOn(17);
        }
    }

#ifdef VERSION_US
    if (af) {
        if (mpn != ml->page) {
            SetKanjiAlpha(ccMsg, -32);
        }
    }
#elif defined(VERSION_KR) || defined(VERSION_PAL)
    if (af && mpn != ml->page) {
        SetKanjiAlpha(ccMsg, -32);
    }
#endif

    return ret;
}

// Scrolling Select; ofs keeps rows above the cursor visible
int ccMenuCtrl::SelectScr(int pn, int lim, int ofs)
{
    ccMenuList* ml;
    int ret;
#ifndef VERSION_JP
    int msn;
    int mpn;
#endif
    int sel;

    ml = &menuList[menu];
    ret = 0;
#ifndef VERSION_JP
    msn = ml->select;
    mpn = ml->page;
#endif
    if (ccSys->pad[0].repeat & 0x1000) {
        ret = 1;
        ml->select--;
        ccSeOn(17);
    }
    else if (ccSys->pad[0].repeat & 0x4000) {
        ret = 1;
        ml->select++;
        ccSeOn(17);
    }

    if (ml->select < 0) {
        if (lim & 2) {
            ml->select = 0;
        }
        else {
            ml->select = ml->my - 1;
        }
    }
    else if (ml->select >= ml->my) {
        if (lim & 2) {
            ml->select = ml->my - 1;
        }
        else {
            ml->select = 0;
        }
    }

    sel = ml->select - ofs;
    if (sel < 0) {
        sel = 0;
    }

    if (sel < ml->dy) {
        ml->dy = sel;
    }
    else if (sel >= ml->dy + ml->y) {
        ml->dy = sel - (ml->y - 1);
    }

#ifndef VERSION_JP
    if (msn != ml->select) {
        SetKanjiAlpha(ccMsg, -32);
    }
#endif

    if (pn < 2) {
        return ret;
    }

    if (ccSys->pad[0].repeat & 0x8004) {
        ret |= 2;
        ml->page--;
        ccSeOn(17);
    }
    else if (ccSys->pad[0].repeat & 0x2008) {
        ret |= 2;
        ml->page++;
        ccSeOn(17);
    }

    if (ml->page < 0) {
        if (lim & 1) {
            ml->page = 0;
        }
        else {
            ml->page = pn - 1;
        }
    }
    else if (ml->page >= pn) {
        if (lim & 1) {
            ml->page = pn - 1;
        }
        else {
            ml->page = 0;
        }
    }

#ifndef VERSION_JP
    if (mpn != ml->page) {
        SetKanjiAlpha(ccMsg, -32);
    }
#endif

    return ret;
}

// lim: bit 0 clamps x, bit 1 clamps y
// Returns bit 0 = vertical move, bit 1 = horizontal move
int ccMenuCtrl::SelectXY(int x0, int x1, int y0, int y1, int lim, int xs, int ys)
{
    ccMenuList* ml = &menuList[menu];
    int ret = 0;
    if (ccSys->pad[0].repeat & 0x4000) {
        ret = 1;
        ccSeOn(17);
        ml->sy += ys;
        if (ml->sy > y1) {
            if (lim & 2) {
                ml->sy = y1;
            }
            else {
                ml->sy = y0;
            }
        }
    }
    else if (ccSys->pad[0].repeat & 0x1000) {
        ret = 1;
        ccSeOn(17);
        ml->sy -= ys;
        if (ml->sy < y0) {
            if (lim & 2) {
                ml->sy = y0;
            }
            else {
                ml->sy = y1;
            }
        }
    }
    if (ccSys->pad[0].repeat & 0x2000) {
        ret |= 2;
        ccSeOn(17);
        ml->sx += xs;
        if (ml->sx > x1) {
            if (lim & 1) {
                ml->sx = x1;
            }
            else {
                ml->sx = x0;
            }
        }
    }
    else if (ccSys->pad[0].repeat & 0x8000) {
        ret |= 2;
        ccSeOn(17);
        ml->sx -= xs;
        if (ml->sx < x0) {
            if (lim & 1) {
                ml->sx = x0;
            }
            else {
                ml->sx = x1;
            }
        }
    }
    return ret;
}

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

// Breeders use a fixed camera per server
void ccMenuCtrl::SetMerchantCamera()
{
    class S {
    public:
        sceVu0FVECTOR pos;
        sceVu0FVECTOR view;
        sceVu0FVECTOR dirc;
        sceVu0FMATRIX m;
    };
    S* s;
    s = (S*)ccSpadAlloc(sizeof(S));

    changeCamera(3);
#if defined(VERSION_KR) || defined(VERSION_PAL)
    if (cmndTarget->GetType() & 0x08000000) {
        cameraSetView(breederCamView[game->server - 1], camID);
        cameraSetPos(breederCamPos[game->server - 1], camID);
        cameraGetRot(s->dirc, camID);
        cameraSetRot(s->dirc, camID);
    }
#else
    if (cmndTarget->base->type & 0x08000000) {
        cameraSetView(breederCamView[game->server - 1], camID);
        cameraSetPos(breederCamPos[game->server - 1], camID);
        cameraGetRot(s->dirc, camID);
        cameraSetRot(s->dirc, camID);
    }
#endif
    else {
        sceVu0CopyVector(s->view, cmndTarget->pos);
        s->view[2] += 100.0f;
        cameraSetView(s->view, camID);

        sceVu0CopyVector(s->dirc, cmndTarget->dirc);
        s->dirc[1] -= 0.1308997f;
        s->dirc[2] -= 1.3707963f;
        if (s->dirc[2] < -3.1415927f) {
            s->dirc[2] += 6.2831855f;
        }
        else if (s->dirc[2] > 3.1415927f) {
            s->dirc[2] -= 6.2831855f;
        }
        s->pos[0] = 500.0f;
        s->pos[1] = 0.0f;
        s->pos[2] = 0.0f;
        s->pos[3] = 1.0f;
        sceVu0UnitMatrix(s->m);
        sceVu0RotMatrixX(s->m, s->m, s->dirc[0]);
        sceVu0RotMatrixY(s->m, s->m, s->dirc[1]);
        sceVu0RotMatrixZ(s->m, s->m, s->dirc[2]);
        sceVu0ApplyMatrix(s->pos, s->m, s->pos);
        sceVu0AddVector(s->pos, s->pos, s->view);
        cameraSetPos(s->pos, camID);
        cameraGetRot(s->dirc, camID);
        cameraSetRot(s->dirc, camID);
    }

    ccSys->spadAdrs = (upointer)s;
}

// 240 behind the player, turned 12 degrees aside
void ccMenuCtrl::SetFountainCamera()
{
    class S {
    public:
        sceVu0FVECTOR pos;
        sceVu0FVECTOR view;
        sceVu0FVECTOR d;
        sceVu0FMATRIX m;
    };
    S* s;
    float dirc;

    s = (S*)ccSpadAlloc(sizeof(S));
    changeCamera(3);
    sceVu0CopyVector(s->view, cmndTargetPrev->pos);
    s->view[2] += 100.0f;
    if (s->view[2] < 0.0f) {
        s->view[2] = 0.0f;
    }
    else if (s->view[2] > 800.0f) {
        s->view[2] = 800.0f;
    }

    sceVu0CopyVector(s->pos, plw.pw->pos);
    s->pos[2] += 100.0f;
    ZERO_VECTOR(s->d);
    s->d[0] = 240.0f;
    dirc = atan2f(s->pos[1] - s->view[1], s->pos[0] - s->view[0]) - 0.20943952f;
    if (dirc < -3.1415927f) {
        dirc += 6.2831855f;
    }

    sceVu0UnitMatrix(s->m);
    sceVu0RotMatrixZ(s->m, s->m, dirc);
    sceVu0ApplyMatrix(s->d, s->m, s->d);
    sceVu0AddVector(s->pos, s->pos, s->d);
    cameraSetView(s->view, camID);
    cameraSetPos(s->pos, camID);
    cameraGetRot(s->d, camID);
    cameraSetRot(s->d, camID);
    ccSys->spadAdrs = (upointer)s;
}

// Protect marker pn on c for 60 frames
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

// ca: 0 physical, 1 magic, 2 recovery, 3 buff, 4 debuff, 5 data drain
void ccMenuCtrl::SetSkillList(int sid, int ca, short* sklist, int flag)
{
    short* sl;
    ccSkillParam* skp;
    int sn;
#ifdef VERSION_US
    sl = SkillListOf(saveData, sid);
#else
    sl = saveData->GetSkillList(sid);
#endif

    sn = 0;

    if (ca == 5) {
        int i;
        int de;
        for (i = 0; i < 20; i++) {
            sklist[i] = -1;
            if (sl[i] >= 2 && sl[i] < 6) {
                sn++;
            }
        }

        if (sn) {
            de = saveData->GetDrainEvolution();
            sn = 0;
            sklist[sn] = 2;
            sn++;
            if (de >= 9) {
                sklist[sn] = 3;
                sn++;
            }
            if (de >= 10) {
                sklist[2] = 4;
                sn++;
            }
            if (de >= 11) {
                sklist[3] = 5;
                sn++;
            }
        }
    }
    else {
        int i;
        for (i = 0; i < 20; i++) {
            sklist[i] = -1;
            if (sl[i] >= 0) {
                skp = ccGetSkillParam(sl[i]);
                switch (ca) {
                case 0:

                    if (skp->type & 1) {
                        sklist[sn] = sl[i];
                        sn++;
                    }
                    break;
                case 1:

                    if ((skp->type & 2) && !(skp->type & 0x10000) && !(skp->type & 0x20000) && !(skp->type & 0x40000) && (sl[i] < 2 || sl[i] > 5)) {
                        sklist[sn] = sl[i];
                        sn++;
                    }
                    break;
                case 2:

                    if ((skp->type & 0x40000) || (sl[i] >= 178 && sl[i] < 181)) {
                        sklist[sn] = sl[i];
                        sn++;
                    }
                    break;
                case 3:

                    if ((skp->type & 0x10000) && (sl[i] < 178 || sl[i] > 180)) {
                        sklist[sn] = sl[i];
                        sn++;
                    }
                    break;
                case 4:

                    if (skp->type & 0x20000) {
                        sklist[sn] = sl[i];
                        sn++;
                    }
                    break;
                }
            }
        }
    }

    if (flag) {
        ccMenuList* ml;
        int sel;
        ml = &menuList[menu];
        ml->my = sn;
        if (ml->my <= 0) {
            ml->my = 1;
        }
        sel = ml->select - ml->dy;
        if (ml->my - ml->y < ml->dy) {
            ml->dy = ml->my - ml->y;
            if (ml->dy < 0) {
                ml->dy = 0;
            }
        }
        ml->select = ml->dy + sel;
        if (ml->select > ml->my - 1) {
            ml->select = ml->my - 1;
        }
        else if (ml->select < 0) {
            ml->select = 0;
        }
    }
}

// ca selects usable items, one equipment category, or all equipment
void ccMenuCtrl::SetItemList(int sid, int ca, ccItemList* itlist, int flag)
{
    int caTbl[5] = { -1, 11, 12, 14, -2 };

    ccItemList* il;
    int in;
    int i;
    ccMenuList* ml;
    int sel;

    il = saveData->GetItemList(sid);
    in = 0;
    ca = caTbl[ca];

    for (i = 0; i < 40; i++) {
        itlist[i].category = -1;
        itlist[i].id = -1;
        itlist[i].num = 0;
        if (ca == -1) {
            if (il[i].category == 10 || il[i].category == 13) {
                itlist[in] = il[i];
                in++;
            }
        }
        else if (ca == -2) {
            if (il[i].category >= 0 && il[i].category < 10) {
                itlist[in] = il[i];
                in++;
            }
        }
        else if (ca == il[i].category) {
            itlist[in] = il[i];
            in++;
        }
    }
    if (flag) {
        ml = &menuList[menu]; // Keep the cursor row when the list shrinks.
        ml->my = in;
        if (ml->my <= 0) {
            ml->my = 1;
        }
        sel = ml->select - ml->dy;
        if (ml->my - ml->y < ml->dy) {
            ml->dy = ml->my - ml->y;
            if (ml->dy < 0) {
                ml->dy = 0;
            }
        }
        ml->select = ml->dy + sel;
        if (ml->select > ml->my - 1) {
            ml->select = ml->my - 1;
        }
        else if (ml->select < 0) {
            ml->select = 0;
        }
    }
}

// Key items are category 15, numbered by slot
void ccMenuCtrl::SetImportantItemList(int ca, ccItemList* itlist, int flag)
{
    char* il;
    int in;
    int i;
    ccMenuList* ml;
    int sel;

    il = saveData->GetImpItemList();
    in = 0;

#ifdef VERSION_JP
    for (i = 0; i < 287; i++) {
#else
    for (i = 0; i < 291; i++) {
#endif
        itlist[i].category = -1;
        itlist[i].id = -1;
        itlist[i].num = 0;
        if (il[i] > 0) {
            switch (ca) {
            case 0:

                if ((i >= 42 && i <= 73) || i >= 281) {
                    itlist[in].category = 15;
                    itlist[in].id = i;
                    itlist[in].num = il[i];
                    in++;
                }
                break;

            case 1:
                if (i >= 26 && i < 42) {
                    itlist[in].category = 15;
                    itlist[in].id = i;
                    itlist[in].num = il[i];
                    in++;
                }
                break;

            case 2:
                if (i >= 0 && i < 26) {
                    itlist[in].category = 15;
                    itlist[in].id = i;
                    itlist[in].num = il[i];
                    in++;
                }
                break;
            case 3:

                if (i >= 273 && i < 281) {
                    itlist[in].category = 15;
                    itlist[in].id = i;
                    itlist[in].num = il[i];
                    in++;
                }
                break;
            }
        }
    }
    if (flag) {
        ml = &menuList[menu];
        ml->my = in;
        if (ml->my <= 0) {
            ml->my = 1;
        }
        sel = ml->select - ml->dy;
        if (ml->my - ml->y < ml->dy) {
            ml->dy = ml->my - ml->y;
            if (ml->dy < 0) {
                ml->dy = 0;
            }
        }
        ml->select = ml->dy + sel;
        if (ml->select > ml->my - 1) {
            ml->select = ml->my - 1;
        }
        else if (ml->select < 0) {
            ml->select = 0;
        }
    }
}

// SetItemList for the shared storage
void ccMenuCtrl::SetPlItemList(int ca, ccItemList* itlist, int flag)
{
    int caTbl[5] = { -1, 11, 12, 14, -2 };

    ccItemList* il;
    int in;
    int i;
    ccMenuList* ml;
    int sel;

    il = saveData->GetPlItemList();
    in = 0;
    ca = caTbl[ca];

    for (i = 0; i < 99; i++) {
        itlist[i].category = -1;
        itlist[i].id = -1;
        itlist[i].num = 0;
        if (ca == -1) {
            if (il[i].category == 10 || il[i].category == 13) {
                itlist[in] = il[i];
                in++;
            }
        }
        else if (ca == -2) {
            if (il[i].category >= 0 && il[i].category < 10) {
                itlist[in] = il[i];
                in++;
            }
        }
        else if (ca == il[i].category) {
            itlist[in] = il[i];
            in++;
        }
    }
    if (flag) {
        ml = &menuList[menu]; // Keep the cursor row when the list shrinks.
        ml->my = in;
        if (ml->my <= 0) {
            ml->my = 1;
        }
        sel = ml->select - ml->dy;
        if (ml->my - ml->y < ml->dy) {
            ml->dy = ml->my - ml->y;
            if (ml->dy < 0) {
                ml->dy = 0;
            }
        }
        ml->select = ml->dy + sel;
        if (ml->select > ml->my - 1) {
            ml->select = ml->my - 1;
        }
        else if (ml->select < 0) {
            ml->select = 0;
        }
    }
}

// Returns 2: scroll used, 1: equipped. tf plays the equip change
int ccMenuCtrl::AddSpcItem(ccChar* spc, int ca, int id, int num, int tf)
{
    int ret;
    int sid;
    int i;
    int cao;
    int ido;
    int numo;
    int elv;
    ccEquipment* eq;
    ret = 0;
    sid = spc->base->id;

    if (ca == 12) {
        for (i = 0; i < num; i++) {
#ifdef VERSION_JP
            ccUseItemRequest(spc, spc, (ca << 16) | (id & 0xFFFF));
#else
            ccUseItemRequest(spc, spc, (ca << 16) | (id & 0xFFFF), 0);
#endif
        }
        return 2;
    }

    cao = -1;
    ido = -1;
    numo = 1;

    if (ca < 10) {
        elv = -1;
        if (ca < 6) {
            switch (((ccSpcParam*)spc->personality)->job) {
            case 0:
                if (ca == 0) {
                    elv = 0;
                }
                break;
            case 1:
                if (ca == 1) {
                    elv = 0;
                }
                break;
            case 2:
                if (ca == 2) {
                    elv = 0;
                }
                break;
            case 3:
                if (ca == 3) {
                    elv = 0;
                }
                break;
            case 4:
                if (ca == 4) {
                    elv = 0;
                }
                break;
            case 5:
                if (ca == 5) {
                    elv = 0;
                }
                break;
            }
        }
        else {
            switch (((ccSpcParam*)spc->personality)->job) {
            case 0:
                elv = 2;
                break;
            case 1:
            case 2:
            case 3:
                elv = 3;
                break;
            case 4:
                elv = 2;
                break;
            case 5:
                elv = 1;
                break;
            }
        }
        if (elv >= ccGetEquipParam(ca, id)->level) {
            eq = &((ccSpcParam*)spc->personality)->equipment;
            switch (ca) {
            case 6:
                ido = eq->head;
                break;
            case 7:
                ido = eq->body;
                break;
            case 8:
                ido = eq->arm;
                break;
            case 9:
                ido = eq->leg;
                break;
            case 0:
            case 1:
            case 2:
            case 3:
            case 4:
            case 5:
                ido = eq->weapon;
                break;
            }
            cao = ca;

            if (ccGetItemPrice(ca, id) > ccGetItemPrice(ca, ido)) {
                ret = 1;
                saveData->ChangeEquipment(sid, ca, id);
                spc->CalcReal(1);

                if (tf) {
                    tscb = ccStartThread(ccThEquipMenu, 0x22, 0x800);
                    tscb->SetParam(0, 1);
                    tscb->SetParam(1, ca);
                    tscb->SetParam(2, ccSpcManager.CheckSpc(sid));
                    tscb->SetParam(3, id);

                    if (tscb) {
                        while (tscb->param[0]) {
                            Disp();
                            ccBreathThread(1);
                        }
                        ccDeleteThread(tscb);
                    }
                }

                num--;
                if (num <= 0) {
                    ca = -1;
                    id = -1;
                }
            }
            else {
                cao = -1;
                ido = -1;
            }
        }
    }
    if (ca >= 0 && id >= 0) {
        AddSpcItemSub(spc, ca, id, num);
    }
    if (cao >= 0 && ido >= 0) {
        AddSpcItemSub(spc, cao, ido, numo);
    }

    return ret;
}

// Overflow sells at half price: surplus over 99, or the cheapest stack
void ccMenuCtrl::AddSpcItemSub(ccChar* spc, int ca, int id, int num)
{
    int sid;
    int pr;
    int in;
    sid = spc->base->id;
    pr = ccGetItemPrice(ca, id);

    in = saveData->GetItemNum(sid, ca, id);
    if (in && in + num > 99) {
        if (!game->area) {
            in = in + num - 99;

            pr = GetGold(spc) + pr * in / 2;
            if (pr > 9999999) {
                pr = 9999999;
            }
            SetGold(spc, pr);
        }
    }

#ifdef VERSION_US
    else if (saveData->GetItemSlot(sid) < 0) {
        if (saveData->GetItemNum(sid, ca, id) <= 0) {
            ccItemList* il = saveData->GetItemList(sid);
            int vp = 9999999;
            int vpn;
            int i;
            int vpr;
            vp = pr;

            if (spc->base->id == 1 && ca == 14 && id == 10) {
                vp = 9999999;
            }
            vpn = -1;
            for (i = 0; i < 40; i++, il++) {
                if (il->category != 10 || il->id < 0 || il->id > 5) {
                    if (spc->base->id != 1 || il->category != 14 || il->id != 10) {
                        vpr = ccGetItemPrice(il->category, il->id);
                        if (vp >= vpr) {
                            vp = vpr;
                            vpn = i;
                        }
                    }
                }
            }
            if (vpn < 0) {
                vp = pr;
                vpn = num;
                num = 0;
            }
            else {
                il = &saveData->GetItemList(sid)[vpn];
                vpn = il->num;
                saveData->DelItem(sid, il->category, il->id, il->num);
            }

            if (!game->area) {
                pr = GetGold(spc) + vp * vpn / 2;
                if (pr > 9999999) {
                    pr = 9999999;
                }
                SetGold(spc, pr);
            }
        }
    }
#else
    else if (saveData->GetItemSlot(sid) < 0 && saveData->GetItemNum(sid, ca, id) <= 0) {
        ccItemList* il = saveData->GetItemList(sid);
        int vp = 9999999;
        int vpn;
        int i;
        int vpr;

        vp = pr;
        if (spc->base->id == 1 && ca == 14 && id == 10) {
            vp = 9999999;
        }

        vpn = -1;
        for (i = 0; i < 40; i++, il++) {
            if ((il->category != 10 || il->id < 0 || il->id > 5) && (spc->base->id != 1 || il->category != 14 || il->id != 10)) {
                vpr = ccGetItemPrice(il->category, il->id);
                if (vp >= vpr) {
                    vp = vpr;
                    vpn = i;
                }
            }
        }

        if (vpn < 0) {
            vp = pr;
            vpn = num;
            num = 0;
        }
        else {
            il = &saveData->GetItemList(sid)[vpn];
            vpn = il->num;
            saveData->DelItem(sid, il->category, il->id, il->num);
        }

        if (!game->area) {
            pr = GetGold(spc) + vp * vpn / 2;
            if (pr > 9999999) {
                pr = 9999999;
            }

            SetGold(spc, pr);
        }
    }
#endif

    saveData->AddItem(sid, ca, id, num);
}
// Owns ccMenu; opens requested menus and draws each frame
void ccThMenu(void* data)
{
    ccTscb* tsmMenu;
    ccPlayer* pl;
    int n;
    tsmMenu = static_cast<ccTscb*>(data);
    tsmMenu->name = "MENU";
    tsmMenu->mask |= 2;

    ccMenu = new ccMenuCtrl();
    SetDeleteFunc(tsmMenu, ccThMenuDelete, ccMenu);
    SetInstantFunc(tsmMenu, ccThMenuDeleteInstant, ccMenu);
    do {
        tsmMenu->Breath(1);
        pl = static_cast<ccPlayer*>(ccPartyManager.memberChar[0]);
    } while (!pl);
    for (;;) {
        tsmMenu->Breath(1);

        n = ccMenu->openReqNum;
        if (n >= 0) {
            if (n & 0x1000) {
                ccMenu->OpenMenuNWD(n & 0xFFF);
            }
            else {
                ccMenu->OpenMenu(n);
            }
        }

        n = ccMenu->CheckMenuType();
#ifdef VERSION_JP
        if (n == 85) {
#elif defined(VERSION_US)
        if (n == 88) {
#else
        if (n == 92) {
#endif
            ccMenuCtrl* mc = ccMenu;

            if (!mc->menuStatus) {
                mc->menu = mc->menuNext;
                if (mc->menu != -1) {
                    mc->menuStatus = 1;
                    mc->reverseHead = 0;
                }
                else {
                    if (!mc->forbid || mc->forbidChatExcept) {
                        mc->panelStatus = 1;
                    }
                    cmndTargetFix = 0;
                }
            }
            mc->menuWindow->InitCursol(1);
            mc->menuWindowPr->InitCursol(1);
        }
#if defined(VERSION_KR) || defined(VERSION_PAL)
        else if (n == -1) {
            ccMenu->boxOpen = 0;
        }
#endif

        switch (ccMenu->CheckMenuType()) {
        case -1:
#ifdef VERSION_JP
        case 85:
#elif defined(VERSION_US)
        case 88:
#else
        case 92:
#endif
            break;
        case 0:
        case 1:

        case 2:
            ccMenu->SystemMenu();
            break;
        case 3:
            ccMenu->ChatMenu();
            break;
        case 4:
            ccMenu->SkillMenu();
            break;
        case 5:
            ccMenu->ItemMenu();
            break;
        case 6:
            ccMenu->ImportantItemMenu();
            break;
        case 7:
            ccMenu->ThrowItemMenu();
            break;
#ifdef VERSION_JP
        case 29:
#else
        case 31:
#endif
            ccMenu->ItemStatusMenu();
            break;
        case 8:

            ccMenu->StatusMenu();
            break;
        case 9:
            ccMenu->PartyMenu();
            break;
        case 10:
            ccMenu->GateoutMenu();
            break;
        case 11:
            ccMenu->LogoutMenu();
            break;
        case 12:
            ccMenu->SystemMenu();
            break;
        case 13:

            ccMenu->ControllerMenu();
            break;
        case 14:
            ccMenu->VibrationMenu();
            break;
        case 15:
            ccMenu->ScreenMenu();
            break;
        case 16:
            ccMenu->SoundMenu();
            break;
        case 17:
            ccMenu->ResetMenu();
            break;
        case 18:
            ccMenu->DataDrainDemoMenu();
            break;
        case 19:
#ifndef VERSION_JP
            ccMenu->VoiceMenu();
            break;
        case 20:
            ccMenu->StrwinMenu();
            break;
        case 21:
#endif

            ccMenu->SpcMenu();
            break;
#ifdef VERSION_JP
        case 20:
#else
        case 22:
#endif
            ccMenu->PcMenu();
            break;
#ifdef VERSION_JP
        case 21:
#else
        case 23:
#endif
            ccMenu->NpcMenu();
            break;
#ifdef VERSION_JP
        case 22:
#else
        case 24:
#endif
            ccMenu->VenderMenu();
            break;
#ifdef VERSION_JP
        case 23:
#else
        case 25:
#endif
            ccMenu->RecorderMenu();
            break;
#ifdef VERSION_JP
        case 24:
#else
        case 26:
#endif
            ccMenu->FairyshopMenu();
            break;
#ifdef VERSION_JP
        case 25:
#else
        case 27:
#endif
            ccMenu->BreederMenu();
            break;
#ifdef VERSION_JP
        case 26:
#else
        case 28:
#endif
            ccMenu->GateMenu();
            break;
#ifdef VERSION_JP
        case 27:
#else
        case 29:
#endif
            ccMenu->GetItemMenu();
            break;
#ifdef VERSION_JP
        case 28:
#else
        case 30:
#endif
            ccMenu->ReplaceItemMenu();
            break;
#ifdef VERSION_JP
        case 30:
#else
        case 32:
#endif
            ccMenu->ItemBoxMenu();
            break;
#ifdef VERSION_JP
        case 31:
#else
        case 33:
#endif
            ccMenu->TrapBoxMenu();
            break;
#ifdef VERSION_JP
        case 32:
#else
        case 34:
#endif
            ccMenu->ItemObjMenu();
            break;
#ifdef VERSION_JP
        case 33:
#else
        case 35:
#endif
            ccMenu->TrapObjMenu();
            break;
#ifdef VERSION_JP
        case 34:
#else
        case 36:
#endif
            ccMenu->SymbolMenu();
            break;
#ifdef VERSION_JP
        case 35:
#else
        case 37:
#endif
            ccMenu->VirusMenu();
            break;
#ifdef VERSION_JP
        case 36:
#else
        case 38:
#endif
            ccMenu->ItemIdolMenu();
            break;
#ifdef VERSION_JP
        case 37:
#else
        case 39:
#endif
            ccMenu->TimeIdolMenu();
            break;
#ifdef VERSION_JP
        case 38:
#else
        case 40:
#endif
            ccMenu->FountainMenu();
            break;
#ifdef VERSION_JP
        case 39:
#else
        case 41:
#endif
            ccMenu->FountainMenu2();
            break;
#ifdef VERSION_JP
        case 40:
#else
        case 42:
#endif
            ccMenu->FountainMenu3();
            break;
#ifdef VERSION_JP
        case 41:
#else
        case 43:
#endif
            ccMenu->FoodMenu();
            break;
#ifdef VERSION_JP
        case 42:
#else
        case 44:
#endif
            ccMenu->NorainuMenu();
            break;
#ifdef VERSION_JP
        case 43:
#else
        case 45:
#endif
            ccMenu->OtonainuMenu();
            break;
#ifdef VERSION_JP
        case 44:
#else
        case 46:
#endif
            ccMenu->InuMenu();
            break;
#ifdef VERSION_JP
        case 45:
#else
        case 47:
#endif

            ccMenu->TalkMenu();
            break;
#ifdef VERSION_JP
        case 46:
#else
        case 48:
#endif
            ccMenu->TradeMenu();
            break;
#ifdef VERSION_JP
        case 47:
#else
        case 49:
#endif
            ccMenu->TradeSubMenu();
            break;
#ifdef VERSION_JP
        case 48:
#else
        case 50:
#endif
            ccMenu->PresentMenu();
            break;
#ifdef VERSION_JP
        case 49:
#else
        case 51:
#endif
            ccMenu->SellMenu();
            break;
#ifdef VERSION_JP
        case 50:
#else
        case 52:
#endif
            ccMenu->BuyMenu();
            break;
#ifdef VERSION_JP
        case 51:
#else
        case 53:
#endif
            ccMenu->RecordMenu();
            break;
#ifdef VERSION_JP
        case 52:
#else
        case 54:
#endif
            ccMenu->ItemDepositMenu();
            break;
#ifdef VERSION_JP
        case 53:
#else
        case 55:
#endif
            ccMenu->ItemDrawMenu();
            break;
#ifdef VERSION_JP
        case 54:
#else
        case 56:
#endif
            ccMenu->BreedingMenu();
            break;
#ifdef VERSION_JP
        case 55:
#else
        case 57:
#endif
            ccMenu->GtRandomMenu();
            break;
#ifdef VERSION_JP
        case 56:
#else
        case 58:
#endif
            ccMenu->GtNewMenu();
            break;
#ifdef VERSION_JP
        case 57:
#else
        case 59:
#endif
            ccMenu->GtListMenu();
            break;
#ifdef VERSION_JP
        case 58:
#else
        case 60:
#endif
            ccMenu->GtRecordMenu();
            break;
#ifdef VERSION_JP
        case 59:
#else
        case 61:
#endif
            ccMenu->GtTownMenu();
            break;
#ifdef VERSION_JP
        case 60:
#else
        case 62:
#endif
            ccMenu->GtHackMenu();
            break;
#ifdef VERSION_JP
        case 61:
#else
        case 63:
#endif

            ccMenu->EquipmentMenu();
            break;
#ifdef VERSION_JP
        case 62:
#else
        case 64:
#endif
            ccMenu->EquipStatusMenu();
            break;
#ifdef VERSION_JP
        case 63:
#else
        case 65:
#endif

            ccMenu->TargetMenu();
            break;
#ifdef VERSION_JP
        case 64:
#else
        case 66:
#endif
            ccMenu->DataDrainMenu();
            break;
#ifdef VERSION_JP
        case 65:
#else
        case 67:
#endif
            ccMenu->DataDrainSubMenu();
            break;
#ifdef VERSION_JP
        case 72:
#else
        case 74:
#endif
            ccMenu->StreamMenu();
            break;
#ifdef VERSION_JP
        case 66:
#else
        case 68:
#endif

            ccMenu->PartyInMenu();
            break;
#ifdef VERSION_JP
        case 67:
#else
        case 69:
#endif
            ccMenu->PartyOutMenu();
            break;
#ifdef VERSION_JP
        case 68:
#else
        case 70:
#endif
            ccMenu->PartyDisbandMenu();
            break;
#ifdef VERSION_JP
        case 69:
#else
        case 71:
#endif

            ccMenu->ChatMenu1();
            break;
#ifdef VERSION_JP
        case 70:
#else
        case 72:
#endif
            ccMenu->ChatMenu2();
            break;
#ifdef VERSION_JP
        case 71:
#else
        case 73:
#endif
            ccMenu->ChatMenu3();
            break;
#ifdef VERSION_JP
        case 73:
#else
        case 75:
#endif

            ccMenu->PersonalMenuT();
            break;
#ifdef VERSION_JP
        case 74:
#else
        case 76:
#endif
            ccMenu->PartyMenuT();
            break;
#ifdef VERSION_JP
        case 75:
#else
        case 77:
#endif
            ccMenu->PartyInMenuT();
            break;
#ifdef VERSION_JP
        case 76:
#else
        case 78:
#endif
            ccMenu->GateMenuT();
            break;
#ifdef VERSION_JP
        case 77:
#else
        case 79:
#endif
            ccMenu->GtNewMenuT();
            break;
#ifdef VERSION_JP
        case 78:
#else
        case 80:
#endif

            ccMenu->PersonalMenuTS();
            break;
#ifdef VERSION_JP
        case 79:
#else
        case 81:
#endif
            ccMenu->SkillMenuT();
            break;
#ifdef VERSION_JP
        case 80:
#else
        case 82:
#endif
            ccMenu->TargetMenuT();
            break;
#ifdef VERSION_JP
        case 81:
#else
        case 83:
#endif
            ccMenu->ChatMenuT();
            break;
#ifdef VERSION_JP
        case 82:
#else
        case 84:
#endif
            ccMenu->ItemBoxMenuT();
#ifdef VERSION_JP
        case 83:
#elif defined(VERSION_PAL)
            break;
        case 85:
#else
        case 85:
#endif
            ccMenu->ItemBoxMenuT();
            break;

#ifdef VERSION_JP
        case 84:
#else
        case 86:
#endif
            ccMenu->TransFieldMenu();
#ifndef VERSION_JP
            break;
        case 87:

            ccMenu->AreaInfoMenu();
#ifndef VERSION_US
            break;
        case 88:
            ccMenu->PgRaceMenu();
            break;
        case 89:
            ccMenu->PgRaceRankMenu();
            break;
        case 90:
            ccMenu->ItemCompleteMenu();
            break;
        case 91:
            ccMenu->ItemListMenu();
#endif
#endif
            break;
        }

        ccMenu->Disp();
    }
}

// Root lists: personal, party command, item, option
void ccMenuCtrl::SystemMenu()
{
    ccMenuList* ml;
    int i;
    int sel;
    char* str;
    ccMsgData m;

    ml = &menuList[menu];
    switch (proccess) {
    case 0:
        ExtractListNames(this);
        cmndTargetFix = 1;
        ccChangeCmndTarget(0);
        bgStatus = 1;
        switch (menu) {
        case 2:
#if defined(VERSION_KR) || defined(VERSION_PAL)
            if ((worldman->GetDungeonType() == 8 || worldman->GetDungeonType() == 9) && (game->inBattle || !eventMng->CheckOperate(14, 1))) {
                reverseHead |= 0x80;
            }
#else
            if (worldman->GetDungeonType() == 8 || worldman->GetDungeonType() == 9) {
                if (game->inBattle || !eventMng->CheckOperate(14, 1)) {
#ifdef VERSION_JP
                    reverseHead |= 0x40;
#else
                    reverseHead |= 0x80;
#endif
                }
            }
#endif
            break;
        case 1:
            if (game->inBattle || !eventMng->CheckOperate(14, 1)) {
#ifdef VERSION_JP
                reverseHead |= 0x40;
#else
                reverseHead |= 0x80;
#endif
            }
            break;
        }

        if (menu != 12) {
            if (plw.pw->condition.dead) {
                reverseHead |= 7;
            }

#if defined(VERSION_KR) || defined(VERSION_PAL)
            // Row 6 is unavailable in fields 8 and 13
            if (game->field == 8 || game->field == 13) {
                reverseHead |= 0x40;
            }
#endif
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
#ifdef VERSION_JP
        Select(0, 0);
#elif defined(VERSION_US)
        Select(0, 0, 1);
#else
        Select(0, 0, 1);
        if (menu != 12 && (game->field == 8 || game->field == 13) && ml->select == 6 && (ccSys->pad[0].push & saveData->assignPADok)) {
            ccSeOn(20);
            break;
        }
#endif
        i = OkCancelPush();
        if (i == saveData->assignPADcancel) {
            if (menuList[menu].prev == -1) {
                CloseMenu();
            }
            else {
                BackMenu();
            }
        }
        else if (i == saveData->assignPADok) {
            if (menu != 12) {
                if ((ml->select == 0 || ml->select == 1 || ml->select == 2) && plw.pw->condition.dead) {
                    menuStatus = 3;
                    proccess++;
                }
                else {
                    ChangeMenu();
                    if (ml->select == 5) {
                        firstTime = 1;
#ifndef VERSION_JP
                        equipSpcNum = 0;
#endif
                    }
                }
            }
            else {
                ChangeMenu();
            }
        }
        break;
    case 2:
        if (!menuStatus) {
#ifdef VERSION_PAL
            ccOpenInfoStr(deadInfo);
#else
            OpenInfo1(deadInfo);
#endif
            proccess++;
        }
        break;
    case 3:
        if (ccMsg->Check(0)) {
            ccMsg->Close();
            waitCount = 0;
            proccess++;
        }
        break;
    case 4:
        if (waitCount++ > 10) {
            menuStatus = 1;
            proccess = 1;
        }
        break;
    }

    if (proccess < 2) {
        sel = ml->select;
        str = 0;
        switch (menu) {
        case 0:
            if (sel >= 7) {
                sel = 8;
            }

            str = personalMenuHelp[sel];
            break;
        case 1:
#ifdef VERSION_JP
            if (sel >= 6) {
                sel = 7;
            }
#else
            if (sel == 6) {
                sel = 9;
            }
            else if (sel >= 7) {
                sel = 7;
            }
#endif

            str = personalMenuHelp[sel];
            break;
        case 2:
#ifndef VERSION_JP
            if (sel >= 6) {
                sel = 9;
            }
#endif

            str = personalMenuHelp[sel];
            break;
        case 12:
#ifdef VERSION_PAL
            if (sel < 0) {
                sel = 0;
            }
            else if (sel > 7) {
                sel = 7;
            }

            if (volumeClearFlag == 0 && (sel == 5 || sel == 6)) {
                sel++;
            }
#elif defined(VERSION_US) || defined(VERSION_KR)
            if (sel < 0) {
                sel = 0;
            }
            else if (sel > 7) {
                sel = 7;
            }
#endif

            str = optionMenuHelp[sel];
            break;
        }

#ifdef VERSION_JP
        m.emode = 0x100;
        m.str[0] = 0;
        m.str[1] = ccKanjiStrSeparate(str, 0);
        m.str[2] = ccKanjiStrSeparate(str, 1);
        m.str[3] = ccKanjiStrSeparate(str, 2);
        ccMsg->DispMsg(&m, 0);
#else
        if (str) {
            m.emode = 0x100;
            m.str[0] = 0;
            m.str[1] = ccKanjiStrSeparate(str, 0);
            m.str[2] = ccKanjiStrSeparate(str, 1);
            m.str[3] = ccKanjiStrSeparate(str, 2);
            ccMsg->DispMsg(&m, 0);
        }
#endif
    }
}

static inline ccSpcParam* SpcParamOf(ccSpcChar* cmnd)
{
    return (ccSpcParam*)cmnd->personality;
}

static int townChatAct[2] = { 9, 12 };

// Chat command per order; 8..11 (strategy page) double as tactics
static int btInChatAct[12] = { 0, 16, 17, 18, 15, 13, 14, 19, 7, 8, 9, 10 };

static inline void OpenChat(ccChar* c, char* m)
{
    ccChat->OpenChat(c, m);
}

static inline void ClampMenuIndex(short& index, const short& count)
{
    if (index > count - 1) {
        index = count - 1;
    }
}

// Town chat handles greetings. Field chat handles orders and strategy.
void ccMenuCtrl::ChatMenu()
{
    ccMenuList* ml;
    int i;
    char str[64];
#ifndef VERSION_JP
    ccSpcChar* cmnd;
#endif
    ml = &menuList[menu];

#ifndef VERSION_JP
    cmnd = 0;
#endif

    switch (proccess) {
    case 0:
        cmndTargetFix = 1;
#ifdef VERSION_JP
        ccChangeCmndTarget(0);
#else
        ccChangeCmndTarget(cmnd);
#endif
        bgStatus = 1;

        if ((ml->y = ccPartyManager.GetNum()) < 2) {
            menuStatus = 3;
            ml->disp = 4;
#ifdef VERSION_PAL
            ccOpenInfoStr(partyMenuWarn[1]);
#else
            OpenInfo2(ccKanjiStrSeparate(partyMenuWarn[1], 0), ccKanjiStrSeparate(partyMenuWarn[1], 1));
#endif
            proccess = 50;
        }
        else {
            if (game->area == 0) {
                menuStatus = 1;
#ifdef VERSION_JP
                ml->disp = 7;
                ml->x = 9;
#else
                ml->disp = 9;
                ml->pageNum = 2;
                ml->x = 12;
#endif
                ml->y = 2;
                ml->my = 2;
                ClampMenuIndex(ml->select, ml->my);
#ifndef VERSION_JP
                ClampMenuIndex(ml->page, ml->pageNum);
#endif
                ml->dy = 0;
                exceptionDisp = 1;
                proccess = 10;
            }
            else {
                menuStatus = 1;
                ml->disp = 9;
                ml->pageNum = 3;
#ifdef VERSION_PAL
                ml->x = LOCALIZED(12, 12, 12, 12, 13);
#else
                ml->x = 12;
#endif
                if (game->area != 2 || (game->area == 2 && (worldman->GetDungeonType() == 8 || worldman->GetDungeonType() == 9)) || game->inBattle
                    || !eventMng->CheckOperate(14, 1)) {
                    ml->y = 7;
                    ml->my = 7;
                }
                else {
                    ml->y = 8;
                    ml->my = 8;
                }
                ClampMenuIndex(ml->select, ml->my);
#ifndef VERSION_JP
                ClampMenuIndex(ml->page, ml->pageNum);
#endif
                exceptionDisp = 2;
                proccess = 20;
            }

#ifndef VERSION_JP
            if (firstTime) {
                for (i = 1; i < 3; i++) {
                    chatEquipStatus[i - 1] = -1;
                    if ((cmnd = static_cast<ccSpcChar*>(ccPartyManager.GetMemberChar(i)))) {
                        chatEquip[i - 1] = SpcParamOf(cmnd)->equipment;
                    }
                }
            }
#endif
        }
        break;
#ifdef VERSION_JP
    case 10:
        Select(0, 0);
        i = OkCancelPush();
        if (i == saveData->assignPADcancel) {
            CloseMenu();
        }
        else if (i == saveData->assignPADok) {
            for (i = 1; i < 3; i++) {
                ccChar* cmnd = ccPartyManager.GetMemberChar(i);
                if (cmnd) {
                    static_cast<ccSpcChar*>(cmnd)->RequestChatCmd(townChatAct[ml->select], 0, 0);
                }
            }
            OpenChat(plw.pw, ccKanjiStrSeparate(chatMenuStr, ml->select + 16));
            CloseMenu();
        }
        break;
#else
    case 10: {
        ccEquipment* eq;
        int y;
        i = ml->page;

        Select(2, 0, 1);

        if (i != ml->page) {
            kanjiAlpha = -24;
        }
        switch (ml->page) {
        case 0:
            ml->my = ml->y;
            break;
        case 1:
            if (ccPartyManager.GetNum() < 3) {
                ml->my = 1;
            }
            else {
                ml->my = 2;
            }
            if (ml->select >= ml->my) {
                ml->select = ml->my - 1;
            }
            break;
        }
        i = OkCancelPush();
        if (i == saveData->assignPADcancel) {
            for (i = 1; i < 3; i++) {
                if (chatEquipStatus[i - 1] >= 0) {
                    if ((cmnd = static_cast<ccSpcChar*>(ccPartyManager.GetMemberChar(i)))) {
                        if (!chatEquipStatus[i - 1]) {
                            eq = &SpcParamOf(cmnd)->equipment;
                            if (chatEquip[i - 1].weapon != eq->weapon || chatEquip[i - 1].head != eq->head || chatEquip[i - 1].body != eq->body
                                || chatEquip[i - 1].arm != eq->arm || chatEquip[i - 1].leg != eq->leg) {
                                cmnd->ChangeEquipReport(chatEquipStatus[i - 1]);
                            }
                        }
                        else {
                            cmnd->ChangeEquipReport(chatEquipStatus[i - 1]);
                        }
                    }
                }
            }

            CloseMenu();
        }
        else if (i == saveData->assignPADok) {
            switch (ml->page) {
            case 0:
                for (i = 1; i < 3; i++) {
                    cmnd = static_cast<ccSpcChar*>(ccPartyManager.GetMemberChar(i));
                    if (cmnd) {
                        cmnd->RequestChatCmd(townChatAct[ml->select], 0, 0);
                    }
                }
                OpenChat(plw.pw, ccKanjiStrSeparate(chatMenuStr, ml->select + 16));
                CloseMenu();
                break;
            case 1:

                y = 0;
                for (i = 1; i < 3; i++) {
                    cmnd = static_cast<ccSpcChar*>(ccPartyManager.GetMemberChar(i));
                    if (cmnd) {
                        if (y == ml->select) {
                            chatMember = ml->select;
                            menuList[71].select = 0;
                            ChangeMenu(71);
                            break;
                        }
                        y++;
                    }
                }
                break;
            }
        }
        break;
    }
#endif
    case 20: {
#ifdef VERSION_JP
        int x = ml->page;
        SelectScr(3, 0, 0);
        if (x != ml->page) {
            kanjiAlpha = -24;
        }
#else
        ccEquipment* eq;
        int y;
        i = ml->page;
        SelectScr(3, 0, 0);
        if (i != ml->page) {
            kanjiAlpha = -24;
        }
#endif
        switch (ml->page) {
        case 0:
            ml->my = ml->y;
            break;
        case 1:
            ml->my = 4;
            if (ml->select >= ml->my) {
                ml->select = ml->my - 1;
            }
            break;
        case 2:
            if (ccPartyManager.GetNum() < 3) {
                ml->my = 1;
            }
            else {
                ml->my = 2;
            }
            if (ml->select >= ml->my) {
                ml->select = ml->my - 1;
            }
            break;
        }
        i = OkCancelPush();
        if (i == saveData->assignPADcancel) {
#ifndef VERSION_JP
            for (i = 1; i < 3; i++) {
                if (chatEquipStatus[i - 1] >= 0) {
                    if ((cmnd = static_cast<ccSpcChar*>(ccPartyManager.GetMemberChar(i)))) {
                        if (!chatEquipStatus[i - 1]) {
                            eq = &SpcParamOf(cmnd)->equipment;
                            if (chatEquip[i - 1].weapon != eq->weapon || chatEquip[i - 1].head != eq->head || chatEquip[i - 1].body != eq->body
                                || chatEquip[i - 1].arm != eq->arm || chatEquip[i - 1].leg != eq->leg) {
                                cmnd->ChangeEquipReport(chatEquipStatus[i - 1]);
                            }
                        }
                        else {
                            cmnd->ChangeEquipReport(chatEquipStatus[i - 1]);
                        }
                    }
                }
            }
#endif

            CloseMenu();
        }
        else if (i == saveData->assignPADok) {
            switch (ml->page) {
            case 0:

                for (i = 1; i < 3; i++) {
#ifdef VERSION_JP
                    ccChar* cmnd = ccPartyManager.GetMemberChar(i);
#else
                    cmnd = static_cast<ccSpcChar*>(ccPartyManager.GetMemberChar(i));
#endif
                    if (cmnd) {
#ifdef VERSION_JP
                        static_cast<ccSpcChar*>(cmnd)->RequestChatCmd(btInChatAct[ml->select], 0, 0);
#else
                        cmnd->RequestChatCmd(btInChatAct[ml->select], 0, 0);
#endif
                    }
                }

#ifdef VERSION_KR
                str[0] = 0;
                ccKanjiStrcat(str, ccKanjiStrSeparate(chatActionStr[0], 5), -1);
                ccKanjiStrcat(str, ccKanjiStrSeparate(chatMenuStr, ml->select), -1);
#else
                strcpy(str, ccKanjiStrSeparate(chatActionStr[0], 5));
                strcat(str, ccKanjiStrSeparate(chatMenuStr, ml->select));
#endif
                OpenChat(plw.pw, str);
                CloseMenu();
                break;
            case 1:

                if (ml->select < 4) {
                    for (i = 1; i < 3; i++) {
#ifdef VERSION_JP
                        ccChar* cmnd = ccPartyManager.GetMemberChar(i);
#else
                        cmnd = static_cast<ccSpcChar*>(ccPartyManager.GetMemberChar(i));
#endif
                        if (cmnd) {
#ifdef VERSION_JP
                            static_cast<ccSpcChar*>(cmnd)->RequestChatCmd(btInChatAct[ml->select + 8], 0, 0);
#else
                            cmnd->RequestChatCmd(btInChatAct[ml->select + 8], 0, 0);
#endif
                        }
                    }

#ifdef VERSION_KR
                    str[0] = 0;
                    ccKanjiStrcat(str, ccKanjiStrSeparate(chatActionStr[0], 5), -1);
                    ccKanjiStrcat(str, ccKanjiStrSeparate(chatMenuStr, ml->select + 8), -1);
                    ccKanjiStrcat(str, ccKanjiStrSeparate(chatActionStr[0], 6), -1);
#else
                    strcpy(str, ccKanjiStrSeparate(chatActionStr[0], 5));
                    strcat(str, ccKanjiStrSeparate(chatMenuStr, ml->select + 8));
                    strcat(str, ccKanjiStrSeparate(chatActionStr[0], 6));
#endif
                    OpenChat(plw.pw, str);
                    SetTactics(saveData, btInChatAct[ml->select + 8]);
                    CloseMenu();
                }
                break;
            case 2:

#ifdef VERSION_JP
                int y = 0;
#else
                y = 0;
#endif
                for (i = 1; i < 3; i++) {
#ifdef VERSION_JP
                    ccChar* cmnd = ccPartyManager.GetMemberChar(i);
#else
                    cmnd = static_cast<ccSpcChar*>(ccPartyManager.GetMemberChar(i));
#endif
                    if (cmnd) {
                        if (y == ml->select) {
                            chatMember = ml->select;
#ifdef VERSION_JP
                            menuList[69].select = 0;
                            ChangeMenu(69);
#else
                            menuList[71].select = 0;
                            ChangeMenu(71);
#endif
                            break;
                        }
                        y++;
                    }
                }
                break;
            }
        }

        break;
    }
    case 50:
        if (ccMsg->Check(0)) {
            ccMsg->Close();
            CloseMenu();
        }
        break;
    }

    if (proccess < 50) {
        char* strH;
        ccMsgData m;
        i = 0;
        switch (exceptionDisp) {
        case 1:
#ifdef VERSION_JP
            i = ml->select + 14;
#else
            switch (ml->page) {
            case 0:
                i = ml->select + 14;
                break;
            case 1:
                i = 16;
                break;
            }
#endif
            break;
        case 2:
#ifdef VERSION_JP
            if (ml->page == 0) {
                i = ml->select;
            }
            else if (ml->page == 1) {
                i = ml->select + 8;
            }
            else if (ml->page == 2) {
                i = 16;
            }
#else
            switch (ml->page) {
            case 0:
                i = ml->select;
                break;
            case 1:
                i = ml->select + 8;
                break;
            case 2:
                i = 16;
                break;
            }
#endif
            break;
        }
        strH = chatMenuHelp[i];

        m.emode = 0x100;
        m.str[0] = 0;
        m.str[1] = ccKanjiStrSeparate(strH, 0);
        m.str[2] = ccKanjiStrSeparate(strH, 1);
        m.str[3] = ccKanjiStrSeparate(strH, 2);
        ccMsg->DispMsg(&m, 0);
    }
}

// Pages: skill orders, tactics, members
void ccMenuCtrl::ChatMenuDisp()
{
    ccMenuList* ml;
    char str[177];
    int y;
    int i;
    ml = &menuList[menu];

    y = 0;
    i = 0;

    if (kanjiAlpha <= 0) {
        return;
    }
    switch (exceptionDisp) {
    case 1:

#ifdef VERSION_JP
        str[0] = 0;
        ccKanjiStrcat(str, ccKanjiStrSeparate(chatMenuStr, 16), MENU_TEXT_COLUMNS);
        ccKanjiStrcat(str, ccKanjiStrSeparate(chatMenuStr, 17), MENU_TEXT_COLUMNS);
        menuKanji->Extract(str);
#else
        menuKanji->Extract(ccKanjiStrSeparate(chatMenuTag, ml->page + 1));

        switch (ml->page) {
        case 0:
            for (i = 0; i < 2; i++) {
                if (reverseHead & (1 << i)) {
                    settingKanji[i]->SetColor(0);
                }
                else {
                    settingKanji[i]->SetColor(7);
                }
                settingKanji[i]->SetAlpha(kanjiAlpha);
                settingKanji[i]->SetPos(53.0f, i * 20 + 112);
                settingKanji[i]->Disp(ccKanjiStrSeparate(chatMenuStr, i + 16));
                settingKanjiSend[i] = 0;
            }
            break;
        case 1: {
            ccChar* cmnd;
            for (i = 1; i < 3; i++) {
                cmnd = ccPartyManager.GetMemberChar(i);
                if (cmnd) {
                    str[0] = 0;
                    ccKanjiStrcat(str, cmnd->base->name, MENU_TEXT_COLUMNS);
                    settingKanji[y]->Extract(str);
                    if (reverseHead & (1 << y)) {
                        settingKanji[y]->SetColor(0);
                    }
                    else {
                        settingKanji[y]->SetColor(7);
                    }
                    settingKanji[y]->SetAlpha(kanjiAlpha);
                    settingKanji[y]->SetClm(MENU_TEXT_COLUMNS, 0, 0, 1);
                    settingKanji[y]->SetPos(53.0f, y * 20 + 112);
                    settingKanji[y]->MakePacket(0, 1);
                    y++;
                }
            }
            break;
        }
        }
#endif
        break;
    case 2:
#ifdef VERSION_JP
        switch (ml->page) {
        case 0:
            int mn;
            mn = 8;
            if (game->area != 2 || (game->area == 2 && (worldman->GetDungeonType() == 8 || worldman->GetDungeonType() == 9)) || game->inBattle
                || !eventMng->CheckOperate(14, 1)) {
                mn = 7;
            }
            for (i = 0; i < mn; i++) {
                if (reverseHead & (1 << i)) {
                    settingKanji[y]->SetColor(0);
                }
                else {
                    settingKanji[y]->SetColor(7);
                }
                settingKanji[y]->SetAlpha(kanjiAlpha);
                settingKanji[y]->SetPos(53.0f, y * 20 + 112);
                settingKanji[y]->Disp(ccKanjiStrSeparate(chatMenuStr, i));
                y++;
            }
            break;
        case 1:
            for (i = 8; i < 12; i++) {
                if (reverseHead & (1 << i)) {
                    settingKanji[y]->SetColor(0);
                }
                else if (btInChatAct[i] == saveData->GetTactics()) {
                    settingKanji[y]->SetColor(6);
                }
                else {
                    settingKanji[y]->SetColor(7);
                }
                settingKanji[y]->SetAlpha(kanjiAlpha);
                settingKanji[y]->SetPos(53.0f, y * 20 + 112);
                settingKanji[y]->Disp(ccKanjiStrSeparate(chatMenuStr, i));
                y++;
            }
            break;
        case 2: {
            ccChar* cmnd;
            for (i = 1; i < 3; i++) {
                cmnd = ccPartyManager.GetMemberChar(i);
                if (cmnd) {
                    str[0] = 0;
                    ccKanjiStrcat(str, cmnd->base->name, MENU_TEXT_COLUMNS);
                    settingKanji[y]->Extract(str);
                    if (reverseHead & (1 << y)) {
                        settingKanji[y]->SetColor(0);
                    }
                    else {
                        settingKanji[y]->SetColor(7);
                    }
                    settingKanji[y]->SetAlpha(kanjiAlpha);
                    settingKanji[y]->SetClm(MENU_TEXT_COLUMNS, 0, 0, 1);
                    settingKanji[y]->SetPos(53.0f, y * 20 + 112);
                    settingKanji[y]->MakePacket(0, 1);
                    y++;
                }
            }
            break;
        }
        }
#endif

        menuKanji->Extract(ccKanjiStrSeparate(chatMenuTag, ml->page));

#ifndef VERSION_JP
        switch (ml->page) {
        case 0:
            int mn;
            mn = 8;
            if (game->area != 2 || (game->area == 2 && (worldman->GetDungeonType() == 8 || worldman->GetDungeonType() == 9)) || game->inBattle
                || !eventMng->CheckOperate(14, 1)) {
                mn = 7;
            }
            for (i = 0; i < mn; i++) {
                if (reverseHead & (1 << i)) {
                    settingKanji[y]->SetColor(0);
                }
                else {
                    settingKanji[y]->SetColor(7);
                }
                settingKanji[y]->SetAlpha(kanjiAlpha);
                settingKanji[y]->SetPos(53.0f, y * 20 + 112);
                settingKanji[y]->Disp(ccKanjiStrSeparate(chatMenuStr, i));
                settingKanjiSend[y] = 0;
                y++;
            }
            break;
        case 1:
            for (i = 8; i < 12; i++) {
                if (reverseHead & (1 << i)) {
                    settingKanji[y]->SetColor(0);
                }
                else if (btInChatAct[i] == saveData->GetTactics()) {
                    settingKanji[y]->SetColor(6);
                }
                else {
                    settingKanji[y]->SetColor(7);
                }
                settingKanji[y]->SetAlpha(kanjiAlpha);
                settingKanji[y]->SetPos(53.0f, y * 20 + 112);
                settingKanji[y]->Disp(ccKanjiStrSeparate(chatMenuStr, i));
                settingKanjiSend[y] = 0;
                y++;
            }
            break;
        case 2: {
            ccChar* cmnd;
            for (i = 1; i < 3; i++) {
                cmnd = ccPartyManager.GetMemberChar(i);
                if (cmnd) {
                    str[0] = 0;
                    ccKanjiStrcat(str, cmnd->base->name, MENU_TEXT_COLUMNS);
                    settingKanji[y]->Extract(str);
                    if (reverseHead & (1 << y)) {
                        settingKanji[y]->SetColor(0);
                    }
                    else {
                        settingKanji[y]->SetColor(7);
                    }
                    settingKanji[y]->SetAlpha(kanjiAlpha);
                    settingKanji[y]->SetClm(MENU_TEXT_COLUMNS, 0, 0, 1);
                    settingKanji[y]->SetPos(53.0f, y * 20 + 112);
                    settingKanji[y]->MakePacket(0, 1);
                    y++;
                }
            }
            break;
        }
        }
#endif
        break;
    }
}

// Orders for the chosen party member
void ccMenuCtrl::ChatMenu1()
{
    ccMenuList* ml;
#ifdef VERSION_PAL
    char str[129];
#else
    char str[64];
#endif
    int i;
#ifdef VERSION_JP
    ccChar* cmnd;
#else
    ccSpcChar* cmnd;
#endif
    ml = &menuList[menu];

    cmnd = 0;
    int y;
#ifndef VERSION_JP
    int pn;
#endif
    y = 0;
#ifndef VERSION_JP
    pn = -1;
#endif
    for (i = 1; i < 3; i++) {
#ifdef VERSION_JP
        cmnd = ccPartyManager.GetMemberChar(i);
#else
        cmnd = (ccSpcChar*)ccPartyManager.GetMemberChar(i);
#endif
        if (cmnd) {
            if (y == chatMember) {
#ifndef VERSION_JP
                pn = i - 1;
#endif
                break;
            }
            y++;
        }
    }

    switch (proccess) {
    case 0:
        if (!cmnd) {
            BackMenu();
            break;
        }

        ml->disp = 7;
        menuStatus = 1;
        str[0] = 0;
#ifdef VERSION_JP
        if (game->inBattle) {
            ccKanjiStrcat(str, ccKanjiStrSeparate(chatMenuStr, 14), MENU_TEXT_COLUMNS);
            ccKanjiStrcat(str, ccKanjiStrSeparate(chatMenuStr, 15), MENU_TEXT_COLUMNS);
            ccKanjiStrcat(str, ccKanjiStrSeparate(chatMenuStr, 12), MENU_TEXT_COLUMNS);
            ccKanjiStrcat(str, ccKanjiStrSeparate(chatMenuStr, 13), MENU_TEXT_COLUMNS);
            ml->y = 4;
            if (cmnd->condition.dead) {
                reverseHead |= 0xC;
            }
        }
#else
#ifdef VERSION_US
        if (game->area == 0) {
            ccKanjiStrcat(str, ccKanjiStrSeparate(chatMenuStr, 18), MENU_TEXT_COLUMNS);
            ml->y = 1;

            if (cmnd->CheckChangeEquip()) {
                reverseHead |= 1;
            }
        }
#else
        if (game->GetArea() == 0) {
            ccKanjiStrcat(str, ccKanjiStrSeparate(chatMenuStr, 18), MENU_TEXT_COLUMNS);
            ml->y = 1;

            if (cmnd->CheckChangeEquip()) {
                reverseHead |= 1;
            }
        }
#endif
        else if (game->inBattle) {
            ccKanjiStrcat(str, ccKanjiStrSeparate(chatMenuStr, 13), MENU_TEXT_COLUMNS);
            ccKanjiStrcat(str, ccKanjiStrSeparate(chatMenuStr, 18), MENU_TEXT_COLUMNS);
            ccKanjiStrcat(str, ccKanjiStrSeparate(chatMenuStr, 1), MENU_TEXT_COLUMNS);
            ccKanjiStrcat(str, ccKanjiStrSeparate(chatMenuStr, 12), MENU_TEXT_COLUMNS);
            ccKanjiStrcat(str, ccKanjiStrSeparate(chatMenuStr, 14), MENU_TEXT_COLUMNS);
            ccKanjiStrcat(str, ccKanjiStrSeparate(chatMenuStr, 15), MENU_TEXT_COLUMNS);
            ml->y = 6;
            if (cmnd->condition.dead) {
                reverseHead |= 0xD;
            }

            if (cmnd->CheckChangeEquip()) {
                reverseHead |= 2;
            }
        }
#endif
        else {
#ifdef VERSION_JP
            ccKanjiStrcat(str, ccKanjiStrSeparate(chatMenuStr, 13), MENU_TEXT_COLUMNS);
            ml->y = 1;
#else
            ccKanjiStrcat(str, ccKanjiStrSeparate(chatMenuStr, 13), MENU_TEXT_COLUMNS);
            ccKanjiStrcat(str, ccKanjiStrSeparate(chatMenuStr, 18), MENU_TEXT_COLUMNS);
            ccKanjiStrcat(str, ccKanjiStrSeparate(chatMenuStr, 1), MENU_TEXT_COLUMNS);
            ml->y = 3;
#endif
            if (cmnd->condition.dead) {
#ifdef VERSION_JP
                reverseHead |= 1;
#else
                reverseHead |= 5;
#endif
            }

#ifndef VERSION_JP
            if (cmnd->CheckChangeEquip()) {
                reverseHead |= 2;
            }
#endif
        }
        menuKanji->Extract(str);

        if (ml->select >= ml->y) {
            ml->select = ml->y - 1;
        }
        if (ml->select < 0) {
            ml->select = 0;
        }
        proccess++;
        break;
    case 1:

#ifdef VERSION_JP
        Select(0, 0);
#else
        Select(0, 0, 1);
#endif

        i = OkCancelPush();
        if (i == saveData->assignPADcancel) {
            BackMenu();
        }
        else if (i == saveData->assignPADok) {
#ifdef VERSION_JP
            if (game->inBattle) {
                if ((ml->select == 2 || ml->select == 3) && cmnd->condition.dead) {
                    menuStatus = 3;
                    proccess = 10;
                    break;
                }
            }
            else if (ml->select == 0 && cmnd->condition.dead) {
                menuStatus = 3;
                proccess = 10;
                break;
            }

            if (game->inBattle) {
                switch (ml->select) {
                case 0:
                    chatAction = 3;
                    break;
                case 1:
                    chatAction = 4;
                    break;
                case 2:
                    chatAction = 11;
                    break;
                case 3:
                    chatAction = 5;
                    break;
                }
            }
#else
#ifdef VERSION_US
            if (game->area == 0) {
#else
            if (game->GetArea() == 0) {
#endif
                if (ml->select == 0) {
                    {
                        int chk;
                        chk = cmnd->CheckChangeEquip();
                        if (pn >= 0) {
                            chatEquipStatus[pn] = chk;
                        }
                        if (chk == 7) {
                            menuStatus = 3;
                            waitCount = 1;
                            proccess = 10;
                            break;
                        }
                        if (chk) {
                            menuStatus = 3;
                            waitCount = 2;
                            proccess = 10;
                            break;
                        }
                    }
                }
            }
            else if (game->inBattle) {
                if (ml->select == 0 || ml->select == 2 || ml->select == 3) {
                    if (cmnd->condition.dead) {
                        menuStatus = 3;
                        waitCount = 0;
                        proccess = 10;
                        return;
                    }
                }
                else if (ml->select == 1) {
                    {
                        int chk;
                        chk = cmnd->CheckChangeEquip();
                        if (pn >= 0) {
                            chatEquipStatus[pn] = chk;
                        }
                        if (chk == 7) {
                            menuStatus = 3;
                            waitCount = 1;
                            proccess = 10;
                            return;
                        }
                        if (chk) {
                            menuStatus = 3;
                            waitCount = 2;
                            proccess = 10;
                            return;
                        }
                    }
                }
            }
            else {
                if (ml->select == 0 || ml->select == 2) {
                    if (cmnd->condition.dead) {
                        menuStatus = 3;
                        waitCount = 0;
                        proccess = 10;
                        return;
                    }
                }
                else if (ml->select == 1) {
                    {
                        int chk;
                        chk = cmnd->CheckChangeEquip();
                        if (pn >= 0) {
                            chatEquipStatus[pn] = chk;
                        }
                        if (chk == 7) {
                            menuStatus = 3;
                            waitCount = 1;
                            proccess = 10;
                            return;
                        }
                        if (chk) {
                            menuStatus = 3;
                            waitCount = 2;
                            proccess = 10;
                            return;
                        }
                    }
                }
            }

#ifdef VERSION_US
            if (game->area == 0) {
                chatAction = 20;
            }
#else
            if (game->GetArea() == 0) {
                chatAction = 20;
            }
#endif
            else if (game->inBattle) {
                switch (ml->select) {
                case 0:
                    chatAction = 5;
                    break;
                case 1:
                    chatAction = 20;
                    break;
                case 2:
                    chatAction = 16;
                    break;
                case 3:
                    chatAction = 11;
                    break;
                case 4:
                    chatAction = 3;
                    break;
                case 5:
                    chatAction = 4;
                    break;
                }
            }
#endif
            else {
#ifdef VERSION_JP
                chatAction = 5;
#else
                switch (ml->select) {
                case 0:
                    chatAction = 5;
                    break;
                case 1:
                    chatAction = 20;
                    break;
                case 2:
                    chatAction = 16;
                    break;
                }
#endif
            }

            chatSkill = -1;
            int y;
            y = 0;
            switch (chatAction) {
            case 11:
#ifdef VERSION_JP
                menuList[71].select = 0;
                menuList[71].dy = 0;
                ChangeMenu(71);
                break;
            case 3:
#else
                menuList[73].select = 0;
                menuList[73].dy = 0;
                ChangeMenu(73);
                break;
            case 16: {
                ccChar* cmnd;
                str[0] = 0;
                for (i = 1; i < 3; i++) {
                    cmnd = ccPartyManager.GetMemberChar(i);
                    if (cmnd) {
                        if (chatMember == y) {
                            ((ccSpcChar*)cmnd)->RequestChatCmd(chatAction, 0, 0);
                            strcat(str, cmnd->base->name);
                            break;
                        }
                        y++;
                    }
                }
                strcat(str, ccKanjiStrSeparate(chatActionStr[0], 0));
                strcat(str, ccKanjiStrSeparate(chatActionStr[0], 9));
                OpenChat(plw.pw, str);
                CloseMenu();
                break;
            }
            case 3: {
                ccChar* cmnd;
                str[0] = 0;
                for (i = 1; i < 3; i++) {
                    cmnd = ccPartyManager.GetMemberChar(i);
                    if (cmnd) {
                        if (chatMember == y) {
                            ((ccSpcChar*)cmnd)->RequestChatCmd(chatAction, 0, 0);
                            strcat(str, cmnd->base->name);
                            break;
                        }
                        y++;
                    }
                }
                strcat(str, ccKanjiStrSeparate(chatActionStr[0], 0));
                strcat(str, ccKanjiStrSeparate(chatActionStr[0], 7));
                OpenChat(plw.pw, str);
                CloseMenu();
                break;
            }
#endif
            case 4: {
                ccChar* cmnd;
                str[0] = 0;
                for (i = 1; i < 3; i++) {
                    cmnd = ccPartyManager.GetMemberChar(i);
                    if (cmnd) {
                        if (chatMember == y) {
                            ((ccSpcChar*)cmnd)->RequestChatCmd(chatAction, 0, 0);
                            strcat(str, cmnd->base->name);
                            break;
                        }
                        y++;
                    }
                }
                strcat(str, ccKanjiStrSeparate(chatActionStr[0], 0));
#ifdef VERSION_JP
                strcat(str, ccKanjiStrSeparate(chatActionStr[0], ml->select + 7));
#else
                strcat(str, ccKanjiStrSeparate(chatActionStr[0], 8));
#endif
                OpenChat(plw.pw, str);
                CloseMenu();
                break;
            }
            case 5:
#ifdef VERSION_JP
                menuList[70].select = 0;
                menuList[70].dy = 0;
                ChangeMenu(70);
                break;
#else
                menuList[72].select = 0;
                menuList[72].dy = 0;
                ChangeMenu(72);
                break;
            case 20: {
                ccChar* cmnd;
                for (i = 1; i < 3; i++) {
                    cmnd = ccPartyManager.GetMemberChar(i);
                    if (cmnd) {
                        if (chatMember == y) {
                            equipSpcNum = cmnd->base->id;
                            ChangeMenu(63);
                            firstTime = 1;
                            break;
                        }
                        y++;
                    }
                }
                break;
            }
#endif
            }
        }

        i = 0;
#ifdef VERSION_JP
        if (game->inBattle) {
            i += ml->select + 10;
        }
#else
#ifdef VERSION_US
        if (game->area == 0) {
            i = 17;
        }
#else
        if (game->GetArea() == 0) {
            i = 17;
        }
#endif
        else if (game->inBattle) {
            i += ml->select + 10;
            switch (ml->select) {
            case 0:
                i = 13;
                break;
            case 1:
                i = 17;
                break;
            case 2:
                i = 18;
                break;
            case 3:
                i = 12;
                break;
            case 4:
                i = 10;
                break;
            case 5:
                i = 11;
                break;
            }
        }
#endif
        else {
#ifdef VERSION_JP
            i = 13;
#else
            switch (ml->select) {
            case 0:
                i = 13;
                break;
            case 1:
                i = 17;
                break;
            case 2:
                i = 18;
                break;
            }
#endif
        }
        char* strc;
        ccMsgData m;
        strc = chatMenuHelp[i];

        m.emode = 0x100;
        m.str[0] = 0;
        m.str[1] = ccKanjiStrSeparate(strc, 0);
        m.str[2] = ccKanjiStrSeparate(strc, 1);
        m.str[3] = ccKanjiStrSeparate(strc, 2);
        ccMsg->DispMsg(&m, 0);
        break;
    case 10:
        if (menuStatus == 0) {
#ifdef VERSION_JP
            ccMsg->OpenInfo(ccKanjiStrSeparate(deadInfo, 0), 0, 0, 0, -1, -1);
#else
            if (waitCount == 0) {
#ifdef VERSION_PAL
                ccOpenInfoStr(deadInfo);
#else
                ccMsg->OpenInfo(ccKanjiStrSeparate(deadInfo, 0), 0, 0, 0, -1, -1);
#endif
            }
            else {
                OpenInfo2(ccKanjiStrSeparate(chatMenuWarn[waitCount], 0), ccKanjiStrSeparate(chatMenuWarn[waitCount], 1));
            }
#endif
            proccess++;
        }
        break;
    case 11:
        if (ccMsg->Check(0)) {
            ccMsg->Close();
            waitCount = 0;
            proccess++;
        }
        break;
    case 12:
        if (waitCount++ > 6) {
            proccess = 0;
        }
        break;
    }
}

// Picks the skill a member is ordered to use
void ccMenuCtrl::ChatMenu2()
{
    ccMenuList* ml;
    short sl[20];
    int i;
    int y;
    ccChar* cmnd;
    short* sl0;
    int x;
    ml = &menuList[menu];

    y = 0;
    cmnd = 0;
    for (i = 1; i < 3; i++) {
        cmnd = ccPartyManager.GetMemberChar(i);
        if (cmnd) {
            if (chatMember == y) {
                break;
            }
            y++;
        }
    }

    switch (proccess) {
    case 0:
        if (!cmnd) {
            BackMenu();
            break;
        }

#ifdef VERSION_JP
        menuStatus = 1;
        sl0 = saveData->GetSkillList(cmnd->base->id);
#elif defined(VERSION_US)
        sl0 = SkillListOf(saveData, cmnd->base->id);
#else
        sl0 = saveData->GetSkillList(cmnd->base->id);
#endif
        y = 0;
        for (i = 0; i < 20; i++) {
            if (sl0[i] >= 0) {
                y++;
            }
        }
        if (y <= 0) {
#ifdef VERSION_JP
            OpenInfo1(chatMenuWarn);
            proccess = 10;
#else
            OpenInfo1(chatMenuWarn[0]);
            proccess = 11;
#endif
            break;
        }
        exceptionDisp = 1;
        ml->pageNum = 5;
#ifndef VERSION_JP
        menuStatus = 1;
#endif
        bgStatus = 1;

        if (ml->page >= ml->pageNum) {
            ml->page = ml->pageNum - 1;
        }
        if (ml->page < 0) {
            ml->page = 0;
        }
        SetSkillList(cmnd->base->id, ml->page, sl, 1);
        proccess++;

        break;
    case 1:

        x = ml->page;
        SelectScr(ml->pageNum, 0, 0);
        if (x != ml->page) {
            kanjiAlpha = 0;
        }

        SetSkillList(cmnd->base->id, ml->page, sl, 1);
        {
            int i;
            i = OkCancelPush();
            if (i == saveData->assignPADcancel) {
                BackMenu();
                break;
            }
            if (i == saveData->assignPADok) {
                if (sl[ml->select] >= 0) {
                    if (ccGetSkillParam(sl[ml->select])->cost > cmnd->GetSP()) {
                        menuStatus = 3;
                        waitCount = 1;
                        proccess = 10;
                    }
                    else {
                        chatSkill = sl[ml->select];
#ifdef VERSION_JP
                        ChangeMenu(71);
#else
                        ChangeMenu(73);
#endif
                        break;
                    }
                }
            }
        }
        ccMsgData m;
        ccSkillParam* skp;
        m.emode = 0x100;
        if (sl[ml->select] >= 0) {
            skp = ccGetSkillParam(sl[ml->select]);
            m.str[0] = skp->name;
            m.str[1] = ccKanjiStrSeparate(skp->str, 0);
            m.str[2] = ccKanjiStrSeparate(skp->str, 1);
            m.str[3] = ccKanjiStrSeparate(skp->str, 2);
        }
        else {
            m.str[0] = 0;
            m.str[1] = 0;
            m.str[2] = 0;
            m.str[3] = 0;
        }
        ccMsg->DispMsg(&m, 0);
        break;
    case 10:

        if (!menuStatus) {
#ifdef VERSION_PAL
            ccOpenInfoStr(skillMenuHelp[waitCount]);
#else
            ccMsg->OpenInfo(ccKanjiStrSeparate(skillMenuHelp[waitCount], 0), 0, 0, 0, -1, -1);
#endif
            proccess++;
        }
        break;
    case 11:

        if (ccMsg->Check(0)) {
            ccMsg->Close();
            waitCount = 0;
            proccess++;
        }
        break;
    case 12:
        if (waitCount++ > 6) {
#ifdef VERSION_JP
            proccess = 0;
#else
            BackMenu();
#endif
        }
        break;
    }
}

// Picks the order's target; area skills fill subTarget
void ccMenuCtrl::ChatMenu3()
{
    ccMenuList* ml;
    char str[177];
    int i;
    int y;
#ifdef VERSION_JP
    ccChar* cmnd;
#elif defined(VERSION_US)
    ccChar* cmnd;
    ccChar* cmndc;
#else
    ccChar* cmndc;
    ccChar* cmnd;
#endif
    ccChar* clist[16];
    sceVu0FVECTOR pos;
    ccCondition* con;
#ifndef VERSION_JP
    ccSkillParam* spm;
    ccChar* cmndt;
    sceVu0FVECTOR pos0;
    sceVu0FVECTOR pos1;
    float dist;
#endif
    char* strc;
    ccMsgData m;

    ml = &menuList[menu];
#ifdef VERSION_US
    y = 0;
    cmnd = 0;
    for (i = 1; i < 3; i++) {
        cmnd = ccPartyManager.GetMemberChar(i);
        if (cmnd) {
            if (chatMember == y) {
                break;
            }

            y++;
        }
    }

    y = 0;
    for (i = 0; i < 16; i++) {
        clist[i] = 0;
    }

    if (chatSkill >= 0 && (ccGetSkillParam(chatSkill)->targetType & 3)) {
        for (i = 0; i < 3; i++) {
            cmndc = ccPartyManager.GetMemberChar(i);
            if (cmndc) {
                // Skill 180 revives: it lists only the dead
                con = cmndc->GetCondition();
                if (chatSkill == 180) {
                    if (con->dead == 0 || con->dead == 5) {
                        continue;
                    }
                }
                else if (con->dead != 0) {
                    continue;
                }

                clist[y] = cmndc;
                y++;
            }
        }
    }
    else {
        cmndc = cmndSortRoot;
        for (; cmndc; cmndc = cmndc->cmndSort) {
            if (cmndc->cmndDist <= 2200.0f) {
                con = cmndc->GetCondition();
                if ((cmndc->base->type & 0xE0) && con->dead == 0) {
                    sceVu0CopyVector(pos, cmndc->pos);
                    if (ccCheckCameraDeg(pos, 0x1400)) {
                        clist[y] = cmndc;
                        y++;
                        if (y >= 16) {
                            break;
                        }
                    }
                }
            }
        }
    }
#elif defined(VERSION_KR) || defined(VERSION_PAL)
    y = 0;
    cmndc = 0;
    for (i = 1; i < 3; i++) {
        cmndc = ccPartyManager.GetMemberChar(i);
        if (cmndc) {
            if (chatMember == y) {
                break;
            }

            y++;
        }
    }

    y = 0;
    for (i = 0; i < 16; i++) {
        clist[i] = 0;
    }

    if (chatSkill >= 0 && (ccGetSkillParam(chatSkill)->targetType & 3)) {
        for (i = 0; i < 3; i++) {
            ccChar* c = ccPartyManager.memberChar[i];
            if (c) {
                // Skill 180 revives: it lists only the dead
                con = c->GetCondition();
                if (chatSkill == 180) {
                    if (con->dead == 0 || con->dead == 5) {
                        continue;
                    }
                }
                else if (con->dead != 0) {
                    continue;
                }

                clist[y] = c;
                y++;
            }
        }
    }
    else {
        for (cmnd = cmndSortRoot; cmnd; cmnd = cmnd->cmndSort) {
            if (cmnd->cmndDist <= 2200.0f) {
                con = cmnd->GetCondition();
                if ((cmnd->base->type & 0xE0) && con->dead == 0) {
                    sceVu0CopyVector(pos, cmnd->pos);
                    if (ccCheckCameraDeg(pos, 0x1400)) {
                        clist[y] = cmnd;
                        y++;
                        if (y >= 16) {
                            break;
                        }
                    }
                }
            }
        }
    }
#endif

    switch (proccess) {
    case 0:
        ml->disp = 4;
#ifdef VERSION_JP
        ml->select = ml->dy = ml->my = ml->y = 0;

        i = 0;
        if (chatSkill >= 0) {
            if (ccGetSkillParam(chatSkill)->targetType & 3) {
                i = 1;
            }
        }
        cmnd = cmndSortRoot;
        if (i) {
            for (i = 0; i < 3; i++) {
                cmnd = ccPartyManager.GetMemberChar(i);
                if (cmnd) {
                    con = cmnd->GetCondition();
                    if (chatSkill == 180) {
                        if (con->dead == 0 || con->dead == 5) {
                            continue;
                        }
                    }
                    else if (con->dead != 0) {
                        continue;
                    }
                    ml->my++;
                }
            }
        }
        else {
            for (i = 0; i < 16; i++) {
                if (!cmnd || !(cmnd->cmndDist <= 2200.0f)) {
                    break;
                }
                con = cmnd->GetCondition();
                if ((cmnd->base->type & 0xE0) && con->dead == 0) {
                    sceVu0CopyVector(pos, cmnd->pos);
                    if (ccCheckCameraDeg(pos, 0x1400)) {
                        ml->my++;
                    }
                }
                cmnd = cmnd->cmndSort;
            }
        }
#else
        ml->select = 0;
        ml->dy = 0;
        ml->my = y;
        ml->y = 0;
#endif
        if (ml->my <= 0) {
            OpenInfo1(targetMenuWarn);
            proccess = 10;
            break;
        }

        if (ml->my > 8) {
            ml->y = 8;
        }
        else {
            ml->y = ml->my;
        }

        ml->disp = 6;
        menuStatus = 1;
        bgStatus = 3;
        proccess++;
    case 1:
        str[0] = 0;
#ifdef VERSION_JP
        y = 0;
        i = 0;
        if (chatSkill >= 0) {
            if (ccGetSkillParam(chatSkill)->targetType & 3) {
                i = 1;
            }
        }
        cmnd = cmndSortRoot;
        if (i) {
            for (i = 0; i < 3; i++) {
                cmnd = ccPartyManager.GetMemberChar(i);
                if (cmnd) {
                    con = cmnd->GetCondition();
                    if (chatSkill == 180) {
                        if (con->dead == 0 || con->dead == 5) {
                            continue;
                        }
                    }
                    else if (con->dead != 0) {
                        continue;
                    }
                    ccKanjiStrcat(str, cmnd->base->name, MENU_TEXT_COLUMNS);
                    clist[y++] = cmnd;
                }
            }
        }
        else {
            for (i = 0; i < 16; i++) {
                if (!cmnd || !(cmnd->cmndDist <= 2200.0f)) {
                    break;
                }
                con = cmnd->GetCondition();
                if ((cmnd->base->type & 0xE0) && con->dead == 0) {
                    sceVu0CopyVector(pos, cmnd->pos);
                    if (ccCheckCameraDeg(pos, 0x1400)) {
                        if (ml->dy <= y) {
                            ccKanjiStrcat(str, cmnd->base->name, MENU_TEXT_COLUMNS);
                            clist[y] = cmnd;
                        }
                        y++;
                        if (y - ml->dy >= 8) {
                            break;
                        }
                    }
                }
                cmnd = cmnd->cmndSort;
            }
        }
#else
        for (i = 0; i < 16; i++) {
            if (ml->dy <= i) {
                ccKanjiStrcat(str, clist[i]->base->name, MENU_TEXT_COLUMNS);
            }

            if (i - ml->dy >= ml->y - 1) {
                break;
            }
        }
#endif

        menuKanji->Extract(str);
        SelectScr(0, 0, 0);
#ifdef VERSION_JP
        ccChangeCmndTarget(clist[ml->select]);
#elif defined(VERSION_US)
        cmndt = clist[ml->select];
        ccChangeCmndTarget(cmndt);
        spm = ccGetSkillParam(chatSkill);
        if (spm->type & 0x6000) {
            sceVu0CopyVector(pos0, cmndTarget->posP);
            if (cmndTarget->base->type & 6) {
                cmndc = cmndPcRoot;
            }
            else if (cmndTarget->base->type & 0xE0) {
                cmndc = cmndEneRoot;
            }
            else {
                cmndc = cmndObjRoot;
            }

            i = 0;
            for (; cmndc; cmndc = cmndc->cmndLink) {
                if (cmndc != cmndTarget && cmndc->condition.dead == 0) {
                    sceVu0CopyVector(pos1, cmndc->posP);
                    sceVu0SubVector(pos1, pos1, pos0);
                    pos1[2] = 0.0f;
                    pos1[3] = 1.0f;
                    dist = sqrtf(sceVu0InnerProduct(pos1, pos1));
                    if (dist <= spm->targetRange + BaseOf(cmndc)->width) {
                        subTarget[i] = cmndc;
                        i++;
                        if (i >= 16) {
                            break;
                        }
                    }
                }
            }
        }
#else
        cmndt = clist[ml->select];
        ccChangeCmndTarget(cmndt);
        spm = ccGetSkillParam(chatSkill);
        if (spm->type & 0x6000) {
            sceVu0CopyVector(pos0, cmndTarget->posP);
            if (cmndTarget->base->type & 6) {
                cmnd = cmndPcRoot;
            }
            else if (cmndTarget->base->type & 0xE0) {
                cmnd = cmndEneRoot;
            }
            else {
                cmnd = cmndObjRoot;
            }

            for (i = 0; cmnd; cmnd = cmnd->cmndLink) {
                if (cmnd != cmndTarget && cmnd->condition.dead == 0) {
                    sceVu0CopyVector(pos1, cmnd->posP);
                    sceVu0SubVector(pos1, pos1, pos0);
                    pos1[2] = 0.0f;
                    pos1[3] = 1.0f;
                    dist = sqrtf(sceVu0InnerProduct(pos1, pos1));
                    if (dist <= spm->targetRange + BaseOf(cmnd)->width) {
                        subTarget[i] = cmnd;
                        i++;
                        if (i >= 16) {
                            break;
                        }
                    }
                }
            }
        }
#endif

        i = OkCancelPush();
        if (i == saveData->assignPADcancel) {
            ccChangeCmndTarget(0);
            bgStatus = 1;
            BackMenu();
        }
        else if (i == saveData->assignPADok) {
#ifdef VERSION_JP
            y = 0;
#endif
            str[0] = 0;
#ifdef VERSION_JP
            for (i = 1; i < 3; i++) {
                cmnd = ccPartyManager.GetMemberChar(i);
                if (cmnd) {
                    if (chatMember == y) {
                        ((ccSpcChar*)cmnd)->RequestChatCmd(chatAction, clist[ml->select], chatSkill);
                        strcat(str, cmnd->base->name);
                        break;
                    }
                    y++;
                }
            }
#elif defined(VERSION_US)
            if (cmnd) {
                ((ccSpcChar*)cmnd)->RequestChatCmd(chatAction, clist[ml->select], chatSkill);
                strcat(str, cmnd->base->name);
            }
#else
            if (cmndc) {
                ((ccSpcChar*)cmndc)->RequestChatCmd(chatAction, clist[ml->select], chatSkill);
                strcat(str, cmndc->base->name);
            }
#endif

            strcat(str, ccKanjiStrSeparate(chatActionStr[0], 0));
            switch (chatAction) {
            case 11:
#if defined(VERSION_JP) || defined(VERSION_KR)
                strcat(str, clist[ml->select]->base->name);
#endif
                strcat(str, ccKanjiStrSeparate(chatActionStr[0], 1));
#if defined(VERSION_US) || defined(VERSION_PAL)
                strcat(str, clist[ml->select]->base->name);
                strcat(str, ccKanjiStrSeparate(chatActionStr[0], 10));
#endif
                OpenChat(plw.pw, str);
                break;
            case 5:
                if (clist[ml->select] != plw.pw) {
#ifdef VERSION_JP
                    if (clist[ml->select] == cmnd) {
                        strcat(str, ccKanjiStrSeparate(chatActionStr[0], 2));
                    }
#elif defined(VERSION_KR)
                    if (clist[ml->select] == cmndc) {
                        strcat(str, ccKanjiStrSeparate(chatActionStr[0], 2));
                    }
#else
                    strcat(str, ccKanjiStrSeparate(chatActionStr[0], 4));
                    strcat(str, ccGetSkillParam(chatSkill)->name);
                    strcat(str, ccKanjiStrSeparate(chatActionStr[0], 3));
#ifdef VERSION_PAL
                    if (clist[ml->select] == cmndc) {
                        strcat(str, ccKanjiStrSeparate(chatActionStr[0], 2));
                    }
#else
                    if (clist[ml->select] == cmnd) {
                        strcat(str, ccKanjiStrSeparate(chatActionStr[0], 2));
                    }
#endif
#endif
                    else {
                        strcat(str, clist[ml->select]->base->name);
                    }

#if defined(VERSION_JP) || defined(VERSION_KR)
                    strcat(str, ccKanjiStrSeparate(chatActionStr[0], 3));
#else
                    strcat(str, ccKanjiStrSeparate(chatActionStr[0], 10));
#endif
                }

#if defined(VERSION_JP) || defined(VERSION_KR)
                strcat(str, ccGetSkillParam(chatSkill)->name);
                strcat(str, ccKanjiStrSeparate(chatActionStr[0], 4));
#else
                else {
                    strcat(str, ccKanjiStrSeparate(chatActionStr[0], 4));
                    strcat(str, ccGetSkillParam(chatSkill)->name);
                    strcat(str, ccKanjiStrSeparate(chatActionStr[0], 10));
                }
#endif

                OpenChat(plw.pw, str);
                break;
            }

            ccChangeCmndTarget(0);
            CloseMenu();
        }
        break;
    case 10:
        if (ccMsg->Check(0)) {
            ccMsg->Close();
            BackMenu();
        }
        break;
    }

    if (proccess == 1) {
        y = 12;
        if (chatSkill >= 0) {
            y = 13;
        }

        strc = chatMenuHelp[y];
        m.emode = 0x100;
        m.str[0] = 0;
        m.str[1] = ccKanjiStrSeparate(strc, 0);
        m.str[2] = ccKanjiStrSeparate(strc, 1);
        m.str[3] = ccKanjiStrSeparate(strc, 2);
        ccMsg->DispMsg(&m, 0);
    }
}

void ccMenuCtrl::SkillMenu()
{
    ccMenuList* ml;
    short sl[20];
    int x;
    int i;
    ccMsgData m;
    ccSkillParam* skp;
    ml = &menuList[menu];

    switch (proccess) {
    case 0:
        cmndTargetFix = 1;
        ccChangeCmndTarget(0);
        exceptionDisp = 1;
        if (!saveData->plcol) {
            ml->pageNum = 5;
        }
        else {
            ml->pageNum = 6;

            if (ml->page == 5) {
                drainStatus = 1;
            }
            else {
                drainStatus = 3;
            }
        }
        bgStatus = 1;

        if (ml->page >= ml->pageNum) {
            ml->page = ml->pageNum - 1;
        }
        if (ml->page < 0) {
            ml->page = 0;
        }
        SetSkillList(0, ml->page, sl, 1);
        proccess++;
        break;
    case 1:

        x = ml->page;
        SelectScr(ml->pageNum, 0, 0);
        if (x != ml->page) {
            kanjiAlpha = -24;

            if (ml->page == 5) {
                drainStatus = 1;
            }
            else {
                drainStatus = 3;
            }
        }

        SetSkillList(0, ml->page, sl, 1);

        i = OkCancelPush();
        if (i == saveData->assignPADcancel) {
            drainStatus = 3;
            BackMenu();
            break;
        }
        if (i == saveData->assignPADok) {
            if (sl[ml->select] >= 0) {
                if (!game->area) {
                    menuStatus = 3;
                    drainStatus = 3;
                    waitCount = 0;
                    proccess++;
#ifndef VERSION_JP
                    break;
#endif
                }

#ifdef VERSION_JP
                else if (ccGetSkillParam(sl[ml->select])->cost > plw.pw->GetSP()) {
                    menuStatus = 3;
                    drainStatus = 3;
                    waitCount = 1;
                    proccess++;
                }
                else if ((sl[ml->select] == 2 || sl[ml->select] == 3 || sl[ml->select] == 4 || sl[ml->select] == 5)
                    && !eventMng->CheckOperate(17, 0)) {
                    drainStatus = 3;
                    CloseMenu();
                    break;
                }
                else {
                    ChangeMenu(63);
                    break;
                }
#else
                if (ccGetSkillParam(sl[ml->select])->cost > plw.pw->GetSP()) {
                    menuStatus = 3;
                    drainStatus = 3;
                    waitCount = 1;
                    proccess++;
                    break;
                }

#ifdef VERSION_US
                if (sl[ml->select] == 2 || sl[ml->select] == 3 || sl[ml->select] == 4 || sl[ml->select] == 5) {
                    if (!eventMng->CheckOperate(17, 0) || saveData->eventStatus[40]) {
                        menuStatus = 3;
                        drainStatus = 3;
                        if (volumeNum >= 4) {
                            waitCount = 3;
                        }
                        else {
                            waitCount = 2;
                        }
                        proccess++;
                        break;
                    }
                }
#else
                if ((sl[ml->select] == 2 || sl[ml->select] == 3 || sl[ml->select] == 4 || sl[ml->select] == 5)
                    && (!eventMng->CheckOperate(17, 0) || saveData->eventStatus[40])) {
                    menuStatus = 3;
                    drainStatus = 3;
                    if (volumeNum >= 4) {
                        waitCount = 3;
                    }
                    else {
                        waitCount = 2;
                    }

                    proccess++;
                    break;
                }
#endif

                ChangeMenu(65);
                break;
#endif
            }
        }

        m.emode = 0x100;
        if (sl[ml->select] >= 0) {
            skp = ccGetSkillParam(sl[ml->select]);
            m.str[0] = skp->name;
            m.str[1] = ccKanjiStrSeparate(skp->str, 0);
            m.str[2] = ccKanjiStrSeparate(skp->str, 1);
            m.str[3] = ccKanjiStrSeparate(skp->str, 2);
        }
        else {
            m.str[0] = 0;
            m.str[1] = 0;
            m.str[2] = 0;
            m.str[3] = 0;
        }
        ccMsg->DispMsg(&m, 0);
        break;
    case 2:

        if (!menuStatus) {
#ifdef VERSION_JP
            ccMsg->OpenInfo(ccKanjiStrSeparate(skillMenuHelp[waitCount], 0), 0, 0, 0, -1, -1);
#elif defined(VERSION_PAL)
            ccOpenInfoStr(skillMenuHelp[waitCount]);
#else
            if (waitCount == 2) {
                OpenInfo2(ccKanjiStrSeparate(skillMenuHelp[waitCount], 0), ccKanjiStrSeparate(skillMenuHelp[waitCount], 1));
            }
            else {
                ccMsg->OpenInfo(ccKanjiStrSeparate(skillMenuHelp[waitCount], 0), 0, 0, 0, -1, -1);
            }
#endif
            proccess++;
        }
        break;
    case 3:
        if (ccMsg->Check(0)) {
            ccMsg->Close();
            waitCount = 0;
            proccess++;
        }
        break;
    case 4:
        if (waitCount++ > 6) {
            if (ml->page == 5) {
                drainStatus = 1;
            }
            else {
                drainStatus = 3;
            }
            menuStatus = 1;
            exceptionDisp = 1;
            proccess = 1;
        }
        break;
    }
}

// Unusable skills are greyed and flagged in reverseHead
void ccMenuCtrl::SkillMenuDisp()
{
    ccMenuList* ml;
    ccChar* cmnd;
    ml = &menuList[menu];
    cmnd = 0;

#ifdef VERSION_JP
    if (menu == 70) {
        int y;
        int i;

        y = 0;
        for (i = 1; i < 3; i++) {
            cmnd = ccPartyManager.GetMemberChar(i);
            if (cmnd) {
                if (chatMember == y) {
                    break;
                }

                y++;
            }
        }
    }
#else
    if (menu == 72) {
        int y;
        int i;
        y = 0;
        for (i = 1; i < 3; i++) {
            cmnd = ccPartyManager.GetMemberChar(i);
            if (cmnd) {
                if (chatMember == y) {
                    break;
                }
                y++;
            }
        }
    }
#endif
    else {
        cmnd = plw.pw;
    }
    int n0;
#if defined(VERSION_US) || defined(VERSION_JP)
    int n1;
#endif
    int x;
    int df;
    short sl[20];
    int kn;
    int ski;
    char str[177];
    int my;
    menuWindow->SetType(1);
    if (exceptionDisp == 1) {
        menuWindow->SetColor(7);
        menuKanji->SetColor(7);
        settingKanji[0]->SetColor(7);
        font->SetColor(7);
    }
    else {
        menuWindow->SetColor(0);
        menuKanji->SetColor(0);
        settingKanji[0]->SetColor(0);
        font->SetColor(0);
    }
    menuWindow->SetAlpha(alpha);
    menuKanji->SetAlpha(kanjiAlpha);
    settingKanji[0]->SetAlpha(kanjiAlpha);
    font->SetAlpha(kanjiAlpha);
#ifdef VERSION_US
#pragma stale_hascall(1)
#endif

    menuWindow->SetPos(39.0f, 96.0f);
    menuWindow->DispSquareTag(ml->x, ml->y, ml->page, ml->pageNum, 8);
    if (ml->y < ml->my) {
        menuWindow->SetPos(39.0f, 96.0f);
        menuWindow->DispScrollBar(ml->x, ml->y, ml->dy, ml->my);
    }

    menuWindow->SetPos(55.0f, 64.0f);
    menuWindow->DispButton(4);
#if defined(VERSION_KR) || defined(VERSION_PAL)
    menuWindow->SetPos((ml->x + 2) * 14 + 23, 64.0f);
#else
    x = (ml->x + 2) * 14 + 23;
    menuWindow->SetPos(x, 64.0f);
#endif
    menuWindow->DispButton(6);
    menuWindow->SetCenter(0.0f, 0.0f);

    if (kanjiAlpha > 0) {
#if defined(VERSION_US) || defined(VERSION_JP)
        menuKanji->SetClm(MENU_TEXT_COLUMNS, 0, 0, 1);
        x = (ml->page + 2) * 14 + 39;
        menuKanji->SetPos(x, 84.0f);
#else
        menuKanji->SetClm(MENU_TEXT_COLUMNS, 0, 0, 1);
        menuKanji->SetPos((ml->page + 2) * 14 + 39, 84.0f);
#endif
        my = 0;
        menuKanji->MakePacket(my, 1);
        menuKanji->Extract(ccKanjiStrSeparate(skillMenuTag, ml->page));
    }

#if defined(VERSION_KR) || defined(VERSION_PAL)
    x = ml->x;
#else
    n1 = ml->x;
#endif
    if (ml->y < ml->my) {
#if defined(VERSION_KR) || defined(VERSION_PAL)
        x--;
#else
        n1--;
#endif
    }
    df = 3;
    if (exceptionDisp == 2) {
        df = 2;
    }

#if defined(VERSION_KR) || defined(VERSION_PAL)
    menuWindow->DispSelectCursol(39.0f, (ml->select - ml->dy) * 20 + 112, x, ml->select + ml->page * 20, alpha, df);
#else
    menuWindow->DispSelectCursol(39.0f, (ml->select - ml->dy) * 20 + 112, n1, ml->select + ml->page * 20, alpha, df);
#endif

    SetSkillList(cmnd->base->id, ml->page, sl, 0);

    if (kanjiAlpha > 0) {
        int i;
        int x;
        int y;
        kn = 0;
        ski = 0;
        settingKanji[0]->SetClm(MENU_TEXT_COLUMNS, 0, 0, 1);
        settingKanji[1]->SetClm(MENU_TEXT_COLUMNS, 0, 0, 1);
        font->SetType(1);

        str[0] = 0;

        for (i = 0; i < 20; i++) {
#ifdef VERSION_US
            if (sl[i] >= 0) {
                if (ml->dy <= i) {
                    ccKanjiStrcat(str, ccGetSkillParam(sl[i])->name, MENU_TEXT_COLUMNS);

                    if (!game->area || ccGetSkillParam(sl[i])->cost > cmnd->GetSP()) {
                        reverseHead |= 1 << i;
                    }
                    else if (ccCheckSkillUseful(sl[i])) {
                        reverseHead &= ~(1 << i);
                    }
                    else {
                        reverseHead |= 1 << i; // Menu 72: an ordered member can still use most skills
                        if (menu == 72) {
                            if (sl[i] != 180) {
                                if (game->inBattle) {
                                    reverseHead &= ~(1 << i);
                                }
                                else if (ml->page != 0 && ml->page != 1 && ml->page != 4) {
                                    reverseHead &= ~(1 << i);
                                }
                            }
                        }
                    }

                    if (reverseHead & (1 << i)) {
                        settingKanji[ski]->SetColor(0);
                        font->SetColor(0);
                    }
                    else {
                        settingKanji[ski]->SetColor(7);
                        font->SetColor(7);
                    }
                    settingKanji[ski]->SetAlpha(kanjiAlpha);
                    font->SetAlpha(kanjiAlpha);

                    y = (kn + ski * 8) * 20 + 112;
                    settingKanji[ski]->SetPos(53.0f, y);
                    settingKanji[ski]->MakePacket(kn, 1);
                    x = 221;
                    font->SetPos(x, y);
                    font->MakeNum(0, 3, ccGetSkillParam(sl[i])->cost);

                    kn++;
                    if (kn >= 8) {
                        settingKanji[ski]->Extract(str);
                        str[0] = 0;
                        kn = 0;
                        ski++;
                    }
                    if (ski > 0) {
                        break;
                    }
                }
            }
#else
            if (sl[i] >= 0 && ml->dy <= i) {
                ccKanjiStrcat(str, ccGetSkillParam(sl[i])->name, MENU_TEXT_COLUMNS);
                if (!game->area || ccGetSkillParam(sl[i])->cost > cmnd->GetSP()) {
                    reverseHead |= 1 << i;
                }
                else if (ccCheckSkillUseful(sl[i])) {
                    reverseHead &= ~(1 << i);
                }
                else {
                    reverseHead |= 1 << i;

                    // Menu 72: an ordered member can still use most skills
#ifdef VERSION_JP
                    if (menu == 70 && sl[i] != 180) {
#else
                    if (menu == 72 && sl[i] != 180) {
#endif
                        if (game->inBattle) {
                            reverseHead &= ~(1 << i);
                        }
                        else if (ml->page != 0 && ml->page != 1 && ml->page != 4) {
                            reverseHead &= ~(1 << i);
                        }
                    }
                }

                if (reverseHead & (1 << i)) {
                    settingKanji[ski]->SetColor(0);
                    font->SetColor(0);
                }
                else {
                    settingKanji[ski]->SetColor(7);
                    font->SetColor(7);
                }

                settingKanji[ski]->SetAlpha(kanjiAlpha);
                font->SetAlpha(kanjiAlpha);
                y = (kn + ski * 8) * 20 + 112;
                settingKanji[ski]->SetPos(53.0f, y);
                settingKanji[ski]->MakePacket(kn, 1);
                x = 221;
                font->SetPos(x, y);
                font->MakeNum(0, 3, ccGetSkillParam(sl[i])->cost);
                kn++;
                if (kn >= 8) {
                    settingKanji[ski]->Extract(str);
                    str[0] = 0;
                    kn = 0;
                    ski++;
                }

                if (ski > 0) {
                    break;
                }
            }
#endif
        }
        if (kn) {
            settingKanji[ski]->Extract(str);
        }
    }
}

// Sprite Ocarina (13, 1) leaves the dungeon after a confirmation
void ccMenuCtrl::ItemMenu()
{
    ccMenuList* ml;
    ccItemList itlist[40];
    int x;
    ccItemList* il;
    int i;
    int useful;
    int in;
    ccMsgData m;
#if defined(VERSION_US) || defined(VERSION_PAL)
    char* strT;
#endif
    ml = &menuList[menu];

    switch (proccess) {
    case 0:
        cmndTargetFix = 1;
        ccChangeCmndTarget(0);
        exceptionDisp = 1;
        bgStatus = 1;
        ml->pageNum = 5;

        if (ml->page >= ml->pageNum) {
            ml->page = ml->pageNum - 1;
        }
        if (ml->page < 0) {
            ml->page = 0;
        }
        SetItemList(0, ml->page, itlist, 1);
        proccess++;
        break;
    case 1:

        x = ml->page;
        SelectScr(ml->pageNum, 0, 0);
        if (x != ml->page) {
            kanjiAlpha = -24;
        }
        SetItemList(0, ml->page, itlist, 1);
        il = &itlist[ml->select];

        if (ccSys->pad[0].push & 0x10) {
            if (il->category >= 0 && il->category < 10) {
                ccSeOn(18);
                itemNum = (il->category << 16) | il->id;
#ifdef VERSION_JP
                ChangeMenu(62);
#else
                ChangeMenu(64);
#endif
                break;
            }
        }
        i = OkCancelPush();
        if (i == saveData->assignPADcancel) {
            BackMenu();
            break;
        }
        if (i == saveData->assignPADok) {
            useful = ccCheckItemUseful(il->category, il->id);

            if (il->category >= 0) {
                if (!useful) {
                    menuStatus = 3;
                    waitCount = 0;
                    proccess++;
                    break;
                }

                if (game->area == 0 && il->category != 12 && (il->category != 15 || !useful)) {
                    menuStatus = 3;
                    waitCount = 1;
                    proccess++;
                }
                else if (useful == 2) {
                    menuStatus = 3;

                    if (il->category == 13 && il->id == 1) {
                        if (game->area != 2) {
                            waitCount = 3;
                            proccess++;
                            break;
                        }

                        if (worldman->GetDungeonType() == 8 || worldman->GetDungeonType() == 9) {
                            waitCount = 3;
                            proccess++;
                            break;
                        }

                        if (game->inBattle) {
                            waitCount = 5;
                            proccess++;
                            break;
                        }

                        if (!eventMng->CheckOperate(14, 1)) {
                            waitCount = 4;
                            proccess++;
                            break;
                        }

#ifndef VERSION_JP
                        menuWindow->InitCursol(1);
                        menuWindowPr->InitCursol(1);
                        proccess = 10;
                        break;
#endif
                    }
                    if (il->category != 15) {
                        saveData->DelItem(0, il->category, il->id, 1);
                    }
                    in = (il->category << 16) | (il->id & 0xFFFF);
                    UseItemSelf(in);
                    if (il->category != 13 || il->id != 1) {
                        CloseMenu();
                    }
                    break;
                }
                else if (useful == 1) {
#ifdef VERSION_JP
                    ChangeMenu(63);
#else
                    ChangeMenu(65);
#endif
                    break;
                }
            }
        }

        m.emode = 0x100;
        SetItemHelp(&m, il->category, il->id);
        ccMsg->DispMsg(&m, 0);
        break;
    case 2:

        if (!menuStatus) {
#ifdef VERSION_JP
            OpenInfo1(ccKanjiStrSeparate(itemMenuHelp[waitCount], 0));
#elif defined(VERSION_KR)
            ccMsg->OpenInfo(ccKanjiStrSeparate(itemMenuHelp[waitCount], 0), 0, 0, 0, -1, -1);
#else
            strT = ccKanjiStrSeparate(itemMenuHelp[waitCount], 1);
            if (strT[0] == 0) {
                ccMsg->OpenInfo(ccKanjiStrSeparate(itemMenuHelp[waitCount], 0), 0, 0, 0, -1, -1);
            }
            else {
                ccMsg->OpenInfo(ccKanjiStrSeparate(itemMenuHelp[waitCount], 0), strT, 0, 0, -1, -1);
            }
#endif

            proccess++;
        }
        break;
    case 3:
        if (ccMsg->Check(0)) {
            ccMsg->Close();
            waitCount = 0;
            proccess++;
        }
        break;
    case 4:
        if (waitCount++ > 6) {
            menuStatus = 1;
            exceptionDisp = 1;
            proccess = 1;
        }
        break;
#ifndef VERSION_JP
    case 10:

        if (!menuStatus) {
            ccMsg->OpenInfo(ccKanjiStrSeparate(itemMenuHelp[9], 0), 0, 0, 0, -1, -1);
            exceptionDisp = 0;
            reverseHead = 0;
            menuStatus = 1;
            ml->disp = 11;
            ml->sx = ml->x;
            ml->sy = ml->y;
            ml->x = 6;
            ml->y = 2;
            ml->index = ml->select;
            ml->select = 1;
            SetKanji(menuKanji, dialogDefault);
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
            proccess++;
        }
        break;
    case 11:
        Select(0, 0, 0);
        i = OkCancelPush();
        if (i == saveData->assignPADcancel) {
            menuStatus = 3;
            ccMsg->Close();
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
            proccess += 2;
        }
        else if (i == saveData->assignPADok) {
            ccMsg->Close();
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
            if (ml->select == 1) {
                menuStatus = 3;
                proccess += 2;
            }
            else {
                menuStatus = 3;
                proccess++;
            }
        }
        break;
    case 12:
        if (!menuStatus) {
            ml->select = ml->index;
            ml->x = ml->sx;
            ml->y = ml->sy;
            saveData->DelItem(0, 13, 1, 1);
            ccUseItemRequest(plw.pw, plw.pw, 0xD0001, 0);
        }
        break;
    case 13:
        if (!menuStatus) {
            ml->select = ml->index;
            ml->x = ml->sx;
            ml->y = ml->sy;
            ml->disp = 4;
            exceptionDisp = 1;
            menuStatus = 1;
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
            proccess = 1;
        }
        break;
#endif
    }
}

static inline int ItemCode(int category, int id)
{
    return (category << 16) + (id & 0xFFFF);
}

// Shared by the item, shop, storage and party item screens
void ccMenuCtrl::ItemMenuDisp()
{
    ccMenuList* ml;
#ifndef VERSION_JP
    ccChar* cmnd;

    ml = &menuList[menu];
    cmnd = 0;
    if (menu == 31) {
        int y;
        int i;

        y = 0;
        for (i = 0; i < 3; i++) {
            cmnd = ccPartyManager.GetMemberChar(i);
            if (cmnd) {
                if (y == temp[0]) {
                    break;
                }

                y++;
            }
        }
    }
    else {
        cmnd = plw.pw;
    }

    ccItemList itlist[40];

    SetItemList(cmnd->base->id, ml->page, itlist, 0);
    font->SetType(1);
    font->SetColor(7);
    font->SetAlpha(alpha);
    {
        int in;
        ccItemList* il;
        int i;

        in = 0;
        il = saveData->GetItemList(cmnd->base->id);
        for (i = 0; i < 40; il++, i++) {
            if (il->category >= 0 && il->id >= 0 && il->num > 0) {
                in++;
            }
        }

        font->SetPos(87, 56);
        font->MakeNum(0, 2, in);
#ifdef VERSION_US
        font->MakePacketStr((char*)"/", 0);
#else
        font->MakePacketStr("/", 0);
#endif
        font->MakeNum(0, 2, 40);
        if (cmnd == plw.pw) {
            int ins;
            int i;

            ins = 0;
            il = saveData->GetPlItemList();
            for (i = 0; i < 99; il++, i++) {
                if (il->category >= 0 && il->id >= 0 && il->num > 0) {
                    ++ins;
                }
            }

            font->SetPos(159, 56);
            font->MakeNum(0, 2, ins);
#ifdef VERSION_US
            font->MakePacketStr((char*)"/", 0);
#else
            font->MakePacketStr("/", 0);
#endif
            font->MakeNum(0, 2, 99);
        }
    }
#endif

    int n0;
#if defined(VERSION_US) || defined(VERSION_JP)
    int n1;
#endif
    int x;
    int df;

#ifdef VERSION_JP
    ccChar* cmnd;
#else
    int kn;
    int ski;
    char str[177];
#endif
    int my;

#ifdef VERSION_JP
    ml = &menuList[menu];
#endif

    if (exceptionDisp == 1) {
        menuWindow->SetColor(7);
        menuKanji->SetColor(7);
        settingKanji[0]->SetColor(7);
        itemIcon->SetColor(7);
        font->SetColor(7);
    }
    else {
        menuWindow->SetColor(0);
        menuKanji->SetColor(0);
        settingKanji[0]->SetColor(0);
        itemIcon->SetColor(0);
        font->SetColor(0);
    }

    menuWindow->SetAlpha(alpha);
    menuKanji->SetAlpha(kanjiAlpha);
    settingKanji[0]->SetAlpha(kanjiAlpha);
    itemIcon->SetAlpha(kanjiAlpha);
    font->SetAlpha(kanjiAlpha);
    menuWindow->SetType(1);
    itemIcon->SetTexPos(0, 288, 9);
    itemIcon->SetSize(14, 16);
#ifdef VERSION_US
#pragma stale_hascall(1)
#endif
    menuWindow->SetPos(39.0f, 96.0f);
    menuWindow->DispSquareTag(ml->x, ml->y, ml->page, ml->pageNum, 8);
    if (ml->y < ml->my) {
        menuWindow->SetPos(39.0f, 96.0f);
        menuWindow->DispScrollBar(ml->x, ml->y, ml->dy, ml->my);
    }

    menuWindow->SetPos(55.0f, 64.0f);
    menuWindow->DispButton(4);
#if defined(VERSION_KR) || defined(VERSION_PAL)
    menuWindow->SetPos((ml->x + 2) * 14 + 23, 64.0f);
#else
    x = (ml->x + 2) * 14 + 23;
    menuWindow->SetPos(x, 64.0f);
#endif
    menuWindow->DispButton(6);
    menuWindow->SetCenter(0.0f, 0.0f);
    if (kanjiAlpha > 0) {
#if defined(VERSION_US) || defined(VERSION_JP)
        menuKanji->SetClm(MENU_TEXT_COLUMNS, 0, 0, 1);
        x = (ml->page + 2) * 14 + 39;
        menuKanji->SetPos(x, 84.0f);
#else
        menuKanji->SetClm(MENU_TEXT_COLUMNS, 0, 0, 1);
        menuKanji->SetPos((ml->page + 2) * 14 + 39, 84.0f);
#endif
        my = 0;
        menuKanji->MakePacket(my, 1);
        menuKanji->Extract(ccKanjiStrSeparate(itemMenuTag, ml->page));
    }

#if defined(VERSION_KR) || defined(VERSION_PAL)
    x = ml->x;
#else
    n1 = ml->x;
#endif
    if (ml->y < ml->my) {
#if defined(VERSION_KR) || defined(VERSION_PAL)
        x--;
#else
        n1--;
#endif
    }

    df = 3;
    if (exceptionDisp == 2) {
        df = 2;
    }

#ifdef VERSION_JP
    menuWindow->DispSelectCursol(39.0f, (ml->select - ml->dy) * 20 + 112, n1, ml->select + (ml->page << 8), alpha, df);
    cmnd = 0;
    if (menu == 29) {
        int y;
        int i;

        y = 0;
        for (i = 0; i < 3; i++) {
            cmnd = ccPartyManager.GetMemberChar(i);
            if (cmnd) {
                if (y == temp[0]) {
                    break;
                }

                y++;
            }
        }
    }
    else {
        cmnd = plw.pw;
    }

    ccItemList itlist[40];
    int kn;
    int ski;
    char str[177];

    SetItemList(cmnd->base->id, ml->page, itlist, 0);
#elif defined(VERSION_US)
    menuWindow->DispSelectCursol(39.0f, (ml->select - ml->dy) * 20 + 112, n1, ml->select + (ml->page << 8), alpha, df);
#else
    menuWindow->DispSelectCursol(39.0f, (ml->select - ml->dy) * 20 + 112, x, ml->select + (ml->page << 8), alpha, df);
#endif
    if (kanjiAlpha > 0) {
        int i;
        ccItemList* il;
#ifndef VERSION_JP
        int rh;
#endif
        int useful;

        kn = 0;
        ski = 0;
        settingKanji[0]->SetClm(MENU_TEXT_COLUMNS, 0, 0, 1);
        settingKanji[1]->SetClm(MENU_TEXT_COLUMNS, 0, 0, 1);
        font->SetType(1);
        str[0] = 0;
        for (i = 0; i < 40; i++) {
            il = &itlist[i];
#ifdef VERSION_US
            if (il->category >= 0) {
                if (ml->dy <= i) {
                    ccKanjiStrcat(str, ccGetItemName(il), MENU_TEXT_COLUMNS);
                    if (menu == 5) {
                        rh = 0;
                        useful = ccCheckItemUseful(il->category, il->id);
                        if (!useful) {
                            rh |= 1;
                        }
                        else if (game->area == 0 && il->category != 12 && (il->category != 15 || !useful)) {
                            rh |= 1;
                        }
                        else if (useful == 2) {
                            rh &= ~1;
                            if (il->category == 13 && il->id == 1) {
                                if (game->area != 2) {
                                    rh |= 1;
                                }
                                else if (worldman->GetDungeonType() == 8 || worldman->GetDungeonType() == 9) {
                                    rh |= 1;
                                }
                                else if (game->inBattle) {
                                    rh |= 1;
                                }

                                if (!eventMng->CheckOperate(14, 1)) {
                                    rh |= 1;
                                }
                            }
                        }
                        else if (useful == 1) {
                            rh |= 1;
                            if (il->category == 13 && il->id == 0) {
                                // Needs a target in view and in range
                                ccChar* cmnd;
                                sceVu0FVECTOR pos;

                                cmnd = cmndSortRoot;
                                for (; cmnd; cmnd = cmnd->GetCmndSort()) {
                                    if (cmnd->cmndDist <= 7000.0f && (cmnd->base->type & 0x28000)) {
                                        sceVu0CopyVector(pos, cmnd->pos);
                                        if (ccCheckCameraDeg(pos, 0x1400)) {
                                            rh &= ~1;
                                            break;
                                        }
                                    }
                                }
                            }
                            else if (il->category == 10 && il->id >= 18) {
                                rh &= ~1;
                            }
                            else {
                                int sid;

                                sid = ccGetItemParam(ItemCode(il->category, il->id))->skillID;
                                if (ccCheckSkillUseful(sid)) {
                                    rh &= ~1;
                                }
                            }
                        }

                        if (rh & 1) {
                            settingKanji[ski]->SetColor(0);
                            itemIcon->SetColor(0);
                            font->SetColor(0);
                        }
                        else {
                            settingKanji[ski]->SetColor(7);
                            itemIcon->SetColor(7);
                            font->SetColor(7);
                        }

                        settingKanji[ski]->SetAlpha(kanjiAlpha);
                        itemIcon->SetAlpha(kanjiAlpha);
                        font->SetAlpha(kanjiAlpha);
                    }
                    else if (menu == 55 || menu == 54) {
                        if (reverseHead & (1 << (i - ml->dy))) {
                            if (exceptionDisp == 1) {
                                settingKanji[ski]->SetColor(0);
                                itemIcon->SetColor(0);
                                font->SetColor(0);
                            }
                            else {
                                settingKanji[ski]->SetColor(8);
                                itemIcon->SetColor(8);
                                font->SetColor(8);
                            }
                        }
                        else if (exceptionDisp == 1) {
                            settingKanji[ski]->SetColor(7);
                            itemIcon->SetColor(7);
                            font->SetColor(7);
                        }
                        else {
                            settingKanji[ski]->SetColor(0);
                            itemIcon->SetColor(0);
                            font->SetColor(0);
                        }

                        settingKanji[ski]->SetAlpha(kanjiAlpha);
                        itemIcon->SetAlpha(kanjiAlpha);
                        font->SetAlpha(kanjiAlpha);
                    }

                    int x;
                    int y;

                    y = (kn + ski * 8) * 20 + 112;
                    itemIcon->SetPos(51.0f, y - 2);
                    itemIcon->MakePacket(ccGetItemIcon(il->category, il->id), 1);
                    settingKanji[ski]->SetPos(67.0f, y);
                    settingKanji[ski]->MakePacket(kn, 1);
                    if (menu == 51) {
                        x = 187;
                        font->SetPos(x, y);
                        font->MakeNum(0, 7, ccGetItemPrice(il->category, il->id) / 2);
                        font->MakePacketStr((char*)"GP", 0);
                    }
                    else {
                        x = 235;
                        font->SetPos(x, y);
                        font->MakeNum(0, 2, il->num);
                    }

                    kn++;
                    if (kn >= 8) {
                        settingKanji[ski]->Extract(str);
                        str[0] = 0;
                        kn = 0;
                        ski++;
                    }

                    if (ski > 0) {
                        break;
                    }
                }
            }
#else
            if (il->category >= 0 && ml->dy <= i) {
                ccKanjiStrcat(str, ccGetItemName(il), MENU_TEXT_COLUMNS);
                if (menu == 5) {
#ifndef VERSION_JP
                    rh = 0;
#endif
                    useful = ccCheckItemUseful(il->category, il->id);
                    if (!useful) {
#ifdef VERSION_JP
                        reverseHead |= 1U << (i & 31);
#else
                        rh |= 1;
#endif
                    }
                    else if (game->area == 0 && il->category != 12 && (il->category != 15 || !useful)) {
#ifdef VERSION_JP
                        reverseHead |= 1U << (i & 31);
#else
                        rh |= 1;
#endif
                    }
                    else if (useful == 2) {
#ifdef VERSION_JP
                        reverseHead &= ~(1U << (i & 31));
#else
                        rh &= ~1;
#endif
                        if (il->category == 13 && il->id == 1) {
                            if (game->area != 2) {
#ifdef VERSION_JP
                                reverseHead |= 1U << (i & 31);
#else
                                rh |= 1;
#endif
                            }
                            else if (worldman->GetDungeonType() == 8 || worldman->GetDungeonType() == 9) {
#ifdef VERSION_JP
                                reverseHead |= 1U << (i & 31);
#else
                                rh |= 1;
#endif
                            }
                            else if (game->inBattle) {
#ifdef VERSION_JP
                                reverseHead |= 1U << (i & 31);
#else
                                rh |= 1;
#endif
                            }

                            if (!eventMng->CheckOperate(14, 1)) {
#ifdef VERSION_JP
                                reverseHead |= 1U << (i & 31);
#else
                                rh |= 1;
#endif
                            }
                        }
                    }
                    else if (useful == 1) {
#ifdef VERSION_JP
                        reverseHead |= 1U << (i & 31);
#else
                        rh |= 1;
#endif
                        if (il->category == 13 && il->id == 0) {
                            // Needs a target in view and in range
                            ccChar* cmnd;
                            sceVu0FVECTOR pos;

                            for (cmnd = cmndSortRoot; cmnd; cmnd = cmnd->GetCmndSort()) {
                                if (cmnd->cmndDist <= 7000.0f && (cmnd->base->type & 0x28000)) {
                                    sceVu0CopyVector(pos, cmnd->pos);
                                    if (ccCheckCameraDeg(pos, 0x1400)) {
#ifdef VERSION_JP
                                        reverseHead &= ~(1U << (i & 31));
#else
                                        rh &= ~1;
#endif
                                        break;
                                    }
                                }
                            }
                        }
                        else if (il->category == 10 && il->id >= 18) {
#ifdef VERSION_JP
                            reverseHead &= ~(1U << (i & 31));
#else
                            rh &= ~1;
#endif
                        }
                        else {
                            int sid;

                            sid = ccGetItemParam(ItemCode(il->category, il->id))->skillID;
                            if (ccCheckSkillUseful(sid)) {
#ifdef VERSION_JP
                                reverseHead &= ~(1U << (i & 31));
#else
                                rh &= ~1;
#endif
                            }
                        }
                    }

#ifdef VERSION_JP
                    if (reverseHead & (1U << (i & 31))) {
                        settingKanji[ski]->SetColor(0);
                        itemIcon->SetColor(0);
                        font->SetColor(0);
                    }
#else
                    if (rh & 1) {
                        settingKanji[ski]->SetColor(0);
                        itemIcon->SetColor(0);
                        font->SetColor(0);
                    }
#endif
                    else {
                        settingKanji[ski]->SetColor(7);
                        itemIcon->SetColor(7);
                        font->SetColor(7);
                    }

                    settingKanji[ski]->SetAlpha(kanjiAlpha);
                    itemIcon->SetAlpha(kanjiAlpha);
                    font->SetAlpha(kanjiAlpha);
                }

#ifndef VERSION_JP
                else if (menu == 55 || menu == 54) {
                    if (reverseHead & (1 << (i - ml->dy))) {
                        if (exceptionDisp == 1) {
                            settingKanji[ski]->SetColor(0);
                            itemIcon->SetColor(0);
                            font->SetColor(0);
                        }
                        else {
                            settingKanji[ski]->SetColor(8);
                            itemIcon->SetColor(8);
                            font->SetColor(8);
                        }
                    }
                    else if (exceptionDisp == 1) {
                        settingKanji[ski]->SetColor(7);
                        itemIcon->SetColor(7);
                        font->SetColor(7);
                    }
                    else {
                        settingKanji[ski]->SetColor(0);
                        itemIcon->SetColor(0);
                        font->SetColor(0);
                    }

                    settingKanji[ski]->SetAlpha(kanjiAlpha);
                    itemIcon->SetAlpha(kanjiAlpha);
                    font->SetAlpha(kanjiAlpha);
                }
#endif

                int x;
                int y;

                y = (kn + ski * 8) * 20 + 112;
#ifdef VERSION_PAL
                itemIcon->SetPos(51.0f, y - 2);
#else
                itemIcon->SetPos(51.0f, y);
#endif
                itemIcon->MakePacket(ccGetItemIcon(il->category, il->id), 1);
                settingKanji[ski]->SetPos(67.0f, y);
                settingKanji[ski]->MakePacket(kn, 1);
#ifdef VERSION_JP
                if (menu == 49) {
                    x = 187;
                    font->SetPos(x, y);
                    font->MakeNum(0, 7, ccGetItemPrice(il->category, il->id) / 2);
                    font->MakePacketStr((char*)"GP", 0);
                }
#else
                if (menu == 51) {
                    x = 187;
                    font->SetPos(x, y);
                    font->MakeNum(0, 7, ccGetItemPrice(il->category, il->id) / 2);
#ifdef VERSION_KR
                    font->MakePacketStr((char*)"GP", 0);
#else
                    font->MakePacketStr((char*)LOCALIZED("GP", "PO", "GM", "MO", "PO"), 0);
#endif
                }
#endif
                else {
                    x = 235;
                    font->SetPos(x, y);
                    font->MakeNum(0, 2, il->num);
                }

                kn++;
                if (kn >= 8) {
                    settingKanji[ski]->Extract(str);
                    str[0] = 0;
                    kn = 0;
                    ski++;
                }

                if (ski > 0) {
                    break;
                }
            }
#endif
        }

        if (kn) {
            settingKanji[ski]->Extract(str);
        }
    }
}

// Grunty Flute is (15, 49) and books are (15, 273..280).
void ccMenuCtrl::ImportantItemMenu()
{
#ifdef VERSION_JP
    ccMenuList* ml;
    ccItemList itlist[287];
#elif defined(VERSION_US)
    ccMenuList* ml;
    ccItemList itlist[291];
#else
    ccItemList itlist[291];
    int useful;
#endif
    int i;
#if defined(VERSION_US) || defined(VERSION_JP)
    ccMsgData m;
#endif
    int x;
    ccItemList* il;
#if defined(VERSION_KR) || defined(VERSION_PAL)
    ccMsgData m;
    ccMenuList* ml;
#else
    int useful;
#endif
    ml = &menuList[menu];

    switch (proccess) {
    case 0:
        cmndTargetFix = 1;
        ccChangeCmndTarget(0);
        exceptionDisp = 1;
        bgStatus = 1;

        if (!saveData->plcol) {
            ml->pageNum = 2;
        }
        else if (saveData->parodyFlag) {
            ml->pageNum = 3;
        }
        else {
            ml->pageNum = 4;
        }

        if (ml->page >= ml->pageNum) {
            ml->page = ml->pageNum - 1;
        }
        if (ml->page < 0) {
            ml->page = 0;
        }
        SetImportantItemList(ml->page, itlist, 1);
        proccess++;
        break;
    case 1:

        x = ml->page;
        SelectScr(ml->pageNum, 0, 0);
        if (x != ml->page) {
            kanjiAlpha = -24;
        }

        SetImportantItemList(ml->page, itlist, 1);
        il = &itlist[ml->select];

        i = OkCancelPush();
        if (i == saveData->assignPADcancel) {
            BackMenu();
            break;
        }
        if (i == saveData->assignPADok) {
            useful = ccCheckItemUseful(il->category, il->id);

            if (il->category >= 0) {
                if (!useful) {
                    menuStatus = 3;
                    waitCount = 0;
                    proccess = 10;
                    break;
                }

                if (game->area == 0 && il->category != 12 && (il->category != 15 || !useful)) {
                    menuStatus = 3;
                    waitCount = 1;
                    proccess = 10;
                }
                else if (useful == 2) {
                    menuStatus = 3;

                    if (il->category == 15 && il->id == 49) {
#ifdef VERSION_US
                        if (game->area == 1 && (game->field == 13 || game->field == 67)) {
                            waitCount = 4;
                            proccess = 10;
                            break;
                        }
#elif defined(VERSION_KR) || defined(VERSION_PAL)
                        // Fields 66, 67 and 91 refuse the flute too
                        int field = game->field;

                        if (game->area == 1 && (field == 13 || field == 66 || field == 67 || field == 91)) {
                            waitCount = 4;
                            proccess = 10;
                            break;
                        }
#endif
                        if (game->inBattle) {
                            waitCount = 5;
                            proccess = 10;
                            break;
                        }
                        if (game->area != 1) {
                            if (game->area == 2 && (worldman->GetDungeonType() == 8 || worldman->GetDungeonType() == 9)) {
                                waitCount = 4;
                                proccess = 10;
                                break;
                            }
                            waitCount = 2;
                            proccess = 10;
                            break;
                        }

#ifndef VERSION_JP
                        proccess = 20;
                        break;
#endif
                    }

#ifdef VERSION_US
                    if (il->category == 15 && il->id >= 273 && il->id < 281) {
                        if (game->area != 0) {
                            waitCount = 8;
                            proccess = 10;
                            break;
                        }
                    }
#else
                    if (il->category == 15 && il->id >= 273 && il->id < 281 && game->area != 0) {
                        waitCount = 8;
                        proccess = 10;
                        break;
                    }
#endif

                    proccess++;
                    break;
                }
                else if (useful == 1) {
#ifdef VERSION_JP
                    ChangeMenu(63);
#else
                    ChangeMenu(65);
#endif
                    break;
                }
            }
        }

        m.emode = 0x100;
        SetItemHelp(&m, il->category, il->id);
        ccMsg->DispMsg(&m, 0);
        break;
    case 2:

        if (!menuStatus) {
            ccItemList* il;
            int in;
#ifndef VERSION_JP
            int fn;
#endif
            SetImportantItemList(ml->page, itlist, 1);
            il = &itlist[ml->select];

            in = (il->category << 16) | (il->id & 0xFFFF);
            UseItemSelf(in);

#ifdef VERSION_JP
            CloseMenu();
#else
            if (il->category == 15 && il->id == 49) {
                CloseMenu();

                break;
            }
            if (il->category == 15 && il->id >= 273 && il->id < 281) {
#ifdef VERSION_US
                fn = menuFade->EntryFade(1, 0x80000000, 0x80000000, 0.0f, 0.0f, 512.0f, 448.0f);
#else
                plw.pw->pauseSW = 1;
                fn = menuFade->EntryFade(1, 0x80000000, 0x80000000, 0.0f, 0.0f, LAYER_W, 448.0f);
#endif
                ccMsg->CloseInstant();
                ccWakeAllThread();
                Disp();
                ccBreathThread(1);
                StillOff();
                Disp();
                ccBreathThread(1);
                ccSleepAllThread();
                StillOn();

                menuFade->ContinueFade(fn, 10, 0);
                while (menuFade->CheckFade(fn)) {
                    Disp();
                    ccBreathThread(1);
                }

                menuFade->DeleteFade(fn);
                bgStatus = 1;

                waitCount = 5;
                proccess = 12;
                break;
            }
            waitCount = 0;
            proccess = 12;
#endif
        }

        break;
#ifndef VERSION_JP
    case 20:

        if (!menuStatus) {
#ifdef VERSION_US
            int rn;
            int pn; // Three grunty kinds, tried from a random start
            rn = rand() % 3;
            pn = -1;
            for (i = 0; i < 3; i++) {
                pn = ccPgAdultCheck(game->server, rn);
                if (pn < 0) {
                    rn++;
                    if (rn > 2) {
                        rn = 0;
                    }
                }
                else {
                    break;
                }
            }

            if (pn < 0) {
                OpenInfo2(ccKanjiStrSeparate(puccigusoCallWarnStr, 0), ccKanjiStrSeparate(puccigusoCallWarnStr, 1));
                waitCount = 0;
                proccess++;
                break;
            }
            ccUseItemRequest(plw.pw, plw.pw, 0xF0031, pn);
            CloseMenu();
#else
            char str[64];
            int kind;
            int pn;
            int y;

            // List the grunties that can be called and let the player pick one
            y = 0;
            str[0] = 0;
            for (kind = 0; kind < 3; kind++) {
                pn = ccPgAdultCheck(game->server, kind);
                if (pn >= 0) {
                    ccKanjiStrcat(str, ccGetNpcParam(pn + 145)->base.name, MENU_TEXT_COLUMNS);
                    y++;
                }
            }

            if (y <= 0) {
                OpenInfo2(ccKanjiStrSeparate(puccigusoCallWarnStr, 0), ccKanjiStrSeparate(puccigusoCallWarnStr, 1));
                waitCount = 0;
                proccess++;
                break;
            }

            exceptionDisp = 0;
            menuStatus = 1;
            ml->disp = 7;
            ml->sx = ml->x;
            ml->sy = ml->y;
            temp[0] = ml->select;
            temp[1] = ml->my;
            ml->select = 0;
            ml->x = 9;
            ml->y = y;
            ml->my = y;
            menuKanji->Extract(str);
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
            proccess = 30;
#endif
        }

        break;
    case 21:
        if (ccMsg->Check(0)) {
            ccMsg->Close();
            waitCount = 0;
            proccess++;
        }
        break;
    case 22:
        if (waitCount++ > 6) {
            menuStatus = 1;
            proccess = 0;
        }
        break;
#ifndef VERSION_US
    case 30:
        Select(0, 0, 0);
        i = OkCancelPush();
        if (i == saveData->assignPADok) {
            menuStatus = 3;
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
            proccess = 35;
            break;
        }

        if (i == saveData->assignPADcancel) {
            menuStatus = 3;
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
            proccess++;
            break;
        }

        m.emode = 0x100;
        m.str[0] = 0;
        m.str[1] = ccKanjiStrSeparate(puccigusoCallHelpStr, 0);
        m.str[2] = ccKanjiStrSeparate(puccigusoCallHelpStr, 1);
        m.str[3] = 0;
        ccMsg->DispMsg(&m, 0);
        break;
    case 31:
        if (!menuStatus) {
            menuStatus = 1;
            ml->disp = 4;
            ml->x = ml->sx;
            ml->y = ml->sy;
            ml->select = temp[0];
            ml->my = temp[1];
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
            proccess = 0;
        }
        break;
    case 35:
        if (!menuStatus) {
            int pn;
            int y;

            ml->disp = 4;
            ml->x = ml->sx;
            ml->y = ml->sy;
            ml->my = temp[1];
            pn = -1;
            y = 0;
            for (i = 0; i < 3; i++) {
                pn = ccPgAdultCheck(game->server, i);
                if (pn >= 0) {
                    if (ml->select == y) {
                        break;
                    }
                    y++;
                }
            }

            ml->select = temp[0];
            ccUseItemRequest(plw.pw, plw.pw, 0xF0031, pn);
            CloseMenu();
        }
        break;
#endif
#endif
    case 10:

        if (!menuStatus) {
#ifdef VERSION_JP
            OpenInfo1(ccKanjiStrSeparate(itemMenuHelp[waitCount], 0));
#else
            char* strT;

            strT = ccKanjiStrSeparate(itemMenuHelp[waitCount], 1);
            if (strT[0] == 0) {
                ccMsg->OpenInfo(ccKanjiStrSeparate(itemMenuHelp[waitCount], 0), 0, 0, 0, -1, -1);
            }
            else {
                ccMsg->OpenInfo(ccKanjiStrSeparate(itemMenuHelp[waitCount], 0), strT, 0, 0, -1, -1);
            }
#endif

            proccess++;
        }
        break;
    case 11:
        if (ccMsg->Check(0)) {
            ccMsg->Close();
            waitCount = 0;
            proccess++;
        }
        break;
    case 12:
        if (waitCount++ > 6) {
            menuStatus = 1;
            exceptionDisp = 1;
            proccess = 1;
        }
        break;
    }
}

void ccMenuCtrl::ImportantItemMenuDisp()
{
    ccMenuList* ml;
    int n0;
#if defined(VERSION_US) || defined(VERSION_JP)
    int n1;
#endif
    int x;
#ifdef VERSION_JP
    ccItemList itlist[287];
#else
    ccItemList itlist[291];
#endif
    int kn;
    int ski;
    char str[177];
    int my;
    int i;
    ccItemList* il;
#ifndef VERSION_JP
    int rh;
#endif
    int useful;
    ml = &menuList[menu];

    menuWindow->SetAlpha(alpha);
    menuWindow->SetType(1);

#ifdef VERSION_US
#pragma stale_hascall(1)
#endif

    menuWindow->SetPos(39.0f, 96.0f);
    menuWindow->DispSquareTag(ml->x, ml->y, ml->page, ml->pageNum, 8);
    if (ml->y < ml->my) {
        menuWindow->SetPos(39.0f, 96.0f);
        menuWindow->DispScrollBar(ml->x, ml->y, ml->dy, ml->my);
    }

    menuWindow->SetPos(55.0f, 64.0f);
    menuWindow->DispButton(4);

#if defined(VERSION_KR) || defined(VERSION_PAL)
    menuWindow->SetPos((ml->x + 2) * 14 + 23, 64.0f);
#else
    x = (ml->x + 2) * 14 + 23;
    menuWindow->SetPos(x, 64.0f);
#endif
    menuWindow->DispButton(6);

    menuWindow->SetColor(7);
    menuWindow->SetAlpha(alpha);
    menuWindow->SetCenter(0.0f, 0.0f);

    if (kanjiAlpha > 0) {
        menuKanji->SetClm(MENU_TEXT_COLUMNS, 0, 0, 1);
        menuKanji->SetColor(7);
        menuKanji->SetAlpha(kanjiAlpha);
#if defined(VERSION_KR) || defined(VERSION_PAL)
        menuKanji->SetPos((ml->page + 2) * 14 + 39, 84.0f);
#else
        x = (ml->page + 2) * 14 + 39;
        menuKanji->SetPos(x, 84.0f);
#endif
        my = 0;
        menuKanji->MakePacket(my, 1);
        menuKanji->Extract(ccKanjiStrSeparate(impItemMenuTag, ml->page));
    }

#if defined(VERSION_KR) || defined(VERSION_PAL)
    x = ml->x;
#else
    n1 = ml->x;
#endif
    if (ml->y < ml->my) {
#if defined(VERSION_KR) || defined(VERSION_PAL)
        x--;
#else
        n1--;
#endif
    }

#if defined(VERSION_KR) || defined(VERSION_PAL)
    menuWindow->DispSelectCursol(39.0f, (ml->select - ml->dy) * 20 + 112, x, ml->select + (ml->page << 8), alpha, 3);
#else
    menuWindow->DispSelectCursol(39.0f, (ml->select - ml->dy) * 20 + 112, n1, ml->select + (ml->page << 8), alpha, 3);
#endif

    SetImportantItemList(ml->page, itlist, 0);

    if (kanjiAlpha > 0) {
        kn = 0;
        ski = 0;
        settingKanji[0]->SetClm(MENU_TEXT_COLUMNS, 0, 0, 1);
        settingKanji[1]->SetClm(MENU_TEXT_COLUMNS, 0, 0, 1);
        font->SetType(1);

        str[0] = 0;

#ifdef VERSION_JP
        for (i = 0; i < 287; i++) {
            il = &itlist[i];
            if (il->category >= 0 && ml->dy <= i) {
                ccKanjiStrcat(str, ccGetItemName(il), MENU_TEXT_COLUMNS);
                useful = ccCheckItemUseful(il->category, il->id);
                if (!useful) {
                    reverseHead |= 1U << (i & 31);
                }
                else if (game->area == 0 && il->category != 12 && (il->category != 15 || !useful)) {
                    reverseHead |= 1U << (i & 31);
                }
                else if (useful == 2) {
                    reverseHead &= ~(1U << (i & 31));

                    // Grunty Flute: field only, outside battle
                    if (il->category == 15 && il->id == 49) {
                        if (game->inBattle) {
                            reverseHead |= 1U << (i & 31);
                        }
                        else if (game->area != 1) {
                            reverseHead |= 1U << (i & 31);
                        }

                    }

                    if (il->category == 15 && il->id >= 273 && il->id < 281 && game->area != 0) {
                        reverseHead |= 1U << (i & 31);
                    }
                }

                if (reverseHead & (1U << (i & 31))) {
                    settingKanji[ski]->SetColor(0);
                    font->SetColor(0);
                }
                else {
                    settingKanji[ski]->SetColor(7);
                    font->SetColor(7);
                }

                settingKanji[ski]->SetAlpha(kanjiAlpha);
                font->SetAlpha(kanjiAlpha);
                int x;
                int y;

                y = (kn + ski * 8) * 20 + 112;
                settingKanji[ski]->SetPos(67.0f, y);
                settingKanji[ski]->MakePacket(kn, 1);
                x = 235;
                font->SetPos(x, y);
                font->MakeNum(0, 2, il->num);
                kn++;
                if (kn >= 8) {
                    settingKanji[ski]->Extract(str);
                    str[0] = 0;
                    kn = 0;
                    ski++;
                }

                if (ski > 0) {
                    break;
                }
            }
        }
#elif defined(VERSION_US)
        for (i = 0; i < 291; i++) {
            il = &itlist[i];
            if (il->category >= 0) {
                if (ml->dy <= i) {
                    ccKanjiStrcat(str, ccGetItemName(il), MENU_TEXT_COLUMNS);

                    rh = 0;
                    useful = ccCheckItemUseful(il->category, il->id);
                    if (!useful) {
                        rh |= 1;
                    }
                    else if (game->area == 0 && il->category != 12 && (il->category != 15 || !useful)) {
                        rh |= 1;
                    }
                    else if (useful == 2) {
                        rh &= ~1;
                        // Grunty Flute: field only, outside battle
                        if (il->category == 15 && il->id == 49) {
                            if (game->inBattle) {
                                rh |= 1;
                            }
                            else if (game->area != 1) {
                                rh |= 1;
                            }
                            else if (game->area == 1 && (game->field == 13 || game->field == 67)) {
                                rh |= 1;
                            }
                        }

                        if (il->category == 15 && il->id >= 273 && il->id < 281) {
                            if (game->area != 0) {
                                rh |= 1;
                            }
                        }
                    }

                    if (rh & 1) {
                        settingKanji[ski]->SetColor(0);
                        font->SetColor(0);
                    }
                    else {
                        settingKanji[ski]->SetColor(7);
                        font->SetColor(7);
                    }
                    settingKanji[ski]->SetAlpha(kanjiAlpha);
                    font->SetAlpha(kanjiAlpha);
                    int x;
                    int y;
                    y = (kn + ski * 8) * 20 + 112;

                    settingKanji[ski]->SetPos(67.0f, y);
                    settingKanji[ski]->MakePacket(kn, 1);
                    x = 235;
                    font->SetPos(x, y);
                    font->MakeNum(0, 2, il->num);

                    kn++;
                    if (kn >= 8) {
                        settingKanji[ski]->Extract(str);
                        str[0] = 0;
                        kn = 0;
                        ski++;
                    }
                    if (ski > 0) {
                        break;
                    }
                }
            }
        }
#else
        for (i = 0; i < 291; i++) {
            il = &itlist[i];
            if (il->category >= 0 && ml->dy <= i) {
                ccKanjiStrcat(str, ccGetItemName(il), MENU_TEXT_COLUMNS);
                rh = 0;
                useful = ccCheckItemUseful(il->category, il->id);
                if (!useful) {
                    rh |= 1;
                }
                else if (game->area == 0 && il->category != 12 && (il->category != 15 || !useful)) {
                    rh |= 1;
                }
                else if (useful == 2) {
                    rh &= ~1;

                    // Grunty Flute: field only, outside battle
                    if (il->category == 15 && il->id == 49) {
                        if (game->inBattle) {
                            rh |= 1;
                        }
                        else if (game->area != 1) {
                            rh |= 1;
                        }
                        else if (game->area == 1 && (game->field == 13 || game->field == 66 || game->field == 67 || game->field == 91)) {
                            rh |= 1;
                        }
                    }

                    if (il->category == 15 && il->id >= 273 && il->id < 281 && game->area != 0) {
                        rh |= 1;
                    }
                }

                if (rh & 1) {
                    settingKanji[ski]->SetColor(0);
                    font->SetColor(0);
                }
                else {
                    settingKanji[ski]->SetColor(7);
                    font->SetColor(7);
                }

                settingKanji[ski]->SetAlpha(kanjiAlpha);
                font->SetAlpha(kanjiAlpha);
                int x;
                int y;

                y = (kn + ski * 8) * 20 + 112;
                settingKanji[ski]->SetPos(67.0f, y);
                settingKanji[ski]->MakePacket(kn, 1);
                x = 235;
                font->SetPos(x, y);
                font->MakeNum(0, 2, il->num);
                kn++;
                if (kn >= 8) {
                    settingKanji[ski]->Extract(str);
                    str[0] = 0;
                    kn = 0;
                    ski++;
                }

                if (ski > 0) {
                    break;
                }
            }
        }
#endif
        if (kn) {
            settingKanji[ski]->Extract(str);
        }
    }
}

void ccMenuCtrl::ThrowItemMenu()
{
    ccMenuList* ml;
    ccItemList itlist[40];
    ccMsgData m;
    ccItemList* il;
    int x;
    int i;
    int mn;
    char str[41];
    char strN[33];
    ml = &menuList[menu];

    switch (proccess) {
    case 0:
        cmndTargetFix = 1;
        ccChangeCmndTarget(0);
        exceptionDisp = 1;
        bgStatus = 1;
        ml->pageNum = 5;

        if (ml->page >= ml->pageNum) {
            ml->page = ml->pageNum - 1;
        }
        if (ml->page < 0) {
            ml->page = 0;
        }
        SetItemList(0, ml->page, itlist, 1);
        proccess++;
        break;
    case 1:

        x = ml->page;
        SelectScr(ml->pageNum, 0, 0);
        if (x != ml->page) {
            kanjiAlpha = -24;
        }
        SetItemList(0, ml->page, itlist, 1);
        il = &itlist[ml->select];

        if (ccSys->pad[0].push & 0x10) {
            if (il->category >= 0 && il->category < 10) {
                ccSeOn(18);
                itemNum = (il->category << 16) | il->id;
#ifdef VERSION_JP
                ChangeMenu(62);
#else
                ChangeMenu(64);
#endif
                break;
            }
        }
        i = OkCancelPush();
        if (i == saveData->assignPADcancel) {
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
            BackMenu();
            break;
        }
        if (i == saveData->assignPADok) {
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
            if (il->category >= 0) {
                exceptionDisp = 2;
                waitCount = 1;
                proccess++;
            }
        }

        m.emode = 0x100;
        SetItemHelp(&m, il->category, il->id);
        ccMsg->DispMsg(&m, 0);
        break;
    case 2:

        SetItemList(0, ml->page, itlist, 0);
        il = &itlist[ml->select];
        mn = il->num;
        if (ccSys->pad[0].repeat & 0x1000) {
            waitCount++;
            if (waitCount > mn) {
                waitCount = mn;
            }
            else {
                ccSeOn(17);
            }
        }
        else if (ccSys->pad[0].repeat & 0x4000) {
            waitCount--;
            if (waitCount <= 0) {
                waitCount = 1;
            }
            else {
                ccSeOn(17);
            }
        }
        else if (ccSys->pad[0].repeat & 0x8000) {
            if (waitCount < mn) {
                waitCount += 10;
                ccSeOn(17);
                if (waitCount > mn) {
                    waitCount = mn;
                }
            }
            else {
                waitCount = mn;
            }
        }
        else if (ccSys->pad[0].repeat & 0x2000) {
            if (waitCount > 1) {
                waitCount -= 10;
                ccSeOn(17);
                if (waitCount <= 0) {
                    waitCount = 1;
                }
            }
            else {
                waitCount = 1;
            }
        }

        i = OkCancelPush();
        if (i == saveData->assignPADcancel) {
            exceptionDisp = 1;
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
            proccess = 1;
        }
        else if (i == saveData->assignPADok) {
            menuStatus = 3;
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
            proccess++;
        }

        m.emode = 0x100;
        m.str[0] = 0;
        m.str[1] = ccKanjiStrSeparate(itemMenuHelp[6], 0);
        m.str[2] = ccKanjiStrSeparate(itemMenuHelp[6], 1);
        m.str[3] = ccKanjiStrSeparate(itemMenuHelp[6], 2);
        ccMsg->DispMsg(&m, 0);
        break;
    case 3:

        if (!menuStatus) {
            SetItemList(0, ml->page, itlist, 0);
            il = &itlist[ml->select];

#ifdef VERSION_US
            str[0] = 0;
            strcat(str, ccKanjiStrSeparate(itemMenuHelp[7], 0));
#elif defined(VERSION_JP) || defined(VERSION_KR)
            strcpy(str, "#G");
            strcat(str, ccGetItemName(il->category, il->id));
            strcat(str, ccKanjiStrSeparate(itemMenuHelp[7], 0));
#endif
            dec2sjis(waitCount, strN, 16, 0);
#ifdef VERSION_PAL
#if LANGUAGE == LANGUAGE_GERMAN
            sprintf(str, "%s #G%s#W wegwerfen#W.", strN, ccGetItemName(il->category, il->id));
#else
            str[0] = 0;
            strcat(str, ccKanjiStrSeparate(itemMenuHelp[7], 0));
            strcat(str, strN);
            strcat(str, " #G");
            strcat(str, ccGetItemName(il->category, il->id));
            strcat(str, "#W.");
#endif
#elif defined(VERSION_US)
            strcat(str, strN);
            strcat(str, " #G");
            strcat(str, ccGetItemName(il->category, il->id));
            strcat(str, "#W.");
#else
            strcat(str, strN);
            strcat(str, ccKanjiStrSeparate(itemMenuHelp[7], 1));
#endif

            ccMsg->OpenInfo(str, 0, 0, 0, -1, -1);

            exceptionDisp = 0;
            menuStatus = 1;
            ml->disp = 11;
            ml->sx = ml->x;
            ml->sy = ml->y;
            ml->x = 6;
            ml->y = 2;
            ml->index = ml->select;
            ml->select = 0;
            SetKanji(menuKanji, dialogDefault);
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
            proccess++;
        }
        break;
    case 4:
#ifdef VERSION_JP
        Select(0, 0);
#else
        Select(0, 0, 0);
#endif
        i = OkCancelPush();
        if (i == saveData->assignPADcancel) {
            menuStatus = 3;
            ccMsg->Close();
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
            proccess++;
        }
        else if (i == saveData->assignPADok) {
            ccMsg->Close();
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
            if (ml->select == 1) {
                menuStatus = 3;
                proccess++;
            }
            else {
                SetItemList(0, ml->page, itlist, 0);
                il = &itlist[ml->index];
                saveData->DelItem(0, il->category, il->id, waitCount);
                menuStatus = 3;
                proccess++;
            }
        }
        break;
    case 5:
        if (!menuStatus) {
            ml->select = ml->index;
            ml->x = ml->sx;
            ml->y = ml->sy;
            ml->disp = 4;
            exceptionDisp = 1;
            menuStatus = 1;
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
#if defined(VERSION_KR) || defined(VERSION_PAL)
            SetItemList(0, ml->page, itlist, 1);
#endif
            proccess = 1;
        }
        break;
    }
}

void ccMenuCtrl::ThrowItemMenuDisp()
{
    ccMenuList* ml;
    int x;
    int y;
    ml = &menuList[menu];

    ItemMenuDisp();

    if (exceptionDisp == 2) {
        x = ml->x * 14 + 87;
        y = (ml->select - ml->dy) * 20 + 112;
        menuWindowPr->SetColor(7);
        menuWindowPr->SetAlpha(alpha);
        menuWindowPr->SetPos(x, y - 16);
        menuWindowPr->DispSquareW2(5, 2, 1, 0);
        menuWindowPr->DispSelectCursol(x, y, 8, 0, alpha, 6);
        menuKanjiPr->Extract(shopStr);
        menuKanjiPr->SetClm(MENU_TEXT_COLUMNS, 0, 0, 1);
        menuKanjiPr->SetColor(7);
        menuKanjiPr->SetAlpha(alpha);
        menuKanjiPr->SetPos(x + 14, y);
        menuKanjiPr->MakePacket(6, 1);
        font->SetColor(22);
        font->SetAlpha(alpha);

        font->SetPos(x + 106, y);
        font->MakeNum(0, 2, waitCount);
    }
}

static inline float& WidthOf(ccCharBaseParam* base)
{
    return base->width;
}

// Target of the last menu's skill or item; area skills fill subTarget
void ccMenuCtrl::TargetMenu()
{
    ccMenuList* ml;
    ccMenuList* mlPrev;
    int i;
    char str[177];
#if defined(VERSION_KR) || defined(VERSION_PAL)
    int sid;
    int cnum;
#endif
    ccChar* cmnd;
    ccChar* cmndList[8];
    int tt;
    float tr;
    ccItemList itlist[40];
    short sl[20];
    ccSkillParam* spm;
    ccItemParam* ipm;
#if defined(VERSION_US) || defined(VERSION_JP)
    int sid;
    int cnum;
#endif

    ml = &menuList[menu];
    mlPrev = &menuList[ml->prev];
    switch (proccess) {
    case 0:
        ml->select = 0;
        for (i = 0; i < 16; i++) {
            subTarget[i] = 0;
        }

        proccess++;
    case 1:
        str[0] = 0;
        tt = 0;
        tr = 0.0f;
        spm = 0;
        ipm = 0;
        sid = -1;
        cnum = 0;
        switch (ml->prev) {
        case 4:
            SetSkillList(0, mlPrev->page, sl, 0);
            sid = sl[mlPrev->select];
            spm = ccGetSkillParam(sid);
            break;
        case 5: {
            ccItemList* il;

            SetItemList(0, mlPrev->page, itlist, 0);
            il = &itlist[mlPrev->select];
            ipm = ccGetItemParam((il->category << 16) + (il->id & 0xFFFF));
            if (il->category == 13 && il->id == 0) {
                sceVu0FVECTOR pos;

#ifdef VERSION_US
                cmnd = cmndSortRoot;
                for (; cmnd; cmnd = cmnd->GetCmndSort()) {
                    if (cnum >= 8) {
                        break;
                    }

                    if (cmnd->cmndDist <= 7000.0f && (cmnd->base->type & 0x28000)) {
                        sceVu0CopyVector(pos, cmnd->pos);
                        if (ccCheckCameraDeg(pos, 0x1400)) {
                            ccKanjiStrcat(str, NameOf(cmnd), MENU_TEXT_COLUMNS);
                            cmndList[cnum] = cmnd;
                            cnum++;
                        }
                    }
                }
#else
                for (cmnd = cmndSortRoot; cmnd; cmnd = cmnd->GetCmndSort()) {
                    if (cnum >= 8) {
                        break;
                    }

                    if (cmnd->cmndDist <= 7000.0f && (cmnd->base->type & 0x28000)) {
                        sceVu0CopyVector(pos, cmnd->pos);
                        if (ccCheckCameraDeg(pos, 0x1400)) {
                            ccKanjiStrcat(str, NameOf(cmnd), MENU_TEXT_COLUMNS);
                            cmndList[cnum] = cmnd;
                            cnum++;
                        }
                    }
                }
#endif

                goto targetsReady;
            }
            else if (il->category == 10 && il->id >= 18) {
                int i;

                for (i = 0; i < 3; i++) {
                    cmnd = ccPartyManager.memberChar[i];
#ifdef VERSION_US
                    if (cmnd) {
                        if (cmnd->condition.dead == 0) {
                            ccKanjiStrcat(str, NameOf(cmnd), MENU_TEXT_COLUMNS);
                            cmndList[cnum] = cmnd;
                            cnum++;
                        }
                    }
#else
                    if (cmnd && cmnd->condition.dead == 0) {
                        ccKanjiStrcat(str, NameOf(cmnd), MENU_TEXT_COLUMNS);
                        cmndList[cnum] = cmnd;
                        cnum++;
                    }
#endif
                }

                goto targetsReady;
            }
            else {
                sid = ipm->skillID;
                if (sid >= 0) {
                    spm = ccGetSkillParam(sid);
                }
            }
            break;
        }
        }

        if (spm) {
            int i;

            tt = spm->targetType;
            tr = spm->triggerRange;
            if (tt & 3) {
                for (i = 0; i < 3; i++) {
                    cmnd = ccPartyManager.memberChar[i];
                    if (cmnd) {
                        if (sid == 180) {
                            if (cmnd->condition.dead == 0 || cmnd->condition.dead == 5) {
                                continue;
                            }
                        }
                        else if (cmnd->condition.dead != 0) {
                            continue;
                        }

                        ccKanjiStrcat(str, NameOf(cmnd), MENU_TEXT_COLUMNS);
                        cmndList[cnum] = cmnd;
                        cnum++;
                    }
                }
            }

            cmnd = cmndSortRoot;
            while (cmnd) {
                sceVu0FVECTOR pos;
                int i;

                if (cnum >= 8) {
                    break;
                }

#if defined(VERSION_KR) || defined(VERSION_PAL)
                if (cmnd->cmndDist <= tr + cmnd->base->width && (tt & cmnd->base->type) && !(cmnd->base->type & 3) && cmnd->condition.dead == 0) {
                    sceVu0CopyVector(pos, cmnd->pos);
                    i = ccCheckCameraDeg(pos, 0x1400);
                    if (i) {
                        if ((sid == 2 || sid == 3 || sid == 4 || sid == 5)) {
                            if (cmnd->base->type & 0x60) {
                                ccEnemyParam* ep = (ccEnemyParam*)cmnd->personality;

                                if (ep->PPcount == 0) {
                                    cmnd = cmnd->cmndSort;
                                    continue;
                                }
                            }
                            else if (cmnd->base->type & 0x80) {
                                ccBossParam* ep = (ccBossParam*)cmnd->personality;

                                if (ep->PPcount == 0) {
                                    cmnd = cmnd->cmndSort;
                                    continue;
                                }
                            }
                        }

                        ccKanjiStrcat(str, NameOf(cmnd), MENU_TEXT_COLUMNS);
                        cmndList[cnum] = cmnd;
                        cnum++;
                    }
                }
#else
                if (cmnd->cmndDist <= tr + WidthOf(cmnd->base) && (tt & cmnd->base->type) && !(cmnd->base->type & 3) && cmnd->condition.dead == 0) {
                    sceVu0CopyVector(pos, cmnd->pos);
                    i = ccCheckCameraDeg(pos, 0x1400);
                    if (i) {
#ifdef VERSION_JP
                        if (((unsigned int)(sid - 2) < 3 || sid == 5)) {
#else
                        if ((sid == 2 || sid == 3 || sid == 4 || sid == 5)) {
#endif
                            if (cmnd->base->type & 0x60) {
                                ccEnemyParam* ep = (ccEnemyParam*)cmnd->personality;

                                if (ep->PPcount == 0) {
                                    cmnd = cmnd->cmndSort;
                                    continue;
                                }
                            }
                            else if (cmnd->base->type & 0x80) {
                                ccBossParam* ep = (ccBossParam*)cmnd->personality;

                                if (ep->PPcount == 0) {
                                    cmnd = cmnd->cmndSort;
                                    continue;
                                }
                            }
                        }

                        ccKanjiStrcat(str, NameOf(cmnd), MENU_TEXT_COLUMNS);
                        cmndList[cnum] = cmnd;
                        cnum++;
                    }
                }
#endif

                cmnd = cmnd->cmndSort;
            }
        }
    targetsReady:
        ml->my = cnum;
        if (ml->my < 8) {
            ml->y = ml->my;
        }
        else {
            ml->y = 8;
        }

        if (tt != -1 && cnum == 0) {
            ml->disp = 4;
#ifdef VERSION_JP
            if (((unsigned int)(sid - 2) < 3 || sid == 5)) {
                OpenInfo3(ccKanjiStrSeparate(targetMenuDrainWarn, 0), ccKanjiStrSeparate(targetMenuDrainWarn, 1), ccKanjiStrSeparate(targetMenuDrainWarn, 2), -1, -1);
            }
#elif defined(VERSION_KR)
            if ((sid == 2 || sid == 3 || sid == 4 || sid == 5)) {
                OpenInfo3(ccKanjiStrSeparate(targetMenuDrainWarn, 0), ccKanjiStrSeparate(targetMenuDrainWarn, 1), ccKanjiStrSeparate(targetMenuDrainWarn, 2), -1, -1);
            }
#elif defined(VERSION_PAL)
            if ((sid == 2 || sid == 3 || sid == 4 || sid == 5)) {
                ccOpenInfoStr(targetMenuDrainWarn);
            }
#else
            if ((sid == 2 || sid == 3 || sid == 4 || sid == 5)) {
                OpenInfo2(ccKanjiStrSeparate(targetMenuDrainWarn, 0), ccKanjiStrSeparate(targetMenuDrainWarn, 1));
            }
#endif
            else {
                OpenInfo1(targetMenuWarn);
            }

            proccess++;
            break;
        }

#ifdef VERSION_JP
        if (((unsigned int)(sid - 2) < 3 || sid == 5) && drainStatus == 0) {
            drainStatus = 1;
        }
#elif defined(VERSION_US)
        if (sid == 2 || sid == 3 || sid == 4 || sid == 5) {
            if (drainStatus == 0) {
                drainStatus = 1;
            }
        }
#else
        if ((sid == 2 || sid == 3 || sid == 4 || sid == 5) && drainStatus == 0) {
            drainStatus = 1;
        }
#endif

        bgStatus = 3;
        if (tt != -1) {
            ml->disp = 6;
            menuKanji->Extract(str);
#ifdef VERSION_JP
            Select(0, 0);
#else
            Select(0, 0, 0);
#endif
            cmndTargetFix = 1;
            ccChangeCmndTarget(cmndList[ml->select]);
            if ((spm && (spm->type & 0x6000)) || sid == 3 || sid == 5) {
                ccChar* cmndt;
                sceVu0FVECTOR pos0;
                int i;

                cmndt = (spm->type & 0x2000) ? plw.pw : cmndTarget;

                sceVu0CopyVector(pos0, cmndt->posP);
                if (cmndTarget->base->type & 6) {
                    cmnd = cmndPcRoot;
                }
                else if (cmndTarget->base->type & 0xE0) {
                    cmnd = cmndEneRoot;
                }
                else {
                    cmnd = cmndObjRoot;
                }

                i = 0;
                while (cmnd) {
                    if (cmnd != cmndTarget && cmnd->condition.dead == 0) {
                        if (sid == 3 || sid == 5) {
                            if (cmnd->base->type & 0x60) {
                                ccEnemyParam* ep = (ccEnemyParam*)cmnd->personality;

                                if (ep->PPcount == 0) {
                                    cmnd = cmnd->cmndLink;
                                    continue;
                                }
                            }
                            else if (cmnd->base->type & 0x80) {
                                ccBossParam* ep = (ccBossParam*)cmnd->personality;

                                if (ep->PPcount == 0) {
                                    cmnd = cmnd->cmndLink;
                                    continue;
                                }
                            }
                        }

                        sceVu0FVECTOR pos1;
                        float dist;

                        sceVu0CopyVector(pos1, cmnd->posP);
                        sceVu0SubVector(pos1, pos1, pos0);
                        pos1[2] = 0.0f;
                        pos1[3] = 1.0f;
                        dist = sqrtf(sceVu0InnerProduct(pos1, pos1));
#if defined(VERSION_KR) || defined(VERSION_PAL)
                        if (dist <= spm->targetRange + cmnd->base->width) {
#else
                        if (dist <= spm->targetRange + WidthOf(cmnd->base)) {
#endif
                            subTarget[i] = cmnd;
                            i++;
                            if (i >= 16) {
                                break;
                            }
                        }
                    }

                    cmnd = cmnd->cmndLink;
                }
            }

            ccMsgData m;
            int i;

            m.emode = 0x100;
            switch (ml->prev) {
            case 4:
                strcpy(str, spm->name);
#ifdef VERSION_JP
                strcat(str, targetMenuInfo);
                m.str[0] = 0;
                m.str[1] = str;
                m.str[2] = 0;
#elif defined(VERSION_KR)
                strcat(str, ccKanjiStrSeparate(targetMenuInfo, 0));
                m.str[0] = 0;
                m.str[1] = str;
                m.str[2] = ccKanjiStrSeparate(targetMenuInfo, 1);
#else
                strcat(str, ccKanjiStrSeparate(targetMenuInfo, 1));
                m.str[0] = 0;
                m.str[1] = ccKanjiStrSeparate(targetMenuInfo, 0);
                m.str[2] = str;
#endif
                m.str[3] = 0;
                ccMsg->DispMsg(&m, 0);
                break;
            case 5:
                strcpy(str, ipm->name);
#ifdef VERSION_JP
                strcat(str, targetMenuInfo);
                m.str[0] = 0;
                m.str[1] = str;
                m.str[2] = 0;
#elif defined(VERSION_KR)
                strcat(str, ccKanjiStrSeparate(targetMenuInfo, 0));
                m.str[0] = 0;
                m.str[1] = str;
                m.str[2] = ccKanjiStrSeparate(targetMenuInfo, 1);
#else
                strcat(str, ccKanjiStrSeparate(targetMenuInfo, 1));
                m.str[0] = 0;
                m.str[1] = ccKanjiStrSeparate(targetMenuInfo, 0);
                m.str[2] = str;
#endif
                m.str[3] = 0;
                ccMsg->DispMsg(&m, 0);
                break;
            }

            i = OkCancelPush();
            if (i == saveData->assignPADcancel) {
                cmndTargetFix = 1;
                ccChangeCmndTarget(0);
                drainStatus = 3;
                BackMenu();
                goto targetReturn;
            }
            else if (i == saveData->assignPADok) {
                drainStatus = 3;
            }
            else {
            targetReturn:
                return;
            }
        }

        switch (ml->prev) {
        case 4: {
            int i;

#ifdef VERSION_JP
            if (((unsigned int)(sid - 2) < 3 || sid == 5)) {
                int sp;

                cmndTarget->EntryAffect(plw.pw, 13, 0, 0, 0);
                for (i = 0; i < 16; i++) {
                    if (subTarget[i]) {
                        subTarget[i]->EntryAffect(plw.pw, 13, 0, 0, 0);
                    }
                }

                ccMenu->plAttack = 0;
                sp = plw.pw->SP - spm->cost;
                if (sp < 0) {
                    sp = 0;
                }

                plw.pw->SP = sp;
                itemNum = sid;
                ChangeMenu(64);
                break;
            }
#else
            if ((sid == 2 || sid == 3 || sid == 4 || sid == 5)) {
                int sp;

                cmndTarget->EntryAffect(plw.pw, 13, 0, 0, 0);
                for (i = 0; i < 16; i++) {
                    if (subTarget[i]) {
                        subTarget[i]->EntryAffect(plw.pw, 13, 0, 0, 0);
                    }
                }

                ccMenu->plAttack = 0;
                sp = plw.pw->SP - spm->cost;
                if (sp < 0) {
                    sp = 0;
                }

                plw.pw->SP = sp;
                itemNum = sid;
                ChangeMenu(66);
                break;
            }
#endif

            menuStatus = 3;
            panelStatus = 1;
            ccSkillRequest(plw.pw, cmndTarget, sid);
            {
                int i;

                if (still) {
                    ccWakeAllThread();
                    Disp();
                    ccBreathThread(1);
                    StillOff();
                }

#ifndef VERSION_JP
                Disp();
                ccBreathThread(1);
#endif
                while (ccSkillCheck(plw.pw) >= 2) {
                    Disp();
                    ccBreathThread(1);
                }

                ccChangeCmndTarget(0);
                for (i = 0; i < 6; i++) {
                    Disp();
                    ccBreathThread(1);
                }

                CloseMenu();
            }
            break;
        }
        case 5: {
            ccItemList* il;

            il = &itlist[mlPrev->select];
            saveData->DelItem(0, il->category, il->id, 1);
            menuStatus = 3;
#ifdef VERSION_JP
            ccUseItemRequest(plw.pw, cmndTarget, (il->category << 16) | (unsigned short)il->id);
#else
            ccUseItemRequest(plw.pw, cmndTarget, (il->category << 16) | (unsigned short)il->id, 0);
#endif
            panelStatus = 1;
            {
                int i;

                if (still) {
                    ccWakeAllThread();
                    Disp();
                    ccBreathThread(1);
                    StillOff();
                }

#ifndef VERSION_JP
                Disp();
                ccBreathThread(1);
#endif
                while (ccSkillCheck(plw.pw) >= 2) {
                    Disp();
                    ccBreathThread(1);
                }

                ccChangeCmndTarget(0);
                for (i = 0; i < 6; i++) {
                    Disp();
                    ccBreathThread(1);
                }

                CloseMenu();
            }
            break;
        }
        }
        break;
    case 2:
        if (ccMsg->Check(0)) {
            ccMsg->Close();
            BackMenu();
        }
        break;
    }
}

#if defined(VERSION_US) || defined(VERSION_JP)
static inline int HalfUp(int v)
{
    return (v + 1) / 2;
}
#endif

// Drains the target, rolls erosion effects, evolves the bracelet
void ccMenuCtrl::DataDrainMenu()
{
    ccMenuList* ml;

    ml = &menuList[menu];
    switch (proccess) {
    case 0: {
        int fn;
        int r;
        int bgcol;
        int sn;
        ccTscb* tsmEne;
        ccTscb* tsmStrm;
        ccStream* ccs;
        float fl;

#if defined(VERSION_KR) || defined(VERSION_PAL)
        game->pauseFlag = 1;
        fn = menuFade->EntryFade(25, 0, 0x80000000, 0.0f, 0.0f, LAYER_W, 448.0f);
#else
        fn = menuFade->EntryFade(25, 0, 0x80000000, 0.0f, 0.0f, 512.0f, 448.0f);
#endif
        waitCount = 0;
        do {
            if (waitCount % 6 == 0) {
                r = rand() % 3 + 3;
                menuNoiz->SetNoizRn(r);
                menuNoiz->SetNoizBs(r);
            }

            menuNoiz->SetNoizBr(10);
            waitCount++;
            Disp();
            ccBreathThread(1);
        } while (menuFade->CheckFade(fn));
        if (still == 1) {
            StillOff();
        }

        bgcol = ccSys->bgColor;
        ccSys->SetClearColor(0);
        ccBreathThread(2);
        menuFade->DeleteFade(fn);
#ifdef VERSION_JP
        if (ccSys->pad[0].direct & saveData->assignPADcancel) {
            goto skip;
        }
#else
        if (cmndTarget->base->type & 0x80) {
            cmndTarget->EntryAffect(plw.pw, 21, 0, 0, 0);
        }
#endif

        tsmEne = 0;
        if (ccCheckTarget(cmndTarget)) {
            if (cmndTarget->base->type & 0x60) {
                if (!saveData->drainDemo) {
                    goto skip;
                }

                switch (ccCheckObjectSize(cmndTarget)) {
                case 4:
#ifdef VERSION_JP
                    sn = 94;
#elif defined(VERSION_US)
                    sn = 109;
#else
                    sn = 115;
#endif
                    break;
                case 3:
#ifdef VERSION_JP
                    sn = 95;
#elif defined(VERSION_US)
                    sn = 110;
#else
                    sn = 116;
#endif
                    break;
                case 1:
#ifdef VERSION_JP
                    sn = 96;
#elif defined(VERSION_US)
                    sn = 111;
#else
                    sn = 117;
#endif
                    break;
                }
            }
            else {
#if defined(VERSION_KR) || defined(VERSION_PAL)
                r = CharBaseIdNoCSE(cmndTarget);
#else
                r = cmndTarget->base->id;
#endif
                if (r == 0) {
                    sn = 18;
                }
                else if (r == 1) {
                    sn = 37;
                }
                else if (r == 2) {
                    sn = 44;
                }

#ifndef VERSION_JP
                else if (r == 3) {
                    sn = 67;
                }
                else if (r == 4) {
                    sn = 69;
                }
                else if (r == 5) {
#ifdef VERSION_US
                    sn = 111;
#else
                    sn = 96;
#endif
                }
                else if (r == 6) {
#ifdef VERSION_US
                    sn = 111;
#else
                    sn = 100;
#endif
                }
                else if (r == 7) {
#ifdef VERSION_US
                    sn = 100;
#else
                    sn = 106;
#endif
                }
#endif
                else {
#ifdef VERSION_JP
                    sn = 96;
#elif defined(VERSION_US)
                    sn = 111;
#else
                    sn = 117;
#endif
                }
            }
        }
        else {
#ifdef VERSION_JP
            sn = 94;
#elif defined(VERSION_US)
            sn = 109;
#else
            sn = 115;
#endif
        }

        tsmStrm = ccStartThread(ccThExecuteStream, 0x41, 0x1000);
        tsmStrm->SetParam(0, sn);
        ccBreathThread(2);
        if (ccCheckTarget(cmndTarget)) {
            while ((ccs = ccGetStreamAdrs()) == 0) {
                ccBreathThread(1);
            }

            while (!(ccs->state & 8)) {
                ccBreathThread(1);
            }

            if (cmndTarget->base->type & 0x60) {
                tsmEne = ccStartThread(ccThDrainEnemy, 0x41, 0x800);
                tsmEne->param[0] = (spointer)cmndTarget;
#ifdef VERSION_JP
                tsmEne->param[1] = 1;
#else
                tsmEne->param[1] = 0;
#endif
                tsmEne->param[2] = (spointer)ccs;
            }
        }

        for (;;) {
            if (tsmEne) {
                fn = ccGetStreamFrame();
                sn = ccGetStreamNum();
                if (sn == 0) {
#ifdef VERSION_PAL
                    if (fn == 229 * 5 / 6) {
                        tsmEne->param[1] = 3;
                    }
                    else if (fn == 30 * 5 / 6) {
                        tsmEne->param[1] = 1;
                    }
#else
                    if (fn == 229) {
                        tsmEne->param[1] = 3;
                    }

#ifndef VERSION_JP
                    else if (fn == 30) {
                        tsmEne->param[1] = 1;
                    }
#endif
#endif
                }
            }

            if (tsmStrm->param[0] == -1) {
                break;
            }

            ccBreathThread(1);
        }

        if (tsmEne) {
            tsmEne->param[1] = 3;
            ccDeleteThread(tsmEne);
        }

        ccDeleteThread(tsmStrm);
    skip:
        fl = 0.0f;
        switch (itemNum) {
        case 2:
            fl = 1.0f;
            break;
        case 3:
            fl = 1.5f;
            break;
        case 4:
            fl = 1.5f;
            break;
        case 5:
            fl = 3.0f;
            break;
        }

        saveData->AddLvErosion(BaseOf(cmndTarget)->level - BaseOf(plw.pw)->level, fl);
        drainItemCnt = 0;
        for (int i = 0; i < 17; i++) {
            drainItem[i] = -1;
        }

        if (cmndTarget->base->type & 0x60) {
            ccEnemyParamData* ed;

#if defined(VERSION_KR) || defined(VERSION_PAL)
            ed = ccGetEnemyParam(CharBaseIdNoCSE(cmndTarget));
#else
            ed = ccGetEnemyParam(cmndTarget->base->id);
#endif
            if (itemNum >= 4) {
                fn = rand() % 100 + 60;
            }
            else {
                fn = rand() % 100 + saveData->GetErosion() / 2;
            }

            drainItemCnt++;
            if (fn >= 96) {
                drainItem[0] = ed->item[2];
            }
            else if (fn >= 50) {
                drainItem[0] = ed->item[1];
            }
            else {
                drainItem[0] = ed->item[0];
            }
        }
        else if (cmndTarget->base->type & 0x80) {
            ccBossParamData* ed;

#if defined(VERSION_KR) || defined(VERSION_PAL)
            ed = ccGetBossParam(CharBaseIdNoCSE(cmndTarget));
#else
            ed = ccGetBossParam(cmndTarget->base->id);
#endif
            drainItemCnt++;
            drainItem[0] = ed->item[0];
        }

        if (itemNum == 3 || itemNum == 5) {
            ccChar* cmnd;
            sceVu0FVECTOR pos0;

            cmnd = cmndEneRoot;
            sceVu0CopyVector(pos0, cmndTarget->posP);
            sn = 0;
            while (cmnd) {
                if (cmnd != cmndTarget && cmnd->condition.dead == 0) {
                    if (cmnd->base->type & 0x60) {
                        ccEnemyParam* ep = (ccEnemyParam*)cmnd->personality;

                        if (ep->PPcount == 0) {
                            cmnd = cmnd->cmndLink;
                            continue;
                        }
                    }
                    else if (cmnd->base->type & 0x80) {
                        ccBossParam* ep = (ccBossParam*)cmnd->personality;

                        if (ep->PPcount == 0) {
                            cmnd = cmnd->cmndLink;
                            continue;
                        }
                    }

                    ccSkillParam* spm;
                    sceVu0FVECTOR pos;
                    float dist;

                    spm = ccGetSkillParam(itemNum);
                    sceVu0CopyVector(pos, cmnd->posP);
                    sceVu0SubVector(pos, pos, pos0);
                    pos[2] = 0.0f;
                    pos[3] = 1.0f;
                    dist = sqrtf(sceVu0InnerProduct(pos, pos));
                    if (dist <= spm->targetRange + WidthOf(cmnd->base)) {
                        if (cmnd->base->type & 0x60) {
                            ccEnemyParamData* ed;

                            ed = ccGetEnemyParam(cmnd->base->id);
                            fn = rand() % 100 + saveData->GetErosion() / 2;
                            drainItemCnt++;
                            if (fn >= 96) {
                                drainItem[sn + 1] = ed->item[0];
                            }
                            else if (fn >= 50) {
                                drainItem[sn + 1] = ed->item[1];
                            }
                            else {
                                drainItem[sn + 1] = ed->item[2];
                            }
                        }
                        else if (cmnd->base->type & 0x80) {
                            ccBossParamData* ed;

                            ed = ccGetBossParam(cmnd->base->id);
                            drainItemCnt++;
                            drainItem[sn + 1] = ed->item[0];
                        }

                        sn++;
                        if (sn >= 16) {
                            break;
                        }
                    }
                }

                cmnd = cmnd->GetCmndLink();
            }
        }

        if (!(cmndTarget->base->type & 0x80)) {
            ccDeleteCmnd(cmndTarget);
        }

        cmndTarget = 0;
        cmndTargetPrev = 0;
#if defined(VERSION_KR) || defined(VERSION_PAL)
        game->pauseFlag = 0;
        plw.pw->pauseSW = 1;
        plw.pw->noDeathFlag = 1;
#endif
        ccSys->SetClearColor(bgcol & 0xFFFFFF);
        menuFade->EntryFlash(20, 0x70C0A020, 0.0f, 0.0f, LAYER_W, 448.0f);
        ccWakeAllThread();
        Disp();
        ccBreathThread(1);
        Disp();
        ccBreathThread(1);
        Disp();
        ccBreathThread(1);
    }
    case 1:
        if (saveData->erosion / 2 < rand() % 100) {
            proccess = proccess + 1;
        }
        else {
            proccess = 10;
        }
        break;
    case 2:
        waitCount++;
        if (waitCount > 45) {
            menuNoiz->SetNoiz(0, 0, 0);
            Disp();
            ccBreathThread(1);
            Disp();
            ccBreathThread(1);
            ccMsg->OpenInfo(ccKanjiStrSeparate(dataDrainWarn, 0), 0, 0, 0, -1, -1);
            bgStatus = 1;
            ccSleepAllThread();
            StillOn();
            proccess++;
        }
        else if (waitCount % 8 == 0) {
            int r;

            r = rand() % 4 + 3;
            menuNoiz->SetNoizRn(r);
            menuNoiz->SetNoizBs(r);
        }
        else {
            menuNoiz->SetNoizBr(10);
        }
        break;
    case 3:
        if (ccMsg->Check(0)) {
            ccMsg->Close();
            proccess = 20;
        }
        break;
    case 10: {
        int ero;
#if defined(VERSION_KR) || defined(VERSION_PAL)
        ccBattleAbility* baTemp;
        int rnd;
        ccSpcParam* param;
#endif
        ccChar* c;
#if defined(VERSION_US) || defined(VERSION_JP)
        ccSpcParam* param;
        ccBattleAbility* baTemp;
#endif
        ccBattleAbility* baTime;
        sceVu0FVECTOR pos;
        int exp;
#if defined(VERSION_US) || defined(VERSION_JP)
        int rnd;
#endif

        ero = saveData->GetErosion();
        ml->index = dataDrainErosionTbl[ero / 25][rand() % 16];
        ml->page = 0;
        param = (ccSpcParam*)plw.pw->personality;
        baTemp = &((ccSpcParam*)plw.pw->personality)->temp.battleAbility;
        baTime = &((ccSpcParam*)plw.pw->personality)->time.battleAbility;
        sceVu0CopyVector(pos, plw.pw->pos);
        rnd = rand() % 1001;
        switch (ml->index) {
        case 0:
            for (int i = 0; i < 3; i++) {
                c = ccPartyManager.GetMemberChar(i);
                if (c && c->condition.dead == 0) {
                    effHeal(c, 1);
                    c->HP = c->maxHP;
                    c->SP = c->maxSP;
                }
            }
            break;
        case 1:
            if (plw.pw->condition.dead == 0) {
                baTemp->pAtk = -20;
#ifdef VERSION_JP
                baTime->pAtk = 1800;
                SetConditionNum(plw.pw, 7);
#elif defined(VERSION_US)
                baTime->pAtk = 900;
                SetConditionNum(plw.pw, 7);
#else
                baTime->pAtk = ABILITY_DOWN_TIME;
                plw.pw->conditionNum = 7;
#endif
                effSkillStartEffect(plw.pw, 0, 1);
            }
            break;
        case 2:
            if (plw.pw->condition.dead == 0) {
                baTemp->pDef = -20;
#ifdef VERSION_JP
                baTime->pDef = 1800;
                SetConditionNum(plw.pw, 8);
#elif defined(VERSION_US)
                baTime->pDef = 900;
                SetConditionNum(plw.pw, 8);
#else
                baTime->pDef = ABILITY_DOWN_TIME;
                plw.pw->conditionNum = 8;
#endif
                effSkillStartEffect(plw.pw, 0, 1);
            }
            break;
        case 3:
            if (plw.pw->condition.dead == 0) {
                baTemp->pHit = -20;
#ifdef VERSION_JP
                baTime->pHit = 1800;
                SetConditionNum(plw.pw, 9);
#elif defined(VERSION_US)
                baTime->pHit = 900;
                SetConditionNum(plw.pw, 9);
#else
                baTime->pHit = ABILITY_DOWN_TIME;
                plw.pw->conditionNum = 9;
#endif
                effSkillStartEffect(plw.pw, 0, 1);
            }
            break;
        case 4:
            if (plw.pw->condition.dead == 0) {
                baTemp->mAtk = -20;
#ifdef VERSION_JP
                baTime->mAtk = 1800;
                SetConditionNum(plw.pw, 10);
#elif defined(VERSION_US)
                baTime->mAtk = 900;
                SetConditionNum(plw.pw, 10);
#else
                baTime->mAtk = ABILITY_DOWN_TIME;
                plw.pw->conditionNum = 10;
#endif
                effSkillStartEffect(plw.pw, 0, 1);
            }
            break;
        case 5:
            if (!plw.pw->condition.dead) {
                baTemp->mDef = -20;
#ifdef VERSION_JP
                baTime->mDef = 1800;
                SetConditionNum(plw.pw, 11);
#elif defined(VERSION_US)
                baTime->mDef = 900;
                SetConditionNum(plw.pw, 11);
#else
                baTime->mDef = ABILITY_DOWN_TIME;
                plw.pw->conditionNum = 11;
#endif
                effSkillStartEffect(plw.pw, 0, 1);
            }
            break;
        case 6:
            if (plw.pw->condition.dead == 0) {
                baTemp->mHit = -20;
#ifdef VERSION_JP
                baTime->mHit = 1800;
                SetConditionNum(plw.pw, 12);
#elif defined(VERSION_US)
                baTime->mHit = 900;
                SetConditionNum(plw.pw, 12);
#else
                baTime->mHit = ABILITY_DOWN_TIME;
                plw.pw->conditionNum = 12;
#endif
                effSkillStartEffect(plw.pw, 0, 1);
            }
            break;
        case 7:
            if (plw.pw->GetCondition()->dead == 0) {
                if (rnd >= param->real.tolerance.body) {
#if defined(VERSION_KR) || defined(VERSION_PAL)
                    plw.pw->GetCondition()->poison = POISON_TIME;
#else
                    plw.pw->GetCondition()->poison = 5400;
#endif
                    plw.pw->conditionNum = 0;
                }
                else {
#ifdef VERSION_JP
                    ccEntryFlyFont(2, "MISS", pos, 1.4f, 1.5f, -20);
#else
                    ccEntryFlyFontNewMiss(pos, plw.pw);
#endif
                }

                effSkillStartEffect(plw.pw, 0, 1);
            }
            break;
        case 8:
            if (plw.pw->GetCondition()->dead == 0) {
                if (rnd >= param->real.tolerance.body) {
#ifdef VERSION_JP
                    plw.pw->GetCondition()->paralysis = 600;
                    SetConditionNum(plw.pw, 1);
#elif defined(VERSION_US)
                    plw.pw->GetCondition()->paralysis = 450;
                    SetConditionNum(plw.pw, 1);
#else
                    plw.pw->GetCondition()->paralysis = PARALYSIS_TIME;
                    plw.pw->conditionNum = 1;
#endif
                }
                else {
#ifdef VERSION_JP
                    ccEntryFlyFont(2, "MISS", pos, 1.4f, 1.5f, -20);
#else
                    ccEntryFlyFontNewMiss(pos, plw.pw);
#endif
                }

                effSkillStartEffect(plw.pw, 0, 1);
            }
            break;
        case 9:
            if (plw.pw->GetCondition()->dead == 0) {
                if (rnd >= param->real.tolerance.body) {
#ifdef VERSION_JP
                    plw.pw->GetCondition()->speed = 1800;
                    SetSpeedValue(plw.pw, 0.5f);
                    SetConditionNum(plw.pw, 2);
#elif defined(VERSION_KR)
                    plw.pw->GetCondition()->speed = SPEED_DOWN_TIME;
                    plw.pw->GetCondition()->speedValue = 0.5f;
                    plw.pw->conditionNum = 2;
#elif defined(VERSION_PAL)
                    plw.pw->GetCondition()->speed = SPEED_DOWN_TIME;
                    plw.pw->GetCondition()->speedValue = 0.6f;
                    plw.pw->conditionNum = 2;
#else
                    plw.pw->GetCondition()->speed = 900;
                    SetSpeedValue(plw.pw, 0.5f);
                    SetConditionNum(plw.pw, 2);
#endif
                }
                else {
#ifdef VERSION_JP
                    ccEntryFlyFont(2, "MISS", pos, 1.4f, 1.5f, -20);
#else
                    ccEntryFlyFontNewMiss(pos, plw.pw);
#endif
                }

                effSkillStartEffect(plw.pw, 0, 1);
            }
            break;
        case 10:
            if (plw.pw->GetCondition()->dead == 0) {
                if (rnd >= param->real.tolerance.spirit) {
#if defined(VERSION_KR) || defined(VERSION_PAL)
                    plw.pw->GetCondition()->charm = CHARM_TIME;
                    plw.pw->conditionNum = 3;
#else
                    plw.pw->GetCondition()->charm = 300;
                    SetConditionNum(plw.pw, 3);
#endif
                }
                else {
#ifdef VERSION_JP
                    ccEntryFlyFont(2, "MISS", pos, 1.4f, 1.5f, -20);
#else
                    ccEntryFlyFontNewMiss(pos, plw.pw);
#endif
                }

                effSkillStartEffect(plw.pw, 0, 1);
            }
            break;
        case 11:
            if (plw.pw->GetCondition()->dead == 0) {
                if (rnd >= param->real.tolerance.spirit) {
#if defined(VERSION_KR) || defined(VERSION_PAL)
                    plw.pw->GetCondition()->confusion = CONFUSION_TIME;
                    plw.pw->conditionNum = 4;
#else
                    plw.pw->GetCondition()->confusion = 300;
                    SetConditionNum(plw.pw, 4);
#endif
                }
                else {
#ifdef VERSION_JP
                    ccEntryFlyFont(2, "MISS", pos, 1.4f, 1.5f, -20);
#else
                    ccEntryFlyFontNewMiss(pos, plw.pw);
#endif
                }

                effSkillStartEffect(plw.pw, 0, 1);
            }
            break;
        case 12:
            if (plw.pw->GetCondition()->dead == 0) {
                if (rnd >= param->real.tolerance.spirit) {
#ifdef VERSION_JP
                    plw.pw->GetCondition()->sleep = 600;
                    SetConditionNum(plw.pw, 5);
#elif defined(VERSION_US)
                    plw.pw->GetCondition()->sleep = 450;
                    SetConditionNum(plw.pw, 5);
#else
                    plw.pw->GetCondition()->sleep = SLEEP_TIME;
                    plw.pw->conditionNum = 5;
#endif
                }
                else {
#ifdef VERSION_JP
                    ccEntryFlyFont(2, "MISS", pos, 1.4f, 1.5f, -20);
#else
                    ccEntryFlyFontNewMiss(pos, plw.pw);
#endif
                }

                effSkillStartEffect(plw.pw, 0, 1);
            }
            break;
        case 13:
            if (!plw.pw->GetCondition()->dead) {
                if (rnd >= param->real.tolerance.spirit) {
#if defined(VERSION_KR) || defined(VERSION_PAL)
                    plw.pw->GetCondition()->curse = CURSE_TIME;
                    plw.pw->conditionNum = 6;
#else
                    plw.pw->GetCondition()->curse = 5400;
                    SetConditionNum(plw.pw, 6);
#endif
                }
                else {
#ifdef VERSION_JP
                    ccEntryFlyFont(2, "MISS", pos, 1.4f, 1.5f, -20);
#else
                    ccEntryFlyFontNewMiss(pos, plw.pw);
#endif
                }

                effSkillStartEffect(plw.pw, 0, 1);
            }
            break;
        case 14:
            for (int i = 0; i < 3; i++) {
                c = ccPartyManager.GetMemberChar(i);
                if (c && c->condition.dead == 0) {
#if defined(VERSION_KR) || defined(VERSION_PAL)
                    if (rnd >= ((ccSpcParam*)c->personality)->real.tolerance.body) {
                        c->condition.poison = POISON_TIME;
                        c->conditionNum = 0;
                    }
#else
                    param = (ccSpcParam*)c->personality;
                    if (rnd >= param->real.tolerance.body) {
                        c->condition.poison = 5400;
                        c->conditionNum = 0;
                    }
#endif
                    else {
                        sceVu0CopyVector(pos, c->pos);
#ifdef VERSION_JP
                        ccEntryFlyFont(2, "MISS", pos, 1.4f, 1.5f, -20);
#else
                        ccEntryFlyFontNewMiss(pos, c);
#endif
                    }

                    effSkillStartEffect(c, 0, 1);
                }
            }
            break;
        case 15:
            for (int i = 0; i < 3; ++i) {
                c = ccPartyManager.GetMemberChar(i);
                if (c && c->condition.dead == 0) {
#if defined(VERSION_KR) || defined(VERSION_PAL)
                    if (rnd >= ((ccSpcParam*)c->personality)->real.tolerance.body) {
                        c->condition.paralysis = PARALYSIS_TIME;
                        c->conditionNum = 1;
                    }
#else
                    param = (ccSpcParam*)c->personality;
                    if (rnd >= param->real.tolerance.body) {
#ifdef VERSION_JP
                        c->condition.paralysis = 600;
#else
                        c->condition.paralysis = 450;
#endif
                        c->conditionNum = 1;
                    }
#endif
                    else {
                        sceVu0CopyVector(pos, c->pos);
#ifdef VERSION_JP
                        ccEntryFlyFont(2, "MISS", pos, 1.4f, 1.5f, -20);
#else
                        ccEntryFlyFontNewMiss(pos, c);
#endif
                    }

                    effSkillStartEffect(c, 0, 1);
                }
            }
            break;
        case 16:
            for (int i = 0; i < 3; i++) {
                c = ccPartyManager.GetMemberChar(i);
                if (c && c->condition.dead == 0) {
#if defined(VERSION_KR) || defined(VERSION_PAL)
                    if (rnd >= ((ccSpcParam*)c->personality)->real.tolerance.body) {
                        c->condition.speed = SPEED_DOWN_TIME;
#ifdef VERSION_KR
                        c->condition.speedValue = 0.5f;
#else
                        c->condition.speedValue = 0.6f;
#endif
                        c->conditionNum = 2;
                    }
#else
                    param = (ccSpcParam*)c->personality;
                    if (rnd >= param->real.tolerance.body) {
#ifdef VERSION_JP
                        c->condition.speed = 1800;
#else
                        c->condition.speed = 900;
#endif
                        c->condition.speedValue = 0.5f;
                        c->conditionNum = 2;
                    }
#endif
                    else {
                        sceVu0CopyVector(pos, c->pos);
#ifdef VERSION_JP
                        ccEntryFlyFont(2, "MISS", pos, 1.4f, 1.5f, -20);
#else
                        ccEntryFlyFontNewMiss(pos, c);
#endif
                    }

                    effSkillStartEffect(c, 0, 1);
                }
            }
            break;
        case 17:
            for (int i = 0; i < 3; i++) {
                c = ccPartyManager.GetMemberChar(i);
                if (c && c->condition.dead == 0) {
#if defined(VERSION_KR) || defined(VERSION_PAL)
                    if (rnd >= ((ccSpcParam*)c->personality)->real.tolerance.spirit) {
                        c->condition.charm = CHARM_TIME;
                        c->conditionNum = 3;
                    }
#else
                    param = (ccSpcParam*)c->personality;
                    if (rnd >= param->real.tolerance.spirit) {
                        c->condition.charm = 300;
                        c->conditionNum = 3;
                    }
#endif
                    else {
                        sceVu0CopyVector(pos, c->pos);
#ifdef VERSION_JP
                        ccEntryFlyFont(2, "MISS", pos, 1.4f, 1.5f, -20);
#else
                        ccEntryFlyFontNewMiss(pos, c);
#endif
                    }

                    effSkillStartEffect(c, 0, 1);
                }
            }
            break;
        case 18:
            for (int i = 0; i < 3; i++) {
                c = ccPartyManager.GetMemberChar(i);
                if (c && c->condition.dead == 0) {
#if defined(VERSION_KR) || defined(VERSION_PAL)
                    if (rnd >= ((ccSpcParam*)c->personality)->real.tolerance.spirit) {
                        c->condition.confusion = CONFUSION_TIME;
                        c->conditionNum = 4;
                    }
#else
                    param = (ccSpcParam*)c->personality;
                    if (rnd >= param->real.tolerance.spirit) {
                        c->condition.confusion = 300;
                        c->conditionNum = 4;
                    }
#endif
                    else {
                        sceVu0CopyVector(pos, c->pos);
#ifdef VERSION_JP
                        ccEntryFlyFont(2, "MISS", pos, 1.4f, 1.5f, -20);
#else
                        ccEntryFlyFontNewMiss(pos, c);
#endif
                    }

                    effSkillStartEffect(c, 0, 1);
                }
            }
            break;
        case 19:
            for (int i = 0; i < 3; i++) {
                c = ccPartyManager.GetMemberChar(i);
                if (c && c->condition.dead == 0) {
#if defined(VERSION_KR) || defined(VERSION_PAL)
                    if (rnd >= ((ccSpcParam*)c->personality)->real.tolerance.spirit) {
                        c->condition.sleep = SLEEP_TIME;
                        c->conditionNum = 5;
                    }
#else
                    param = (ccSpcParam*)c->personality;
                    if (rnd >= param->real.tolerance.spirit) {
#ifdef VERSION_JP
                        c->condition.sleep = 600;
#else
                        c->condition.sleep = 450;
#endif
                        c->conditionNum = 5;
                    }
#endif
                    else {
                        sceVu0CopyVector(pos, c->pos);
#ifdef VERSION_JP
                        ccEntryFlyFont(2, "MISS", pos, 1.4f, 1.5f, -20);
#else
                        ccEntryFlyFontNewMiss(pos, c);
#endif
                    }

                    effSkillStartEffect(c, 0, 1);
                }
            }
            break;
        case 20:
            for (int i = 0; i < 3; i++) {
                c = ccPartyManager.GetMemberChar(i);
                if (c && !c->condition.dead) {
#if defined(VERSION_KR) || defined(VERSION_PAL)
                    if (rnd >= ((ccSpcParam*)c->personality)->real.tolerance.spirit) {
                        c->condition.curse = CURSE_TIME;
                        c->conditionNum = 6;
                    }
#else
                    param = (ccSpcParam*)c->personality;
                    if (rnd >= param->real.tolerance.spirit) {
                        c->condition.curse = 5400;
                        c->conditionNum = 6;
                    }
#endif
                    else {
                        sceVu0CopyVector(pos, c->pos);
#ifdef VERSION_JP
                        ccEntryFlyFont(2, "MISS", pos, 1.4f, 1.5f, -20);
#else
                        ccEntryFlyFontNewMiss(pos, c);
#endif
                    }

                    effSkillStartEffect(c, 0, 1);
                }
            }
            break;
        case 21:
            for (int i = 0; i < 3; i++) {
                c = ccPartyManager.GetMemberChar(i);
                if (c != 0 && c->condition.dead == 0) {
#if defined(VERSION_KR) || defined(VERSION_PAL)
                    c->HP = (c->HP + 1) / 2;
#else
                    c->HP = HalfUp(c->HP);
#endif
                    effSkillStartEffect(c, 0, 1);
                }
            }
            break;
        case 22:
            for (int i = 0; i < 3; i++) {
                c = ccPartyManager.GetMemberChar(i);
                if (c && c->condition.dead == 0) {
#if defined(VERSION_KR) || defined(VERSION_PAL)
                    c->SP = (c->SP + 1) / 2;
#else
                    c->SP = HalfUp(c->SP);
#endif
                    effSkillStartEffect(c, 0, 1);
                }
            }
            break;
        case 23:
            exp = plw.pw->base->exp;
            exp -= 200;
            if (exp < 0) {
#ifdef VERSION_JP
                exp += 1000;
                ml->page = 1;
#else
                if (plw.pw->base->level > 1) {
                    exp += 1000;
                    ml->page = 1;
                }
                else {
                    exp = 0;
                }
#endif
            }

            plw.pw->base->exp = exp;
#ifdef VERSION_JP
            ccEntryFlyFontNum(23, -200, pos, 1.2f, 1.4f, -30);
            ccEntryFlyFont(23, "EXP", pos, 1.2f, 1.4f, 30);
#else
            ccEntryFlyFontNewExp(23, -200, pos, plw.pw);
#endif
            effAfterDrain(plw.pw, 0);
            break;
        case 24:
            exp = plw.pw->base->exp;
            exp -= 400;
            if (exp < 0) {
#ifdef VERSION_JP
                exp += 1000;
                ml->page = 1;
#else
                if (plw.pw->base->level > 1) {
                    exp += 1000;
                    ml->page = 1;
                }
                else {
                    exp = 0;
                }
#endif
            }

            plw.pw->base->exp = exp;
#ifdef VERSION_JP
            ccEntryFlyFontNum(23, -400, pos, 1.2f, 1.4f, -30);
            ccEntryFlyFont(23, "EXP", pos, 1.2f, 1.4f, 30);
#else
            ccEntryFlyFontNewExp(23, -400, pos, plw.pw);
#endif
            effAfterDrain(plw.pw, 0);
            break;
        case 25:
            exp = plw.pw->base->exp;
            exp -= 600;
            if (exp < 0) {
#ifdef VERSION_JP
                exp += 1000;
                ml->page = 1;
#else
                if (plw.pw->base->level > 1) {
                    exp += 1000;
                    ml->page = 1;
                }
                else {
                    exp = 0;
                }
#endif
            }

            plw.pw->base->exp = exp;
#ifdef VERSION_JP
            ccEntryFlyFontNum(23, -600, pos, 1.2f, 1.4f, -30);
            ccEntryFlyFont(23, "EXP", pos, 1.2f, 1.4f, 30);
#else
            ccEntryFlyFontNewExp(23, -600, pos, plw.pw);
#endif
            effAfterDrain(plw.pw, 0);
            break;
        case 26:
            exp = plw.pw->base->exp;
            exp -= 800;
            if (exp < 0) {
#ifdef VERSION_JP
                exp += 1000;
                ml->page = 1;
#else
                if (plw.pw->base->level > 1) {
                    exp += 1000;
                    ml->page = 1;
                }
                else {
                    exp = 0;
                }
#endif
            }

            plw.pw->base->exp = exp;
#ifdef VERSION_JP
            ccEntryFlyFontNum(23, -800, pos, 1.2f, 1.4f, -30);
            ccEntryFlyFont(23, "EXP", pos, 1.2f, 1.4f, 30);
#else
            ccEntryFlyFontNewExp(23, -800, pos, plw.pw);
#endif
            effAfterDrain(plw.pw, 0);
            break;
        case 27:
#ifdef VERSION_JP
            ml->page = 1;
            ccEntryFlyFontNum(23, -1000, pos, 1.2f, 1.4f, -30);
            ccEntryFlyFont(23, "EXP", pos, 1.2f, 1.4f, 30);
#else
            exp = plw.pw->base->exp;
            exp -= 1000;
            if (exp < 0) {
                if (plw.pw->base->level > 1) {
                    exp += 1000;
                    ml->page = 1;
                }
                else {
                    exp = 0;
                }
            }

            plw.pw->base->exp = exp;
            ccEntryFlyFontNewExp(23, -1000, pos, plw.pw);
#endif
            effAfterDrain(plw.pw, 0);
            break;
        case 28:
            for (int i = 0; i < 3; i++) {
                c = ccPartyManager.GetMemberChar(i);
                if (c && !c->condition.dead) {
                    c->HP = 1;
                    c->SP = 1;
                    effSkillStartEffect(c, 0, 1);
                }
            }
            break;
        case 29: {
            ccItemList* il;

            il = saveData->GetItemList(0);
            trapNum = -1;
            for (int i = rand() % 20; i < 40; i++) {
                if (il[i].category >= 0 && il[i].id >= 0) {
                    if (il[i].category != 15) {
                        trapNum = (il[i].category << 16) | (il[i].id & 0xFFFF);
                        il[i].id = -1;
                        il[i].category = -1;
                        il[i].num = 0;
                    }
                    break;
                }
            }

            if (trapNum == -1) {
                for (int i = 0; i < 40; i++) {
                    if (il[i].category >= 0 && il[i].id >= 0) {
                        if (il[i].category != 15) {
                            trapNum = (il[i].category << 16) | (il[i].id & 0xFFFF);
                            il[i].id = -1;
                            il[i].category = -1;
                            il[i].num = 0;
                            break;
                        }
                    }
                }
            }
            break;
        }
        case 30:
            break;
        }
    }

        menuNoiz->SetNoiz(8, 8, 8);
        proccess++;
        break;
    case 11:
        if (waitCount++ > 60) {
            char str[145];

            menuNoiz->SetNoiz(0, 0, 0);
            Disp();
            ccBreathThread(1);
            Disp();
            ccBreathThread(1);
            if (ml->index != 29) {
                OpenInfo2(ccKanjiStrSeparate(dataDrainWarn, 1), ccKanjiStrSeparate(dataDrainWarn, ml->index + 2));
            }
            else if (trapNum >= 0) {
                strcpy(str, ccGetItemName(trapNum >> 16, trapNum & 0xFFFF));
                strcat(str, ccKanjiStrSeparate(dataDrainWarn, ml->index + 2));
                ccMsg->OpenInfo(ccKanjiStrSeparate(dataDrainWarn, 1), str, 0, 0, -1, -1);
#ifdef VERSION_JP
                ccSeOn(78);
                menuFade->EntryFlash(6, 0x8000FFFF);
#elif defined(VERSION_US)
                ccSeOn(79);
                menuFade->EntryFlash(6, 0x8000FFFF);
#else
                ccSeOn(79);
                menuFade->EntryFlash(6, 0x8000FFFF, 0.0f, 0.0f, LAYER_W, 448.0f);
#endif
            }
            else {
                OpenInfo2(ccKanjiStrSeparate(dataDrainWarn, 1), ccKanjiStrSeparate(dataDrainWarn, 33));
            }

            bgStatus = 1;
            ccSleepAllThread();
            StillOn();
            proccess++;
            break;
        }
        if (waitCount == 30) {
            menuNoiz->SetNoiz(3, 3, 3);
            if (ml->page) {
                sceVu0FVECTOR pos;

                plw.pw->LevelDown();
                sceVu0CopyVector(pos, plw.pw->pos);
#ifdef VERSION_JP
                ccEntryFlyFont(23, "LEVEL DOWN", pos, 1.2f, 1.4f, -40);
#else
                ccEntryFlyFontNewLevelDown(23, pos, plw.pw);
#endif
            }
        }
        else if (waitCount == 10 || waitCount == 18 || waitCount == 45) {
            int r;

            r = rand() % 5 + 5;
            menuNoiz->SetNoiz(r, r, r);
        }
        break;
    case 12:
        if (ccMsg->Check(0)) {
            ccMsg->Close();
            if (ml->index == 30) {
                compulsionGameOver = 1;
            }

            proccess = 20;
        }
        break;
    case 20: {
        int dc;
        int de;
        int dn;
        char* str;

#if defined(VERSION_KR) || defined(VERSION_PAL)
        plw.pw->pauseSW = 0;
        plw.pw->noDeathFlag = 0;
        game->pauseFlag = 0;
#endif

        AddDrainCount(saveData);
        dc = saveData->GetDrainCount();
        de = saveData->GetDrainEvolution();
        dn = 0;
        if (dc >= 10 && de == 0) {
            if (!saveData->parodyFlag) {
                saveData->AddItem(0, 15, 273, 1);
                saveData->drainEvolution++;
                dn = 1;
            }
        }
        else if (dc >= 20 && de == 1) {
            if (!saveData->parodyFlag) {
                saveData->AddItem(0, 15, 274, 1);
                saveData->drainEvolution++;
                dn = 2;
            }
        }
        else if (dc >= 30 && de == 2) {
            if (!saveData->parodyFlag) {
                saveData->AddItem(0, 15, 275, 1);
                saveData->drainEvolution++;
                dn = 3;
            }
        }
        else if (dc >= 40 && de == 3) {
            if (!saveData->parodyFlag) {
                saveData->AddItem(0, 15, 276, 1);
                saveData->drainEvolution++;
                dn = 4;
            }
        }
        else if (dc >= 50 && de == 4) {
            if (!saveData->parodyFlag) {
                saveData->AddItem(0, 15, 277, 1);
                saveData->drainEvolution++;
                dn = 5;
            }
        }
        else if (dc >= 60 && de == 5) {
            if (!saveData->parodyFlag) {
                saveData->AddItem(0, 15, 278, 1);
                saveData->drainEvolution++;
                dn = 6;
            }
        }
        else if (dc >= 70 && de == 6) {
            if (!saveData->parodyFlag) {
                saveData->AddItem(0, 15, 279, 1);
                saveData->drainEvolution++;
                dn = 7;
            }
        }
        else if (dc >= 80 && de == 7) {
            if (!saveData->parodyFlag) {
                saveData->AddItem(0, 15, 280, 1);
                saveData->drainEvolution++;
                dn = 8;
            }
        }
        else if (dc >= 80 && de == 8 && volumeNum >= 2) {
            saveData->drainEvolution++;
            dn = 9;
        }
        else if (dc >= 160 && de == 9 && volumeNum >= 3) {
            saveData->drainEvolution++;
            dn = 10;
        }
        else if (dc >= 240 && de == 10 && volumeNum >= 4) {
            saveData->drainEvolution++;
            dn = 11;
        }

        if (dn) {
            str = dataDrainEvolutionStr[dn - 1][0];
#ifdef VERSION_JP
            ChangeInfo2(ccKanjiStrSeparate(str, 0), ccKanjiStrSeparate(str, 1));
            ccSeOn(73);
#elif defined(VERSION_PAL)
            ccOpenInfoStr(str);
            ccSeOn(74);
#else
            ChangeInfo2(ccKanjiStrSeparate(str, 0), ccKanjiStrSeparate(str, 1));
            ccSeOn(74);
#endif
            for (int i = 1; i < 5; i++) {
                do {
                    Disp();
                    ccBreathThread(1);
                } while (!ccMsg->Check(0));
#ifndef __MWERKS__
                // The fifth page comes from the next row. The last row reaches the following table.
                if (i < 4) {
                    str = dataDrainEvolutionStr[dn - 1][i];
                }
                else if (dn < 11) {
                    str = dataDrainEvolutionStr[dn][0];
                }
                else {
                    str = statusBeffStr[0];
                }
#else
                str = dataDrainEvolutionStr[dn - 1][i];
#endif
#ifdef VERSION_PAL
                ccOpenInfoStr(str);
#else
                ChangeInfo2(ccKanjiStrSeparate(str, 0), ccKanjiStrSeparate(str, 1));
#endif
            }

            ccMsg->Close();
        }
    }

        cmndTargetFix = 0;
#ifdef VERSION_JP
        ChangeMenu(65);
#else
        ChangeMenu(67);
#endif
        break;
    }
}

void ccMenuCtrl::DataDrainSubMenu()
{
    if (drainItemCnt) {
        drainItemCnt--;
        itemNum = drainItem[drainItemCnt];
#ifdef VERSION_JP
        ChangeMenu(27);
#else
        ChangeMenu(29);
#endif
    }
    else {
        CloseMenu();
    }
}

#ifdef VERSION_US
#pragma stale_hascall(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1)
#endif
// streamFlag bits 0..2 add the party actors
void ccMenuCtrl::StreamMenu()
{
    int fn;
#ifndef VERSION_JP
    int sfcol;
    int sfcnt;
#endif
    int bgcol;
    ccTscb* tsmStrm;
    ccStream* ccs;
    ccTscb* tsmTarget;
#if defined(VERSION_KR) || defined(VERSION_PAL)
    ccEvMsgData* sm;
    int sfn;
#endif
    fn = -1;
    if (!(streamFlag & 0x100)) {
#ifdef VERSION_JP
        fn = menuFade->EntryFade(12, 0, 0x80000000, 0.0f, 0.0f, 512.0f);
#else
        sfcol = 0x80000000;
        sfcnt = 12;
        if (streamFlag & 0x200) {
            sfcol = 0x80FFFFFF;
            sfcnt = 1;
        }

        fn = menuFade->EntryFade(sfcnt, 0, sfcol, 0.0f, 0.0f, LAYER_W);
#endif
        do {
            Disp();
            ccBreathThread(1);
        } while (menuFade->CheckFade(fn));
    }

    if (still == 1) {
        StillOff();
    }
    bgcol = ccSys->bgColor;
    ccSys->SetClearColor(0);

#ifdef VERSION_JP
    ccBreathThread(2);
    if (fn >= 0) {
        menuFade->DeleteFade(fn);
    }
#elif defined(VERSION_US)
    ccBreathThread(2);
#else
    // 0x200 keeps the menu layer drawn while the stream starts
    if (streamFlag & 0x200) {
        Disp();
        ccBreathThread(1);
        Disp();
        ccBreathThread(1);
    }
    else {
        ccBreathThread(2);
    }
#endif

    tsmStrm = ccStartThread(ccThExecuteStream, 0x41, 0x800);
    tsmStrm->param[0] = streamNum;

#if defined(VERSION_KR) || defined(VERSION_PAL)
    if (streamFlag & 0x200) {
        Disp();
        ccBreathThread(1);
        Disp();
        ccBreathThread(1);
    }
    else {
        ccBreathThread(2);
    }
#else
    ccBreathThread(2);
#endif

    while ((ccs = ccGetStreamAdrs()) == 0) {
#if defined(VERSION_KR) || defined(VERSION_PAL)
        if (streamFlag & 0x200) {
            Disp();
        }
#endif
        ccBreathThread(1);
    }

    while (!(ccs->state & 8)) {
#if defined(VERSION_KR) || defined(VERSION_PAL)
        if (streamFlag & 0x200) {
            Disp();
        }
#endif
        ccBreathThread(1);
    }

#ifdef VERSION_JP
    ccBreathThread(2);
#elif defined(VERSION_US)
    if (fn >= 0) {
        menuFade->DeleteFade(fn);
    }

    ccBreathThread(2);
#else
    Disp();
    ccBreathThread(1);
    Disp();
    ccBreathThread(1);
    if (fn >= 0) {
        menuFade->DeleteFade(fn);
    }
#endif

    tsmTarget = 0;
    if (streamFlag & 7) {
        tsmTarget = ccStartThread(ccThStrParty, 0x41, 0x800);
        tsmTarget->param[0] = 1;
        tsmTarget->param[1] = streamFlag;
        tsmTarget->param[2] = (spointer)ccs;
#if defined(VERSION_KR) || defined(VERSION_PAL)
        tsmTarget->param[3] = streamNum;
#endif
    }

#ifdef VERSION_KR
    // Subtitles from the stream's demo message track
    if (saveData->parodyFlag) {
        sm = evStrMsgTblp[streamNum];
    }
    else {
        sm = evStrMsgTbl[streamNum];
    }
#elif defined(VERSION_PAL)
    // Subtitles from the stream's demo message track
    sm = evStrMsgTbl[streamNum];
#endif

    for (;;) {
        if (tsmStrm->param[0] == -1) {
#if defined(VERSION_KR) || defined(VERSION_PAL)
            if (sm) {
                ccMsg->Close();
            }
#endif
            break;
        }

#if defined(VERSION_KR) || defined(VERSION_PAL)
        sfn = ccGetStreamFrame();
        if (streamNum == 0x47 && sfn == GAME_FRAMES(450) && tsmTarget) {
            tsmTarget->param[0] = 0;
        }
        if (streamNum == 0x6A && sfn == GAME_FRAMES(390)) {
            scFadeDef->EntryFlash3(1, 4, 1, 0x80FFFFFF, 0.0f, 0.0f, LAYER_W, LAYER_H);
        }
        if (streamNum == 0x67 && sfn == GAME_FRAMES(500)) {
            ccLayer::active = menuLayer;
            ccMsg->Disp();
            menuWin->Trans();
            ccBreathThread(1);
            ccLayer::active = menuLayer;
            ccMsg->Disp();
            menuWin->Trans();
            ccBreathThread(1);
            if (tsmTarget) {
                tsmTarget->param[0] = 0;
            }
        }
        if (sm) {
            int msg;
            ccEvMsgData* smn;
            ccMsgData m;

            msg = ccGetStreamDemoMsg();
            if (msg == -1) {
                ccMsg->Close();
            }
            else if (msg != -2) {
                smn = &sm[msg];
                if (saveData->strWinMode || (smn->emode & 0x800)) {
                    m.emode = 0x200;
                    m.str[0] = 0;
                    m.str[1] = ccKanjiStrSeparate(smn->str, 0);
                    m.str[2] = ccKanjiStrSeparate(smn->str, 1);
                    m.str[3] = ccKanjiStrSeparate(smn->str, 2);
                    ChangeTalk(&m, smn->name);
                }
            }
            ccLayer::active = menuLayer;
            ccMsg->Disp();
            menuWin->Trans();
        }
#endif
        ccBreathThread(1);
    }

    if (tsmTarget) {
        ccDeleteThread(tsmTarget);
    }

    ccDeleteThread(tsmStrm);

    ccSys->SetClearColor(bgcol & 0xFFFFFF);

    ccWakeAllThread();
    menu = menuNext = -1;
#ifdef VERSION_JP
    menuStatus = 0;
    bgStatus = 0;
#else
    menuStatus = 3;
    bgStatus = 3;
#endif
    panelStatus = 1;
    panelAlpha = -24;
    cmndTargetFix = 0;
    firstTime = 0;
}

// L1/R1 switch the member
void ccMenuCtrl::StatusMenu()
{
    ccMenuList* ml;
    int cf;
#if defined(VERSION_JP) || defined(VERSION_KR)
    int pn;
#endif
    ccChar* cmnd;
    int y;
    int i;
#if defined(VERSION_US) || defined(VERSION_PAL)
    int pn;
#endif

    ml = &menuList[menu];
    cf = 0;
    cmnd = 0;
    y = 0;
    for (i = 0; i < 3; i++) {
        cmnd = ccPartyManager.GetMemberChar(i);
        if (cmnd) {
            if (y == ml->page) {
                break;
            }

            y++;
        }
    }

    if (!cmnd || y != ml->page) {
        ml->page = 0;
        cmnd = plw.pw;
    }

    switch (proccess) {
    case 0:
        exceptionDisp = 1;
        cf = 1;
        proccess++;
    case 1:
#if defined(VERSION_JP) || defined(VERSION_KR)
        pn = ccPartyManager.num;
        if (pn > 1) {
#else
        if (ccPartyManager.num > 1) {
            pn = ccPartyManager.num;
#endif
            int i;

            if (ccSys->pad[0].repeat & 4) {
                ml->page--;
                cf++;
                ccSeOn(17);
            }
            else if (ccSys->pad[0].repeat & 8) {
                ml->page++;
                cf++;
                ccSeOn(17);
            }

            if (ml->page < 0) {
                ml->page = pn - 1;
            }
            else if (ml->page >= pn) {
                ml->page = 0;
            }

            y = 0;
            for (i = 0; i < 3; i++) {
                cmnd = ccPartyManager.GetMemberChar(i);
                if (cmnd) {
                    if (y == ml->page) {
                        break;
                    }

                    y++;
                }
            }
        }

        if (ml->sx == 0 && ml->sy < 5) {
            if (ccSys->pad[0].repeat & 0x2000) {
                ccSeOn(17);
                ml->sx++;
                if (ml->sy < 3) {
                    ml->sy = 8;
                }
                else {
                    ml->sy += 6;
                }

                cf++;
            }
            else if (ccSys->pad[0].repeat & 0x1000) {
                ml->sy--;
                if (ml->sy < 0) {
                    ml->sy = 0;
                }
                else {
                    ccSeOn(17);
                    cf++;
                }
            }
            else if (ccSys->pad[0].repeat & 0x4000) {
                ccSeOn(17);
                ml->sy++;
                if (ml->sy > 4) {
                    ml->sy = 11;
                }

                cf++;
            }
        }
        else if (ml->sx > 0 && ml->sy < 8) {
            if (ccSys->pad[0].repeat & 0x2000) {
                ml->sx++;
                if (ml->sx > 2) {
                    ml->sx = 2;
                }
                else {
                    ccSeOn(17);
                    cf++;
                }
            }
            else if (ccSys->pad[0].repeat & 0x8000) {
                ml->sx--;
                ccSeOn(17);
                if (ml->sx <= 0) {
                    ml->sx = 0;
                    ml->sy = 0;
                }

                cf++;
            }
            else if (ccSys->pad[0].repeat & 0x1000) {
                ml->sy--;
                if (ml->sy < 0) {
                    ml->sy = 0;
                }
                else {
                    ccSeOn(17);
                    cf++;
                }
            }
            else if (ccSys->pad[0].repeat & 0x4000) {
                ccSeOn(17);
                ml->sy++;
                cf++;
            }
        }
        else if (ml->sx > 0 && ml->sy < 11) {
            if (ccSys->pad[0].repeat & 0x2000) {
                ml->sx++;
                if (ml->sx > 2) {
                    ml->sx = 2;
                }
                else {
                    ccSeOn(17);
                    cf++;
                }
            }
            else if (ccSys->pad[0].repeat & 0x8000) {
                ccSeOn(17);
                ml->sx--;
                if (ml->sx <= 0) {
                    ml->sx = 0;
                    ml->sy -= 6;
                }

                cf++;
            }
            else if (ccSys->pad[0].repeat & 0x1000) {
                ccSeOn(17);
                ml->sy--;
                cf++;
            }
            else if (ccSys->pad[0].repeat & 0x4000) {
                ccSeOn(17);
                ml->sy++;
                if (ml->sy > 10) {
                    ml->sx++;
                    ml->sy = 11;
                }

                cf++;
            }
        }
        else if (ml->sy >= 11) {
            if (ccSys->pad[0].repeat & 0x2000) {
                ml->sx++;
                if (ml->sx > 3) {
                    ml->sx = 3;
                }
                else {
                    ccSeOn(17);
                    cf++;
                }
            }
            else if (ccSys->pad[0].repeat & 0x8000) {
                ml->sx--;
                if (ml->sx < 0) {
                    ml->sx = 0;
                }
                else {
                    ccSeOn(17);
                    cf++;
                }
            }
            else if (ccSys->pad[0].repeat & 0x1000) {
                ccSeOn(17);
                ml->sy--;
                if (ml->sy < 11) {
                    if (ml->sx < 2) {
                        ml->sx = 0;
                        ml->sy = 4;
                    }
                    else {
                        ml->sx--;
                        ml->sy = 10;
                    }
                }

                cf++;
            }
            else if (ccSys->pad[0].repeat & 0x4000) {
                ml->sy++;
                if (ml->sy > 14) {
                    ml->sy = 14;
                }
                else {
                    ccSeOn(17);
                    cf++;
                }
            }
        }

        if (CancelPush()) {
            ccMsg->Close();
            BackMenu();
        }

        if (ccSys->pad[0].push & 0x10) {
            if (ml->sx == 0 && ml->sy < 5) {
                ccSeOn(18);
                switch (ml->sy) {
                case 0:
                    switch (((ccSpcParam*)cmnd->personality)->job) {
                    case 0:
                        itemNum = 0;
                        break;
                    case 1:
                        itemNum = 0x10000;
                        break;
                    case 2:
                        itemNum = 0x20000;
                        break;
                    case 3:
                        itemNum = 0x30000;
                        break;
                    case 4:
                        itemNum = 0x40000;
                        break;
                    case 5:
                        itemNum = 0x50000;
                        break;
                    }

                    itemNum |= ((ccSpcParam*)cmnd->personality)->equipment.weapon;
                    break;
                case 1:
                    itemNum = ((ccSpcParam*)cmnd->personality)->equipment.head | 0x60000;
                    break;
                case 2:
                    itemNum = ((ccSpcParam*)cmnd->personality)->equipment.body | 0x70000;
                    break;
                case 3:
                    itemNum = ((ccSpcParam*)cmnd->personality)->equipment.arm | 0x80000;
                    break;
                case 4:
                    itemNum = ((ccSpcParam*)cmnd->personality)->equipment.leg | 0x90000;
                    break;
                }

                ccMsg->Close();
#ifdef VERSION_JP
                ChangeMenu(62);
#else
                ChangeMenu(64);
#endif
                break;
            }
        }
        else if (ccSys->pad[0].push & 0x80) {
            ccSeOn(18);
            temp[0] = ml->page;
#ifdef VERSION_JP
            ChangeMenu(29);
#else
            ccMsg->Close();
            ChangeMenu(31);
#endif
            break;
        }

        if (cf) {
            char* str;

            str = statusMenuHelp[ml->sx][ml->sy];
            if (ml->sx > 0 && ml->sy < 11) {
                if (ml->sy < 8) {
                    // Skill slot: show the skill's help
                    short* sl;
                    int cfn;
                    int i;

#ifdef VERSION_US
                    sl = SkillListOf(saveData, cmnd->base->id);
#else
                    sl = saveData->GetSkillList(cmnd->base->id);
#endif
                    cf = -1;
                    cfn = 0;
                    for (i = 0; i < 20; i++) {
                        if (sl[i] >= 0) {
                            if (cfn == ml->sy + (ml->sx - 1) * 8) {
                                cf = sl[i];
                                break;
                            }

                            cfn++;
                        }
                    }

                    if (cf >= 0) {
                        ccSkillParam* spm;

                        spm = ccGetSkillParam(cf);
                        str = spm->str;
                    }
                }
                else if (ml->sy < 11) {
                    // Effects are packed: count active ones up to the cursor
                    int i;
                    ccCondition* con;

                    y = ml->sy - 8 + (ml->sx - 1) * 3;
                    i = 0;
                    con = cmnd->GetCondition();
                    if (con->drainHP) {
                        if (y == 0) {
                            str = statusBeffStr[0];
                        }

                        i++;
                    }

                    if (con->drainSP) {
                        if (y == i) {
                            str = statusBeffStr[1];
                        }

                        i++;
                    }

                    if (con->critical) {
                        if (y == i) {
                            str = statusBeffStr[2];
                        }

                        i++;
                    }

                    if (con->dying) {
                        if (y == i) {
                            str = statusBeffStr[3];
                        }

                        i++;
                    }

#ifdef VERSION_US
                    if (con->invincible) {
                        if (y == i) {
                            str = statusBeffStr[4];
                        }
                    }
#else
                    if (con->invincible && y == i) {
                        str = statusBeffStr[4];
                    }
#endif
                }
            }

#if defined(VERSION_JP) || defined(VERSION_KR)
            char* str0;

            str0 = ccKanjiStrSeparate(str, 0);
            ccMsg->ChangeInfo(str0, ccKanjiStrSeparate(str, 1), 0, 0, -1, -1);
            ccMsg->SetDispPos(39.0f, 444.0f);
#else
            ccMsgData m;

            m.emode = 0x100;
            m.str[0] = 0;
            if (ml->sx > 0 && ml->sy < 11) {
                m.str[1] = ccKanjiStrSeparate(str, 0);
                m.str[2] = ccKanjiStrSeparate(str, 1);
                m.str[3] = ccKanjiStrSeparate(str, 2);
            }
            else {
                m.str[1] = ccKanjiStrSeparate(str, 0);
                m.str[2] = ccKanjiStrSeparate(str, 1);
                m.str[3] = 0;
            }

            ccMsg->Change(&m, 0, -1, -1);
            ccMsg->SetDispPos(39.0f, 334.0f);
#endif
        }
        break;
    }
}

// ml->page is the party member
void ccMenuCtrl::StatusMenuDisp()
{
    ccMenuList* ml;
    char str[177];
    int i;
    int cnum;
    int x;
    int y;
    int n0;
    int n1;
    ccChar* cmnd;
    ccSpcParam* b;
    ccEquipment* equip;
    ccEquipmentParam* eqp;
    int w;
    short sklist[40];
    short* sl;
    ml = &menuList[menu];

#if defined(VERSION_US) || defined(VERSION_JP)
    i = 0;
#endif

    y = 0;
#if defined(VERSION_KR) || defined(VERSION_PAL)
    for (i = 0; i < 3; i++) {
#else
    for (; i < 3; i++) {
#endif
        if ((cmnd = ccPartyManager.GetMemberChar(i))) {
            if (y == ml->page) {
                cnum = i;
                break;
            }
            ++y;
        }
    }
    if (!cmnd || y != ml->page) {
        ml->page = 0;
        cmnd = plw.pw;
        cnum = 0;
    }

    b = SpcParamOf(static_cast<ccSpcChar*>(cmnd));

    menuWindow->SetColor(7);
    menuWindow->SetAlpha(alpha);

#if defined(VERSION_JP) || defined(VERSION_KR)
    menuWindow->SetPos(39.0f, 22.0f);
    menuWindow->DispSquare(29, 16, 0);
    menuWindow->SetPos(214.0f, 38.0f);
    menuWindow->DispLineV(10);
    menuWindow->SetPos(46.0f, 266.0f);
    menuWindow->DispLineH(28);
    menuWindow->SetPos(46.0f, 156.0f);
    menuWindow->DispLineH(10);
    menuWindow->SetPos(228.0f, 188.0f);
#else
    menuWindow->SetPos(39.0f, 16.0f);
    menuWindow->DispSquare(29, 16, 0);
    menuWindow->SetPos(214.0f, 32.0f);
    menuWindow->DispLineV(10);
    menuWindow->SetPos(46.0f, 260.0f);
    menuWindow->DispLineH(28);
    menuWindow->SetPos(46.0f, 150.0f);
    menuWindow->DispLineH(10);
    menuWindow->SetPos(228.0f, 182.0f);
#endif
    menuWindow->DispLineH(15);

    itemIcon->SetColor(7);
    itemIcon->SetAlpha(alpha);
    x = 39;
#ifdef VERSION_JP
    y = 6;
    FacePanelDisp(x, y, alpha, cnum, CharacterIDOf(cmnd), cmnd->GetHP(), MaxHPOf(cmnd), cmnd->GetSP(), cmnd->GetMaxSP(), 0x80808080);
#else
#ifdef VERSION_KR
    y = 6;
#else
    y = 0;
#endif
    FacePanelDisp(x, y, alpha, cnum, CharacterIDOf(cmnd), cmnd->GetHP(), MaxHPOf(cmnd), cmnd->GetSP(), cmnd->GetMaxSP(), 0x80808080, 0);
#endif

    n0 = 40;
#if defined(VERSION_JP) || defined(VERSION_KR)
    n1 = 86;
#else
    n1 = 80;
#endif

    font->SetType(1);
    font->SetColor(7);
    font->SetAlpha(alpha);
    font->ctrl |= 0x10;
    menuWindow->SetType(1);
    menuWindow->SetColor(7);
    menuWindow->SetAlpha(alpha);

    LevelDisp(n0, n1, b->base.id, 0);

    equip = &b->equipment;

    str[0] = 0;
    ccKanjiStrcat(str, statusMenuStr[4], MENU_TEXT_COLUMNS);
    if (equip->weapon != -1) {
        switch (b->job) {
        case 0:
            eqp = ccGetEquipWeapon1Param(equip->weapon);
            break;
        case 1:
            eqp = ccGetEquipWeapon2Param(equip->weapon);
            break;
        case 2:
            eqp = ccGetEquipWeapon3Param(equip->weapon);
            break;
        case 3:
            eqp = ccGetEquipWeapon4Param(equip->weapon);
            break;
        case 4:
            eqp = ccGetEquipWeapon5Param(equip->weapon);
            break;
        case 5:
            eqp = ccGetEquipWeapon6Param(equip->weapon);
            break;
        }

        ccKanjiStrcat(str, eqp->name, MENU_TEXT_COLUMNS);
    }
    else {
        ccKanjiStrcat(str, 0, MENU_TEXT_COLUMNS);
    }
    if (equip->head != -1) {
        eqp = ccGetEquipHeadParam(equip->head);
        ccKanjiStrcat(str, eqp->name, MENU_TEXT_COLUMNS);
    }
    else {
        ccKanjiStrcat(str, 0, MENU_TEXT_COLUMNS);
    }
    if (equip->body != -1) {
        eqp = ccGetEquipBodyParam(equip->body);
        ccKanjiStrcat(str, eqp->name, MENU_TEXT_COLUMNS);
    }
    else {
        ccKanjiStrcat(str, 0, MENU_TEXT_COLUMNS);
    }
    if (equip->arm != -1) {
        eqp = ccGetEquipArmParam(equip->arm);
        ccKanjiStrcat(str, eqp->name, MENU_TEXT_COLUMNS);
    }
    else {
        ccKanjiStrcat(str, 0, MENU_TEXT_COLUMNS);
    }
    if (equip->leg != -1) {
        eqp = ccGetEquipLegParam(equip->leg);
        ccKanjiStrcat(str, eqp->name, MENU_TEXT_COLUMNS);
    }
    else {
        ccKanjiStrcat(str, 0, MENU_TEXT_COLUMNS);
    }
    settingKanji[6]->Extract(str);
    settingKanji[6]->SetClm(MENU_TEXT_COLUMNS, 0, 0, 1);

    settingKanji[6]->SetColor(17);
    settingKanji[6]->SetAlpha(alpha);
#if defined(VERSION_JP) || defined(VERSION_KR)
    settingKanji[6]->SetPos(50.0f, 168.0f);
#else
    settingKanji[6]->SetPos(50.0f, 162.0f);
#endif
    settingKanji[6]->MakePacket(0, 1);

    settingKanji[6]->SetColor(7);
    settingKanji[6]->SetAlpha(alpha);

    for (i = 0; i < 5; i++) {
#if defined(VERSION_JP) || defined(VERSION_KR)
        settingKanji[6]->SetPos(66.0f, i * 17 + 186);
#else
        settingKanji[6]->SetPos(66.0f, i * 17 + 180);
#endif
        settingKanji[6]->MakePacket(i + 1, 1);
    }

    itemIcon->SetTexPos(0, 288, 9);
    itemIcon->SetSize(14, 16);

    w = 0;
    switch (b->job) {
    case 0:
        w = 0;
        break;
    case 1:
        w = 3;
        break;
    case 2:
        w = 5;
        break;
    case 3:
        w = 6;
        break;
    case 4:
        w = 7;
        break;
    case 5:
        w = 1;
        break;
    }

#if defined(VERSION_JP) || defined(VERSION_KR)
    itemIcon->SetPos(50.0f, 186.0f);
    itemIcon->MakePacket(w, 1);
    itemIcon->SetPos(50.0f, 203.0f);
    itemIcon->MakePacket(9, 1);
    itemIcon->SetPos(50.0f, 220.0f);
    itemIcon->MakePacket(12, 1);
    itemIcon->SetPos(50.0f, 237.0f);
    itemIcon->MakePacket(11, 1);
    itemIcon->SetPos(50.0f, 254.0f);
#else
    itemIcon->SetPos(50.0f, 178.0f);
    itemIcon->MakePacket(w, 1);
    itemIcon->SetPos(50.0f, 195.0f);
    itemIcon->MakePacket(9, 1);
    itemIcon->SetPos(50.0f, 212.0f);
    itemIcon->MakePacket(12, 1);
    itemIcon->SetPos(50.0f, 229.0f);
    itemIcon->MakePacket(11, 1);
    itemIcon->SetPos(50.0f, 246.0f);
#endif
    itemIcon->MakePacket(13, 1);

#ifdef VERSION_US
    sl = SkillListOf(saveData, cmnd->base->id);
#else
    sl = saveData->GetSkillList(cmnd->base->id);
#endif
    for (i = 0; i < 20; i++) {
        sklist[i * 2] = sl[i];
        sklist[i * 2 + 1] = 7;
    }

#ifdef VERSION_PAL
    SkillDisp(220.0f, 30 + skillDispOfs, sklist);

    BeffDisp(220.0f, 196.0f, &cmnd->condition, 0);

    ParameterDisp(40.0f, 270.0f, &b->real.battleAbility, 0, &b->real.attribute, 0, &b->real.tolerance, 0);
#elif defined(VERSION_US)
    SkillDisp(220.0f, 30.0f, sklist);

    BeffDisp(220.0f, 196.0f, cmnd->GetCondition(), 0);

    ParameterDisp(40.0f, 270.0f, &b->real.battleAbility, 0, &b->real.attribute, 0, &b->real.tolerance, 0);
#else
    SkillDisp(220.0f, 36.0f, sklist);

#ifdef VERSION_JP
    BeffDisp(220.0f, 202.0f, cmnd->GetCondition(), 0);
#else
    BeffDisp(220.0f, 202.0f, &cmnd->condition, 0);
#endif

    ParameterDisp(40.0f, 276.0f, &b->real.battleAbility, 0, &b->real.attribute, 0, &b->real.tolerance, 0);
#endif

    x = 256;
#ifdef VERSION_PAL
    y = 6;
    menuWindow->SetPos(256.0f, 14.0f);
#else
    y = 8;
    menuWindow->SetPos(256.0f, 16.0f);
#endif
    menuWindow->DispButton(2);

    settingKanji[7]->Extract(statusMenuStr[5]);
    settingKanji[7]->SetColor(7);
    settingKanji[7]->SetAlpha(kanjiAlpha);
#ifdef VERSION_PAL
    settingKanji[7]->SetClm(MENU_TEXT_COLUMNS, 0, 0, 1);
    settingKanji[7]->SetPos(270.0f, 6.0f);
#else
    settingKanji[7]->SetClm(MENU_TEXT_COLUMNS, 0, 0, 1);
    settingKanji[7]->SetPos(270.0f, 8.0f);
#endif
    settingKanji[7]->MakePacket(0, 1);

    if (ccPartyManager.num > 1) {
        y = 200;
        menuWindow->SetPos(24.0f, 200.0f);
        menuWindow->DispButton(4);
        menuWindow->SetPos(24.0f, 224.0f);
        menuWindow->DispButton(13);

        x = 488;
        menuWindow->SetPos(488.0f, 200.0f);
        menuWindow->DispButton(6);
        menuWindow->SetPos(488.0f, 224.0f);
        menuWindow->DispButton(12);
    }

    if (ml->sx == 0 && ml->sy < 5) {
        x = 40;
#if defined(VERSION_JP) || defined(VERSION_KR)
        y = ml->sy * 17 + 185;
#else
        y = ml->sy * 17 + 179;
#endif
        n0 = 10;
    }
    else if (ml->sx > 0 && ml->sy < 8) {
        x = (ml->sx - 1) * 126 + 221;
#if defined(VERSION_JP) || defined(VERSION_KR)
        y = ml->sy * 17 + 53;
#else
        y = ml->sy * 17 + 47;
#endif
        n0 = 7;
    }
    else if (ml->sx > 0 && ml->sy < 11) {
        x = (ml->sx - 1) * 126 + 221;
#if defined(VERSION_JP) || defined(VERSION_KR)
        y = (ml->sy - 8) * 17 + 219;
#else
        y = (ml->sy - 8) * 17 + 213;
#endif
        n0 = 7;
    }
    else if (ml->sy >= 11) {
        if (ml->sx >= 2) {
            x = (ml->sx - 2) * 90 + 292;
#ifdef VERSION_PAL
            if (ml->sx == 2) {
                x += paramAtrCursolOfs;
            }
            else {
                x += paramTolCursolOfs;
            }
            y = (ml->sy - 11) * 17 + 287;
            n0 = 4 + paramAtrCursolLenOfs;
#elif defined(VERSION_US)
            y = (ml->sy - 11) * 17 + 287;
            n0 = 4;
#else
            y = (ml->sy - 11) * 17 + 293;
            n0 = 4;
#endif
        }
        else {
#ifdef VERSION_PAL
            x = ml->sx * (126 + paramClmOfs) + 40;
            y = (ml->sy - 11) * 17 + 287;
            n0 = 6 + paramCursolLenOfs;
#elif defined(VERSION_US)
            x = ml->sx * 126 + 40;
            y = (ml->sy - 11) * 17 + 287;
            n0 = 6;
#else
            x = ml->sx * 126 + 40;
            y = (ml->sy - 11) * 17 + 293;
            n0 = 6;
#endif
        }
    }
    menuWindow->DispSelectCursol(x, y, n0, ml->sy + ml->sx * 10, alpha, 3);
}

static inline void SetThreadParam(ccTscb* t, int n, int v)
{
    t->param[n] = v;
}

// Member equipSpcNum; slots are tabs; changes play through ccThEquipMenu
void ccMenuCtrl::EquipmentMenu()
{
    ccMenuList* ml;
    int eid[40];
    int i;
    ccItemList* il;
    int ca;
#ifndef VERSION_JP
    int caw;
    int elv;
    int ln;
    ccSpcChar* spc;
    ccSpcParam* b;
#endif
    int id;
    ccEquipmentParam* eqp;
    int cf;

    ml = &menuList[menu];
#ifdef VERSION_JP
    il = saveData->GetItemList(0);
#else
    il = saveData->GetItemList(equipSpcNum);
    elv = 0;
    ln = ccSpcManager.CheckSpc(equipSpcNum);
    spc = ccSpcManager.GetCharPtr(ln);
    b = saveData->GetSpcParam(equipSpcNum);
    switch (b->job) {
    case 0:
        caw = 0;
        elv = 2;
        break;
    case 1:
        caw = 1;
        elv = 3;
        break;
    case 2:
        caw = 2;
        elv = 3;
        break;
    case 3:
        caw = 3;
        elv = 3;
        break;
    case 4:
        caw = 4;
        elv = 2;
        break;
    case 5:
        caw = 5;
        elv = 1;
        break;
    }
#endif

    if (ml->page == 0) {
#ifdef VERSION_JP
        ca = 0;
#else
        ca = caw;
#endif
    }
    else {
        ca = ml->page + 5;
    }

#ifdef VERSION_JP
    id = saveData->GetEquipmentNum(0, ca);
#else
    id = saveData->GetEquipmentNum(equipSpcNum, ca);
#endif
    ml->my = 0;
    for (i = 0; i < 40; i++) {
        eid[i] = -1;
        if (il->category == ca && il->id != id) {
            eqp = ccGetEquipParam(ca, il->id);
#ifdef VERSION_JP
            if (eqp->level <= 2) {
                eid[ml->my] = il->id;
                ml->my++;
            }
#else
            if (eqp->level <= elv) {
                eid[ml->my] = il->id;
                ml->my++;
            }
#endif
        }

        il++;
    }

    cf = 0;
    switch (proccess) {
    case 0:
        exceptionDisp = 1;
        if (ml->my > 8) {
            ml->y = 8;
        }
        else {
            ml->y = ml->my;
        }

        if (firstTime) {
            ml->select = -1;
            ml->index = 0;
            ml->sx = 0;
            ml->sy = 0;
            ml->dy = 0;
            firstTime = 0;
        }

        proccess++;
        cf = 1;
    case 1:
        i = ml->page;
        if (ccSys->pad[0].push & 8) {
            ccSeOn(17);
            ml->page++;
            if (ml->page > 4) {
                ml->page = 0;
            }

            cf++;
        }
        else if (ccSys->pad[0].push & 4) {
            ccSeOn(17);
            ml->page--;
            if (ml->page < 0) {
                ml->page = 4;
            }

            cf++;
        }

        if (ml->page == 0) {
#ifdef VERSION_JP
            ca = 0;
#else
            ca = caw;
#endif
        }
        else {
            ca = ml->page + 5;
        }

        if (i != ml->page) {
            ccEquipmentParam* eqp;

            ml->select = -1;
            ml->index = 0;
            ml->sx = 0;
            ml->sy = 0;
#ifdef VERSION_JP
            id = saveData->GetEquipmentNum(0, ca);
            ml->my = 0;
            il = saveData->GetItemList(0);
#else
            ml->dy = 0;
            id = saveData->GetEquipmentNum(equipSpcNum, ca);
            ml->my = 0;
            il = saveData->GetItemList(equipSpcNum);
#endif
            for (i = 0; i < 40; i++) {
                eid[i] = -1;
                if (il->category == ca && il->id != id) {
                    eqp = ccGetEquipParam(ca, il->id);
#ifdef VERSION_JP
                    if (eqp->level <= 2) {
                        eid[ml->my] = il->id;
                        ml->my++;
                    }
#else
                    if (eqp->level <= elv) {
                        eid[ml->my] = il->id;
                        ml->my++;
                    }
#endif
                }

                il++;
            }

            if (ml->my > 8) {
                ml->y = 8;
            }
            else {
                ml->y = ml->my;
            }
        }

        switch (ml->index) {
        case 0:
            if (ccSys->pad[0].repeat & 0x2000) {
                ml->index = 2;
                ml->sx = 1;
                ml->sy = 0;
                ccSeOn(17);
                cf++;
            }
            else if (ccSys->pad[0].repeat & 0x4000) {
                if (ml->my > 0) {
                    ml->index = 1;
                    ml->select = 0;
                    ccSeOn(17);
                }
                else {
                    ml->index = 2;
                    ml->sx = 0;
                    ml->sy = 11;
                    ccSeOn(17);
                }

                cf++;
            }
            break;
        case 1:
            if (ccSys->pad[0].repeat & 0x2000) {
                ml->index = 2;
                ml->sx = 1;
                ml->sy = 0;
                ccSeOn(17);
                cf++;
            }
            else if (ml->select == 0 && (ccSys->pad[0].repeat & 0x1000)) {
                ml->index = 0;
                ml->select = -1;
                ccSeOn(17);
                cf++;
            }
            else if (ml->select >= ml->my - 1 && (ccSys->pad[0].repeat & 0x4000)) {
                ml->index = 2;
                ml->sx = 0;
                ml->sy = 11;
                ccSeOn(17);
                cf++;
            }
            else {
                SelectScr(0, 2, 0);
            }
            break;
        case 2:
            if (ml->sx > 0 && ml->sy < 8) {
                if (ccSys->pad[0].repeat & 0x2000) {
                    ml->sx++;
                    if (ml->sx > 2) {
                        ml->sx = 2;
                    }
                    else {
                        ccSeOn(17);
                        cf++;
                    }
                }
                else if (ccSys->pad[0].repeat & 0x8000) {
                    ml->sx--;
                    ccSeOn(17);
                    if (ml->sx <= 0) {
                        if (ml->my <= 0 || ml->select < 0) {
                            ml->index = 0;
                            ml->select = -1;
                        }
                        else {
                            ml->index = 1;
                        }
                    }

                    cf++;
                }
                else if (ccSys->pad[0].repeat & 0x1000) {
                    ml->sy--;
                    if (ml->sy < 0) {
                        ml->sy = 0;
                    }
                    else {
                        ccSeOn(17);
                        cf++;
                    }
                }
                else if (ccSys->pad[0].repeat & 0x4000) {
                    ccSeOn(17);
                    ml->sy++;
                    cf++;
                }
            }
            else if (ml->sx > 0 && ml->sy < 11) {
                if (ccSys->pad[0].repeat & 0x2000) {
                    ml->sx++;
                    if (ml->sx > 2) {
                        ml->sx = 2;
                    }
                    else {
                        ccSeOn(17);
                        cf++;
                    }
                }
                else if (ccSys->pad[0].repeat & 0x8000) {
                    ml->sx--;
                    ccSeOn(17);
                    if (ml->sx <= 0) {
                        if (ml->my <= 0 || ml->select < 0) {
                            ml->index = 0;
                            ml->select = -1;
                        }
                        else {
                            ml->index = 1;
                        }
                    }

                    cf++;
                }
                else if (ccSys->pad[0].repeat & 0x1000) {
                    ccSeOn(17);
                    ml->sy--;
                    cf++;
                }
                else if (ccSys->pad[0].repeat & 0x4000) {
                    ccSeOn(17);
                    ml->sy++;
                    if (ml->sy > 10) {
                        ml->sx++;
                        ml->sy = 11;
                    }

                    cf++;
                }
            }
            else if (ml->sy >= 11) {
                if (ccSys->pad[0].repeat & 0x2000) {
                    ml->sx++;
                    if (ml->sx > 3) {
                        ml->sx = 3;
                    }
                    else {
                        ccSeOn(17);
                        cf++;
                    }
                }
                else if (ccSys->pad[0].repeat & 0x8000) {
                    ml->sx--;
                    if (ml->sx < 0) {
                        ml->sx = 0;
                    }
                    else {
                        ccSeOn(17);
                        cf++;
                    }
                }
                else if (ccSys->pad[0].repeat & 0x1000) {
                    ccSeOn(17);
                    ml->sy--;
                    if (ml->sy < 11) {
                        if (ml->sx < 2) {
                            if (ml->my > 0) {
                                ml->index = 1;
#ifndef VERSION_JP
                                ml->select = ml->my - 1;
#endif
                            }
                            else {
                                ml->index = 0;
                                ml->select = -1;
                            }
                        }
                        else {
                            ml->sx--;
                            ml->sy = 10;
                        }
                    }

                    cf++;
                }
                else if (ccSys->pad[0].repeat & 0x4000) {
                    ml->sy++;
                    if (ml->sy > 14) {
                        ml->sy = 14;
                    }
                    else {
                        ccSeOn(17);
                        cf++;
                    }
                }
            }
            break;
        }

        if (ccSys->pad[0].push & saveData->assignPADcancel) {
            ccSeOn(19);
            ccMsg->Close();
            BackMenu();
        }
        else if (ccSys->pad[0].push & saveData->assignPADok) {
            if (ml->index == 1 && eid[ml->select] >= 0) {
                ccSeOn(18);
#ifdef VERSION_JP
                if (saveData->GetItemNum(0, ca, id) >= 99) {
                    menuStatus = 3;
                    waitCount = 1;
                    proccess = 10;
                }
                else if (saveData->GetItemSlot(0) < 0 && saveData->GetItemNum(0, ca, id) <= 0
                         && saveData->GetItemNum(0, ca, eid[ml->select]) >= 2) {
                    menuStatus = 3;
                    waitCount = 0;
                    proccess = 10;
                }
#else
                if (saveData->GetItemNum(equipSpcNum, ca, id) >= 99) {
                    menuStatus = 3;
                    waitCount = 1;
                    proccess = 10;
                }
                else if (saveData->GetItemSlot(equipSpcNum) < 0 && saveData->GetItemNum(equipSpcNum, ca, id) <= 0
                         && saveData->GetItemNum(equipSpcNum, ca, eid[ml->select]) >= 2) {
                    menuStatus = 3;
                    waitCount = 0;
                    proccess = 10;
                }
#endif
                else {
#ifdef VERSION_JP
                    saveData->DelItem(0, ca, eid[ml->select], 1);
                    saveData->AddItem(0, ca, id, 1);
                    saveData->ChangeEquipment(0, ca, eid[ml->select]);
                    plw.pw->CalcReal(1);
#else
                    saveData->DelItem(equipSpcNum, ca, eid[ml->select], 1);
                    saveData->AddItem(equipSpcNum, ca, id, 1);
                    saveData->ChangeEquipment(equipSpcNum, ca, eid[ml->select]);
                    spc->CalcReal(1);
#endif
                    tscb = ccStartThread(ccThEquipMenu, 0x22, 0x800);
                    tscb->SetParam(0, 1);
                    tscb->param[1] = ca;
#ifdef VERSION_JP
                    tscb->param[2] = 0;
#else
                    tscb->param[2] = ln;
#endif
                    tscb->SetParam(3, eid[ml->select]);
                    ml->index = 0;
                    ml->select = -1;
#ifdef VERSION_JP
                    id = saveData->GetEquipmentNum(0, ca);
#else
                    ml->dy = 0;
                    id = saveData->GetEquipmentNum(equipSpcNum, ca);
#endif
                    cf++;
                    proccess++;
                }
            }
        }
        else if (ccSys->pad[0].push & 0x10) {
            if (ml->index == 0) {
                itemNum = (ca << 16) | id;
                goto info;
            }
            if (ml->index == 1) {
                itemNum = (ca << 16) | eid[ml->select];
            info:
                ccMsg->Close();
                ccSeOn(18);
#ifdef VERSION_JP
                ChangeMenu(62);
#else
                ChangeMenu(64);
#endif
            }
        }
        break;
    case 2:
        if (tscb) {
            if (tscb->param[0] == 0) {
                ccDeleteThread(tscb);
                proccess--;
            }
        }
        else {
            proccess--;
        }
    case 10:
        if (menuStatus == 0) {
            char* strw;

            exceptionDisp = 0;
            strw = equipMenuWarn[waitCount];
            OpenInfo3(ccKanjiStrSeparate(strw, 0), ccKanjiStrSeparate(strw, 1), ccKanjiStrSeparate(strw, 2), -1, -1);
            proccess++;
        }
        break;
    case 11:
        if (ccMsg->Check(0)) {
            ccMsg->Close();
            menuStatus = 1;
            exceptionDisp = 1;
            proccess = 0;
        }
        break;
    }

    if (cf) {
        ccCondition con;
        ccCharParamElement real;
        short sklist[20][2];
        int sid;
        char* str;

        if (ml->select < 0) {
            sid = id;
        }
        else {
            sid = eid[ml->select];
        }

#ifdef VERSION_JP
        ccEquipChangeMenuSub(&con, &real, (short*)sklist, ca, sid);
#else
        ccEquipChangeMenuSub(equipSpcNum, &con, &real, (short*)sklist, ca, sid);
#endif
        str = statusMenuHelp[ml->sx][ml->sy];
        if (ml->sx > 0 && ml->sy < 11) {
            if (ml->sy < 8) {
                ccSkillParam* spm;

                id = sklist[ml->sy + (ml->sx - 1) * 8][0];
                if (id >= 0) {
                    spm = ccGetSkillParam(id);
                    str = spm->str;
                }
            }
            else if (ml->sy < 11) {
                int y;
                ccCondition* cono;

                y = ml->sy - 8 + (ml->sx - 1) * 3;
                i = 0;
#ifdef VERSION_JP
                cono = plw.pw->GetCondition();
#else
                cono = spc->GetCondition();
#endif
                if (con.drainHP || cono->drainHP) {
                    if (y == i) {
                        str = statusBeffStr[0];
                    }

                    i++;
                }

                if (con.drainSP || cono->drainSP) {
                    if (y == i) {
                        str = statusBeffStr[1];
                    }

                    i++;
                }

                if (con.critical || cono->critical) {
                    if (y == i) {
                        str = statusBeffStr[2];
                    }

                    i++;
                }

                if (con.dying || cono->dying) {
                    if (y == i) {
                        str = statusBeffStr[3];
                    }

                    i++;
                }

#ifdef VERSION_US
                if (con.invincible || cono->invincible) {
                    if (y == i) {
                        str = statusBeffStr[4];
                    }
                }
#else
                if ((con.invincible || cono->invincible) && y == i) {
                    str = statusBeffStr[4];
                }
#endif
            }
        }
        else if (ml->index < 2) {
            str = statusMenuHelp[4][ml->index];
        }

#if defined(VERSION_JP) || defined(VERSION_KR)
        char* str0;

        str0 = ccKanjiStrSeparate(str, 0);
        ccMsg->ChangeInfo(str0, ccKanjiStrSeparate(str, 1), 0, 0, -1, -1);
        ccMsg->SetDispPos(39.0f, 444.0f);
#else
        ccMsgData m;

        m.emode = 0x100;
        m.str[0] = 0;
        if (ml->sx > 0 && ml->sy < 11) {
            m.str[1] = ccKanjiStrSeparate(str, 0);
            m.str[2] = ccKanjiStrSeparate(str, 1);
            m.str[3] = ccKanjiStrSeparate(str, 2);
        }
        else {
            m.str[1] = ccKanjiStrSeparate(str, 0);
            m.str[2] = ccKanjiStrSeparate(str, 1);
            m.str[3] = 0;
        }

        ccMsg->Change(&m, 0, -1, -1);
        ccMsg->SetDispPos(39.0f, 334.0f);
#endif
    }
}

#ifdef VERSION_PAL
// Pixel width of one 16-byte column
static inline slong KanjiColumnWidth(char* str)
{
    char name[17];
    strncpy(name, str, 16);
    name[16] = 0;
    return ccKanjiStrWidth(name, 0);
}
#endif

void ccMenuCtrl::EquipmentMenuDisp()
{
    ccMenuList* ml;
    char str[177];
    int eid[40];
    ccItemList* il;
    int ca;
#ifndef VERSION_JP
    int caw;
    int elv;
    int ln;
    ccSpcChar* spc;
    ccSpcParam* b;
#endif
    int id;
    int my;

    ml = &menuList[menu];
#ifdef VERSION_JP
    il = saveData->GetItemList(0);
#else
    il = saveData->GetItemList(equipSpcNum);
    elv = 0;
    ln = ccSpcManager.CheckSpc(equipSpcNum);
    spc = ccSpcManager.registry[ln].GetCharPtr();
    b = saveData->GetSpcParam(equipSpcNum);
    switch (b->job) {
    case 0:
        caw = 0;
        elv = 2;
        break;
    case 1:
        caw = 1;
        elv = 3;
        break;
    case 2:
        caw = 2;
        elv = 3;
        break;
    case 3:
        caw = 3;
        elv = 3;
        break;
    case 4:
        caw = 4;
        elv = 2;
        break;
    case 5:
        caw = 5;
        elv = 1;
        break;
    }

    // Page 0 is the weapon; its category follows the job
#endif
    if (ml->page == 0) {
#ifdef VERSION_JP
        ca = 0;
#else
        ca = caw;
#endif
    }
    else {
        ca = ml->page + 5;
    }

#ifdef VERSION_JP
    id = saveData->GetEquipmentNum(0, ca);
#else
    id = saveData->GetEquipmentNum(equipSpcNum, ca);
#endif
    my = 0;
    for (int i = 0; i < 40; il++, i++) {
        ccEquipmentParam* eqp;

        eid[i] = -1;
#ifdef VERSION_JP
        if (il->category == ca && il->id != id && (eqp = ccGetEquipParam(ca, il->id))->level <= 2) {
            eid[my] = il->id;
            my++;
        }
#elif defined(VERSION_US)
        if (il->category == ca && il->id != id) {
            eqp = ccGetEquipParam(ca, il->id);
            if (eqp->level <= elv) {
                eid[my] = il->id;
                my++;
            }
        }
#else
        if (il->category == ca && il->id != id && (eqp = ccGetEquipParam(ca, il->id))->level <= elv) {
            eid[my] = il->id;
            my++;
        }
#endif
    }

    int x;
    int y;
    int n0;
    int n1;
    ccEquipmentParam* eqp;

    menuWindow->SetColor(7);
    menuWindow->SetAlpha(alpha);
#if defined(VERSION_JP) || defined(VERSION_KR)
    menuWindow->SetPos(39.0f, 22.0f);
    menuWindow->DispSquare(29, 16, 0);
    menuWindow->SetPos(214.0f, 38.0f);
    menuWindow->DispLineV(10);
    menuWindow->SetPos(46.0f, 266.0f);
    menuWindow->DispLineH(28);
    menuWindow->SetPos(46.0f, 74.0f);
    menuWindow->DispLineH(10);
    menuWindow->SetPos(228.0f, 188.0f);
#else
    menuWindow->SetPos(39.0f, 16.0f);
    menuWindow->DispSquare(29, 16, 0);
    menuWindow->SetPos(214.0f, 32.0f);
    menuWindow->DispLineV(10);
    menuWindow->SetPos(46.0f, 260.0f);
    menuWindow->DispLineH(28);
    menuWindow->SetPos(46.0f, 68.0f);
    menuWindow->DispLineH(10);
    menuWindow->SetPos(228.0f, 182.0f);
#endif
    menuWindow->DispLineH(15);
    itemIcon->SetColor(7);
    itemIcon->SetAlpha(alpha);
    n0 = 40;
    strcpy(str, equipChangeStr[ml->page]);
    settingKanji[6]->SetColor(17);
    settingKanji[6]->SetAlpha(alpha);
#ifdef VERSION_JP
    settingKanji[6]->SetClm(MENU_TEXT_COLUMNS, 0, 0, 1);
    settingKanji[6]->SetPos(50.0f, 36.0f);
#elif defined(VERSION_KR)
    settingKanji[6]->SetClm(MENU_TEXT_COLUMNS, 0, 0, 1);
    settingKanji[6]->SetPos(48.0f, 36.0f);
#else
    settingKanji[6]->SetClm(MENU_TEXT_COLUMNS, 0, 0, 1);
    settingKanji[6]->SetPos(50.0f, 30.0f);
#endif
    settingKanji[6]->MakePacket(0, 1);
#ifdef VERSION_KR
    settingKanji[6]->SetPos(83.0f, 36.0f);
#elif defined(VERSION_PAL)
    settingKanji[6]->SetPos((int)(50 + KanjiColumnWidth(str)), 30.0f);
#elif defined(VERSION_US)
    settingKanji[6]->SetPos(116.0f, 30.0f);
#endif
    settingKanji[6]->MakePacket(1, 1);
#ifdef VERSION_JP
    settingKanji[6]->SetPos(50.0f, 92.0f);
#elif defined(VERSION_KR)
    settingKanji[6]->SetPos(48.0f, 92.0f);
#else
    settingKanji[6]->SetPos(50.0f, 86.0f);
#endif
    settingKanji[6]->MakePacket(2, 1);
#ifdef VERSION_KR
    settingKanji[6]->SetPos(111.0f, 92.0f);
#elif defined(VERSION_PAL)
    settingKanji[6]->SetPos((int)(50 + KanjiColumnWidth(&str[32])), 86.0f);
#elif defined(VERSION_US)
    settingKanji[6]->SetPos(116.0f, 86.0f);
#endif
    settingKanji[6]->MakePacket(3, 1);
    settingKanji[6]->SetColor(7);
    settingKanji[6]->SetAlpha(alpha);
    eqp = ccGetEquipParam(ca, id);
    ccKanjiStrcat(str, eqp->name, MENU_TEXT_COLUMNS);
    if (ml->index == 0) {
#ifdef VERSION_JP
        menuWindow->DispSelectCursol(40.0f, 56.0f, 10, ml->index * 100, alpha, 3);
#elif defined(VERSION_KR)
        menuWindow->DispSelectCursol(38.0f, 56.0f, 10, ml->index * 100, alpha, 3);
#else
        menuWindow->DispSelectCursol(40.0f, 50.0f, 10, ml->index * 100, alpha, 3);
#endif
    }

#ifdef VERSION_JP
    settingKanji[6]->SetPos(64.0f, 56.0f);
#elif defined(VERSION_KR)
    settingKanji[6]->SetPos(62.0f, 56.0f);
#else
    settingKanji[6]->SetPos(66.0f, 50.0f);
#endif
    settingKanji[6]->MakePacket(4, 1);
    itemIcon->SetTexPos(0, 288, 9);
    itemIcon->SetSize(14, 16);
#ifdef VERSION_JP
    itemIcon->SetPos(50.0f, 56.0f);
#elif defined(VERSION_KR)
    itemIcon->SetPos(48.0f, 56.0f);
#else
    itemIcon->SetPos(50.0f, 48.0f);
#endif
    n1 = ccGetItemIcon(ca, id);
    itemIcon->MakePacket(n1, 1);
    settingKanji[6]->Extract(str);
    if (ml->y < ml->my) {
        menuWindow->SetType(1);
#ifdef VERSION_JP
        menuWindow->SetPos(50.0f, 96.0f);
#elif defined(VERSION_KR)
        menuWindow->SetPos(48.0f, 96.0f);
#else
        menuWindow->SetPos(50.0f, 90.0f);
#endif
        menuWindow->DispScrollBar(10, ml->y, ml->dy, ml->my);
    }

    menuKanji->SetColor(7);
    menuKanji->SetAlpha(alpha);
    menuKanji->SetClm(MENU_TEXT_COLUMNS, 0, 0, 1);
    menuKanji->SetAlpha(alpha);
    str[0] = 0;
    int num;

    num = 0;
    for (int i = 0; i < my; i++) {
        if (i >= ml->dy) {
            eqp = ccGetEquipParam(ca, eid[i]);
            ccKanjiStrcat(str, eqp->name, MENU_TEXT_COLUMNS);
            if (ml->index == 1 && num == ml->select - ml->dy) {
#ifdef VERSION_JP
                menuWindow->DispSelectCursol(40.0f, num * 19 + 112, 10, ml->select + ml->index * 100, alpha, 3);
#elif defined(VERSION_KR)
                menuWindow->DispSelectCursol(38.0f, num * 19 + 112, 10, ml->select + ml->index * 100, alpha, 3);
#else
                menuWindow->DispSelectCursol(40.0f, num * 19 + 106, 10, ml->select + ml->index * 100, alpha, 3);
#endif
            }

#ifdef VERSION_JP
            menuKanji->SetPos(64.0f, num * 19 + 112);
#elif defined(VERSION_KR)
            menuKanji->SetPos(62.0f, num * 19 + 112);
#else
            menuKanji->SetPos(66.0f, num * 19 + 106);
#endif
            menuKanji->MakePacket(num, 1);
            itemIcon->SetAlpha(alpha);
#ifdef VERSION_JP
            itemIcon->SetPos(50.0f, num * 19 + 112);
#elif defined(VERSION_KR)
            itemIcon->SetPos(48.0f, num * 19 + 112);
#else
            itemIcon->SetPos(50.0f, num * 19 + 104);
#endif
            n1 = ccGetItemIcon(ca, eid[i]);
            itemIcon->MakePacket(n1, 1);
            ++num;
        }

        if (num >= ml->y) {
            break;
        }
    }

    menuKanji->Extract(str);
    ccCondition con;
    ccCharParamElement real;
    short sklist[20][2];
    int sid;

    sid = eid[ml->select];
    if (ml->select < 0) {
        sid = id;
    }

#ifdef VERSION_JP
    ccEquipChangeMenuSub(&con, &real, (short*)sklist, ca, sid);
#else
    ccEquipChangeMenuSub(equipSpcNum, &con, &real, (short*)sklist, ca, sid);
#endif
    font->SetType(1);
    font->SetColor(7);
    font->SetAlpha(alpha);
    font->ctrl |= 0x10;
    menuWindow->SetType(1);
#ifdef VERSION_PAL
    SkillDisp(220.0f, 30 + skillDispOfs, (short*)sklist);
#elif defined(VERSION_US)
    SkillDisp(220.0f, 30.0f, (short*)sklist);
#else
    SkillDisp(220.0f, 36.0f, (short*)sklist);
#endif
    x = 220;
#if defined(VERSION_JP) || defined(VERSION_KR)
    y = 202;
#ifdef VERSION_JP
    BeffDisp(x, y, plw.pw->GetCondition(), &con);
    ccSpcParam* b = (ccSpcParam*)plw.pw->personality;
#else
    BeffDisp(x, y, &spc->condition, &con);
#endif
    ParameterDisp(40.0f, 276.0f, &real.battleAbility, &b->real.battleAbility, &real.attribute, &b->real.attribute, &real.tolerance, &b->real.tolerance);
#else
    y = 196;
#ifdef VERSION_PAL
    BeffDisp(x, y, &spc->condition, &con);
#else
    BeffDisp(x, y, spc->GetCondition(), &con);
#endif
    ParameterDisp(40.0f, 270.0f, &real.battleAbility, &b->real.battleAbility, &real.attribute, &b->real.attribute, &real.tolerance, &b->real.tolerance);
#endif
    if (ml->index == 2) {
        if (ml->sx > 0 && ml->sy < 8) {
            x = (ml->sx - 1) * 126 + 221;
#if defined(VERSION_JP) || defined(VERSION_KR)
            y = ml->sy * 17 + 53;
#else
            y = ml->sy * 17 + 47;
#endif
            n0 = 7;
        }
        else if (ml->sx > 0 && ml->sy < 11) {
            x = (ml->sx - 1) * 126 + 221;
#if defined(VERSION_JP) || defined(VERSION_KR)
            y = (ml->sy - 8) * 17 + 219;
#else
            y = (ml->sy - 8) * 17 + 213;
#endif
            n0 = 7;
        }
        else if (ml->sy >= 11) {
            if (ml->sx >= 2) {
                x = (ml->sx - 2) * 90 + 292;
#ifdef VERSION_PAL
                if (ml->sx == 2) {
                    x += paramAtrCursolOfs;
                }
                else {
                    x += paramTolCursolOfs;
                }
                y = (ml->sy - 11) * 17 + 287;
                n0 = 4 + paramAtrCursolLenOfs;
#elif defined(VERSION_US)
                y = (ml->sy - 11) * 17 + 287;
                n0 = 4;
#else
                y = (ml->sy - 11) * 17 + 293;
                n0 = 4;
#endif
            }
            else {
#ifdef VERSION_PAL
                x = ml->sx * (126 + paramClmOfs) + 40;
                y = (ml->sy - 11) * 17 + 287;
                n0 = 6 + paramCursolLenOfs;
#elif defined(VERSION_US)
                x = ml->sx * 126 + 40;
                y = (ml->sy - 11) * 17 + 287;
                n0 = 6;
#else
                x = ml->sx * 126 + 40;
                y = (ml->sy - 11) * 17 + 293;
                n0 = 6;
#endif
            }
        }

        menuWindow->DispSelectCursol(x, y, n0, ml->sy + (ml->index * 100 + ml->sx * 10), alpha, 3);
    }

#ifdef VERSION_JP
    menuWindow->SetColor(7);
    menuWindow->SetAlpha(alpha);
#endif

    menuWindow->SetPos(24.0f, 200.0f);
    menuWindow->DispButton(4);
    menuWindow->SetPos(24.0f, 224.0f);
    menuWindow->DispButton(13);
    menuWindow->SetPos(488.0f, 200.0f);
    menuWindow->DispButton(6);
    menuWindow->SetPos(488.0f, 224.0f);
    menuWindow->DispButton(12);
}

static void ccThEquipMenu(ccTscb* tscb)
{
    tscb->mask |= 2;
    tscb->name = "EQUIP CHANGE";

    ccSpcManager.ChangeEquip(tscb->GetParamValue(1), tscb->GetParamValue(2), tscb->GetParamValue(3));
    tscb->param[0] = 0;
    for (;;) {
        tscb->Breath(1);
    }
}

// Equip preview; skl gets (skill, colour) pairs: kept, lost, gained
#ifdef VERSION_JP
static void ccEquipChangeMenuSub(ccCondition* con, ccCharParamElement* real, short* sklist, int ca, int sid)
#else
static void ccEquipChangeMenuSub(int spcNum, ccCondition* con, ccCharParamElement* real, short* sklist, int ca, int sid)
#endif
{
#ifdef VERSION_JP
    ccSpcParam* b = (ccSpcParam*)plw.pw->personality;
#else
    ccSpcParam* b = saveData->GetSpcParam(spcNum);
#endif

    ccEquipment eq = b->equipment;

#ifdef VERSION_JP
    short* sl = saveData->GetSkillList(0);
#elif defined(VERSION_US)
    short* sl = SkillListOf(saveData, spcNum);
#else
    short* sl = saveData->GetSkillList(spcNum);
#endif
    short sln[20];
    int ix;
    int i;
    int sn;
    for (i = 0; i < 20; i++) {
        sln[i] = sl[i];
        sklist[i * 2] = -1;
    }
    ccChangeEquipment(&eq, sln, ca, sid, b);

    sn = 0;
    {
        int i;
        int j;
        for (i = 0; i < 20; i++) {
            if (sl[i] > 0) {
                sklist[sn * 2] = sl[i];
                sklist[sn * 2 + 1] = 23;
                for (j = 0; j < 20; j++) {
                    if (sl[i] == sln[j]) {
                        sklist[sn * 2 + 1] = 7;
                        break;
                    }
                }
                sn++;
                if (sn >= 20) {
                    break;
                }
            }
        }
    }
    {
        int i;
        int df;
        int j;
        for (i = 0; i < 20; i++) {
            if (sln[i] > 0) {
                df = 0;
                for (j = 0; j < 20; j++) {
                    if (sln[i] == sl[j]) {
                        df = 1;
                        break;
                    }
                }
                if (!df) {
                    sklist[sn * 2] = sln[i];
                    sklist[sn * 2 + 1] = 20;
                    sn++;
                    if (sn >= 20) {
                        break;
                    }
                }
            }
        }
    }

    con->drainHP = 0;
    con->drainSP = 0;
    con->critical = 0;
    con->dying = 0;
    con->invincible = 0;
    ccEquipmentParam* eqp;
    ccCharParamElement tune;

    eqp = ccGetEquipHeadParam(eq.head);
    ccSetBeffToCondition(con, &eqp->beff);

    eqp = ccGetEquipBodyParam(eq.body);
    ccSetBeffToCondition(con, &eqp->beff);

    eqp = ccGetEquipArmParam(eq.arm);
    ccSetBeffToCondition(con, &eqp->beff);

    eqp = ccGetEquipLegParam(eq.leg);
    ccSetBeffToCondition(con, &eqp->beff);

    switch (b->job) {
    case 0:
        eqp = ccGetEquipWeapon1Param(eq.weapon);
        break;
    case 1:
        eqp = ccGetEquipWeapon2Param(eq.weapon);
        break;
    case 2:
        eqp = ccGetEquipWeapon3Param(eq.weapon);
        break;
    case 3:
        eqp = ccGetEquipWeapon4Param(eq.weapon);
        break;
    case 4:
        eqp = ccGetEquipWeapon5Param(eq.weapon);
        break;
    case 5:
        eqp = ccGetEquipWeapon6Param(eq.weapon);
        break;
    }
    ccSetBeffToCondition(con, &eqp->beff);

    *real = b->elm;

    eqp = ccGetEquipHeadParam(eq.head);
    tune = eqp->elm;

    eqp = ccGetEquipBodyParam(eq.body);
    ccAddParamElement(&tune, &eqp->elm, 999, -999);

    eqp = ccGetEquipLegParam(eq.leg);
    ccAddParamElement(&tune, &eqp->elm, 999, -999);

    eqp = ccGetEquipArmParam(eq.arm);
    ccAddParamElement(&tune, &eqp->elm, 999, -999);

    switch (b->job) {
    case 0:
        eqp = ccGetEquipWeapon1Param(eq.weapon);
        break;
    case 1:
        eqp = ccGetEquipWeapon2Param(eq.weapon);
        break;
    case 2:
        eqp = ccGetEquipWeapon3Param(eq.weapon);
        break;
    case 3:
        eqp = ccGetEquipWeapon4Param(eq.weapon);
        break;
    case 4:
        eqp = ccGetEquipWeapon5Param(eq.weapon);
        break;
    case 5:
        eqp = ccGetEquipWeapon6Param(eq.weapon);
        break;
    }
    ccAddParamElement(&tune, &eqp->elm, 999, -999);

    ccAddParamElement(real, &tune, 999, -999);

    ccAddParamElement(real, &b->temp, 999, -999);
}

// Equipment detail page
void ccMenuCtrl::EquipStatusMenu()
{
    ccMenuList* ml;
    int i;
    ccMsgData m;
    char* str;
    ccEquipmentParam* e;
    ccSkillParam* spm;
    int y;

    ml = &menuList[menu];
    i = 0;
    switch (proccess) {
    case 0:
        exceptionDisp = 1;
        ml->sx = 0;
        ml->sy = 0;
        i = 1;
        proccess++;
    case 1:
        if (ml->sx == 0 && ml->sy == 0) {
            if (ccSys->pad[0].repeat & 0x2000) {
                ml->sx++;
                ml->sy = 0;
                ccSeOn(17);
                i++;
            }
            else if (ccSys->pad[0].repeat & 0x4000) {
                ccSeOn(17);
                ml->sy = 6;
                i++;
            }
        }
        else if (ml->sx > 0 && ml->sy < 3) {
            if (ccSys->pad[0].repeat & 0x2000) {
                ml->sx++;
                if (ml->sx > 2) {
                    ml->sx = 2;
                }
                else {
                    ccSeOn(17);
                    i++;
                }
            }
            else if (ccSys->pad[0].repeat & 0x8000) {
                ml->sx--;
                if (ml->sx <= 0) {
                    ml->sx = 0;
                    ml->sy = 0;
                }

                ccSeOn(17);
                i++;
            }
            else if (ccSys->pad[0].repeat & 0x1000) {
                ml->sy--;
                if (ml->sy < 0) {
                    ml->sy = 0;
                }
                else {
                    ccSeOn(17);
                    i++;
                }
            }
            else if (ccSys->pad[0].repeat & 0x4000) {
                ccSeOn(17);
                ml->sy++;
                i++;
            }
        }
        else if (ml->sx > 0 && ml->sy < 6) {
            if (ccSys->pad[0].repeat & 0x2000) {
                ml->sx++;
                if (ml->sx > 2) {
                    ml->sx = 2;
                }
                else {
                    ccSeOn(17);
                    i++;
                }
            }
            else if (ccSys->pad[0].repeat & 0x8000) {
                ml->sx--;
                if (ml->sx <= 0) {
                    ml->sx = 0;
                    ml->sy = 0;
                }

                ccSeOn(17);
                i++;
            }
            else if (ccSys->pad[0].repeat & 0x1000) {
                ccSeOn(17);
                ml->sy--;
                i++;
            }
            else if (ccSys->pad[0].repeat & 0x4000) {
                ccSeOn(17);
                ml->sy++;
                if (ml->sy > 5) {
                    ml->sx++;
                    ml->sy = 6;
                }

                i++;
            }
        }
        else if (ml->sy >= 6) {
            if (ccSys->pad[0].repeat & 0x2000) {
                ml->sx++;
                if (ml->sx > 3) {
                    ml->sx = 3;
                }
                else {
                    ccSeOn(17);
                    i++;
                }
            }
            else if (ccSys->pad[0].repeat & 0x8000) {
                ml->sx--;
                if (ml->sx < 0) {
                    ml->sx = 0;
                }
                else {
                    ccSeOn(17);
                    i++;
                }
            }
            else if (ccSys->pad[0].repeat & 0x1000) {
                ccSeOn(17);
                ml->sy--;
                if (ml->sy < 6) {
                    if (ml->sx < 2) {
                        ml->sx = 0;
                        ml->sy = 0;
                    }
                    else {
                        ml->sx--;
                        ml->sy = 5;
                    }
                }

                i++;
            }
            else if (ccSys->pad[0].repeat & 0x4000) {
                ml->sy++;
                if (ml->sy > 9) {
                    ml->sy = 9;
                }
                else {
                    ccSeOn(17);
                    i++;
                }
            }
        }

        if (CancelPush()) {
            ccMsg->Close();
            BackMenu();
        }

        if (i) {
            m.emode = 0x100;
            if (ml->sx == 0 && ml->sy == 0) {
                SetItemHelp(&m, itemNum >> 16, itemNum & 0xFFFF);
                m.str[3] = 0;
                ccMsg->Change(&m, 0, -1, -1);
                break;
            }

            str = statusMenuHelp[ml->sx][ml->sy + 5];
            if (ml->sx > 0 && ml->sy < 6) {
                if (ml->sy < 3) {
                    // Skill slot: show the skill's help
                    e = ccGetEquipParam(itemNum);
                    if (ml->sx == 1) {
                        if (e->skillID[ml->sy] >= 0) {
                            spm = ccGetSkillParam(e->skillID[ml->sy]);
                            str = spm->str;
                        }
                    }
                }
                else if (ml->sy < 6) {
                    ccEquipmentParam* e;
                    ccBattleEffect* con;

                    // Effects are packed: count active ones up to the cursor
                    y = ml->sy - 3 + (ml->sx - 1) * 3;
                    i = 0;
                    e = ccGetEquipParam(itemNum);
                    con = &e->beff;
                    if (con->drainHP) {
                        if (y == 0) {
                            str = statusBeffStr[0];
                        }

                        i++;
                    }

                    if (con->drainSP) {
                        if (y == i) {
                            str = statusBeffStr[1];
                        }

                        i++;
                    }

                    if (con->critical) {
                        if (y == i) {
                            str = statusBeffStr[2];
                        }

                        i++;
                    }

                    if (con->dying) {
                        if (y == i) {
                            str = statusBeffStr[3];
                        }

                        i++;
                    }

#ifdef VERSION_US
                    if (con->invincible) {
                        if (y == i) {
                            str = statusBeffStr[4];
                        }
                    }
#else
                    if (con->invincible && y == i) {
                        str = statusBeffStr[4];
                    }
#endif
                }
            }

            m.str[0] = 0;
            m.str[1] = ccKanjiStrSeparate(str, 0);
            m.str[2] = ccKanjiStrSeparate(str, 1);
#if defined(VERSION_JP) || defined(VERSION_KR)
            m.str[3] = 0;
#else
            if (ml->sx > 0 && ml->sy < 6) {
                m.str[3] = ccKanjiStrSeparate(str, 2);
            }
            else {
                m.str[3] = 0;
            }
#endif

            ccMsg->Change(&m, 0, -1, -1);
        }
        break;
    }
}

void ccMenuCtrl::EquipStatusMenuDisp()
{
    ccMenuList* ml;
    char str[177];
    int i;
    int x;
    int y;
    int n0;
    int n1;
    ccEquipmentParam* eqp;
    short sklist[40];
    short* sl;
    ml = &menuList[menu];

#if defined(VERSION_US) || defined(VERSION_JP)
    i = 0;
#endif

    menuWindow->SetColor(7);
    n1 = alpha;
    menuWindow->SetAlpha(n1);

    menuWindow->SetPos(39.0f, 58.0f);
    menuWindow->DispSquare(29, 12, 0);
    menuWindow->SetPos(214.0f, 70.0f);
    menuWindow->DispLineV(6);
    menuWindow->SetPos(46.0f, 217.0f);
    menuWindow->DispLineH(28);

    menuWindow->SetPos(228.0f, 139.0f);
    menuWindow->DispLineH(15);

    itemIcon->SetColor(7);
    itemIcon->SetAlpha(alpha);

    n0 = 40;

    font->SetType(1);
    font->SetColor(7);
    font->SetAlpha(alpha);
    font->ctrl |= 0x10;
    menuWindow->SetType(1);
    menuWindow->SetColor(7);
    menuWindow->SetAlpha(alpha);

    eqp = ccGetEquipParam(itemNum);

    str[0] = 0;
    ccKanjiStrcat(str, statusMenuStr[4], MENU_TEXT_COLUMNS);
    ccKanjiStrcat(str, eqp->name, MENU_TEXT_COLUMNS);

    settingKanji[6]->Extract(str);
    settingKanji[6]->SetClm(MENU_TEXT_COLUMNS, 0, 0, 1);
    settingKanji[6]->SetColor(17);
    settingKanji[6]->SetAlpha(alpha);

    settingKanji[6]->SetPos(50.0f, 72.0f);
    settingKanji[6]->MakePacket(0, 1);

    settingKanji[6]->SetColor(7);
    settingKanji[6]->SetAlpha(alpha);

    settingKanji[6]->SetPos(66.0f, 90.0f);
    settingKanji[6]->MakePacket(1, 1);

    itemIcon->SetTexPos(0, 288, 9);
    itemIcon->SetSize(14, 16);

#if defined(VERSION_JP) || defined(VERSION_KR)
    itemIcon->SetPos(50.0f, 90.0f);
#else
    itemIcon->SetPos(50.0f, 88.0f);
#endif

    itemIcon->MakePacket(ccGetItemIcon(itemNum >> 16, itemNum & 0xFFFF), 1);

    sl = eqp->skillID;
#if defined(VERSION_KR) || defined(VERSION_PAL)
    for (i = 0; i < 20; i++) {
        sklist[i * 2] = -1;
        sklist[i * 2 + 1] = 7;
    }
#else
    for (; i < 20; i++) {
        sklist[i * 2] = -1;
        sklist[i * 2 + 1] = 7;
    }
#endif
    sklist[0] = sl[0];
    sklist[2] = sl[1];
    sklist[4] = sl[2];
#ifdef VERSION_PAL
    SkillDisp(220.0f, 72 + skillDispOfs, sklist);
#else
    SkillDisp(220.0f, 72.0f, sklist);
#endif

    x = 220;
    y = 153;
    BeffDisp(x, y, &eqp->beff, 0);

    ParameterDisp(40.0f, 227.0f, &eqp->elm.battleAbility, 0, &eqp->elm.attribute, 0, &eqp->elm.tolerance, 0);

    if (ml->sx == 0 && ml->sy == 0) {
        x = 40;
        y = 89;
        n0 = 10;
    }
    else if (ml->sx > 0 && ml->sy < 3) {
        x = (ml->sx - 1) * 126 + 221;
        y = ml->sy * 17 + 89;
        n0 = 7;
    }
    else if (ml->sx > 0 && ml->sy < 6) {
        x = (ml->sx - 1) * 126 + 221;
        y = (ml->sy - 3) * 17 + 170;
        n0 = 7;
    }
    else if (ml->sy >= 6) {
        if (ml->sx >= 2) {
            x = (ml->sx - 2) * 90 + 292;
#ifdef VERSION_PAL
            if (ml->sx == 2) {
                x += paramAtrCursolOfs;
            }
            else {
                x += paramTolCursolOfs;
            }
#endif
            y = (ml->sy - 6) * 17 + 244;
#ifdef VERSION_PAL
            n0 = 4 + paramAtrCursolLenOfs;
#else
            n0 = 4;
#endif
        }
        else {
#ifdef VERSION_PAL
            x = ml->sx * (126 + paramClmOfs) + 40;
            y = (ml->sy - 6) * 17 + 244;
            n0 = 6 + paramCursolLenOfs;
#else
            x = ml->sx * 126 + 40;
            y = (ml->sy - 6) * 17 + 244;
            n0 = 6;
#endif
        }
    }
    menuWindow->DispSelectCursol(x, y, n0, ml->sy + ml->sx * 10, alpha, 3);
}

void ccMenuCtrl::PartyMenu()
{
    ccMenuList* ml;
    int pn;
    int i;
    char* strh;
    ccMsgData m;
    ml = &menuList[menu];

    switch (proccess) {
    case 0:
        if (game->area) { // Town only
            ml->disp = 4;
#ifdef VERSION_PAL
            ccOpenInfoStr(partyMenuWarn[0]);
#else
            OpenInfo1(partyMenuWarn[0]);
#endif
            proccess = 10;
        }
        else {
            pn = ccPartyManager.GetNum();
            if (pn < 2) {
                reverseHead &= ~1;
                reverseHead |= 6;
            }
            else if (pn == 3) {
                reverseHead |= 1;
                reverseHead &= ~6;
            }
            ml->disp = 7;
            ExtractListNames(this);

            cmndTargetFix = 1;
            ccChangeCmndTarget(0);
            proccess++;
        }
        break;
    case 1:

#ifdef VERSION_JP
        Select(0, 0);
#else
        Select(0, 0, 1);
#endif

        i = OkCancelPush();
        if (i == saveData->assignPADcancel) {
            BackMenu();
        }
        else if (i == saveData->assignPADok) {
            ChangeMenu();
        }
        break;
    case 10:

        if (ccMsg->Check(0)) {
            ccMsg->Close();
            BackMenu();
        }
        break;
    }

    if (proccess < 2) {
        strh = partyMenuHelp[ml->select];

        m.emode = 0x100;
        m.str[0] = 0;
        m.str[1] = ccKanjiStrSeparate(strh, 0);
        m.str[2] = ccKanjiStrSeparate(strh, 1);
        m.str[3] = ccKanjiStrSeparate(strh, 2);
        ccMsg->DispMsg(&m, 0);
    }
}

// Refused if unreachable or no free slot; joins via ccThPartyAdd
void ccMenuCtrl::PartyInMenu()
{
    ccMenuList* ml;
    char str[145];
    int i;
    int y;
    ml = &menuList[menu];

    switch (proccess) {
    case 0:
        ml->disp = 4;

        if (ccPartyManager.num >= 3) {
            OpenInfo3(ccKanjiStrSeparate(partyMenuWarn[2], 0), ccKanjiStrSeparate(partyMenuWarn[2], 1), ccKanjiStrSeparate(partyMenuWarn[2], 2), -1, -1);
            proccess = 10;
            break;
        }
        ml->my = 0;
#if defined(VERSION_KR) || defined(VERSION_PAL)
        for (i = 0; i < 21; i++) {
            if (CanInvite(i)) {
                ml->my++;
            }
        }
#else
        for (i = 0; i < 18; i++) {
            if (CanInvite(i)) {
                ml->my++;
            }
        }
#endif

        if (ml->my == 0) {
#ifdef VERSION_PAL
            ccOpenInfoStr(partyMenuWarn[3]);
#else
            OpenInfo2(ccKanjiStrSeparate(partyMenuWarn[3], 0), ccKanjiStrSeparate(partyMenuWarn[3], 1));
#endif
            proccess = 10;
            break;
        }
        ml->index = 0;
        ml->dy = 0;
        proccess++;

        break;
    case 1:
        ml->select = ml->index;
        if (ml->my > 8) {
            ml->y = 8;
        }
        else {
            ml->y = ml->my;
        }
        ml->disp = 7;
        panelStatus = 1;
        menuStatus = 1;
        exceptionDisp = 1;
        proccess++;
    case 2:

        SelectScr(0, 0, 0);
        y = 0;
#if defined(VERSION_KR) || defined(VERSION_PAL)
        for (i = 0; i < 21; i++) {
#else
        for (i = 0; i < 18; i++) {
#endif
            if (CanInvite(i)) {
                if (y >= ml->dy) {
                    if (y - ml->dy > ml->y) {
                        break;
                    }
                    if (ml->select == y) {
                        faceNum = i;
                        break;
                    }
                }
                y++;
            }
        }

        i = OkCancelPush();
        if (i == saveData->assignPADcancel) {
            panelStatus = 3;
            BackMenu();
        }
        else if (i == saveData->assignPADok) {
            menuStatus = 3;
            panelStatus = 3;
            ml->index = ml->select;
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
            proccess++;
        }
        break;
    case 3:
        if (!menuStatus) {
            exceptionDisp = 0;
            proccess++;
        }
        break;
    case 4:
        menuStatus = 1;
        ml->disp = 11;
        ml->x = 6;
        ml->y = 2;
        ml->select = 0;
        SetKanji(menuKanji, dialogDefault);

#ifdef VERSION_PAL
#if LANGUAGE == LANGUAGE_GERMAN
        sprintf(str, "%s zur Gruppe hinzufügen.", saveData->GetSpcParam(faceNum)->base.name);
#else
        strcpy(str, ccKanjiStrSeparate(partyInMenuInfo[0], 0));
        strcat(str, saveData->GetSpcParam(faceNum)->base.name);
        strcat(str, ccKanjiStrSeparate(partyInMenuInfo[0], 1));
#endif
#elif defined(VERSION_US)
        strcpy(str, ccKanjiStrSeparate(partyInMenuInfo[0], 0));
        strcat(str, saveData->GetSpcParam(faceNum)->base.name);
        strcat(str, ccKanjiStrSeparate(partyInMenuInfo[0], 1));
#else
        strcpy(str, saveData->GetSpcParam(faceNum)->base.name);
        strcat(str, ccKanjiStrSeparate(partyInMenuInfo[0], 0));
#endif

        ccMsg->OpenInfo(str, 0, 0, 0, -1, -1);
        menuWindow->InitCursol(1);
        menuWindowPr->InitCursol(1);
        proccess++;
        break;
    case 5:
#ifdef VERSION_JP
        Select(0, 0);
#else
        Select(0, 0, 0);
#endif

        i = OkCancelPush();
        if (i == saveData->assignPADcancel) {
            menuStatus = 3;
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
            ccMsg->Close();
            proccess++;
        }
        else if (i == saveData->assignPADok) {
            menuStatus = 3;
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
            ccMsg->Close();
            if (ml->select == 1) {
                proccess++;
                break;
            }
            panelStatus = 3;
            if (!CanCall(saveData, faceNum)) {
                proccess = 20;
            }
            else if (ccSpcManager.registryNum < 5) {
                proccess = 30;
            }
            else if (ccSpcManager.CheckSpc(faceNum) < 0) {
                proccess = 20;
            }
            else {
                proccess = 30;
            }
        }

        break;
    case 6:

        if (!menuStatus) {
            ml->x = 9;
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
            proccess = 1;
        }
        break;
    case 10:

        if (ccMsg->Check(0)) {
            ccMsg->Close();
            BackMenu();
        }
        break;
    case 20:

        if (!menuStatus) {
            ml->x = 9;
            waitCount = 0;
            OpenInfo2(ccKanjiStrSeparate(partyInMenuInfo[1], 0), ccKanjiStrSeparate(partyInMenuInfo[1], 1));
            proccess++;
        }
        break;
    case 21:
        if (waitCount++ > 40) {
            if (ccSpcManager.registryNum < 5) {
#if defined(VERSION_JP) || defined(VERSION_KR)
                ChangeInfo2(ccKanjiStrSeparate(partyMenuWarn[4], 0), ccKanjiStrSeparate(partyMenuWarn[4], 1));
#else
                ChangeInfo3(ccKanjiStrSeparate(partyMenuWarn[4], 0), ccKanjiStrSeparate(partyMenuWarn[4], 1), ccKanjiStrSeparate(partyMenuWarn[4], 2));
#endif
            }
            else {
#if defined(VERSION_JP) || defined(VERSION_KR)
                ChangeInfo2(ccKanjiStrSeparate(partyMenuWarn[4], 0), ccKanjiStrSeparate(partyMenuWarn[4], 1));
#else
                ChangeInfo3(ccKanjiStrSeparate(partyMenuWarn[4], 0), ccKanjiStrSeparate(partyMenuWarn[4], 1), ccKanjiStrSeparate(partyMenuWarn[4], 2));
#endif
            }

            proccess++;
        }
        break;
    case 22:
        if (ccMsg->Check(0)) {
            ccMsg->Close();
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
            proccess = 1;
        }
        break;
    case 30:

        if (!menuStatus) {
            ml->x = 9;
            temp[0] = 0;
#ifdef VERSION_PAL
            if ((i = ccSpcManager.CheckSpc(faceNum)) >= 0 && ccSpcManager.registry[i].bootParam == 0) {
                temp[0] = -1;
            }
#else
            if ((i = ccSpcManager.CheckSpc(faceNum)) >= 0) {
                if (ccSpcManager.registry[i].bootParam == 0) {
                    temp[0] = -1;
                }
            }
#endif

            OpenInfo2(ccKanjiStrSeparate(partyInMenuInfo[1], 0), ccKanjiStrSeparate(partyInMenuInfo[1], 1));
            waitCount = 0;

            tscb = ccStartThread(ccThPartyAdd, 0x22, 0x1000);
            if (tscb) {
                tscb->SetParam(0, 1);
                tscb->SetParam(1, faceNum);
            }
            proccess++;
        }
        break;
    case 31:
        if (tscb) {
            if (!tscb->param[0]) {
                ccDeleteThread(tscb);
                SetMenuFace(faceNum);
                proccess++;
            }
            if (waitCount < 40) {
                waitCount++;
            }
        }
        else {
            ccMsg->Close();
            BackMenu();
        }
        break;
    case 32:
        if (waitCount == 40) {
            ccMsg->Close();
        }

#ifdef VERSION_JP
        else if (waitCount > 50) {
            if (temp[0] == 0) {
                OpenEvMsg(spcMsgPartyIn1[faceNum], ccGetCharParam(faceNum)->base.name, -30, faceNum * 3);
            }
            else {
                OpenEvMsg(spcMsgPartyIn2[faceNum], ccGetCharParam(faceNum)->base.name, -30, faceNum * 3 + 1);
            }

            proccess++;
        }
#elif defined(VERSION_PAL)
        else if (waitCount > 50) {
            // Not yet in a character slot: first-meeting greeting
            if (temp[0] == 0) {
                if (!saveData->CheckTalkNum(faceNum)) {
                    OpenEvMsg(spcMsgPartyIn10[faceNum], ccGetCharParam(faceNum)->base.name, -30, faceNum * 3);
                }
                else {
                    OpenEvMsg(spcMsgPartyIn11[faceNum], ccGetCharParam(faceNum)->base.name, -30, faceNum * 3);
                }
            }
            else if (!saveData->CheckTalkNum(faceNum)) {
                OpenEvMsg(spcMsgPartyIn20[faceNum], ccGetCharParam(faceNum)->base.name, -30, faceNum * 3 + 1);
            }
            else {
                OpenEvMsg(spcMsgPartyIn21[faceNum], ccGetCharParam(faceNum)->base.name, -30, faceNum * 3 + 1);
            }

            proccess++;
        }
#else
        else if (waitCount > 50) { // Not yet in a character slot: first-meeting greeting
            if (temp[0] == 0) {
#ifdef VERSION_KR
                if (!saveData->CheckTalkNum(faceNum)) {
                    OpenEvMsg(spcMsgPartyIn10[faceNum], ccGetCharParam(faceNum)->base.name, -30, faceNum * 3);
                }
#else
                if (saveData->talkNum[faceNum] == 0) {
                    OpenEvMsg(spcMsgPartyIn10[faceNum], ccGetCharParam(faceNum)->base.name, -30, faceNum * 3);
                }
#endif
                else {
                    OpenEvMsg(spcMsgPartyIn11[faceNum], ccGetCharParam(faceNum)->base.name, -30, faceNum * 3);
                }
            }

#ifdef VERSION_KR
            else if (!saveData->CheckTalkNum(faceNum)) {
                OpenEvMsg(spcMsgPartyIn20[faceNum], ccGetCharParam(faceNum)->base.name, -30, faceNum * 3 + 1);
            }
#else
            else if (saveData->talkNum[faceNum] == 0) {
                OpenEvMsg(spcMsgPartyIn20[faceNum], ccGetCharParam(faceNum)->base.name, -30, faceNum * 3 + 1);
            }
#endif
            else {
                OpenEvMsg(spcMsgPartyIn21[faceNum], ccGetCharParam(faceNum)->base.name, -30, faceNum * 3 + 1);
            }

            proccess++;
        }
#endif
        waitCount++;
        break;
    case 33:
        if (ccMsg->Check(1)) {
            CloseMenu();
        }
        break;
    }
}

void ccMenuCtrl::PartyInMenuDisp()
{
    ccMenuList* ml;
    char str[177];
    int i;
    int cnum;
    int x;
    int y;
    char** strT;
    ccSpcParam* spc;
    ml = &menuList[menu];

    str[0] = 0;
    y = 0;
#if defined(VERSION_KR) || defined(VERSION_PAL)
    for (i = 0; i < 21; i++) {
        if (CanInvite(i)) {
            if (y >= ml->dy) {
                if (y - ml->dy > ml->y) {
                    break;
                }

                ccKanjiStrcat(str, saveData->GetSpcParam(i)->base.name, MENU_TEXT_COLUMNS);
            }
            y++;
        }
    }
#else
    for (i = 0; i < 18; i++) {
        if (CanInvite(i)) {
            if (y >= ml->dy) {
                if (y - ml->dy > ml->y) {
                    break;
                }

                ccKanjiStrcat(str, saveData->GetSpcParam(i)->base.name, MENU_TEXT_COLUMNS);
            }
            y++;
        }
    }
#endif
    menuKanji->Extract(str);

    if ((strT = ccCheckMenuFaceName(faceNum))) {
        menuFace[3]->SetTex(strT[0], strT[1], 1);
    }

    font->SetType(2);
    font->SetColor(22);
    font->SetAlpha(alpha);

    spc = ccGetCharParam(cnum = faceNum);
    x = 220;
    y = 96;
#ifdef VERSION_JP
    FacePanelDisp(x, y, alpha, 3, faceNum, spc->maxHP, spc->maxHP, spc->maxSP, spc->maxSP, 0x80808080);
#else
    FacePanelDisp(x, y, alpha, 3, faceNum, spc->maxHP, spc->maxHP, spc->maxSP, spc->maxSP, 0x80808080, 0);
#endif

    font->SetType(1);
    font->SetColor(7);
    font->SetAlpha(alpha);
    font->ctrl |= 0x10;
    menuWindow->SetType(1);
    menuWindow->SetColor(7);
    menuWindow->SetAlpha(alpha);
    y = 192;
    LevelDisp(x, y, faceNum, 1);
}

#if defined(VERSION_KR) || defined(VERSION_PAL)
#pragma opt_propagation off
#endif

static void ccThPartyAdd(ccTscb* tscb)
{
    int id;
    tscb->mask |= 0x12;

    tscb->name = "PARTY ADD";

    id = tscb->param[1];
    ccPartyManager.AddMember(id);
#ifdef VERSION_JP
    ccSleepNoSleepThread(3);
#else
    ccSleepNoSleepThread(3, 0);
#endif

    tscb->param[0] = 0;
    for (;;) {
        tscb->Breath(1);
    }
}

#if defined(VERSION_KR) || defined(VERSION_PAL)
#pragma opt_propagation reset
#endif

void ccMenuCtrl::PartyOutMenu()
{
    ccMenuList* ml;
    char str[177];
    int i;
    int y;
    int id;
    ml = &menuList[menu];

    switch (proccess) {
    case 0:
        ml->disp = 4;
        if (ccPartyManager.num < 2) {
#ifdef VERSION_PAL
            ccOpenInfoStr(partyMenuWarn[1]);
#else
            OpenInfo2(ccKanjiStrSeparate(partyMenuWarn[1], 0), ccKanjiStrSeparate(partyMenuWarn[1], 1));
#endif
            proccess = 10;
        }
        else {
            ml->index = 0;
            proccess++;
        }
        break;
    case 1:
        panelStatus = 1;
        menuStatus = 1;
        ml->disp = 7;
        ml->select = ml->index;
        ml->y = 0;
        str[0] = 0;
        for (i = 1; i < 3; i++) {
            if (ccPartyManager.memberID[i] != -1) {
                ccKanjiStrcat(str, CharName(ccPartyManager.memberChar[i]), MENU_TEXT_COLUMNS);
                ml->y++;
            }
        }
        menuKanji->Extract(str);
        proccess++;
        break;
    case 2:
#ifdef VERSION_JP
        Select(0, 0);
#else
        Select(0, 0, 0);
#endif

        i = OkCancelPush();
        if (i == saveData->assignPADcancel) {
            panelStatus = 3;
            BackMenu();
        }
        else if (i == saveData->assignPADok) {
            y = 0;
            for (i = 1; i < 3; i++) {
                if (ccPartyManager.memberID[i] != -1) {
                    if (y == ml->select) {
                        ml->page = i;
                    }
                    y++;
                }
            }
            ml->index = ml->select;
            panelStatus = 3;
            menuStatus = 3;
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
            proccess++;
        }
        break;
    case 3:
        if (!menuStatus) {
            proccess++;
        }
        break;
    case 4:
        menuStatus = 1;
        ml->disp = 11;
        ml->x = 6;
        ml->y = 2;
        ml->select = 0;
        SetKanji(menuKanji, dialogDefault);

#ifdef VERSION_JP
        strcpy(str, ccPartyManager.memberChar[ml->page]->base->name);
        strcat(str, ccKanjiStrSeparate(partyOutMenuInfo[0], 0));
#elif defined(VERSION_KR)
        strcpy(str, CharBaseName(ccPartyManager.memberChar[ml->page]));
        strcat(str, ccKanjiStrSeparate(partyOutMenuInfo[0], 0));
#elif defined(VERSION_PAL)
#if LANGUAGE == LANGUAGE_GERMAN
        sprintf(str, "%s aus Gruppe entfernen.", CharBaseName(ccPartyManager.memberChar[ml->page]));
#else
        strcpy(str, ccKanjiStrSeparate(partyOutMenuInfo[0], 0));
        strcat(str, CharBaseName(ccPartyManager.memberChar[ml->page]));
        strcat(str, ccKanjiStrSeparate(partyOutMenuInfo[0], 1));
#endif
#else
        strcpy(str, ccKanjiStrSeparate(partyOutMenuInfo[0], 0));
        strcat(str, ccPartyManager.memberChar[ml->page]->base->name);
        strcat(str, ccKanjiStrSeparate(partyOutMenuInfo[0], 1));
#endif

        ccMsg->OpenInfo(str, 0, 0, 0, -1, -1);
        menuWindow->InitCursol(1);
        menuWindowPr->InitCursol(1);
        proccess++;
        break;
    case 5:
#ifdef VERSION_JP
        Select(0, 0);
#else
        Select(0, 0, 0);
#endif

        i = OkCancelPush();
        if (i == saveData->assignPADcancel) {
            menuStatus = 3;
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
            ccMsg->Close();
            proccess++;
        }
        else if (i == saveData->assignPADok) {
            menuStatus = 3;
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
            ccMsg->Close();
            if (ml->select == 1) {
                proccess++;
            }
            else {
                panelStatus = 3;
                proccess = 20;
            }
        }
        break;
    case 6:
        if (!menuStatus) {
            ml->x = 9;
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
            proccess = 1;
        }
        break;
    case 10:

        if (ccMsg->Check(0)) {
            ccMsg->Close();
            BackMenu();
        }
        break;
    case 20:

        if (!menuStatus) {
            ml->x = 9;
            id = ccPartyManager.GetMemberID(ml->page);
#ifdef VERSION_JP
            OpenEvMsg(spcMsgPartyOut[id], ccGetCharParam(id)->base.name, -30, id * 3 + 2);
#else
#ifdef VERSION_US
            if (saveData->talkNum[id] == 0) {
                OpenEvMsg(spcMsgPartyOut10[id], ccGetCharParam(id)->base.name, -30, id * 3 + 2);
            }
#else
            if (!saveData->CheckTalkNum(id)) {
                OpenEvMsg(spcMsgPartyOut10[id], ccGetCharParam(id)->base.name, -30, id * 3 + 2);
            }
#endif
            else {
                OpenEvMsg(spcMsgPartyOut11[id], ccGetCharParam(id)->base.name, -30, id * 3 + 2);
            }
#endif
            proccess++;
        }
        break;
    case 21:
        if (ccMsg->Check(1)) {
            ccPartyManager.DelMember(ml->page);
            CloseMenu();
        }
        break;
    }
}

void ccMenuCtrl::PartyDisbandMenu()
{
    ccMenuList* ml;
    int i;
    ccChar* cmnd;
    ccCharBaseParam* b;
    ml = &menuList[menu];

    switch (proccess) {
    case 0:
        ml->disp = 4;
        if (ccPartyManager.num < 2) {
#ifdef VERSION_PAL
            ccOpenInfoStr(partyMenuWarn[1]);
#else
            OpenInfo2(ccKanjiStrSeparate(partyMenuWarn[1], 0), ccKanjiStrSeparate(partyMenuWarn[1], 1));
#endif
            proccess = 10;
        }
        else {
            panelStatus = 1;
            ml->disp = 11;
            OpenInfo1(ccKanjiStrSeparate(partyOutMenuInfo[1], 0));
            SetKanji(menuKanji, dialogDefault);
            ml->select = 0;
            waitCount = 0;
            proccess++;
        }
        break;
    case 1:

#ifdef VERSION_JP
        Select(0, 0);
#else
        Select(0, 0, 0);
#endif
        i = OkCancelPush();
        if (i == saveData->assignPADok) {
            ccMsg->Close();
            if (ml->select == 1) {
                panelStatus = 3;
                BackMenu();
            }
            else {
                menuStatus = 3;
                panelStatus = 3;
                menuWindow->InitCursol(1);
                menuWindowPr->InitCursol(1);
                proccess = 20;
            }
        }
        else if (i == saveData->assignPADcancel) {
            ccMsg->Close();
            panelStatus = 3;
            BackMenu();
        }
        break;
    case 10:

        if (ccMsg->Check(0)) {
            ccMsg->Close();
            BackMenu();
        }
        break;
    case 20:

        if (menuStatus == 0) {
            ml->x = 9;
            ml->index = 1;
            proccess++;
        }
        break;
    case 21:
        if (ml->index > 2) {
            CloseMenu();
        }
        else {
            cmnd = ccPartyManager.GetMemberChar(ml->index);
            if (cmnd) {
                b = cmnd->GetBaseParam();
#ifdef VERSION_JP
                OpenEvMsg(spcMsgPartyOut[b->id], b->name, -30, b->id * 3 + 2);
#else
#ifdef VERSION_US
                if (saveData->talkNum[b->id] == 0) {
                    OpenEvMsg(spcMsgPartyOut10[b->id], b->name, -30, b->id * 3 + 2);
                }
#else
                if (!saveData->CheckTalkNum(b->id)) {
                    OpenEvMsg(spcMsgPartyOut10[b->id], b->name, -30, b->id * 3 + 2);
                }
#endif
                else {
                    OpenEvMsg(spcMsgPartyOut11[b->id], b->name, -30, b->id * 3 + 2);
                }
#endif
                proccess++;
            }
            else {
                ml->index++;
            }
        }
        break;
    case 22:
        if (ccMsg->Check(1)) {
            ccPartyManager.DelMember(ml->index);
            ml->index++;
            proccess--;
        }
        break;
    }
}

// Return to town; refused in battle
void ccMenuCtrl::GateoutMenu()
{
    ccMenuList* ml;
    int i;
    ml = &menuList[menu];

    switch (proccess) {
    case 0:
        if (game->inBattle) {
            ml->disp = 4;
#ifdef VERSION_PAL
            ccOpenInfoStr(inBattleMenuWarn);
#else
            OpenInfo1(inBattleMenuWarn);
#endif
            proccess = 10;
        }
        else {
            ml->disp = 11;
            OpenInfo1(gateoutMenuInfo);
            SetKanji(menuKanji, dialogDefault);
            ml->select = 1;
            waitCount = 0;
            proccess++;
        }
        break;
    case 1:

#ifdef VERSION_JP
        Select(0, 0);
#else
        Select(0, 0, 0);
#endif
        i = OkCancelPush();
        if (i == saveData->assignPADok) {
            ccMsg->Close();
            if (ml->select == 1) {
                BackMenu();
            }
            else {
                menuStatus = 3;
                fade = menuFade->EntryFade(20, 0, 0x80000000, 0.0f, 0.0f, LAYER_W, 448.0f);
                menuWindow->InitCursol(1);
                menuWindowPr->InitCursol(1);
                proccess++;
            }
        }
        else if (i == saveData->assignPADcancel) {
            ccMsg->Close();
            BackMenu();
        }
        break;
    case 2:
        if (!menuFade->CheckFade(fade)) {
            CloseMenu();
            i = game->town;
            if (i < 0) {
                i = 0;
            }
            ccSpcManager.DeleteNoPartyMember();
            game->ChangeArea(0, i);
        }
        break;
    case 10:

        if (ccMsg->Check(0)) {
            ccMsg->Close();
            BackMenu();
        }
        break;
    }
}

void ccMenuCtrl::LogoutMenu()
{
    ccMenuList* ml = &menuList[menu];
    int i;
    switch (proccess) {
    case 0:
        ml->disp = 11;
#ifdef VERSION_PAL
        ccOpenInfoStr(logoutMenuInfo);
#else
        OpenInfo1(logoutMenuInfo);
#endif
        SetKanji(menuKanji, dialogDefault);
        ml->select = 1;
        waitCount = 0;
        proccess++;
        break;
    case 1:
#ifdef VERSION_JP
        Select(0, 0);
#else
        Select(0, 0, 0);
#endif
        i = OkCancelPush();
        if (i == saveData->assignPADok) {
            ccMsg->Close();
            if (ml->select == 1) {
                BackMenu();
            }
            else {
                menuStatus = 3;
                fade = menuFade->EntryFade(20, 0, 0x80000000, 0.0f, 0.0f, LAYER_W, 448.0f);
                menuWindow->InitCursol(1);
                menuWindowPr->InitCursol(1);
                proccess++;
            }
        }
        else if (i == saveData->assignPADcancel) {
            ccMsg->Close();
            BackMenu();
        }
        break;
    case 2:
        if (!menuFade->CheckFade(fade)) {
            CloseMenu();
            game->ChangeRequest(4, 7);
        }
        break;
    }
}

// Camera control type; the diagram loads on its own thread
void ccMenuCtrl::ControllerMenu()
{
    ccMenuList* ml;
    ccStream* ccs;
    char* str;
    int i;
    ml = &menuList[menu];

    switch (proccess) {
    case 0:
        exceptionDisp = 0;
        menuStatus = 3;
        SetKanji(menuKanji, ctrlMenuStr);
        ml->select = saveData->camType;
        ml->index = ml->select;
        proccess++;
        break;
    case 1:

        tscb = ccStartThread(ccThControllerMenu, 0x22, 0x800);
        tscb->SetParam(0, 1);
        for (;;) {
            if (!tscb->param[0]) {
                ccDeleteThread(tscb);
                break;
            }
            Disp();
            ccBreathThread(1);
        }

        ccs = ccStream::GetCCSAdrs("xcontrol");
        menuMask->SetTex("xcontrol", "TEX_xcontrol", 1);

        menuStatus = 1;
        exceptionDisp = 1;

        str = ctrlMenuHelp[ml->index];
        ChangeInfo2(ccKanjiStrSeparate(str, 0), ccKanjiStrSeparate(str, 1));
        ccMsg->SetDispPos(39.0f, 444.0f);

        proccess++;
        break;
    case 2:
#ifdef VERSION_JP
        Select(0, 0);
#else
        Select(0, 0, 0);
#endif

        i = OkCancelPush();
        if (i == saveData->assignPADcancel) {
            ccMsg->Close();
            menuStatus = 3;
            proccess++;
        }
        else if (i == saveData->assignPADok) {
            char* str;
            ml->index = ml->select;
            SetCamType(saveData, ml->select);
            setCameraCtrlType(ml->select);

            str = ctrlMenuHelp[ml->index];
            ChangeInfo2(ccKanjiStrSeparate(str, 0), ccKanjiStrSeparate(str, 1));
            ccMsg->SetDispPos(39.0f, 444.0f);
        }
        break;
    case 3:
        if (!menuStatus) {
            exceptionDisp = 0;
            Disp();
            ccBreathThread(1);
            Disp();
            ccBreathThread(1);
            ccFileListDeleteOne(&flContMenu);
            BackMenu();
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

void ccMenuCtrl::ControllerMenuDisp()
{
    ccMenuList* ml = &menuList[menu];
    int sn;
    float x;
    float y;
    int i;
#ifdef VERSION_PAL
    slong dx;
    slong dy;
#endif
    menuWindow->SetColor(7);
    menuWindow->SetAlpha(alpha);
#ifdef VERSION_US
#pragma stale_hascall(1)
#endif

    x = 39.0f;
    y = 56.0f;
    menuWindow->SetPos(x, y);
    menuWindow->DispSquare(ml->x, ml->y, TitleOf(ml));

    menuKanji->SetClm(MENU_TEXT_COLUMNS, 0, 0, 1);
    y += 16.0f;
    for (i = 0; i < ml->y; i++) {
        if (ml->select == i) {
            sn = ml->select;
            menuWindow->DispSelectCursol(x, y + i * 20, ml->x, sn, alpha, 3);
        } // ml->index is the current layout
        if (ml->index == i) {
            menuKanji->SetColor(6);
        }
        else {
            menuKanji->SetColor(7);
        }
        menuKanji->SetAlpha(kanjiAlpha);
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
    menuWindow->MakePacket(0x11, 1);
    settingKanji[0]->SetPos(16.0f + x, y);
    settingKanji[0]->MakePacket(0, 1);

    y += 20.0f;
    menuWindow->SetPos(x, y);
    menuWindow->MakePacket(0x12, 1);
    settingKanji[0]->SetPos(16.0f + x, y);
    settingKanji[0]->MakePacket(1, 1);

    y += 20.0f;
    menuWindow->SetPos(x, y);
    menuWindow->MakePacket(0x10, 1);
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
    if (saveData->camType == 2 || saveData->camType == 3) {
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
    switch (saveData->camType) {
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
    switch (saveData->camType) {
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
    switch (saveData->camType) {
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
    switch (saveData->camType) {
    case 0:
    case 1:
#ifdef VERSION_PAL
        settingKanji[2]->SetPos(20.0f + (-20.0f + (32.0f + x)), y);
#else
        settingKanji[2]->SetPos(46.0f + x, y);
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
    switch (saveData->camType) {
    case 0:
    case 1:
        settingKanji[2]->MakePacket(4, 1);
        break;
    case 2:
    case 3:
        settingKanji[2]->MakePacket(1, 1);
        break;
    }

    // Flags 0x40 and 0x20 flip the camera button arrows.

    menuWindow->SetType(1);
    switch (saveData->camType) {
    case 0:
        x = 165.0f;
        y = 60.0f;
#ifdef VERSION_PAL
        x += 10.0f;
        y += 6.0f;
#endif
        menuWindow->OnCtrl(0x20);
        menuWindow->SetPos(x, y);
        menuWindow->MakePacket(0xE, 1);
#ifdef VERSION_PAL
        menuWindow->SetPos(x, 16.0f + y);
#else
        menuWindow->SetPos(165.0f, 76.0f);
#endif
        menuWindow->MakePacket(0x20, 1);
        menuWindow->OffCtrl(0x20);

        x = 355.0f;
        y = 60.0f;
#ifdef VERSION_PAL
        x += -40.0f;
        y += 6.0f;
#endif
        menuWindow->SetPos(x, y);
        menuWindow->MakePacket(0xE, 1);
#ifdef VERSION_PAL
        menuWindow->SetPos(x, 16.0f + y);
#else
        menuWindow->SetPos(355.0f, 76.0f);
#endif
        menuWindow->MakePacket(0x20, 1);
        break;
    case 1:
        x = 165.0f;
        y = 56.0f;
#ifdef VERSION_PAL
        x += 10.0f;
        y += 6.0f;
#endif
        menuWindow->OnCtrl(0x40);
        menuWindow->OnCtrl(0x20);
        menuWindow->SetPos(x, y);
        menuWindow->MakePacket(0x20, 1);
#ifdef VERSION_PAL
        menuWindow->SetPos(x, 16.0f + y);
#else
        menuWindow->SetPos(165.0f, 72.0f);
#endif
        menuWindow->MakePacket(0xE, 1);
        menuWindow->OffCtrl(0x20);

        x = 355.0f;
        y = 56.0f;
#ifdef VERSION_PAL
        x += -40.0f;
        y += 6.0f;
#endif
        menuWindow->SetPos(x, y);
        menuWindow->MakePacket(0x20, 1);
#ifdef VERSION_PAL
        menuWindow->SetPos(x, 16.0f + y);
#else
        menuWindow->SetPos(355.0f, 72.0f);
#endif
        menuWindow->MakePacket(0xE, 1);
        menuWindow->OffCtrl(0x40);
        break;
    case 2:
        x = 345.0f;
        y = 290.0f;
#ifdef VERSION_PAL
        x += 12.0f;
        y += 22.0f;
#endif
        menuWindow->OnCtrl(0x20);
        menuWindow->SetPos(x, y);
        menuWindow->MakePacket(0xE, 1);
#ifdef VERSION_PAL
        menuWindow->SetPos(x, 16.0f + y);
#else
        menuWindow->SetPos(345.0f, 306.0f);
#endif
        menuWindow->MakePacket(0x20, 1);
        menuWindow->OffCtrl(0x20);

        x = 375.0f;
        y = 290.0f;
#ifdef VERSION_PAL
        x += 12.0f;
        y += 22.0f;
#endif
        menuWindow->SetPos(x, y);
        menuWindow->MakePacket(0xE, 1);
#ifdef VERSION_PAL
        menuWindow->SetPos(x, 16.0f + y);
#else
        menuWindow->SetPos(375.0f, 306.0f);
#endif
        menuWindow->MakePacket(0x20, 1);
        break;
    case 3:
        x = 345.0f;
        y = 286.0f;
#ifdef VERSION_PAL
        x += 12.0f;
        y += 22.0f;
#endif
        menuWindow->OnCtrl(0x40);
        menuWindow->OnCtrl(0x20);
        menuWindow->SetPos(x, y);
        menuWindow->MakePacket(0x20, 1);
#ifdef VERSION_PAL
        menuWindow->SetPos(x, 16.0f + y);
#else
        menuWindow->SetPos(345.0f, 302.0f);
#endif
        menuWindow->MakePacket(0xE, 1);
        menuWindow->OffCtrl(0x20);

        x = 375.0f;
        y = 286.0f;
#ifdef VERSION_PAL
        x += 12.0f;
        y += 22.0f;
#endif
        menuWindow->SetPos(x, y);
        menuWindow->MakePacket(0x20, 1);
#ifdef VERSION_PAL
        menuWindow->SetPos(x, 16.0f + y);
#else
        menuWindow->SetPos(375.0f, 302.0f);
#endif
        menuWindow->MakePacket(0xE, 1);
        menuWindow->OffCtrl(0x40);
        break;
    }
}

void ccMenuCtrl::VibrationMenu()
{
    ccMenuList* ml;
    char* str;
    int i;
    ml = &menuList[menu];

    switch (proccess) {
    case 0:
        SetKanji(menuKanji, dialogOnOff);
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
    case 1:

#ifdef VERSION_JP
        Select(0, 0);
#else
        Select(0, 0, 0);
#endif
        i = OkCancelPush();
        if (i == saveData->assignPADcancel) {
            ccMsg->Close();
            BackMenu();
        }
        else if (i == saveData->assignPADok) {
            if (ml->select == 0) {
#if defined(VERSION_JP) || defined(VERSION_KR)
                ccPad::actuaterSw = saveData->vibration = 1;
#else
                saveData->vibration = 1;
                ccPad::actuaterSw = 1;
#endif
                ccSys->pad[0].SetActuater(1, 160, 200);
                str = ccKanjiStrSeparate(vibrationMenuInfo[0], 0);
            }
            else {
#if defined(VERSION_JP) || defined(VERSION_KR)
                ccPad::actuaterSw = saveData->vibration = 0;
#else
                saveData->vibration = 0;
                ccPad::actuaterSw = 0;
#endif
                str = ccKanjiStrSeparate(vibrationMenuInfo[1], 0);
            }
            ccMsg->ChangeInfo(str, 0, 0, 0, -1, -1);
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
        }
        break;
    }
}

void ccMenuCtrl::VibrationMenuDisp()
{
    ccMenuList* ml;
    int n0;
    int n1;
    int n2;
    int i;
    ml = &menuList[menu];
    n0 = 214;
    n1 = 264;
    n2 = ml->x;
#ifdef VERSION_US
#pragma stale_hascall(1)
#endif

    menuWindow->SetPos(200.0f, 248.0f);
    menuWindow->DispSquare(ml->x, ml->y, 0);

    menuKanji->SetClm(MENU_TEXT_COLUMNS, 0, 0, 1);
    for (i = 0; i < ml->y; i++) {
        if (ml->select == i) {
            menuWindow->DispSelectCursol(200.0f, i * 20 + n1, n2, ml->select, alpha, 3);
        } // Colour 6 marks the current setting
        if (i == 0) {
            if (saveData->vibration) {
                menuKanji->SetColor(6);
            }
            else {
                menuKanji->SetColor(7);
            }
        }
        else if (!saveData->vibration) {
            menuKanji->SetColor(6);
        }
        else {
            menuKanji->SetColor(7);
        }
        menuKanji->SetAlpha(kanjiAlpha);
        menuKanji->SetPos(n0, i * 20 + n1);
        menuKanji->MakePacket(i, 1);
    }
}

// sx/sy hold the screen offset biased by (48, 16)
void ccMenuCtrl::ScreenMenu()
{
    ccMenuList* ml;
    int i;
    ml = &menuList[menu];

    switch (proccess) {
    case 0:
        bgStatus = 1;
        ml->sx = saveData->screenX + 48;
        ml->sy = saveData->screenY + 16;
        exceptionDisp = 1;
        waitCount = 0;
        proccess++;
        break;
    case 1:
        waitCount++;
        waitCount %= 30;

        SelectXY(0, 96, 0, 32, 3, 3, 1);
        ccSys->SetDisplayOffset(ml->sx - 48, ml->sy - 16);
        SaveScreenOffset(saveData, ml->sx - 48, ml->sy - 16);

        i = CancelPush();
        if (i == saveData->assignPADcancel) {
            BackMenu();
        }
        break;
    }
}

void ccMenuCtrl::ScreenMenuDisp()
{
    ccMenuList* ml = &menuList[menu];
    int a;
    float x;
    float y;
    menuWindow->SetType(1);
    menuWindow->SetColor(7);
    menuWindow->SetAlpha(alpha);
    menuWindow->SetPos(200.0f, 188.0f);
    menuWindow->DispSquare(6, 2, 0);
    font->SetColor(7);
    font->SetType(1);
    font->ctrl |= 0x10;
    font->SetAlpha(alpha);
    font->SetPos(216.0f, 204.0f);
    font->MakePacketStr((char*)"X :", 0);
    font->MakeSignedNum(3, ml->sx / 3 - 16);
    font->SetPos(216.0f, 224.0f);
    font->MakePacketStr((char*)"Y :", 0);
    font->MakeSignedNum(3, ml->sy - 16);

    menuWindowA->SetColor(10);
    a = waitCount;
    if (a > 15) {
        a = 30 - a;
    }
    a = a * 128 / 15;
    a += 16;
    if (alpha < a) {
        a = alpha;
    }
    menuWindowA->SetAlpha(a);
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

// Volumes: 0..32 in temp[], 0..256 saved; temp[3] is output 0..1
void ccMenuCtrl::SoundMenu()
{
    ccMenuList* ml = &menuList[menu];
    int sel;
    int m;
    switch (proccess) {
    case 0:
        exceptionDisp = 1;
        ml->y = 4;
        temp[0] = saveData->mainVol * 32 / 256;
        temp[1] = saveData->bgmVol * 32 / 256;
        temp[2] = saveData->seVol * 32 / 256;
        temp[3] = saveData->output;
        proccess++;
        break;
    case 1:
#ifdef VERSION_JP
        Select(0, 0);
#else
        Select(0, 0, 0);
#endif
        sel = 0;
        if (ccSys->pad[0].repeat & 0x8000) {
            if (temp[ml->select] > 0) {
                temp[ml->select]--;
                if (temp[ml->select] < 0) {
                    temp[ml->select] = 0;
                }
                ccSeOn(17);
                sel++;
            }
            else {
                temp[ml->select] = 0;
            }
        }
        else if (ccSys->pad[0].repeat & 0x2000) {
            m = 0;
            switch (ml->select) {
            case 0:
                m = 32;
                break;
            case 1:
                m = 32;
                break;
            case 2:
                m = 32;
                break;
            case 3:
                m = 1;
                break;
            }
            if (temp[ml->select] < m) {
                temp[ml->select]++;
                ccSeOn(17);
                sel++;
            }
            else {
                temp[ml->select] = m;
            }
        }

        int i = CancelPush();
        if (i == saveData->assignPADcancel) {
            BackMenu();
        }

        if (sel) {
            saveData->mainVol = temp[0] * 256 / 32;
            saveData->bgmVol = temp[1] * 256 / 32;
            saveData->seVol = temp[2] * 256 / 32;
            saveData->output = temp[3];
            saveData->SetSoundEnv();
        }
        break;
    }
}

void ccMenuCtrl::SoundMenuDisp()
{
    ccMenuList* ml;
    float n0;
    float n1;
    ml = &menuList[menu];

    menuWindow->SetType(1);
    menuWindow->SetColor(7);
    menuWindow->SetAlpha(alpha);

    n0 = 152.0f;
    n1 = 96.0f;

    menuWindow->SetPos(n0, n1);
    menuWindow->DispSquare(12, 10, TitleOf(ml));
    n0 += 14.0f;

    menuKanji->Extract(soundMenuStr);
    menuKanji->SetClm(MENU_TEXT_COLUMNS, 0, 0, 1);
    menuKanji->SetColor(7);
    menuKanji->SetAlpha(alpha);

    n1 += 20.0f;
    menuWindow->SetPos(12.0f + n0, 16.0f + n1);
    menuWindow->DispSlideBar(8, temp[0], 32);

    menuKanji->SetPos(n0, n1);
    if (ml->select == 0) {
        menuWindow->DispSelectCursol(n0 - 14.0f, n1, 12, ml->select, alpha, 3);
    }
    menuKanji->MakePacket(0, 1);

    n1 += 50.0f;
    menuWindow->SetPos(12.0f + n0, 16.0f + n1);
    menuWindow->DispSlideBar(8, temp[1], 32);

    menuKanji->SetPos(n0, n1);
    if (ml->select == 1) {
        menuWindow->DispSelectCursol(n0 - 14.0f, n1, 12, ml->select, alpha, 3);
    }
    menuKanji->MakePacket(1, 1);

    n1 += 50.0f;
    menuWindow->SetPos(12.0f + n0, 16.0f + n1);
    menuWindow->DispSlideBar(8, temp[2], 32);

    menuKanji->SetPos(n0, n1);
    if (ml->select == 2) {
        menuWindow->DispSelectCursol(n0 - 14.0f, n1, 12, ml->select, alpha, 3);
    }
    menuKanji->MakePacket(2, 1);

    n1 += 48.0f;
    menuKanji->SetPos(n0, n1);

    menuKanji->SetColor(7);

    menuKanji->SetAlpha(alpha);
    menuKanji->MakePacket(3, 1);

    if (saveData->output == 0) {
        menuKanji->SetColor(6);
        if (ml->select == 3) {
            menuWindow->DispSelectCursol(12.0f + n0 - 14.0f, 16.0f + n1, 4, ml->select + saveData->output, alpha, 3);
        }
    }
    else {
        menuKanji->SetColor(7);
    }
    menuKanji->SetAlpha(alpha);
    menuKanji->SetPos(12.0f + n0, 16.0f + n1);
    menuKanji->MakePacket(4, 1);
    if (saveData->output == 1) {
        menuKanji->SetColor(6);
        if (ml->select == 3) {
            menuWindow->DispSelectCursol(72.0f + (12.0f + n0) - 14.0f, 16.0f + n1, 4, ml->select + saveData->output, alpha, 3);
        }
    }
    else {
        menuKanji->SetColor(7);
    }
    menuKanji->SetAlpha(alpha);
    menuKanji->SetPos(72.0f + (12.0f + n0), 16.0f + n1);
    menuKanji->MakePacket(5, 1);
}

// Returns to the title after two confirmations
void ccMenuCtrl::ResetMenu()
{
    ccMenuList* ml = &menuList[menu];

    int i;
    switch (proccess) {
    case 0:
        bgStatus = 1;
        SetKanji(menuKanji, dialogDefault);
        ml->select = 1;
        waitCount = 0;
#ifdef VERSION_PAL
        ccOpenInfoStr(resetMenuInfo[0]);
#else
        OpenInfo1(resetMenuInfo[0]);
#endif
        proccess++;
        break;

    case 1:
#ifdef VERSION_JP
        Select(0, 0);
#else
        Select(0, 0, 0);
#endif
        i = OkCancelPush();
        if (i == saveData->assignPADok) {
            ccMsg->Close();
            if (ml->select == 1) {
                BackMenu();
            }
            else {
                menuStatus = 3;
                proccess++;
            }
        }
        else if (i == saveData->assignPADcancel) {
            ccMsg->Close();
            BackMenu();
        }
        break;

    case 2:
        if (menuStatus == 0) {
            menuStatus = 1;
            OpenInfo2(ccKanjiStrSeparate(resetMenuInfo[1], 0), ccKanjiStrSeparate(resetMenuInfo[1], 1));
            ml->select = 1;
            waitCount = 0;
            proccess++;
        }
        break;

    case 3:
#ifdef VERSION_JP
        Select(0, 0);
#else
        Select(0, 0, 0);
#endif
        i = OkCancelPush();
        if (i == saveData->assignPADok) {
            ccMsg->Close();
            if (ml->select == 1) {
                BackMenu();
            }
            else {
                game->ChangeRequest(1, 7);
                proccess++;
            }
        }
        else if (i == saveData->assignPADcancel) {
            ccMsg->Close();
            BackMenu();
        }
        break;
    }
}

void ccMenuCtrl::DataDrainDemoMenu()
{
    ccMenuList* ml;
    ml = &menuList[menu];

    switch (proccess) {
    case 0: {
#ifndef VERSION_JP
        int r;
#endif
        SetKanji(menuKanji, dialogOnOff);
        ml->select = saveData->drainDemo ? 0 : 1;
        ml->x = 6;
        ml->y = 2;

#ifdef VERSION_JP
        char* str;
        if (saveData->drainDemo) {
            str = ccKanjiStrSeparate(datadrainDemoMenuInfo[0], 0);
        }
        else {
            str = ccKanjiStrSeparate(datadrainDemoMenuInfo[1], 0);
        }
        OpenInfo1(str);
#elif defined(VERSION_KR)
        r = 0;
        if (!saveData->drainDemo) {
            r = 1;
        }
        OpenInfo1(ccKanjiStrSeparate(datadrainDemoMenuInfo[r], 0));
#elif defined(VERSION_PAL)
        r = 0;
        if (!saveData->drainDemo) {
            r = 1;
        }
        ccOpenInfoStr(datadrainDemoMenuInfo[r]);
#else
        r = 0;
        if (!saveData->drainDemo) {
            r = 1;
        }
        OpenInfo2(ccKanjiStrSeparate(datadrainDemoMenuInfo[r], 0), ccKanjiStrSeparate(datadrainDemoMenuInfo[r], 1));
#endif

        exceptionDisp = 1;
        proccess++;
    }
    case 1: {
        int i;
#ifdef VERSION_JP
        Select(0, 0);
#else
        Select(0, 0, 0);
#endif
        i = OkCancelPush();
        if (i == saveData->assignPADcancel) {
            ccMsg->Close();
            BackMenu();
        }
        else if (i == saveData->assignPADok) {
#ifdef VERSION_JP
            char* str;
#elif defined(VERSION_US)
            int r;

            r = 0;
#else
            int r;
#endif
            if (ml->select == 0) {
                saveData->drainDemo = 1;
#ifdef VERSION_JP
                str = ccKanjiStrSeparate(datadrainDemoMenuInfo[0], 0);
#elif defined(VERSION_KR) || defined(VERSION_PAL)
                r = 0;
#endif
            }
            else {
                saveData->drainDemo = 0;
#ifdef VERSION_JP
                str = ccKanjiStrSeparate(datadrainDemoMenuInfo[1], 0);
#else
                r = 1;
#endif
            }

#ifdef VERSION_JP
            ChangeInfo2(str, 0);
#elif defined(VERSION_KR)
            ChangeInfo2(ccKanjiStrSeparate(datadrainDemoMenuInfo[r], 0), 0);
#elif defined(VERSION_PAL)
            ccChangeInfoStr(datadrainDemoMenuInfo[r]);
#else
            ChangeInfo2(ccKanjiStrSeparate(datadrainDemoMenuInfo[r], 0), ccKanjiStrSeparate(datadrainDemoMenuInfo[r], 1));
#endif

            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
        }
        break;
    }
    }
}

void ccMenuCtrl::DataDrainDemoMenuDisp()
{
    ccMenuList* ml;
    int n0;
    int n1;
    int n2;
    int i;
    ml = &menuList[menu];
    n0 = 214;
    n1 = 264;
    n2 = ml->x;
#ifdef VERSION_US
#pragma stale_hascall(1)
#endif

    menuWindow->SetPos(200.0f, 248.0f);
    menuWindow->DispSquare(ml->x, ml->y, 0);

    menuKanji->SetClm(MENU_TEXT_COLUMNS, 0, 0, 1);
    for (i = 0; i < ml->y; i++) {
        if (ml->select == i) {
            menuWindow->DispSelectCursol(200.0f, i * 20 + n1, n2, ml->select, alpha, 3);
        } // Colour 6 marks the current setting
        if (i == 0) {
            if (saveData->drainDemo) {
                menuKanji->SetColor(6);
            }
            else {
                menuKanji->SetColor(7);
            }
        }
        else if (!saveData->drainDemo) {
            menuKanji->SetColor(6);
        }
        else {
            menuKanji->SetColor(7);
        }
        menuKanji->SetAlpha(kanjiAlpha);
        menuKanji->SetPos(n0, i * 20 + n1);
        menuKanji->MakePacket(i, 1);
    }
}

#ifndef VERSION_JP
void ccMenuCtrl::VoiceMenu()
{
    ccMenuList* ml = &menuList[menu];
    char* str;
    int i;
    switch (proccess) {
    case 0:
        SetKanji(menuKanji, dialogVoice);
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

    case 1:
        Select(0, 0, 0);
        i = OkCancelPush();
        if (i == saveData->assignPADcancel) {
            ccMsg->Close();
            BackMenu();
        }
        else if (i == saveData->assignPADok) {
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
            menuWindowPr->InitCursol(1);
        }
        break;
    }
}

void ccMenuCtrl::VoiceMenuDisp()
{
    ccMenuList* ml;
    int n0;
    int n1;
    int n2;
    int i;
    ml = &menuList[menu];
    n0 = 214;
    n1 = 264;
    n2 = ml->x;
#ifdef VERSION_US
#pragma stale_hascall(1)
#endif

    menuWindow->SetPos(200.0f, 248.0f);
    menuWindow->DispSquare(ml->x, ml->y, 0);

    menuKanji->SetClm(MENU_TEXT_COLUMNS, 0, 0, 1);
    for (i = 0; i < ml->y; i++) {
        if (ml->select == i) {
            menuWindow->DispSelectCursol(200.0f, i * 20 + n1, n2, ml->select, alpha, 3);
        } // Colour 6 marks the current setting
        if (i == 0) {
            if (saveData->voice == 1) {
                menuKanji->SetColor(6);
            }
            else {
                menuKanji->SetColor(7);
            }
        }
        else if (!saveData->voice) {
            menuKanji->SetColor(6);
        }
        else {
            menuKanji->SetColor(7);
        }
        menuKanji->SetAlpha(kanjiAlpha);
        menuKanji->SetPos(n0, i * 20 + n1);
        menuKanji->MakePacket(i, 1);
    }
}

void ccMenuCtrl::StrwinMenu()
{
    ccMenuList* ml = &menuList[menu];
    char* str;
    int i;
    switch (proccess) {
    case 0:
        SetKanji(menuKanji, dialogOnOff);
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

    case 1:
        Select(0, 0, 0);
        i = OkCancelPush();
        if (i == saveData->assignPADcancel) {
            ccMsg->Close();
            BackMenu();
        }
        else if (i == saveData->assignPADok) {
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
            menuWindowPr->InitCursol(1);
        }
        break;
    }
}

void ccMenuCtrl::StrwinMenuDisp()
{
    ccMenuList* ml;
    int n0;
    int n1;
    int n2;
    int i;
    ml = &menuList[menu];
    n0 = 214;
    n1 = 264;
    n2 = ml->x;
#ifdef VERSION_US
#pragma stale_hascall(1)
#endif

    menuWindow->SetPos(200.0f, 248.0f);
    menuWindow->DispSquare(ml->x, ml->y, 0);

    menuKanji->SetClm(MENU_TEXT_COLUMNS, 0, 0, 1);
    for (i = 0; i < ml->y; i++) {
        if (ml->select == i) {
            menuWindow->DispSelectCursol(200.0f, i * 20 + n1, n2, ml->select, alpha, 3);
        } // Colour 6 marks the current setting
        if (i == 0) {
            if (saveData->strWinMode) {
                menuKanji->SetColor(6);
            }
            else {
                menuKanji->SetColor(7);
            }
        }
        else if (!saveData->strWinMode) {
            menuKanji->SetColor(6);
        }
        else {
            menuKanji->SetColor(7);
        }
        menuKanji->SetAlpha(kanjiAlpha);
        menuKanji->SetPos(n0, i * 20 + n1);
        menuKanji->MakePacket(i, 1);
    }
}
#endif

// Player-character talk; the first opens their trade record
void ccMenuCtrl::SpcMenu()
{
    ccMenuList* ml;
    ccCharBaseParam* base;
    ccEvMsgData** msgp;
    ccEvMsgData* msg;
    int i;
    ml = &menuList[menu];

    switch (proccess) {
    case 0:
        cmndTargetFix = 1;
        if (ccCheckTarget(cmndTarget) == 0) {
            CloseMenu();
            break;
        }
        ExtractListNames(this);
        if (firstTime) {
            base = cmndTarget->GetBaseParam();
            if (base->msg) {
                cmndTarget->EntryAffect(plw.pw, 14, 0, 0, 0);
                msgp = (ccEvMsgData**)base->msg;
#ifdef VERSION_JP
                msg = msgp[saveData->CheckTalkNum(base->id)];
                OpenEvMsg(msg, cmndTarget->base->name, -31, base->id * 2);
#elif defined(VERSION_US)
                msg = msgp[saveData->talkNum[base->id]];
                OpenEvMsg(msg, cmndTarget->base->name, -31, base->id * 2);
#else
                msg = msgp[saveData->CheckTalkNum(base->id)];
                OpenEvMsg(msg, CharBaseName(cmndTarget), -31, base->id * 2);
#endif
            }
            ml->select = 0;

#if defined(VERSION_KR) || defined(VERSION_PAL)
            if (saveData->CheckTradeCount(CharBaseType(cmndTarget), CharBaseIdNoCSE(cmndTarget)) < 0) {
                saveData->AddTradeCount(CharBaseType(cmndTarget), CharBaseIdNoCSE(cmndTarget));
            }
#else
            if (CheckTradeCount(cmndTarget->base->type, cmndTarget->base->id) < 0) {
                AddTradeCount(cmndTarget->base->type, cmndTarget->base->id);
            }
#endif
        }

        talkNum = 1;
        proccess++;
        break;
    case 1:
#ifdef VERSION_JP
        Select(0, 0);
#else
        Select(0, 0, 0);
#endif

        if (!ccCheckTarget(cmndTarget)) {
            CloseMenu();
            ccMsg->Close();
            break;
        }
        if (game->inBattle) {
            cmndTarget->EntryAffect(plw.pw, 0, 0, 0, 0);
            CloseMenu();
            ccMsg->Close();
            break;
        }
        i = OkCancelPush();
        if (i == saveData->assignPADcancel) {
            ccEvVoiceStop();
            if (ccCheckTarget(cmndTarget)) {
                cmndTarget->EntryAffect(plw.pw, 0, 0, 0, 0);
            }

            CloseMenu();
            ccMsg->Close();
        }
        else if (i == saveData->assignPADok) {
            ccEvVoiceStop();

            if (ml->select) {
                ccChangeCmndTarget(0);
            }
            ChangeMenu();
            ccMsg->Close();
        }
        break;
    }
}

// Town PCs 66..79 trade. Others only chat.
void ccMenuCtrl::PcMenu()
{
    ccMenuList* ml;
    int tf;
    ccCharBaseParam* base;
    ccEvMsgData** msgp;
    ccEvMsgData* msg;
#ifndef VERSION_JP
    int i;
#endif
    ml = &menuList[menu];

    switch (proccess) {
    case 0:
        cmndTargetFix = 1;
        if (ccCheckTarget(cmndTarget) == 0) {
            CloseMenu();
            break;
        }
        ExtractListNames(this);
        tf = 0;
        base = cmndTarget->GetBaseParam();
        if (firstTime) {
            if (base->msg) {
                cmndTarget->EntryAffect(plw.pw, 14, 0, 0, 0);
                msg = (ccEvMsgData*)base->msg;

                if (base->id >= 66 && base->id < 80) {
                    msgp = (ccEvMsgData**)msg;
                    msg = msgp[0];
                    tf = 1;
#ifndef VERSION_JP
                    talkTradeFlag = 0;
#endif
                }

#ifdef VERSION_JP
                else if (base->id >= 30 && base->id < 66) {
                    msgp = (ccEvMsgData**)msg;
                    msg = msgp[0];
                    talkNum = 0;
                    ml->y = 2;
                }
#elif defined(VERSION_US)
                else if (base->id >= 30 && base->id < 66) {
                    talkNum = rand() % 3;
                    talkLoopCnt = 0;
                    msgp = (ccEvMsgData**)msg;
                    msg = msgp[0];
                    ml->y = 2;
                }
#else
                else if ((base->id >= 30 && base->id <= 65) || base->id == 181 || base->id == 180 || base->id == 182 || base->id == 183 || base->id == 121
                         || base->id == 120) {
                    talkNum = rand() % 3;
                    talkLoopCnt = 0;
                    msgp = (ccEvMsgData**)msg;
                    msg = msgp[0];
                    ml->y = 2;
                }
#endif
                else {
                    talkNum = 1;
                    ml->y = 1;
                }

#if defined(VERSION_KR) || defined(VERSION_PAL)
                OpenTalk(msg, CharBaseName(cmndTarget));
#else
                OpenTalk(msg, cmndTarget->base->name);
#endif
            }
            ml->select = 0;

#if defined(VERSION_KR) || defined(VERSION_PAL)
            if (CheckTradeCount(CharBaseType(cmndTarget), CharBaseIdNoCSE(cmndTarget)) < 0) {
                AddTradeCount(CharBaseType(cmndTarget), CharBaseIdNoCSE(cmndTarget));
            }
#else
            if (CheckTradeCount(cmndTarget->base->type, cmndTarget->base->id) < 0) {
                AddTradeCount(cmndTarget->base->type, cmndTarget->base->id);
            }
#endif
        }

#ifdef VERSION_JP
        if (tf) {
            int r;
            int i;

            talkNum = -1;
            r = rand() % 3;
            for (i = 0; i < 3; i++) {
                if (TpcTradeSW(saveData, base->id - 66, r)) {
                    talkNum = r;
                    break;
                }
                r++;
                if (r > 2) {
                    r = 0;
                }
            }
            ml->y = 2;
        }
#else
        i = base->id;
        if (i >= 66 && i < 80) {
            if (tf) {
                tf = rand() % 3;
            }
            else {
                tf = talkNum;
                if (tf < 0) {
                    tf = 0;
                }
                if (tf > 2) {
                    tf = 2;
                }
            }
            talkNum = -1;

            for (i = 0; i < 3; i++) {
                if (TpcTradeSW(saveData, base->id - 66, tf)) {
                    talkNum = tf;
                    break;
                }
                tf++;
                if (tf > 2) {
                    tf = 0;
                }
            }
            ml->y = 2;
        }
#endif
        proccess++;
        break;
    case 1: {
        int i;
#ifdef VERSION_JP
        Select(0, 0);
#else
        Select(0, 0, 0);
#endif

        if (!ccCheckTarget(cmndTarget) || game->inBattle) {
            CloseMenu();
            ccMsg->Close();
            break;
        }
        i = OkCancelPush();
        if (i == saveData->assignPADcancel) {
            if (ccCheckTarget(cmndTarget)) {
                cmndTarget->EntryAffect(plw.pw, 0, 0, 0, 0);
            }
            CloseMenu();
            ccMsg->Close();
        }
        else if (i == saveData->assignPADok) {
            if (ml->select) {
                ccChangeCmndTarget(0);
            }
            ChangeMenu();
            ccMsg->Close();
        }
        break;
    }
    }
}

// Closes on talk end, lost target, or battle
void ccMenuCtrl::NpcMenu()
{
    ccCharBaseParam* base;
    ccEvMsgData* msg;
    switch (proccess) {
    case 0:
        if (ccCheckTarget(cmndTarget)) {
            base = cmndTarget->GetBaseParam();
            if (base->msg) {
                cmndTarget->EntryAffect(plw.pw, 15, 0, 0, 0);
                msg = (ccEvMsgData*)base->msg;
#if defined(VERSION_KR) || defined(VERSION_PAL)
                OpenTalk(msg, CharBaseName(cmndTarget));
#else
                OpenTalk(msg, cmndTarget->base->name);
#endif
            }
            else {
                CloseMenu();
            }
        }
        else {
            CloseMenu();
        }
        proccess++;
        break;
    case 1:
        if (!ccCheckTarget(cmndTarget) || game->inBattle) {
            CloseMenu();
            ccMsg->Close();
        }

        else if (ccMsg->Check(1)) {
            CloseMenu();
        }
        break;
    }
}

void ccMenuCtrl::VenderMenu()
{
    ccMenuList* ml;
    ccCharBaseParam* base;
    ccEvMsgData** msgp;
    ccEvMsgData* msg;
    int i;
    ml = &menuList[menu];

    switch (proccess) {
    case 0:
        cmndTargetFix = 1;
        if (ccCheckTarget(cmndTarget) == 0) {
            CloseMenu();
            break;
        }
        ExtractListNames(this);
        if (firstTime) {
            base = cmndTarget->GetBaseParam();
            if (base->msg) {
                cmndTarget->EntryAffect(plw.pw, 14, 0, 0, 0);
                msgp = (ccEvMsgData**)base->msg;
#if defined(VERSION_KR) || defined(VERSION_PAL)
                msg = msgp[game->GetServer()];
                OpenTalk(msg, CharBaseName(cmndTarget));
#else
                msg = msgp[game->server];
                OpenTalk(msg, cmndTarget->base->name);
#endif
            }
            ml->select = 0;
        }
        talkNum = 1;
        mapStatus = 3;
        SetMerchantCamera();
        proccess++;
        break;
    case 1:
#ifdef VERSION_JP
        Select(0, 0);
#else
        Select(0, 0, 0);
#endif

        if (!cmndTarget) {
            changeCamera(1);
            mapStatus = 1;
            CloseMenu();
            ccMsg->Close();
        }
        i = OkCancelPush();
        if (i == saveData->assignPADcancel) {
            if (ccCheckTarget(cmndTarget)) {
                cmndTarget->EntryAffect(plw.pw, 0, 0, 0, 0);
            }
            changeCamera(1);
            mapStatus = 1;
            CloseMenu();
            ccMsg->Close();
        }
        else if (i == saveData->assignPADok) {
            if (ml->select) {
                if (!still) {
                    ccSleepAllThread();
                    StillOn();
                }

                ml->index = TypeOf(cmndTarget);
                ccChangeCmndTarget(0);
            }
            ChangeMenu();
            ccMsg->Close();
        }
        break;
    }
}

void ccMenuCtrl::RecorderMenu()
{
    ccMenuList* ml;
    ccCharBaseParam* base;
    ccEvMsgData** msgp;
    ccEvMsgData* msg;
    int i;
    ml = &menuList[menu];

    switch (proccess) {
    case 0:
        cmndTargetFix = 1;
        if (ccCheckTarget(cmndTarget) == 0) {
            CloseMenu();
            break;
        }
        ExtractListNames(this);
        if (firstTime) {
            base = cmndTarget->GetBaseParam();
            if (base->msg) {
                cmndTarget->EntryAffect(plw.pw, 14, 0, 0, 0);
                msgp = (ccEvMsgData**)base->msg;
#if defined(VERSION_KR) || defined(VERSION_PAL)
                msg = msgp[game->GetServer()];
                OpenTalk(msg, CharBaseName(cmndTarget));
#else
                msg = msgp[game->server];
                OpenTalk(msg, cmndTarget->base->name);
#endif
            }
            ml->select = 0;
        }
        talkNum = 1;
        mapStatus = 3;
        SetMerchantCamera();
        proccess++;
        break;
    case 1:
#ifdef VERSION_JP
        Select(0, 0);
#else
        Select(0, 0, 0);
#endif

        if (!cmndTarget) {
            changeCamera(1);
            mapStatus = 1;
            CloseMenu();
            ccMsg->Close();
        }
        i = OkCancelPush();
        if (i == saveData->assignPADcancel) {
            if (ccCheckTarget(cmndTarget)) {
                cmndTarget->EntryAffect(plw.pw, 0, 0, 0, 0);
            }
            changeCamera(1);
            mapStatus = 1;
            CloseMenu();
            ccMsg->Close();
        }
        else if (i == saveData->assignPADok) {
            if (ml->select) {
                if (!still) {
                    ccSleepAllThread();
                    StillOn();
                }
                ccChangeCmndTarget(0);
            }
            ChangeMenu();
            ccMsg->Close();
        }
        break;
    }
}

void ccMenuCtrl::FairyshopMenu()
{
    ccMenuList* ml;
    ccCharBaseParam* base;
    ccEvMsgData** msgp;
    ccEvMsgData* msg;
    int i;
    ml = &menuList[menu];

    switch (proccess) {
    case 0:
        cmndTargetFix = 1;
        if (ccCheckTarget(cmndTarget) == 0) {
            CloseMenu();
            break;
        }
        ExtractListNames(this);
        if (firstTime) {
            base = cmndTarget->GetBaseParam();
            if (base->msg) {
                cmndTarget->EntryAffect(plw.pw, 14, 0, 0, 0);
                msgp = (ccEvMsgData**)base->msg;
#if defined(VERSION_KR) || defined(VERSION_PAL)
                msg = msgp[game->GetServer()];
                OpenTalk(msg, CharBaseName(cmndTarget));
#else
                msg = msgp[game->server];
                OpenTalk(msg, cmndTarget->base->name);
#endif
            }
            ml->select = 0;
        }
        talkNum = 1;
        mapStatus = 3;
        SetMerchantCamera();
        proccess++;
        break;
    case 1:
#ifdef VERSION_JP
        Select(0, 0);
#else
        Select(0, 0, 0);
#endif

        if (!cmndTarget) {
            changeCamera(1);
            mapStatus = 1;
            CloseMenu();
            ccMsg->Close();
        }
        i = OkCancelPush();
        if (i == saveData->assignPADcancel) {
            if (ccCheckTarget(cmndTarget)) {
                cmndTarget->EntryAffect(plw.pw, 0, 0, 0, 0);
            }
            changeCamera(1);
            mapStatus = 1;
            CloseMenu();
            ccMsg->Close();
        }
        else if (i == saveData->assignPADok) {
            if (ml->select) {
                if (!still) {
                    ccSleepAllThread();
                    StillOn();
                }
                ccChangeCmndTarget(0);
            }
            ChangeMenu();
            ccMsg->Close();
        }
        break;
    }
}

// Grunty breeder: trade or one of three lessons
void ccMenuCtrl::BreederMenu()
{
    ccMenuList* ml;
    char str[177];
    short* dt;
    ccCharBaseParam* base;
    ccEvMsgData** msg;
    int i;
    ml = &menuList[menu];

    switch (proccess) {
    case 0:
        cmndTargetFix = 1;
        if (ccCheckTarget(cmndTarget) == 0) {
            CloseMenu();
            break;
        }
        str[0] = 0;
        dt = ml->data;
#if defined(VERSION_US) || defined(VERSION_JP)
        ccKanjiStrcat(str, NextListName(dt), MENU_TEXT_COLUMNS);
        ccKanjiStrcat(str, ccKanjiStrSeparate(breederMenuStr, 0), MENU_TEXT_COLUMNS);
        ccKanjiStrcat(str, ccKanjiStrSeparate(breederMenuStr, 1), MENU_TEXT_COLUMNS);
        ccKanjiStrcat(str, ccKanjiStrSeparate(breederMenuStr, 2), MENU_TEXT_COLUMNS);
#else
        ccKanjiStrcat(str, NextListName(dt), MENU_TEXT_COLUMNS);
        // With the Flag Race open the breeder offers its entry and records
        if (pgRaceAdult < 3 || saveData->mailList[324] < 3) {
            ccKanjiStrcat(str, ccKanjiStrSeparate(breederMenuStr, 0), MENU_TEXT_COLUMNS);
            ccKanjiStrcat(str, ccKanjiStrSeparate(breederMenuStr, 1), MENU_TEXT_COLUMNS);
            ccKanjiStrcat(str, ccKanjiStrSeparate(breederMenuStr, 2), MENU_TEXT_COLUMNS);
            ml->y = 4;
        }
        else {
            ccKanjiStrcat(str, ccKanjiStrSeparate(breederMenuStr, 3), MENU_TEXT_COLUMNS);
            ccKanjiStrcat(str, ccKanjiStrSeparate(breederMenuStr, 4), MENU_TEXT_COLUMNS);
            ml->y = 3;
        }
#endif
        menuKanji->Extract(str);
        if (firstTime) {
            base = cmndTarget->GetBaseParam();
            if (base->msg) {
                cmndTarget->EntryAffect(plw.pw, 14, 0, 0, 0);
                msg = (ccEvMsgData**)base->msg;
#if defined(VERSION_KR) || defined(VERSION_PAL)
                OpenTalk(msg[game->server], CharBaseName(cmndTarget));
#else
                OpenTalk(msg[game->server], cmndTarget->base->name);
#endif
            }
            ml->select = 0;
        }

        if (saveData->GetItemNum(0, 15, 49) <= 0) {
            talkNum = 1;
        }
        else {
            talkNum = 3;
        }
        mapStatus = 3;
        SetMerchantCamera();
        proccess++;
        break;
    case 1:
#ifdef VERSION_JP
        Select(0, 0);
#else
        Select(0, 0, 0);
#endif

        if (!cmndTarget) {
            changeCamera(1);
            mapStatus = 1;
            CloseMenu();
            ccMsg->Close();
        }
        i = OkCancelPush();
        if (i == saveData->assignPADcancel) {
            if (ccCheckTarget(cmndTarget)) {
                cmndTarget->EntryAffect(plw.pw, 0, 0, 0, 0);
            }
            changeCamera(1);
            mapStatus = 1;
            CloseMenu();
            ccMsg->Close();
        }
        else if (i == saveData->assignPADok) {
#ifdef VERSION_JP
            if (ml->select != 0) {
                menuStatus = 3;
                proccess++;
            }
#elif defined(VERSION_US)
            if (ml->select) {
                menuStatus = 3;
                proccess++;
            }
#else
            if (ml->select != 0) {
                if (pgRaceAdult < 3 || saveData->mailList[324] < 3) {
                    menuStatus = 3;
                    proccess++;
                }
                else if (ml->select == 1) {
                    ChangeMenu(88);
                    ccMsg->Close();
                }
                else {
                    ChangeMenu(89);
                    ccMsg->Close();
                }
            }
#endif
            else {
                ChangeMenu();
                ccMsg->Close();
            }
        }
        break;
    case 2:
        if (ccCheckTarget(cmndTarget)) {
            cmndTarget->EntryAffect(plw.pw, 15, 0, 0, 0);
#ifdef VERSION_JP
            OpenTalk(breedTeachMsgTbl[ml->select - 1], cmndTarget->base->name);
#elif defined(VERSION_US)
            if (game->town == 1) {
                OpenTalk(breedTeachMsgTbl[ml->select - 1], cmndTarget->base->name);
            }
            else {
                OpenTalk(breedTeachMsgTbl2[ml->select - 1], cmndTarget->base->name);
            }
#else
            if (game->town == 1) {
                OpenTalk(breedTeachMsgTbl[ml->select - 1], CharBaseName(cmndTarget));
            }
            else {
                OpenTalk(breedTeachMsgTbl2[ml->select - 1], CharBaseName(cmndTarget));
            }
#endif
        }
        else {
            changeCamera(1);
            mapStatus = 1;
            CloseMenu();
            ccMsg->Close();
        }
        proccess++;
        break;
    case 3:
        if (ccMsg->Check(1)) {
            menuStatus = 1;
            proccess = 0;
            firstTime = 0;
        }
        break;
    }
}

// A full stack loses the item; no free slot offers a swap
void ccMenuCtrl::GetItemMenu()
{
    ccMenuList* ml;
    ccMenuList* mlPrev;
    ccItemList* il;
    char str[2][51];
    char* imp;
    int num;

    ml = &menuList[menu];
    mlPrev = &menuList[ml->prev];

    switch (proccess) {
    case 0:
        ml->disp = 4;
        menuStatus = 0;

#if defined(VERSION_JP) || defined(VERSION_KR)
        strcpy(str[0], "#G");
#else
        strcpy(str[0], ccKanjiStrSeparate(getItemMenuStr, 0));
        strcat(str[0], "#G");
#endif
        strcat(str[0], ccGetItemName(itemNum >> 16, itemNum & 0xFFFF));
#ifdef VERSION_PAL
        strcat(str[0], LOCALIZED("#W!", "#W !", "#W!", "#W!", "#W!"));
#elif defined(VERSION_US)
        strcat(str[0], "#W!");
#else
        strcat(str[0], ccKanjiStrSeparate(getItemMenuStr, 0));
#endif

        if ((itemNum >> 16) != 15) {
            ccMsg->OpenInfo(str[0], 0, 0, 0, -1, -1);
        }
        else {
            ccMsg->OpenInfo(str[0], ccKanjiStrSeparate(getItemMenuStr, 8), 0, 0, -1, -1);
        }

#ifdef VERSION_JP
        ccSeOn(73);
#else
        ccSeOn(74);
#endif
        waitCount = 0;
        proccess++;
        break;
    case 1:
#ifdef VERSION_JP
        if (waitCount++ > 15) {
            proccess++;
        }
#else
        if (waitCount++ > 5) {
            proccess++;
        }
#endif
        break;
    case 2:
        if (ccMsg->Check(0)) {
            waitCount = 0;
            proccess++;
        }
        break;
    case 3:
        if ((itemNum >> 16) == 15) {
            imp = saveData->GetImpItemList();
            if (imp[itemNum & 0xFFFF] >= 99) {
                proccess = 10;
                break;
            }
        }
        else {
            num = saveData->GetItemNum(0, itemNum >> 16, itemNum & 0xFFFF);
            if (num >= 99) {
                proccess = 10;
                break;
            }
            if (num <= 0 && saveData->GetItemSlot(0) < 0) {
                proccess = 20;
                break;
            }
        }

        saveData->AddItem(0, itemNum >> 16, itemNum & 0xFFFF, 1);
        ccMsg->Close();
        waitCount = 0;
        proccess++;
        break;
    case 4:
#ifdef VERSION_JP
        if (ml->prev == 65) {
            if (waitCount++ > 6) {
                BackMenu();
            }
        }
#else
        if (ml->prev == 67) {
            if (waitCount++ > 6) {
                BackMenu();
            }
        }
#endif
        else {
            CloseMenu();
#ifdef VERSION_JP
            if (ml->prev == 82) {
                panelStatus = 3;
            }
#else
            if (ml->prev == 84) {
                panelStatus = 3;
            }
#endif
            if (ml->prev == -1) {
                panelStatus = 3;
            }
            if (forbid) {
                panelStatus = 3;
            }
        }
        break;
    case 10:

#if defined(VERSION_JP) || defined(VERSION_KR)
        strcpy(str[0], "#G");
        strcat(str[0], ccGetItemName(itemNum >> 16, itemNum & 0xFFFF));
        strcat(str[0], ccKanjiStrSeparate(getItemMenuStr, 1));
#else
        strcpy(str[0], ccKanjiStrSeparate(getItemMenuStr, 1));
        strcat(str[0], "#G");
        strcat(str[0], ccGetItemName(itemNum >> 16, itemNum & 0xFFFF));
        strcat(str[0], "#W.");
#endif

        ccMsg->ChangeInfo(str[0], 0, 0, 0, -1, -1);
        waitCount = 0;
        menuWindow->InitCursol(0);
        menuWindowPr->InitCursol(0);
        proccess++;
        break;
    case 11:
#ifdef VERSION_JP
        if (waitCount++ > 10) {
            proccess++;
        }
#else
        if (waitCount++ > 5) {
            proccess++;
        }
#endif
        break;
    case 12:
        if (ccMsg->Check(0)) {
#ifdef VERSION_PAL
#if LANGUAGE == LANGUAGE_GERMAN
            sprintf(str[0], "#G%s#W wurde aufgegeben.", ccGetItemName(itemNum >> 16, itemNum & 0xFFFF));
#else
            strcpy(str[0], ccKanjiStrSeparate(getItemMenuStr, 4));
            strcat(str[0], "#G");
            strcat(str[0], ccGetItemName(itemNum >> 16, itemNum & 0xFFFF));
            strcat(str[0], "#W.");
#endif
#elif defined(VERSION_US)
            strcpy(str[0], ccKanjiStrSeparate(getItemMenuStr, 4));
            strcat(str[0], "#G");
            strcat(str[0], ccGetItemName(itemNum >> 16, itemNum & 0xFFFF));
            strcat(str[0], "#W.");
#else
            strcpy(str[0], "#G");
            strcat(str[0], ccGetItemName(itemNum >> 16, itemNum & 0xFFFF));
            strcat(str[0], ccKanjiStrSeparate(getItemMenuStr, 4));
#endif

            ccMsg->ChangeInfo(str[0], 0, 0, 0, -1, -1);
            waitCount = 0;
            proccess++;
        }
        break;
    case 13:
#ifdef VERSION_JP
        if (waitCount++ > 10) {
            proccess++;
        }
#else
        if (waitCount++ > 5) {
            proccess++;
        }
#endif
        break;
    case 14:
        if (ccMsg->Check(0)) {
            ccMsg->Close();
            waitCount = 0;
            proccess++;
        }
        break;
    case 15:
#ifdef VERSION_JP
        if (ml->prev == 65) {
            if (waitCount++ > 6) {
                BackMenu();
            }
        }
#else
        if (ml->prev == 67) {
            if (waitCount++ > 6) {
                BackMenu();
            }
        }
#endif
        else {
            CloseMenu();
            if (ml->prev == -1) {
                panelStatus = 3;
            }
            if (forbid) {
                panelStatus = 3;
            }
        }
        break;
    case 20:

        menuStatus = 1;
        ml->disp = 11;
        ml->select = 0;
        SetKanji(menuKanji, dialogDefault);

        ChangeInfo2(ccKanjiStrSeparate(getItemMenuStr, 2), ccKanjiStrSeparate(getItemMenuStr, 3));
        menuWindow->InitCursol(0);
        menuWindowPr->InitCursol(0);
        proccess++;
        break;
    case 21:

#ifdef VERSION_JP
        Select(0, 0);
#else
        Select(0, 0, 0);
#endif

        if (OkPush()) {
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
            menuStatus = 3;
            if (ml->select == 1) {
                proccess++;
            }
            else {
                ccMsg->Close();
                trapNum = itemNum;
#ifdef VERSION_JP
                ChangeMenu(28);
#else
                ChangeMenu(30);
#endif
            }
        }
        break;
    case 22:

#ifdef VERSION_PAL
#if LANGUAGE == LANGUAGE_GERMAN
        sprintf(str[0], "#G%s#W wurde aufgegeben.", ccGetItemName(itemNum >> 16, itemNum & 0xFFFF));
#else
        strcpy(str[0], ccKanjiStrSeparate(getItemMenuStr, 4));
        strcat(str[0], "#G");
        strcat(str[0], ccGetItemName(itemNum >> 16, itemNum & 0xFFFF));
        strcat(str[0], "#W.");
#endif
#elif defined(VERSION_US)
        strcpy(str[0], ccKanjiStrSeparate(getItemMenuStr, 4));
        strcat(str[0], "#G");
        strcat(str[0], ccGetItemName(itemNum >> 16, itemNum & 0xFFFF));
        strcat(str[0], "#W.");
#else
        strcpy(str[0], "#G");
        strcat(str[0], ccGetItemName(itemNum >> 16, itemNum & 0xFFFF));
        strcat(str[0], ccKanjiStrSeparate(getItemMenuStr, 4));
#endif

        ccMsg->ChangeInfo(str[0], 0, 0, 0, -1, -1);
        waitCount = 0;
        proccess++;
        break;
    case 23:
#ifdef VERSION_JP
        if (waitCount++ > 10) {
            proccess++;
        }
#else
        if (waitCount++ > 5) {
            proccess++;
        }
#endif
        break;
    case 24:
        if (ccMsg->Check(0)) {
            ccMsg->Close();
            waitCount = 0;
            proccess++;
        }
        break;
    case 25:
#ifdef VERSION_JP
        if (ml->prev == 65) {
            if (waitCount++ > 6) {
                BackMenu();
            }
        }
#else
        if (ml->prev == 67) {
            if (waitCount++ > 6) {
                BackMenu();
            }
        }
#endif
        else {
            CloseMenu();
            if (ml->prev == -1) {
                panelStatus = 3;
            }
            if (forbid) {
                panelStatus = 3;
            }
        }
        break;
    }
}

#ifdef VERSION_JP
inline void ccMenuCtrl::SelectAreaItem()
{
    int* il;
    EVENTAREA_INFO* info;
    WORDPARAM* wp;

    if (itemNum < 0) {
        if (game->field) {
            info = worldman->GetEventAreaInfo();
            il = areaItemList[game->server * 7 + 6];
            il += info->item;
        }
        else {
            wp = worldman->wordparam;
            il = areaItemList[game->server * 7 + worldman->GetFieldAttrb()];
            il += (wp->areaLevel - 1) * 25 + 10;
            il += wp->itemOfs;
        }
        il += game->floor + 1;
        il += ccSys->count % 5;
        itemNum = *il;
    }
}
#else
// item < 0 rolls from the table that type selects
int ccMenuCtrl::AreaItem(int in, int ltype)
{
    int ofs;
    int* il;
    EVENTAREA_INFO* info;
    WORDPARAM* wp;
    ofs = 0;

    if (in < 0) {
        switch (ltype) {
        case 0:
            il = ItemBoxList[AreaListIndex(game->server)];
            break;
        case 1:
            il = DangerItemBoxList[AreaListIndex(game->server)];
            break;
        case 2:
            il = SukaItemBoxList[game->server];
            break;
        case 3:
        default:
            il = areaItemList[AreaListIndex(game->server)];
            break;
        case 4:
            il = idolItemList[AreaListIndex(game->server)];
            break;
        case 5:
            il = idolSubItemList[game->server];
            break;
        }

        if (game->field) {
            info = worldman->GetEventAreaInfo();
            ofs += info->item;
        }
        else {
            wp = worldman->wordparam;
            ofs += (wp->areaLevel - 1) * 25 + 10;
            ofs += wp->itemOfs;
        }
        ofs += game->floor + 1;
        ofs += rand() % 5;
        if (ofs > 129) {
            ofs = 129;
        }
        il += ofs;
        in = *il;
    }

    return in;
}
#endif

// Bag full: discard a stack to take the item in trapNum
void ccMenuCtrl::ReplaceItemMenu()
{
    ccMenuList* ml;
    ccMenuList* mlPrev;
    ccItemList itlist[40];
    ccItemList* il;
    char str[2][51];
    int i;
    int x;
    ccMsgData m;
    ml = &menuList[menu];
    mlPrev = &menuList[ml->prev];

    switch (proccess) {
    case 0:
        exceptionDisp = 1;
        ml->pageNum = 5;

        if (ml->page >= ml->pageNum) {
            ml->page = ml->pageNum - 1;
        }
        if (ml->page < 0) {
            ml->page = 0;
        }
        SetItemList(0, ml->page, itlist, 1);
        proccess++;
        break;
    case 1:

        x = ml->page;
        SelectScr(ml->pageNum, 0, 0);
        if (x != ml->page) {
            kanjiAlpha = -24;
        }

        SetItemList(0, ml->page, itlist, 1);
        il = &itlist[ml->select];

        if (ccSys->pad[0].push & 0x10) {
            if (il->category >= 0 && il->category < 10) {
                ccSeOn(18);
                itemNum = (il->category << 16) | il->id;
#ifdef VERSION_JP
                ChangeMenu(62);
#else
                ChangeMenu(64);
#endif
                break;
            }
        }
        i = OkCancelPush();
        if (i == saveData->assignPADcancel) {
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
            menuStatus = 3;
            proccess = 10;
            break;
        }
        if (i == saveData->assignPADok) {
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);

            if (il->category >= 0) {
                menuStatus = 3;
                proccess++;
#ifndef VERSION_JP
                break;
#endif
            }

#ifdef VERSION_JP
            break;
#endif
        }

        m.emode = 0x100;
        SetItemHelp(&m, il->category, il->id);
        ccMsg->DispMsg(&m, 0);
        break;
    case 2:

        if (menuStatus == 0) {
#ifndef VERSION_JP
            SetItemList(0, ml->page, itlist, 0);
            il = &itlist[ml->select];

#ifdef VERSION_KR
            strcpy(str[0], "#G");
            strcat(str[0], ccGetItemName(il->category, il->id));
            strcat(str[0], ccKanjiStrSeparate(getItemMenuStr, 5));

            strcpy(str[1], "#G");
            strcat(str[1], ccGetItemName(trapNum >> 16, trapNum & 0xFFFF));
            strcat(str[1], ccKanjiStrSeparate(getItemMenuStr, 10));
#elif defined(VERSION_PAL)
#if LANGUAGE == LANGUAGE_GERMAN
            sprintf(str[0], "#G%s#W wegwerfen und", ccGetItemName(il->category, il->id));
            sprintf(str[1], "#G%s#W einpacken", ccGetItemName(trapNum >> 16, trapNum & 0xFFFF));
#else
            strcpy(str[0], ccKanjiStrSeparate(getItemMenuStr, 11));
            strcat(str[0], "#G");
            strcat(str[0], ccGetItemName(il->category, il->id));
            strcpy(str[1], ccKanjiStrSeparate(getItemMenuStr, 12));
            strcat(str[1], "#G");
            strcat(str[1], ccGetItemName(trapNum >> 16, trapNum & 0xFFFF));
            strcat(str[1], "#W?");
#endif
#else
            strcpy(str[0], ccKanjiStrSeparate(getItemMenuStr, 11));
            strcat(str[0], "#G");
            strcat(str[0], ccGetItemName(il->category, il->id));
            strcpy(str[1], ccKanjiStrSeparate(getItemMenuStr, 12));
            strcat(str[1], "#G");
            strcat(str[1], ccGetItemName(trapNum >> 16, trapNum & 0xFFFF));
            strcat(str[1], "#W?");
#endif

            ccMsg->OpenInfo(str[0], str[1], 0, 0, -1, -1);
            menuWindow->InitCursol(0);
            menuWindowPr->InitCursol(0);

            exceptionDisp = 0;
            menuStatus = 1;
            ml->disp = 11;
            ml->sx = ml->x;
            ml->sy = ml->y;
            waitCount = ml->select;
            ml->select = 0;
            ml->x = 6;
            ml->y = 2;
            SetKanji(menuKanji, dialogDefault);
#endif

            proccess++;
        }
        break;
    case 3:
#ifdef VERSION_JP
        SetItemList(0, ml->page, itlist, 0);
        il = &itlist[ml->select];

        strcpy(str[0], "#G");
        strcat(str[0], ccGetItemName(il->category, il->id));
        strcat(str[0], ccKanjiStrSeparate(getItemMenuStr, 5));

        strcpy(str[1], "#G");
        strcat(str[1], ccGetItemName(trapNum >> 16, trapNum & 0xFFFF));
        strcat(str[1], ccKanjiStrSeparate(getItemMenuStr, 0));

        ccMsg->OpenInfo(str[0], str[1], 0, 0, -1, -1);
        waitCount = 0;
        proccess++;
#else
        Select(0, 0, 0);

        i = OkCancelPush();
        if (i == saveData->assignPADok && ml->select == 0) {
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
            menuStatus = 3;
            ccMsg->Close();
            proccess++;
        }
        else if ((i == saveData->assignPADok && ml->select == 1) || i == saveData->assignPADcancel) {
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
            menuStatus = 3;
            ccMsg->Close();
            proccess = 100;
        }
#endif
        break;
    case 4:

#ifdef VERSION_JP
        if (waitCount++ > 10) {
            proccess++;
        }
#else
        if (menuStatus == 0) {
            ml->disp = 4;
            ml->select = waitCount;
            ml->x = ml->sx;
            ml->y = ml->sy;

            SetItemList(0, ml->page, itlist, 0);
            il = &itlist[ml->select];

#ifdef VERSION_KR
            strcpy(str[0], "#G");
            strcat(str[0], ccGetItemName(il->category, il->id));
            strcat(str[0], ccKanjiStrSeparate(getItemMenuStr, 5));

            strcpy(str[1], "#G");
            strcat(str[1], ccGetItemName(trapNum >> 16, trapNum & 0xFFFF));
            strcat(str[1], ccKanjiStrSeparate(getItemMenuStr, 0));
#elif defined(VERSION_PAL)
#if LANGUAGE == LANGUAGE_GERMAN
            sprintf(str[0], "#G%s#W wurde weggeworfen. ", ccGetItemName(il->category, il->id));
            sprintf(str[1], "Du hast jetzt #G%s#W", ccGetItemName(trapNum >> 16, trapNum & 0xFFFF));
#else
            strcpy(str[0], ccKanjiStrSeparate(getItemMenuStr, 5));
            strcat(str[0], "#G");
            strcat(str[0], ccGetItemName(il->category, il->id));

            strcpy(str[1], ccKanjiStrSeparate(getItemMenuStr, 9));
            strcat(str[1], "#G");
            strcat(str[1], ccGetItemName(trapNum >> 16, trapNum & 0xFFFF));
            strcat(str[1], LOCALIZED("#W!", "#W !", "#W!", "#W!", "#W!"));
#endif
#else
            strcpy(str[0], ccKanjiStrSeparate(getItemMenuStr, 5));
            strcat(str[0], "#G");
            strcat(str[0], ccGetItemName(il->category, il->id));

            strcpy(str[1], ccKanjiStrSeparate(getItemMenuStr, 9));
            strcat(str[1], "#G");
            strcat(str[1], ccGetItemName(trapNum >> 16, trapNum & 0xFFFF));
            strcat(str[1], "#W!");
#endif

            ccMsg->OpenInfo(str[0], str[1], 0, 0, -1, -1);
            waitCount = 0;
            proccess++;
        }
#endif
        break;
    case 5:
#ifndef VERSION_JP
        if (waitCount++ > 8) {
            proccess++;
        }
        break;
    case 6:
#endif
        if (ccMsg->Check(0)) {
            ccMsg->Close();
#ifdef VERSION_JP
            if (mlPrev->prev == 65) {
                ChangeMenu(65);
            }
            else {
                CloseMenu();
                if (mlPrev->prev == -1) {
                    panelStatus = 3;
                }
            }
            SetItemList(0, ml->page, itlist, 0);
            il = &itlist[ml->select];
            saveData->DelItem(0, il->category, il->id, 99);
            saveData->AddItem(0, trapNum >> 16, trapNum & 0xFFFF, 1);
#else
            waitCount = 0;
            proccess++;
#endif
        }
        break;
#ifndef VERSION_JP
    case 7:
        if (waitCount++ > 8) {
            if (mlPrev->prev == 67) {
                ChangeMenu(67);
            }
            else {
                CloseMenu();
                if (mlPrev->prev == -1) {
                    panelStatus = 3;
                }
            }
            SetItemList(0, ml->page, itlist, 0);
            il = &itlist[ml->select];
            saveData->DelItem(0, il->category, il->id, 99);
            saveData->AddItem(0, trapNum >> 16, trapNum & 0xFFFF, 1);
        }
        break;
    case 100:

        if (menuStatus == 0) {
            menuStatus = 1;
            ml->disp = 4;
            ml->select = waitCount;
            ml->x = ml->sx;
            ml->y = ml->sy;
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
            proccess = 0;
        }
        break;
#endif
    case 10:

#ifdef VERSION_JP
        strcpy(str[0], "#G");
        strcat(str[0], ccGetItemName(trapNum >> 16, trapNum & 0xFFFF));
        strcat(str[0], ccKanjiStrSeparate(getItemMenuStr, 4));

        ccMsg->ChangeInfo(str[0], 0, 0, 0, -1, -1);
        waitCount = 0;
        proccess++;
#else
        if (menuStatus == 0) {
            SetItemList(0, ml->page, itlist, 0);

#ifdef VERSION_KR
            strcpy(str[0], "#G");
            strcat(str[0], ccGetItemName(trapNum >> 16, trapNum & 0xFFFF));
            strcat(str[0], ccKanjiStrSeparate(getItemMenuStr, 9));
#elif defined(VERSION_PAL)
#if LANGUAGE == LANGUAGE_GERMAN
            sprintf(str[0], "#G%s#W aufgeben", ccGetItemName(trapNum >> 16, trapNum & 0xFFFF));
#else
            strcpy(str[0], ccKanjiStrSeparate(getItemMenuStr, 10));
            strcat(str[0], "#G");
            strcat(str[0], ccGetItemName(trapNum >> 16, trapNum & 0xFFFF));
            strcat(str[0], "#W?");
#endif
#else
            strcpy(str[0], ccKanjiStrSeparate(getItemMenuStr, 10));
            strcat(str[0], "#G");
            strcat(str[0], ccGetItemName(trapNum >> 16, trapNum & 0xFFFF));
            strcat(str[0], "#W?");
#endif

            ccMsg->OpenInfo(str[0], 0, 0, 0, -1, -1);
            menuWindow->InitCursol(0);
            menuWindowPr->InitCursol(0);

            exceptionDisp = 0;
            menuStatus = 1;
            ml->disp = 11;
            ml->sx = ml->x;
            ml->sy = ml->y;
            waitCount = ml->select;
            ml->select = 0;
            ml->x = 6;
            ml->y = 2;
            SetKanji(menuKanji, dialogDefault);

            proccess++;
        }
#endif
        break;
    case 11:
#ifdef VERSION_JP
        if (waitCount++ > 10) {
            proccess++;
        }
#else
        Select(0, 0, 0);

        i = OkCancelPush();
        if (i == saveData->assignPADok && ml->select == 0) {
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
            menuStatus = 3;
            ccMsg->Close();
            proccess++;
        }
        else if ((i == saveData->assignPADok && ml->select == 1) || i == saveData->assignPADcancel) {
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
            menuStatus = 3;
            ccMsg->Close();
            proccess = 100;
        }
#endif
        break;
    case 12:

#ifndef VERSION_JP
        if (menuStatus == 0) {
            ml->disp = 4;
            ml->select = waitCount;
            ml->x = ml->sx;
            ml->y = ml->sy;

#ifdef VERSION_KR
            strcpy(str[0], "#G");
            strcat(str[0], ccGetItemName(trapNum >> 16, trapNum & 0xFFFF));
            strcat(str[0], ccKanjiStrSeparate(getItemMenuStr, 4));
#elif defined(VERSION_PAL)
#if LANGUAGE == LANGUAGE_GERMAN
            sprintf(str[0], "#G%s#W wurde aufgegeben.", ccGetItemName(itemNum >> 16, itemNum & 0xFFFF));
#else
            strcpy(str[0], ccKanjiStrSeparate(getItemMenuStr, 4));
            strcat(str[0], "#G");
            strcat(str[0], ccGetItemName(trapNum >> 16, trapNum & 0xFFFF));
            strcat(str[0], "#W.");
#endif
#else
            strcpy(str[0], ccKanjiStrSeparate(getItemMenuStr, 4));
            strcat(str[0], "#G");
            strcat(str[0], ccGetItemName(trapNum >> 16, trapNum & 0xFFFF));
            strcat(str[0], "#W.");
#endif

            ccMsg->ChangeInfo(str[0], 0, 0, 0, -1, -1);
            waitCount = 0;
            proccess++;
        }
        break;
    case 13:
        if (waitCount++ > 8) {
            proccess++;
        }
        break;
    case 14:
#endif
        if (ccMsg->Check(0)) {
            ccMsg->Close();
#ifdef VERSION_JP
            if (mlPrev->prev == 65) {
                ChangeMenu(65);
            }
            else {
                CloseMenu();
                if (mlPrev->prev == -1) {
                    panelStatus = 3;
                }
            }
#else
            waitCount = 0;
            proccess++;
#endif
        }

#ifndef VERSION_JP
        break;
    case 15:
        if (waitCount++ > 8) {
            if (mlPrev->prev == 67) {
                ChangeMenu(67);
            }
            else {
                CloseMenu();
                if (mlPrev->prev == -1) {
                    panelStatus = 3;
                }
            }
            proccess++;
        }
#endif
        break;
    }
}

// temp[0] picks the party member; Triangle opens equipment details
void ccMenuCtrl::ItemStatusMenu()
{
    ccMenuList* ml;
    ccItemList itlist[40];
    int y;
    ccChar* cmnd;
    int i;
    int x;
    ccItemList* il;
    ml = &menuList[menu];

    y = 0;
    cmnd = 0;
    for (i = 0; i < 3; i++) {
        if ((cmnd = ccPartyManager.GetMemberChar(i))) {
            if (y == temp[0]) {
                break;
            }
            y++;
        }
    }

    switch (proccess) {
    case 0:
        if (!cmnd) {
            BackMenu();
            break;
        }
        exceptionDisp = 1;
        bgStatus = 1;
        ml->pageNum = 5;

        if (ml->page >= ml->pageNum) {
            ml->page = ml->pageNum - 1;
        }
        if (ml->page < 0) {
            ml->page = 0;
        }

        SetItemList(cmnd->base->id, ml->page, itlist, 1);
        proccess++;
        break;
    case 1:

        x = ml->page;
        SelectScr(ml->pageNum, 0, 0);
        if (x != ml->page) {
            kanjiAlpha = -24;
        }
        SetItemList(cmnd->base->id, ml->page, itlist, 1);
        il = &itlist[ml->select];

        if (ccSys->pad[0].push & 0x10) {
            if (il->category >= 0 && il->category < 10) {
                ccSeOn(18);
                itemNum = (il->category << 16) | il->id;
#ifdef VERSION_JP
                ChangeMenu(62);
#else
                ChangeMenu(64);
#endif
                break;
            }
        }
        {
            int i;
            i = OkCancelPush();
            if (i == saveData->assignPADcancel) {
                BackMenu();
                break;
            }
        }
        ccMsgData m;
        m.emode = 0x100;
        SetItemHelp(&m, il->category, il->id);
        ccMsg->DispMsg(&m, 0);
        break;
    }
}

void ccMenuCtrl::ItemStatusMenuDisp()
{
    int y;
    int fn;
    ccChar* cmnd;
    ItemMenuDisp();

    y = 0;

    cmnd = 0;
    for (fn = 0; fn < 3; fn++) {
        if (cmnd = ccPartyManager.GetMemberChar(fn)) {
            if (y == temp[0]) {
                break;
            }
            y++;
        }
    }

    menuWindow->SetColor(7);
    menuWindow->SetAlpha(alpha);
#ifdef VERSION_JP
    menuWindow->SetPos(87.0f, 48.0f);
#else
    menuWindow->SetPos(87.0f, 28.0f);
#endif
    menuWindow->DispTarget(ccKanjiStrlen(cmnd->base->name), 0);

    nameKanji->SetColor(7);
    nameKanji->SetAlpha(alpha);
#ifdef VERSION_JP
    nameKanji->SetPos(112.0f, 53.0f);
#else
    nameKanji->SetPos(112.0f, 33.0f);
#endif
    nameKanji->MakePacket(fn + 2, 1);
}

// Use the danger list if trapNum is set or on a 1-in-8 roll.
void ccMenuCtrl::ItemBoxMenu()
{
    ccEntryParam* ent;
    switch (proccess) {
    case 0:
        cmndTargetFix = 1;
        itemNum = -1;
        trapNum = -1;
        if (cmndTarget) {
            cmndTarget->EntryAffect(plw.pw, 11, 0, 0, 0);
            ent = &((ccEntryObj*)cmndTarget)->entParam;
            itemNum = ent->param[1];
#ifndef VERSION_JP
            trapNum = ent->param[2];
#endif
        }
        ccChangeCmndTarget(0);
        waitCount = 0;
        proccess++;
        break;
    case 1:
        if (waitCount++ > 20) {
            if (!still) {
                bgStatus = 1;
                mode = 0;
                ccSleepAllThread();
                StillOn();
            }
            proccess++;
        }
        break;
    case 2:

#ifdef VERSION_JP
        SelectAreaItem();

        AddItemBoxCount(saveData);

        ChangeMenu(27);
#else
        if (trapNum >= 0 || !(rand() & 7)) {
            itemNum = AreaItem(itemNum, 1);
        }
        else {
            itemNum = AreaItem(itemNum, 0);
        }

        AddItemBoxCount(saveData);

        ccSpcMessageOpenTreasureBox();
        ChangeMenu(29);
#endif
        break;
    }
}

void ccMenuCtrl::TrapBoxMenu()
{
    ccEntryParam* ent;
    int tn;
    switch (proccess) {
    case 0:
        cmndTargetFix = 1;
        itemNum = -1;
        trapNum = -1;
        if (cmndTarget) {
            cmndTarget->EntryAffect(plw.pw, 11, 0, 0, 0);
            ent = &((ccEntryObj*)cmndTarget)->entParam;
            itemNum = ent->param[1];
            trapNum = cmndTarget->skillID;
        }
        ccChangeCmndTarget(0);
        waitCount = 0;
        proccess++;
        break;
    case 1:
        if (waitCount++ > 20) {
            if (!still) {
                bgStatus = 1;
                mode = 0;
                ccSleepAllThread();
                StillOn();
            }
            if (trapNum == -1) {
#ifdef VERSION_JP
                proccess = 4;
#else
                proccess = 6;
#endif
            }
            else {
                proccess++;
            }
        }
        break;
    case 2:
        tn = -1;
        switch (trapNum) {
        case 1:
            tn = 1;
            break;
        case 156:
            tn = 2;
            break;
        case 162:
            tn = 3;
            break;
        }
        if (tn == -1) {
#ifdef VERSION_JP
            proccess = 4;
#else
            proccess = 6;
#endif
        }
        else {
            OpenInfo2(ccKanjiStrSeparate(getTrapMenuStr, 0), ccKanjiStrSeparate(getTrapMenuStr, tn));
            waitCount = 0;
            proccess++;
        }
        break;
    case 3:
#ifdef VERSION_JP
        if (waitCount++ > 10) {
            proccess++;
        }
#else
        if (waitCount++ > 8) {
            proccess++;
        }
#endif
        break;
    case 4:
#ifdef VERSION_JP
        if (OkPush()) {
            ccMsg->Close();
            proccess++;
        }
#else
        if (ccMsg->Check(0)) {
            ccMsg->Close();
            waitCount = 0;
            proccess++;
        }
#endif
        break;
    case 5:
#ifdef VERSION_JP
        SelectAreaItem();

        AddItemBoxCount(saveData);
        ChangeMenu(27);
#else
        if (waitCount++ > 6) {
            proccess++;
        }
        break;
    case 6:
        itemNum = AreaItem(itemNum, 2);

        AddItemBoxCount(saveData);
        ChangeMenu(29);
#endif
        break;
    }
}

// Reports the skill effect the symbol grants
void ccMenuCtrl::SymbolMenu()
{
    char str[39];
    ccSkillParam* sk;
    switch (proccess) {
    case 0:
        cmndTargetFix = 1;
        trapNum = -1;
        if (cmndTarget) {
            cmndTarget->EntryAffect(plw.pw, 11, 0, 0, 0);
            trapNum = cmndTarget->skillID;
        }
        ccChangeCmndTarget(0);
        waitCount = 0;
        proccess++;
        break;
    case 1:
        if (waitCount++ > 20) {
            if (!still) {
                mode = 0;
                bgStatus = 1;
                ccSleepAllThread();
                StillOn();
            }
            proccess++;
        }
        break;
    case 2:

        sk = ccGetSkillParam(trapNum);

#ifdef VERSION_JP
        strcpy(str, sk->name);
        strcat(str, getSkillMenuStr);
#elif defined(VERSION_KR)
        strcpy(str, "#Y");
        strcat(str, sk->name);
        strcat(str, "#W");
            strcat(str, getSkillMenuStr);
#elif defined(VERSION_PAL)
#if LANGUAGE == LANGUAGE_GERMAN
        sprintf(str, "Effekt von %s erhalten", sk->name);
#else
        strcpy(str, getSkillMenuStr);
        strcat(str, sk->name);
        strcat(str, "#W!");
#endif
#else
        strcpy(str, getSkillMenuStr);
        strcat(str, sk->name);
        strcat(str, "#W!");
#endif

        ccMsg->OpenInfo(str, 0, 0, 0, -1, -1);
        waitCount = 0;
        proccess++;
        break;
    case 3:
        if (waitCount++ > 10) {
            proccess++;
        }
        break;
    case 4:
#ifdef VERSION_JP
        if (OkPush()) {
            AddSymbolCount(saveData);
            ccMsg->Close();
            CloseMenu();
        }
#else
        if (ccMsg->Check(0)) {
            AddSymbolCount(saveData);
            ccMsg->Close();
            CloseMenu();
        }
#endif
        break;
    }
}

// Collects the target's virus core
void ccMenuCtrl::VirusMenu()
{
    ccEntryParam* ent;
    switch (proccess) {
    case 0:
        cmndTargetFix = 1;
        itemNum = -1;
        if (cmndTarget) {
            cmndTarget->EntryAffect(plw.pw, 11, 0, 0, 0);
            ent = &((ccEntryObj*)cmndTarget)->entParam;
            itemNum = ent->param[1];
        }
        ccChangeCmndTarget(0);
        waitCount = 0;
        proccess++;
        break;
    case 1:
        if (waitCount++ > 20) {
            if (!still) {
                bgStatus = 1;
                mode = 0;
                ccSleepAllThread();
                StillOn();
            }
            proccess++;
        }
        break;
    case 2:
        if (itemNum < 0) {
            itemNum = 0xF0000;
        }

#ifdef VERSION_JP
        ChangeMenu(27);
#else
        ChangeMenu(29);
#endif
        break;
    }
}

// Breaks the object; 1 in 3 yields an area item
void ccMenuCtrl::ItemObjMenu()
{
    ccEntryParam* ent;
    switch (proccess) {
    case 0:
        cmndTargetFix = 1;
        proccess++;
        waitCount = 0;
        break;
    case 1:
        if (waitCount++ > 2) {
            itemNum = -1;
            trapNum = -1;
            if (cmndTarget) {
                ent = &((ccEntryObj*)cmndTarget)->entParam;
                itemNum = ent->param[1];
                plw.pw->BreakSomething(0);
            }
            waitCount = 0;
            proccess++;
        }
        break;
    case 2:
        waitCount++;
        if (waitCount >= 12) {
            plw.pw->AttackCancel();
            proccess++;
        }
        break;
    case 3:
        if (cmndTarget) {
            cmndTarget->EntryAffect(plw.pw, 11, 0, 0, 0);
        }
        ccChangeCmndTarget(0);

        AddItemObjCount(saveData);
#ifdef VERSION_JP
        if (rand() % 6 == 0) {
            waitCount = 0;
            proccess++;
        }
#else
        if (rand() % 3 == 0) {
            waitCount = 0;
            proccess++;
        }
#endif
        else {
            cmndTargetFix = 0;
            CloseMenu();
        }
        break;
    case 4:
#ifdef VERSION_JP
        if (waitCount++ > 25) {
            if (!still) {
                bgStatus = 1;
                mode = 0;
                ccSleepAllThread();
                StillOn();
            }
            SelectAreaItem();
            ChangeMenu(27);
        }
#else
        if (waitCount++ > 15) {
            if (!still) {
                bgStatus = 1;
                mode = 0;
                ccSleepAllThread();
                StillOn();
            }
            itemNum = AreaItem(itemNum, 3);
            ChangeMenu(29);
        }
#endif
        break;
    }
}

void ccMenuCtrl::TrapObjMenu()
{
    ccEntryParam* ent;
    int tn;
    switch (proccess) {
    case 0:
        cmndTargetFix = 1;
        waitCount = 0;
        proccess++;
        break;
    case 1:
        if (waitCount++ > 2) {
            itemNum = -1;
            trapNum = -1;
            if (cmndTarget) {
                ent = &((ccEntryObj*)cmndTarget)->entParam;
                itemNum = ent->param[1];
                trapNum = cmndTarget->skillID;
                plw.pw->BreakSomething(0);
            }
            waitCount = 0;
            proccess++;
        }
        break;
    case 2:
        waitCount++;
        if (waitCount >= 12) {
            plw.pw->AttackCancel();
            proccess++;
        }
        break;
    case 3:
        if (cmndTarget) {
            cmndTarget->EntryAffect(plw.pw, 11, 0, 0, 0);
        }
        ccChangeCmndTarget(0);
        waitCount = 0;
        proccess++;
        break;
    case 4:
        if (waitCount++ > 25) {
            if (!still) {
                bgStatus = 1;
                mode = 0;
                ccSleepAllThread();
                StillOn();
            }
            if (trapNum == -1) {
                proccess = 4;
            }
            else {
                proccess++;
            }
        }
        break;
    case 5:
        tn = -1;
        switch (trapNum) {
        case 1:
            tn = 1;
            break;
        case 156:
            tn = 2;
            break;
        case 162:
            tn = 3;
            break;
        }
        if (tn == -1) {
            proccess = 4;
        }
        else {
            OpenInfo2(ccKanjiStrSeparate(getTrapMenuStr, 0), ccKanjiStrSeparate(getTrapMenuStr, tn));
            waitCount = 0;
            proccess++;
        }
        break;
    case 6:
        if (waitCount++ > 10) {
            proccess++;
        }
        break;
    case 7:
        if (OkPush()) {
            ccMsg->Close();
            proccess++;
        }
        break;
    case 8:
#ifdef VERSION_JP
        SelectAreaItem();

        AddItemObjCount(saveData);
        ChangeMenu(27);
#else
        itemNum = AreaItem(itemNum, 3);

        AddItemObjCount(saveData);
        ChangeMenu(29);
#endif
        break;
    }
}
void ccMenuCtrl::ItemIdolMenu()
{
    ccEntryParam* ent;
    switch (proccess) {
    case 0:
        cmndTargetFix = 1;
        itemNum = -1;
        if (cmndTarget) {
            cmndTarget->EntryAffect(plw.pw, 11, 0, 0, 0);
            ent = &((ccEntryObj*)cmndTarget)->entParam;
            itemNum = ent->param[1];
        }
        ccChangeCmndTarget(0);
        waitCount = 0;
#if defined(VERSION_KR) || defined(VERSION_PAL)
        boxOpen = 1;
#endif
        proccess++;
        break;
    case 1:
        if (waitCount++ > 20) {
            if (!still) {
                bgStatus = 1;
                mode = 0;
                ccSleepAllThread();
                StillOn();
            }
            proccess++;
        }
        break;
    case 2:

#ifdef VERSION_JP
        if (itemNum < 0) {
            int* il;
            EVENTAREA_INFO* info;
            WORDPARAM* wp;
            if (game->field) {
                info = worldman->GetEventAreaInfo();
                il = idolItemList[AreaListIndex(game->server)];
                il += info->item;
            }
            else {
                wp = worldman->wordparam;
                il = idolItemList[AreaListIndex(game->server)];
                il += (wp->areaLevel - 1) * 25 + 10;
                il += wp->itemOfs;
            }
            il += game->floor + 1;
            il += ccSys->count % 5;
            itemNum = *il;
        }
#endif

        AddItemIdolCount(saveData);

#ifdef VERSION_JP
        ChangeMenu(27);
#else
        ccSpcMessageOpenTreasureBox();

        drainItemCnt = 3;
        drainItem[2] = AreaItem(itemNum, 4);
        drainItem[1] = AreaItem(-1, 5);
        drainItem[0] = AreaItem(-1, 5);
        ChangeMenu(67);
#endif
        break;
    }
}

// Time-ranking prizes, first place first; category << 16 | ID
#ifdef VERSION_JP
static int timeIdolItem[5] = { 64, 589890, 524353, 458818, 393283 };
#else
static int timeIdolItem[5] = { 0x00000040, 0x00090042, 0x00080041, 0x00070042, 0x00060043 };
#endif

// Dungeon clear time; prizes for a new ranking
void ccMenuCtrl::TimeIdolMenu()
{
    int t;
    int th;
    int tm;
    int ts;
    char strT[20];
    char strTemp[33];
    int ro;
    int r;
    int i;
    char str[3][64];
    ccMsgData m;
    switch (proccess) {
    case 0:
        cmndTargetFix = 1;
        if (cmndTarget) {
            cmndTarget->EntryAffect(plw.pw, 11, 0, 0, 0);
        }
        ccChangeCmndTarget(0);
        waitCount = 0;
        proccess++;
        break;
    case 1:
        if (waitCount++ > 20) {
            if (!still) {
                mode = 0;
                ccSleepAllThread();
                StillOn();
            }
            bgStatus = 1;
            proccess++;
        }
        break;
    case 2:

        t = game->GetGameCnt(2);
        th = t / 216000;
        if (th > 99) {
            th = 99;
        }
        tm = t % 216000 / 3600;
        ts = t % 3600 / 60;

        dec2sjis(th, strTemp, 2, 2);
        strcpy(strT, strTemp);
#if defined(VERSION_JP) || defined(VERSION_KR)
        strcat(strT, "：");
#else
        strcat(strT, ":");
#endif
        dec2sjis(tm, strTemp, 2, 2);
        strcat(strT, strTemp);
#if defined(VERSION_JP) || defined(VERSION_KR)
        strcat(strT, "：");
#else
        strcat(strT, ":");
#endif
        dec2sjis(ts, strTemp, 2, 2);
        strcat(strT, strTemp);

        ro = saveData->GetTimeIdolRank();
        if (ro < 0) {
            ro = 5;
        }

        r = saveData->CheckTimeIdolRankIn(t);
        if (r >= 0) {
            if (r < ro) {
                // One prize per place gained
                t = 2;
                drainItemCnt = ro - r;
                for (i = 0; i < drainItemCnt; i++) {
                    drainItem[i] = timeIdolItem[r + i];
                }
                saveData->SetTimeIdolRank(r, saveData->plName, strT);
                proccess++;
            }
            else {
                t = 1;
                drainItemCnt = 1;
                drainItem[0] = 0xB0036;
                if (r == ro) {
                    saveData->SetTimeIdolRank(r, saveData->plName, strT);
                }
                proccess++;
            }
        }
        else {
            t = 0;
            drainItemCnt = 1;
            drainItem[0] = 0xB0038;
            proccess++;
        }

        strcpy(str[0], ccKanjiStrSeparate(timeIdolMenuHelp[3], 0));
        strcat(str[0], strT);
        if (t == 2) {
#ifdef VERSION_PAL
            strcpy(str[1], ccKanjiStrSeparate(timeIdolMenuHelp[t], 0));
#if LANGUAGE == LANGUAGE_SPANISH
            strcat(str[1], ccKanjiStrSeparate(timeIdolMenuHelp[t], 1));
            strcat(str[1], ccKanjiStrSeparate(timeIdolMenuStr, r));

            strcpy(str[2], ccKanjiStrSeparate(timeIdolMenuHelp[t], 0));
#else
            strcat(str[1], ccKanjiStrSeparate(timeIdolMenuStr, r));
            strcat(str[1], ccKanjiStrSeparate(timeIdolMenuHelp[t], 1));

            strcpy(str[2], ccKanjiStrSeparate(timeIdolMenuHelp[t], 1));
#endif
#elif defined(VERSION_US)
            strcpy(str[1], ccKanjiStrSeparate(timeIdolMenuHelp[t], 0));
            strcat(str[1], ccKanjiStrSeparate(timeIdolMenuStr, r));
            strcat(str[1], ccKanjiStrSeparate(timeIdolMenuHelp[t], 1));

            strcpy(str[2], ccKanjiStrSeparate(timeIdolMenuHelp[t], 1));
#else
            strcpy(str[1], ccKanjiStrSeparate(timeIdolMenuStr, r));
            strcat(str[1], ccKanjiStrSeparate(timeIdolMenuHelp[t], 0));
#endif
            strcpy(str[2], ccKanjiStrSeparate(timeIdolMenuStr, r + 5));
#if defined(VERSION_JP) || defined(VERSION_KR)
            strcat(str[2], ccKanjiStrSeparate(timeIdolMenuHelp[t], 1));
#endif
        }
        else {
            strcpy(str[1], ccKanjiStrSeparate(timeIdolMenuHelp[t], 0));
            strcpy(str[2], ccKanjiStrSeparate(timeIdolMenuHelp[t], 1));
        }

        m.emode = 0x100;
        m.str[0] = 0;
        m.str[1] = str[0];
        m.str[2] = str[1];
        m.str[3] = str[2];
        ccMsg->Open(&m, 0, -1, -1);

        break;
    case 3:

        if (ccMsg->Check(0)) {
#ifdef VERSION_JP
            ChangeMenu(65);
#else
            ChangeMenu(67);
#endif
        }
        break;
    }
}

// Asks whether to throw an item in
void ccMenuCtrl::FountainMenu()
{
    ccMenuList* ml;
#if defined(VERSION_US) || defined(VERSION_PAL)
    char* strH;
#endif
    int i;
    ml = &menuList[menu];

    switch (proccess) {
    case 0:

        bgStatus = 1;
        cmndTargetFix = 1;
        ccChangeCmndTarget(0);

#if defined(VERSION_JP) || defined(VERSION_KR)
        OpenInfo3(ccKanjiStrSeparate(fountainMenuHelp[0], 0), ccKanjiStrSeparate(fountainMenuHelp[0], 1), 0, -20, 0);
#else
        strH = fountainMenuHelp[0];
        OpenInfo3(ccKanjiStrSeparate(strH, 0), ccKanjiStrSeparate(strH, 1), ccKanjiStrSeparate(strH, 2), -20, 0);
#endif

        SetKanji(menuKanji, dialogDefault);
        ml->select = 0;
        proccess++;
        break;
    case 1:

#ifdef VERSION_JP
        Select(0, 0);
#else
        Select(0, 0, 0);
#endif
        i = OkCancelPush();
        if (i == saveData->assignPADok) {
            ccMsg->Close();
            ccEvVoiceStop();
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
            if (ml->select == 1) {
                cmndTargetFix = 0;
                CloseMenu();
            }
            else {
#ifdef VERSION_JP
                ChangeMenu(39);
#else
                ChangeMenu(41);
#endif
            }
        }
        else if (i == saveData->assignPADcancel) {
            ccMsg->Close();
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
            cmndTargetFix = 0;
            ccEvVoiceStop();
            CloseMenu();
        }
        break;
    }
}

// Picks the equipment to throw in
void ccMenuCtrl::FountainMenu2()
{
    ccMenuList* ml;
    ccItemList* il;
    ccItemList* ilist[40];
    int i;
    ccMsgData m;

    ml = &menuList[menu];
    il = saveData->GetItemList(0);
    ml->my = 0;
    for (i = 0; i < 40; il++, i++) {
        ilist[i] = 0;
        if (il->category == 6 || il->category == 7 || il->category == 8 || il->category == 9 || il->category == 0 || il->category == 1 || il->category == 2
            || il->category == 3 || il->category == 4 || il->category == 5) {
            ilist[ml->my] = il;
            ml->my++;
        }
    }

    switch (proccess) {
    case 0:
        if (ml->my > 0) {
            ml->y = ml->my;
            if (ml->y > 8) {
                ml->y = 8;
            }

            ml->dy = 0;
            exceptionDisp = 1;
            menuStatus = 1;
            proccess += 2;
        }
        else {
            ccMsg->OpenInfo(ccKanjiStrSeparate(fountainMenuHelp[1], 0), 0, 0, 0, -1, -1);
            proccess++;
        }
        break;
    case 1:
        if (ccMsg->Check(0)) {
            ccMsg->Close();
            cmndTargetFix = 0;
            CloseMenu();
        }
        break;
    case 2:
        SelectScr(0, 0, 0);
        il = ilist[ml->select];
        if (ccSys->pad[0].push & 0x10) {
            ccSeOn(18);
            itemNum = (il->category << 16) | il->id;
#ifdef VERSION_JP
            ChangeMenu(62);
#else
            ChangeMenu(64);
#endif
            break;
        }

        i = OkCancelPush();
        if (i == saveData->assignPADcancel) {
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
            cmndTargetFix = 0;
            CloseMenu();
        }
        else if (i == saveData->assignPADok) {
            itemNum = (il->category << 16) | il->id;
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
#ifdef VERSION_JP
            ChangeMenu(40);
#else
            ChangeMenu(42);
#endif
        }

        m.emode = 0x100;
        SetItemHelp(&m, il->category, il->id);
        ccMsg->DispMsg(&m, 0);
        break;
    }
}

// Spirit's question; honesty upgrades the piece by ground affinity
void ccMenuCtrl::FountainMenu3()
{
    ccMenuList* ml;
    char str[145];
    int i;
    ml = &menuList[menu];

    switch (proccess) {
    case 0:

        ml->select = 0;
        exceptionDisp = 0;
        SetKanji(menuKanji, dialogDefault);

#ifdef VERSION_JP
        strcpy(str, ccGetItemName(itemNum >> 16, itemNum & 0xFFFF));
        strcat(str, ccKanjiStrSeparate(fountainMenuHelp[2], 0));
#elif defined(VERSION_KR)
        strcpy(str, "#G");
        strcat(str, ccGetItemName(itemNum >> 16, itemNum & 0xFFFF));
        strcat(str, "#W");
            strcat(str, ccKanjiStrSeparate(fountainMenuHelp[2], 0));
#elif defined(VERSION_PAL)
#if LANGUAGE == LANGUAGE_GERMAN
        strcpy(str, "#G");
        strcat(str, ccGetItemName(itemNum >> 16, itemNum & 0xFFFF));
        strcat(str, ccKanjiStrSeparate(fountainMenuHelp[2], 0));
#else
        strcpy(str, ccKanjiStrSeparate(fountainMenuHelp[2], 0));
        strcat(str, ccGetItemName(itemNum >> 16, itemNum & 0xFFFF));
        strcat(str, "#W?");
#endif
#else
        strcpy(str, ccKanjiStrSeparate(fountainMenuHelp[2], 0));
        strcat(str, ccGetItemName(itemNum >> 16, itemNum & 0xFFFF));
        strcat(str, "#W?");
#endif

        ccMsg->OpenInfo(str, 0, 0, 0, -1, -1);

        proccess++;
        break;
    case 1:

#ifdef VERSION_JP
        Select(0, 0);
#else
        Select(0, 0, 0);
#endif

        i = OkCancelPush();
        if (i == saveData->assignPADcancel) {
            ccMsg->Close();
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
            BackMenu();
        }
        else if (i == saveData->assignPADok) {
            ccMsg->Close();
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
            if (ml->select == 0) {
                cmndTargetPrev->EntryAffect(plw.pw, 11, 0, 0, 0);
                proccess++;
            }
            else {
                BackMenu();
            }
        }
        break;
    case 2:

        waitCount = 0;
        menuStatus = 3;
        bgStatus = 3;
        mapStatus = 3;
        if (still) {
            ccWakeAllThread();
            Disp();
            ccBreathThread(1);
            StillOff();
        }

        ccStoreSpcCondition();

        for (i = 0; i < 3; i++) {
            ccSpcChar* ch = (ccSpcChar*)ccPartyManager.GetMemberChar(i);
            if (ch) {
                ch->ManualModeAI(1);
                ch->ai->SetRemoteCmd(0);

                ccDeleteCmnd(ch);

                ch->ClearCondition((ccSpcParam*)ch->personality);
#ifndef VERSION_JP
                if (ch != plw.pw) {
                    ch->cloak = 0.0f;
                }
#endif
            }
        }

        ccSpcConditionEffectOFF();

#ifdef VERSION_JP
        strcpy(str, ccGetItemName(itemNum >> 16, itemNum & 0xFFFF));
        strcat(str, ccKanjiStrSeparate(fountainMenuHelp[3], 0));
#elif defined(VERSION_PAL)
        ccClearConditionAllEnemy();
#if LANGUAGE == LANGUAGE_SPANISH
        strcpy(str, ccKanjiStrSeparate(fountainMenuHelp[3], 0));
        strcat(str, ccGetItemName(itemNum >> 16, itemNum & 0xFFFF));
#else
        strcpy(str, "#G");
        strcat(str, ccGetItemName(itemNum >> 16, itemNum & 0xFFFF));
        strcat(str, ccKanjiStrSeparate(fountainMenuHelp[3], 0));
#endif
#else
        ccClearConditionAllEnemy();

        strcpy(str, "#G");
        strcat(str, ccGetItemName(itemNum >> 16, itemNum & 0xFFFF));
#ifdef VERSION_KR
        strcat(str, "#W");
#endif
        strcat(str, ccKanjiStrSeparate(fountainMenuHelp[3], 0));
#endif

        ccMsg->OpenInfo(str, 0, 0, 0, -1, -1);
        proccess++;
        break;
    case 3:

        if (waitCount == 60) {
            ccMsg->Close();
        }
        else {
            waitCount++;
        }

        if (((ccGimmick*)cmndTargetPrev)->actNum == 3) {
            saveData->DelItem(0, itemNum >> 16, itemNum & 0xFFFF, 1);

            if (worldman->wordparam->areaLevel < 4) {
                AddFountainCount(saveData, 0);
                talkNum = 4;
            }
            else {
                AddFountainCount(saveData, 1);
                talkNum = 15;
            }

            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
            waitCount = 0;
            ml->select = 0;
#ifdef VERSION_PAL
            ml->x = LOCALIZED(6, 6, 6, 8, 7);
#else
            ml->x = 6;
#endif
            ml->y = 3;
            ml->disp = 11;
            menuStatus = 1;
            exceptionDisp = 1;
            SetKanji(menuKanji, fountainMenuStr);
#ifdef VERSION_PAL
            ccOpenInfoStr(fountainMenuHelp[talkNum], -20, talkNum);
#else
            OpenInfo3(ccKanjiStrSeparate(fountainMenuHelp[talkNum], 0), ccKanjiStrSeparate(fountainMenuHelp[talkNum], 1), 0, -20, talkNum);
#endif
            proccess++;
        }
        break;
    case 4:
#ifdef VERSION_JP
        Select(0, 0);
#else
        Select(0, 0, 0);
#endif

        if (OkPush()) {
            menuStatus = 3;
            ccEvVoiceStop();
            ccMsg->Close();
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);

            cmndTargetPrev->EntryAffect(plw.pw, 11, 0, 0, 0);

            waitCount = 0;
            proccess++;
        }
        break;
    case 5:

        if (waitCount++ > 10) {
            ml->disp = 4;
            exceptionDisp = 1;
            menuStatus = 1;

            if (((ccGimmick*)cmndTargetPrev)->actNum == 5) {
                switch (ml->select) {
                case 1:
                    OpenInfo3(ccKanjiStrSeparate(fountainMenuHelp[talkNum + 1], 0), ccKanjiStrSeparate(fountainMenuHelp[talkNum + 1], 1), 0, -20, talkNum + 1);
                    proccess = 10;
                    break;
                case 2:
                    OpenInfo3(ccKanjiStrSeparate(fountainMenuHelp[talkNum + 2], 0), ccKanjiStrSeparate(fountainMenuHelp[talkNum + 2], 1), 0, -20, talkNum + 2);
                    proccess = 10;
                    break;
                case 0:
                    OpenInfo3(ccKanjiStrSeparate(fountainMenuHelp[talkNum + 3], 0), ccKanjiStrSeparate(fountainMenuHelp[talkNum + 3], 1), 0, -20, talkNum + 3);
                    waitCount = 0;
                    proccess++;
                    break;
                }
            }
        }

        break;
    case 6:

        if (ccMsg->Check(0)) {
            if (waitCount++ > 1) {
                proccess++;
            }
            else {
                ChangeInfo3(
                    ccKanjiStrSeparate(fountainMenuHelp[talkNum + 3 + waitCount], 0),
                    ccKanjiStrSeparate(fountainMenuHelp[talkNum + 3 + waitCount], 1),
                    0,
                    -20,
                    talkNum + 3 + waitCount
                );
            }
        }
        break;
    case 7: {
        int elv;
        short* fet;
        int in;
        elv = game->GetServer();
        if (worldman->wordparam->areaLevel > 3) {
            elv += 10;
        }
        if ((itemNum >> 16) == 2) {
            elv += 5;
        }

        fet = feTbl[itemNum >> 16];
        in = -1;
        for (i = 0; i < f_limitTbl[elv]; i++) {
            if ((itemNum & 0xFFFF) == fet[i]) {
                in = i;
                break;
            }
        }

        if (in >= 0) {
            menuStatus = 3;
            ccEvVoiceStop();
            ccMsg->Close();

            cmndTargetPrev->EntryAffect(plw.pw, 11, 0, 0, 0);
            waitCount = 0;
            proccess = 11;
        }
        else {
            menuStatus = 3;
            ccEvVoiceStop();
            ccMsg->Close();
            waitCount = 0;
            proccess++;
        }
        break;
    }
    case 8:
        if (waitCount++ > 10) {
            menuStatus = 1;
            exceptionDisp = 1;
            ChangeInfo3(ccKanjiStrSeparate(fountainMenuHelp[talkNum + 6], 0), ccKanjiStrSeparate(fountainMenuHelp[talkNum + 6], 1), 0, -20, talkNum + 6);
            proccess++;
            waitCount = 0;
        }
        break;
    case 9:
        if (ccMsg->Check(0)) {
            ChangeInfo3(
                ccKanjiStrSeparate(fountainMenuHelp[talkNum + 7 + waitCount], 0),
                ccKanjiStrSeparate(fountainMenuHelp[talkNum + 7 + waitCount], 1),
                0,
                -20,
                talkNum + 7 + waitCount
            );
            if (waitCount++ > 1) {
                proccess++;
            }
        }
        break;
    case 10:

        if (ccMsg->Check(0)) {
            menuStatus = 3;
            ccMsg->Close();

            cmndTargetPrev->EntryAffect(plw.pw, 11, 0, 0, 0);

            waitCount = 0;
            proccess++;
        }
        break;
    case 11:

        if (waitCount > 10) {
            if (((ccGimmick*)cmndTargetPrev)->actNum == 7) {
                proccess++;
            }
        }
        else {
            waitCount++;
        }
        break;
    case 12:

        cmndTargetPrev->EntryAffect(plw.pw, 11, 0, 0, 0);

        OpenInfo3(ccKanjiStrSeparate(fountainMenuHelp[talkNum + 10], 0), ccKanjiStrSeparate(fountainMenuHelp[talkNum + 10], 1), 0, -20, talkNum + 10);
        menuStatus = 1;
        exceptionDisp = 1;
        proccess++;
        break;
    case 13:
        if (ccMsg->Check(0)) {
            menuStatus = 3;

            cmndTargetPrev->EntryAffect(plw.pw, 11, 0, 0, 0);

            proccess++;
        }
        break;
    case 14: {
        int i;
        if (ccCheckTarget(cmndTargetPrev) == 0) {
            cmndTargetFix = 0;
            changeCamera(1);
            waitCount = 0;

            for (i = 0; i < 3; i++) {
                ccSpcChar* ch = (ccSpcChar*)ccPartyManager.GetMemberChar(i);
                if (ch) {
                    ccEntryCmnd(ch);

                    ccRestoreSpcCondition(ch);

                    ch->ConditionAdjustment();

                    ch->skillID = 0;
                    ch->skillStatus = 0;

                    ch->ai->manualSW = 0;
#ifdef VERSION_US
                    if (ch != plw.pw) {
                        if (ch->condition.dead == 0) {
                            ch->cloak = 1.0f;
                        }
                    }
#elif defined(VERSION_KR) || defined(VERSION_PAL)
                    if (ch != plw.pw && ch->condition.dead == 0) {
                        ch->cloak = 1.0f;
                    }
#endif
                }
            }

            ccSpcConditionEffectON();

            proccess++;
        }
        break;
    }
    case 15:
        if (waitCount++ > 10) {
            if (!still) {
                bgStatus = 1;
                mode = 0;
                ccSleepAllThread();
                StillOn();
            }

            mapStatus = 1;

            switch (ml->select) {
            case 1:

                drainItemCnt = 1;
                drainItem[0] = 0x3003C;
                waitCount = 10;
                proccess = 17;
                break;
            case 2:

                drainItemCnt = 1;
                drainItem[0] = 0x3003D;
                waitCount = 10;
                proccess = 17;
                break;
            case 0: {
                int ca;
                int in;
                int elv;
                int inx;
                short* fet;
                int inp;
                ca = itemNum >> 16;
                in = itemNum & 0xFFFF;

                elv = game->GetServer();
                if (worldman->wordparam->areaLevel > 3) {
                    elv += 10;
                }
                if (ca == 2) {
                    elv += 5;
                }

                inx = -1;
                fet = feTbl[ca];
                for (i = 0; i < f_limitTbl[elv]; i++) {
                    if (in == fet[i]) {
                        inx = i;
                        break;
                    }
                }
                if (inx >= 0) {
                    if (ca < 6) {
                        if (worldman->GetBG() == 0 || worldman->GetBG() == 3) {
                            inp = 2;
                        }
                        else if (worldman->GetBG() == 1 || worldman->GetBG() == 2) {
                            inp = 1;
                        }
                        else {
                            inp = -1;
                        }
                    }
                    else if (worldman->GetBG() == 0 || worldman->GetBG() == 3) {
                        inp = -1;
                    }
                    else if (worldman->GetBG() == 1 || worldman->GetBG() == 2) {
                        inp = 1;
                    }
                    else {
                        inp = 2;
                    }
                    inx += inp;
                    if (inx < 0) {
                        inx = 0;
                    }
                    else if (inx > f_limitTbl[elv]) {
                        inx = f_limitTbl[elv];
                    }
                    in = fet[inx];
                    drainItemCnt = 1;
                    drainItem[0] = (ca << 16) | in;
                    if (inp >= 2) {
                        inp = 26;
#ifdef VERSION_JP
                        ccSeOn(91);
#else
                        ccSeOn(92);
#endif
                    }
                    else if (inp == 1) {
                        inp = 27;
#ifdef VERSION_JP
                        ccSeOn(90);
#else
                        ccSeOn(91);
#endif
                    }
                    else {
                        inp = 28;
#ifdef VERSION_JP
                        ccSeOn(92);
#else
                        ccSeOn(93);
#endif
                    }
                    ccMsgData m;
                    m.emode = 0x100;
                    m.str[0] = 0;
                    m.str[1] = ccKanjiStrSeparate(fountainMenuHelp[inp], 0);
                    m.str[2] = ccKanjiStrSeparate(fountainMenuHelp[inp], 1);
                    m.str[3] = ccKanjiStrSeparate(fountainMenuHelp[inp], 2);
                    ccMsg->Open(&m, PlName(), -20, inp);
                    proccess++;
                }
                else {
                    drainItemCnt = 3;

                    drainItem[0] = itemNum;

                    drainItem[1] = 0x3003C;

                    drainItem[2] = 0x3003D;
                    waitCount = 10;
                    proccess = 17;
                }
                break;
            }
            }
        }
        break;
    case 16:

        if (ccMsg->Check(0)) {
            ccMsg->Close();
            waitCount = 0;
            proccess++;
        }
        break;
    case 17:
        if (waitCount++ > 6) {
#ifdef VERSION_JP
            ChangeMenu(65);
#else
            ChangeMenu(67);
#endif
        }
        break;
    }

    if (proccess >= 2 && proccess < 15) {
        SetFountainCamera();
    }
}

// The spring only accepts equipment
void ccMenuCtrl::FountainMenuDisp2()
{
    ccMenuList* ml;
    char str[177];
    int i;
    ccItemList* il;
    ccItemList* il0;
    int my;
    int dy;
    int x;
    int y;
    ml = &menuList[menu];
#ifdef VERSION_US
#pragma stale_hascall(1)
#endif

    menuWindow->SetPos(39.0f, 96.0f);
    if (ml->my > ml->y) {
        y = ml->y;
        menuWindow->DispSquareSB(11, y, ml->dy, ml->my, 0, TitleOf(ml));
    }
    else {
        menuWindow->DispSquare(11, ml->y, TitleOf(ml));
    }

    str[0] = 0;
    il = saveData->GetItemList(0);

    my = 0;
    dy = 0;

    menuKanji->SetClm(MENU_TEXT_COLUMNS, 0, 0, 1);
    menuKanji->SetColor(7);
    font->SetType(1);
    font->SetColor(7);
    for (i = 0; i < 40; i++) {
        if (il->category == 6 || il->category == 7 || il->category == 8 || il->category == 9 || il->category == 0 || il->category == 1 || il->category == 2
            || il->category == 3 || il->category == 4 || il->category == 5) {
            if (ml->dy <= my) {
                ccKanjiStrcat(str, ccGetItemName(il->category, il->id), MENU_TEXT_COLUMNS);
                if (dy == ml->select - ml->dy) {
                    menuWindow->DispSelectCursol(39.0f, dy * 20 + 112, 11, ml->select, alpha, 3);
                }

                font->SetAlpha(alpha);
                font->SetPos(161.0f, dy * 20 + 114);
                font->MakeNum(0, 3, il->num);
                menuKanji->SetAlpha(alpha);
                menuKanji->SetPos(53.0f, dy * 20 + 112);
                menuKanji->MakePacket(dy, 1);
                dy++;
                if (dy >= 8) {
                    break;
                }
            }
            my++;
        }
        il++;
    }
    menuKanji->Extract(str);
}

// Spirit's name tag; area level 4+ uses the second name set
void ccMenuCtrl::FountainMenuDisp3()
{
    int elv;
    char* strN;
    char str[32];
    elv = game->server;
    if (worldman->wordparam->areaLevel > 3) {
        elv += 5;
    }
    strN = ccKanjiStrSeparate(fountainNameStr, elv);

    menuWindow->SetColor(7);
    menuWindow->SetAlpha(alpha);
    menuWindow->SetPos(35.0f, 96.0f);
    menuWindow->DispTarget(ccKanjiStrlen(strN), 0);

    str[0] = 0;
    ccKanjiStrcat(str, strN, MENU_TEXT_COLUMNS);
    settingKanji[0]->Extract(str);
    settingKanji[0]->SetClm(MENU_TEXT_COLUMNS, 0, 0, 1);
    settingKanji[0]->SetColor(7);
    settingKanji[0]->SetAlpha(alpha);
    settingKanji[0]->SetPos(60.0f, 101.0f);
    settingKanji[0]->MakePacket(0, 1);
}

// Grunty food: item 0xF0000 | (object ID + 4)
void ccMenuCtrl::FoodMenu()
{
    int gid;
    switch (proccess) {
    case 0:
        cmndTargetFix = 1;
        itemNum = -1;
        if (cmndTarget) {
            cmndTarget->EntryAffect(plw.pw, 11, 0, 0, 0);
            gid = cmndTarget->base->id;
            itemNum = ((gid + 4) & 0xFFFF) | 0xF0000;
        }
        ccChangeCmndTarget(0);
        waitCount = 0;
        proccess++;
        break;
    case 1:
        if (waitCount++ > 20) {
            if (!still) {
                bgStatus = 1;
                mode = 0;
                ccSleepAllThread();
                StillOn();
            }
            proccess++;
        }
        break;
    case 2:
        if (itemNum < 0) {
            itemNum = 0xF001A;
        }

#ifdef VERSION_JP
        AddFoodCount(saveData, itemNum & 0xFFFF);
        ChangeMenu(27);
#elif defined(VERSION_US)
        AddFoodCount(saveData, itemNum & 0xFFFF);
        ChangeMenu(29);
#else
        AddFoodCount(saveData, Low16(itemNum));
        ChangeMenu(29);
#endif
        break;
    }
}

// Wild grunty: one of three random lines
void ccMenuCtrl::NorainuMenu()
{
    ccMenuList* ml;
    ccCharBaseParam* base;
    ccEvMsgData* msg;
    int i;
    ml = &menuList[menu];

    switch (proccess) {
    case 0:
        cmndTargetFix = 1;
        if (ccCheckTarget(cmndTarget) == 0) {
            CloseMenu();
            break;
        }
        ExtractListNames(this);
        if (firstTime) {
            base = BaseOf(cmndTarget);
            if (base->msg) {
                cmndTarget->EntryAffect(plw.pw, 14, 0, 0, 0);
                msg = (ccEvMsgData*)base->msg;
#if defined(VERSION_KR) || defined(VERSION_PAL)
                OpenEvMsg(msg, CharBaseName(cmndTarget), ccCheckVoiceGrp(CharacterIDOf(cmndTarget)), 0);
#else
                OpenEvMsg(msg, cmndTarget->base->name, ccCheckVoiceGrp(CharacterIDOf(cmndTarget)), 0);
#endif
            }
            ml->select = 0;
        }

        talkNum = ccRand() & 3;
        if (talkNum > 2) {
            talkNum = 0;
        }
        talkNum++;
        talkNum = talkNum * 2 - 1;
        proccess++;
        break;
    case 1:
#ifdef VERSION_JP
        Select(0, 0);
#else
        Select(0, 0, 0);
#endif

        if (!cmndTarget) {
            CloseMenu();
            ccMsg->Close();
            ccEvVoiceStop();
        }
        i = OkCancelPush();
        if (i == saveData->assignPADcancel) {
            if (ccCheckTarget(cmndTarget)) {
                cmndTarget->EntryAffect(plw.pw, 0, 0, 0, 0);
            }
            CloseMenu();
            ccMsg->Close();
            ccEvVoiceStop();
        }
        else if (i == saveData->assignPADok) {
            if (ml->select) {
                if (!still) {
                    ccSleepAllThread();
                    StillOn();
                }
                ccChangeCmndTarget(0);
            }
            ChangeMenu();
            ccMsg->Close();
            ccEvVoiceStop();
        }
        break;
    }
}

// Grown grunty; msgNum picks its line
void ccMenuCtrl::OtonainuMenu()
{
    ccMenuList* ml;
    ccPGuso* pg;
    ccCharBaseParam* base;
    ccEvMsgData* msg;
    int i;
    ml = &menuList[menu];
    pg = (ccPGuso*)cmndTarget;

    switch (proccess) {
    case 0:
        cmndTargetFix = 1;
        if (ccCheckTarget(cmndTarget) == 0) {
            CloseMenu();
            break;
        }
        ExtractListNames(this);
        if (firstTime) {
            base = cmndTarget->GetBaseParam();
            if (base->msg) {
                cmndTarget->EntryAffect(plw.pw, 14, 0, 0, 0);
                msg = (ccEvMsgData*)base->msg;
#if defined(VERSION_KR) || defined(VERSION_PAL)
                OpenEvMsg(msg, CharBaseName(cmndTarget), ccCheckVoiceGrp(base->id), 0);
#else
                OpenEvMsg(msg, cmndTarget->base->name, ccCheckVoiceGrp(base->id), 0);
#endif
            }
            ml->select = 0;
        }
        ml->select = 0;
        talkNum = pg->msgNum;
        proccess++;
        break;
    case 1:
#ifdef VERSION_JP
        Select(0, 0);
#else
        Select(0, 0, 0);
#endif

        if (!cmndTarget) {
            ccEvVoiceStop();
            CloseMenu();
            ccMsg->Close();
        }
        i = OkCancelPush();
        if (i == saveData->assignPADcancel) {
            if (ccCheckTarget(cmndTarget)) {
                cmndTarget->EntryAffect(plw.pw, 0, 0, 0, 0);
            }
            ccEvVoiceStop();
            CloseMenu();
            ccMsg->Close();
        }
        else if (i == saveData->assignPADok) {
            if (ml->select) {
                if (!still) {
                    ccSleepAllThread();
                    StillOn();
                }
                ccChangeCmndTarget(0);
            }
            ccEvVoiceStop();
            ChangeMenu();
            ccMsg->Close();
        }
        break;
    }
}

// Raised grunty: talk, or feed if food is carried
void ccMenuCtrl::InuMenu()
{
    ccMenuList* ml;
    ccCharBaseParam* base;
    ccEvMsgData* msg;
    ml = &menuList[menu];

    switch (proccess) {
    case 0:
        if (ccCheckTarget(cmndTarget) == 0) {
            CloseMenu();
            break;
        }
        cmndTargetFix = 1;
        ExtractListNames(this);

        if (firstTime) {
            ml->select = 0;
            fade = menuFade->EntryFade(10, 0, 0x80000000, 0.0f, 0.0f, LAYER_W, 448.0f);
            mapStatus = 3;
            menuStatus = 3;
            cursolOff = 1;
            ccChangeCmndTarget(0);
            proccess++;
        }
        else {
            proccess = 4;
        }
        break;
    case 1:
        if (!menuFade->CheckFade(fade)) {
            cmndTargetPrev->EntryAffect(plw.pw, 11, 0, 0, 0);
            proccess++;
        }
        break;
    case 2:
        menuFade->ContinueFade(fade, 10, 0);
        proccess++;
        break;
    case 3:
        if (!menuFade->CheckFade(fade)) {
            ccPGuso* pg;
            menuFade->DeleteFade(fade);

            ccChangeCmndTarget(cmndTargetPrev);

            base = BaseOf(cmndTarget);
            if (base->msg) {
                cmndTarget->EntryAffect(plw.pw, 14, 0, 0, 0);
                msg = (ccEvMsgData*)base->msg;
                pg = (ccPGuso*)cmndTarget;
#if defined(VERSION_KR) || defined(VERSION_PAL)
                OpenEvMsg(msg, CharBaseName(cmndTarget), ccCheckVoiceGrp(base->id), pg->msgNum);
#else
                OpenEvMsg(msg, cmndTarget->base->name, ccCheckVoiceGrp(base->id), pg->msgNum);
#endif
            }
            proccess++;
        }
        break;
    case 4: {
        ccPGuso* pg;
        exceptionDisp = 1;
        menuStatus = 1;
        proccess++;
        pg = (ccPGuso*)cmndTarget;
        pg->foodMode = 0;
        break;
    }
    case 5: {
        int i;
#ifdef VERSION_JP
        Select(0, 0);
#else
        Select(0, 0, 0);
#endif

        i = OkCancelPush();
        if (i == saveData->assignPADcancel) {
            ccEvVoiceStop();
            ccMsg->Close();
            menuStatus = 3;
            proccess = 20;
        }
        else if (i == saveData->assignPADok) {
            ccEvVoiceStop();
            ccMsg->Close();
            if (ml->select == 0) {
                ccPGuso* pg;
                cmndTarget->EntryAffect(plw.pw, 15, 0, 0, 0);
                pg = (ccPGuso*)cmndTarget;
                talkNum = pg->msgNum;
            }
            else {
                char* imp;
                int n;
                ccPGuso* pg; // Food is key items 26..41
                imp = saveData->GetImpItemList();
                n = 0;
                for (i = 26; i < 42; i++) {
                    if (imp[i] > 0) {
                        n++;
                        break;
                    }
                }
                if (!n) {
                    menuStatus = 3;
                    bgStatus = 1;
                    if (!still) {
                        ccSleepAllThread();
                        StillOn();
                    }
                    ccChangeCmndTarget(0);
                    proccess = 10;
                    break;
                }
                pg = (ccPGuso*)cmndTarget;
                pg->foodMode = 1;
                pg->chatFlag = 1;
                ccChangeCmndTarget(0);
            }
            ChangeMenu();
        }
        break;
    }
    case 10:

        if (!menuStatus) {
            ccMsg->OpenInfo(ccKanjiStrSeparate(breedingMenuHelp[0], 0), 0, 0, 0, -1, -1);
            proccess++;
        }
        break;
    case 11:
        if (ccMsg->Check(0)) {
            ccMsg->Close();
            ccWakeAllThread();
            Disp();
            ccBreathThread(1);
            StillOff();
            ccChangeCmndTarget(cmndTargetPrev);
            bgStatus = 3;
            proccess = 4;
        }
        break;
    case 20:

#ifdef VERSION_JP
        fade = menuFade->EntryFade(10, 0, 0x80000000, 0, 0, 512, 448);
#elif defined(VERSION_US)
        fade = menuFade->EntryFade(10, 0, 0x80000000);
#else
        fade = menuFade->EntryFade(10, 0, 0x80000000, 0.0f, 0.0f, LAYER_W, 448.0f);
#endif
        proccess++;
        break;
    case 21:
        if (!menuFade->CheckFade(fade)) {
            cmndTarget->EntryAffect(plw.pw, 11, 0, 0, 0);
            proccess++;
        }
        break;
    case 22:
        menuFade->ContinueFade(fade, 10, 0);
        proccess++;
        break;
    case 23:
        if (!menuFade->CheckFade(fade)) {
            menuFade->DeleteFade(fade);
            cmndTarget->EntryAffect(plw.pw, 0, 0, 0, 0);
            mapStatus = 1;
            cursolOff = 0;
            CloseMenu();
        }
        break;
    }
}

// This town's grunty status panel
void ccMenuCtrl::InuMenuDisp()
{
    ccMenuList* ml;
    int i;
    int x, y;
    GROWTH_PARAM* g;
    ml = &menuList[menu];
    x = ml->x * 14 + 87;
    y = (ml->select - ml->dy) * 20 + 112;
    menuWindow->SetPos(336.0f, 36.0f);
#ifdef VERSION_PAL
    menuWindow->DispSquare(9, 6, LOCALIZED("STATUS", "STATUT", "STATUS", "STATO", "ESTADO"));
#else
    menuWindow->DispSquare(9, 6, "STATUS");
#endif

    settingKanji[0]->SetColor(7);
    settingKanji[0]->SetAlpha(alpha);
    settingKanji[0]->SetClm(MENU_TEXT_COLUMNS, 0, 0, 1);
    settingKanji[0]->Extract(breedingMenuStr);
    for (i = 0; i < 6; i++) {
        settingKanji[0]->SetPos(350.0f, i * 20 + 52);
        settingKanji[0]->MakePacket(i, 1);
    }

    g = saveData->GetGrowth(game->town);
    font->SetType(1);
    font->SetColor(7);
    font->SetAlpha(alpha);
    font->SetPos(434.0f, 52.0f);
    font->MakeSignedNum(3, g->size);
    font->SetPos(434.0f, 72.0f);
    font->MakeSignedNum(3, g->smell);
    font->SetPos(434.0f, 92.0f);
    font->MakeSignedNum(3, g->crooked);
    font->SetPos(434.0f, 112.0f);
    font->MakeSignedNum(3, g->cruel);
    font->SetPos(434.0f, 132.0f);
    font->MakeSignedNum(3, g->iq);
    font->SetPos(434.0f, 152.0f);
    font->MakeSignedNum(3, g->pure);
}

// Feeds the grunty; evolving may give a Grunty Flute
void ccMenuCtrl::BreedingMenu()
{
    ccMenuList* ml;
    char str[145];
    int i;
    int my;
    ccPGuso* pg;
    char* imp;
    int mn;
    char strn[33];
    ccCharBaseParam* base;
    ccEvMsgData* msg;
    ml = &menuList[menu];

    pg = (ccPGuso*)cmndTargetPrev;

    switch (proccess) {
    case 0:
        ml->index = 0;
        ml->select = 0;
        ml->dy = 0;
        ml->my = 0;

        imp = saveData->impItemList;
        for (i = 26; i < 42; i++) {
            if (imp[i] > 0) {
                ml->my++;
            }
        }
        if (ml->my > 0) {
            ml->y = ml->my;
            if (ml->y > 8) {
                ml->y = 8;
            }
            exceptionDisp = 1;
            proccess++;
        }
        else {
            ccChangeCmndTarget(cmndTargetPrev);
            BackMenu();
        }
        break;
    case 1:
        SelectScr(0, 0, 0);
        i = OkCancelPush();
        if (i == saveData->assignPADcancel) {
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
            ccChangeCmndTarget(cmndTargetPrev);
            BackMenu();
        }
        else if (i == saveData->assignPADok) {
            exceptionDisp = 2;
            waitCount = 1;
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
            proccess++;
        }
        break;
    case 2:

        imp = saveData->GetImpItemList();
        my = 0;
        mn = 0;
        for (i = 26; i < 42; i++) {
            if (imp[i] > 0) {
                if (my == ml->select) {
                    mn = imp[i];
                    itemNum = i | 0xF0000;
                    break;
                }
                my++;
            }
        }
        if (ccSys->pad[0].repeat & 0x1000) {
            waitCount++;
            if (waitCount > mn) {
                waitCount = mn;
            }
            else {
                ccSeOn(17);
            }
        }
        else if (ccSys->pad[0].repeat & 0x4000) {
            waitCount--;
            if (waitCount <= 0) {
                waitCount = 1;
            }
            else {
                ccSeOn(17);
            }
        }
        else if (ccSys->pad[0].repeat & 0x8000) {
            if (waitCount < mn) {
                waitCount += 10;
                ccSeOn(17);
                if (waitCount > mn) {
                    waitCount = mn;
                }
            }
            else {
                waitCount = mn;
            }
        }
        else if (ccSys->pad[0].repeat & 0x2000) {
            if (waitCount > 1) {
                waitCount -= 10;
                ccSeOn(17);
                if (waitCount <= 0) {
                    waitCount = 1;
                }
            }
            else {
                waitCount = 1;
            }
        }

        i = OkCancelPush();
        if (i == saveData->assignPADcancel) {
            exceptionDisp = 1;
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
            proccess = 1;
        }
        else if (i == saveData->assignPADok) {
            menuStatus = 3;
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
            proccess++;
        }
        break;
    case 3:

        if (menuStatus == 0) {
#ifdef VERSION_US
            strcpy(str, ccKanjiStrSeparate(breedingMenuHelp[1], 0));
#elif defined(VERSION_JP) || defined(VERSION_KR)
            strcpy(str, "#G");
            strcat(str, ccGetItemName(itemNum >> 16, itemNum & 0xFFFF));
            strcat(str, ccKanjiStrSeparate(breedingMenuHelp[1], 0));
#endif

            dec2sjis(waitCount, strn, 16, 0);
#ifdef VERSION_PAL
#if LANGUAGE == LANGUAGE_GERMAN
            sprintf(str, "%s Stück #G%s#W geben.", strn, ccGetItemName(itemNum >> 16, itemNum & 0xFFFF));
#elif LANGUAGE == LANGUAGE_SPANISH
            sprintf(str, "Das %s unidades de #G%s#W.", strn, ccGetItemName(itemNum >> 16, itemNum & 0xFFFF));
#else
            strcpy(str, ccKanjiStrSeparate(breedingMenuHelp[1], 0));
            strcat(str, strn);
            strcat(str, " #G");
            strcat(str, ccGetItemName(itemNum >> 16, itemNum & 0xFFFF));
            strcat(str, "#W.");
#endif
#elif defined(VERSION_US)
            strcat(str, strn);
            strcat(str, " #G");
            strcat(str, ccGetItemName(itemNum >> 16, itemNum & 0xFFFF));
            strcat(str, "#W.");
#else
            strcat(str, strn);
            strcat(str, ccKanjiStrSeparate(breedingMenuHelp[1], 1));
#endif

            ccMsg->OpenInfo(str, 0, 0, 0, -1, -1);

            SetKanji(menuKanji, dialogDefault);
            ml->x = 6;
            ml->y = 2;
            ml->sx = ml->select;
            ml->select = 0;
            ml->disp = 11;
            exceptionDisp = 0;
            menuStatus = 1;
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
            proccess++;
        }
        break;
    case 4:
#ifdef VERSION_JP
        Select(0, 0);
#else
        Select(0, 0, 0);
#endif

        i = OkCancelPush();
        if (i == saveData->assignPADcancel) {
            ccMsg->Close();
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
            proccess++;
        }
        else if (i == saveData->assignPADok) {
            ccMsg->Close();
            if (ml->select == 0) {
                pg->EntryAffect(plw.pw, 19, (itemNum & 0xFFFF) - 26, waitCount, 0);
                saveData->DelItem(0, itemNum >> 16, itemNum & 0xFFFF, waitCount);
            }
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
            proccess++;
        }
        break;
    case 5:
        menuStatus = 3;
        proccess++;
        break;
    case 6:
        if (menuStatus == 0) {
            if (pg->growthNum) {
                waitCount = 0;
                proccess = 10;
            }
            else {
                ml->disp = 4;
                menuStatus = 1;
                menuWindow->InitCursol(1);
                menuWindowPr->InitCursol(1);
                proccess = 0;
            }
        }
        break;
    case 10:

        switch (pg->growthNum) {
        case 0:
            proccess++;
            break;
        case 1:
            break;
        case 2:
            if (waitCount == 0) {
                OpenEvMsg(&pgEvoMsg[0], 0, -1, -1);
            }
            else if (waitCount == 60) {
#ifdef VERSION_JP
                OpenEvMsg(&pgEvoMsg[1], 0, -1, -1);
#else
                ChangeEvMsg(&pgEvoMsg[1], 0, -1, -1);
#endif
            }
            else if (waitCount == 120) {
                ccMsg->Close();
            }
            waitCount++;
            break;
        case 3:
            base = pg->GetBaseParam();
            msg = (ccEvMsgData*)base->msg;
            msg += pg->msgNum;
#if defined(VERSION_KR) || defined(VERSION_PAL)
            OpenEvMsg(msg, CharBaseName(pg), ccCheckVoiceGrp(base->id), pg->msgNum);
#else
            OpenEvMsg(msg, pg->base->name, ccCheckVoiceGrp(base->id), pg->msgNum);
#endif
            proccess += 2;
            break;
        case 5:
            ml->index = 1;
            proccess = 20;
            break;
        }
        break;
    case 11:
        ml->disp = 4;
        menuStatus = 1;
        menuWindow->InitCursol(1);
        menuWindowPr->InitCursol(1);
        proccess = 0;
        break;
    case 12:

        if (ccMsg->Check(1)) {
            ml->index = 1;
            if (pg->exist) {
                proccess++;
            }
            else if (saveData->GetItemNum(0, 15, 49) > 0) {
                proccess = 20;
            }
            else {
#ifndef VERSION_JP
                bgStatus = 1;
                if (still == 0) {
                    ccSleepAllThread();
                    StillOn();
                }
                waitCount = 0;
#endif
                proccess += 2;
            }

            pg->growthNum = 4;
        }
        break;
    case 13:
        if (pg->growthNum == 5) {
            proccess = 20;
        }
        break;
    case 14:

#ifdef VERSION_JP
        bgStatus = 1;
        if (still == 0) {
            ccSleepAllThread();
            StillOn();
        }
        strcpy(str, "#G");
        strcat(str, ccGetItemName(15, 49));
        strcat(str, ccKanjiStrSeparate(getItemMenuStr, 0));

        ccMsg->OpenInfo(str, ccKanjiStrSeparate(getItemMenuStr, 8), 0, 0, -1, -1);
        saveData->AddItem(0, 15, 49, 1);
        ccSeOn(73);
        proccess++;
#else
        if (waitCount++ > 8) {
#ifdef VERSION_KR
            strcpy(str, "#G");
#else
            strcpy(str, ccKanjiStrSeparate(getItemMenuStr, 0));
            strcat(str, "#G");
#endif
            strcat(str, ccGetItemName(15, 49));
#ifdef VERSION_KR
            strcat(str, ccKanjiStrSeparate(getItemMenuStr, 0));
#elif defined(VERSION_PAL)
            strcat(str, LOCALIZED("#W!", "#W !", "#W!", "#W!", "#W!"));
#else
            strcat(str, "#W!");
#endif

            ccMsg->OpenInfo(str, ccKanjiStrSeparate(getItemMenuStr, 8), 0, 0, -1, -1);
            saveData->AddItem(0, 15, 49, 1);
            ccSeOn(74);
            proccess++;
        }
#endif
        break;
    case 15:
        if (ccMsg->Check(0)) {
            ccMsg->Close();
            ccWakeAllThread();
            Disp();
            ccBreathThread(1);
            StillOff();
            bgStatus = 3;
            proccess = 20;
        }
        break;
    case 20:

#if defined(VERSION_KR) || defined(VERSION_PAL)
        fade = menuFade->EntryFade(10, 0, 0x80000000, 0.0f, 0.0f, LAYER_W, 448.0f);
        // Three adult grunties send mail 324 from volume 2 on
        if (volumeNum >= 2 && !saveData->mailList[324]) {
            int pn;
            int j;

            pn = 0;
            for (j = 0; j < 3; j++) {
                if (ccPgAdultCheck(game->server, j) >= 0) {
                    pn++;
                }
            }

            if (pn >= 3) {
                saveData->NewMail(324);
            }
        }
#else
        fade = menuFade->EntryFade(10, 0, 0x80000000, 0.0f, 0.0f, 512.0f, 448.0f);
#endif
        proccess++;
        break;
    case 21:
        if (!menuFade->CheckFade(fade)) {
            pg->EntryAffect(plw.pw, 11, 0, 0, 0);
            proccess++;
        }
        break;
    case 22:
        menuFade->ContinueFade(fade, 10, 0);
        proccess++;
        break;
    case 23:
        if (!menuFade->CheckFade(fade)) {
            menuFade->DeleteFade(fade);
            if (!ml->index) {
                ccChangeCmndTarget(cmndTargetPrev);
                BackMenu();
            }
            else {
                pg->EntryAffect(plw.pw, 0, 0, 0, 0);
                mapStatus = 1;
                cursolOff = 0;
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
        }
        break;
    }
}

// Preview: green where a parameter rises, red where it falls
void ccMenuCtrl::BreedingMenuDisp()
{
    ccMenuList* ml;
    char str[177];
    int i;
    char* imp;
    int impi;
    int my;
    int dy;
    int x;
    int y;
    int df;
    GROWTH_PARAM* g;
    FOOD_PARAM* f;
    ml = &menuList[menu];

    if (exceptionDisp == 1) {
        menuWindow->SetColor(7);
        menuKanji->SetColor(7);
        font->SetColor(7);
    }
    else {
        menuWindow->SetColor(0);
        menuKanji->SetColor(0);
        font->SetColor(0);
    }
    menuWindow->SetAlpha(alpha);
    menuKanji->SetAlpha(alpha);
    menuKanji->SetClm(MENU_TEXT_COLUMNS, 0, 0, 1);
    font->SetAlpha(alpha);
    font->SetType(1);
#ifdef VERSION_US
#pragma stale_hascall(1)
#endif
    menuWindow->SetPos(39.0f, 36.0f);
    if (ml->my > ml->y) {
        menuWindow->DispSquareSB(11, ml->y, ml->dy, ml->my, 0, TitleOf(ml));
    }
    else {
        menuWindow->DispSquare(11, ml->y, TitleOf(ml));
    }

    str[0] = 0;
    imp = saveData->GetImpItemList();

    my = 0;
    dy = 0;

    for (i = 26; i < 42; i++) {
        if (imp[i] > 0) {
            if (my >= ml->dy) {
                ccKanjiStrcat(str, ccGetItemName(15, i), MENU_TEXT_COLUMNS);
                if (dy == ml->select - ml->dy) {
                    df = 3;
                    if (exceptionDisp == 2) {
                        df = 2;
                    }
                    menuWindow->DispSelectCursol(39.0f, dy * 20 + 52, 11, dy, alpha, df);
                    impi = i;
                }
                font->SetPos(175, dy * 20 + 52);
                font->MakeNum(0, 3, imp[i]);
                menuKanji->SetPos(53, dy * 20 + 52);
                menuKanji->MakePacket(dy, 1);
                dy++;
                if (dy >= 8) {
                    break;
                }
            }
            my++;
        }
    }
    menuKanji->Extract(str);

    menuWindow->SetColor(7);
    menuWindow->SetAlpha(alpha);
    menuWindow->SetPos(336.0f, 36.0f);
#ifdef VERSION_PAL
    menuWindow->DispSquare(9, 6, LOCALIZED("STATUS", "STATUT", "STATUS", "STATO", "ESTADO"));
#else
    menuWindow->DispSquare(9, 6, "STATUS");
#endif

    settingKanji[0]->SetColor(7);
    settingKanji[0]->SetAlpha(alpha);
    settingKanji[0]->SetClm(MENU_TEXT_COLUMNS, 0, 0, 1);
    settingKanji[0]->Extract(breedingMenuStr);
    for (i = 0; i < 6; i++) {
        settingKanji[0]->SetPos(350.0f, i * 20 + 52);
        settingKanji[0]->MakePacket(i, 1);
    }

    g = saveData->GetGrowth(game->server);
    if (exceptionDisp == 2) {
        f = &foodTbl[impi - 26];
        if (f->size < 0) {
            font->SetColor(23);
        }
        else if (f->size > 0) {
            font->SetColor(20);
        }
        else {
            font->SetColor(7);
        }
        font->SetAlpha(alpha);
        font->SetPos(434.0f, 52.0f);
        font->MakeSignedNum(3, g->size + f->size * waitCount);

        if (f->smell < 0) {
            font->SetColor(23);
        }
        else if (f->smell > 0) {
            font->SetColor(20);
        }
        else {
            font->SetColor(7);
        }
        font->SetAlpha(alpha);
        font->SetPos(434.0f, 72.0f);
        font->MakeSignedNum(3, g->smell + f->smell * waitCount);

        if (f->crooked < 0) {
            font->SetColor(23);
        }
        else if (f->crooked > 0) {
            font->SetColor(20);
        }
        else {
            font->SetColor(7);
        }
        font->SetAlpha(alpha);
        font->SetPos(434.0f, 92.0f);
        font->MakeSignedNum(3, g->crooked + f->crooked * waitCount);

        if (f->cruel < 0) {
            font->SetColor(23);
        }
        else if (f->cruel > 0) {
            font->SetColor(20);
        }
        else {
            font->SetColor(7);
        }
        font->SetAlpha(alpha);
        font->SetPos(434.0f, 112.0f);
        font->MakeSignedNum(3, g->cruel + f->cruel * waitCount);

        if (f->iq < 0) {
            font->SetColor(23);
        }
        else if (f->iq > 0) {
            font->SetColor(20);
        }
        else {
            font->SetColor(7);
        }
        font->SetAlpha(alpha);
        font->SetPos(434.0f, 132.0f);
        font->MakeSignedNum(3, g->iq + f->iq * waitCount);

        if (f->pure < 0) {
            font->SetColor(23);
        }
        else if (f->pure > 0) {
            font->SetColor(20);
        }
        else {
            font->SetColor(7);
        }
        font->SetAlpha(alpha);
        font->SetPos(434.0f, 152.0f);
        font->MakeSignedNum(3, g->pure + f->pure * waitCount);
    }
    else {
        font->SetColor(7);
        font->SetAlpha(alpha);
        font->SetPos(434.0f, 52.0f);
        font->MakeSignedNum(3, g->size);
        font->SetPos(434.0f, 72.0f);
        font->MakeSignedNum(3, g->smell);
        font->SetPos(434.0f, 92.0f);
        font->MakeSignedNum(3, g->crooked);
        font->SetPos(434.0f, 112.0f);
        font->MakeSignedNum(3, g->cruel);
        font->SetPos(434.0f, 132.0f);
        font->MakeSignedNum(3, g->iq);
        font->SetPos(434.0f, 152.0f);
        font->MakeSignedNum(3, g->pure);
    }

    if (exceptionDisp == 2) {
        x = 257;
        y = (ml->select - ml->dy) * 20 + 54;
        menuWindowPr->SetColor(7);
        menuWindowPr->SetAlpha(alpha);
        menuWindowPr->SetPos(x, y - 16);
        menuWindowPr->DispSquare(2, 1, 0);
        menuWindowPr->DispSelectCursol(x, y, 2, ml->select - ml->dy, alpha, 6);
        font->SetColor(22);
        font->SetAlpha(alpha);

        font->SetPos(x + 20, y);
        font->MakeNum(0, 2, waitCount);
    }
}

// Opens the chosen line; traders describe an offer instead
void ccMenuCtrl::TalkMenu()
{
    ccCharBaseParam* base;
    ccEvMsgData** msgp;
    ccEvMsgData* msg;
#ifndef VERSION_JP
    int tf;
    int i;
#endif
    ccItemList* il;
    char str[3][62];
    char strN[33];
    int ln;
    int mn;
    switch (proccess) {
    case 0:
        if (ccCheckTarget(cmndTarget)) {
            base = cmndTarget->GetBaseParam();
            if (base->msg) {
                cmndTarget->EntryAffect(plw.pw, 15, 0, 0, 0);
                msgp = (ccEvMsgData**)base->msg;

                if (base->type & 4) {
#ifdef VERSION_JP
                    msg = &msgp[saveData->CheckTalkNum(base->id)][talkNum];
                    OpenEvMsg(msg, cmndTarget->base->name, -31, base->id * 2 + 1);
#elif defined(VERSION_US)
                    msg = &msgp[saveData->talkNum[base->id]][talkNum];
                    OpenEvMsg(msg, cmndTarget->base->name, -31, base->id * 2 + 1);
#else
                    msg = &msgp[saveData->CheckTalkNum(base->id)][talkNum];
                    OpenEvMsg(msg, CharBaseName(cmndTarget), -31, base->id * 2 + 1);
#endif
                }
                else if (base->type & 8) {
                    if (base->id >= 66 && base->id < 80) {
#ifndef VERSION_JP
                        if (!talkTradeFlag) { // Next list that still has stock
                            tf = talkNum;
                            talkNum = -1;
                            for (i = 0; i < 3; i++) {
                                tf++;
                                if (tf > 2) {
                                    tf = 0;
                                }
                                if (TpcTradeSW(saveData, base->id - 66, tf)) {
                                    talkNum = tf;
                                    break;
                                }
                            }
                        }
#endif

                        if (talkNum >= 0) {
#ifndef VERSION_JP
                            talkTradeFlag = 0;
#endif
                            il = tpcTradeList[base->id - 66][talkNum];

                            ln = 0;
                            str[0][0] = 0;
                            str[1][0] = 0;
                            str[2][0] = 0;
                            mn = 0;
                            {
                                int i;
                                for (i = 1; i < 3; i++) {
                                    if (il[i].category >= 0) {
                                        mn++;
                                    }
                                }
                            }

#if defined(VERSION_JP) || defined(VERSION_KR)
                            strcat(str[ln], "#G");
#else
                            strcpy(str[ln], ccKanjiStrSeparate(tpcTalkStr, 0));
                            dec2sjis(il[0].num, strN, 16, 0);
                            strcat(str[ln], strN);
                            strcat(str[ln], " #G");
                            strcat(str[ln], ccGetItemName(il[0].category, il[0].id));
                            strcat(str[ln], ccKanjiStrSeparate(tpcTalkStr, 1));
                            ln++;

                            dec2sjis(il[1].num, strN, 16, 0);
                            strcpy(str[ln], strN);
                            strcat(str[ln], " #G");
#endif
                            strcat(str[ln], ccGetItemName(il[1].category, il[1].id));
#if defined(VERSION_JP) || defined(VERSION_KR)
                            strcat(str[ln], "#W");
                            dec2sjis(il[1].num, strN, 16, 0);
                            strcat(str[ln], strN);
#endif
                            if (mn == 1) {
#if defined(VERSION_JP) || defined(VERSION_KR)
                                strcat(str[ln], ccKanjiStrSeparate(tpcTalkStr, 1));
                                ln++;
#else
                                strcat(str[ln], "#W.");
#endif
                            }
                            else {
#if defined(VERSION_JP) || defined(VERSION_KR)
                                strcat(str[ln], ccKanjiStrSeparate(tpcTalkStr, 0));
#else
                                strcat(str[ln], "#W, ");
#endif
                            }

                            if (mn >= 2) {
#if defined(VERSION_JP) || defined(VERSION_KR)
                                strcat(str[ln], "#G");
                                strcat(str[ln], ccGetItemName(il[2].category, il[2].id));
                                strcat(str[ln], "#W");
                                ln++;
#endif
                                dec2sjis(il[2].num, strN, 16, 0);
                                strcat(str[ln], strN);
#if defined(VERSION_US) || defined(VERSION_PAL)
                                strcat(str[ln], " #G");
                                strcat(str[ln], ccGetItemName(il[2].category, il[2].id));
#endif

                                if (mn == 2) {
#if defined(VERSION_JP) || defined(VERSION_KR)
                                    strcat(str[ln], ccKanjiStrSeparate(tpcTalkStr, 1));
                                    ln++;
#else
                                    strcat(str[ln], "#W.");
#endif
                                }
                                else {
#if defined(VERSION_JP) || defined(VERSION_KR)
                                    strcat(str[ln], ccKanjiStrSeparate(tpcTalkStr, 0));
#else
                                    strcat(str[ln], "#W,");
#endif
                                }

#if defined(VERSION_US) || defined(VERSION_PAL)
                                ln++;
#endif
                            }

                            if (mn == 3) {
#if defined(VERSION_JP) || defined(VERSION_KR)
                                strcat(str[ln], "#G");
                                strcat(str[ln], ccGetItemName(il[3].category, il[3].id));
                                strcat(str[ln], "#W");
#endif
                                dec2sjis(il[3].num, strN, 16, 0);
#if defined(VERSION_JP) || defined(VERSION_KR)
                                strcat(str[ln], strN);
                                strcat(str[ln], ccKanjiStrSeparate(tpcTalkStr, 1));
                                ln++;
#else
                                strcpy(str[ln], strN);
                                strcat(str[ln], " #G");
                                strcat(str[ln], ccGetItemName(il[3].category, il[3].id));
                                strcat(str[ln], "#W.");
#endif
                            }

#if defined(VERSION_JP) || defined(VERSION_KR)
                            strcpy(str[ln], "#G");
                            strcat(str[ln], ccGetItemName(il[0].category, il[0].id));
                            strcat(str[ln], "#W");
                            dec2sjis(il[0].num, strN, 16, 0);
                            strcat(str[ln], strN);
                            strcat(str[ln], ccKanjiStrSeparate(tpcTalkStr, 2));
#endif

                            ccMsgData m;

                            m.emode = 0;
                            m.str[0] = 0;
                            m.str[1] = str[0];
                            m.str[2] = str[1];
                            m.str[3] = str[2];
#if defined(VERSION_KR) || defined(VERSION_PAL)
                            OpenTalk(&m, CharBaseName(cmndTarget));
#else
                            OpenTalk(&m, cmndTarget->base->name);
#endif
                        }
                        else {
                            ccMsgData m;
                            m.emode = 0;
                            m.str[0] = 0;
                            m.str[1] = ccKanjiStrSeparate(tradeMenuHelp[6], 0);
                            m.str[2] = ccKanjiStrSeparate(tradeMenuHelp[6], 1);
                            m.str[3] = ccKanjiStrSeparate(tradeMenuHelp[6], 2);
#if defined(VERSION_KR) || defined(VERSION_PAL)
                            OpenTalk(&m, CharBaseName(cmndTarget));
#else
                            OpenTalk(&m, cmndTarget->base->name);
#endif
                        }
                    }
                    else {
#ifdef VERSION_JP
                        msg = &msgp[saveData->CheckTalkNum(0) + 1][talkNum];
                        OpenTalk(msg, cmndTarget->base->name);
#else
                        int tn;
                        tn = 1;
                        if (talkLoopCnt < 3) {
                            tn = talkNum + (saveData->CheckTalkNum(0) + 1) * 3;
                            talkLoopCnt++;
                            talkNum++;
                            if (talkNum > 2) {
                                talkNum = 0;
                            }
                        }
                        msg = msgp[tn];
#ifdef VERSION_US
                        OpenTalk(msg, cmndTarget->base->name);
#else
                        OpenTalk(msg, CharBaseName(cmndTarget));
#endif
#endif
                    }
                }

#if defined(VERSION_KR) || defined(VERSION_PAL)
                else if (base->type & 0x18001F00) {
                    if (base->type & 0x08000000) {
                        if (pgRaceAdult < 3 || saveData->mailList[324] < 3) {
                            msg = &msgp[game->server][talkNum];
                        }
                        else {
                            msg = breedRaceMsg0;
                        }
                    }
                    else {
                        msg = &msgp[game->server][talkNum];
                    }
                    OpenTalk(msg, CharBaseName(cmndTarget));
                }
#else
                else if (base->type & 0x08001F00) {
                    msg = &msgp[game->server][talkNum];
                    OpenTalk(msg, cmndTarget->base->name);
                }
#endif
                else {
                    msg = &((ccEvMsgData*)msgp)[talkNum];
#if defined(VERSION_KR) || defined(VERSION_PAL)
                    OpenEvMsg(msg, CharBaseName(cmndTarget), ccCheckVoiceGrp(base->id), talkNum);
#else
                    OpenEvMsg(msg, cmndTarget->base->name, ccCheckVoiceGrp(base->id), talkNum);
#endif
                }
            }
            else {
                BackMenu();
            }
        }
        else {
            CloseMenu();
        }
        proccess++;
        break;
    case 1:
#ifndef VERSION_JP
        if (ccCheckTarget(cmndTarget) == 0) {
            CloseMenu();
            break;
        }
#endif

        if (ccMsg->Check(1)) {
            BackMenu();
        }
        break;
    }
}

// Saved trade lists; town traders 66..79 have three fixed deals
void ccMenuCtrl::TradeMenu()
{
    ccMenuList* ml;
    int i;
    short is[40];
    short ts[16];
    int isn;
    int tsn;
    ccItemList* isil;
    ccItemList* tsil;
    ccItemList* il;
    int tf;
    ccCharBaseParam* base;
#if defined(VERSION_US) || defined(VERSION_JP)
    int id;
#endif
    ccMsgData m;

    ml = &menuList[menu];
    isn = 0;
    tsn = 0;
    tf = 0;
    isil = saveData->GetItemList(0);
    il = isil;
    for (i = 0; i < 40; il++, i++) {
        is[i] = -1;
        if (il->category >= 0 && il->category != 15 && il->id >= 0) {
            is[isn] = i;
            isn++;
        }
    }

    if (!cmndTargetPrev) {
#ifdef VERSION_JP
        proccess = 10;
#else
        proccess = 100;
#endif
    }
    else {
        base = BaseOf(cmndTargetPrev);
        if (base->type & 4) {
            tsil = saveData->GetSpcTradeList(base->id - 1);
        }
        else if (base->type & 0x02000018) {
            if (base->id >= 66 && base->id < 80) {
                tsil = tpcTradeList[base->id - 66][0];
                tf = 1;
            }
            else {
#if defined(VERSION_KR) || defined(VERSION_PAL)
                tsil = saveData->GetNpcTradeList(base->id);
#else
                if (base->id >= 145 && base->id < 154) {
                    id = base->id - 109;
                }
                else {
                    id = base->id - 30;
                }

                tsil = saveData->npcTradeList[id];
#endif
            }
        }

        if (!tf) {
            il = tsil;
            for (i = 0; i < 16; il++, i++) {
                ts[i] = -1;
                if (il->category >= 0 && il->category != 15 && il->id >= 0) {
                    ts[tsn] = i;
                    tsn++;
                }
            }
        }
        else {
            for (i = 0; i < 16; i++) {
                ts[i] = -1;
                if (i < 3) {
                    il = &tsil[i * 4];
#if defined(VERSION_KR) || defined(VERSION_PAL)
                    if (il->category >= 0 && il->category != 15 && il->id >= 0 && TpcTradeSW(saveData, base->id - 66, i)) {
                        ts[tsn] = i;
                        tsn++;
                    }
#else
                    if (il->category >= 0 && il->category != 15 && il->id >= 0) {
                        if (TpcTradeSW(saveData, base->id - 66, i)) {
                            ts[tsn] = i;
                            tsn++;
                        }
                    }
#endif
                }
            }
        }
    }

    switch (proccess) {
    case 0:
#ifndef VERSION_JP
        talkTradeFlag = 1;
#endif
        ml->disp = 4;
        if (isn == 0) {
            proccess = 20;
            break;
        }
        if (tsn == 0) {
            proccess = 30;
            break;
        }

        if (ml->index == 0) {
            temp[0] = 0;
            temp[1] = 0;
            temp[2] = 0;
            temp[3] = 0;
            temp[4] = 0;
            temp[5] = 0;
            temp[6] = 0;
            temp[7] = 0;
            drainItem[0] = -1;
            drainItem[1] = -1;
            drainItem[2] = -1;
            drainItem[3] = -1;
#ifdef VERSION_PAL
            OpenInfo3(ccKanjiStrSeparate(tradeMenuHelp[0], 0), ccKanjiStrSeparate(tradeMenuHelp[0], 1), ccKanjiStrSeparate(tradeMenuHelp[0], 2), -1, -1);
#else
            OpenInfo2(ccKanjiStrSeparate(tradeMenuHelp[0], 0), ccKanjiStrSeparate(tradeMenuHelp[0], 1));
#endif
        }

        bgStatus = 1;
        if (!still) {
            ccSleepAllThread();
            StillOn();
        }

        ml->my = 0;
        ml->y = 0;
        exceptionDisp = 0;
        proccess++;
        break;
    case 1:
        if (ml->index == 0) {
            if (ccMsg->Check(0)) {
                ccMsg->Close();
                waitCount = 0;
                ml->index = 1;
                proccess++;
            }
            break;
        }

        waitCount = 6;
        proccess++;
        break;
    case 2:
        if (waitCount++ > 6) {
            ml->my = tsn;
            if (tsn < 8) {
                ml->y = tsn;
            }
            else {
                ml->y = 8;
            }

            menuStatus = 1;
            exceptionDisp = 1;
            menuWindow->InitCursol(0);
            menuWindowPr->InitCursol(0);
            proccess++;
        }
        break;
    case 3:
        ml->select = temp[4];
        ml->dy = temp[5];
        SelectScr(0, 0, 0);
        temp[4] = ml->select;
        temp[5] = ml->dy;
        if (tf) {
            il = &tsil[ts[temp[4]] * 4];
        }
        else {
            il = &tsil[ts[temp[4]]];
        }

        if (ccSys->pad[0].push & 0x10) {
            if (il->category >= 0 && il->category < 10) {
                ccSeOn(18);
                itemNum = (il->category << 16) | il->id;
#ifdef VERSION_JP
                ChangeMenu(62);
#else
                ChangeMenu(64);
#endif
                break;
            }
        }

        i = OkCancelPush();
        if (i == saveData->assignPADcancel) {
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
            proccess = 100;
        }
        else if (i == saveData->assignPADok) {
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
            drainItem[0] = (il->category << 16) | (il->id & 0xFFFF);
            temp[0] = il->num;
            menuStatus = 3;
            ml->index = 0;
#ifdef VERSION_JP
            ChangeMenu(47);
#else
            ChangeMenu(49);
            break;
#endif
        }

        m.emode = 0x100;
        SetItemHelp(&m, il->category, il->id);
        ccMsg->DispMsg(&m, 0);
        break;
    case 20:
        bgStatus = 1;
        if (!still) {
            ccSleepAllThread();
            StillOn();
        }

        ccMsg->OpenInfo(ccKanjiStrSeparate(tradeMenuHelp[3], 0), 0, 0, 0, -1, -1);
        proccess++;
        break;
    case 21:
        if (ccMsg->Check(0)) {
            ccMsg->Close();
            proccess = 100;
        }
        break;
    case 30:
        bgStatus = 1;
        if (!still) {
            ccSleepAllThread();
            StillOn();
        }

        ccMsg->OpenInfo(ccKanjiStrSeparate(tradeMenuHelp[3], 0), 0, 0, 0, -1, -1);
        proccess++;
        break;
    case 31:
        if (ccMsg->Check(0)) {
            ccMsg->Close();
            proccess = 100;
        }
        break;
    case 40:
        bgStatus = 1;
        if (!still) {
            ccSleepAllThread();
            StillOn();
        }

#ifdef VERSION_PAL
        ccOpenInfoStr(tradeMenuHelp[4]);
#else
        OpenInfo2(ccKanjiStrSeparate(tradeMenuHelp[4], 0), ccKanjiStrSeparate(tradeMenuHelp[4], 1));
#endif
        proccess++;
        break;
    case 41:
        if (ccMsg->Check(0)) {
            ccMsg->Close();
            proccess = 100;
        }
        break;
    case 100:
        menuStatus = 3;
        bgStatus = 3;
        ml->index = 0;
        exceptionDisp = 0;
        ccChangeCmndTarget(cmndTargetPrev);
        if (mode == 1 && still == 1) {
            ccWakeAllThread();
            Disp();
            ccBreathThread(1);
            StillOff();
        }

        BackMenu();
        break;
    }
}

void ccMenuCtrl::TradeSubMenu()
{
    ccMenuList* ml;
    int i;
    short is[40];
    short ts[16];
    int isn;
    int tsn;
    ccItemList* isil;
    ccItemList* tsil;
    ccItemList* il;
    int tf;

    ml = &menuList[menu];
    isn = 0;
    tsn = 0;
    tf = 0;
    isil = saveData->GetItemList(0);
    il = isil;
    for (i = 0; i < 40; i++) {
        is[i] = -1;
        if (il->category >= 0 && il->category != 15 && il->id >= 0) {
            is[isn] = i;
            isn++;
        }

        il++;
    }

    if (!cmndTargetPrev) {
#ifdef VERSION_JP
        proccess = 10;
#else
        proccess = 100;
#endif
    }
    else {
        ccCharBaseParam* base;
        int id;

        base = BaseOf(cmndTargetPrev);
        if (base->type & 4) {
            tsil = saveData->GetSpcTradeList(base->id - 1);
        }
        else if (base->type & 0x02000018) {
            if (base->id >= 66 && base->id < 80) {
                tsil = tpcTradeList[base->id - 66][0];
                tf = 1;
            }
            else {
#if defined(VERSION_KR) || defined(VERSION_PAL)
                tsil = saveData->GetNpcTradeList(base->id);
#else
                if (base->id >= 145 && base->id < 154) {
                    id = base->id - 109;
                }
                else {
                    id = base->id - 30;
                }

                tsil = saveData->npcTradeList[id];
#endif
            }
        }

        if (!tf) {
            il = tsil;
            for (i = 0; i < 16; i++) {
                ts[i] = -1;
                if (il->category >= 0 && il->category != 15 && il->id >= 0) {
                    ts[tsn] = i;
                    tsn++;
                }

                il++;
            }
        }
        else {
            for (i = 0; i < 16; i++) {
                ts[i] = -1;
                if (i < 3) {
                    il = &tsil[i * 4];
#ifdef VERSION_PAL
                    if (il->category >= 0 && il->category != 15 && il->id >= 0 && TpcTradeSW(saveData, base->id - 66, i)) {
                        ts[tsn] = i;
                        tsn++;
                    }
#else
                    if (il->category >= 0 && il->category != 15 && il->id >= 0) {
                        if (TpcTradeSW(saveData, base->id - 66, i)) {
                            ts[tsn] = i;
                            tsn++;
                        }
                    }
#endif
                }
            }
        }
    }

    switch (proccess) {
    case 0:
        ml->disp = 4;
        if (ml->index == 0) {
#if defined(VERSION_JP) || defined(VERSION_KR)
            OpenInfo2(ccKanjiStrSeparate(tradeMenuHelp[1], 0), ccKanjiStrSeparate(tradeMenuHelp[1], 1));
#else
            OpenInfo3(ccKanjiStrSeparate(tradeMenuHelp[1], 0), ccKanjiStrSeparate(tradeMenuHelp[1], 1), ccKanjiStrSeparate(tradeMenuHelp[1], 2), -1, -1);
#endif
        }

        ml->my = 0;
        ml->y = 0;
        exceptionDisp = 0;
        proccess++;
        break;
    case 1:
        if (ml->index == 0) {
            if (ccMsg->Check(0)) {
                ccMsg->Close();
                waitCount = 0;
                ml->index = 1;
                proccess++;
            }
            break;
        }

        waitCount = 6;
        proccess++;
        break;
    case 2:
        if (waitCount++ > 6) {
            ml->my = isn;
            if (isn < 8) {
                ml->y = isn;
            }
            else {
                ml->y = 8;
            }

            menuStatus = 1;
            exceptionDisp = 2;
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
            proccess++;
        }
        break;
    case 3:
        ml->select = temp[6];
        ml->dy = temp[7];
        SelectScr(0, 0, 0);
        temp[6] = ml->select;
        temp[7] = ml->dy;
        il = &isil[is[temp[6]]];
        if (ccSys->pad[0].push & 0x10) {
            if (il->category >= 0 && il->category < 10) {
                ccSeOn(18);
                itemNum = (il->category << 16) | il->id;
#ifdef VERSION_JP
                ChangeMenu(62);
#else
                ChangeMenu(64);
#endif
                break;
            }
        }

#ifdef VERSION_JP
        i = OkCancelPush();
#else
        i = 0;
        if (ccSys->pad[0].repeat & saveData->assignPADcancel) {
            i = saveData->assignPADcancel;
        }

        if (ccSys->pad[0].repeat & saveData->assignPADok) {
            i = saveData->assignPADok;
        }
#endif

        if (i == saveData->assignPADcancel) {
            int in;

#ifdef VERSION_JP
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
#else
            int cf;
#endif

            in = (il->category << 16) | (il->id & 0xFFFF);
#ifndef VERSION_JP
            cf = 0;
#endif
            if (drainItem[1] == in) {
#ifndef VERSION_JP
                cf = 1;
#endif
                temp[1]--;
                if (temp[1] <= 0) {
                    drainItem[1] = -1;
                    temp[1] = 0;
                }
            }
            else if (drainItem[2] == in) {
#ifndef VERSION_JP
                cf = 1;
#endif
                temp[2]--;
                if (temp[2] <= 0) {
                    drainItem[2] = -1;
                    temp[2] = 0;
                }
            }
            else if (drainItem[3] == in) {
#ifndef VERSION_JP
                cf = 1;
#endif
                temp[3]--;
                if (temp[3] <= 0) {
                    drainItem[3] = -1;
                    temp[3] = 0;
                }
            }

#ifdef VERSION_JP
            else {
                proccess = 100;
            }
#else
            else if (ccSys->pad[0].push & saveData->assignPADcancel) {
                cf = 1;
                proccess = 100;
            }

            if (cf) {
                menuWindow->InitCursol(1);
                menuWindowPr->InitCursol(1);
                ccSeOn(19);
            }
#endif
        }
        else if (i == saveData->assignPADok) {
#ifdef VERSION_JP
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
#else
            int cf;

            cf = 0;
#endif
            if (tf) {
                int n;
                int j;
                int ca;
                int id;

                il = &tsil[ts[temp[4]] * 4] + 1;
                n = 0;
                for (i = 0; i < 3; i++) {
                    if (il[i].category < 0 || il[i].id < 0 || il[i].num <= 0) {
                        n++;
                    }
                    else {
                        for (j = 0; j < 3; j++) {
                            ca = drainItem[j + 1] >> 16;
                            id = drainItem[j + 1] & 0xFFFF;
                            if (ca == il[i].category && id == il[i].id && il[i].num <= temp[j + 1]) {
                                n++;
                                break;
                            }
                        }
                    }
                }

                if (n >= 3) {
#ifdef VERSION_JP
                    menuStatus = 3;
                    proccess++;
                    break;
#else
                    if (ccSys->pad[0].push & saveData->assignPADok) {
                        menuWindow->InitCursol(1);
                        menuWindowPr->InitCursol(1);
                        ccSeOn(18);
                        menuStatus = 3;
                        proccess++;
                        break;
                    }

                    cf = -1;
#endif
                }

#ifndef VERSION_JP
                else {
                    cf++;
                }
#endif
            }
            else {
                int rate0;
                int rate1;
                int rate2;
                int rate3;
                int pr0;
                int pr1;
                int pr2;
                int pr3;
                ccCharBaseParam* base;
                int fs;
                int id;

                rate0 = 10;
                rate1 = 10;
                rate2 = 10;
                rate3 = 10;
                pr0 = temp[0] * ccGetItemPrice(drainItem[0] >> 16, drainItem[0] & 0xFFFF);
                pr1 = 0;
                pr2 = 0;
                pr3 = 0;
                if (drainItem[1] != drainItem[0]) {
                    pr1 = temp[1] * ccGetItemPrice(drainItem[1] >> 16, drainItem[1] & 0xFFFF);
                }

                if (drainItem[2] != drainItem[0]) {
                    pr2 = temp[2] * ccGetItemPrice(drainItem[2] >> 16, drainItem[2] & 0xFFFF);
                }

                if (drainItem[3] != drainItem[0]) {
                    pr3 = temp[3] * ccGetItemPrice(drainItem[3] >> 16, drainItem[3] & 0xFFFF);
                }

                if ((cmndTargetPrev->base->type & 4) && cmndTargetPrev->base->id == 1) {
                    if ((drainItem[1] >> 16) == 14 && (drainItem[1] & 0xFFFF) == 10) {
                        pr1 = temp[1] * 50000;
                    }

                    if ((drainItem[2] >> 16) == 14 && (drainItem[2] & 0xFFFF) == 10) {
                        pr2 = temp[2] * 50000;
                    }

                    if ((drainItem[3] >> 16) == 14 && (drainItem[3] & 0xFFFF) == 10) {
                        pr3 = temp[3] * 50000;
                    }
                }

                if (cmndTargetPrev) {
                    base = BaseOf(cmndTargetPrev);
                    if (base->type & 4) {
                        rate0 = ccGetItemTradeRate(spcTradeRateTbl[base->id - 1], drainItem[0] >> 16, drainItem[0] & 0xFFFF);
                        rate1 = ccGetItemTradeRate(spcTradeRateTbl[base->id - 1], drainItem[1] >> 16, drainItem[1] & 0xFFFF);
                        rate2 = ccGetItemTradeRate(spcTradeRateTbl[base->id - 1], drainItem[2] >> 16, drainItem[2] & 0xFFFF);
                        rate3 = ccGetItemTradeRate(spcTradeRateTbl[base->id - 1], drainItem[3] >> 16, drainItem[3] & 0xFFFF);
                        fs = ((ccSpcParam*)cmndTargetPrev->personality)->friendship / 200;
                        if (fs > 5) {
                            fs = 5;
                        }

                        rate1 += fs;
                        rate2 += fs;
                        rate3 += fs;
                    }
                    else if (base->type & 0x02000018) {
#if defined(VERSION_KR) || defined(VERSION_PAL)
                        id = saveData->GetNpcTradeListIndex(base->id);
#else
                        if (base->id >= 145 && base->id < 154) {
                            id = base->id - 109;
                        }
                        else {
                            id = base->id - 30;
                        }
#endif

                        rate0 = ccGetItemTradeRate(npcTradeRateTbl[id], drainItem[0] >> 16, drainItem[0] & 0xFFFF);
                        rate1 = ccGetItemTradeRate(npcTradeRateTbl[id], drainItem[1] >> 16, drainItem[1] & 0xFFFF);
                        rate2 = ccGetItemTradeRate(npcTradeRateTbl[id], drainItem[2] >> 16, drainItem[2] & 0xFFFF);
                        rate3 = ccGetItemTradeRate(npcTradeRateTbl[id], drainItem[3] >> 16, drainItem[3] & 0xFFFF);
                    }
                }

                pr0 *= rate0;
                pr1 *= rate1;
                pr2 *= rate2;
                pr3 *= rate3;
                if (pr0 <= pr1 + pr2 + pr3) {
#ifdef VERSION_JP
                    menuStatus = 3;
                    proccess++;
                    break;
#else
                    if (ccSys->pad[0].push & saveData->assignPADok) {
                        menuWindow->InitCursol(1);
                        menuWindowPr->InitCursol(1);
                        ccSeOn(18);
                        menuStatus = 3;
                        proccess++;
                        break;
                    }

                    cf = -1;
#endif
                }

#ifndef VERSION_JP
                else {
                    cf++;
                }
#endif
            }

#ifdef VERSION_JP
            int in;

            il = &isil[is[temp[6]]];
            in = (il->category << 16) | (il->id & 0xFFFF);
            if (drainItem[1] == in) {
                if (temp[1] < il->num) {
                    temp[1]++;
                }
            }
            else if (drainItem[2] == in) {
                if (temp[2] < il->num) {
                    temp[2]++;
                }
            }
            else if (drainItem[3] == in) {
                if (temp[3] < il->num) {
                    temp[3]++;
                }
            }
            else if (drainItem[1] == -1) {
                drainItem[1] = in;
                temp[1] = 1;
            }
            else if (drainItem[2] == -1) {
                drainItem[2] = in;
                temp[2] = 1;
            }
            else if (drainItem[3] == -1) {
                drainItem[3] = in;
                temp[3] = 1;
            }
#else
            if (cf >= 0) {
                int in;

                il = &isil[is[temp[6]]];
                in = (il->category << 16) | (il->id & 0xFFFF);
                if (drainItem[1] == in) {
                    if (temp[1] < il->num) {
                        temp[1]++;
                        cf++;
                    }
                }
                else if (drainItem[2] == in) {
                    if (temp[2] < il->num) {
                        temp[2]++;
                        cf++;
                    }
                }
                else if (drainItem[3] == in) {
                    if (temp[3] < il->num) {
                        temp[3]++;
                        cf++;
                    }
                }
                else if (drainItem[1] == -1) {
                    drainItem[1] = in;
                    temp[1] = 1;
                    cf++;
                }
                else if (drainItem[2] == -1) {
                    drainItem[2] = in;
                    temp[2] = 1;
                    cf++;
                }
                else if (drainItem[3] == -1) {
                    drainItem[3] = in;
                    temp[3] = 1;
                    cf++;
                }

                if (cf >= 2) {
                    menuWindow->InitCursol(1);
                    menuWindowPr->InitCursol(1);
                    ccSeOn(18);
                }
            }
#endif
        }

        {
            ccMsgData m;

            il = &isil[is[temp[6]]];
            m.emode = 0x100;
            SetItemHelp(&m, il->category, il->id);
            ccMsg->DispMsg(&m, 0);
        }
        break;
    case 4:
        if (menuStatus == 0) {
            exceptionDisp = 3;
            menuStatus = 1;
            ml->disp = 11;
            ml->x = 6;
            ml->y = 2;
            ml->select = 0;
            waitCount = 0;
            SetKanji(menuKanji, dialogDefault);
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
            OpenInfo1(ccKanjiStrSeparate(tradeMenuHelp[2], 0));
            proccess++;
        }
        break;
    case 5:
#ifdef VERSION_JP
        Select(0, 0);
#else
        Select(0, 0, 0);
#endif
        i = OkCancelPush();
        if (i == saveData->assignPADcancel) {
            menuStatus = 3;
            ccMsg->Close();
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
            proccess = 100;
        }
        else if (i == saveData->assignPADok) {
            ccMsg->Close();
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
            if (ml->select == 1) {
                menuStatus = 3;
                proccess = 100;
            }
            else {
                menuStatus = 3;
                proccess++;
            }
        }
        break;
    case 6:
        if (menuStatus == 0) {
            int in0;
            int in1;
            int in2;
            int in3;

            in0 = saveData->GetItemNum(0, drainItem[0] >> 16, drainItem[0] & 0xFFFF);
            in1 = saveData->GetItemNum(0, drainItem[1] >> 16, drainItem[1] & 0xFFFF);
            in2 = saveData->GetItemNum(0, drainItem[2] >> 16, drainItem[2] & 0xFFFF);
            in3 = saveData->GetItemNum(0, drainItem[3] >> 16, drainItem[3] & 0xFFFF);
            if (in0 + temp[0] > 99) {
                ml->index = 0;
                waitCount = 5;
                proccess = 40;
                break;
            }

#ifdef VERSION_PAL
            if (saveData->GetItemSlot(0) < 0 && in0 <= 0 && (in1 == 0 || in1 - temp[1] > 0) && (in2 == 0 || in2 - temp[2] > 0) && (in3 == 0 || in3 - temp[3] > 0)) {
                ml->index = 0;
                waitCount = 4;
                proccess = 40;
                break;
            }
#else
            if (saveData->GetItemSlot(0) < 0 && in0 <= 0) {
                if ((in1 == 0 || in1 - temp[1] > 0) && (in2 == 0 || in2 - temp[2] > 0) && (in3 == 0 || in3 - temp[3] > 0)) {
                    ml->index = 0;
                    waitCount = 4;
                    proccess = 40;
                    break;
                }
            }
#endif

            if (drainItem[1] >= 0) {
                saveData->DelItem(0, drainItem[1] >> 16, drainItem[1] & 0xFFFF, temp[1]);
            }

            if (drainItem[2] >= 0) {
                saveData->DelItem(0, drainItem[2] >> 16, drainItem[2] & 0xFFFF, temp[2]);
            }

            if (drainItem[3] >= 0) {
                saveData->DelItem(0, drainItem[3] >> 16, drainItem[3] & 0xFFFF, temp[3]);
            }

            saveData->AddItem(0, drainItem[0] >> 16, drainItem[0] & 0xFFFF, temp[0]);
#ifdef VERSION_JP
            ccSeOn(73);
            AddTradeCount(cmndTargetPrev->base->type, cmndTargetPrev->base->id);
#elif defined(VERSION_US)
            ccSeOn(74);
            AddTradeCount(cmndTargetPrev->base->type, cmndTargetPrev->base->id);
#else
            ccSeOn(74);
            AddTradeCount(CharBaseType(cmndTargetPrev), CharBaseIdNoCSE(cmndTargetPrev));
#endif
            cmndTargetPrev->EntryAffect(plw.pw, 0, 0, 0, 0);
            {
                ccCharBaseParam* base;
#ifndef VERSION_PAL
                int id;
#endif
                char str[39];

                base = BaseOf(cmndTargetPrev);
                if (base->type & 4) {
                    saveData->DelSpcTradeList(base->id - 1, ts[temp[4]]);
                }
                else if (base->type & 0x02000018) {
                    if (!tf) {
#if defined(VERSION_KR) || defined(VERSION_PAL)
                        saveData->DelNpcTradeList(base->id, ts[temp[4]]);
#else
                        if (base->id >= 145 && base->id < 154) {
                            id = base->id - 109;
                        }
                        else {
                            id = base->id - 30;
                        }

                        saveData->DelNpcTradeList(id, ts[temp[4]]);
#endif
                    }
                    else {
                        SetTpcTradeSW(saveData, base->id - 66, ts[temp[4]], 0);
                    }
                }

#if defined(VERSION_JP) || defined(VERSION_KR)
                strcpy(str, "#G");
#else
                strcpy(str, ccKanjiStrSeparate(getItemMenuStr, 0));
                strcat(str, "#G");
#endif
                strcat(str, ccGetItemName(drainItem[0] >> 16, drainItem[0] & 0xFFFF));
#ifdef VERSION_PAL
                strcat(str, LOCALIZED("#W!", "#W !", "#W!", "#W!", "#W!"));
#elif defined(VERSION_US)
                strcat(str, "#W!");
#else
                strcat(str, ccKanjiStrSeparate(getItemMenuStr, 0));
#endif
                ccMsg->OpenInfo(str, 0, 0, 0, -1, -1);
            }

            proccess++;
        }
        break;
    case 7:
        if (ccMsg->Check(0)) {
            ccMsg->Close();
            ml->index = 0;
            if (cmndTargetPrev->base->type & 4) {
                bgStatus = 1;
                waitCount = 0;
                proccess++;
            }
            else {
                CloseMenu();
            }
        }
        break;
    case 8:
        if (waitCount++ > 8) {
            proccess = 10;
        }
        break;
    case 10:
        // A party member returns offered gifts with thanks
        for (int i = 1; i <= 3; i++) {
            int ca;
            int in;
#if defined(VERSION_JP) || defined(VERSION_KR)
            char str[2][64];
#else
            char str[64];
#endif

            if (drainItem[i] >= 0) {
                ca = drainItem[i] >> 16;
#if defined(VERSION_US) || defined(VERSION_JP)
                in = drainItem[i] & 0xFFFF;
#endif
                if (ca == 12) {
#if defined(VERSION_KR) || defined(VERSION_PAL)
                    in = drainItem[i] & 0xFFFF;
#endif
                    AddSpcItem(cmndTargetPrev, ca, in, temp[i], 1);
#ifdef VERSION_PAL
                    strcpy(str, CharBaseName(cmndTargetPrev));
                    strcat(str, ccKanjiStrSeparate(presentMenuHelp[5], 0));
                    strcat(str, "#G");
                    strcat(str, ccGetItemName(drainItem[i] >> 16, drainItem[i] & 0xFFFF));
                    strcat(str, LOCALIZED("#W.", "#W.", "#W", "#W.", "#W."));
#if LANGUAGE == LANGUAGE_GERMAN
                    strcat(str, ccKanjiStrSeparate(presentMenuHelp[5], 1));
#endif
                    ccMsg->OpenInfo(str, 0, 0, 0, -1, -1);
                    ccSeOn(92);
#elif defined(VERSION_US)
                    strcpy(str, cmndTargetPrev->base->name);
                    strcat(str, ccKanjiStrSeparate(presentMenuHelp[5], 0));
                    strcat(str, "#G");
                    strcat(str, ccGetItemName(drainItem[i] >> 16, drainItem[i] & 0xFFFF));
                    strcat(str, "#W.");
                    ccMsg->OpenInfo(str, 0, 0, 0, -1, -1);
                    ccSeOn(92);
#else
#ifdef VERSION_JP
                    strcpy(str[0], cmndTargetPrev->base->name);
#else
                    strcpy(str[0], CharBaseName(cmndTargetPrev));
#endif
                    strcat(str[0], ccKanjiStrSeparate(presentMenuHelp[5], 0));
                    strcpy(str[1], "#G");
                    strcat(str[1], ccGetItemName(drainItem[i] >> 16, drainItem[i] & 0xFFFF));
                    strcat(str[1], ccKanjiStrSeparate(presentMenuHelp[5], 1));
                    OpenInfo2(str[0], str[1]);
#ifdef VERSION_JP
                    ccSeOn(91);
#else
                    ccSeOn(92);
#endif
#endif
                    drainItem[i] = -1;
                    proccess++;
                    break;
                }
            }
        }

#ifdef VERSION_JP
        proccess += 2;
#else
        if (proccess == 10) {
            proccess = 15;
        }
#endif
        break;
    case 11:
        if (ccMsg->Check(0)) {
            ccMsg->Close();
#ifdef VERSION_JP
            proccess--;
#else
            waitCount = 0;
            proccess++;
#endif
        }
        break;
#ifdef VERSION_JP
    case 12: {
        int pr;
        int ix;

        pr = 0;
        ix = 0;
        for (int i = 1; i <= 3; i++) {
            int ca;
            int in;

            if (drainItem[i] >= 0) {
                ca = drainItem[i] >> 16;
                in = drainItem[i] & 0xFFFF;
                if (ca >= 0 && ca < 10) {
                    if (pr < ccGetItemPrice(ca, in)) {
                        pr = ccGetItemPrice(ca, in);
                        ix = i;
                    }
                }
            }
        }

        if (ix) {
            if (AddSpcItem(cmndTargetPrev, drainItem[ix] >> 16, drainItem[ix] & 0xFFFF, temp[ix], 1) == 1) {
                char str[2][64];

                strcpy(str[0], cmndTargetPrev->base->name);
                strcat(str[0], ccKanjiStrSeparate(presentMenuHelp[4], 0));
                strcpy(str[1], "#G");
                strcat(str[1], ccGetItemName(drainItem[ix] >> 16, drainItem[ix] & 0xFFFF));
                strcat(str[1], ccKanjiStrSeparate(presentMenuHelp[4], 1));
                OpenInfo2(str[0], str[1]);
                drainItem[ix] = -1;
                proccess++;
                break;
            }
            drainItem[ix] = -1;
        }
        proccess += 2;
        break;
    }
    case 13:
#else
    case 12:
        if (waitCount++ > 8) {
            proccess = 10;
        }
        break;
    case 15: {
        int pr;
        int ix;

        ix = 0;
        for (int i = 1; i <= 3; i++) {
            int ca;
            int in;

            if (drainItem[i] >= 0) {
                ca = drainItem[i] >> 16;
                in = drainItem[i] & 0xFFFF;
#ifdef VERSION_PAL
                if (ca >= 0 && ca < 10 && 0 < ccGetItemPrice(ca, in)) {
                    pr = ccGetItemPrice(ca, in);
                    ix = i;
                    break;
                }
#else
                if (ca >= 0 && ca < 10) {
                    if (0 < ccGetItemPrice(ca, in)) {
                        pr = ccGetItemPrice(ca, in);
                        ix = i;
                        break;
                    }
                }
#endif
            }
        }

        if (ix) {
            if (AddSpcItem(cmndTargetPrev, drainItem[ix] >> 16, drainItem[ix] & 0xFFFF, temp[ix], 1) == 1) {
#ifdef VERSION_KR
                char str[2][64];

                strcpy(str[0], CharBaseName(cmndTargetPrev));
                strcat(str[0], ccKanjiStrSeparate(presentMenuHelp[4], 0));
                strcpy(str[1], "#G");
                strcat(str[1], ccGetItemName(drainItem[ix] >> 16, drainItem[ix] & 0xFFFF));
                strcat(str[1], ccKanjiStrSeparate(presentMenuHelp[4], 1));
                OpenInfo2(str[0], str[1]);
#elif defined(VERSION_PAL)
                char str[64];

                strcpy(str, CharBaseName(cmndTargetPrev));
                strcat(str, ccKanjiStrSeparate(presentMenuHelp[4], 0));
                strcat(str, "#G");
                strcat(str, ccGetItemName(drainItem[ix] >> 16, drainItem[ix] & 0xFFFF));
                strcat(str, LOCALIZED("#W.", "#W.", "#W", "#W.", "#W."));
#if LANGUAGE == LANGUAGE_GERMAN
                strcat(str, ccKanjiStrSeparate(presentMenuHelp[4], 1));
#endif
                ccMsg->OpenInfo(str, 0, 0, 0, -1, -1);
#else
                char str[64];

                strcpy(str, cmndTargetPrev->base->name);
                strcat(str, ccKanjiStrSeparate(presentMenuHelp[4], 0));
                strcat(str, "#G");
                strcat(str, ccGetItemName(drainItem[ix] >> 16, drainItem[ix] & 0xFFFF));
                strcat(str, "#W.");
                ccMsg->OpenInfo(str, 0, 0, 0, -1, -1);
#endif
                drainItem[ix] = -1;
                proccess++;
            }
            else {
                drainItem[ix] = -1;
            }
        }
        else {
            proccess = 19;
        }
        break;
    }
    case 16:
#endif
        if (ccMsg->Check(0)) {
            ccMsg->Close();
#ifdef VERSION_JP
            proccess--;
#else
            waitCount = 0;
            proccess++;
#endif
        }
        break;
#ifdef VERSION_JP
    case 14:
#else
    case 17:
        if (waitCount++ > 8) {
            proccess = 15;
        }
        break;
    case 19:
#endif
        for (int i = 1; i <= 3; i++) {
            if (drainItem[i] >= 0) {
                AddSpcItem(cmndTargetPrev, drainItem[i] >> 16, drainItem[i] & 0xFFFF, temp[i], 1);
            }
        }

        cmndTargetFix = 0;
        if (cmndTargetPrev) {
            cmndTargetPrev->EntryAffect(plw.pw, 0, 0, 0, 0);
        }

        CloseMenu();
        break;
    case 20:
        bgStatus = 1;
        if (!still) {
            ccSleepAllThread();
            StillOn();
        }

        ccMsg->OpenInfo(ccKanjiStrSeparate(tradeMenuHelp[3], 0), 0, 0, 0, -1, -1);
        proccess++;
        break;
    case 21:
        if (ccMsg->Check(0)) {
            ccMsg->Close();
            proccess = 100;
        }
        break;
    case 30:
        bgStatus = 1;
        if (!still) {
            ccSleepAllThread();
            StillOn();
        }

        ccMsg->OpenInfo(ccKanjiStrSeparate(tradeMenuHelp[3], 0), 0, 0, 0, -1, -1);
        proccess++;
        break;
    case 31:
        if (ccMsg->Check(0)) {
            ccMsg->Close();
            proccess = 100;
        }
        break;
    case 40:
        bgStatus = 1;
        if (!still) {
            ccSleepAllThread();
            StillOn();
        }

        {
            char* strw;

            strw = tradeMenuHelp[waitCount];
#if defined(VERSION_JP) || defined(VERSION_KR)
            OpenInfo3(ccKanjiStrSeparate(strw, 0), ccKanjiStrSeparate(strw, 1), ccKanjiStrSeparate(strw, 2), -1, -1);
#else
            if (*ccKanjiStrSeparate(strw, 2) == 0) {
                OpenInfo2(ccKanjiStrSeparate(strw, 0), ccKanjiStrSeparate(strw, 1));
            }
            else {
                OpenInfo3(ccKanjiStrSeparate(strw, 0), ccKanjiStrSeparate(strw, 1), ccKanjiStrSeparate(strw, 2), -1, -1);
            }
#endif
        }

        waitCount = 0;
        proccess++;
        break;
    case 41:
        if (ccMsg->Check(0)) {
            ccMsg->Close();
            proccess = 100;
        }
        break;
    case 100:
        menuStatus = 3;
        bgStatus = 3;
        ml->index = 0;
        exceptionDisp = 0;
        ccChangeCmndTarget(cmndTargetPrev);
        if (mode == 1 && still == 1) {
            ccWakeAllThread();
            Disp();
            ccBreathThread(1);
            StillOff();
        }

        ml->prev = menuList[ml->prev].prev;
        BackMenu();
        break;
    }
}

// Deal rating: 0..4 marks from prices, trade rates and friendship
void ccMenuCtrl::TradeMenuDisp()
{
    ccMenuList* ml;
    ccItemList* il;
    char str[177];
    int i;
    float x;
    float y;
    int isn;
    short is[40];
    ccItemList* isil;
    int tf;
    int tsn;
    short ts[16];
    ccItemList* tsil;

    // Unused
    ml = &menuList[menu];
    font->SetType(1);
    font->ctrl |= 0x10;
    font->SetColor(7);
    font->SetAlpha(alpha);
    isn = 0;
    isil = saveData->GetItemList(0);
    il = isil;
    for (i = 0; i < 40; ++i) {
        is[i] = -1;
        if (il->category >= 0 && il->category != 15 && il->id >= 0) {
            is[isn] = i;
            isn++;
        }

        il++;
    }

    tf = 0;
    tsn = 0;
    if (cmndTargetPrev) {
        {
            ccCharBaseParam* base;
            int id;

            base = cmndTargetPrev->base;
            if (base->type & 4) {
                tsil = saveData->GetSpcTradeList(base->id - 1);
            }
            else if (base->type & 0x02000018) {
                if (base->id >= 66 && base->id < 80) {
                    tsil = tpcTradeList[base->id - 66][0];
                    tf = 1;
                }
                else {
#if defined(VERSION_KR) || defined(VERSION_PAL)
                    tsil = saveData->GetNpcTradeList(base->id);
#else
                    if (base->id >= 145 && base->id < 154) {
                        id = base->id - 109;
                    }
                    else {
                        id = base->id - 30;
                    }

                    tsil = saveData->npcTradeList[id];
#endif
                }
            }

            if (!tf) {
                il = tsil;
                for (i = 0; i < 16; i++) {
                    ts[i] = -1;
                    if (il->category >= 0 && il->category != 15 && il->id >= 0) {
                        ts[tsn] = i;
                        tsn++;
                    }

                    il++;
                }
            }
            else {
                for (i = 0; i < 16; i++) {
                    ts[i] = -1;
                    if (i < 3) {
                        il = &tsil[i * 4];
#ifdef VERSION_PAL
                        if (il->category >= 0 && il->category != 15 && il->id >= 0 && TpcTradeSW(saveData, base->id - 66, i)) {
                            ts[tsn] = i;
                            tsn++;
                        }
#else
                        if (il->category >= 0 && il->category != 15 && il->id >= 0) {
                            if (TpcTradeSW(saveData, base->id - 66, i)) {
                                ts[tsn] = i;
                                tsn++;
                            }
                        }
#endif
                    }
                }
            }
        }

        strcpy(str, tradeMenuStr);
        ccKanjiStrcat(str, NameOf(cmndTargetPrev), MENU_TEXT_COLUMNS);
        ccKanjiStrcat(str, NameOf(plw.pw), MENU_TEXT_COLUMNS);
        if (drainItem[0] < 0) {
            ccKanjiStrcat(str, 0, MENU_TEXT_COLUMNS);
        }
        else {
            ccKanjiStrcat(str, ccGetItemName(drainItem[0] >> 16, drainItem[0] & 0xFFFF), MENU_TEXT_COLUMNS);
        }

        if (drainItem[1] < 0) {
            ccKanjiStrcat(str, 0, MENU_TEXT_COLUMNS);
        }
        else {
            ccKanjiStrcat(str, ccGetItemName(drainItem[1] >> 16, drainItem[1] & 0xFFFF), MENU_TEXT_COLUMNS);
        }

        if (drainItem[2] < 0) {
            ccKanjiStrcat(str, 0, MENU_TEXT_COLUMNS);
        }
        else {
            ccKanjiStrcat(str, ccGetItemName(drainItem[2] >> 16, drainItem[2] & 0xFFFF), MENU_TEXT_COLUMNS);
        }

        if (drainItem[3] < 0) {
            ccKanjiStrcat(str, 0, MENU_TEXT_COLUMNS);
        }
        else {
            ccKanjiStrcat(str, ccGetItemName(drainItem[3] >> 16, drainItem[3] & 0xFFFF), MENU_TEXT_COLUMNS);
        }

        settingKanji[0]->Extract(str);
        settingKanji[0]->SetClm(MENU_TEXT_COLUMNS, 0, 0, 1);
        settingKanji[0]->SetColor(7);
        settingKanji[0]->SetAlpha(alpha);
        x = 24.0f;
        y = 24.0f;
        menuWindow->SetColor(7);
        menuWindow->SetAlpha(alpha);
        menuWindow->SetPos(x + 16.0f, y);
        menuWindow->DispTarget(ccKanjiStrlen(cmndTargetPrev->base->name), 0);
#if defined(VERSION_JP) || defined(VERSION_KR)
        settingKanji[0]->SetPos(x + 41.0f, y + 5.0f);
#else
        settingKanji[0]->SetPos(x + 41.0f, y + 6.0f);
#endif
        settingKanji[0]->MakePacket(2, 1);
        menuWindow->SetType(1);
        menuWindow->SetPos(x, y + 32.0f);
        menuWindow->DispSquare(11, 2, 0);
        if (drainItem[0] >= 0) {
            settingKanji[0]->SetPos(x + 14.0f, y + 40.0f);
            settingKanji[0]->MakePacket(4, 1);
            font->SetPos((int)x + 140, (int)y + 40);
            font->MakeNum(0, 2, temp[0]);
        }

        if (exceptionDisp < 3) {
            if (exceptionDisp == 1) {
                menuWindow->SetColor(7);
            }
            else {
                menuWindow->SetColor(0);
            }

            menuWindow->SetAlpha(alpha);
            menuWindow->SetPos(24.0f, 128.0f);
            menuWindow->DispSquareSB(12, 8, temp[5], tsn, 0, 0);
        }

        x = 306.0f;
        y = 24.0f;
        menuWindow->SetColor(7);
        menuWindow->SetAlpha(alpha);
#ifdef VERSION_PAL
        menuWindow->SetPos(x + 16.0f - tradeNameOfs, y);
#else
        menuWindow->SetPos(x + 16.0f, y);
#endif
        menuWindow->DispTarget(ccKanjiStrlen(plw.pw->base->name), 0);
#if defined(VERSION_JP) || defined(VERSION_KR)
        settingKanji[0]->SetPos(x + 41.0f, y + 5.0f);
#else
        settingKanji[0]->SetPos(x + 41.0f, y + 6.0f);
#endif
        settingKanji[0]->MakePacket(3, 1);
        menuWindow->SetType(1);
        menuWindow->SetPos(x, y + 32.0f);
        menuWindow->DispSquare(11, 2, 0);
        if (drainItem[1] >= 0) {
            il = &isil[is[temp[6]]];
            if (il->category == (drainItem[1] >> 16) && il->id == (drainItem[1] & 0xFFFF) && exceptionDisp < 3) {
                settingKanji[0]->SetColor(22);
                settingKanji[0]->SetAlpha(alpha);
                font->SetColor(22);
                font->SetAlpha(alpha);
            }
            else {
                settingKanji[0]->SetColor(7);
                settingKanji[0]->SetAlpha(alpha);
                font->SetColor(7);
                font->SetAlpha(alpha);
            }

            settingKanji[0]->SetPos(x + 14.0f, y + 40.0f);
            settingKanji[0]->MakePacket(5, 1);
            font->SetPos((int)x + 140, (int)y + 40);
            font->MakeNum(0, 2, temp[1]);
        }

        if (drainItem[2] >= 0) {
            il = &isil[is[temp[6]]];
            if (il->category == (drainItem[2] >> 16) && il->id == (drainItem[2] & 0xFFFF) && exceptionDisp < 3) {
                settingKanji[0]->SetColor(22);
                settingKanji[0]->SetAlpha(alpha);
                font->SetColor(22);
                font->SetAlpha(alpha);
            }
            else {
                settingKanji[0]->SetColor(7);
                settingKanji[0]->SetAlpha(alpha);
                font->SetColor(7);
                font->SetAlpha(alpha);
            }

            settingKanji[0]->SetPos(x + 14.0f, y + 58.0f);
            settingKanji[0]->MakePacket(6, 1);
            font->SetPos((int)x + 140, (int)y + 58);
            font->MakeNum(0, 2, temp[2]);
        }

        if (drainItem[3] >= 0) {
            il = &isil[is[temp[6]]];
            if (il->category == (drainItem[3] >> 16) && il->id == (drainItem[3] & 0xFFFF) && exceptionDisp < 3) {
                settingKanji[0]->SetColor(22);
                settingKanji[0]->SetAlpha(alpha);
                font->SetColor(22);
                font->SetAlpha(alpha);
            }
            else {
                settingKanji[0]->SetColor(7);
                settingKanji[0]->SetAlpha(alpha);
                font->SetColor(7);
                font->SetAlpha(alpha);
            }

            settingKanji[0]->SetPos(x + 14.0f, y + 76.0f);
            settingKanji[0]->MakePacket(7, 1);
            font->SetPos((int)x + 140, (int)y + 76);
            font->MakeNum(0, 2, temp[3]);
        }

        settingKanji[0]->SetColor(7);
        settingKanji[0]->SetAlpha(alpha);
        font->SetColor(7);
        font->SetAlpha(alpha);
        if (exceptionDisp < 3) {
            if (exceptionDisp == 2) {
                menuWindow->SetColor(7);
            }
            else {
                menuWindow->SetColor(0);
            }

            menuWindow->SetAlpha(alpha);
            menuWindow->SetPos(278.0f, 128.0f);
            menuWindow->DispSquareSB(12, 8, temp[7], isn, 0, 0);
        }

        int pr0;

        pr0 = 0;
        if (tf) {
            int n;
            int j;
            int ca;
            int id;

            il = &tsil[ts[temp[4]] * 4] + 1;
            n = 0;
            for (i = 0; i < 3; ++i) {
                if (il[i].category < 0 || il[i].id < 0 || il[i].num <= 0) {
                    n++;
                }
                else {
                    for (j = 0; j < 3; j++) {
                        ca = drainItem[j + 1] >> 16;
                        id = drainItem[j + 1] & 0xFFFF;
                        if (ca == il[i].category && id == il[i].id && il[i].num <= temp[j + 1]) {
                            n++;
                            pr0++;
                            break;
                        }
                    }
                }
            }

            if (n >= 3) {
                pr0 = 4;
            }
        }
        else {
            int rate0;
            int rate1;
            int rate2;
            int rate3;
            int pr1;
            int pr2;
            int pr3;
            ccCharBaseParam* base;
            int fs;
            int id;

            rate0 = 10;
            rate1 = 10;
            rate2 = 10;
            rate3 = 10;
            pr0 = temp[0] * ccGetItemPrice(drainItem[0] >> 16, drainItem[0] & 0xFFFF);
            pr1 = 0;
            pr2 = 0;
            pr3 = 0;
            if (drainItem[1] != drainItem[0]) {
                pr1 = temp[1] * ccGetItemPrice(drainItem[1] >> 16, drainItem[1] & 0xFFFF);
            }

            if (drainItem[2] != drainItem[0]) {
                pr2 = temp[2] * ccGetItemPrice(drainItem[2] >> 16, drainItem[2] & 0xFFFF);
            }

            if (drainItem[3] != drainItem[0]) {
                pr3 = temp[3] * ccGetItemPrice(drainItem[3] >> 16, drainItem[3] & 0xFFFF);
            }

            if ((cmndTargetPrev->base->type & 4) && cmndTargetPrev->base->id == 1) {
                if ((drainItem[1] >> 16) == 14 && (drainItem[1] & 0xFFFF) == 10) {
                    pr1 = temp[1] * 50000;
                }

                if ((drainItem[2] >> 16) == 14 && (drainItem[2] & 0xFFFF) == 10) {
                    pr2 = temp[2] * 50000;
                }

                if ((drainItem[3] >> 16) == 14 && (drainItem[3] & 0xFFFF) == 10) {
                    pr3 = temp[3] * 50000;
                }
            }

            if (cmndTargetPrev) {
                base = cmndTargetPrev->base;
                if (base->type & 4) {
                    rate0 = ccGetItemTradeRate(spcTradeRateTbl[base->id - 1], drainItem[0] >> 16, drainItem[0] & 0xFFFF);
                    rate1 = ccGetItemTradeRate(spcTradeRateTbl[base->id - 1], drainItem[1] >> 16, drainItem[1] & 0xFFFF);
                    rate2 = ccGetItemTradeRate(spcTradeRateTbl[base->id - 1], drainItem[2] >> 16, drainItem[2] & 0xFFFF);
                    rate3 = ccGetItemTradeRate(spcTradeRateTbl[base->id - 1], drainItem[3] >> 16, drainItem[3] & 0xFFFF);
                    fs = ((ccSpcParam*)cmndTargetPrev->personality)->friendship / 200;
                    if (fs > 5) {
                        fs = 5;
                    }

                    rate1 += fs;
                    rate2 += fs;
                    rate3 += fs;
                }
                else if (base->type & 0x02000018) {
#if defined(VERSION_KR) || defined(VERSION_PAL)
                    id = saveData->GetNpcTradeListIndex(base->id);
#else
                    if (base->id >= 145 && base->id < 154) {
                        id = base->id - 109;
                    }
                    else {
                        id = base->id - 30;
                    }
#endif

                    rate0 = ccGetItemTradeRate(npcTradeRateTbl[id], drainItem[0] >> 16, drainItem[0] & 0xFFFF);
                    rate1 = ccGetItemTradeRate(npcTradeRateTbl[id], drainItem[1] >> 16, drainItem[1] & 0xFFFF);
                    rate2 = ccGetItemTradeRate(npcTradeRateTbl[id], drainItem[2] >> 16, drainItem[2] & 0xFFFF);
                    rate3 = ccGetItemTradeRate(npcTradeRateTbl[id], drainItem[3] >> 16, drainItem[3] & 0xFFFF);
                }
            }

            pr0 *= rate0;
            pr1 *= rate1;
            pr2 *= rate2;
            pr3 *= rate3;
            if (pr0) {
                pr0 = (pr1 + pr2 + pr3) * 4 / pr0;
                if (pr0 > 4) {
                    pr0 = 4;
                }
            }
        }

        if (exceptionDisp == 3 || pr0 == 4) {
            menuWindow->SetColor(7);
            settingKanji[0]->SetColor(7);
        }
        else {
            menuWindow->SetColor(0);
            settingKanji[0]->SetColor(0);
        }

        menuWindow->SetAlpha(alpha);
        settingKanji[0]->SetAlpha(alpha);
        menuWindow->SetPos(214.0f, 56.0f);
        menuWindow->DispSquare(4, 2, 0);
#if defined(VERSION_JP) || defined(VERSION_KR)
        settingKanji[0]->SetPos(242.0f, 72.0f);
#else
        settingKanji[0]->SetPos(228.0f, 72.0f);
#endif
        settingKanji[0]->MakePacket(1, 1);
        switch (pr0) {
        case 0:
            settingKanji[0]->SetColor(0);
            settingKanji[0]->SetAlpha(alpha);
#if defined(VERSION_JP) || defined(VERSION_KR)
            settingKanji[0]->SetPos(228.0f, 92.0f);
#else
            settingKanji[0]->SetPos(225.0f, 92.0f);
#endif
            settingKanji[0]->MakePacket(0, 1);
            break;
        case 1:
#if defined(VERSION_JP) || defined(VERSION_KR)
            settingKanji[0]->SetClm(1, 0, 0, 1);
#else
            settingKanji[0]->SetClm(2, 0, 0, 1);
#endif
            settingKanji[0]->SetColor(6);
            settingKanji[0]->SetAlpha(alpha);
#if defined(VERSION_JP) || defined(VERSION_KR)
            settingKanji[0]->SetPos(228.0f, 92.0f);
            settingKanji[0]->MakePacket(0, 1);
            settingKanji[0]->SetClm(3, 0, 0, 1);
#else
            settingKanji[0]->SetPos(225.0f, 92.0f);
            settingKanji[0]->MakePacket(0, 1);
            settingKanji[0]->SetClm(6, 0, 0, 1);
#endif
            settingKanji[0]->SetColor(0);
            settingKanji[0]->SetAlpha(alpha);
#if defined(VERSION_JP) || defined(VERSION_KR)
            settingKanji[0]->SetPos(242.0f, 92.0f);
            settingKanji[0]->MakePacket(0, 1);
            settingKanji[0]->SetClm(MENU_TEXT_COLUMNS, 0, 0, 1);
#else
            settingKanji[0]->SetPos(241.0f, 92.0f);
            settingKanji[0]->MakePacket(0, 1);
            settingKanji[0]->SetClm(MENU_TEXT_COLUMNS, 0, 0, 1);
#endif
            break;
        case 2:
#if defined(VERSION_JP) || defined(VERSION_KR)
            settingKanji[0]->SetClm(2, 0, 0, 1);
#else
            settingKanji[0]->SetClm(4, 0, 0, 1);
#endif
            settingKanji[0]->SetColor(6);
            settingKanji[0]->SetAlpha(alpha);
#if defined(VERSION_JP) || defined(VERSION_KR)
            settingKanji[0]->SetPos(228.0f, 92.0f);
            settingKanji[0]->MakePacket(0, 1);
            settingKanji[0]->SetClm(2, 0, 0, 1);
#else
            settingKanji[0]->SetPos(225.0f, 92.0f);
            settingKanji[0]->MakePacket(0, 1);
            settingKanji[0]->SetClm(4, 0, 0, 1);
#endif
            settingKanji[0]->SetColor(0);
            settingKanji[0]->SetAlpha(alpha);
#if defined(VERSION_JP) || defined(VERSION_KR)
            settingKanji[0]->SetPos(256.0f, 92.0f);
            settingKanji[0]->MakePacket(0, 1);
            settingKanji[0]->SetClm(MENU_TEXT_COLUMNS, 0, 0, 1);
#else
            settingKanji[0]->SetPos(257.0f, 92.0f);
            settingKanji[0]->MakePacket(0, 1);
            settingKanji[0]->SetClm(MENU_TEXT_COLUMNS, 0, 0, 1);
#endif
            break;
        case 3:
#if defined(VERSION_JP) || defined(VERSION_KR)
            settingKanji[0]->SetClm(3, 0, 0, 1);
#else
            settingKanji[0]->SetClm(6, 0, 0, 1);
#endif
            settingKanji[0]->SetColor(6);
            settingKanji[0]->SetAlpha(alpha);
#if defined(VERSION_JP) || defined(VERSION_KR)
            settingKanji[0]->SetPos(228.0f, 92.0f);
            settingKanji[0]->MakePacket(0, 1);
            settingKanji[0]->SetClm(1, 0, 0, 1);
#else
            settingKanji[0]->SetPos(225.0f, 92.0f);
            settingKanji[0]->MakePacket(0, 1);
            settingKanji[0]->SetClm(2, 0, 0, 1);
#endif
            settingKanji[0]->SetColor(0);
            settingKanji[0]->SetAlpha(alpha);
#if defined(VERSION_JP) || defined(VERSION_KR)
            settingKanji[0]->SetPos(270.0f, 92.0f);
            settingKanji[0]->MakePacket(0, 1);
            settingKanji[0]->SetClm(MENU_TEXT_COLUMNS, 0, 0, 1);
#else
            settingKanji[0]->SetPos(273.0f, 92.0f);
            settingKanji[0]->MakePacket(0, 1);
            settingKanji[0]->SetClm(MENU_TEXT_COLUMNS, 0, 0, 1);
#endif
            break;
        case 4:
#if defined(VERSION_JP) || defined(VERSION_KR)
            settingKanji[0]->SetClm(4, 0, 0, 1);
#else
            settingKanji[0]->SetClm(8, 0, 0, 1);
#endif
            settingKanji[0]->SetColor(6);
            settingKanji[0]->SetAlpha(alpha);
#if defined(VERSION_JP) || defined(VERSION_KR)
            settingKanji[0]->SetPos(228.0f, 92.0f);
#else
            settingKanji[0]->SetPos(225.0f, 92.0f);
#endif
            settingKanji[0]->MakePacket(0, 1);
            break;
        }

        int my;

        if (exceptionDisp < 3) {
            font->SetType(1);
            font->ctrl |= 0x10;
            menuWindow->SetColor(7);
            menuWindow->SetAlpha(alpha);
#ifdef VERSION_PAL
            SetKanjiType(settingKanji[1], 0);
            settingKanji[1]->SetClm(MENU_TEXT_COLUMNS, 0, 0, 1);
#else
            settingKanji[1]->kt = 0;
            settingKanji[1]->SetClm(MENU_TEXT_COLUMNS, 0, 0, 1);
#endif
            itemIcon->SetTexPos(0, 288, 9);
            itemIcon->SetSize(14, 16);
            x = 24.0f;
            y = 144.0f;
            my = 0;
            str[0] = 0;
            for (i = 0; i < tsn; ++i) {
                if (i >= temp[5]) {
                    if (tf) {
                        il = &tsil[ts[i] * 4];
                    }
                    else {
                        il = &tsil[ts[i]];
                    }

                    if (il->category >= 0 && il->id >= 0) {
                        int in;

                        ccKanjiStrcat(str, ccGetItemName(il->category, il->id), MENU_TEXT_COLUMNS);
                        if (exceptionDisp != 1) {
                            settingKanji[1]->SetColor(0);
                            itemIcon->SetColor(0);
                            font->SetColor(0);
                        }
                        else {
                            settingKanji[1]->SetColor(7);
                            itemIcon->SetColor(7);
                            font->SetColor(7);
                        }

                        settingKanji[1]->SetAlpha(alpha);
                        settingKanji[1]->SetPos(x + 28.0f, y + my * 20);
                        settingKanji[1]->MakePacket(my, 1);
                        itemIcon->SetAlpha(alpha);
#ifdef VERSION_PAL
                        itemIcon->SetPos(x + 12.0f, (y + (float)(my * 20)) - 2.0f);
#elif defined(VERSION_US)
                        itemIcon->SetPos(x + 12.0f, y + my * 20 - 2.0f);
#else
                        itemIcon->SetPos(x + 12.0f, y + my * 20);
#endif
                        itemIcon->MakePacket(ccGetItemIcon(il), 1);
                        font->SetAlpha(alpha);
                        font->SetPos((int)x + 150, (int)y + my * 20);
                        in = (il->category << 16) | (unsigned short)il->id;
                        if (drainItem[0] == in) {
                            in = il->num - temp[0];
                        }
                        else {
                            in = il->num;
                        }

                        font->MakeNum(0, 2, in);
                    }
                    else {
                        ccKanjiStrcat(str, 0, MENU_TEXT_COLUMNS);
                    }

#ifdef VERSION_PAL
                    if (my == temp[4] - temp[5] && exceptionDisp == 1) {
                        menuWindow->DispSelectCursol(x, y + my * 20, 12, my, alpha, 3);
                    }
#else
                    if (my == temp[4] - temp[5]) {
                        if (exceptionDisp == 1) {
                            menuWindow->DispSelectCursol(x, y + my * 20, 12, my, alpha, 3);
                        }
                    }
#endif

                    my++;
                    if (my >= 8) {
                        break;
                    }
                }
            }

            settingKanji[1]->Extract(str);
#ifdef VERSION_PAL
            SetKanjiType(settingKanji[2], 0);
            settingKanji[2]->SetClm(MENU_TEXT_COLUMNS, 0, 0, 1);
#elif defined(VERSION_US)
            settingKanji[2]->kt = 0;
            settingKanji[2]->SetClm(MENU_TEXT_COLUMNS, 0, 0, 1);
#pragma stale_hascall(1)
#else
            settingKanji[2]->kt = 0;
            settingKanji[2]->SetClm(MENU_TEXT_COLUMNS, 0, 0, 1);
#endif
            x = 278.0f;
            y = 144.0f;
            my = 0;
            str[0] = 0;
            for (i = 0; i < isn; i++) {
                if (i >= temp[7]) {
                    il = &isil[is[i]];
                    if (il->category >= 0 && il->id >= 0) {
                        int in;

                        ccKanjiStrcat(str, ccGetItemName(il->category, il->id), MENU_TEXT_COLUMNS);
                        if (exceptionDisp != 2) {
                            settingKanji[2]->SetColor(0);
                            itemIcon->SetColor(0);
                            font->SetColor(0);
                        }
                        else {
                            settingKanji[2]->SetColor(7);
                            itemIcon->SetColor(7);
                            font->SetColor(7);
                        }

                        settingKanji[2]->SetAlpha(alpha);
                        settingKanji[2]->SetPos(x + 28.0f, y + my * 20);
                        settingKanji[2]->MakePacket(my, 1);
                        itemIcon->SetAlpha(alpha);
#ifdef VERSION_PAL
                        itemIcon->SetPos(x + 12.0f, (y + (float)(my * 20)) - 2.0f);
#elif defined(VERSION_US)
                        itemIcon->SetPos(x + 12.0f, y + my * 20 - 2.0f);
#else
                        itemIcon->SetPos(x + 12.0f, y + my * 20);
#endif
                        itemIcon->MakePacket(ccGetItemIcon(il), 1);
                        font->SetAlpha(alpha);
                        font->SetPos((int)x + 150, (int)y + my * 20);
                        in = (il->category << 16) | (unsigned short)il->id;
                        if (drainItem[1] == in) {
                            in = il->num - temp[1];
                        }
                        else if (drainItem[2] == in) {
                            in = il->num - temp[2];
                        }
                        else if (drainItem[3] == in) {
                            in = il->num - temp[3];
                        }
                        else {
                            in = il->num;
                        }

                        font->MakeNum(0, 2, in);
                    }
                    else {
                        ccKanjiStrcat(str, 0, MENU_TEXT_COLUMNS);
                    }

#ifdef VERSION_PAL
                    if (my == temp[6] - temp[7] && exceptionDisp == 2) {
                        menuWindow->DispSelectCursol(x, y + my * 20, 12, my, alpha, 3);
                    }
#else
                    if (my == temp[6] - temp[7]) {
                        if (exceptionDisp == 2) {
                            menuWindow->DispSelectCursol(x, y + my * 20, 12, my, alpha, 3);
                        }
                    }
#endif

                    my++;
                    if (my >= 8) {
                        break;
                    }
                }
            }

            settingKanji[2]->Extract(str);
        }
    }
}

#if defined(VERSION_KR) || defined(VERSION_PAL)
// Friendship thresholds for a gift value: equipment upgrades, then other items
static int presentValueTbl[8] = { -2000, 0, 400, 800, 100, 1000, 2000, 4000 };

// The gift's trade value sets the friendship gained and the reply
#pragma opt_loop_invariants on
#endif
void ccMenuCtrl::PresentMenu()
{
    ccMenuList* ml;
    ccItemList itlist[40];
    ccMsgData m;
    ccItemList* il;
    int x;
    int i;
    ml = &menuList[menu];

    switch (proccess) {
    case 0:
        if (!still) {
            ccSleepAllThread();
            StillOn();
        }

        exceptionDisp = 1;
        bgStatus = 1;
        ml->pageNum = 5;

        if (ml->page >= ml->pageNum) {
            ml->page = ml->pageNum - 1;
        }
        if (ml->page < 0) {
            ml->page = 0;
        }
        SetItemList(0, ml->page, itlist, 1);

        proccess++;
        break;
    case 1:
        x = ml->page;
        SelectScr(ml->pageNum, 0, 0);
        if (x != ml->page) {
            kanjiAlpha = -24;
        }
        SetItemList(0, ml->page, itlist, 1);
        il = &itlist[ml->select];

        if (ccSys->pad[0].push & 0x10) {
            if (il->category >= 0 && il->category < 10) {
                ccSeOn(18);
                itemNum = (il->category << 16) | il->id;
#ifdef VERSION_JP
                ChangeMenu(62);
#else
                ChangeMenu(64);
#endif
                break;
            }
        }
        i = OkCancelPush();
        if (i == saveData->assignPADcancel) {
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
            proccess = 10;
        }
        else if (i == saveData->assignPADok) {
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
            if (il->category >= 0) {
                exceptionDisp = 2;
                waitCount = 1;
                proccess++;
            }
        }

        m.emode = 0x100;
        SetItemHelp(&m, il->category, il->id);
        ccMsg->DispMsg(&m, 0);
        break;
    case 2: {
        int mn;

        SetItemList(0, ml->page, itlist, 0);
        il = &itlist[ml->select];
        mn = il->num;
        if (ccSys->pad[0].repeat & 0x1000) {
            waitCount++;
            if (waitCount > mn) {
                waitCount = mn;
            }
            else {
                ccSeOn(17);
            }
        }
        else if (ccSys->pad[0].repeat & 0x4000) {
            waitCount--;
            if (waitCount <= 0) {
                waitCount = 1;
            }
            else {
                ccSeOn(17);
            }
        }
        else if (ccSys->pad[0].repeat & 0x8000) {
            if (waitCount < mn) {
                waitCount += 10;
                ccSeOn(17);
                if (waitCount > mn) {
                    waitCount = mn;
                }
            }
            else {
                waitCount = mn;
            }
        }
        else if (ccSys->pad[0].repeat & 0x2000) {
            if (waitCount > 1) {
                waitCount -= 10;
                ccSeOn(17);
                if (waitCount <= 0) {
                    waitCount = 1;
                }
            }
            else {
                waitCount = 1;
            }
        }

        i = OkCancelPush();
        if (i == saveData->assignPADcancel) {
            exceptionDisp = 1;
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
            proccess = 1;
        }
        else if (i == saveData->assignPADok) {
            menuStatus = 3;
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
            proccess++;
        }

        m.emode = 0x100;
        m.str[0] = 0;
        m.str[1] = ccKanjiStrSeparate(presentMenuHelp[0], 0);
        m.str[2] = ccKanjiStrSeparate(presentMenuHelp[0], 1);
        m.str[3] = ccKanjiStrSeparate(presentMenuHelp[0], 2);
        ccMsg->DispMsg(&m, 0);
        break;
    }
    case 3:

        if (menuStatus == 0) {
            char str[41];
            char strN[33];
            SetItemList(0, ml->page, itlist, 0);
            il = &itlist[ml->select];

#ifdef VERSION_US
            strcpy(str, ccKanjiStrSeparate(presentMenuHelp[1], 0));
#elif defined(VERSION_JP) || defined(VERSION_KR)
            strcpy(str, "#G");
            strcat(str, ccGetItemName(il->category, il->id));
            strcat(str, ccKanjiStrSeparate(presentMenuHelp[1], 0));
#endif
            dec2sjis(waitCount, strN, 16, 0);
#ifdef VERSION_PAL
#if LANGUAGE == LANGUAGE_GERMAN
            sprintf(str, "%s Stück #G%s#W geben.", strN, ccGetItemName(il->category, il->id));
#elif LANGUAGE == LANGUAGE_SPANISH
            sprintf(str, "Das %s unidades de #G%s#W.", strN, ccGetItemName(il->category, il->id));
#else
            strcpy(str, ccKanjiStrSeparate(presentMenuHelp[1], 0));
            strcat(str, strN);
            strcat(str, " #G");
            strcat(str, ccGetItemName(il->category, il->id));
            strcat(str, "#W.");
#endif
#elif defined(VERSION_US)
            strcat(str, strN);
            strcat(str, " #G");
            strcat(str, ccGetItemName(il->category, il->id));
            strcat(str, "#W.");
#else
            strcat(str, strN);
            strcat(str, ccKanjiStrSeparate(presentMenuHelp[1], 1));
#endif

            ccMsg->OpenInfo(str, 0, 0, 0, -1, -1);

            exceptionDisp = 0;
            menuStatus = 1;
            ml->disp = 11;
            ml->sx = ml->x;
            ml->sy = ml->y;
            ml->x = 6;
            ml->y = 2;
            ml->index = ml->select;
            ml->select = 0;
            SetKanji(menuKanji, dialogDefault);
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
            proccess++;
        }
        break;
    case 4:
#ifdef VERSION_JP
        Select(0, 0);
#else
        Select(0, 0, 0);
#endif
        i = OkCancelPush();
        if (i == saveData->assignPADcancel) {
            menuStatus = 3;
            ccMsg->Close();
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
            proccess++;
        }
        else if (i == saveData->assignPADok) {
            ccMsg->Close();
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
            menuStatus = 3;
            if (ml->select == 1) {
                proccess++;
            }
            else {
#if defined(VERSION_KR) || defined(VERSION_PAL)
                temp[0] = waitCount;
#endif
                SetItemList(0, ml->page, itlist, 0);
                il = &itlist[ml->index];

#ifdef VERSION_JP
                saveData->AddSpcPresent(CharacterIDOf(cmndTargetPrev), waitCount * ccGetItemPrice(il->category, il->id));
                trapNum = AddSpcItem(cmndTargetPrev, il->category, il->id, waitCount, 1);
#elif defined(VERSION_US)
                AddSpcPresent(saveData, cmndTargetPrev->base->id, waitCount * ccGetItemPrice(il->category, il->id));
                trapNum = AddSpcItem(cmndTargetPrev, il->category, il->id, waitCount, 1);
#endif
                itemNum = (il->category << 16) | (unsigned short)il->id;
#if defined(VERSION_US) || defined(VERSION_JP)
                saveData->DelItem(0, il->category, il->id, waitCount);
#endif

                bgStatus = 3;
                if (game->area == 0) {
                    ccWakeAllThread();
                    Disp();
                    ccBreathThread(1);
                    StillOff();
                }
                proccess += 2;
            }
        }
        break;
    case 5:
        if (menuStatus == 0) {
            ml->select = ml->index;
            ml->x = ml->sx;
            ml->y = ml->sy;
            ml->disp = 4;
            exceptionDisp = 1;
            menuStatus = 1;
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
            proccess = 1;
        }
        break;
    case 6:
        if (menuStatus == 0) {
            int price;
            int fs;
            int voiceOfs;
            ccEvMsgData* m;
#if defined(VERSION_KR) || defined(VERSION_PAL)
            int ca;
            int id;
            ccSpcParam* spc;
            int* pvt;
            ccItemList* ile;
            ccItemList* il;
            int prd;
            int prt;
#endif
            ml->select = ml->index;
            ml->x = ml->sx;
            ml->y = ml->sy;
            ml->disp = 4;

#ifdef VERSION_JP
            price = ccGetItemPrice(itemNum >> 16, itemNum & 0xFFFF);
            if (cmndTargetPrev->base->id == 1 && (itemNum >> 16) == 14 && (itemNum & 0xFFFF) == 10) {
                price = 50000;
            }
#elif defined(VERSION_US)
            price = ccGetItemPrice(itemNum >> 16, itemNum & 0xFFFF);

            if (cmndTargetPrev->base->id == 1 && (itemNum >> 16) == 14 && (itemNum & 0xFFFF) == 10) {
                price = 50000;
            }
            else {
                price *= ccGetItemTradeRate(spcTradeRateTbl[CharacterIDOf(cmndTargetPrev) - 1], itemNum >> 16, itemNum & 0xFFFF);
                price /= 10;
            }
#else
            ca = itemNum >> 16;
            id = itemNum & 0xFFFF;
            spc = (ccSpcParam*)cmndTargetPrev->personality;
            price = ccGetItemPrice(ca, id);
            price *= ccGetItemTradeRate(spcPresentRateTbl[CharacterIDOf(cmndTargetPrev) - 1], ca, id);
            price /= 10;
            pvt = presentValueTbl;

            // A listed item is worth 50000 unless the member holds or wears one;
            // equipment counts only by how much it beats the member's best of that kind
            ile = spcPresentExceptList[CharacterIDOf(cmndTargetPrev) - 1];
            for (i = 0; i < 16; ile++, i++) {
                if (ile->category == ca && ile->id == id) {
                    if (ca >= 0 && ca < 10) {
                        il = saveData->GetItemList(CharacterIDOf(cmndTargetPrev));
                        for (i = 0; i < 40; il++, i++) {
                            if (il->category == ca && il->id == id) {
                                il = 0;
                                break;
                            }
                        }
                        if (il) {
                            int eid = 0;
                            switch (ca) {
                            case 0:
                            case 1:
                            case 2:
                            case 3:
                            case 4:
                            case 5:
                                eid = spc->equipment.weapon;
                                break;
                            case 6:
                                eid = spc->equipment.head;
                                break;
                            case 7:
                                eid = spc->equipment.body;
                                break;
                            case 8:
                                eid = spc->equipment.arm;
                                break;
                            case 9:
                                eid = spc->equipment.leg;
                                break;
                            }
                            if (eid != id) {
                                ca = -1;
                                price = 50000;
                            }
                        }
                    }
                    else {
                        ca = -1;
                        price = 50000;
                    }
                    break;
                }
            }

            if (ca >= 0 && ca < 10) {
                prd = 0;
                int eid = 0;
                if (ca >= 0 && ca < 6) {
                    switch (spc->job) {
                    case 0:
                        ca = 0;
                        break;
                    case 1:
                        ca = 1;
                        break;
                    case 2:
                        ca = 2;
                        break;
                    case 3:
                        ca = 3;
                        break;
                    case 4:
                        ca = 4;
                        break;
                    case 5:
                        ca = 5;
                        break;
                    }
                }
                il = saveData->GetItemList(CharacterIDOf(cmndTargetPrev));
                for (i = 0; i < 40; il++, i++) {
                    if (il->category == ca && il->id >= 0) {
                        prt = ccGetItemPrice(ca, il->id);
                        if (prd < prt) {
                            prd = prt;
                            id = il->id;
                        }
                    }
                }
                switch (ca) {
                case 0:
                case 1:
                case 2:
                case 3:
                case 4:
                case 5:
                    eid = spc->equipment.weapon;
                    break;
                case 6:
                    eid = spc->equipment.head;
                    break;
                case 7:
                    eid = spc->equipment.body;
                    break;
                case 8:
                    eid = spc->equipment.arm;
                    break;
                case 9:
                    eid = spc->equipment.leg;
                    break;
                }
                prt = ccGetItemPrice(ca, eid);
                if (prd < prt) {
                    prd = prt;
                    id = eid;
                }
                prd *= ccGetItemTradeRate(spcPresentRateTbl[CharacterIDOf(cmndTargetPrev) - 1], ca, id);
                price -= prd / 10;
            }
            else {
                pvt += 4;
            }
#endif

            fs = 0;
            voiceOfs = 0;

#ifdef VERSION_JP
            m = spcMsgPresent[CharacterIDOf(cmndTargetPrev)];
            if (price < 100) {
                fs = 1;
            }
            else if (price >= 100 && price < 5000) {
                m += 1;
                fs = 10;
                voiceOfs = 1;
            }
            else if (price < 10000) {
                m += 2;
                fs = 20;
                voiceOfs = 2;
            }
            else if (price < 200000) {
                m += 3;
                fs = 50;
                voiceOfs = 3;
            }
            else if (price >= 200000) {
                m += 4;
                fs = 100;
                voiceOfs = 4;
            }
#elif defined(VERSION_US)
            if (saveData->talkNum[cmndTargetPrev->base->id] == 0) {
                m = spcMsgPresent10[cmndTargetPrev->base->id];
            }
            else {
                m = spcMsgPresent11[cmndTargetPrev->base->id];
            }
            if (price < 100) {
                fs = 1;
            }
            else if (price < 5000) {
                m += 1;
                fs = 10;
                voiceOfs = 1;
            }
            else if (price < 10000) {
                m += 2;
                fs = 20;
                voiceOfs = 2;
            }
            else if (price < 20000) {
                m += 3;
                fs = 50;
                voiceOfs = 3;
            }
            else if (price >= 20000) {
                m += 4;
                fs = 100;
                voiceOfs = 4;
            }
#else
            if (saveData->CheckTalkNum(CharacterIDOf(cmndTargetPrev)) == 0) {
                m = spcMsgPresent10[cmndTargetPrev->base->id];
            }
            else {
                m = spcMsgPresent11[cmndTargetPrev->base->id];
            }
            if (price < pvt[0]) {
                fs = 1;
            }
            else if (price < pvt[1]) {
                m += 1;
                fs = 10;
                voiceOfs = 1;
            }
            else if (price < pvt[2]) {
                m += 2;
                fs = 20;
                voiceOfs = 2;
            }
            else if (price < pvt[3]) {
                m += 3;
                fs = 50;
                voiceOfs = 3;
            }
            else {
                m += 4;
                fs = 100;
                voiceOfs = 4;
            }
#endif
            saveData->AddFriendship(CharacterIDOf(cmndTargetPrev), fs);
#if defined(VERSION_KR) || defined(VERSION_PAL)
            OpenEvMsg(m, CharBaseName(cmndTargetPrev), -32, voiceOfs + CharBaseIdNoCSE(cmndTargetPrev) * 5);
#else
            OpenEvMsg(m, cmndTargetPrev->base->name, -32, voiceOfs + cmndTargetPrev->base->id * 5);
#endif
            proccess++;
        }
        break;
    case 7:
        if (ccMsg->Check(0)) {
            ccMsg->Close();
            if (!still) {
                ccSleepAllThread();
                StillOn();
            }

            bgStatus = 1;
            waitCount = 0;
            proccess++;
        }
        break;
    case 8:

        if (waitCount++ > 8) {
#ifdef VERSION_PAL
            char str[64];

            // The gift is handed over once the reply has closed
            SetItemList(0, ml->page, itlist, 0);
            il = &itlist[ml->index];
            saveData->AddSpcPresent(CharacterIDOf(cmndTargetPrev), temp[0] * ccGetItemPrice(il->category, il->id));
            trapNum = AddSpcItem(cmndTargetPrev, il->category, il->id, temp[0], 1);
            saveData->DelItem(0, il->category, il->id, temp[0]);

            strcpy(str, CharBaseName(cmndTargetPrev));
            strcat(str, ccKanjiStrSeparate(presentMenuHelp[3 + trapNum], 0));

            strcat(str, "#G");
            strcat(str, ccGetItemName(itemNum >> 16, itemNum & 0xFFFF));
            strcat(str, LOCALIZED("#W.", "#W.", "#W", "#W.", "#W."));
#if LANGUAGE == LANGUAGE_GERMAN
            strcat(str, ccKanjiStrSeparate(presentMenuHelp[trapNum + 3], 1));
#endif
            ccMsg->OpenInfo(str, 0, 0, 0, -1, -1);
#elif defined(VERSION_US)
            char str[64];

            strcpy(str, cmndTargetPrev->base->name);
            strcat(str, ccKanjiStrSeparate(presentMenuHelp[3 + trapNum], 0));

            strcat(str, "#G");
            strcat(str, ccGetItemName(itemNum >> 16, itemNum & 0xFFFF));
            strcat(str, "#W.");
            ccMsg->OpenInfo(str, 0, 0, 0, -1, -1);
#else
            char str[2][64];

#ifdef VERSION_JP
            strcpy(str[0], cmndTargetPrev->base->name);
#else
            // The gift is handed over once the reply has closed
            SetItemList(0, ml->page, itlist, 0);
            il = &itlist[ml->index];
            saveData->AddSpcPresent(CharacterIDOf(cmndTargetPrev), temp[0] * ccGetItemPrice(il->category, il->id));
            trapNum = AddSpcItem(cmndTargetPrev, il->category, il->id, temp[0], 1);
            saveData->DelItem(0, il->category, il->id, temp[0]);

            strcpy(str[0], CharBaseName(cmndTargetPrev));
#endif
            strcat(str[0], ccKanjiStrSeparate(presentMenuHelp[3 + trapNum], 0));

            strcpy(str[1], "#G");
            strcat(str[1], ccGetItemName(itemNum >> 16, itemNum & 0xFFFF));
            strcat(str[1], ccKanjiStrSeparate(presentMenuHelp[3 + trapNum], 1));
            OpenInfo2(str[0], str[1]);
#endif

            if (trapNum == 2) {
#ifdef VERSION_JP
                ccSeOn(91);
#else
                ccSeOn(92);
#endif
            }
            proccess++;
        }
        break;
    case 9:

        if (ccMsg->Check(0)) {
            ccMsg->Close();
            bgStatus = 3;
            ccWakeAllThread();
            Disp();
            ccBreathThread(1);
            StillOff();

            cmndTargetFix = 0;
            if (cmndTargetPrev) {
                cmndTargetPrev->EntryAffect(plw.pw, 0, 0, 0, 0);

#ifndef VERSION_JP
                ccSpcMessagePresentOtherFellow(cmndTargetPrev);
#endif
            }
            CloseMenu();
        }
        break;
    case 10:

        ccChangeCmndTarget(cmndTargetPrev);
        if (mode == 1 && still == 1) {
            ccWakeAllThread();
            Disp();
            ccBreathThread(1);
            StillOff();
        }
        bgStatus = 3;
        BackMenu();
        break;
    case 20:

        ccMsg->OpenInfo(ccKanjiStrSeparate(presentMenuHelp[2], 0), 0, 0, 0, -1, -1);
        waitCount = 0;
        proccess++;
        break;
    case 21:
        if (waitCount++ > 15) {
            proccess++;
        }
        break;
    case 22:
        if (CancelPush()) {
            ccMsg->Close();
            proccess = 10;
        }
        break;
    }
}

#if defined(VERSION_KR) || defined(VERSION_PAL)
#pragma opt_loop_invariants reset
#endif

// ThrowItemMenuDisp, labelled for giving
void ccMenuCtrl::PresentMenuDisp()
{
    ccMenuList* ml;
    int x;
    int y;
    ml = &menuList[menu];

    ItemMenuDisp();

    if (exceptionDisp == 2) {
        x = ml->x * 14 + 87;
        y = (ml->select - ml->dy) * 20 + 112;
        menuWindowPr->SetColor(7);
        menuWindowPr->SetAlpha(alpha);
        menuWindowPr->SetPos(x, y - 16);
        menuWindowPr->DispSquareW2(5, 2, 1, 0);
        menuWindowPr->DispSelectCursol(x, y, 8, 0, alpha, 6);
        menuKanjiPr->Extract(shopStr);
        menuKanjiPr->SetClm(MENU_TEXT_COLUMNS, 0, 0, 1);
        menuKanjiPr->SetColor(7);
        menuKanjiPr->SetAlpha(alpha);
        menuKanjiPr->SetPos(x + 14, y);
        menuKanjiPr->MakePacket(5, 1);
        font->SetColor(22);
        font->SetAlpha(alpha);

        font->SetPos(x + 106, y);
        font->MakeNum(0, 2, waitCount);
    }
}

// Sells at half price
void ccMenuCtrl::SellMenu()
{
    ccMenuList* ml;
    ccItemList itlist[40];
    ccMsgData m;
    ccItemList* il;
    int x;
    int i;
    int mn;
#if defined(VERSION_JP) || defined(VERSION_KR)
    char str[2][41];
#else
    char str[65];
#endif
    char strN[33];

    ml = &menuList[menu];
    switch (proccess) {
    case 0:
        exceptionDisp = 1;
        bgStatus = 1;
        ml->pageNum = 5;
        if (ml->page >= ml->pageNum) {
            ml->page = ml->pageNum - 1;
        }

        if (ml->page < 0) {
            ml->page = 0;
        }

        SetItemList(0, ml->page, itlist, 1);
        proccess++;
        break;
    case 1:
        x = ml->page;
        SelectScr(ml->pageNum, 0, 0);
        if (x != ml->page) {
            kanjiAlpha = -24;
        }

        SetItemList(0, ml->page, itlist, 1);
        il = &itlist[ml->select];
        if (ccSys->pad[0].push & 0x10) {
            if (il->category >= 0 && il->category < 10) {
                ccSeOn(18);
                itemNum = (il->category << 16) | il->id;
#ifdef VERSION_JP
                ChangeMenu(62);
#else
                ChangeMenu(64);
#endif
                break;
            }
        }

        i = OkCancelPush();
        if (i == saveData->assignPADcancel) {
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
            ccChangeCmndTarget(cmndTargetPrev);
            ccWakeAllThread();
            Disp();
            ccBreathThread(1);
            StillOff();
            bgStatus = 3;
            BackMenu();
            break;
        }

        if (i == saveData->assignPADok) {
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
            if (il->category >= 0) {
                exceptionDisp = 2;
                waitCount = 1;
                proccess++;
            }
        }

        m.emode = 0x100;
        SetItemHelp(&m, il->category, il->id);
        ccMsg->DispMsg(&m, 0);
        break;
    case 2:
        SetItemList(0, ml->page, itlist, 0);
        il = &itlist[ml->select];
        mn = il->num;
        if (ccSys->pad[0].repeat & 0x1000) {
            waitCount++;
            if (waitCount > mn) {
                waitCount = mn;
            }
            else {
                ccSeOn(17);
            }
        }
        else if (ccSys->pad[0].repeat & 0x4000) {
            waitCount--;
            if (waitCount <= 0) {
                waitCount = 1;
            }
            else {
                ccSeOn(17);
            }
        }
        else if (ccSys->pad[0].repeat & 0x8000) {
            if (waitCount < mn) {
                waitCount += 10;
                ccSeOn(17);
                if (waitCount > mn) {
                    waitCount = mn;
                }
            }
            else {
                waitCount = mn;
            }
        }
        else if (ccSys->pad[0].repeat & 0x2000) {
            if (waitCount > 1) {
                waitCount -= 10;
                ccSeOn(17);
                if (waitCount <= 0) {
                    waitCount = 1;
                }
            }
            else {
                waitCount = 1;
            }
        }

        i = OkCancelPush();
        if (i == saveData->assignPADcancel) {
            exceptionDisp = 1;
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
            proccess = 1;
        }
        else if (i == saveData->assignPADok) {
            menuStatus = 3;
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
            proccess++;
        }

        m.emode = 0x100;
        m.str[0] = 0;
        m.str[1] = ccKanjiStrSeparate(sellMenuHelp[0], 0);
        m.str[2] = ccKanjiStrSeparate(sellMenuHelp[0], 1);
        m.str[3] = ccKanjiStrSeparate(sellMenuHelp[0], 2);
        ccMsg->DispMsg(&m, 0);
        break;
    case 3:
        if (!menuStatus) {
            SetItemList(0, ml->page, itlist, 0);
            il = &itlist[ml->select];
#if defined(VERSION_JP) || defined(VERSION_KR)
            strcpy(str[0], "#G");
            strcat(str[0], ccGetItemName(il->category, il->id));
            strcat(str[0], ccKanjiStrSeparate(sellMenuHelp[1], 0));
            dec2sjis(waitCount, strN, 16, 0);
            strcat(str[0], strN);
            strcat(str[0], ccKanjiStrSeparate(sellMenuHelp[1], 1));
#else
            strcpy(str, ccKanjiStrSeparate(sellMenuHelp[1], 0));
            dec2sjis(waitCount, strN, 16, 0);
            strcat(str, strN);
            strcat(str, " #G");
            strcat(str, ccGetItemName(il->category, il->id));
            strcat(str, ccKanjiStrSeparate(sellMenuHelp[1], 1));
#endif
            i = waitCount * (ccGetItemPrice(il->category, il->id) / 2);
            if (i > 9999999) {
                i = 9999999;
            }

            dec2sjis(i, strN, 16, 0);
#if defined(VERSION_JP) || defined(VERSION_KR)
            strcpy(str[1], strN);
            strcat(str[1], ccKanjiStrSeparate(sellMenuHelp[1], 2));
            OpenInfo2(str[0], str[1]);
#else
            strcat(str, strN);
            strcat(str, ccKanjiStrSeparate(sellMenuHelp[1], 2));
            ccMsg->OpenInfo(str, 0, 0, 0, -1, -1);
#endif
            exceptionDisp = 0;
            menuStatus = 1;
            ml->disp = 11;
            ml->sx = ml->x;
            ml->sy = ml->y;
            ml->x = 6;
            ml->y = 2;
            ml->index = ml->select;
            ml->select = 0;
            SetKanji(menuKanji, dialogDefault);
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
            proccess++;
        }
        break;
    case 4:
#ifdef VERSION_JP
        Select(0, 0);
#else
        Select(0, 0, 0);
#endif
        i = OkCancelPush();
        if (i == saveData->assignPADcancel) {
            menuStatus = 3;
            ccMsg->Close();
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
            proccess++;
        }
        else if (i == saveData->assignPADok) {
            ccMsg->Close();
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
            if (ml->select == 1) {
                menuStatus = 3;
                proccess++;
            }
            else {
                SetItemList(0, ml->page, itlist, 0);
                il = &itlist[ml->index];
                mn = plw.pw->base->gold;
#if defined(VERSION_KR) || defined(VERSION_PAL)
                {
                    int g = mn + waitCount * (ccGetItemPrice(il) / 2);
                    SetGold(plw.pw, g);
                }
#else
                SetGold(plw.pw, mn + waitCount * (ccGetItemPrice(il) / 2));
#endif
                saveData->DelItem(0, il->category, il->id, waitCount);
                menuStatus = 3;
                proccess++;
            }
        }
        break;
    case 5:
        if (!menuStatus) {
            ml->select = ml->index;
            ml->x = ml->sx;
            ml->y = ml->sy;
            ml->disp = 4;
            exceptionDisp = 1;
            menuStatus = 1;
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
            proccess = 1;
        }
        break;
    }
}

void ccMenuCtrl::SellMenuDisp()
{
    ccMenuList* ml;
    ccItemList itlist[40];
    ccItemList* il;
    int n0;
    int n1;
    int pr;
    ItemMenuDisp();

    ml = &menuList[menu];

    SetItemList(0, ml->page, itlist, 0);
    il = &itlist[ml->select];

    menuWindow->SetColor(7);
    menuWindow->SetAlpha(alpha);
    menuWindow->SetPos(39.0f, 282.0f);
    menuWindow->DispSquareW2(3, 7, 1, 0);

    menuKanjiPr->Extract(shopStr);
    menuKanjiPr->SetClm(MENU_TEXT_COLUMNS, 0, 0, 1);
    menuKanjiPr->SetColor(7);
    menuKanjiPr->SetAlpha(alpha);
    menuKanjiPr->SetPos(51.0f, 298.0f);
    menuKanjiPr->MakePacket(0, 1);
    font->SetColor(7);
    font->SetAlpha(alpha);
    font->SetPos(107, 298);
    font->MakeNum(0, 7, plw.pw->base->gold);
#ifdef VERSION_PAL
    font->MakePacketStr((char*)LOCALIZED("GP", "PO", "GM", "MO", "PO"), 0);
#else
    font->MakePacketStr((char*)"GP", 0);
#endif

    if (exceptionDisp == 2) {
        n0 = ml->x * 14 + 87;
        n1 = (ml->select - ml->dy) * 20 + 112;
        menuWindowPr->SetPos(n0, n1 - 16);
        menuWindowPr->DispSquareW2(7, 2, 1, 0);
        menuWindowPr->DispSelectCursol(n0, n1, 10, ml->select - ml->dy, alpha, 6);
        font->SetColor(22);
        font->SetAlpha(alpha);

        font->SetPos(n0 + 8, n1);
        pr = waitCount * (ccGetItemPrice(il->category, il->id) / 2);
        if (pr > 9999999) {
            pr = 9999999;
        }
        font->MakeNum(0, 7, pr);
#ifdef VERSION_PAL
        font->MakePacketStr((char*)LOCALIZED("GP", "PO", "GM", "MO", "PO"), 0);
#else
        font->MakePacketStr((char*)"GP", 0);
#endif

        font->SetPos(n0 + 134, n1);
        font->MakeNum(0, 2, waitCount);

        menuWindow->SetPos(n0, n1 + 32);
        menuWindow->DispSquareW2(7, 2, 0, 0);
#ifdef VERSION_KR
        menuKanjiPr->SetPos(n0 + 7, n1 + 40);
#else
        menuKanjiPr->SetPos(n0 + 28, n1 + 40);
#endif
        menuKanjiPr->MakePacket(1, 1);
        font->SetColor(7);
        font->SetAlpha(alpha);
        font->SetPos(n0 + 134, n1 + 40);
        font->MakeNum(0, 2, il->num);
    }
}

// Shop kind comes from the previous menu
void ccMenuCtrl::BuyMenu()
{
    ccMenuList* ml;
    ccMenuList* mlPrev;
    ccMsgData m;
    int* il;

    ml = &menuList[menu];
    mlPrev = &menuList[ml->prev];
    if (mlPrev->index & 0x100) {
        il = equipShopItemList[game->server];
    }
    else if (mlPrev->index & 0x800) {
        il = magicShopItemList[game->server];
    }
    else {
        il = itemShopItemList[game->server];
    }

    switch (proccess) {
    case 0:
        exceptionDisp = 1;
        ml->disp = 4;
        menuStatus = 1;
        bgStatus = 1;
        ml->x = 18;
        ml->my = 0;
        {
            int i;

            for (i = 0; i < ShopStockSlots; i++) {
#if defined(VERSION_KR) || defined(VERSION_PAL)
                if (il[i] >= 0) {
                    ml->my++;
                }
#else
                if (il[i] > 0) {
                    ml->my++;
                }
#endif
                else {
                    break;
                }
            }
        }

        ml->y = 8;
        if (ml->my > 8) {
            if (ml->dy > ml->my - 8) {
                ml->dy = ml->my - 8;
            }
        }
        else {
            ml->dy = 0;
        }

        if (ml->select > ml->my - 1) {
            ml->select = ml->my - 1;
        }

        proccess++;
    case 1:
        int i;

        SelectScr(0, 0, 0);
        il = &il[ml->select];
        if (ccSys->pad[0].push & 0x10) {
            if ((*il >> 16) >= 0 && (*il >> 16) < 10) {
                ccSeOn(18);
                itemNum = *il;
#ifdef VERSION_JP
                ChangeMenu(62);
#else
                ChangeMenu(64);
#endif
                break;
            }
        }

        i = OkCancelPush();
        if (i == saveData->assignPADcancel) {
            ccChangeCmndTarget(cmndTargetPrev);
            ccWakeAllThread();
            Disp();
            ccBreathThread(1);
            StillOff();
            bgStatus = 3;
            BackMenu();
        }

#ifdef VERSION_PAL
        else if (i == saveData->assignPADok && *il >= 0) {
            exceptionDisp = 2;
            if (saveData->GetItemNum(0, *il >> 16, *il & 0xFFFF) >= 99) {
                waitCount = 0;
            }
            else {
                waitCount = 1;
            }

            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
            proccess++;
        }
#else
        else if (i == saveData->assignPADok) {
            if (*il >= 0) {
                exceptionDisp = 2;
                if (saveData->GetItemNum(0, *il >> 16, *il & 0xFFFF) >= 99) {
                    waitCount = 0;
                }
                else {
                    waitCount = 1;
                }

                menuWindow->InitCursol(1);
                menuWindowPr->InitCursol(1);
                proccess++;
            }
        }
#endif

        m.emode = 0x100;
        if (*il >= 0) {
            char* str;

            str = ccGetItemComment(*il >> 16, *il & 0xFFFF);
            m.str[0] = ccGetItemName(*il >> 16, *il & 0xFFFF);
            m.str[1] = ccKanjiStrSeparate(str, 0);
            m.str[2] = ccKanjiStrSeparate(str, 1);
            m.str[3] = ccKanjiStrSeparate(str, 2);
        }
        else {
            m.str[0] = 0;
            m.str[1] = 0;
            m.str[2] = 0;
            m.str[3] = 0;
        }

        ccMsg->DispMsg(&m, 0);
        break;
    case 2:
        int mn;
#if defined(VERSION_JP) || defined(VERSION_KR)
        char str[2][41];
#else
        char str[65];
#endif
        char strN[33];
        int gold;

        il = &il[ml->select];
        mn = 99 - saveData->GetItemNum(0, *il >> 16, *il & 0xFFFF);
        if (mn > 0) {
            if (ccSys->pad[0].repeat & 0x1000) {
                waitCount++;
                if (waitCount > mn) {
                    waitCount = mn;
                }
                else {
                    ccSeOn(17);
                }
            }
            else if (ccSys->pad[0].repeat & 0x4000) {
                waitCount--;
                if (waitCount <= 0) {
                    waitCount = 1;
                }
                else {
                    ccSeOn(17);
                }
            }
            else if (ccSys->pad[0].repeat & 0x8000) {
                if (waitCount < mn) {
                    waitCount += 10;
                    ccSeOn(17);
                    if (waitCount > mn) {
                        waitCount = mn;
                    }
                }
                else {
                    waitCount = mn;
                }
            }
            else if (ccSys->pad[0].repeat & 0x2000) {
                if (waitCount > 1) {
                    waitCount -= 10;
                    ccSeOn(17);
                    if (waitCount <= 0) {
                        waitCount = 1;
                    }
                }
                else {
                    waitCount = 1;
                }
            }
        }
        else {
            waitCount = 0;
        }

        i = OkCancelPush();
        if (i == saveData->assignPADcancel) {
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
            proccess = 0;
            break;
        }

        if (i == saveData->assignPADok) {
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
            menuStatus = 3;
            gold = GetGold(plw.pw);
            if (gold < waitCount * ccGetItemPrice(*il >> 16, *il & 0xFFFF)) {
                temp[0] = 2;
                proccess = 10;
                break;
            }
            if (saveData->GetItemSlot(0) < 0 && saveData->GetItemNum(0, *il >> 16, *il & 0xFFFF) <= 0) {
                temp[0] = 3;
                proccess = 10;
                break;
            }
            if (mn <= 0) {
                temp[0] = 4;
                proccess = 10;
                break;
            }

            proccess++;
            break;
        }

        m.emode = 0x100;
        m.str[0] = 0;
        m.str[1] = ccKanjiStrSeparate(buyMenuHelp[0], 0);
        m.str[2] = ccKanjiStrSeparate(buyMenuHelp[0], 1);
        m.str[3] = ccKanjiStrSeparate(buyMenuHelp[0], 2);
        ccMsg->DispMsg(&m, 0);
        break;
    case 3:
        if (!menuStatus) {
            il = &il[ml->select];
#if defined(VERSION_JP) || defined(VERSION_KR)
            strcpy(str[0], "#G");
            strcat(str[0], ccGetItemName(*il >> 16, *il & 0xFFFF));
            strcat(str[0], ccKanjiStrSeparate(buyMenuHelp[1], 0));
            dec2sjis(waitCount, strN, 16, 0);
            strcat(str[0], strN);
            strcat(str[0], ccKanjiStrSeparate(buyMenuHelp[1], 1));
#else
            strcpy(str, ccKanjiStrSeparate(buyMenuHelp[1], 0));
            dec2sjis(waitCount, strN, 16, 0);
            strcat(str, strN);
            strcat(str, " #G");
            strcat(str, ccGetItemName(*il >> 16, *il & 0xFFFF));
            strcat(str, ccKanjiStrSeparate(buyMenuHelp[1], 1));
#endif
            i = waitCount * ccGetItemPrice(*il >> 16, *il & 0xFFFF);
            if (i > 9999999) {
                i = 9999999;
            }

            dec2sjis(i, strN, 16, 0);
#if defined(VERSION_JP) || defined(VERSION_KR)
            strcpy(str[1], strN);
            strcat(str[1], ccKanjiStrSeparate(buyMenuHelp[1], 2));
            OpenInfo2(str[0], str[1]);
#else
            strcat(str, strN);
            strcat(str, ccKanjiStrSeparate(buyMenuHelp[1], 2));
            ccMsg->OpenInfo(str, 0, 0, 0, -1, -1);
#endif
            exceptionDisp = 0;
            menuStatus = 1;
            ml->disp = 11;
            ml->x = 6;
            ml->y = 2;
            ml->index = ml->select;
            ml->select = 0;
            SetKanji(menuKanji, dialogDefault);
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
            proccess++;
        }
        break;
    case 4:
        il = &il[ml->index];
#ifdef VERSION_JP
        Select(0, 0);
#else
        Select(0, 0, 0);
#endif
        i = OkCancelPush();
        if (i == saveData->assignPADcancel) {
            menuStatus = 3;
            ccMsg->Close();
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
            proccess++;
        }
        else if (i == saveData->assignPADok) {
            ccMsg->Close();
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
            if (ml->select == 1) {
                menuStatus = 3;
                proccess++;
            }
            else {
#if defined(VERSION_KR) || defined(VERSION_PAL)
                {
                    int mn2 = plw.pw->base->gold;
                    int gold = mn2 - waitCount * ccGetItemPrice(*il >> 16, *il & 0xFFFF);
                    SetGold(plw.pw, gold);
                }
#else
                mn = plw.pw->base->gold;
                SetGold(plw.pw, mn - waitCount * ccGetItemPrice(*il >> 16, *il & 0xFFFF));
#endif
                saveData->AddItem(0, *il >> 16, *il & 0xFFFF, waitCount);
                menuStatus = 3;
                proccess++;
            }
        }
        break;
    case 5:
        if (!menuStatus) {
            ml->select = ml->index;
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
            proccess = 0;
        }
        break;
    case 10:
        if (!menuStatus) {
            if (temp[0] == 2) {
                ccMsg->OpenInfo(ccKanjiStrSeparate(buyMenuHelp[temp[0]], 0), 0, 0, 0, -1, -1);
            }
            else {
                char* strw;

                strw = buyMenuHelp[temp[0]];
                OpenInfo3(ccKanjiStrSeparate(strw, 0), ccKanjiStrSeparate(strw, 1), ccKanjiStrSeparate(strw, 2), -1, -1);
            }

            proccess++;
        }
        break;
    case 11:
        if (ccMsg->Check(0)) {
            ccMsg->Close();
            waitCount = 0;
            proccess++;
        }
        break;
    case 12:
        if (waitCount++ > 7) {
            proccess = 0;
        }
        break;
    }
}

#ifdef VERSION_PAL
#pragma opt_returnloopdepthinstatementvalue on
#endif

void ccMenuCtrl::BuyMenuDisp()
{
    ccMenuList* ml;
    ccMenuList* mlPrev;
    int i;

    ml = &menuList[menu];
    mlPrev = &menuList[ml->prev];
#ifndef VERSION_JP
    font->SetType(1);
    font->SetColor(7);
    font->SetAlpha(alpha);
    {
        int in;
        ccItemList* il1;
        int i;

        in = 0;
        il1 = saveData->GetItemList(0);
        for (i = 0; i < 40; il1++, i++) {
            if (il1->category >= 0 && il1->id >= 0 && il1->num > 0) {
                in++;
            }
        }

        font->SetPos(87, 56);
        font->MakeNum(0, 2, in);
#ifdef VERSION_US
        font->MakePacketStr((char*)"/", 0);
#else
        font->MakePacketStr("/", 0);
#endif
        font->MakeNum(0, 2, 40);
        {
            int ins;
            int i;

            ins = 0;
            il1 = saveData->GetPlItemList();
            for (i = 0; i < 99; il1++, i++) {
                if (il1->category >= 0 && il1->id >= 0 && il1->num > 0) {
                    ins++;
                }
            }

            font->SetPos(159, 56);
            font->MakeNum(0, 2, ins);
#ifdef VERSION_US
            font->MakePacketStr((char*)"/", 0);
#else
            font->MakePacketStr("/", 0);
#endif
            font->MakeNum(0, 2, 99);
        }
    }
#endif

    int* il;
    char str[177];
    int y;
    char* strI;
    int n0;
    int n1;
    int x;
    int df;

    if (mlPrev->index & 0x100) {
        il = equipShopItemList[game->server];
    }
    else if (mlPrev->index & 0x800) {
        il = magicShopItemList[game->server];
    }
    else {
        il = itemShopItemList[game->server];
    }

    str[0] = 0;
    y = 0;
    for (i = ml->dy; i < ml->my; i++) {
        if (il[i] < 0) {
            ccKanjiStrcat(str, 0, MENU_TEXT_COLUMNS);
        }
        else {
            strI = ccGetItemName(il[i] >> 16, il[i] & 0xFFFF);
            ccKanjiStrcat(str, strI, MENU_TEXT_COLUMNS);
        }

#ifdef VERSION_US
        ++y;
        if (y >= ml->y) {
            break;
        }
#else
        if (++y >= ml->y) {
            break;
        }
#endif
    }

    settingKanji[0]->Extract(str);
    menuWindow->SetType(1);
    if (exceptionDisp == 1) {
        menuWindow->SetColor(7);
        menuKanji->SetColor(7);
    }
    else {
        menuWindow->SetColor(0);
        menuKanji->SetColor(0);
    }

    menuWindow->SetAlpha(alpha);
    menuKanji->SetAlpha(alpha);
#ifdef VERSION_US
#pragma stale_hascall(1)
#endif
    menuWindow->SetPos(39.0f, 96.0f);
    menuWindow->DispSquareTag(ml->x, ml->y, 0, 1, 8);
    if (ml->y < ml->my) {
        menuWindow->SetPos(39.0f, 96.0f);
        menuWindow->DispScrollBar(ml->x, ml->y, ml->dy, ml->my);
    }

    menuKanji->SetClm(MENU_TEXT_COLUMNS, 0, 0, 1);
    menuKanji->SetPos(71.0f, 84.0f);
    menuKanji->MakePacket(0, 1);
    x = ml->x;
    if (ml->y < ml->my) {
        x--;
    }

    df = 3;
    if (exceptionDisp == 2) {
        df = 2;
    }

    menuWindow->DispSelectCursol(39.0f, (ml->select - ml->dy) * 20 + 112, x, ml->select + (ml->page << 8), alpha, df);
    if (mlPrev->index & 0x100) {
        i = 4;
    }
    else if (mlPrev->index & 0x800) {
        i = 1;
    }
    else {
        i = 0;
    }

    menuKanji->Extract(ccKanjiStrSeparate(itemMenuTag, i));
    font->SetType(1);
    font->ctrl |= 0x10;
    itemIcon->SetTexPos(0, 288, 9);
    itemIcon->SetSize(14, 16);
    settingKanji[0]->SetClm(MENU_TEXT_COLUMNS, 0, 0, 1);
    for (i = 0; i < ml->y; i++) {
#ifdef VERSION_KR
        y = i + ml->dy;
        if (il[y] >= 0) {
#else
        n0 = i + ml->dy;
        if (il[n0] >= 0) {
#endif
            if (exceptionDisp == 2) {
                font->SetColor(0);
                itemIcon->SetColor(0);
                settingKanji[0]->SetColor(0);
            }
            else {
                font->SetColor(7);
                itemIcon->SetColor(7);
                settingKanji[0]->SetColor(7);
            }

            font->SetAlpha(alpha);
            font->SetPos(187, i * 20 + 112);
#ifdef VERSION_KR
            font->MakeNum(0, 7, ccGetItemPrice(il[y] >> 16, il[y] & 0xFFFF));
            font->MakePacketStr((char*)"GP", 0);
            itemIcon->SetAlpha(alpha);
            itemIcon->SetPos(51.0f, i * 20 + 112);
            itemIcon->MakePacket(ccGetItemIcon(il[y] >> 16, il[y] & 0xFFFF), 1);
#else
            font->MakeNum(0, 7, ccGetItemPrice(il[n0] >> 16, il[n0] & 0xFFFF));
#ifdef VERSION_PAL
            font->MakePacketStr((char*)LOCALIZED("GP", "PO", "GM", "MO", "PO"), 0);
#else
            font->MakePacketStr((char*)"GP", 0);
#endif
            itemIcon->SetAlpha(alpha);
#ifdef VERSION_JP
            itemIcon->SetPos(51.0f, i * 20 + 112);
#else
            itemIcon->SetPos(51.0f, i * 20 + 110);
#endif
            itemIcon->MakePacket(ccGetItemIcon(il[n0] >> 16, il[n0] & 0xFFFF), 1);
#endif
            settingKanji[0]->SetAlpha(alpha);
            settingKanji[0]->SetPos(67.0f, i * 20 + 112);
            settingKanji[0]->MakePacket(i, 1);
        }
    }

    menuWindow->SetColor(7);
    menuWindow->SetAlpha(alpha);
    menuWindow->SetPos(39.0f, 282.0f);
    menuWindow->DispSquareW2(3, 7, 1, 0);
    str[0] = 0;
    strcat(str, shopStr);
    menuKanjiPr->Extract(str);
    menuKanjiPr->SetClm(MENU_TEXT_COLUMNS, 0, 0, 1);
    menuKanjiPr->SetColor(7);
    menuKanjiPr->SetAlpha(alpha);
    menuKanjiPr->SetPos(51.0f, 298.0f);
    menuKanjiPr->MakePacket(0, 1);
    font->SetColor(7);
    font->SetAlpha(alpha);
    font->SetPos(107, 298);
    font->MakeNum(0, 7, plw.pw->base->gold);
#ifdef VERSION_PAL
    font->MakePacketStr((char*)LOCALIZED("GP", "PO", "GM", "MO", "PO"), 0);
#else
    font->MakePacketStr((char*)"GP", 0);
#endif
    if (exceptionDisp == 2) {
        n0 = ml->x * 14 + 87;
        n1 = (ml->select - ml->dy) * 20 + 112;
        menuWindowPr->SetPos(n0, n1 - 16);
        menuWindowPr->DispSquareW2(7, 2, 1, 0);
        menuWindowPr->DispSelectCursol(n0, n1, 10, ml->select, alpha, 6);
        i = waitCount * ccGetItemPrice(il[ml->select] >> 16, il[ml->select] & 0xFFFF);
        if (i > plw.pw->base->gold || waitCount == 0) {
            font->SetColor(23);
        }
        else {
            font->SetColor(22);
        }

        if (i > 9999999) {
            i = 9999999;
        }

        font->SetAlpha(alpha);
        font->SetPos(n0 + 8, n1);
        font->MakeNum(0, 7, i);
#ifdef VERSION_PAL
        font->MakePacketStr((char*)LOCALIZED("GP", "PO", "GM", "MO", "PO"), 0);
#else
        font->MakePacketStr((char*)"GP", 0);
#endif
        font->SetPos(n0 + 134, n1);
        font->MakeNum(0, 2, waitCount);
        menuWindow->SetPos(n0, n1 + 32);
        menuWindow->DispSquareW2(7, 2, 0, 0);
#ifdef VERSION_KR
        menuKanjiPr->SetPos(n0 + 7, n1 + 40);
#else
        menuKanjiPr->SetPos(n0 + 28, n1 + 40);
#endif
        menuKanjiPr->MakePacket(1, 1);
        font->SetColor(7);
        font->SetAlpha(alpha);
        font->SetPos(n0 + 134, n1 + 40);
        font->MakeNum(0, 2, saveData->GetItemNum(0, il[ml->select] >> 16, il[ml->select] & 0xFFFF));
    }
}

#ifdef VERSION_PAL
#pragma opt_returnloopdepthinstatementvalue reset
#endif

static inline void ClearEmptyLine(char*& line)
{
    if (!*line) {
        line = 0;
    }
}

// Saving; card work runs in saveSys and reports through result
void ccMenuCtrl::RecordMenu()
{
    ccMenuList* ml = &menuList[menu];
    int i;
    switch (proccess) {
    case 0:

        saveSys->StartReq(3);
        menuStatus = 0;
        bgStatus = 1;
        ml->disp = 4;
        ml->index = saveSys->GetPort();
        ml->page = saveSys->GetFileNum();
        ml->select = ml->index;
        ml->sx = 4;
        waitCount = 0;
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
#ifdef VERSION_JP
        Select(0, 0);
#else
        Select(0, 0, 0);
#endif
        ml->index = ml->select;
        i = OkCancelPush();
        if (i == saveData->assignPADok) {
            menuWindow->InitCursol(1);
            saveSys->LoadInfoReq(ml->index);
            menuStatus = 3;
            ml->select = 0;
            waitCount = 10;
            proccess++;
        }
        else if (i == saveData->assignPADcancel) {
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
            ml->x = 27;
            ml->y = 12;
            ml->select = ml->page;
            menuWindow->InitCursol(1);
            saveSys->SaveSelectReq();
            proccess++;
        }
        break;
    case 5:

#ifdef VERSION_JP
        if (saveSys->result == 22) {
            exceptionDisp = 2;
            menuStatus = 1;

            ml->select = ml->page;
            Select(0, 0);
#else
        if (saveSys->result == 0x19) {
            exceptionDisp = 2;
            menuStatus = 1;

            ml->select = ml->page;
            Select(0, 0, 0);
#endif
            ml->page = ml->select;

            i = OkCancelPush();
            if (i == saveData->assignPADok) {
                menuWindow->InitCursol(1);

                saveSys->SaveDataReq(ml->page);
                menuStatus = 3;
                ml->select = 0;
                waitCount = 10;
                proccess++;
            }
            else if (i == saveData->assignPADcancel) {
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

        if (waitCount == 0) {
            if (saveSys->result == 1) {
                proccess = 4;
            }
        }
        break;
    case 100:

        saveSys->EndReq();
        menuStatus = 3;
        bgStatus = 3;
        proccess++;
        break;
    case 101:
        if (menuStatus == 0) {
            exceptionDisp = 0;
            ccChangeCmndTarget(cmndTargetPrev);
            ccWakeAllThread();
            Disp();
            ccBreathThread(1);
            StillOff();

            BackMenu();
        }
        break;
    }

    if (waitCount > 0) {
        waitCount--;
    }
    else {
        waitCount = 0;
    }

    if (proccess && (int)proccess < 100) {
        int pn;
        int pns;
        int i;
        char* str;
        char* str0;
        char* str1;
        char* str2;
        char* str3;
        ccMsgData m;
        pn = saveSys->GetResult();
        pns = pn & 0xFFF;

        if (pns == 0) {
            if (proccess != 1) {
                saveSys->NextProccess(0);
                menuStatus = 3;
                waitCount = 10;
                proccess = 1;
            }
        }

        if (pns == 2) {
            saveSys->LoadInfoReq(ml->index);
        }

        if (pns == SAVE_WRITE_DONE) {
            ConfirmSave(pn, ml->sx, waitCount);
        }
        else if (pns == SAVE_DIRECTORY_CREATED) {
            ConfirmSave(pn, ml->sx, waitCount);
        }
        else if (pns == SAVE_CARD_FORMATTED) {
            ConfirmSave(pn, ml->sx, waitCount);
        }
        else if (pns == 0 || pns == SAVE_WRITE_FAILED || pns == SAVE_READ_FAILED || pns == SAVE_DIRECTORY_FAILED || pns == SAVE_FORMAT_FAILED) {
            if (pn != ml->sx) {
                waitCount = 10;
            }
        }

        if ((pns = pn & 0x3000) != 0) {
            if (menuStatus != 0 && menuStatus != 3) {
                menuStatus = 3;
                waitCount = 10;
            }
            if (waitCount == 0) {
                if (OkPush()) {
                    saveSys->NextProccess(0);
                    waitCount = 10;
                    ccMsg->cursol = 0;
                }
            }
        }

        if (pn & 0x8000) {
            if (menuStatus == 0 && waitCount == 0) {
                exceptionDisp = 0;
                menuStatus = 1;
                ml->disp = 11;
                ml->x = 6;
                ml->y = 2;
                ml->select = 1;
                menuWindow->InitCursol(1);
                SetKanji(menuKanji, dialogDefault);
            }

            if (waitCount == 0) {
#ifdef VERSION_JP
                Select(0, 0);
#else
                Select(0, 0, 0);
#endif

                i = OkCancelPush();
                if (i == saveData->assignPADok) {
                    saveSys->NextProccess(1 - ml->select);
                    menuStatus = 3;
                    waitCount = 10;
                }
                else if (i == saveData->assignPADcancel) {
                    saveSys->NextProccess(0);
                    menuStatus = 3;
                    waitCount = 10;
                }
            }
        }
        ml->sx = pn;

        if (waitCount == 0) {
            str = saveSys->GetMessage(pn);
            if (str) {
                if (pn & 0x1B000) {
                    str0 = ccKanjiStrSeparate(str, 0);
                    str1 = ccKanjiStrSeparate(str, 1);
                    str2 = ccKanjiStrSeparate(str, 2);
                    str3 = ccKanjiStrSeparate(str, 3);
                    ClearEmptyLine(str0);
                    ClearEmptyLine(str1);
                    ClearEmptyLine(str2);
                    ClearEmptyLine(str3);
                    ccMsg->DispInfo(str0, str1, str2, str3);
                    if (pn & 0x3000) {
                        SetCursol(ccMsg, 1);
                    }
                    else if (!(pn & 0x8000)) {
                        SetCursol(ccMsg, 3);
                    }
                }
                else if (menuStatus) {
                    m.emode = 0x100;
                    m.str[0] = 0;
                    m.str[1] = ccKanjiStrSeparate(str, 0);
                    m.str[2] = ccKanjiStrSeparate(str, 1);
                    m.str[3] = ccKanjiStrSeparate(str, 2);
                    ccMsg->DispMsg(&m, 0);
                }
            }
        }
    }
}

// exceptionDisp: 1 lists card slots, 2 lists files
void ccMenuCtrl::RecordMenuDisp()
{
    ccMenuList* ml;
    int i;
    char str[177];
    int n0;
    int n1;
    int sk;
    ccSaveDataInfo* info;
    int pt;
    int hour;
    int minute;
    int sec;
    ml = &menuList[menu];

    menuKanji->Extract(recordMenuStr);
    menuKanji->SetClm(MENU_TEXT_COLUMNS, 0, 0, 1);
    menuKanji->SetColor(7);
    menuKanji->SetAlpha(alpha);

    switch (exceptionDisp) {
    case 1:

        menuWindow->SetType(1);
        menuWindow->SetColor(7);
        menuWindow->SetAlpha(alpha);
        menuWindow->SetPos(39.0f, 96.0f);
#ifdef VERSION_PAL
        menuWindow->DispSquare(LOCALIZED(ml->x, 14, 13, 12, 13), ml->y, 0);
#else
        menuWindow->DispSquare(ml->x, ml->y, 0);
#endif

        for (i = 0; i < ml->y; i++) {
            if (ml->index == i) {
#ifdef VERSION_JP
                menuWindow->DispSelectCursol(39.0f, i * 20 + 112, 9, ml->index, alpha, 3);
#elif defined(VERSION_KR)
                menuWindow->DispSelectCursol(39.0f, i * 20 + 112, 16, ml->index, alpha, 3);
#elif defined(VERSION_PAL)
                menuWindow->DispSelectCursol(39.0f, i * 20 + 112, LOCALIZED(11, 14, 13, 12, 13), ml->index, alpha, 3);
#else
                menuWindow->DispSelectCursol(39.0f, i * 20 + 112, 11, ml->index, alpha, 3);
#endif
            }

#ifdef VERSION_JP
            menuKanji->SetPos(53.0f, i * 20 + 112);
#elif defined(VERSION_KR)
            menuKanji->SetPos(57.0f, i * 20 + 112);
            menuKanji->MakePacket(4, 1);
            menuKanji->SetPos(123.0f, i * 20 + 112);
        menuKanji->MakePacket(5, 1);
        menuKanji->SetPos(227.0f, i * 20 + 112);
#elif defined(VERSION_PAL)
            menuKanji->SetPos(53.0f, i * 20 + 112);
            menuKanji->MakePacket(4, 1);
            menuKanji->SetPos(LOCALIZED(149.0f, 173.0f, 149.0f, 173.0f, 141.0f), i * 20 + 112);
#else
            menuKanji->SetPos(53.0f, i * 20 + 112);
            menuKanji->MakePacket(4, 1);
            menuKanji->SetPos(149.0f, i * 20 + 112);
#endif
            menuKanji->MakePacket(i, 1);
        }
        break;
    case 2:

        n0 = 256 - (ml->x + 2) * 14 / 2;

        menuWindow->SetType(1);
        menuWindow->SetColor(7);
        menuWindow->SetAlpha(alpha);
        menuWindow->SetPos(n0, 64.0f);
        menuWindow->DispSquare(ml->x, ml->y, 0);
        font->SetType(1);
        font->ctrl &= ~0x10; // Eight file names per settingKanji
        sk = 0;

        for (i = 0; i < 12; i++) {
            if (i % 8 == 0) {
                str[0] = 0;
                settingKanji[sk]->SetClm(MENU_TEXT_COLUMNS, 0, 0, 1);
            }
            n1 = i % 8;
            if (ml->page == i) {
                menuWindow->DispSelectCursol(n0, i * 20 + 80, ml->x, ml->page, alpha, 3);
            }

            info = saveSys->GetInfo(i);

            if (info->clearFlag >= volumeNum) {
                menuKanji->SetColor(6);
                settingKanji[sk]->SetColor(6);
                font->SetColor(6);
            }
            else if (info->parodyFlag) {
                menuKanji->SetColor(18);
                settingKanji[sk]->SetColor(18);
                font->SetColor(18);
            }
            else {
                menuKanji->SetColor(7);
                settingKanji[sk]->SetColor(7);
                font->SetColor(7);
            }
            menuKanji->SetAlpha(alpha);
            settingKanji[sk]->SetAlpha(alpha);
            font->SetAlpha(alpha);

            menuKanji->SetPos(n0 + 14, i * 20 + 80);
            menuKanji->MakePacket(3, 1);
#ifdef VERSION_PAL
            font->SetPos(n0 + LOCALIZED(56, 74, 56, 56, 56), i * 20 + 82);
#else
            font->SetPos(n0 + 56, i * 20 + 80);
#endif
            if (i < 9) {
                font->MakeNum(0, 1, 0);
                font->MakeNum(0, 1, i + 1);
            }
            else {
                font->MakeNum(0, 2, i + 1);
            }
            font->MakePacketStr((char*)":", 0);
            if (info->status) {
#ifdef VERSION_PAL
                ccKanjiStrcat(str, info->name, MENU_TEXT_COLUMNS);
                settingKanji[sk]->SetPos(n0 + LOCALIZED(95, 113, 95, 95, 95), i * 20 + 80);
#else
                ccKanjiStrcat(str, info->name, MENU_TEXT_COLUMNS);
                settingKanji[sk]->SetPos(n0 + 95, i * 20 + 80);
#endif
                settingKanji[sk]->MakePacket(n1, 1);
#ifdef VERSION_PAL
                font->SetPos(n0 + LOCALIZED(220, 230, 220, 220, 220), i * 20 + 80);
                font->MakePacketStr((char*)LOCALIZED("Lv.", "Nv.", "Lv.", "Lv.", "Nv."), 0);
                font->SetPos(n0 + LOCALIZED(250, 260, 250, 250, 250), i * 20 + 80);
#else
                font->SetPos(n0 + 220, i * 20 + 80);
                font->MakePacketStr((char*)"Lv.", 0);
                font->SetPos(n0 + 250, i * 20 + 80);
#endif
                if (info->level < 10) {
                    font->MakeNum(0, 1, 0);
                    font->MakeNum(0, 1, info->level);
                }
                else {
                    font->MakeNum(0, 2, info->level);
                }
                font->SetPos(n0 + 282, i * 20 + 80); // Play time is frames at 60/s; adding 100 forces a leading zero
                if (info->playtime < 999 * 216000 + 59 * 3600 + 59 * 60) {
                    pt = info->playtime;
                    hour = pt / 216000;
                    pt -= hour * 216000;
                    minute = pt / 3600;
                    pt -= minute * 3600;
                    sec = pt / 60;

                    if (minute < 10) {
                        minute += 100;
                    }
                    if (sec < 10) {
                        sec += 100;
                    }
                    font->MakeNum(0, 3, hour);
                    font->MakePacketStr((char*)":", 0);
                    font->MakeNum(0, 2, minute);
                    font->MakePacketStr((char*)":", 0);
                    font->MakeNum(0, 2, sec);
                }
                else {
                    font->MakePacketStr((char*)"999:59:59", 0);
                }
            }
            else {
#ifdef VERSION_JP
                ccKanjiStrcat(str, recordMenuStr + 36, MENU_TEXT_COLUMNS);

                settingKanji[sk]->SetPos(n0 + 95, i * 20 + 80);
#elif defined(VERSION_PAL)
                ccKanjiStrcat(str, recordMenuStr + 32, MENU_TEXT_COLUMNS);

                settingKanji[sk]->SetPos(n0 + LOCALIZED(95, 113, 95, 95, 95), i * 20 + 80);
#else
                ccKanjiStrcat(str, recordMenuStr + 32, MENU_TEXT_COLUMNS);

                settingKanji[sk]->SetPos(n0 + 95, i * 20 + 80);
#endif
                settingKanji[sk]->MakePacket(n1, 1);
            }
            if (n1 == 7) {
                settingKanji[sk]->Extract(str);
                sk++;
            }
        }
        if (i % 8) {
            settingKanji[sk]->Extract(str);
        }
        break;
    }
}

// Stack cap 99; rows that cannot be deposited set reverseHead bits
void ccMenuCtrl::ItemDepositMenu()
{
    ccMenuList* ml;
    ccItemList itlist[40];
    ccMsgData m;
    ccItemList* il;
    int x;
    ml = &menuList[menu];

    switch (proccess) {
    case 0:
        exceptionDisp = 1;
        menuStatus = 1;
        bgStatus = 1;
        ml->pageNum = 5;

        if (ml->page >= ml->pageNum) {
            ml->page = ml->pageNum - 1;
        }
        if (ml->page < 0) {
            ml->page = 0;
        }
        SetItemList(0, ml->page, itlist, 1);
        proccess++;
        break;
    case 1:
        x = ml->page;
        SelectScr(ml->pageNum, 0, 0);
        if (x != ml->page) {
            kanjiAlpha = -24;
        }
        SetItemList(0, ml->page, itlist, 1);
        il = &itlist[ml->select];

#ifndef VERSION_JP
        reverseHead = 0;
        for (int i = ml->dy; i < ml->y + ml->dy; i++) {
            if (itlist[i].category >= 0 && itlist[i].id >= 0 && itlist[i].num > 0) {
                int in;
                in = saveData->GetPlItemNum(itlist[i].category, itlist[i].id);
                if (in > 0) {
                    if (in >= 99) {
                        reverseHead |= 1 << (i - ml->dy);
                    }
                }

                else if (saveData->GetPlItemSlot() < 0) {
                    reverseHead |= 1 << (i - ml->dy);
                }
            }
        }
#endif

        if (ccSys->pad[0].push & 0x10) {
            if (il->category >= 0 && il->category < 10) {
                ccSeOn(18);
                itemNum = (il->category << 16) | il->id;
#ifdef VERSION_JP
                ChangeMenu(62);
#else
                ChangeMenu(64);
#endif
                break;
            }
        }
        int i;
        i = OkCancelPush();
        if (i == saveData->assignPADcancel) {
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
            ccChangeCmndTarget(cmndTargetPrev);
            ccWakeAllThread();
            Disp();
            ccBreathThread(1);
            StillOff();

            bgStatus = 3;
            BackMenu();
            break;
        }
        if (i == saveData->assignPADok) {
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
            if (il->id >= 0 && il->num > 0) {
                if (saveData->GetPlItemSlot() < 0 && saveData->GetPlItemNum(il->category, il->id) <= 0) {
                    menuStatus = 3;
                    waitCount = 2;
                    proccess = 10;
                    break;
                }
                if (saveData->GetPlItemNum(il->category, il->id) >= 99) {
                    menuStatus = 3;
                    waitCount = 3;
                    proccess = 10;
                    break;
                }
                exceptionDisp = 2;
                waitCount = 1;
                proccess++;
            }
        }

        m.emode = 0x100;
        SetItemHelp(&m, il->category, il->id);
        ccMsg->DispMsg(&m, 0);
        break;
    case 2:
        int mn;
        int sn;
        SetItemList(0, ml->page, itlist, 0);
        il = &itlist[ml->select];
        mn = il->num;
        sn = 99 - saveData->GetPlItemNum(il->category, il->id);
        if (sn < mn) {
            mn = sn;
        }
        if (ccSys->pad[0].repeat & 0x1000) {
            if (waitCount < mn) {
                ccSeOn(17);
                waitCount++;
            }
            else {
                waitCount = mn;
            }
        }
        else if (ccSys->pad[0].repeat & 0x4000) {
            if (waitCount > 1) {
                ccSeOn(17);
                waitCount--;
            }
            else {
                waitCount = 1;
            }
        }
        else if (ccSys->pad[0].repeat & 0x8000) {
            if (waitCount < mn) {
                waitCount += 10;
                ccSeOn(17);
                if (waitCount > mn) {
                    waitCount = mn;
                }
            }
            else {
                waitCount = mn;
            }
        }
        else if (ccSys->pad[0].repeat & 0x2000) {
            if (waitCount > 1) {
                waitCount -= 10;
                ccSeOn(17);
                if (waitCount <= 0) {
                    waitCount = 1;
                }
            }
            else {
                waitCount = 1;
            }
        }

        i = OkCancelPush();
        if (i == saveData->assignPADcancel) {
            exceptionDisp = 1;
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
            proccess = 1;
        }
        else if (i == saveData->assignPADok) {
            menuStatus = 3;
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
            proccess++;
        }

        m.emode = 0x100;
        m.str[0] = 0;
        m.str[1] = ccKanjiStrSeparate(itemDepositMenuHelp[0], 0);
        m.str[2] = ccKanjiStrSeparate(itemDepositMenuHelp[0], 1);
        m.str[3] = ccKanjiStrSeparate(itemDepositMenuHelp[0], 2);
        ccMsg->DispMsg(&m, 0);
        break;
    case 3:

        if (!menuStatus) {
            char str[41];
            char strN[33];
            SetItemList(0, ml->page, itlist, 0);
            il = &itlist[ml->select];

#ifdef VERSION_US
            strcpy(str, ccKanjiStrSeparate(itemDepositMenuHelp[1], 0));
#elif defined(VERSION_JP) || defined(VERSION_KR)
            strcpy(str, "#G");
            strcat(str, ccGetItemName(il->category, il->id));
            strcat(str, ccKanjiStrSeparate(itemDepositMenuHelp[1], 0));
#endif
            dec2sjis(waitCount, strN, 16, 0);
#ifdef VERSION_PAL
#if LANGUAGE == LANGUAGE_SPANISH
            sprintf(str, "Depositas %s unidades de #G%s#W.", strN, ccGetItemName(il->category, il->id));
#else
            strcpy(str, ccKanjiStrSeparate(itemDepositMenuHelp[1], 0));
            strcat(str, strN);
            strcat(str, " #G");
            strcat(str, ccGetItemName(il->category, il->id));
            strcat(str, "#W.");
#endif
#elif defined(VERSION_US)
            strcat(str, strN);
            strcat(str, " #G");
            strcat(str, ccGetItemName(il->category, il->id));
            strcat(str, "#W.");
#else
            strcat(str, strN);
            strcat(str, ccKanjiStrSeparate(itemDepositMenuHelp[1], 1));
#endif
            ccMsg->OpenInfo(str, 0, 0, 0, -1, -1);

            exceptionDisp = 0;
            menuStatus = 1;
            ml->disp = 11;
            ml->sx = ml->x;
            ml->sy = ml->y;
            ml->x = 6;
            ml->y = 2;
            ml->index = ml->select;
            ml->select = 0;
            SetKanji(menuKanji, dialogDefault);
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
#ifndef VERSION_JP
            reverseHead = 0;
#endif
            proccess++;
        }
        break;
    case 4:

#ifdef VERSION_JP
        Select(0, 0);
#else
        Select(0, 0, 0);
#endif
        i = OkCancelPush();
        if (i == saveData->assignPADcancel) {
            menuStatus = 3;
            ccMsg->Close();
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
            proccess++;
        }
        else if (i == saveData->assignPADok) {
            ccMsg->Close();
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
            if (ml->select == 1) {
                menuStatus = 3;
                proccess++;
            }
            else {
                SetItemList(0, ml->page, itlist, 0);
                il = &itlist[ml->index];
                saveData->AddPlItem(il->category, il->id, waitCount);
                saveData->DelItem(0, il->category, il->id, waitCount);
                menuStatus = 3;
                proccess++;
            }
        }
        break;
    case 5:

        if (!menuStatus) {
            ml->select = ml->index;
            ml->x = ml->sx;
            ml->y = ml->sy;
            ml->disp = 4;
            exceptionDisp = 1;
            menuStatus = 1;
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
            proccess = 1;
        }
        break;
    case 10:

        if (!menuStatus) {
            char* strw;
            strw = itemDepositMenuHelp[waitCount];

#if defined(VERSION_JP) || defined(VERSION_KR)
            if (waitCount == 2) {
                OpenInfo2(ccKanjiStrSeparate(strw, 0), ccKanjiStrSeparate(strw, 1));
            }
            else {
                OpenInfo3(ccKanjiStrSeparate(strw, 0), ccKanjiStrSeparate(strw, 1), ccKanjiStrSeparate(strw, 2), -1, -1);
            }
#else
            OpenInfo2(ccKanjiStrSeparate(strw, 0), ccKanjiStrSeparate(strw, 1));
#endif

            proccess++;
        }
        break;
    case 11:
        if (ccMsg->Check(0)) {
            ccMsg->Close();
            waitCount = 0;
            proccess++;
        }
        break;
    case 12:
        if (waitCount++ > 7) {
            proccess = 0;
        }
        break;
    }
}

void ccMenuCtrl::ItemDepositMenuDisp()
{
    ccMenuList* ml;
    ccItemList itlist[40];
    ccItemList* il;
    int x;
    int y;
    ItemMenuDisp();

    ml = &menuList[menu];

    SetItemList(0, ml->page, itlist, 0);
    il = &itlist[ml->select];

    if (exceptionDisp == 2) {
        x = ml->x * 14 + 87;
        y = (ml->select - ml->dy) * 20 + 112;
        menuWindowPr->SetColor(7);
        menuWindowPr->SetAlpha(alpha);
        menuKanjiPr->Extract(shopStr);
        menuKanjiPr->SetClm(MENU_TEXT_COLUMNS, 0, 0, 1);
        menuKanjiPr->SetColor(7);
        menuKanjiPr->SetAlpha(alpha);

        menuWindowPr->SetPos(x, y - 16);
        menuWindowPr->DispSquareW2(7, 2, 1, 0);
        menuWindowPr->DispSelectCursol(x, y, 10, 0, alpha, 6);

#ifdef VERSION_KR
        menuKanjiPr->SetPos(x + 7, y);
#else
        menuKanjiPr->SetPos(x + 12, y);
#endif
        menuKanjiPr->MakePacket(2, 1);
        font->SetColor(22);
        font->SetAlpha(alpha);

        font->SetPos(x + 136, y);
        font->MakeNum(0, 2, waitCount);

        menuWindowPr->SetColor(7);
        menuWindowPr->SetAlpha(alpha);
        font->SetColor(7);
        font->SetAlpha(alpha);

        menuWindowPr->SetPos(x, y + 32);
        menuWindowPr->DispSquareW2(7, 2, 0, 0);
#ifdef VERSION_KR
        menuKanjiPr->SetPos(x + 7, y + 40);
#else
        menuKanjiPr->SetPos(x + 12, y + 40);
#endif
        menuKanjiPr->MakePacket(4, 1);
        font->SetPos(x + 136, y + 40);
        font->MakeNum(0, 2, saveData->GetPlItemNum(il->category, il->id));

        menuWindowPr->SetPos(x, y + 64);
        menuWindowPr->DispSquareW2(7, 2, 0, 0);
#ifdef VERSION_KR
        menuKanjiPr->SetPos(x + 7, y + 72);
#else
        menuKanjiPr->SetPos(x + 12, y + 72);
#endif
        menuKanjiPr->MakePacket(1, 1);
        font->SetPos(x + 136, y + 72);
        font->MakeNum(0, 2, il->num);
    }
}

// Withdraws from storage; same limits as depositing
void ccMenuCtrl::ItemDrawMenu()
{
    ccMenuList* ml;
    ccItemList itlist[99];
    ccMsgData m;
    ccItemList* il;
    int x;
    ml = &menuList[menu];

    switch (proccess) {
    case 0:
        exceptionDisp = 1;
        menuStatus = 1;
        bgStatus = 1;
        ml->pageNum = 5;

        if (ml->page >= ml->pageNum) {
            ml->page = ml->pageNum - 1;
        }
        if (ml->page < 0) {
            ml->page = 0;
        }
        SetPlItemList(ml->page, itlist, 1);
        proccess++;
        break;
    case 1:
        x = ml->page;
        SelectScr(ml->pageNum, 0, 0);
        if (x != ml->page) {
            kanjiAlpha = -24;
        }
        SetPlItemList(ml->page, itlist, 1);
        il = &itlist[ml->select];

#ifndef VERSION_JP
        reverseHead = 0;
        for (int i = ml->dy; i < ml->y + ml->dy; i++) {
            if (itlist[i].category >= 0 && itlist[i].id >= 0 && itlist[i].num > 0) {
                int in;
                in = saveData->GetItemNum(0, itlist[i].category, itlist[i].id);
                if (in > 0) {
                    if (in >= 99) {
                        reverseHead |= 1 << (i - ml->dy);
                    }
                }

                else if (saveData->GetItemSlot(0) < 0) {
                    reverseHead |= 1 << (i - ml->dy);
                }
            }
        }
#endif

        if (ccSys->pad[0].push & 0x10) {
            if (il->category >= 0 && il->category < 10) {
                ccSeOn(18);
                itemNum = (il->category << 16) | il->id;
#ifdef VERSION_JP
                ChangeMenu(62);
#else
                ChangeMenu(64);
#endif
                break;
            }
        }
        int i;
        i = OkCancelPush();
        if (i == saveData->assignPADcancel) {
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
            ccChangeCmndTarget(cmndTargetPrev);
            ccWakeAllThread();
            Disp();
            ccBreathThread(1);
            StillOff();

            bgStatus = 3;
            BackMenu();
            break;
        }
        if (i == saveData->assignPADok) {
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
            if (il->id >= 0 && il->num > 0) {
                if (saveData->GetItemSlot(0) < 0 && saveData->GetItemNum(0, il->category, il->id) <= 0) {
                    menuStatus = 3;
                    waitCount = 2;
                    proccess = 10;
                    break;
                }
                if (saveData->GetItemNum(0, il->category, il->id) >= 99) {
                    menuStatus = 3;
                    waitCount = 3;
                    proccess = 10;
                    break;
                }
                exceptionDisp = 2;
                waitCount = 1;
                proccess++;
            }
        }

        m.emode = 0x100;
        SetItemHelp(&m, il->category, il->id);
        ccMsg->DispMsg(&m, 0);
        break;
    case 2:
        int mn;
        int sn;
        SetPlItemList(ml->page, itlist, 0);
        il = &itlist[ml->select];
        mn = il->num;
        sn = 99 - saveData->GetItemNum(0, il->category, il->id);
        if (sn < mn) {
            mn = sn;
        }
        if (ccSys->pad[0].repeat & 0x1000) {
            if (waitCount < mn) {
                ccSeOn(17);
                waitCount++;
            }
            else {
                waitCount = mn;
            }
        }
        else if (ccSys->pad[0].repeat & 0x4000) {
            if (waitCount > 1) {
                ccSeOn(17);
                waitCount--;
            }
            else {
                waitCount = 1;
            }
        }
        else if (ccSys->pad[0].repeat & 0x8000) {
            if (waitCount < mn) {
                waitCount += 10;
                ccSeOn(17);
                if (waitCount > mn) {
                    waitCount = mn;
                }
            }
            else {
                waitCount = mn;
            }
        }
        else if (ccSys->pad[0].repeat & 0x2000) {
            if (waitCount > 1) {
                ccSeOn(17);
                waitCount -= 10;
                if (waitCount <= 0) {
                    waitCount = 1;
                }
            }
            else {
                waitCount = 1;
            }
        }

        i = OkCancelPush();
        if (i == saveData->assignPADcancel) {
            exceptionDisp = 1;
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
            proccess = 1;
        }
        else if (i == saveData->assignPADok) {
            menuStatus = 3;
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
            proccess++;
        }

        m.emode = 0x100;
        m.str[0] = 0;
        m.str[1] = ccKanjiStrSeparate(itemDrawMenuHelp[0], 0);
        m.str[2] = ccKanjiStrSeparate(itemDrawMenuHelp[0], 1);
        m.str[3] = ccKanjiStrSeparate(itemDrawMenuHelp[0], 2);
        ccMsg->DispMsg(&m, 0);
        break;
    case 3:

        if (!menuStatus) {
            char str[41];
            char strN[33];
            SetPlItemList(ml->page, itlist, 0);
            il = &itlist[ml->select];

#ifdef VERSION_US
            strcpy(str, ccKanjiStrSeparate(itemDrawMenuHelp[1], 0));
#elif defined(VERSION_JP) || defined(VERSION_KR)
            strcpy(str, "#G");
            strcat(str, ccGetItemName(il->category, il->id));
            strcat(str, ccKanjiStrSeparate(itemDrawMenuHelp[1], 0));
#endif
            dec2sjis(waitCount, strN, 16, 0);
#ifdef VERSION_PAL
#if LANGUAGE == LANGUAGE_GERMAN
            sprintf(str, "%s Stück #G%s#W werden eingepackt.", strN, ccGetItemName(il->category, il->id));
#elif LANGUAGE == LANGUAGE_SPANISH
            sprintf(str, " Retiras %s unidades de #G%s#W.", strN, ccGetItemName(il->category, il->id));
#else
            strcpy(str, ccKanjiStrSeparate(itemDrawMenuHelp[1], 0));
            strcat(str, strN);
            strcat(str, " #G");
            strcat(str, ccGetItemName(il->category, il->id));
            strcat(str, "#W.");
#endif
#elif defined(VERSION_US)
            strcat(str, strN);
            strcat(str, " #G");
            strcat(str, ccGetItemName(il->category, il->id));
            strcat(str, "#W.");
#else
            strcat(str, strN);
            strcat(str, ccKanjiStrSeparate(itemDrawMenuHelp[1], 1));
#endif
            ccMsg->OpenInfo(str, 0, 0, 0, -1, -1);

            exceptionDisp = 0;
            menuStatus = 1;
            ml->disp = 11;
            ml->sx = ml->x;
            ml->sy = ml->y;
            ml->x = 6;
            ml->y = 2;
            ml->index = ml->select;
            ml->select = 0;
            SetKanji(menuKanji, dialogDefault);
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
#ifndef VERSION_JP
            reverseHead = 0;
#endif
            proccess++;
        }
        break;
    case 4:
#ifdef VERSION_JP
        Select(0, 0);
#else
        Select(0, 0, 0);
#endif
        i = OkCancelPush();
        if (i == saveData->assignPADcancel) {
            menuStatus = 3;
            ccMsg->Close();
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
            proccess++;
        }
        else if (i == saveData->assignPADok) {
            ccMsg->Close();
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
            if (ml->select == 1) {
                menuStatus = 3;
                proccess++;
            }
            else {
                SetPlItemList(ml->page, itlist, 0);
                il = &itlist[ml->index];
                saveData->AddItem(0, il->category, il->id, waitCount);
                saveData->DelPlItem(il->category, il->id, waitCount);
                menuStatus = 3;
                proccess++;
            }
        }
        break;
    case 5:
        if (!menuStatus) {
            ml->select = ml->index;
            ml->x = ml->sx;
            ml->y = ml->sy;
            ml->disp = 4;
            exceptionDisp = 1;
            menuStatus = 1;
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
            proccess = 1;
        }
        break;
    case 10:

        if (!menuStatus) {
            char* strw;
            strw = itemDrawMenuHelp[waitCount];
            OpenInfo3(ccKanjiStrSeparate(strw, 0), ccKanjiStrSeparate(strw, 1), ccKanjiStrSeparate(strw, 2), -1, -1);
            proccess++;
        }
        break;
    case 11:
        if (ccMsg->Check(0)) {
            ccMsg->Close();
            waitCount = 0;
            proccess++;
        }
        break;
    case 12:
        if (waitCount++ > 7) {
            proccess = 0;
        }
        break;
    }
}

// Two columns of eight; reverseHead bits dim uncarriable items
void ccMenuCtrl::ItemDrawMenuDisp()
{
    ccMenuList* ml;

    ml = &menuList[menu];
#ifndef VERSION_JP
    font->SetType(1);
    font->SetColor(7);
    font->SetAlpha(alpha);
    {
        int in;
        ccItemList* il;
        int i;

        in = 0;
        il = saveData->GetItemList(0);
        for (i = 0; i < 40; il++, i++) {
            if (il->category >= 0 && il->id >= 0 && il->num > 0) {
                in = in + 1;
            }
        }

        font->SetPos(87, 56);
        font->MakeNum(0, 2, in);
#ifdef VERSION_US
        font->MakePacketStr((char*)"/", 0);
#else
        font->MakePacketStr("/", 0);
#endif
        font->MakeNum(0, 2, 40);
        {
            int ins;
            int i;

            ins = 0;
            il = saveData->GetPlItemList();
            for (i = 0; i < 99; il++, i++) {
                if (il->category >= 0 && il->id >= 0 && il->num > 0) {
                    ins++;
                }
            }

            font->SetPos(159, 56);
            font->MakeNum(0, 2, ins);
#ifdef VERSION_US
            font->MakePacketStr((char*)"/", 0);
#else
            font->MakePacketStr("/", 0);
#endif
            font->MakeNum(0, 2, 99);
        }
    }
#endif

    int n0;
#if defined(VERSION_US) || defined(VERSION_JP)
    int n1;
#endif
    int x;
    int df;
    ccItemList itlist[99];
    int kn;
    int ski;
    char str[177];
    int my;

    if (exceptionDisp == 1) {
        menuWindow->SetColor(7);
        menuKanji->SetColor(7);
        settingKanji[0]->SetColor(7);
        itemIcon->SetColor(7);
        font->SetColor(7);
    }
    else {
        menuWindow->SetColor(0);
        menuKanji->SetColor(0);
        settingKanji[0]->SetColor(0);
        itemIcon->SetColor(0);
        font->SetColor(0);
    }

    menuWindow->SetAlpha(alpha);
    menuKanji->SetAlpha(kanjiAlpha);
    settingKanji[0]->SetAlpha(kanjiAlpha);
    itemIcon->SetAlpha(kanjiAlpha);
    font->SetAlpha(kanjiAlpha);
    menuWindow->SetType(1);
    itemIcon->SetTexPos(0, 288, 9);
    itemIcon->SetSize(14, 16);
#ifdef VERSION_US
#pragma stale_hascall(1)
#endif
    menuWindow->SetPos(39.0f, 96.0f);
    menuWindow->DispSquareTag(ml->x, ml->y, ml->page, ml->pageNum, 8);
    if (ml->y < ml->my) {
        menuWindow->SetPos(39.0f, 96.0f);
        menuWindow->DispScrollBar(ml->x, ml->y, ml->dy, ml->my);
    }

    menuWindow->SetPos(55.0f, 64.0f);
    menuWindow->DispButton(4);
#if defined(VERSION_KR) || defined(VERSION_PAL)
    menuWindow->SetPos((ml->x + 2) * 14 + 23, 64.0f);
#else
    x = (ml->x + 2) * 14 + 23;
    menuWindow->SetPos(x, 64.0f);
#endif
    menuWindow->DispButton(6);
    menuWindow->SetCenter(0.0f, 0.0f);
    if (kanjiAlpha > 0) {
#if defined(VERSION_US) || defined(VERSION_JP)
        menuKanji->SetClm(MENU_TEXT_COLUMNS, 0, 0, 1);
        x = (ml->page + 2) * 14 + 39;
        menuKanji->SetPos(x, 84.0f);
#else
        menuKanji->SetClm(MENU_TEXT_COLUMNS, 0, 0, 1);
        menuKanji->SetPos((ml->page + 2) * 14 + 39, 84.0f);
#endif
        my = 0;
        menuKanji->MakePacket(my, 1);
        menuKanji->Extract(ccKanjiStrSeparate(itemMenuTag, ml->page));
    }

#if defined(VERSION_KR) || defined(VERSION_PAL)
    x = ml->x;
#else
    n1 = ml->x;
#endif
    if (ml->y < ml->my) {
#if defined(VERSION_KR) || defined(VERSION_PAL)
        x--;
#else
        n1--;
#endif
    }

    df = 3;
    if (exceptionDisp == 2) {
        df = 2;
    }

#if defined(VERSION_KR) || defined(VERSION_PAL)
    menuWindow->DispSelectCursol(39.0f, (ml->select - ml->dy) * 20 + 112, x, ml->select + (ml->page << 8), alpha, df);
#else
    menuWindow->DispSelectCursol(39.0f, (ml->select - ml->dy) * 20 + 112, n1, ml->select + (ml->page << 8), alpha, df);
#endif
    SetPlItemList(ml->page, itlist, 0);
    if (kanjiAlpha > 0) {
        int i;
        ccItemList* il;
        int x;
        int y;

        kn = 0;
        ski = 0;
        settingKanji[0]->SetClm(MENU_TEXT_COLUMNS, 0, 0, 1);
        settingKanji[1]->SetClm(MENU_TEXT_COLUMNS, 0, 0, 1);
        font->SetType(1);
        str[0] = 0;
        for (i = 0; i < 99; i++) {
            il = &itlist[i];
#ifdef VERSION_US
            if (il->category >= 0) {
                if (ml->dy <= i) {
                    ccKanjiStrcat(str, ccGetItemName(il), MENU_TEXT_COLUMNS);
                    y = (kn + ski * 8) * 20 + 112;
                    if (exceptionDisp == 1) {
                        if (reverseHead & (1 << (i - ml->dy))) {
                            settingKanji[ski]->SetColor(0);
                            itemIcon->SetColor(0);
                            font->SetColor(0);
                        }
                        else {
                            settingKanji[ski]->SetColor(7);
                            itemIcon->SetColor(7);
                            font->SetColor(7);
                        }
                    }
                    else if (reverseHead & (1 << (i - ml->dy))) {
                        settingKanji[ski]->SetColor(8);
                        itemIcon->SetColor(8);
                        font->SetColor(8);
                    }
                    else {
                        settingKanji[ski]->SetColor(0);
                        itemIcon->SetColor(0);
                        font->SetColor(0);
                    }

                    settingKanji[ski]->SetAlpha(kanjiAlpha);
                    itemIcon->SetAlpha(kanjiAlpha);
                    font->SetAlpha(kanjiAlpha);
                    itemIcon->SetPos(51.0f, y - 2);
                    itemIcon->MakePacket(ccGetItemIcon(il->category, il->id), 1);
                    settingKanji[ski]->SetPos(67.0f, y);
                    settingKanji[ski]->MakePacket(kn, 1);
                    x = 235;
                    font->SetPos(x, y);
                    font->MakeNum(0, 2, il->num);
                    kn++;
                    if (kn >= 8) {
                        settingKanji[ski]->Extract(str);
                        str[0] = 0;
                        kn = 0;
                        ski++;
                    }

                    if (ski > 0) {
                        break;
                    }
                }
            }
#else
            if (il->category >= 0 && ml->dy <= i) {
                ccKanjiStrcat(str, ccGetItemName(il), MENU_TEXT_COLUMNS);
                y = (kn + ski * 8) * 20 + 112;
#ifdef VERSION_JP
                itemIcon->SetPos(51.0f, y);
#else
                if (exceptionDisp == 1) {
                    if (reverseHead & (1 << (i - ml->dy))) {
                        settingKanji[ski]->SetColor(0);
                        itemIcon->SetColor(0);
                        font->SetColor(0);
                    }
                    else {
                        settingKanji[ski]->SetColor(7);
                        itemIcon->SetColor(7);
                        font->SetColor(7);
                    }
                }
                else if (reverseHead & (1 << (i - ml->dy))) {
                    settingKanji[ski]->SetColor(8);
                    itemIcon->SetColor(8);
                    font->SetColor(8);
                }
                else {
                    settingKanji[ski]->SetColor(0);
                    itemIcon->SetColor(0);
                    font->SetColor(0);
                }

                settingKanji[ski]->SetAlpha(kanjiAlpha);
                itemIcon->SetAlpha(kanjiAlpha);
                font->SetAlpha(kanjiAlpha);
#ifdef VERSION_KR
                itemIcon->SetPos(51.0f, y);
#else
                itemIcon->SetPos(51.0f, y - 2);
#endif
#endif
                itemIcon->MakePacket(ccGetItemIcon(il->category, il->id), 1);
                settingKanji[ski]->SetPos(67.0f, y);
                settingKanji[ski]->MakePacket(kn, 1);
                x = 235;
                font->SetPos(x, y);
                font->MakeNum(0, 2, il->num);
                kn++;
                if (kn >= 8) {
                    settingKanji[ski]->Extract(str);
                    str[0] = 0;
                    kn = 0;
                    ski++;
                }

                if (ski > 0) {
                    break;
                }
            }
#endif
        }

        if (kn) {
            settingKanji[ski]->Extract(str);
        }
    }

    if (exceptionDisp == 2) {
        ccItemList* il;
        int x;
        int y;

        il = &itlist[ml->select];
        x = ml->x * 14 + 87;
        y = (ml->select - ml->dy) * 20 + 112;
        menuWindowPr->SetColor(7);
        menuWindowPr->SetAlpha(alpha);
        menuKanjiPr->Extract(shopStr);
        menuKanjiPr->SetClm(MENU_TEXT_COLUMNS, 0, 0, 1);
        menuKanjiPr->SetColor(7);
        menuKanjiPr->SetAlpha(alpha);
        menuWindowPr->SetPos(x, y - 16);
        menuWindowPr->DispSquareW2(7, 2, 1, 0);
        menuWindowPr->DispSelectCursol(x, y, 10, 0, alpha, 6);
#ifdef VERSION_KR
        menuKanjiPr->SetPos(x + 7, y);
#else
        menuKanjiPr->SetPos(x + 12, y);
#endif
        menuKanjiPr->MakePacket(3, 1);
        font->SetColor(22);
        font->SetAlpha(alpha);
        font->SetPos(x + 136, y);
        font->MakeNum(0, 2, waitCount);
        menuWindowPr->SetColor(7);
        menuWindowPr->SetAlpha(alpha);
        font->SetColor(7);
        font->SetAlpha(alpha);
        menuWindowPr->SetPos(x, y + 32);
        menuWindowPr->DispSquareW2(7, 2, 0, 0);
#ifdef VERSION_KR
        menuKanjiPr->SetPos(x + 7, y + 40);
#else
        menuKanjiPr->SetPos(x + 12, y + 40);
#endif
        menuKanjiPr->MakePacket(4, 1);
        font->SetPos(x + 136, y + 40);
        font->MakeNum(0, 2, il->num);
        menuWindowPr->SetPos(x, y + 64);
        menuWindowPr->DispSquareW2(7, 2, 0, 0);
#ifdef VERSION_KR
        menuKanjiPr->SetPos(x + 7, y + 72);
#else
        menuKanjiPr->SetPos(x + 12, y + 72);
#endif
        menuKanjiPr->MakePacket(1, 1);
        font->SetPos(x + 136, y + 72);
        font->MakeNum(0, 2, saveData->GetItemNum(0, il->category, il->id));
    }
}

// Chaos Gate; greys out entries with nothing to show
void ccMenuCtrl::GateMenu()
{
    ccMenuList* ml = &menuList[menu];
    int i, y;
#ifdef VERSION_US
#pragma stale_hascall(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1)
#endif
    switch (proccess) {
    case 0:
        cmndTargetFix = 1;
        if (firstTime) {
            if (ccCheckTarget(cmndTarget)) {
                cmndTarget->EntryAffect(plw.pw, 11, 0, 0, 0);
                menuFade->EntryFlash(8, 0x3040C0C0, 0.0f, 0.0f, LAYER_W, 448.0f);
            }
        }
        ExtractListNames(this);
#if defined(VERSION_US) || defined(VERSION_JP)
        int destination_counts[2]; // Saved gate records and reachable towns
#endif
        y = 0;
        for (i = 0; i < 64; i++) {
            if (saveData->gateOrderList[game->GetServer()][i] >= 0) {
                y++;
            }
        }
        if (!y) {
            reverseHead |= 4;
        }

#if defined(VERSION_KR) || defined(VERSION_PAL)
        y = 0;
#else
        destination_counts[0] = 0;
#endif
        for (i = 0; i < 20; i++) {
            if (GateRecord(saveData, game->GetServer(), i) >= 0) {
#if defined(VERSION_KR) || defined(VERSION_PAL)
                y++;
#else
                destination_counts[0]++;
#endif
            }
        }

#if defined(VERSION_KR) || defined(VERSION_PAL)
        if (!y) {
            reverseHead |= 8;
        }
        y = 0;
#else
        if (!destination_counts[0]) {
            reverseHead |= 8;
        }
        destination_counts[1] = 0;
#endif
        for (i = 0; i < 5; i++) {
            if (saveData->townMoveFlag & (1 << i)) {
                if (i != game->town) {
#if defined(VERSION_KR) || defined(VERSION_PAL)
                    y++;
#else
                    destination_counts[1]++;
#endif
                }
            }
        }

#if defined(VERSION_KR) || defined(VERSION_PAL)
        if (!y) {
            reverseHead |= 0x10;
        }
#else
        if (!destination_counts[1]) {
            reverseHead |= 0x10;
        }
#endif
        ++proccess;
        break;
    case 1:
#ifdef VERSION_JP
        Select(0, 0);
#elif defined(VERSION_US)
        Select(0, 0, 0);
#pragma stale_hascall(0, 0, 0, 0, 0, 0, 0, 0, 1)
#else
        Select(0, 0, 0);
#endif
        i = OkCancelPush();
        if (i == saveData->assignPADcancel) {
            if (ccCheckTarget(cmndTarget)) {
                cmndTarget->EntryAffect(plw.pw, 0, 0, 0, 0);
                menuFade->EntryFlash(8, 0x3040C0C0, 0.0f, 0.0f, LAYER_W, 448.0f);
            }
            cmndTargetFix = 0;
            CloseMenu();
        }
        else if (i == saveData->assignPADok) {
            ccChangeCmndTarget(0);

            if (ml->select != 4 || eventMng->CheckOperate(16, 0)) {
                if (!still) {
                    ccSleepAllThread();
                    StillOn();
                }
            }
            ChangeMenu();
        }
        break;
    }

    ccMsgData m;
    char* str;

    m.emode = 0x100;
    str = gateMenuHelp[ml->select];
    m.str[0] = 0;
    m.str[1] = ccKanjiStrSeparate(str, 0);
    m.str[2] = ccKanjiStrSeparate(str, 1);
    m.str[3] = ccKanjiStrSeparate(str, 2);
    ccMsg->DispMsg(&m, 0);
}

#if defined(VERSION_KR) || defined(VERSION_PAL)
// Event areas the gates refuse once event 40 has run
static int braceletBreakEventAreaTbl[16] = { 101, 92, 93, 94, 95, 96, 97, 98, 99, 118, 119, 123, 108, 16, 66, 91 };
static int bbeatNum = 16;

static inline int GtClosedArea(int area)
{
    int closed;
    int i;

    closed = 0;
    if (EventStatus(saveData, 40)) {
        for (i = 0; i < bbeatNum; i++) {
            if (area == braceletBreakEventAreaTbl[i]) {
                closed = 1;
                break;
            }
        }
    }

    return closed;
}
#endif

// Random learned words until unused; protected areas hack first
void ccMenuCtrl::GtRandomMenu()
{
    ccMenuList* ml;
    int i;
    int my;
    int ry;
    char str[177];
    WORDPARAM* wp;
    EVENTAREA_INFO* info;

    ml = &menuList[menu];
    switch (proccess) {
    case 0:
        menuStatus = 0;
        bgStatus = 1;
        exceptionDisp = 0;
        proccess++;
    case 1:
        my = 0;
        for (i = 0; i < 480; i++) {
#if defined(VERSION_KR) || defined(VERSION_PAL)
            if (CheckWord(saveData, i) && worldman->GetWordParamPart(i) == 0 && worldman->GetWordParamPtr(i)) {
                my++;
            }
#else
            if (CheckWord(saveData, i)) {
                if (worldman->GetWordParamPart(i) == 0) {
                    if (worldman->GetWordParamPtr(i)) {
                        my++;
                    }
                }
            }
#endif
        }

        ry = rand() % my;
        my = 0;
        for (i = 0; i < 480; i++) {
#if defined(VERSION_KR) || defined(VERSION_PAL)
            if (CheckWord(saveData, i) && worldman->GetWordParamPart(i) == 0 && worldman->GetWordParamPtr(i)) {
                if (my == ry) {
                    temp[0] = i;
                    break;
                }

                my++;
            }
#else
            if (CheckWord(saveData, i)) {
                if (worldman->GetWordParamPart(i) == 0) {
                    if (worldman->GetWordParamPtr(i)) {
                        if (my == ry) {
                            temp[0] = i;
                            break;
                        }

                        my++;
                    }
                }
            }
#endif
        }

        my = 0;
        for (i = 0; i < 480; i++) {
#if defined(VERSION_KR) || defined(VERSION_PAL)
            if (CheckWord(saveData, i) && worldman->GetWordParamPart(i) == 1 && worldman->GetWordParamPtr(i)) {
                my++;
            }
#else
            if (CheckWord(saveData, i)) {
                if (worldman->GetWordParamPart(i) == 1) {
                    if (worldman->GetWordParamPtr(i)) {
                        my++;
                    }
                }
            }
#endif
        }

        ry = rand() % my;
        my = 0;
        for (i = 0; i < 480; i++) {
#if defined(VERSION_KR) || defined(VERSION_PAL)
            if (CheckWord(saveData, i) && worldman->GetWordParamPart(i) == 1 && worldman->GetWordParamPtr(i)) {
                if (my == ry) {
                    temp[1] = i;
                    break;
                }

                my++;
            }
#else
            if (CheckWord(saveData, i)) {
                if (worldman->GetWordParamPart(i) == 1) {
                    if (worldman->GetWordParamPtr(i)) {
                        if (my == ry) {
                            temp[1] = i;
                            break;
                        }

                        my++;
                    }
                }
            }
#endif
        }

        my = 0;
        for (i = 0; i < 480; i++) {
#if defined(VERSION_KR) || defined(VERSION_PAL)
            if (CheckWord(saveData, i) && worldman->GetWordParamPart(i) == 2 && worldman->GetWordParamPtr(i)) {
                my++;
            }
#else
            if (CheckWord(saveData, i)) {
                if (worldman->GetWordParamPart(i) == 2) {
                    if (worldman->GetWordParamPtr(i)) {
                        my++;
                    }
                }
            }
#endif
        }

        ry = rand() % my;
        my = 0;
        for (i = 0; i < 480; i++) {
#if defined(VERSION_KR) || defined(VERSION_PAL)
            if (CheckWord(saveData, i) && worldman->GetWordParamPart(i) == 2 && worldman->GetWordParamPtr(i)) {
                if (my == ry) {
                    temp[2] = i;
                    break;
                }

                my++;
            }
#else
            if (CheckWord(saveData, i)) {
                if (worldman->GetWordParamPart(i) == 2) {
                    if (worldman->GetWordParamPtr(i)) {
                        if (my == ry) {
                            temp[2] = i;
                            break;
                        }

                        my++;
                    }
                }
            }
#endif
        }

        worldman->SimGenerateCode(temp[0], temp[1], temp[2]);
        if (!worldman->GetEventAreaNumber()) {
            proccess++;
        }
        break;
    case 2:
        menuStatus = 1;
        exceptionDisp = 4;
        ml->y = 2;
        ml->select = 0;
        strcpy(str, "#B");
        strcat(str, ccKanjiStrSeparate(serverStr, game->GetServer()));
#ifdef VERSION_JP
        strcat(str, "　");
#else
        strcat(str, " ");
#endif
        wp = worldman->GetWordParamPtr(temp[0]);
#ifdef VERSION_JP
        ccKanjiStrcat(str, wp->word, ccKanjiStrlen(wp->word));
        strcat(str, "　");
        wp = worldman->GetWordParamPtr(temp[1]);
        ccKanjiStrcat(str, wp->word, ccKanjiStrlen(wp->word));
        strcat(str, "　");
        wp = worldman->GetWordParamPtr(temp[2]);
        ccKanjiStrcat(str, wp->word, ccKanjiStrlen(wp->word));
        OpenInfo2(str, gtMenuInfo);
#elif defined(VERSION_KR)
        strcat(str, wp->word);
        strcat(str, " ");
        wp = worldman->GetWordParamPtr(temp[1]);
        strcat(str, wp->word);
        strcat(str, " ");
        wp = worldman->GetWordParamPtr(temp[2]);
        strcat(str, wp->word);
        OpenInfo2(str, gtMenuInfo);
#else
        ccKanjiStrcat(str, wp->word, ccKanjiStrlen(wp->word));
        strcat(str, " ");
        wp = worldman->GetWordParamPtr(temp[1]);
        ccKanjiStrcat(str, wp->word, ccKanjiStrlen(wp->word));
        strcat(str, " ");
        wp = worldman->GetWordParamPtr(temp[2]);
        ccKanjiStrcat(str, wp->word, ccKanjiStrlen(wp->word));
        OpenInfo2(gtMenuInfo, str);
#endif
        ccMsg->SetDispPos(39.0f, 444.0f);
        worldman->SimGenerateCode(temp[0], temp[1], temp[2]);
        proccess++;
        break;
    case 3:
#ifdef VERSION_JP
        Select(0, 0);
#else
        Select(0, 0, 0);
#endif
        i = OkCancelPush();
        if (i == saveData->assignPADok) {
            ccMsg->Close();
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
            if (ml->select == 0) {
                proccess++;
            }
            else {
                proccess = 20;
            }
        }
        else if (i == saveData->assignPADcancel) {
            ccMsg->Close();
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
            proccess = 20;
        }
        break;
    case 4:
        if (!eventMng->CheckAreaCode(temp[0], temp[1], temp[2])) {
            if (ccCheckTarget(cmndTargetPrev)) {
                cmndTargetPrev->EntryAffect(plw.pw, 0, 0, 0, 0);
            }

            cmndTargetFix = 0;
            CloseMenu();
            break;
        }

        if (worldman->GetEventAreaNumber()) {
#if defined(VERSION_KR) || defined(VERSION_PAL)
            // Some event areas are closed once event 40 has run
            if (GtClosedArea(worldman->GetEventAreaNumber())) {
                proccess = 30;
                break;
            }
#endif
            info = worldman->GetEventAreaInfo();
            if (!CheckProtect(saveData, info->code) && info->server == game->GetServer()
                && (info->protect[1] || info->protect[3] || info->protect[5] || info->protect[7])) {
                cmndTargetPrev->EntryAffect(plw.pw, 0, 0, 0, 0);
#ifdef VERSION_JP
                ChangeMenu(60);
#else
                ChangeMenu(62);
#endif
                break;
            }
        }

        menuStatus = 3;
        bgStatus = 3;
        waitCount = 0;
        ccWakeAllThread();
        Disp();
        ccBreathThread(1);
        StillOff();
        proccess++;
        break;
    case 5:
        waitCount++;
        for (i = 0; i < 3; i++) {
            if (waitCount == i * 30 + 5) {
                ccSpcChar* spc = (ccSpcChar*)ccPartyManager.memberChar[i];

                if (spc) {
                    spc->TransferOut();
                }
            }
        }

        if (waitCount++ > 210) {
            ccSpcManager.DeleteNoPartyMember();
            if (!worldman->GetEventAreaNumber()) {
                saveData->SetGateRecord(game->GetServer(), temp[0] * 1000000 + temp[1] * 1000 + temp[2]);
            }

            AddAreaCount(saveData);
            worldman->SetGenerateCode(temp[0], temp[1], temp[2]);
        }
        break;
    case 20:
        menuStatus = 3;
        bgStatus = 3;
        ccWakeAllThread();
        Disp();
        ccBreathThread(1);
        StillOff();
        proccess++;
        break;
    case 21:
        if (menuStatus == 0) {
            exceptionDisp = 0;
            ccChangeCmndTarget(cmndTargetPrev);
            BackMenu();
        }

#ifdef VERSION_KR
        break;
    case 30:
        if (ccCheckTarget(cmndTargetPrev)) {
            cmndTargetPrev->EntryAffect(plw.pw, 0, 0, 0, 0);
        }

        cmndTargetFix = 0;
        waitCount = 0;
        menuStatus = 3;
        bgStatus = 3;
        ccWakeAllThread();
        Disp();
        ccBreathThread(1);
        StillOff();
        proccess++;
        break;
    case 31:
        if (waitCount++ > 6) {
            OpenTalk(&kiteSelfTalk[1], kiteSelfTalk[1].name);
            proccess++;
        }
        break;
    case 32:
        if (ccMsg->Check(0)) {
            CloseMenu();
        }
#endif
        break;
#ifdef VERSION_PAL
    case 30:
        if (ccCheckTarget(cmndTargetPrev)) {
            cmndTargetPrev->EntryAffect(plw.pw, 0, 0, 0, 0);
        }

        cmndTargetFix = 0;
        waitCount = 0;
        menuStatus = 3;
        bgStatus = 3;
        ccWakeAllThread();
        Disp();
        ccBreathThread(1);
        StillOff();
        proccess++;
        break;
    case 31:
        if (waitCount++ > 6) {
            OpenTalk(&kiteSelfTalk[1], kiteSelfTalk[1].name);
            proccess++;
        }
        break;
    case 32:
        if (ccMsg->Check(0)) {
            CloseMenu();
        }
        break;
#endif
    }
}

// Address from one learned word per list; protected areas hack first
void ccMenuCtrl::GtNewMenu()
{
    ccMenuList* ml;
    int i;
    char* strI;

    ml = &menuList[menu];
    switch (proccess) {
    case 0:
        ml->disp = 4;
        exceptionDisp = 0;
        menuStatus = 0;
        bgStatus = 1;
        temp[0] = 0;
        temp[1] = 0;
        temp[2] = 0;
        temp[3] = 0;
        temp[4] = 0;
        temp[5] = 0;
        reverseHead = 0;
        proccess++;
    case 1:
        strI = gtNewInfo[0];
        ChangeInfo2(ccKanjiStrSeparate(strI, 0), ccKanjiStrSeparate(strI, 1));
        ccMsg->SetDispPos(39.0f, 444.0f);
        menuStatus = 1;
        exceptionDisp = 1;
#ifndef VERSION_JP
        kanjiAlpha = -24;
#endif
        ml->index = 0;
        ml->y = 8;
        ml->dy = temp[3];
        ml->my = 0;
        ml->select = 0;
        for (i = 0; i < 480; i++) {
            if (CheckWord(saveData, i)) {
#if defined(VERSION_KR) || defined(VERSION_PAL)
                if (ml->index == worldman->GetWordParamPart(i) && worldman->GetWordParamPtr(i)) {
                    if (temp[ml->index] == i) {
                        ml->select = ml->my;
                    }

                    ml->my++;
                }
#else
                if (ml->index == worldman->GetWordParamPart(i)) {
                    if (worldman->GetWordParamPtr(i)) {
                        if (temp[ml->index] == i) {
                            ml->select = ml->my;
                        }

                        ml->my++;
                    }
                }
#endif
            }
        }

        proccess++;
        break;
    case 2:
        SelectScr(0, 0, 0);
        i = OkCancelPush();
        if (i == saveData->assignPADok) {
            int my;

#ifndef VERSION_JP
            kanjiAlpha = -24;
#endif
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
            my = 0;
            for (i = 0; i < 480; i++) {
#if defined(VERSION_KR) || defined(VERSION_PAL)
                if (CheckWord(saveData, i) && ml->index == worldman->GetWordParamPart(i) && worldman->GetWordParamPtr(i)) {
                    if (my == ml->select) {
                        temp[ml->index] = i;
                        temp[ml->index + 3] = ml->dy;
                        break;
                    }

                    my++;
                }
#else
                if (CheckWord(saveData, i)) {
                    if (ml->index == worldman->GetWordParamPart(i)) {
                        if (worldman->GetWordParamPtr(i)) {
                            if (my == ml->select) {
                                temp[ml->index] = i;
                                temp[ml->index + 3] = ml->dy;
                                break;
                            }

                            my++;
                        }
                    }
                }
#endif
            }

            proccess++;
        }
        else if (i == saveData->assignPADcancel) {
#ifndef VERSION_JP
            kanjiAlpha = -24;
#endif
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
            ccMsg->Close();
            proccess = 20;
        }
        break;
    case 3:
        strI = gtNewInfo[1];
        ChangeInfo2(ccKanjiStrSeparate(strI, 0), ccKanjiStrSeparate(strI, 1));
        ccMsg->SetDispPos(39.0f, 444.0f);
        menuStatus = 1;
        exceptionDisp = 2;
#ifndef VERSION_JP
        kanjiAlpha = -24;
#endif
        ml->index = 1;
        ml->y = 8;
        ml->dy = temp[4];
        ml->my = 0;
        ml->select = 0;
        for (i = 0; i < 480; i++) {
            if (CheckWord(saveData, i)) {
                if (ml->index == worldman->GetWordParamPart(i) && worldman->GetWordParamPtr(i)) {
                    if (temp[ml->index] == i) {
                        ml->select = ml->my;
                    }

                    ml->my++;
                }
            }
        }

        proccess++;
        break;
    case 4:
        SelectScr(0, 0, 0);
        i = OkCancelPush();
        if (i == saveData->assignPADok) {
            int my;

#ifndef VERSION_JP
            kanjiAlpha = -24;
#endif
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
            my = 0;
            for (i = 0; i < 480; i++) {
#if defined(VERSION_KR) || defined(VERSION_PAL)
                if (CheckWord(saveData, i) && ml->index == worldman->GetWordParamPart(i) && worldman->GetWordParamPtr(i)) {
                    if (my == ml->select) {
                        temp[ml->index] = i;
                        temp[ml->index + 3] = ml->dy;
                        break;
                    }

                    my++;
                }
#else
                if (CheckWord(saveData, i)) {
                    if (ml->index == worldman->GetWordParamPart(i)) {
                        if (worldman->GetWordParamPtr(i)) {
                            if (my == ml->select) {
                                temp[ml->index] = i;
                                temp[ml->index + 3] = ml->dy;
                                break;
                            }

                            my++;
                        }
                    }
                }
#endif
            }

            proccess++;
        }
        else if (i == saveData->assignPADcancel) {
#ifndef VERSION_JP
            kanjiAlpha = -24;
#endif
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
            proccess = 1;
        }
        break;
    case 5:
        strI = gtNewInfo[2];
        ChangeInfo2(ccKanjiStrSeparate(strI, 0), ccKanjiStrSeparate(strI, 1));
        ccMsg->SetDispPos(39.0f, 444.0f);
        menuStatus = 1;
        exceptionDisp = 3;
#ifndef VERSION_JP
        kanjiAlpha = -24;
#endif
        ml->index = 2;
        ml->y = 8;
        ml->dy = temp[5];
        ml->my = 0;
        ml->select = 0;
        for (i = 0; i < 480; i++) {
            if (CheckWord(saveData, i)) {
                if (ml->index == worldman->GetWordParamPart(i) && worldman->GetWordParamPtr(i)) {
                    if (temp[ml->index] == i) {
                        ml->select = ml->my;
                    }

                    ml->my++;
                }
            }
        }

        proccess++;
        break;
    case 6:
        SelectScr(0, 0, 0);
        i = OkCancelPush();
        if (i == saveData->assignPADok) {
            int my;

#ifndef VERSION_JP
            kanjiAlpha = -24;
#endif
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
            my = 0;
            for (i = 0; i < 480; i++) {
#if defined(VERSION_KR) || defined(VERSION_PAL)
                if (CheckWord(saveData, i) && ml->index == worldman->GetWordParamPart(i) && worldman->GetWordParamPtr(i)) {
                    if (my == ml->select) {
                        temp[ml->index] = i;
                        temp[ml->index + 3] = ml->dy;
                        break;
                    }

                    my++;
                }
#else
                if (CheckWord(saveData, i)) {
                    if (ml->index == worldman->GetWordParamPart(i)) {
                        if (worldman->GetWordParamPtr(i)) {
                            if (my == ml->select) {
                                temp[ml->index] = i;
                                temp[ml->index + 3] = ml->dy;
                                break;
                            }

                            my++;
                        }
                    }
                }
#endif
            }

            proccess++;
        }
        else if (i == saveData->assignPADcancel) {
#ifndef VERSION_JP
            kanjiAlpha = -24;
#endif
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
            proccess = 3;
        }
        break;
    case 7: {
        char str[177];
        WORDPARAM* wp;

        strcpy(str, "#B");
        strcat(str, ccKanjiStrSeparate(serverStr, game->GetServer()));
#ifdef VERSION_JP
        strcat(str, "　");
#else
        strcat(str, " ");
#endif
        wp = worldman->GetWordParamPtr(temp[0]);
#ifdef VERSION_JP
        ccKanjiStrcat(str, wp->word, ccKanjiStrlen(wp->word));
        strcat(str, "　");
        wp = worldman->GetWordParamPtr(temp[1]);
        ccKanjiStrcat(str, wp->word, ccKanjiStrlen(wp->word));
        strcat(str, "　");
        wp = worldman->GetWordParamPtr(temp[2]);
        ccKanjiStrcat(str, wp->word, ccKanjiStrlen(wp->word));
        ChangeInfo2(str, gtMenuInfo);
#elif defined(VERSION_KR)
        strcat(str, wp->word);
        strcat(str, " ");
        wp = worldman->GetWordParamPtr(temp[1]);
        strcat(str, wp->word);
        strcat(str, " ");
        wp = worldman->GetWordParamPtr(temp[2]);
        strcat(str, wp->word);
        ChangeInfo2(str, gtMenuInfo);
#else
        ccKanjiStrcat(str, wp->word, ccKanjiStrlen(wp->word));
        strcat(str, " ");
        wp = worldman->GetWordParamPtr(temp[1]);
        ccKanjiStrcat(str, wp->word, ccKanjiStrlen(wp->word));
        strcat(str, " ");
        wp = worldman->GetWordParamPtr(temp[2]);
        ccKanjiStrcat(str, wp->word, ccKanjiStrlen(wp->word));
        ChangeInfo2(gtMenuInfo, str);
#endif
        ccMsg->SetDispPos(39.0f, 444.0f);
        menuStatus = 1;
        exceptionDisp = 4;
#if defined(VERSION_KR) || defined(VERSION_PAL)
        kanjiAlpha = -24;
#endif
        ml->y = 2;
        ml->select = 0;
        worldman->SimGenerateCode(temp[0], temp[1], temp[2]);
        proccess++;
        break;
    }
    case 8:
#ifdef VERSION_JP
        Select(0, 0);
#else
        Select(0, 0, 0);
#endif
        i = OkCancelPush();
        if (i == saveData->assignPADok) {
#if defined(VERSION_KR) || defined(VERSION_PAL)
            kanjiAlpha = -24;
#endif
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
            if (ml->select == 0) {
                proccess++;
            }
            else {
                proccess = 5;
            }
        }
        else if (i == saveData->assignPADcancel) {
#ifndef VERSION_JP
            kanjiAlpha = -24;
#endif
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
            proccess = 5;
        }
        break;
    case 9:
        ccMsg->Close();
        if (!eventMng->CheckAreaCode(temp[0], temp[1], temp[2])) {
            if (ccCheckTarget(cmndTargetPrev)) {
                cmndTargetPrev->EntryAffect(plw.pw, 0, 0, 0, 0);
            }

            cmndTargetFix = 0;
            CloseMenu();
            break;
        }

        if (worldman->GetEventAreaNumber()) {
            EVENTAREA_INFO* info;

#if defined(VERSION_KR) || defined(VERSION_PAL)
            // Some event areas are closed once event 40 has run
            if (GtClosedArea(worldman->GetEventAreaNumber())) {
                proccess = 30;
                break;
            }
#endif

            info = worldman->GetEventAreaInfo();
            if (!CheckProtect(saveData, info->code) && info->server == game->GetServer()
                && (info->protect[1] || info->protect[3] || info->protect[5] || info->protect[7])) {
                cmndTargetPrev->EntryAffect(plw.pw, 0, 0, 0, 0);
#ifdef VERSION_JP
                ChangeMenu(60);
#else
                ChangeMenu(62);
#endif
                break;
            }
        }

        waitCount = 0;
        menuStatus = 3;
        bgStatus = 3;
        ccWakeAllThread();
        Disp();
        ccBreathThread(1);
        StillOff();
        proccess++;
        break;
    case 10:
        waitCount++;
        for (i = 0; i < 3; i++) {
            if (waitCount == i * 30 + 5) {
                ccSpcChar* spc = (ccSpcChar*)ccPartyManager.memberChar[i];

                if (spc) {
                    spc->TransferOut();
                }
            }
        }

        if (waitCount++ > 210) {
            int fn;

            ccSpcManager.DeleteNoPartyMember();
            fn = worldman->GetEventAreaNumber();
#ifdef VERSION_JP
            if (fn == 0) {
                saveData->SetGateRecord(game->GetServer(), temp[0] * 1000000 + temp[1] * 1000 + temp[2]);
            }
#else
            if (fn == 0 || fn == 36 || fn == 37 || fn == 38 || fn == 68 || fn == 69 || fn == 70 || fn == 92 || fn == 93 || fn == 94 || fn == 95 || fn == 96 || fn == 97
                || fn == 98 || fn == 99 || fn == 118 || fn == 119) {
                saveData->SetGateRecord(game->GetServer(), temp[0] * 1000000 + temp[1] * 1000 + temp[2]);
            }
#endif

            AddAreaCount(saveData);
            worldman->SetGenerateCode(temp[0], temp[1], temp[2]);
        }
        break;
    case 20:
        menuStatus = 3;
        bgStatus = 3;
        ccWakeAllThread();
        Disp();
        ccBreathThread(1);
        StillOff();
        proccess++;
        break;
    case 21:
        if (menuStatus == 0) {
            exceptionDisp = 0;
            ccChangeCmndTarget(cmndTargetPrev);
            BackMenu();
        }

#if defined(VERSION_KR) || defined(VERSION_PAL)
        break;
    case 30:
        if (ccCheckTarget(cmndTargetPrev)) {
            cmndTargetPrev->EntryAffect(plw.pw, 0, 0, 0, 0);
        }

        cmndTargetFix = 0;
        waitCount = 0;
        menuStatus = 3;
        bgStatus = 3;
        ccWakeAllThread();
        Disp();
        ccBreathThread(1);
        StillOff();
        proccess++;
        break;
    case 31:
        if (waitCount++ > 6) {
            OpenTalk(&kiteSelfTalk[1], kiteSelfTalk[1].name);
            proccess++;
        }
        break;
    case 32:
        if (ccMsg->Check(0)) {
            CloseMenu();
        }
#endif
        break;
    }
}

// Colour of word n by how many other chosen words exceed it
static int ccGetGtNewColor(int w0, int w1, int w2, int x0, int x1, int x2, int n)
{
    int col[3] = { 2, 4, 17 };
    int i;
    i = 0;

    switch (n) {
    case 0:
        if (x1 != 255 && w0 < w1) {
            i++;
        }
        if (x2 != 255 && w0 < w2) {
            i++;
        }
        break;
    case 1:
        if (x0 != 255 && w1 < w0) {
            i++;
        }
        if (x2 != 255 && w1 < w2) {
            i++;
        }
        break;
    case 2:
        if (x0 != 255 && w2 < w0) {
            i++;
        }
        if (x1 != 255 && w2 < w1) {
            i++;
        }
        break;
    }
    return col[i];
}

// Markers coloured by rank against the other two words
void ccMenuCtrl::GtNewMenuDisp()
{
    ccMenuList* ml;
    char str[177];
    int i;
    int a;
    int wi;
    int wn;
    WORDPARAM* wp;
#ifndef VERSION_JP
    int yb;
#endif
    int x;
    int y;
    int my;
    int dy;
    int lv;
    int ltp;
    WORDPARAM* wpm;
    EVENTAREA_INFO* info;
    WORDPARAM* twp[3];
    WORDPARAM dwp;
    int aa;
    int aa1;
    float spd;

    ml = &menuList[menu];
#ifndef VERSION_JP
    yb = 32;
    if (menu == 79) {
        yb = 16;
    }
#endif

    menuWindow->SetColor(7);
    menuWindow->SetAlpha(alpha);
#ifdef VERSION_JP
    menuWindow->SetPos(39.0f, 32.0f);
#else
    menuWindow->SetPos(39.0f, yb);
#endif
    menuWindow->DispSquare(29, 3, 0);
    menuWindow->SetType(1);
    if (exceptionDisp != 4) {
#ifdef VERSION_JP
        y = 144;
#else
        y = yb + 112;
#endif
        menuWindow->SetPos(39.0f, y);
        if (ml->my > ml->y) {
#ifdef VERSION_PAL
            menuWindow->DispSquareSB(8, 8, ml->dy, ml->my, 0, LOCALIZED("WORD", "MONDE", "WORT", "PAROLA", "PALABRA"));
#else
            menuWindow->DispSquareSB(8, 8, ml->dy, ml->my, 0, "WORD");
#endif
        }
        else {
#ifdef VERSION_PAL
            menuWindow->DispSquare(8, 8, LOCALIZED("WORD", "MONDE", "WORT", "PAROLA", "PALABRA"));
#else
            menuWindow->DispSquare(8, 8, "WORD");
#endif
        }

        menuKanji->SetClm(MENU_TEXT_COLUMNS, 0, 0, 1);
        str[0] = 0;
        my = 0;
        dy = 0;
        for (i = 0; i < 480; i++) {
#if defined(VERSION_KR) || defined(VERSION_PAL)
            if (CheckWord(saveData, i) && ml->index == worldman->GetWordParamPart(i) && (wp = worldman->GetWordParamPtr(i)) != 0) {
                if (ml->dy <= my) {
                    ccKanjiStrcat(str, wp->word, MENU_TEXT_COLUMNS);
                    if (ml->select == my) {
                        wn = i;
                        menuWindow->DispSelectCursol(39.0f, y + 16 + dy * 20, 8, ml->select - ml->dy, alpha, 3);
                    }

                    if (reverseHead & (1 << dy)) {
                        menuKanji->SetColor(0);
                    }
                    else {
                        menuKanji->SetColor(7);
                    }

                    menuKanji->SetAlpha(kanjiAlpha);
                    menuKanji->SetPos(53.0f, y + 16 + dy * 20);
                    menuKanji->MakePacket(dy, 1);
                    dy++;
                }

                my++;
                if (dy >= 8) {
                    break;
                }
            }
#else
            if (CheckWord(saveData, i)) {
                if (ml->index == worldman->GetWordParamPart(i)) {
                    if ((wp = worldman->GetWordParamPtr(i)) != 0) {
                        if (ml->dy <= my) {
                            ccKanjiStrcat(str, wp->word, MENU_TEXT_COLUMNS);
                            if (ml->select == my) {
                                wn = i;
                                menuWindow->DispSelectCursol(39.0f, y + 16 + dy * 20, 8, ml->select - ml->dy, alpha, 3);
                            }

                            if (reverseHead & (1 << dy)) {
                                menuKanji->SetColor(0);
                            }
                            else {
                                menuKanji->SetColor(7);
                            }

                            menuKanji->SetAlpha(kanjiAlpha);
                            menuKanji->SetPos(53.0f, y + 16 + dy * 20);
                            menuKanji->MakePacket(dy, 1);
                            dy++;
                        }

                        my++;
                        if (dy >= 8) {
                            break;
                        }
                    }
                }
            }
#endif
        }

        menuKanji->Extract(str);
    }
    else {
        strcpy(str, ccKanjiStrSeparate(gtNewStr0, 0));
        strcat(str, ccKanjiStrSeparate(gtNewStr0, 1));
        strcat(str, ccKanjiStrSeparate(gtNewStr0, 2));
        strcat(str, ccKanjiStrSeparate(gtNewStr0, 3));
        strcat(str, ccKanjiStrSeparate(gtNewStr0, worldman->GetFieldAttrb() + 4));
#ifdef VERSION_JP
        menuKanji->SetClm(MENU_TEXT_COLUMNS, 0, 0, 1);
#elif defined(VERSION_KR)
        ccKanjiStrcat(str, "에리어 정보", MENU_TEXT_COLUMNS);
        menuKanji->SetClm(MENU_TEXT_COLUMNS, 0, 0, 1);
#elif defined(VERSION_PAL)
        ccKanjiStrcat(str, LOCALIZED("Area Information", "Information Zone", "Gebietsinfo", "Dati sull'area", "Datos de la zona"), MENU_TEXT_COLUMNS);
        menuKanji->SetClm(MENU_TEXT_COLUMNS, 0, 0, 1);
#else
        ccKanjiStrcat(str, "Area Information", MENU_TEXT_COLUMNS);
        menuKanji->SetClm(MENU_TEXT_COLUMNS, 0, 0, 1);
#endif
        menuKanji->Extract(str);
#ifdef VERSION_JP
        y = 144;
#else
        y = yb + 112;
#endif
        menuWindow->SetPos(39.0f, y);
        menuWindow->DispSquare(8, 2, 0);
#ifdef VERSION_JP
        for (i = 0; i < ml->y; i++) {
            if (ml->select == i) {
                menuWindow->DispSelectCursol(39.0f, y + 16 + i * 20, 8, ml->select, alpha, 3);
            }

            if (reverseHead & (1 << i)) {
                menuKanji->SetColor(0);
            }
            else {
                menuKanji->SetColor(7);
            }

            menuKanji->SetAlpha(kanjiAlpha);
            menuKanji->SetPos(53.0f, y + 16 + i * 20);
            menuKanji->MakePacket(i, 1);
        }

        y = 224;
#else
        if (ml->y) {
            for (i = 0; i < ml->y; i++) {
                if (ml->select == i) {
                    menuWindow->DispSelectCursol(39.0f, y + 16 + i * 20, 8, ml->select, alpha, 3);
                }

                if (reverseHead & (1 << i)) {
                    menuKanji->SetColor(0);
                }
                else {
                    menuKanji->SetColor(7);
                }

                menuKanji->SetAlpha(kanjiAlpha);
                menuKanji->SetPos(53.0f, y + 16 + i * 20);
                menuKanji->MakePacket(i, 1);
            }
        }
        else {
            menuKanji->SetColor(7);
            menuKanji->SetAlpha(kanjiAlpha);
            menuKanji->SetPos(53.0f, y + 16);
            menuKanji->MakePacket(5, 1);
        }

        y = yb + 192;
#endif
        menuWindow->SetPos(39.0f, y);
        menuWindow->DispSquare(8, 5, 0);
        menuKanji->SetColor(7);
        menuKanji->SetAlpha(kanjiAlpha);
        menuKanji->SetPos(53.0f, y + 16);
        menuKanji->MakePacket(2, 1);
        menuKanji->SetPos(53.0f, y + 76);
        menuKanji->MakePacket(3, 1);
#ifdef VERSION_PAL
        menuKanji->SetPos(99.0f, y + 96);
#else
        menuKanji->SetPos(109.0f, y + 96);
#endif
        menuKanji->MakePacket(4, 1);
        font->SetType(1);
        font->ctrl |= 0x10;
        font->SetColor(7);
        font->SetAlpha(kanjiAlpha);
#ifdef VERSION_JP
        font->ccSprite::SetPos(95, y + 36);
        font->MakePacketStr((char*)"Lv.", 0);
        wpm = worldman->wordparam;
        if (worldman->eventAreaNumber == 0) {
            ltp = wpm->enemyOfs + ((wpm->areaLevel - 1) * 25 + 10);
            lv = worldman->GetFieldAttrb();
        }
        else {
            info = worldman->GetEventAreaInfo();
            ltp = info->enemy != 0xFF ? info->enemy : wpm->enemyOfs + ((wpm->areaLevel - 1) * 25 + 10);
            if (ltp < 0) {
                ltp = 0;
            }

            lv = 6;
        }

        ltp = ccAnalyzeEnemyList(game->server, lv, ltp);
#else
#ifdef VERSION_PAL
        font->ccSprite::SetPos(85, y + 36);
        font->MakePacketStr((char*)LOCALIZED("Lv.", "Nv.", "Lv.", "Lv.", "Nv."), 0);
#else
        font->ccSprite::SetPos(95, y + 36);
        font->MakePacketStr((char*)"Lv.", 0);
#endif
        ltp = game->areaLevel;
        if (ltp <= 0 || game->area == 0) {
            wpm = worldman->wordparam;
            if (worldman->eventAreaNumber == 0) {
                ltp = wpm->enemyOfs + ((wpm->areaLevel - 1) * 25 + 10);
                lv = worldman->GetFieldAttrb();
            }
            else {
                info = worldman->GetEventAreaInfo();
#ifdef VERSION_US
                ltp = info->enemy != 0xFF ? info->enemy : wpm->enemyOfs + ((wpm->areaLevel - 1) * 25 + 10);
#else
                if (info->enemy != 0xFF) {
                    ltp = info->enemy;
                }
                else {
                    ltp = wpm->enemyOfs + ((wpm->areaLevel - 1) * 25 + 10);
                }
#endif
                if (ltp < 0) {
                    ltp = 0;
                }

                lv = 6;
            }

            ltp = ccAnalyzeEnemyList(game->server, lv, ltp);
            game->areaLevel = ltp;
        }
#endif

        font->MakeNum(0, 2, ltp);
        itemIcon->SetTexPos(0, 320, 9);
        itemIcon->SetTexelSize(14, 16);
        itemIcon->SetDrawSize(14.0f, 16.0f);
        itemIcon->SetColor(7);
        itemIcon->SetAlpha(kanjiAlpha);
#ifdef VERSION_JP
        itemIcon->SetPos(95.0f, y + 96);
#elif defined(VERSION_PAL)
        itemIcon->SetPos(82.0f, y + 94);
#else
        itemIcon->SetPos(92.0f, y + 94);
#endif
        itemIcon->MakePacket(worldman->GetFieldAttrb(), 1);
    }

#ifdef VERSION_JP
    y = 144;
#else
    y = yb + 112;
#endif
    menuWindow->SetPos(206.0f, y);
#ifdef VERSION_PAL
    menuWindow->DispSquare(17, 9, LOCALIZED("STATUS", "STATUT", "STATUS", "STATO", "ESTADO"));
#else
    menuWindow->DispSquare(17, 9, "STATUS");
#endif
    str[0] = 0;
    for (i = 0; i < 8; i++) {
        ccKanjiStrcat(str, gtNewStr1[i], MENU_TEXT_COLUMNS);
    }

    settingKanji[4]->Extract(str);
    settingKanji[4]->SetClm(MENU_TEXT_COLUMNS, 0, 0, 1);
    str[0] = 0;
    for (i = 0; i < 4; i++) {
        ccKanjiStrcat(str, gtNewStr1[i + 8], MENU_TEXT_COLUMNS);
    }

    settingKanji[5]->Extract(str);
    settingKanji[5]->SetClm(MENU_TEXT_COLUMNS, 0, 0, 1);
    settingKanji[4]->SetColor(7);
    settingKanji[4]->SetAlpha(alpha);
    for (i = 0; i < 8; i++) {
        settingKanji[4]->SetPos(220.0f, y + 16 + i * 20);
        settingKanji[4]->MakePacket(i, 1);
    }

    settingKanji[5]->SetColor(7);
    settingKanji[5]->SetAlpha(alpha);
    settingKanji[5]->SetPos(220.0f, y + 176);
    settingKanji[5]->MakePacket(0, 1);
#ifdef VERSION_JP
    y = 40;
#else
    y = yb + 8;
#endif
    settingKanji[5]->SetColor(17);
    settingKanji[5]->SetAlpha(alpha);
    settingKanji[5]->SetPos(104.0f, y);
    settingKanji[5]->MakePacket(1, 1);
    settingKanji[5]->SetPos(216.0f, y);
    settingKanji[5]->MakePacket(2, 1);
    settingKanji[5]->SetPos(328.0f, y);
    settingKanji[5]->MakePacket(3, 1);
    if (exceptionDisp != 4) {
        x = (exceptionDisp - 1) * 112 + 92;
#ifdef VERSION_JP
        y = 59;
#else
        y = yb + 27;
#endif
        menuWindow->SetTexPos(0, 216, 4);
        menuWindow->SetTexelSize(16, 16);
        a = ccSys->count % 24;
        if (a < 12) {
            a = (a << 7) / 12;
        }
        else {
            a = ((24 - a) << 7) / 12;
        }

        if (alpha < a) {
            a = alpha;
        }

        menuWindow->SetAlpha(a);
        menuWindow->SetPos(x, y);
        menuWindow->SetDrawSize(16.0f, 16.0f);
        menuWindow->MakePacket(0, 1);
        menuWindow->SetDrawSize(96.0f, 16.0f);
        menuWindow->MakePacket(4, 1);
        menuWindow->SetDrawSize(16.0f, 16.0f);
        menuWindow->MakePacket(1, 1);
        menuWindow->SetPos(x, y + 16);
        menuWindow->SetDrawSize(16.0f, 16.0f);
        menuWindow->MakePacket(2, 1);
        menuWindow->SetPos(x + 112, y + 16);
        menuWindow->SetDrawSize(16.0f, 16.0f);
        menuWindow->MakePacket(3, 1);
        menuWindow->SetPos(x, y + 32);
        menuWindow->SetDrawSize(16.0f, 16.0f);
        menuWindow->MakePacket(6, 1);
        menuWindow->SetDrawSize(96.0f, 16.0f);
        menuWindow->MakePacket(5, 1);
        menuWindow->SetDrawSize(16.0f, 16.0f);
        menuWindow->MakePacket(7, 1);
    }

    x = 64;
#ifdef VERSION_JP
    y = 72;
    SetKanjiType(settingKanji[3], 1);
#elif defined(VERSION_KR)
    y = yb + 44;
    SetKanjiType(settingKanji[3], 1);
#else
    y = yb + 44;
    SetKanjiType(settingKanji[3], 2);
#endif
    settingKanji[3]->SetColor(7);
    settingKanji[3]->SetAlpha(alpha);
    settingKanji[3]->SetPos(64.0f, y);
    settingKanji[3]->Disp(ccKanjiStrSeparate(serverStr, game->GetServer()), 1);
#ifdef VERSION_JP
    settingKanji[3]->kt = 0;
#elif defined(VERSION_PAL)
    settingKanjiSend[3] = 0;
    SetKanjiType(settingKanji[3], 0);
#else
    settingKanjiSend[3] = 0;
    settingKanji[3]->kt = 0;
#endif
    if (exceptionDisp > 0) {
        wi = exceptionDisp == 1 ? wn : temp[0];
        wp = worldman->GetWordParamPtr(wi);
        if (wp) {
            x = 104;
#ifdef VERSION_JP
            SetKanjiType(settingKanji[0], 1);
#else
            settingKanji[0]->SetPos(104.0f, y + 2);
#endif
            settingKanji[0]->SetColor(7);
            settingKanji[0]->SetAlpha(alpha);
#ifdef VERSION_JP
            settingKanji[0]->SetPos(104.0f, y);
#endif
            settingKanji[0]->Disp(wp->word);
#ifdef VERSION_JP
            settingKanji[0]->kt = 0;
#elif defined(VERSION_PAL)
            settingKanjiSend[0] = 0;
            SetKanjiType(settingKanji[0], 0);
#else
            settingKanjiSend[0] = 0;
            settingKanji[0]->kt = 0;
#endif
        }
    }

    if (exceptionDisp >= 2) {
        wi = exceptionDisp == 2 ? wn : temp[1];
        wp = worldman->GetWordParamPtr(wi);
        if (wp) {
            x += 112;
#ifdef VERSION_JP
            SetKanjiType(settingKanji[1], 1);
#else
            settingKanji[1]->SetPos(x, y + 2);
#endif
            settingKanji[1]->SetColor(7);
            settingKanji[1]->SetAlpha(alpha);
#ifdef VERSION_JP
            settingKanji[1]->SetPos(x, y);
#endif
            settingKanji[1]->Disp(wp->word);
#ifdef VERSION_JP
            settingKanji[1]->kt = 0;
#elif defined(VERSION_PAL)
            settingKanjiSend[1] = 0;
            SetKanjiType(settingKanji[1], 0);
#else
            settingKanjiSend[1] = 0;
            settingKanji[1]->kt = 0;
#endif
        }
    }

    if (exceptionDisp >= 3) {
        wi = exceptionDisp == 3 ? wn : temp[2];
        wp = worldman->GetWordParamPtr(wi);
        if (wp) {
#ifdef VERSION_JP
            SetKanjiType(settingKanji[2], 1);
#else
            settingKanji[2]->SetPos(x + 112, y + 2);
#endif
            settingKanji[2]->SetColor(7);
            settingKanji[2]->SetAlpha(alpha);
#ifdef VERSION_JP
            settingKanji[2]->SetPos(x + 112, y);
#endif
            settingKanji[2]->Disp(wp->word);
#ifdef VERSION_JP
            settingKanji[2]->kt = 0;
#elif defined(VERSION_PAL)
            settingKanjiSend[2] = 0;
            SetKanjiType(settingKanji[2], 0);
#else
            settingKanjiSend[2] = 0;
            settingKanji[2]->kt = 0;
#endif
        }
    }

#ifdef VERSION_JP
    y = 148;
#else
    y = yb + 116;
#endif
    for (i = 0; i < 3; i++) {
        x = i * 44 + 336;
        menuWindow->SetTexPos(0, 216, 4);
        menuWindow->SetTexelSize(16, 16);
        if (i == exceptionDisp - 1) {
            menuWindow->SetAlpha(a);
        }
        else {
            menuWindow->SetAlpha(alpha);
        }

        menuWindow->SetPos(x, y);
        menuWindow->SetDrawSize(16.0f, 16.0f);
        menuWindow->MakePacket(0, 1);
        menuWindow->SetDrawSize(10.0f, 16.0f);
        menuWindow->MakePacket(4, 1);
        menuWindow->SetDrawSize(16.0f, 16.0f);
        menuWindow->MakePacket(1, 1);
        menuWindow->SetPos(x, y + 16);
        menuWindow->SetDrawSize(16.0f, 168.0f);
        menuWindow->MakePacket(2, 1);
        menuWindow->SetPos(26.0f + x, 16.0f + y);
        menuWindow->SetDrawSize(16.0f, 168.0f);
        menuWindow->MakePacket(3, 1);
        menuWindow->SetPos(x, y + 184);
        menuWindow->SetDrawSize(16.0f, 16.0f);
        menuWindow->MakePacket(6, 1);
        menuWindow->SetDrawSize(10.0f, 16.0f);
        menuWindow->MakePacket(5, 1);
        menuWindow->SetDrawSize(16.0f, 16.0f);
        menuWindow->MakePacket(7, 1);
    }

    dwp.pri = 0;
    dwp.fieldType = 0xFF;
#if defined(VERSION_KR) || defined(VERSION_PAL)
    dwp.dungeonSize = 0;
#else
    dwp.dungeonSize = 0xFF;
#endif
    dwp.weather = 0xFF;
    dwp.ground = 0xFF;
    dwp.object = 0xFF;
    dwp.areaLevel = 0xFF;
    dwp.enemyOfs = 0xFF;
    dwp.itemOfs = 0xFF;
    dwp.circleOfs = 0xFF;
    switch (exceptionDisp) {
    case 1:
        twp[0] = worldman->GetWordParamPtr(wn);
        twp[1] = &dwp;
        twp[2] = &dwp;
        break;
    case 2:
        twp[0] = worldman->GetWordParamPtr(temp[0]);
        twp[1] = worldman->GetWordParamPtr(wn);
        twp[2] = &dwp;
        break;
    case 3:
        twp[0] = worldman->GetWordParamPtr(temp[0]);
        twp[1] = worldman->GetWordParamPtr(temp[1]);
        twp[2] = worldman->GetWordParamPtr(wn);
        break;
    case 4:
        twp[0] = worldman->GetWordParamPtr(temp[0]);
        twp[1] = worldman->GetWordParamPtr(temp[1]);
        twp[2] = worldman->GetWordParamPtr(temp[2]);
        break;
    }

#ifdef VERSION_JP
    y = 168;
#else
    y = yb + 136;
#endif
    menuWindowA->SetTexPos(0, 192, 2);
    menuWindowA->SetTexelSize(32, 24);
    aa = alpha - (alpha >> 3);
    aa1 = alpha - (alpha >> 1);
    for (i = 0; i < 3; i++) {
        x = i * 44 + 357;
        if (twp[i]->fieldType != 0xFF) {
            menuWindowA->SetColor(7);
            menuWindowA->SetAlpha(aa);
            menuWindowA->SetDrawSize(32.0f, 24.0f);
            menuWindowA->SetCenter(-16.0f, -12.0f);
            menuWindowA->SetPos(x, y);
            menuWindowA->Scale(0.5f);
            menuWindowA->MakePacket(0, 1);
            menuWindowA->SetColor(ccGetGtNewColor(twp[0]->pri, twp[1]->pri, twp[2]->pri, twp[0]->fieldType, twp[1]->fieldType, twp[2]->fieldType, i));
            menuWindowA->SetAlpha(aa1);
            menuWindowA->SetDrawSize(32.0f, 24.0f);
            menuWindowA->SetCenter(-16.0f, -12.0f);
            menuWindowA->SetPos(x, y);
            spd = 1.2f + (rand() % 600) / 1000.0f;
            menuWindowA->Scale(spd);
            menuWindowA->MakePacket(1, 1);
        }

#if defined(VERSION_KR) || defined(VERSION_PAL)
        if (twp[i]->dungeonSize != 0) {
            int ds0;
            int ds1;
            int ds2;

            // An unset dungeon size is 0; the ranking still skips 255
            ds0 = twp[0]->dungeonSize;
            ds1 = twp[1]->dungeonSize;
            ds2 = twp[2]->dungeonSize;
            if (ds0 == 0) {
                ds0 = 255;
            }
            if (ds1 == 0) {
                ds1 = 255;
            }
            if (ds2 == 0) {
                ds2 = 255;
            }
            menuWindowA->SetColor(7);
            menuWindowA->SetAlpha(aa);
            menuWindowA->SetDrawSize(32.0f, 24.0f);
            menuWindowA->SetCenter(-16.0f, -12.0f);
            menuWindowA->SetPos(x, y + 20);
            menuWindowA->Scale(0.5f);
            menuWindowA->MakePacket(0, 1);
            menuWindowA->SetColor(ccGetGtNewColor(twp[0]->pri, twp[1]->pri, twp[2]->pri, ds0, ds1, ds2, i));
            menuWindowA->SetAlpha(aa1);
            menuWindowA->SetDrawSize(32.0f, 24.0f);
            menuWindowA->SetCenter(-16.0f, -12.0f);
            menuWindowA->SetPos(x, y + 20);
            spd = 1.2f + (rand() % 600) / 1000.0f;
            menuWindowA->Scale(spd);
            menuWindowA->MakePacket(1, 1);
        }
#else
        if (twp[i]->dungeonSize != 0xFF) {
            menuWindowA->SetColor(7);
            menuWindowA->SetAlpha(aa);
            menuWindowA->SetDrawSize(32.0f, 24.0f);
            menuWindowA->SetCenter(-16.0f, -12.0f);
            menuWindowA->SetPos(x, y + 20);
            menuWindowA->Scale(0.5f);
            menuWindowA->MakePacket(0, 1);
            menuWindowA->SetColor(ccGetGtNewColor(twp[0]->pri, twp[1]->pri, twp[2]->pri, twp[0]->dungeonSize, twp[1]->dungeonSize, twp[2]->dungeonSize, i));
            menuWindowA->SetAlpha(aa1);
            menuWindowA->SetDrawSize(32.0f, 24.0f);
            menuWindowA->SetCenter(-16.0f, -12.0f);
            menuWindowA->SetPos(x, y + 20);
            spd = 1.2f + (rand() % 600) / 1000.0f;
            menuWindowA->Scale(spd);
            menuWindowA->MakePacket(1, 1);
        }
#endif

        if (twp[i]->weather != 0xFF) {
            menuWindowA->SetColor(7);
            menuWindowA->SetAlpha(aa);
            menuWindowA->SetDrawSize(32.0f, 24.0f);
            menuWindowA->SetCenter(-16.0f, -12.0f);
            menuWindowA->SetPos(x, y + 40);
            menuWindowA->Scale(0.5f);
            menuWindowA->MakePacket(0, 1);
            menuWindowA->SetColor(ccGetGtNewColor(twp[0]->pri, twp[1]->pri, twp[2]->pri, twp[0]->weather, twp[1]->weather, twp[2]->weather, i));
            menuWindowA->SetAlpha(aa1);
            menuWindowA->SetDrawSize(32.0f, 24.0f);
            menuWindowA->SetCenter(-16.0f, -12.0f);
            menuWindowA->SetPos(x, y + 40);
            spd = 1.2f + (rand() % 600) / 1000.0f;
            menuWindowA->Scale(spd);
            menuWindowA->MakePacket(1, 1);
        }

        if (twp[i]->ground != 0xFF) {
            menuWindowA->SetColor(7);
            menuWindowA->SetAlpha(aa);
            menuWindowA->SetDrawSize(32.0f, 24.0f);
            menuWindowA->SetCenter(-16.0f, -12.0f);
            menuWindowA->SetPos(x, y + 60);
            menuWindowA->Scale(0.5f);
            menuWindowA->MakePacket(0, 1);
            menuWindowA->SetColor(ccGetGtNewColor(twp[0]->pri, twp[1]->pri, twp[2]->pri, twp[0]->ground, twp[1]->ground, twp[2]->ground, i));
            menuWindowA->SetAlpha(aa1);
            menuWindowA->SetDrawSize(32.0f, 24.0f);
            menuWindowA->SetCenter(-16.0f, -12.0f);
            menuWindowA->SetPos(x, y + 60);
            spd = 1.2f + (rand() % 600) / 1000.0f;
            menuWindowA->Scale(spd);
            menuWindowA->MakePacket(1, 1);
        }

        if (twp[i]->object != 0xFF) {
            menuWindowA->SetColor(7);
            menuWindowA->SetAlpha(aa);
            menuWindowA->SetDrawSize(32.0f, 24.0f);
            menuWindowA->SetCenter(-16.0f, -12.0f);
            menuWindowA->SetPos(x, y + 80);
            menuWindowA->Scale(0.5f);
            menuWindowA->MakePacket(0, 1);
            menuWindowA->SetColor(ccGetGtNewColor(twp[0]->pri, twp[1]->pri, twp[2]->pri, twp[0]->object, twp[1]->object, twp[2]->object, i));
            menuWindowA->SetAlpha(aa1);
            menuWindowA->SetDrawSize(32.0f, 24.0f);
            menuWindowA->SetCenter(-16.0f, -12.0f);
            menuWindowA->SetPos(x, y + 80);
            spd = 1.2f + (rand() % 600) / 1000.0f;
            menuWindowA->Scale(spd);
            menuWindowA->MakePacket(1, 1);
        }

        if (twp[i]->areaLevel != 0xFF) {
            menuWindowA->SetColor(7);
            menuWindowA->SetAlpha(aa);
            menuWindowA->SetDrawSize(32.0f, 24.0f);
            menuWindowA->SetCenter(-16.0f, -12.0f);
            menuWindowA->SetPos(x, y + 100);
            menuWindowA->Scale(0.5f);
            menuWindowA->MakePacket(0, 1);
            menuWindowA->SetColor(ccGetGtNewColor(twp[0]->pri, twp[1]->pri, twp[2]->pri, twp[0]->areaLevel, twp[1]->areaLevel, twp[2]->areaLevel, i));
            menuWindowA->SetAlpha(aa1);
            menuWindowA->SetDrawSize(32.0f, 24.0f);
            menuWindowA->SetCenter(-16.0f, -12.0f);
            menuWindowA->SetPos(x, y + 100);
            spd = 1.2f + (rand() % 600) / 1000.0f;
            menuWindowA->Scale(spd);
            menuWindowA->MakePacket(1, 1);
        }

        if (twp[i]->enemyOfs != 0xFF) {
            menuWindowA->SetColor(7);
            menuWindowA->SetAlpha(aa);
            menuWindowA->SetDrawSize(32.0f, 24.0f);
            menuWindowA->SetCenter(-16.0f, -12.0f);
            menuWindowA->SetPos(x, y + 120);
            menuWindowA->Scale(0.5f);
            menuWindowA->MakePacket(0, 1);
            menuWindowA->SetColor(ccGetGtNewColor(twp[0]->pri, twp[1]->pri, twp[2]->pri, twp[0]->enemyOfs, twp[1]->enemyOfs, twp[2]->enemyOfs, i));
            menuWindowA->SetAlpha(aa1);
            menuWindowA->SetDrawSize(32.0f, 24.0f);
            menuWindowA->SetCenter(-16.0f, -12.0f);
            menuWindowA->SetPos(x, y + 120);
            spd = 1.2f + (rand() % 600) / 1000.0f;
            menuWindowA->Scale(spd);
            menuWindowA->MakePacket(1, 1);
        }

        if (twp[i]->itemOfs != 0xFF) {
            menuWindowA->SetColor(7);
            menuWindowA->SetAlpha(aa);
            menuWindowA->SetDrawSize(32.0f, 24.0f);
            menuWindowA->SetCenter(-16.0f, -12.0f);
            menuWindowA->SetPos(x, y + 140);
            menuWindowA->Scale(0.5f);
            menuWindowA->MakePacket(0, 1);
            menuWindowA->SetColor(ccGetGtNewColor(twp[0]->pri, twp[1]->pri, twp[2]->pri, twp[0]->itemOfs, twp[1]->itemOfs, twp[2]->itemOfs, i));
            menuWindowA->SetAlpha(aa1);
            menuWindowA->SetDrawSize(32.0f, 24.0f);
            menuWindowA->SetCenter(-16.0f, -12.0f);
            menuWindowA->SetPos(x, y + 140);
            spd = 1.2f + (rand() % 600) / 1000.0f;
            menuWindowA->Scale(spd);
            menuWindowA->MakePacket(1, 1);
        }

        if (twp[i]->circleOfs != 0xFF) {
            menuWindowA->SetColor(7);
            menuWindowA->SetAlpha(aa);
            menuWindowA->SetDrawSize(32.0f, 24.0f);
            menuWindowA->SetCenter(-16.0f, -12.0f);
            menuWindowA->SetPos(x, y + 160);
            menuWindowA->Scale(0.5f);
            menuWindowA->MakePacket(0, 1);
            menuWindowA->SetColor(ccGetGtNewColor(twp[0]->pri, twp[1]->pri, twp[2]->pri, twp[0]->circleOfs, twp[1]->circleOfs, twp[2]->circleOfs, i));
            menuWindowA->SetAlpha(aa1);
            menuWindowA->SetDrawSize(32.0f, 24.0f);
            menuWindowA->SetCenter(-16.0f, -12.0f);
            menuWindowA->SetPos(x, y + 160);
            spd = 1.2f + (rand() % 600) / 1000.0f;
            menuWindowA->Scale(spd);
            menuWindowA->MakePacket(1, 1);
        }
    }
}

// Gate from the order list; protected areas hack first
void ccMenuCtrl::GtListMenu()
{
    ccMenuList* ml;
    int i;
    short gateList[64];
    ccEvMsgData m;
    EVENTAREA_INFO* info;
    char str[177];
    WORDPARAM* wp;

    ml = &menuList[menu];
    ml->my = 0;
    for (i = 0; i < 64; i++) {
#if defined(VERSION_KR) || defined(VERSION_PAL)
        if (saveData->gateOrderList[game->GetServer()][i] >= 0) {
            gateList[ml->my] = saveData->gateOrderList[game->GetServer()][i];
            ml->my++;
        }
#else
        if (GateRow(saveData->gateOrderList, game->server)[i] >= 0) {
            gateList[ml->my] = GateRow(saveData->gateOrderList, game->server)[i];
            ml->my++;
        }
#endif
    }

    switch (proccess) {
    case 0:
        bgStatus = 1;
        ml->disp = 4;
        if (ml->my == 0) {
#ifdef VERSION_PAL
            ccOpenInfoStr(gtListMenuWarn);
#else
            OpenInfo1(gtListMenuWarn);
#endif
            proccess = 10;
            break;
        }

        ml->index = 0;
        ml->dy = 0;
        proccess++;
        break;
    case 1:
#ifdef VERSION_JP
        ml->x = 17;
#elif defined(VERSION_KR)
        ml->x = 20;
#else
        ml->x = 23;
#endif
        ml->select = ml->index;
        if (ml->my > 8) {
            ml->y = 8;
        }
        else {
            ml->y = ml->my;
        }

        ml->disp = 4;
        menuStatus = 1;
        exceptionDisp = 1;
        menuWindow->InitCursol(1);
        menuWindowPr->InitCursol(1);
        proccess++;
        break;
    case 2:
        SelectScr(0, 0, 0);
        i = OkCancelPush();
        if (i == saveData->assignPADcancel) {
            ccWakeAllThread();
            Disp();
            ccBreathThread(1);
            StillOff();
            bgStatus = 3;
            ccChangeCmndTarget(cmndTargetPrev);
            BackMenu();
        }
        else if (i == saveData->assignPADok) {
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
            menuStatus = 3;
            ml->index = ml->select;
            proccess++;
        }

        m.emode = 0x100;
        m.name = 0;
        m.str = gateWordListMsg[gateList[ml->select]];
        ccMsg->DispMsg(&m, 0);
        break;
    case 3:
        if (menuStatus == 0) {
            info = ccGetEventAreaInfo(gateList[ml->index]);
            temp[0] = worldman->GetWordParamID(info->wordA);
            temp[1] = worldman->GetWordParamID(info->wordB);
            temp[2] = worldman->GetWordParamID(info->wordC);
            menuStatus = 1;
            exceptionDisp = 4;
            ml->y = 2;
            ml->select = 0;
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
            strcpy(str, "#B");
            strcat(str, ccKanjiStrSeparate(serverStr, game->GetServer()));
#ifdef VERSION_JP
            strcat(str, "　");
#else
            strcat(str, " ");
#endif
            wp = worldman->GetWordParamPtr(temp[0]);
#ifdef VERSION_JP
            ccKanjiStrcat(str, wp->word, ccKanjiStrlen(wp->word));
            strcat(str, "　");
            wp = worldman->GetWordParamPtr(temp[1]);
            ccKanjiStrcat(str, wp->word, ccKanjiStrlen(wp->word));
            strcat(str, "　");
            wp = worldman->GetWordParamPtr(temp[2]);
            ccKanjiStrcat(str, wp->word, ccKanjiStrlen(wp->word));
            OpenInfo2(str, gtMenuInfo);
#elif defined(VERSION_KR)
            strcat(str, wp->word);
            strcat(str, " ");
            wp = worldman->GetWordParamPtr(temp[1]);
            strcat(str, wp->word);
            strcat(str, " ");
            wp = worldman->GetWordParamPtr(temp[2]);
            strcat(str, wp->word);
            OpenInfo2(str, gtMenuInfo);
#else
            ccKanjiStrcat(str, wp->word, ccKanjiStrlen(wp->word));
            strcat(str, " ");
            wp = worldman->GetWordParamPtr(temp[1]);
            ccKanjiStrcat(str, wp->word, ccKanjiStrlen(wp->word));
            strcat(str, " ");
            wp = worldman->GetWordParamPtr(temp[2]);
            ccKanjiStrcat(str, wp->word, ccKanjiStrlen(wp->word));
            OpenInfo2(gtMenuInfo, str);
#endif
            ccMsg->SetDispPos(39.0f, 444.0f);
            worldman->SimGenerateCode(temp[0], temp[1], temp[2]);
            proccess++;
        }
        break;
    case 4:
#ifdef VERSION_JP
        Select(0, 0);
#else
        Select(0, 0, 0);
#endif
        i = OkCancelPush();
        if (i == saveData->assignPADok) {
            ccMsg->Close();
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
            if (ml->select == 0) {
                proccess += 2;
            }
            else {
                menuStatus = 3;
                proccess++;
            }
        }
        else if (i == saveData->assignPADcancel) {
            ccMsg->Close();
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
            menuStatus = 3;
            proccess++;
        }
        break;
    case 5:
        if (menuStatus == 0) {
            proccess = 1;
        }
        break;
    case 6:
        if (!eventMng->CheckAreaCode(temp[0], temp[1], temp[2])) {
            if (ccCheckTarget(cmndTargetPrev)) {
                cmndTargetPrev->EntryAffect(plw.pw, 0, 0, 0, 0);
            }

            cmndTargetFix = 0;
            CloseMenu();
            break;
        }

        if (worldman->GetEventAreaNumber()) {
            EVENTAREA_INFO* info;

#if defined(VERSION_KR) || defined(VERSION_PAL)
            // Some event areas are closed once event 40 has run
            if (GtClosedArea(worldman->GetEventAreaNumber())) {
                proccess = 30;
                break;
            }
#endif

            info = worldman->GetEventAreaInfo();
            if (!CheckProtect(saveData, info->code) && info->server == game->GetServer()
                && (info->protect[1] || info->protect[3] || info->protect[5] || info->protect[7])) {
                cmndTargetPrev->EntryAffect(plw.pw, 0, 0, 0, 0);
#ifdef VERSION_JP
                ChangeMenu(60);
#else
                ChangeMenu(62);
#endif
                break;
            }
        }

        menuStatus = 3;
        bgStatus = 3;
        waitCount = 0;
        ccWakeAllThread();
        Disp();
        ccBreathThread(1);
        StillOff();
        proccess++;
        break;
    case 7:
        waitCount++;
        for (i = 0; i < 3; i++) {
            if (waitCount == i * 30 + 5) {
                ccSpcChar* spc = (ccSpcChar*)ccPartyManager.memberChar[i];

                if (spc) {
                    spc->TransferOut();
                }
            }
        }

        if (waitCount++ > 210) {
            ccSpcManager.DeleteNoPartyMember();
            AddAreaCount(saveData);
            worldman->SetGenerateCode(temp[0], temp[1], temp[2]);
        }
        break;
    case 10:
#ifdef VERSION_KR
        if (ccMsg->Check(0)) {
            ccWakeAllThread();
            Disp();
            ccBreathThread(1);
            StillOff();
            bgStatus = 3;
            ccChangeCmndTarget(cmndTargetPrev);
            BackMenu();
        }
        break;
    case 30:
        if (ccCheckTarget(cmndTargetPrev)) {
            cmndTargetPrev->EntryAffect(plw.pw, 0, 0, 0, 0);
        }

        cmndTargetFix = 0;
        waitCount = 0;
        menuStatus = 3;
        bgStatus = 3;
        ccWakeAllThread();
        Disp();
        ccBreathThread(1);
        StillOff();
        proccess++;
        break;
    case 31:
        if (waitCount++ > 6) {
            OpenTalk(&kiteSelfTalk[1], kiteSelfTalk[1].name);
            proccess++;
        }
        break;
    case 32:
#endif
        if (ccMsg->Check(0)) {
#ifdef VERSION_KR
            CloseMenu();
#else
            ccWakeAllThread();
            Disp();
            ccBreathThread(1);
            StillOff();
            bgStatus = 3;
            ccChangeCmndTarget(cmndTargetPrev);
            BackMenu();
#endif
        }
        break;
#ifdef VERSION_PAL
    case 30:
        if (ccCheckTarget(cmndTargetPrev)) {
            cmndTargetPrev->EntryAffect(plw.pw, 0, 0, 0, 0);
        }

        cmndTargetFix = 0;
        waitCount = 0;
        menuStatus = 3;
        bgStatus = 3;
        ccWakeAllThread();
        Disp();
        ccBreathThread(1);
        StillOff();
        proccess++;
        break;
    case 31:
        if (waitCount++ > 6) {
            OpenTalk(&kiteSelfTalk[1], kiteSelfTalk[1].name);
            proccess++;
        }
        break;
    case 32:
        if (ccMsg->Check(0)) {
            CloseMenu();
        }
        break;
#endif
    }
}

// Marks gates already opened
void ccMenuCtrl::GtListMenuDisp()
{
    ccMenuList* ml;
    char str[177];
    short gateList[64];
    int my;
#if defined(VERSION_KR) || defined(VERSION_PAL)
    int dy;
    int i;
#else
    int i;
    int dy;
#endif
    int y;
    EVENTAREA_INFO* info;
    if (exceptionDisp == 4) {
        GtNewMenuDisp();
        return;
    }

    ml = &menuList[menu];

    my = 0;

    for (i = 0; i < 64; i++) {
#if defined(VERSION_KR) || defined(VERSION_PAL)
        if (saveData->gateOrderList[game->GetServer()][i] >= 0) {
            gateList[my] = saveData->gateOrderList[game->GetServer()][i];
            my++;
        }
#else
        if (GateRow(saveData->gateOrderList, game->server)[i] >= 0) {
            gateList[my] = GateRow(saveData->gateOrderList, game->server)[i];
            my++;
        }
#endif
    }

    font->SetType(1);
    font->ctrl |= 0x10;
#ifdef VERSION_US
#pragma stale_hascall(1)
#endif

    menuWindow->SetPos(39.0f, 96.0f);
    if (ml->my > ml->y) {
#ifdef VERSION_PAL
        menuWindow->DispSquareSB(ml->x, ml->y, ml->dy, ml->my, 0, LOCALIZED("WORD", "MONDE", "WORT", "PAROLA", "PALABRA"));
#else
        menuWindow->DispSquareSB(ml->x, ml->y, ml->dy, ml->my, 0, "WORD");
#endif
    }
    else {
#ifdef VERSION_PAL
        menuWindow->DispSquare(ml->x, ml->y, LOCALIZED("WORD", "MONDE", "WORT", "PAROLA", "PALABRA"));
#else
        menuWindow->DispSquare(ml->x, ml->y, "WORD");
#endif
    }
    for (i = 0; i < my; i++) {
        if (i >= ml->dy) {
            dy = i - ml->dy;
#if defined(VERSION_KR) || defined(VERSION_PAL)
            if (dy < ml->y) {
                y = dy * 20 + 112;
                if (ml->select == i) {
                    menuWindow->DispSelectCursol(39.0f, y, ml->x, ml->select, alpha, 3);
                }
                settingKanji[dy]->SetColor(7);
                settingKanji[dy]->SetAlpha(alpha);

#ifdef VERSION_KR
                strcpy(str, ccKanjiStrSeparate(serverStr, game->GetServer()));
#else
                strcpy(str, " ");
                strcat(str, ccKanjiStrSeparate(serverStr, game->GetServer()));
#endif
                info = worldman->GetEventAreaInfo(gateList[i]);
                strcat(str, " ");
                strcat(str, info->wordA);
                strcat(str, " ");
                strcat(str, info->wordB);
                strcat(str, " ");
                strcat(str, info->wordC);
#ifdef VERSION_PAL
                strcat(str, "                ");
#endif

                settingKanji[dy]->SetAlpha(alpha);
                settingKanji[dy]->SetPos(67.0f, y);
                settingKanji[dy]->Disp(str);
                settingKanjiSend[dy] = 0;

                if (GateMark(saveData, game->GetServer(), gateList[i])) {
                    menuWindow->SetType(1);
                    menuWindow->SetColor(7);
                    menuWindow->SetAlpha(alpha);
                    menuWindow->SetPos(53.0f, y);
                    menuWindow->MakePacket(28, 1);
                }
            }
            else {
                break;
            }
#else
            if (dy >= ml->y) {
                break;
            }
            y = dy * 20 + 112;
            if (ml->select == i) {
                menuWindow->DispSelectCursol(39.0f, y, ml->x, ml->select, alpha, 3);
            }
            settingKanji[dy]->SetColor(7);
            settingKanji[dy]->SetAlpha(alpha);

#ifdef VERSION_JP
            strcpy(str, ccKanjiStrSeparate(serverStr, game->GetServer()));
            info = worldman->GetEventAreaInfo(gateList[i]);
            ccKanjiStrcat(str, info->wordA, ccKanjiStrlen(info->wordA));
            ccKanjiStrcat(str, info->wordB, ccKanjiStrlen(info->wordB));
            ccKanjiStrcat(str, info->wordC, ccKanjiStrlen(info->wordC));
#else
            strcpy(str, " ");
            strcat(str, ccKanjiStrSeparate(serverStr, game->GetServer()));
            info = worldman->GetEventAreaInfo(gateList[i]);
            strcat(str, " ");
            strcat(str, info->wordA);
            strcat(str, " ");
            strcat(str, info->wordB);
            strcat(str, " ");
            strcat(str, info->wordC);
            strcat(str, "                ");
#endif

            settingKanji[dy]->SetAlpha(alpha);
            settingKanji[dy]->SetPos(67.0f, y);
            settingKanji[dy]->Disp(str);
#ifdef VERSION_US
            settingKanjiSend[dy] = 0;
#endif

            if (GateMark(saveData, game->server, gateList[i])) {
                menuWindow->SetType(1);
                menuWindow->SetColor(7);
                menuWindow->SetAlpha(alpha);
                menuWindow->SetPos(53.0f, y);
                menuWindow->MakePacket(28, 1);
            }
#endif
        }
    }
}

// Record = w0 * 1000000 + w1 * 1000 + w2
void ccMenuCtrl::GtRecordMenu()
{
    ccMenuList* ml;
    int i;
    int y;
    int wi;
    char str[177];
    WORDPARAM* wp;

    ml = &menuList[menu];
    switch (proccess) {
    case 0:
        bgStatus = 1;
        ml->disp = 4;
        ml->my = 0;
        for (i = 0; i < 20; i++) {
#if defined(VERSION_KR) || defined(VERSION_PAL)
            if (GateRecord(saveData, game->GetServer(), i) >= 0) {
                ml->my++;
            }
#else
            if (GateRecord(saveData, game->server, i) >= 0) {
                ml->my++;
            }
#endif
        }

        if (ml->my == 0) {
#ifdef VERSION_PAL
            ccOpenInfoStr(gtListMenuWarn);
#else
            OpenInfo1(gtListMenuWarn);
#endif
            proccess = 10;
            break;
        }

        ml->index = 0;
        ml->dy = 0;
        proccess++;
        break;
    case 1:
#ifdef VERSION_JP
        ml->x = 16;
#elif defined(VERSION_KR)
        ml->x = 20;
#else
        ml->x = 23;
#endif
        ml->select = ml->index;
        if (ml->my > 8) {
            ml->y = 8;
        }
        else {
            ml->y = ml->my;
        }

        ml->disp = 4;
        menuStatus = 1;
        exceptionDisp = 1;
        proccess++;
        break;
    case 2:
        SelectScr(0, 0, 0);
        i = OkCancelPush();
        if (i == saveData->assignPADcancel) {
            ccWakeAllThread();
            Disp();
            ccBreathThread(1);
            StillOff();
            bgStatus = 3;
            ccChangeCmndTarget(cmndTargetPrev);
            BackMenu();
        }
        else if (i == saveData->assignPADok) {
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
            menuStatus = 3;
            ml->index = ml->select;
            proccess++;
        }
        break;
    case 3:
        if (menuStatus == 0) {
            y = 0;
#if defined(VERSION_KR) || defined(VERSION_PAL)
            for (i = 0; i < 20; i++) {
                wi = GateRecord(saveData, game->GetServer(), i);
                if (wi >= 0) {
                    if (y >= ml->dy && ml->index == y) {
                        break;
                    }

                    y++;
                }
            }
#else
            for (i = 0; i < 20; i++) {
                wi = GateRecord(saveData, game->server, i);
                if (wi >= 0) {
                    if (y >= ml->dy) {
                        if (ml->index == y) {
                            break;
                        }
                    }

                    y++;
                }
            }
#endif

            temp[0] = wi / 1000000;
            temp[1] = wi % 1000000 / 1000;
            temp[2] = wi % 1000;
            menuStatus = 1;
            exceptionDisp = 4;
            ml->y = 2;
            ml->select = 0;
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
            strcpy(str, "#B");
            strcat(str, ccKanjiStrSeparate(serverStr, game->GetServer()));
#ifdef VERSION_JP
            strcat(str, "　");
#else
            strcat(str, " ");
#endif
            wp = worldman->GetWordParamPtr(temp[0]);
#ifdef VERSION_JP
            ccKanjiStrcat(str, wp->word, ccKanjiStrlen(wp->word));
            strcat(str, "　");
            wp = worldman->GetWordParamPtr(temp[1]);
            ccKanjiStrcat(str, wp->word, ccKanjiStrlen(wp->word));
            strcat(str, "　");
            wp = worldman->GetWordParamPtr(temp[2]);
            ccKanjiStrcat(str, wp->word, ccKanjiStrlen(wp->word));
            OpenInfo2(str, gtMenuInfo);
#elif defined(VERSION_KR)
            strcat(str, wp->word);
            strcat(str, " ");
            wp = worldman->GetWordParamPtr(temp[1]);
            strcat(str, wp->word);
            strcat(str, " ");
            wp = worldman->GetWordParamPtr(temp[2]);
            strcat(str, wp->word);
            OpenInfo2(str, gtMenuInfo);
#else
            ccKanjiStrcat(str, wp->word, ccKanjiStrlen(wp->word));
            strcat(str, " ");
            wp = worldman->GetWordParamPtr(temp[1]);
            ccKanjiStrcat(str, wp->word, ccKanjiStrlen(wp->word));
            strcat(str, " ");
            wp = worldman->GetWordParamPtr(temp[2]);
            ccKanjiStrcat(str, wp->word, ccKanjiStrlen(wp->word));
            OpenInfo2(gtMenuInfo, str);
#endif
            ccMsg->SetDispPos(39.0f, 444.0f);
            worldman->SimGenerateCode(temp[0], temp[1], temp[2]);
            proccess++;
        }
        break;
    case 4:
#ifdef VERSION_JP
        Select(0, 0);
#else
        Select(0, 0, 0);
#endif
        i = OkCancelPush();
        if (i == saveData->assignPADok) {
            ccMsg->Close();
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
            if (ml->select == 0) {
                proccess += 2;
            }
            else {
                menuStatus = 3;
                proccess++;
            }
        }
        else if (i == saveData->assignPADcancel) {
            ccMsg->Close();
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
            menuStatus = 3;
            proccess++;
        }
        break;
    case 5:
        if (menuStatus == 0) {
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
            proccess = 1;
        }
        break;
    case 6:
        if (!eventMng->CheckAreaCode(temp[0], temp[1], temp[2])) {
            if (ccCheckTarget(cmndTargetPrev)) {
                cmndTargetPrev->EntryAffect(plw.pw, 0, 0, 0, 0);
            }

            cmndTargetFix = 0;
            CloseMenu();
            break;
        }

        if (worldman->GetEventAreaNumber()) {
            EVENTAREA_INFO* info;

#if defined(VERSION_KR) || defined(VERSION_PAL)
            // Some event areas are closed once event 40 has run
            if (GtClosedArea(worldman->GetEventAreaNumber())) {
                proccess = 30;
                break;
            }
#endif

            info = worldman->GetEventAreaInfo();
            if (!CheckProtect(saveData, info->code) && info->server == game->GetServer()
                && (info->protect[1] || info->protect[3] || info->protect[5] || info->protect[7])) {
                cmndTargetPrev->EntryAffect(plw.pw, 0, 0, 0, 0);
#ifdef VERSION_JP
                ChangeMenu(60);
#else
                ChangeMenu(62);
#endif
                break;
            }
        }

        menuStatus = 3;
        bgStatus = 3;
        waitCount = 0;
        ccWakeAllThread();
        Disp();
        ccBreathThread(1);
        StillOff();
        proccess++;
        break;
    case 7:
        waitCount++;
        for (i = 0; i < 3; i++) {
            if (waitCount == i * 30 + 5) {
                ccSpcChar* spc = (ccSpcChar*)ccPartyManager.memberChar[i];

                if (spc) {
                    spc->TransferOut();
                }
            }
        }

        if (waitCount++ > 210) {
            ccSpcManager.DeleteNoPartyMember();
            AddAreaCount(saveData);
            worldman->SetGenerateCode(temp[0], temp[1], temp[2]);
        }
        break;
    case 10:
#ifdef VERSION_KR
        if (ccMsg->Check(0)) {
            ccWakeAllThread();
            Disp();
            ccBreathThread(1);
            StillOff();
            bgStatus = 3;
            ccChangeCmndTarget(cmndTargetPrev);
            BackMenu();
        }
        break;
    case 30:
        if (ccCheckTarget(cmndTargetPrev)) {
            cmndTargetPrev->EntryAffect(plw.pw, 0, 0, 0, 0);
        }

        cmndTargetFix = 0;
        waitCount = 0;
        menuStatus = 3;
        bgStatus = 3;
        ccWakeAllThread();
        Disp();
        ccBreathThread(1);
        StillOff();
        proccess++;
        break;
    case 31:
        if (waitCount++ > 6) {
            OpenTalk(&kiteSelfTalk[1], kiteSelfTalk[1].name);
            proccess++;
        }
        break;
    case 32:
#endif
        if (ccMsg->Check(0)) {
#ifdef VERSION_KR
            CloseMenu();
#else
            ccWakeAllThread();
            Disp();
            ccBreathThread(1);
            StillOff();
            bgStatus = 3;
            ccChangeCmndTarget(cmndTargetPrev);
            BackMenu();
#endif
        }
        break;
#ifdef VERSION_PAL
    case 30:
        if (ccCheckTarget(cmndTargetPrev)) {
            cmndTargetPrev->EntryAffect(plw.pw, 0, 0, 0, 0);
        }

        cmndTargetFix = 0;
        waitCount = 0;
        menuStatus = 3;
        bgStatus = 3;
        ccWakeAllThread();
        Disp();
        ccBreathThread(1);
        StillOff();
        proccess++;
        break;
    case 31:
        if (waitCount++ > 6) {
            OpenTalk(&kiteSelfTalk[1], kiteSelfTalk[1].name);
            proccess++;
        }
        break;
    case 32:
        if (ccMsg->Check(0)) {
            CloseMenu();
        }
        break;
#endif
    }
}

void ccMenuCtrl::GtRecordMenuDisp()
{
    ccMenuList* ml;
    char str[177];
    int y;
    int i;
    int wi;
    int dy;
    WORDPARAM* wp;
    if (exceptionDisp == 4) {
        GtNewMenuDisp();
        return;
    }

    ml = &menuList[menu];

    font->SetType(1);
    font->ctrl |= 0x10;
#ifdef VERSION_US
#pragma stale_hascall(1)
#endif

    menuWindow->SetPos(39.0f, 96.0f);
    if (ml->my > ml->y) {
#ifdef VERSION_PAL
        menuWindow->DispSquareSB(ml->x, ml->y, ml->dy, ml->my, 0, LOCALIZED("WORD", "MONDE", "WORT", "PAROLA", "PALABRA"));
#else
        menuWindow->DispSquareSB(ml->x, ml->y, ml->dy, ml->my, 0, "WORD");
#endif
    }
    else {
#ifdef VERSION_PAL
        menuWindow->DispSquare(ml->x, ml->y, LOCALIZED("WORD", "MONDE", "WORT", "PAROLA", "PALABRA"));
#else
        menuWindow->DispSquare(ml->x, ml->y, "WORD");
#endif
    }

    y = 0;
    for (i = 0; i < 20; i++) {
#if defined(VERSION_KR) || defined(VERSION_PAL)
        wi = GateRecord(saveData, game->GetServer(), i);
#else
        wi = GateRecord(saveData, game->server, i);
#endif
        if (wi >= 0) {
            if (y >= ml->dy) {
                dy = y - ml->dy;
#if defined(VERSION_KR) || defined(VERSION_PAL)
                if (dy < ml->y) {
                    if (ml->select == y) {
                        menuWindow->DispSelectCursol(39.0f, dy * 20 + 112, ml->x, ml->select, alpha, 3);
                    }
                    settingKanji[dy]->SetColor(7);
                    strcpy(str, ccKanjiStrSeparate(serverStr, game->GetServer()));

                    strcat(str, " ");
                    wp = worldman->GetWordParamPtr(wi / 1000000);
#ifdef VERSION_KR
                    strcat(str, wp->word);
#else
                    ccKanjiStrcat(str, wp->word, ccKanjiStrlen(wp->word));
#endif
                    strcat(str, " ");
                    wp = worldman->GetWordParamPtr(wi % 1000000 / 1000);
#ifdef VERSION_KR
                    strcat(str, wp->word);
#else
                    ccKanjiStrcat(str, wp->word, ccKanjiStrlen(wp->word));
#endif
                    strcat(str, " ");
                    wp = worldman->GetWordParamPtr(wi % 1000);
#ifdef VERSION_KR
                    strcat(str, wp->word);
#else
                    ccKanjiStrcat(str, wp->word, ccKanjiStrlen(wp->word));
#endif

                    settingKanji[dy]->SetAlpha(alpha);
                    settingKanji[dy]->SetPos(53.0f, dy * 20 + 112);
                    settingKanji[dy]->Disp(str);
                    settingKanjiSend[dy] = 0;
                }
                else {
                    break;
                }
#else
                if (dy >= ml->y) {
                    break;
                }
                if (ml->select == y) {
                    menuWindow->DispSelectCursol(39.0f, dy * 20 + 112, ml->x, ml->select, alpha, 3);
                }
                settingKanji[dy]->SetColor(7);
                strcpy(str, ccKanjiStrSeparate(serverStr, game->GetServer()));

#ifdef VERSION_US
                strcat(str, " ");
#endif
                wp = worldman->GetWordParamPtr(wi / 1000000);
                ccKanjiStrcat(str, wp->word, ccKanjiStrlen(wp->word));
#ifdef VERSION_US
                strcat(str, " ");
#endif
                wp = worldman->GetWordParamPtr(wi % 1000000 / 1000);
                ccKanjiStrcat(str, wp->word, ccKanjiStrlen(wp->word));
#ifdef VERSION_US
                strcat(str, " ");
#endif
                wp = worldman->GetWordParamPtr(wi % 1000);
                ccKanjiStrcat(str, wp->word, ccKanjiStrlen(wp->word));

                settingKanji[dy]->SetAlpha(alpha);
                settingKanji[dy]->SetPos(53.0f, dy * 20 + 112);
                settingKanji[dy]->Disp(str);
#ifdef VERSION_US
                settingKanjiSend[dy] = 0;
#endif
#endif
            }

            y++;
        }
    }
}

// Travel to another root town
void ccMenuCtrl::GtTownMenu()
{
    ccMenuList* ml;
    short townList[5];
    char str[177];
    int i;
    int y;
    ccMsgData m;
    char* strh;
    ccSpcChar* spc;

    ml = &menuList[menu];
    switch (proccess) {
    case 0:
        if (!eventMng->CheckOperate(16, 0)) {
            if (ccCheckTarget(cmndTargetPrev)) {
                cmndTargetPrev->EntryAffect(plw.pw, 0, 0, 0, 0);
            }

            cmndTargetFix = 0;
            CloseMenu();
            break;
        }

        bgStatus = 1;
        ml->y = 0;
        str[0] = 0;
        for (i = 0; i < 5; i++) {
#if defined(VERSION_US) || defined(VERSION_JP)
            if (saveData->townMoveFlag & (1 << i)) {
                if (i != game->town) {
                    townList[ml->y] = i;
                    ml->y++;
                    ccKanjiStrcat(str, ccKanjiStrSeparate(gtTownMenuStr, i), MENU_TEXT_COLUMNS);
                }
            }
#else
            if ((saveData->townMoveFlag & (1 << i)) && i != game->town) {
                townList[ml->y] = i;
                ml->y++;
                ccKanjiStrcat(str, ccKanjiStrSeparate(gtTownMenuStr, i), MENU_TEXT_COLUMNS);
            }
#endif
        }

        if (ml->y == 0) {
#ifdef VERSION_PAL
            ccOpenInfoStr(gtTownMenuWarn);
#else
            OpenInfo1(gtTownMenuWarn);
#endif
            proccess = 1;
            break;
        }

        ml->disp = 8;
        menuStatus = 1;
        exceptionDisp = 1;
        menuKanji->Extract(str);
        proccess = 2;
        break;
    case 1:
        if (ccMsg->Check(0)) {
            ccWakeAllThread();
            Disp();
            ccBreathThread(1);
            StillOff();
            bgStatus = 3;
            ccMsg->Close();
            ccChangeCmndTarget(cmndTargetPrev);
            BackMenu();
        }
        break;
    case 2:
        y = 0;
        for (i = 0; i < 5; i++) {
            if ((saveData->townMoveFlag & (1 << i)) && i != game->town) {
                townList[y] = i;
                y++;
            }
        }

#ifdef VERSION_JP
        Select(0, 0);
#else
        Select(0, 0, 0);
#endif
        i = OkCancelPush();
        if (i == saveData->assignPADcancel) {
            ccWakeAllThread();
            Disp();
            ccBreathThread(1);
            StillOff();
            bgStatus = 3;
            ccChangeCmndTarget(cmndTargetPrev);
            BackMenu();
        }
        else if (i == saveData->assignPADok) {
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
            menuStatus = 3;
            ml->index = townList[ml->select];
            proccess++;
        }

        m.emode = 0x100;
        strh = gtTownMenuHelp[townList[ml->select]];
        m.str[0] = 0;
        m.str[1] = ccKanjiStrSeparate(strh, 0);
        m.str[2] = ccKanjiStrSeparate(strh, 1);
        m.str[3] = ccKanjiStrSeparate(strh, 2);
        ccMsg->DispMsg(&m, 0);
        break;
    case 3:
        if (!menuStatus) {
            proccess++;
        }
        break;
    case 4:
        menuStatus = 1;
        ml->disp = 11;
        ml->x = 6;
        ml->y = 2;
        ml->page = ml->select;
        ml->select = 0;
        SetKanji(menuKanji, dialogDefault);
#ifdef VERSION_JP
        strcpy(str, ccKanjiStrSeparate(gtTownMenuStr, ml->index));
        strcat(str, gtMenuInfo);
#elif defined(VERSION_KR)
        str[0] = 0;
        ccKanjiStrcat(str, ccKanjiStrSeparate(gtTownMenuStr, ml->index), -1);
        ccKanjiStrcat(str, gtMenuInfo, -1);
#else
        strcpy(str, gtMenuInfo);
        strcat(str, ccKanjiStrSeparate(gtTownMenuStr, ml->index));
        strcat(str, ".");
#endif
        ccMsg->OpenInfo(str, 0, 0, 0, -1, -1);
        menuWindow->InitCursol(1);
        menuWindowPr->InitCursol(1);
        proccess++;
        break;
    case 5:
#ifdef VERSION_JP
        Select(0, 0);
#else
        Select(0, 0, 0);
#endif
        i = OkCancelPush();
        if (i == saveData->assignPADcancel) {
            ccMsg->Close();
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
            menuStatus = 3;
            proccess++;
        }
        else if (i == saveData->assignPADok) {
            ccMsg->Close();
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
            if (ml->select == 1) {
                menuStatus = 3;
                proccess++;
            }
            else {
                ccWakeAllThread();
                Disp();
                ccBreathThread(1);
                StillOff();
                bgStatus = 3;
                menuStatus = 3;
                waitCount = 0;
                proccess = 10;
            }
        }
        break;
    case 6:
        if (!menuStatus) {
            ml->x = 9;
            ml->select = ml->page;
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
            proccess = 0;
        }
        break;
    case 10:
        waitCount++;
        for (i = 0; i < 3; i++) {
            if (waitCount == i * 30 + 5) {
                spc = (ccSpcChar*)ccPartyManager.memberChar[i];
                if (spc) {
                    spc->TransferOut();
                }
            }
        }

        if (waitCount++ > 210) {
            ccSpcManager.DeleteNoPartyMember();
#if defined(VERSION_KR) || defined(VERSION_PAL)
            if (ml->index == 4 && saveData->eventStatus[51]) {
                ml->index = 5;
            }
#endif
            game->ChangeArea(0, ml->index);
        }
        break;
    }
}

// Marks towns with an unread gate word
void ccMenuCtrl::GtTownMenuDisp()
{
    int i;
    short townList[5];
    int ty;
    int j;
    ty = 0;
    for (i = 0; i < 5; i++) {
        if (saveData->townMoveFlag & (1 << i)) {
            if (i != game->town) {
                townList[ty] = i;
                ty++;
            }
        }
    }

    for (i = 0; i < ty; i++) {
        for (j = 0; j < 160; j++) {
            if (GateMark(saveData, townList[i], j)) {
                menuWindowPr->SetType(1);
                menuWindowPr->SetColor(7);
                menuWindowPr->SetAlpha(alpha);
                menuWindowPr->SetPos(53.0f, i * 20 + 112);
                menuWindowPr->MakePacket(28, 1);
                break;
            }
        }
    }
}

static char* hackCrystalOn[16] = {
    "OBJ_xdhon05", "OBJ_xdhon06", "OBJ_xdhon07", "OBJ_xdhon08", "OBJ_xdhon09", "OBJ_xdhon10", "OBJ_xdhon11", "OBJ_xdhon12",
    "OBJ_xdhon13", "OBJ_xdhon14", "OBJ_xdhon15", "OBJ_xdhon16", "OBJ_xdhon01", "OBJ_xdhon02", "OBJ_xdhon03", "OBJ_xdhon04",
};
static char* hackCrystalOnF[16] = {
    "OBJ_xdhon05f", "OBJ_xdhon06f", "OBJ_xdhon07f", "OBJ_xdhon08f", "OBJ_xdhon09f", "OBJ_xdhon10f", "OBJ_xdhon11f", "OBJ_xdhon12f",
    "OBJ_xdhon13f", "OBJ_xdhon14f", "OBJ_xdhon15f", "OBJ_xdhon16f", "OBJ_xdhon01f", "OBJ_xdhon02f", "OBJ_xdhon03f", "OBJ_xdhon04f",
};
static char* hackCrystalOff[16] = {
    "OBJ_xdhoff05", "OBJ_xdhoff06", "OBJ_xdhoff07", "OBJ_xdhoff08", "OBJ_xdhoff09", "OBJ_xdhoff10", "OBJ_xdhoff11", "OBJ_xdhoff12",
    "OBJ_xdhoff13", "OBJ_xdhoff14", "OBJ_xdhoff15", "OBJ_xdhoff16", "OBJ_xdhoff01", "OBJ_xdhoff02", "OBJ_xdhoff03", "OBJ_xdhoff04",
};
// Hides crystals beyond each core's protect count
ccHackMenu::ccHackMenu(ccStream* c)
{
    int i;
    ccObj* obj;
    EVENTAREA_INFO* info;

    crystal = 0;
    frame = 0;
    complete = 0;
    fontStatus = 0;
    fontAlpha = 0;
    select = 0;
    selectOld = 0;
    selectCnt = 0;
    info = worldman->GetEventAreaInfo();
    for (i = 0; i < 4; i++) {
        setNum[i] = 0;
    }

    ccs = c;
    layer = new ccLayer(127, 0);
    maskLayer = new ccLayer(128, 0);
    camAnm = new ccAnm;
    camAnm->SetAnm(ccs, "ANM_xdhcamer", 0);
    camAnm->AnimateForward();
    backAnm = new ccAnm;
    backAnm->SetAnm(ccs, "ANM_xdhback0", 0);
    backAnm->AnimateForward();
    backAnm->SetFogSw(0);
    crystalAnm = new ccAnm;
    crystalAnm->SetAnm(ccs, "ANM_xdhcrys0", 0);
    crystalAnm->AnimateForward();
    crystalAnm->SetFogSw(0);
    ccSubstSearchResult resultOn;
    int s;

    crystalAnm->GetSubstAdrs("OBJ_xdhon*", &resultOn);
    for (i = 0; i < 32; i++) {
        ((ccObj*)resultOn.tbl[i].adrs)->dispSW = 0;
    }

    for (s = 0; s < 4; s++) {
        for (i = 0; i < 4; i++) {
            if (i >= info->protect[s * 2 + 1]) {
                obj = (ccObj*)crystalAnm->GetSubstAdrsF(hackCrystalOff[s * 4 + i], 0);
                obj->dispSW = 0;
            }
        }
    }

    sceVu0CopyMatrix(mat, ((ccObj*)crystalAnm->GetSubstAdrsF("OBJ_xdhroll", 0))->matrix);
    frameAnm = new ccAnm;
    frameAnm->SetAnm(ccs, "ANM_xdhfram0", 0);
    frameAnm->AnimateForward();
    frameAnm->SetFogSw(0);
    compAnm = new ccAnm;
    compAnm->SetAnm(ccs, "ANM_xdhcomp0", 0);
    compAnm->AnimateForward();
    compAnm->SetFogSw(0);
    hackMask = new ccSprite;
    hackMask->SetPrim(4, 0);
    SetAlphaBlendType(hackMask, 1);
#ifdef VERSION_PAL
    hackMask->SetTex("xdhhack" LANGUAGE_SUFFIX, "TEX_xdhroma1", 1);
#else
    hackMask->SetTex("xdhhack", "TEX_xdhroma1", 1);
#endif
    hackMask->SetDrawLayer(maskLayer);
    hackMask->SetTexPos(0, 0, 4);
    hackMask->SetTexelSize(56, 48);
    hackMask->SetDrawSize(56.0f, 50.0f);
}

// Crystals show as unused, set, or beyond the protect count
void ccHackMenu::Draw()
{
    EVENTAREA_INFO* info;
    int anm;

    info = worldman->GetEventAreaInfo();
    SetView(layer);
    anm = backAnm->AnimateForward();
    backAnm->Draw();
    if (anm) {
        backAnm->SetAnm(ccs, "ANM_xdhback1", 0);
        backAnm->SetFogSw(0);
    }

    if (crystal) {
        float p2;
        ccObj* obj;
        sceVu0FMATRIX m;
        int s;
        int i;
        int ix;

        crystalAnm->AnimateForward();

        p2 = -1.5707964f;
        p2 = p2 * select + selectCnt * p2 / 10.0f;
        if (p2 > 3.1415927f) {
            p2 = p2 - 3.1415927f - 3.1415927f;
        }
        else if (p2 < -3.1415927f) {
            p2 = 3.1415927f + (3.1415927f + p2);
        }

        obj = (ccObj*)crystalAnm->GetSubstAdrsF("OBJ_xdhroll", 0);
        sceVu0UnitMatrix(m);
        sceVu0RotMatrixZ(m, m, p2);
        sceVu0MulMatrix(obj->matrix, mat, m);
        obj->matCalcSW = 1;
        for (s = 0; s < 4; s++) {
            for (i = 0; i < 4; i++) {
                ix = s * 4 + i;
                if (i >= info->protect[s * 2 + 1]) {
                    obj = (ccObj*)crystalAnm->GetSubstAdrsF(hackCrystalOff[ix], 0);
                    obj->dispSW = 0;
                    obj = (ccObj*)crystalAnm->GetSubstAdrsF(hackCrystalOn[ix], 0);
                    obj->dispSW = 0;
                    obj = (ccObj*)crystalAnm->GetSubstAdrsF(hackCrystalOnF[ix], 0);
                    obj->dispSW = 0;
                }
                else if (i < setNum[s]) {
                    obj = (ccObj*)crystalAnm->GetSubstAdrsF(hackCrystalOff[ix], 0);
                    obj->dispSW = 0;
                    obj = (ccObj*)crystalAnm->GetSubstAdrsF(hackCrystalOn[ix], 0);
                    obj->dispSW = 3;
                    obj = (ccObj*)crystalAnm->GetSubstAdrsF(hackCrystalOnF[ix], 0);
                    obj->dispSW = 3;
                }
                else {
                    obj = (ccObj*)crystalAnm->GetSubstAdrsF(hackCrystalOff[ix], 0);
                    obj->dispSW = 3;
                    obj = (ccObj*)crystalAnm->GetSubstAdrsF(hackCrystalOn[ix], 0);
                    obj->dispSW = 0;
                    obj = (ccObj*)crystalAnm->GetSubstAdrsF(hackCrystalOnF[ix], 0);
                    obj->dispSW = 0;
                }
            }
        }

        crystalAnm->Draw();
    }

    if (frame) {
        frameAnm->AnimateForward();
        frameAnm->Draw();
    }

    if (complete) {
        compAnm->AnimateForward();
        compAnm->Draw();
    }

    switch (fontStatus) {
    case 0:
        fontAlpha = 0;
        break;
    case 1:
        fontAlpha += 16;
        if (fontAlpha >= 128) {
            fontAlpha = 128;
            fontStatus = 2;
        }
        break;
    case 2:
        fontAlpha = 128;
        break;
    case 3:
        fontAlpha -= 6;
        if (fontAlpha <= 0) {
            fontAlpha = 0;
            fontStatus = 0;
        }
        break;
    }

    if (fontAlpha) {
        {
            int c;
            int l;
            int i;
            int num0;
            int num1;
            int req;
            char str[4];

            font->SetType(2);
            for (c = 0; c < 2; c++) {
                for (l = 0; l < 13; l++) {
                    i = c * 13 + l;
                    num0 = saveData->GetItemNum(0, 15, i);
                    num1 = num0;
                    req = 0;
                    if (info->protect[1] && info->protect[0] == i) {
                        req = info->protect[1];
                        num1 = num0 - setNum[0];
                    }
                    else if (info->protect[3] && info->protect[2] == i) {
                        req = info->protect[3];
                        num1 = num0 - setNum[1];
                    }
                    else if (info->protect[5] && info->protect[4] == i) {
                        req = info->protect[5];
                        num1 = num0 - setNum[2];
                    }
                    else if (info->protect[7] && info->protect[6] == i) {
                        req = info->protect[7];
                        num1 = num0 - setNum[3];
                    }

                    if (req) {
                        if (req <= num0) {
                            font->SetColor(22);
                        }
                        else {
                            font->SetColor(18);
                        }
                    }
                    else {
                        font->SetColor(17);
                    }

                    font->SetAlpha(fontAlpha);
                    font->ccSprite::SetPos(365.0f + 61.0f * c, 58.0f + 21.4f * l);
                    str[0] = c * 13 + 'A' + l;
                    str[1] = ' ';
                    str[2] = 0;
                    font->MakePacketStr((char*)str, 0);
                    font->MakeNum(0, 2, num1);
                }
            }
        }

        {
            int sn;
            int alpha;
            int sc;
            int n;

            sn = select;
            alpha = fontAlpha - (fontAlpha >> 3);
            if (selectCnt) {
                sc = selectCnt;
                if (sc < 0) {
                    sc = -sc;
                }

                if (sc < 5) {
                    alpha = alpha * (5 - sc) / 5;
                }
                else {
                    alpha = alpha * (sc - 5) / 5;
                    sn = selectOld;
                }
            }

            hackMask->SetColor(7);
            hackMask->SetAlpha(alpha);
            n = info->protect[sn * 2 + 1];
            if (n > 0) {
                n -= setNum[sn];
                hackMask->SetPos(180.0f, 272.0f);
                hackMask->MakePacket(n / 10 + 26, 1);
                hackMask->MakePacket(n % 10 + 26, 1);
                hackMask->SetPos(116.0f, 272.0f);
                hackMask->MakePacket(info->protect[sn * 2], 1);
            }
        }

        hackMask->SendPacket();
    }
}

// Returns the pressed button; confirm needs every count to match
int ccHackMenu::Select()
{
    int ret;
    EVENTAREA_INFO* info;
    int num0;
    int num1;

    ret = 0;
    if (!eventMng->CheckOperate(15, 0)) {
        return 0;
    }

    info = worldman->GetEventAreaInfo();
    if (selectCnt == 0) {
        if (ccSys->pad[0].push & saveData->assignPADok) {
            if (info->protect[1] == setNum[0] && info->protect[3] == setNum[1] && info->protect[5] == setNum[2] && info->protect[7] == setNum[3]) {
                ret = saveData->assignPADok;
#ifdef VERSION_JP
                ccSeOn(212);
#else
                ccSeOn(222);
#endif
            }
            else {
#ifdef VERSION_JP
                ccSeOn(210);
#else
                ccSeOn(220);
#endif
            }
        }
        else if (ccSys->pad[0].push & saveData->assignPADcancel) {
            ret = saveData->assignPADcancel;
        }
        else if (ccSys->pad[0].repeat & 0x8000) {
#ifdef VERSION_JP
            ccSeOn(211);
#else
            ccSeOn(221);
#endif
            selectOld = select;
            select++;
            if (select > 3) {
                select = 0;
            }

            selectCnt = -10;
        }
        else if (ccSys->pad[0].repeat & 0x2000) {
#ifdef VERSION_JP
            ccSeOn(211);
#else
            ccSeOn(221);
#endif
            selectOld = select;
            select--;
            if (select < 0) {
                select = 3;
            }

            selectCnt = 10;
        }
        else if (ccSys->pad[0].repeat & 0x1000) {
#if defined(VERSION_KR) || defined(VERSION_PAL)
            num0 = saveData->GetItemNum(0, 15, info->protect[select * 2]);
            num0 -= setNum[select];
#else
            num0 = saveData->GetItemNum(0, 15, info->protect[select * 2]) - setNum[select];
#endif
            if (num0 > 0) {
                setNum[select]++;
                if (setNum[select] > info->protect[select * 2 + 1]) {
                    setNum[select] = info->protect[select * 2 + 1];
#ifdef VERSION_JP
                    ccSeOn(210);
#else
                    ccSeOn(220);
#endif
                }
                else {
#ifdef VERSION_JP
                    ccSeOn(209);
#else
                    ccSeOn(219);
#endif
                }
            }
        }
        else if (ccSys->pad[0].repeat & 0x4000) {
            setNum[select]--;
            if (setNum[select] < 0) {
                setNum[select] = 0;
#ifdef VERSION_JP
                ccSeOn(210);
#else
                ccSeOn(220);
#endif
            }
            else {
#ifdef VERSION_JP
                ccSeOn(209);
#else
                ccSeOn(219);
#endif
            }
        }
    }
    else if (selectCnt > 0) {
        selectCnt--;
    }
    else {
        selectCnt++;
    }

    return ret;
}

// GtHackMenu: a cleared gate uses the virus cores and breaks the protect
static inline void SetSetupMode(ccGame* g, int mode)
{
    g->setupMode = mode;
}

#ifdef VERSION_US
#pragma stale_hascall(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1)
#endif
void ccMenuCtrl::GtHackMenu()
{
    int i;
    EVENTAREA_INFO* info;

    switch (proccess) {
    case 0:
        menuStatus = 3;
        exceptionDisp = 0;
        waitCount = 30;
        temp[4] = 0;
        proccess = proccess + 1;
        ccSndGateHack(0);
        break;
    case 1:
        waitCount++;
        if (waitCount < 25) {
#ifdef VERSION_PAL
            char* str0 = ccKanjiStrSeparate(gtHackInfo, 0);
            char* str1 = ccKanjiStrSeparate(gtHackInfo, 1);
            char* str2 = ccKanjiStrSeparate(gtHackInfo, 2);
            char* str3 = ccKanjiStrSeparate(gtHackInfo, 3);
            ClearEmptyLine(str0);
            ClearEmptyLine(str1);
            ClearEmptyLine(str2);
            ClearEmptyLine(str3);
            ccMsg->DispInfo(str0, str1, str2, str3);
#else
            DispInfo2(ccKanjiStrSeparate(gtHackInfo, 0), ccKanjiStrSeparate(gtHackInfo, 1));
#endif
        }
        else if (waitCount > 30) {
            waitCount = 0;
            menuFade->EntryFlash2(2, 8, 0x1C4040FF, 0.0f, 0.0f, LAYER_W, 448.0f);
            ccSeOn(20);
            temp[4]++;
        }
        if (temp[4] > 3) {
            bgStatus = 3;
#ifdef VERSION_JP
            ccWakeAllThread();
            Disp();
            ccBreathThread(1);
            StillOff();
#endif

            proccess++;
        }
        break;
    case 2: {
        info = worldman->GetEventAreaInfo();

        tscb = ccStartThread(ccThGtHackMenu, 0x22, 0x800);
        SetThreadParam(tscb, 0, 1);

        fade = -1;
        waitCount = 0;
        for (;;) {
#ifdef VERSION_US
            if (waitCount > 25 && waitCount < 60) {
                if (waitCount % 6 == 0) {
                    int r = rand() % 4 + 3;
                    menuNoiz->SetNoiz(r, r, r);
#pragma stale_hascall(0, 0, 0, 0, 0, 0, 0, 1)
                }
            }
#else
            if (waitCount > 25 && waitCount < 60 && waitCount % 6 == 0) {
                int r = rand() % 4 + 3;

                menuNoiz->SetNoiz(r, r, r);
            }
#endif
            if (waitCount == 45) {
                fade = menuFade->EntryFade(20, 0, 0x80000000, 0.0f, 0.0f, LAYER_W, 448.0f);
            }

#ifdef VERSION_US
            if (fade >= 0) {
                if (!menuFade->CheckFade(fade)) {
                    break;
                }
            }
#else
            if (fade >= 0 && !menuFade->CheckFade(fade)) {
                break;
            }
#endif

            waitCount++;
            Disp();
            ccBreathThread(1);
        }
        int bgcol;
        ccStream* ccs;
        ccHackMenu* hm;
        int d;
        ccChat->CloseChat();
        menuNoiz->SetNoiz(0, 0, 0);

#ifdef VERSION_JP
        ccSleepAllThread();
#else
        StillOff();
#endif

        bgcol = ccSys->bgColor;
        ccSys->SetClearColor(0);
        ccBreathThread(2);
        menuFade->DeleteFade(fade);
        for (;;) {
#ifdef VERSION_US
#pragma stale_hascall(0, 0, 0, 0, 0, 0, 1, 1)
#endif
            if (!tscb->param[0]) {
                ccDeleteThread(tscb);
                break;
            }
            ccBreathThread(1);
        }

#ifdef VERSION_PAL
        menuFade->EntryFlash(10, 0x50E0C000, 0.0f, 0.0f, LAYER_W, 448.0f);
        ccs = ccStream::GetCCSAdrs("xdhhack" LANGUAGE_SUFFIX);
#else
        menuFade->EntryFlash(10, 0x50E0C000, 0.0f, 0.0f, LAYER_W, 448.0f);

        ccs = ccStream::GetCCSAdrs("xdhhack");
#endif

        hm = new ccHackMenu(ccs);

        for (i = 0; i < 55; i++) {
            hm->Draw();
            Disp();
            ccBreathThread(1);
        }

        menuFade->EntryFlash(10, 0x50E0C000, 0.0f, 0.0f, LAYER_W, 448.0f);
        hm->crystal = 1;

        for (i = 0; i < 60; i++) {
            hm->Draw();
            Disp();
            ccBreathThread(1);
        }

        menuFade->EntryFlash(10, 0x50E0C000, 0.0f, 0.0f, LAYER_W, 448.0f);
        hm->frame = 1;
        hm->fontStatus = 1;

        menuStatus = 1;
        exceptionDisp = 1;
        for (;;) {
            d = hm->Select();
            if (d) {
                break;
            }
            hm->Draw();
            Disp();
            ccBreathThread(1);
        }

        if (d != saveData->assignPADcancel) {
            hm->complete = 1;
            for (i = 0; i < 90; i++) {
                hm->Draw();
                Disp();
                ccBreathThread(1);
            }
        }

        fade = menuFade->EntryFade(20, 0, 0x80000000, 0.0f, 0.0f, LAYER_W, 448.0f);
        menuStatus = 3;

        hm->CloseFrame();
        for (;;) {
            if (!menuFade->CheckFade(fade)) {
                break;
            }
            hm->Draw();
            Disp();
            ccBreathThread(1);
        }

        ccBreathThread(2);
        menuFade->DeleteFade(fade);
        delete hm;
        ccBreathThread(2);
        ccFileListDeleteOne(&flGtHackMenu);

        if (d == saveData->assignPADcancel) {
            ccSndGateHack(1);
            ccSys->SetClearColor(bgcol & 0xFFFFFF);
            fade = menuFade->EntryFade(20, 0x80000000, 0, 0.0f, 0.0f, LAYER_W, 448.0f);

            ccWakeAllThread();

            waitCount = 0;
            for (;;) {
                if (waitCount % 6 == 0) {
                    int r = rand() % 4 + 3;
                    menuNoiz->SetNoiz(r, r, r);
                }
                if (waitCount >= 40) {
                    break;
                }
                waitCount++;
                Disp();
                ccBreathThread(1);
            }

            menuNoiz->SetNoiz(0, 0, 0);
            menuFade->DeleteFade(fade);
            ccSndGateHack(2);

            Disp();
            ccBreathThread(1);
            Disp();
            ccBreathThread(1);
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
            return;
        }
        if (info->protect[1]) {
            saveData->DelItem(0, 15, info->protect[0], info->protect[1]);
        }
        if (info->protect[3]) {
            saveData->DelItem(0, 15, info->protect[2], info->protect[3]);
        }
        if (info->protect[5]) {
            saveData->DelItem(0, 15, info->protect[4], info->protect[5]);
        }
        if (info->protect[7]) {
            saveData->DelItem(0, 15, info->protect[6], info->protect[7]);
        }

        BreakProtect(saveData, info->code);

        ccSpcManager.DeleteNoPartyMember();
        SetSetupMode(game, 1);

        ccSetGtHack();
#ifndef VERSION_JP
        ccSndGateHack(2);
#endif

        AddAreaCount(saveData);
        worldman->SetGenerateCode(temp[0], temp[1], temp[2]);
#ifdef VERSION_JP
        ccSndGateHack(2);
#endif
        break;
    }
    }
}

static void ccThGtHackMenu(ccTscb* tscb)
{
    tscb->mask |= 2;
    tscb->name = "GATE HACK";

    ccLoadFLAddOne(&flGtHackMenu);
    tscb->param[0] = 0;
    for (;;) {
        tscb->Breath(1);
    }
}

// Button legend only
void ccMenuCtrl::GtHackMenuDisp()
{
    float x;
    float y;

#ifdef VERSION_JP
    SetKanjiType(menuKanji, 1);
#elif defined(VERSION_KR)
    menuKanji->kt = 1;
#elif defined(VERSION_PAL)
    SetKanjiType(menuKanji, 0);
#else
    menuKanji->kt = 0;
#endif
    menuKanji->Extract(gtHackStr);
#if defined(VERSION_JP) || defined(VERSION_KR)
    menuKanji->SetClm(6, 0, 0, 1);
#else
    menuKanji->SetClm(12, 0, 0, 1);
#endif

    menuKanji->SetColor(7);
    menuKanji->SetAlpha(alpha);

#if defined(VERSION_JP) || defined(VERSION_KR)
    menuKanji->SetPos(66.0f, 400.0f);
    menuKanji->MakePacket(0, 1);
    menuKanji->SetPos(194.0f, 400.0f);
    menuKanji->MakePacket(1, 1);
    menuKanji->SetPos(304.0f, 400.0f);
    menuKanji->MakePacket(2, 1);
    menuKanji->SetPos(416.0f, 400.0f);
#else
    menuKanji->SetPos(68.0f, 402.0f);
    menuKanji->MakePacket(0, 1);
    menuKanji->SetPos(180.0f, 402.0f);
    menuKanji->MakePacket(1, 1);
    menuKanji->SetPos(314.0f, 402.0f);
    menuKanji->MakePacket(2, 1);
    menuKanji->SetPos(418.0f, 402.0f);
#endif
    menuKanji->MakePacket(3, 1);

#ifdef VERSION_JP
    SetKanjiType(menuKanji, 0);

    menuWindow->SetColor(7);
    menuWindow->SetAlpha(alpha);
#elif defined(VERSION_KR)
    menuKanji->kt = 0;
    menuWindow->SetColor(7);
    menuWindow->SetAlpha(alpha);
#endif

    menuWindow->SetType(2);

    menuWindow->SetColor(18);
    menuWindow->SetAlpha(alpha);

    menuWindow->SetPos(32.0f, 404.0f);
    menuWindow->MakePacket(20, 1);
    menuWindow->SetPos(50.0f, 404.0f);
    menuWindow->MakePacket(22, 1);

#if defined(VERSION_JP) || defined(VERSION_KR)
    menuWindow->SetPos(169.0f, 395.0f);
    menuWindow->MakePacket(21, 1);
    menuWindow->SetPos(169.0f, 413.0f);
#else
    menuWindow->SetPos(153.0f, 395.0f);
    menuWindow->MakePacket(21, 1);
    menuWindow->SetPos(153.0f, 413.0f);
#endif
    menuWindow->MakePacket(23, 1);

    menuWindow->SetColor(7);
    menuWindow->SetAlpha(alpha);

#if defined(VERSION_JP) || defined(VERSION_KR)
    menuWindow->SetPos(160.0f, 404.0f);
    menuWindow->MakePacket(20, 1);
    menuWindow->SetPos(178.0f, 404.0f);
#else
    menuWindow->SetPos(144.0f, 404.0f);
    menuWindow->MakePacket(20, 1);
    menuWindow->SetPos(162.0f, 404.0f);
#endif
    menuWindow->MakePacket(22, 1);

    menuWindow->SetPos(41.0f, 395.0f);
    menuWindow->MakePacket(21, 1);
    menuWindow->SetPos(41.0f, 413.0f);
    menuWindow->MakePacket(23, 1);

#if defined(VERSION_JP) || defined(VERSION_KR)
    menuWindow->SetPos(288.0f, 402.0f);
    menuWindow->MakePacket(16, 1);

    menuWindow->SetPos(400.0f, 402.0f);
#else
    menuWindow->SetPos(296.0f, 402.0f);
#endif
    menuWindow->MakePacket(19, 1);

#if defined(VERSION_US) || defined(VERSION_PAL)
    menuWindow->SetPos(400.0f, 402.0f);
    menuWindow->MakePacket(16, 1);
#endif
}

// Tutorial: only the seventh entry is accepted
void ccMenuCtrl::PersonalMenuT()
{
    ccMenuList* ml;
    ccEvMsgData* em;

    ml = &menuList[menu];
    if (saveData->parodyFlag) {
        em = evMsgTblM1p[2];
    }
    else {
        em = evMsgTblM1[2];
    }

    switch (proccess) {
    case 0:
        ExtractListNames(this);
        cmndTargetFix = 1;
        ccChangeCmndTarget(0);
        menuStatus = 0;
#if defined(VERSION_KR) || defined(VERSION_PAL)
        OpenEvMsg(EvMsgAt(em, 12), em[12].name, 2, 12);
#else
        OpenEvMsg(&em[12], em[12].name, 2, 12);
#endif
        proccess++;
        break;
    case 1:
        if (ccSys->pad[0].push & saveData->assignPADpersonal) {
            ccSeOn(16);
            bgStatus = 1;
            menuStatus = 1;
            if (!still) {
                ccSleepAllThread();
                StillOn();
            }

            reverseHead = 191;
            ccEvVoiceStop();
#if defined(VERSION_KR) || defined(VERSION_PAL)
            ChangeEvMsg(EvMsgAt(em, 13), em[13].name, 2, 13);
#else
            ChangeEvMsg(&em[13], em[13].name, 2, 13);
#endif
            proccess++;
        }
        break;
    case 2:
#ifdef VERSION_JP
        Select(0, 0);
#else
        Select(0, 0, 0);
#endif
        if (ccSys->pad[0].push & saveData->assignPADok) {
            if (ml->select == 6) {
                ccEvVoiceStop();
                ccSeOn(18);
                ccMsg->Close();
                ChangeMenu();
            }
            else {
                ccSeOn(20);
            }
        }
        break;
    }
}

// Tutorial: only the first entry is accepted
void ccMenuCtrl::PartyMenuT()
{
    ccMenuList* ml;
    ccEvMsgData* em;

    ml = &menuList[menu];
    if (saveData->parodyFlag) {
        em = evMsgTblM1p[2];
    }
    else {
        em = evMsgTblM1[2];
    }

    switch (proccess) {
    case 0:
        ExtractListNames(this);
        reverseHead = 6;
#if defined(VERSION_KR) || defined(VERSION_PAL)
        OpenEvMsg(EvMsgAt(em, 14), em[14].name, 2, 14);
#else
        OpenEvMsg(&em[14], em[14].name, 2, 14);
#endif
        waitCount = 0;
        proccess++;
        break;
    case 1:
        if (waitCount++ > 10) {
            proccess++;
        }
        break;
    case 2:
#ifdef VERSION_JP
        Select(0, 0);
#else
        Select(0, 0, 0);
#endif
        if (ccSys->pad[0].push & saveData->assignPADok) {
            if (ml->select == 0) {
                ccEvVoiceStop();
                ccSeOn(18);
                ccMsg->Close();
                ChangeMenu();
            }
            else {
                ccSeOn(20);
            }
        }
        break;
    }
}

// Tutorial: invites the first companion
void ccMenuCtrl::PartyInMenuT()
{
    ccMenuList* ml;
    ccEvMsgData* em;
    char str[145];
    ml = &menuList[menu];

    if (saveData->parodyFlag) {
        em = evMsgTblM1p[2];
    }
    else {
        em = evMsgTblM1[2];
    }

    switch (proccess) {
    case 0:
        ml->x = 9;
        ml->my = 1;
        ml->y = ml->my;
        ml->dy = 0;
        ml->index = 0;
        ml->select = ml->index;
        ml->disp = 7;
        menuStatus = 1;
        exceptionDisp = 1;
        waitCount = 0;
        faceNum = 2;

#if defined(VERSION_KR) || defined(VERSION_PAL)
        OpenEvMsg(EvMsgAt(em, 15), em[15].name, 2, 15);
#else
        OpenEvMsg(&em[15], em[15].name, 2, 15);
#endif

        proccess++;
        break;
    case 1:
        if (ccMsg->Check(1)) {
            if (waitCount++ > 1) {
                em = &em[waitCount + 15];
                ChangeEvMsg(em, em->name, 2, waitCount + 15);
                proccess++;
            }
            else {
                em = &em[waitCount + 15];
                ChangeEvMsg(em, em->name, 2, waitCount + 15);
            }
        }
        break;
    case 2:

        SelectScr(0, 0, 0);

        if (ccSys->pad[0].push & saveData->assignPADok) {
            ccEvVoiceStop();
            ccMsg->Close();
            ccSeOn(18);
            menuStatus = 3;
            panelStatus = 3;
            ml->index = ml->select;
            proccess++;
        }
        break;
    case 3:
        if (!menuStatus) {
            exceptionDisp = 0;
            proccess++;
        }
        break;
    case 4:
        menuStatus = 1;
        ml->disp = 11;
        ml->x = 6;
        ml->y = 2;
        ml->select = 0;
        reverseHead = 2;
        SetKanji(menuKanji, dialogDefault);

#ifdef VERSION_PAL
#if LANGUAGE == LANGUAGE_GERMAN
        sprintf(str, "%s zur Gruppe hinzufügen.", saveData->GetSpcParam(faceNum)->base.name);
#else
        strcpy(str, ccKanjiStrSeparate(partyInMenuInfo[0], 0));
        strcat(str, saveData->GetSpcParam(faceNum)->base.name);
        strcat(str, ccKanjiStrSeparate(partyInMenuInfo[0], 1));
#endif
#elif defined(VERSION_US)
        strcpy(str, ccKanjiStrSeparate(partyInMenuInfo[0], 0));
        strcat(str, saveData->GetSpcParam(faceNum)->base.name);
        strcat(str, ccKanjiStrSeparate(partyInMenuInfo[0], 1));
#else
        strcpy(str, saveData->GetSpcParam(faceNum)->base.name);
        strcat(str, ccKanjiStrSeparate(partyInMenuInfo[0], 0));
#endif

        ccMsg->OpenInfo(str, 0, 0, 0, -1, -1);
        menuWindow->InitCursol(1);
        menuWindowPr->InitCursol(1);
        proccess++;
        break;
    case 5:
#ifdef VERSION_JP
        Select(0, 0);
#else
        Select(0, 0, 0);
#endif

        if (ccSys->pad[0].push & saveData->assignPADok) {
            if (ml->select == 1) {
                ccSeOn(20);
            }
            else {
                ccMsg->Close();
                ccSeOn(18);
                menuStatus = 3;
                proccess = 10;
            }
        }
        break;
    case 10:

        if (!menuStatus) {
            ml->x = 9;
            OpenInfo2(ccKanjiStrSeparate(partyInMenuInfo[1], 0), ccKanjiStrSeparate(partyInMenuInfo[1], 1));
            waitCount = 0;

            tscb = ccStartThread(ccThPartyAdd, 0x22, 0x1000);
            if (tscb) {
                tscb->SetParam(0, 1);
                tscb->SetParam(1, faceNum);
            }
            proccess++;
        }
        break;
    case 11:
        if (tscb) {
            if (!tscb->param[0]) {
                ccDeleteThread(tscb);
                SetMenuFace(faceNum);
                proccess++;
            }
            if (waitCount < 30) {
                waitCount++;
            }
        }
        else {
            ccMsg->Close();
            CloseMenu();
        }
        break;
    case 12:
        if (waitCount == 30) {
            ccMsg->Close();
        }
        else if (waitCount > 40) {
#if defined(VERSION_KR) || defined(VERSION_PAL)
            OpenEvMsg(EvMsgAt(em, 19), em[19].name, 2, 19);
#else
            OpenEvMsg(&em[19], em[19].name, 2, 19);
#endif
            proccess++;
        }
        waitCount++;
        break;
    case 13:
        if (ccMsg->Check(1)) {
            bgStatus = 3;
            if (still == 1) {
                ccWakeAllThread();
                Disp();
                ccBreathThread(1);
                StillOff();
            }
            waitCount = 0;
            proccess++;
        }
        break;
    case 14:
        if (waitCount++ > 6) {
            waitCount = 0;
            panelStatus = 1;
            proccess++;
        }
        break;
    case 15:
        if (waitCount++ > 60) {
            waitCount = 0;
            panelStatus = 3;
            proccess++;
        }
        break;
    case 16:
        if (waitCount++ > 6) {
            CloseMenu();
        }
        break;
    }
}

void ccMenuCtrl::GateMenuT()
{
    ccMenuList* ml;
    ccEvMsgData* em;
    ccChar* cmnd;

    ml = &menuList[menu];
    if (saveData->parodyFlag) {
        em = evMsgTblM1p[2];
    }
    else {
        em = evMsgTblM1[2];
    }

    switch (proccess) {
    case 0:
        cmnd = ccCheckTargetTypeId(0x2000, 16);
        if (cmnd == 0) {
            CloseMenu();
            break;
        }

        cmndTargetFix = 1;
        ccChangeCmndTarget(cmnd);
        menuStatus = 0;
#if defined(VERSION_KR) || defined(VERSION_PAL)
        OpenEvMsg(EvMsgAt(em, 30), em[30].name, 2, 30);
#else
        OpenEvMsg(&em[30], em[30].name, 2, 30);
#endif
        proccess++;
        break;
    case 1:
        if (ccMsg->Check(1)) {
#if defined(VERSION_KR) || defined(VERSION_PAL)
            ChangeEvMsg(EvMsgAt(em, 31), em[31].name, 2, 31);
#else
            ChangeEvMsg(&em[31], em[31].name, 2, 31);
#endif
            proccess++;
        }
        break;
    case 2:
        if (ccSys->pad[0].push & saveData->assignPADok) {
            ccEvVoiceStop();
            ccSeOn(16);
            cmndTarget->EntryAffect(plw.pw, 11, 0, 0, 0);
#ifdef VERSION_US
#pragma stale_hascall(0, 0, 0, 1, 0, 1)
            menuFade->EntryFlash(8, 0x3040C0C0, 0.0f, 0.0f, 512.0f, 448.0f);
#else
            menuFade->EntryFlash(8, 0x3040C0C0, 0.0f, 0.0f, LAYER_W, 448.0f);
#endif
            menuStatus = 1;
            ExtractListNames(this);
            reverseHead |= 29;
            targetForbid = 0;
#if defined(VERSION_KR) || defined(VERSION_PAL)
            ChangeEvMsg(EvMsgAt(em, 32), em[32].name, 2, 32);
#else
            ChangeEvMsg(&em[32], em[32].name, 2, 32);
#endif
            proccess++;
        }
        break;
    case 3:
        if (ccMsg->Check(1)) {
#if defined(VERSION_KR) || defined(VERSION_PAL)
            ChangeEvMsg(EvMsgAt(em, 33), em[33].name, 2, 33);
#else
            ChangeEvMsg(&em[33], em[33].name, 2, 33);
#endif
            proccess++;
        }
        break;
    case 4:
#ifdef VERSION_JP
        Select(0, 0);
#else
        Select(0, 0, 0);
#endif
        if (ccSys->pad[0].push & saveData->assignPADok) {
            if (ml->select == 1) {
                ccEvVoiceStop();
                ccSeOn(18);
                ccChangeCmndTarget(0);
                if (!still) {
                    ccSleepAllThread();
                    StillOn();
                }

                ccMsg->Close();
                ChangeMenu();
            }
            else {
                ccSeOn(20);
            }
        }
        break;
    }
}

// Tutorial: only the first word of each list is accepted
void ccMenuCtrl::GtNewMenuT()
{
    ccMenuList* ml;
    ccEvMsgData* em;
    int i;

    ml = &menuList[menu];
    if (saveData->parodyFlag) {
        em = evMsgTblM1p[2];
    }
    else {
        em = evMsgTblM1[2];
    }

    switch (proccess) {
    case 0:
        ml->disp = 4;
        exceptionDisp = 0;
        menuStatus = 0;
        bgStatus = 1;
        temp[0] = 0;
        temp[1] = 0;
        temp[2] = 0;
        temp[3] = 0;
        temp[4] = 0;
        temp[5] = 0;
        menuStatus = 1;
        exceptionDisp = 1;
        ml->select = 0;
        ml->index = 0;
        ml->y = 8;
        ml->dy = temp[3];
        ml->my = 0;
        for (i = 0; i < 480; i++) {
#ifdef VERSION_US
            if (CheckWord(saveData, i)) {
                if (worldman->GetWordParamPart(i) == 0) {
                    if (worldman->GetWordParamPtr(i)) {
                        ml->my++;
                    }
                }
            }
#else
            if (CheckWord(saveData, i) && worldman->GetWordParamPart(i) == 0 && worldman->GetWordParamPtr(i)) {
                ml->my++;
            }
#endif
        }

        reverseHead = 0xFE;
        waitCount = 0;
#if defined(VERSION_JP) || defined(VERSION_KR)
        OpenInfo2(ccKanjiStrSeparate(em[35].str, 0), ccKanjiStrSeparate(em[35].str, 1));
#else
        OpenInfo3(ccKanjiStrSeparate(em[35].str, 0), ccKanjiStrSeparate(em[35].str, 1), ccKanjiStrSeparate(em[35].str, 2), -1, -1);
#endif
        ccMsg->SetDispPos(39.0f, 444.0f);
        ccEvVoiceRequest(2, 35);
        proccess++;
        break;
    case 1:
        if (ccMsg->Check(0)) {
            if (waitCount++ > 3) {
                proccess++;
            }
            else {
                em += waitCount + 35;
#if defined(VERSION_JP) || defined(VERSION_KR)
                ChangeInfo2(ccKanjiStrSeparate(em->str, 0), ccKanjiStrSeparate(em->str, 1));
#else
                ChangeInfo3(ccKanjiStrSeparate(em->str, 0), ccKanjiStrSeparate(em->str, 1), ccKanjiStrSeparate(em->str, 2));
#endif
                ccMsg->SetDispPos(39.0f, 444.0f);
                ccEvVoiceRequest(2, waitCount + 35);
            }
        }
        break;
    case 2:
#if defined(VERSION_JP) || defined(VERSION_KR)
        ChangeInfo2(ccKanjiStrSeparate(em[40].str, 0), ccKanjiStrSeparate(em[40].str, 1));
#else
        ChangeInfo3(ccKanjiStrSeparate(em[40].str, 0), ccKanjiStrSeparate(em[40].str, 1), ccKanjiStrSeparate(em[40].str, 2));
#endif
        ccMsg->SetDispPos(39.0f, 444.0f);
        ccEvVoiceRequest(2, 40);
        ml->my = 0;
        for (i = 0; i < 480; i++) {
            if (CheckWord(saveData, i)) {
#ifdef VERSION_US
                if (ml->index == worldman->GetWordParamPart(i)) {
                    if (worldman->GetWordParamPtr(i)) {
                        if (temp[ml->index] == i) {
                            ml->select = ml->my;
                        }

                        ml->my++;
                    }
                }
#else
                if (ml->index == worldman->GetWordParamPart(i) && worldman->GetWordParamPtr(i)) {
                    if (temp[ml->index] == i) {
                        ml->select = ml->my;
                    }

                    ml->my++;
                }
#endif
            }
        }

        proccess++;
        break;
    case 3:
        SelectScr(0, 0, 0);
        if (ccSys->pad[0].push & saveData->assignPADok) {
            if (ml->select == 0) {
                int my;

                ccEvVoiceStop();
                ccSeOn(18);
                my = 0;
                for (i = 0; i < 480; i++) {
#ifdef VERSION_US
                    if (CheckWord(saveData, i)) {
                        if (ml->index == worldman->GetWordParamPart(i)) {
                            if (worldman->GetWordParamPtr(i)) {
                                if (my == ml->select) {
                                    temp[ml->index] = i;
                                    temp[ml->index + 3] = ml->dy;
                                    break;
                                }

                                my++;
                            }
                        }
                    }
#else
                    if (CheckWord(saveData, i) && ml->index == worldman->GetWordParamPart(i) && worldman->GetWordParamPtr(i)) {
                        if (my == ml->select) {
                            temp[ml->index] = i;
                            temp[ml->index + 3] = ml->dy;
                            break;
                        }

                        my++;
                    }
#endif
                }

                proccess++;
            }
            else {
                ccSeOn(20);
            }
        }

        if (ml->dy == 0) {
            reverseHead = 0xFE;
        }
        else {
            reverseHead = 0xFF;
        }
        break;
    case 4:
#if defined(VERSION_JP) || defined(VERSION_KR)
        ChangeInfo2(ccKanjiStrSeparate(em[41].str, 0), ccKanjiStrSeparate(em[41].str, 1));
#else
        ChangeInfo3(ccKanjiStrSeparate(em[41].str, 0), ccKanjiStrSeparate(em[41].str, 1), ccKanjiStrSeparate(em[41].str, 2));
#endif
        ccMsg->SetDispPos(39.0f, 444.0f);
        ccEvVoiceRequest(2, 41);
        exceptionDisp = 2;
        ml->index = 1;
        ml->y = 8;
        ml->dy = temp[4];
        ml->my = 0;
        ml->select = 0;
        reverseHead = 0xFE;
        for (i = 0; i < 480; i++) {
            if (CheckWord(saveData, i)) {
                if (ml->index == worldman->GetWordParamPart(i) && worldman->GetWordParamPtr(i)) {
                    if (temp[ml->index] == i) {
                        ml->select = ml->my;
                    }

                    ml->my++;
                }
            }
        }

        proccess++;
        break;
    case 5:
        SelectScr(0, 0, 0);
        if (ccSys->pad[0].push & saveData->assignPADok) {
            if (ml->select == 0) {
                int my;

                ccEvVoiceStop();
                ccSeOn(18);
                my = 0;
                for (i = 0; i < 480; i++) {
#ifdef VERSION_US
                    if (CheckWord(saveData, i)) {
                        if (ml->index == worldman->GetWordParamPart(i)) {
                            if (worldman->GetWordParamPtr(i)) {
                                if (my == ml->select) {
                                    temp[ml->index] = i;
                                    temp[ml->index + 3] = ml->dy;
                                    break;
                                }

                                my++;
                            }
                        }
                    }
#else
                    if (CheckWord(saveData, i) && ml->index == worldman->GetWordParamPart(i) && worldman->GetWordParamPtr(i)) {
                        if (my == ml->select) {
                            temp[ml->index] = i;
                            temp[ml->index + 3] = ml->dy;
                            break;
                        }

                        my++;
                    }
#endif
                }

                proccess++;
            }
            else {
                ccSeOn(20);
            }
        }

        if (ml->dy == 0) {
            reverseHead = 0xFE;
        }
        else {
            reverseHead = 0xFF;
        }
        break;
    case 6:
#if defined(VERSION_JP) || defined(VERSION_KR)
        ChangeInfo2(ccKanjiStrSeparate(em[42].str, 0), ccKanjiStrSeparate(em[42].str, 1));
#else
        ChangeInfo3(ccKanjiStrSeparate(em[42].str, 0), ccKanjiStrSeparate(em[42].str, 1), ccKanjiStrSeparate(em[42].str, 2));
#endif
        ccMsg->SetDispPos(39.0f, 444.0f);
        ccEvVoiceRequest(2, 42);
        exceptionDisp = 3;
        ml->index = 2;
        ml->y = 8;
        ml->dy = temp[5];
        ml->my = 0;
        ml->select = 0;
        reverseHead = 0xFE;
        for (i = 0; i < 480; i++) {
            if (CheckWord(saveData, i)) {
                if (ml->index == worldman->GetWordParamPart(i) && worldman->GetWordParamPtr(i)) {
                    if (temp[ml->index] == i) {
                        ml->select = ml->my;
                    }

                    ml->my++;
                }
            }
        }

        proccess++;
        break;
    case 7:
        SelectScr(0, 0, 0);
        if (ccSys->pad[0].push & saveData->assignPADok) {
            if (ml->select == 0) {
                int my;

                ccEvVoiceStop();
                ccSeOn(18);
                my = 0;
                for (i = 0; i < 480; i++) {
#ifdef VERSION_US
                    if (CheckWord(saveData, i)) {
                        if (ml->index == worldman->GetWordParamPart(i)) {
                            if (worldman->GetWordParamPtr(i)) {
                                if (my == ml->select) {
                                    temp[ml->index] = i;
                                    temp[ml->index + 3] = ml->dy;
                                    break;
                                }

                                my++;
                            }
                        }
                    }
#else
                    if (CheckWord(saveData, i) && ml->index == worldman->GetWordParamPart(i) && worldman->GetWordParamPtr(i)) {
                        if (my == ml->select) {
                            temp[ml->index] = i;
                            temp[ml->index + 3] = ml->dy;
                            break;
                        }

                        my++;
                    }
#endif
                }

                proccess++;
            }
            else {
                ccSeOn(20);
            }
        }

        if (ml->dy == 0) {
            reverseHead = 0xFE;
        }
        else {
            reverseHead = 0xFF;
        }
        break;
    case 8:
        exceptionDisp = 4;
        ml->y = 2;
        ml->select = 0;
        reverseHead = 2;
        worldman->SimGenerateCode(temp[0], temp[1], temp[2]);
        waitCount = 0;
#if defined(VERSION_JP) || defined(VERSION_KR)
        ChangeInfo2(ccKanjiStrSeparate(em[43].str, 0), ccKanjiStrSeparate(em[43].str, 1));
#else
        ChangeInfo3(ccKanjiStrSeparate(em[43].str, 0), ccKanjiStrSeparate(em[43].str, 1), ccKanjiStrSeparate(em[43].str, 2));
#endif
        ccMsg->SetDispPos(39.0f, 444.0f);
        ccEvVoiceRequest(2, 43);
        proccess++;
        break;
    case 9:
        if (ccMsg->Check(0)) {
            if (waitCount++ > 11) {
                proccess++;
            }
            else {
                em += waitCount + 43;
#if defined(VERSION_JP) || defined(VERSION_KR)
                ChangeInfo2(ccKanjiStrSeparate(em->str, 0), ccKanjiStrSeparate(em->str, 1));
#else
                ChangeInfo3(ccKanjiStrSeparate(em->str, 0), ccKanjiStrSeparate(em->str, 1), ccKanjiStrSeparate(em->str, 2));
#endif
                ccMsg->SetDispPos(39.0f, 444.0f);
                ccEvVoiceRequest(2, waitCount + 43);
            }
        }
        break;
    case 10:
#if defined(VERSION_JP) || defined(VERSION_KR)
        ChangeInfo2(ccKanjiStrSeparate(em[56].str, 0), ccKanjiStrSeparate(em[56].str, 1));
#else
        ChangeInfo3(ccKanjiStrSeparate(em[56].str, 0), ccKanjiStrSeparate(em[56].str, 1), ccKanjiStrSeparate(em[56].str, 2));
#endif
        ccMsg->SetDispPos(39.0f, 444.0f);
        ccEvVoiceRequest(2, 56);
        waitCount = 0;
        proccess++;
        break;
    case 11:
        if (waitCount++ > 10) {
            proccess++;
        }
        break;
    case 12:
#ifdef VERSION_JP
        Select(0, 0);
#else
        Select(0, 0, 0);
#endif
        if (ccSys->pad[0].push & saveData->assignPADok) {
            if (ml->select == 0) {
                ccEvVoiceStop();
                ccSeOn(18);
                proccess++;
            }
            else {
                ccSeOn(20);
            }
        }
        break;
    case 13:
        ccMsg->Close();
        worldman->SimGenerateCode(temp[0], temp[1], temp[2]);
        waitCount = 0;
        menuStatus = 3;
        bgStatus = 3;
        ccWakeAllThread();
        Disp();
        ccBreathThread(1);
        StillOff();
        proccess++;
        break;
    case 14:
        waitCount++;
        for (i = 0; i < 3; i++) {
            if (waitCount == i * 30 + 5) {
                ccSpcChar* spc = (ccSpcChar*)ccPartyManager.memberChar[i];

                if (spc) {
                    spc->TransferOut();
                }
            }
        }

        if (waitCount++ > 210) {
            CloseMenu();
            panelStatus = 3;
        }
        break;
    }
}

// Tutorial skill lesson: only the first entry is accepted
void ccMenuCtrl::PersonalMenuTS()
{
    ccMenuList* ml;
    ccEvMsgData* em;

    ml = &menuList[menu];
    if (saveData->parodyFlag) {
        em = evMsgTblM1p[3];
    }
    else {
        em = evMsgTblM1[3];
    }

    switch (proccess) {
    case 0:
        ExtractListNames(this);
        cmndTargetFix = 1;
        ccChangeCmndTarget(0);
        menuStatus = 0;
#ifdef VERSION_JP
        reverseHead = 126;
        OpenEvMsg(&em[34], em[34].name, 3, 34);
#elif defined(VERSION_US)
        reverseHead = 254;
        OpenEvMsg(&em[34], em[34].name, 3, 34);
#else
        reverseHead = 254;
        OpenEvMsg(EvMsgAt(em, 34), em[34].name, 3, 34);
#endif
        proccess++;
        break;
    case 1:
        if (ccSys->pad[0].push & saveData->assignPADpersonal) {
            ccSeOn(16);
            bgStatus = 1;
            menuStatus = 1;
            if (!still) {
                ccSleepAllThread();
                StillOn();
            }

            proccess++;
        }
        break;
    case 2:
#ifdef VERSION_JP
        Select(0, 0);
#else
        Select(0, 0, 0);
#endif
        if (ccSys->pad[0].push & saveData->assignPADok) {
            if (ml->select == 0) {
                ccEvVoiceStop();
                ccSeOn(18);
                ccMsg->Close();
                ChangeMenu();
            }
            else {
                ccSeOn(20);
            }
        }
        break;
    }
}

// Tutorial: only the third page's first skill is accepted
void ccMenuCtrl::SkillMenuT()
{
    ccMenuList* ml;
    short sl[20];
    ccEvMsgData* em;
    int x;

    ml = &menuList[menu];
    if (saveData->parodyFlag) {
        em = evMsgTblM1p[3];
    }
    else {
        em = evMsgTblM1[3];
    }

    switch (proccess) {
    case 0:
        cmndTargetFix = 1;
        ccChangeCmndTarget(0);
        exceptionDisp = 1;
        ml->pageNum = 5;
        ml->select = 0;
        ml->page = 0;
        bgStatus = 1;
#if defined(VERSION_KR) || defined(VERSION_PAL)
        OpenEvMsg(EvMsgAt(em, 35), em[35].name, 3, 35);
#else
        OpenEvMsg(&em[35], em[35].name, 3, 35);
#endif
        waitCount = 0;
        proccess++;
        break;
    case 1:
        if (waitCount++ > 10) {
            proccess++;
        }
        break;
    case 2:
        x = ml->page;
        SelectScr(ml->pageNum, 0, 0);
        if (x != ml->page) {
            kanjiAlpha = -24;
        }

        SetSkillList(0, ml->page, sl, 1);
        if (ccSys->pad[0].push & saveData->assignPADok) {
            if (ml->page == 2 && ml->select == 0) {
                ccEvVoiceStop();
                ccSeOn(18);
                ccMsg->Close();
#ifdef VERSION_JP
                ChangeMenu(80);
#else
                ChangeMenu(82);
#endif
            }
            else {
                ccSeOn(20);
            }
        }
        break;
    }
}

void ccMenuCtrl::TargetMenuT()
{
    ccMenuList* ml;
    ccMenuList* mlPrev;
    char str[177];
    ccChar* cmnd;
    ccChar* cmndList[8];
    ccEvMsgData* em;
    int i;

    ml = &menuList[menu];
    // Unused
    mlPrev = &menuList[ml->prev];
    str[0] = 0;
    if (saveData->parodyFlag) {
        em = evMsgTblM1p[3];
    }
    else {
        em = evMsgTblM1[3];
    }

    ml->y = 0;
    for (i = 0; i < 3; i++) {
        cmnd = ccPartyManager.GetMemberChar(i);
        if (cmnd) {
            ccKanjiStrcat(str, CharName(cmnd), MENU_TEXT_COLUMNS);
            cmndList[ml->y] = cmnd;
            ml->y++;
        }
    }

    menuKanji->Extract(str);
    switch (proccess) {
    case 0:
        bgStatus = 3;
        ml->disp = 6;
        ml->select = 0;
        cmndTargetFix = 1;
        ccChangeCmndTarget(cmndList[ml->select]);
        targetForbid = 0;
#if defined(VERSION_KR) || defined(VERSION_PAL)
        OpenEvMsg(EvMsgAt(em, 36), em[36].name, 3, 36);
#else
        OpenEvMsg(&em[36], em[36].name, 3, 36);
#endif
        menuWindow->InitCursol(1);
        menuWindowPr->InitCursol(1);
        waitCount = 0;
        proccess++;
        break;
    case 1:
        if (waitCount++ > 10) {
            proccess++;
        }
        break;
    case 2:
#ifdef VERSION_JP
        Select(0, 0);
#else
        Select(0, 0, 0);
#endif
        cmndTargetFix = 1;
        ccChangeCmndTarget(cmndList[ml->select]);
        if (ccSys->pad[0].push & saveData->assignPADok) {
            ccEvVoiceStop();
            ccMsg->Close();
            proccess++;
        }
        break;
    case 3:
        ccSkillRequest(plw.pw, cmndTarget, 150);
        CloseMenu();
        panelStatus = 3;
        break;
    }
}

// Tutorial: order "First Aid!" from the party commands
void ccMenuCtrl::ChatMenuT()
{
    ccMenuList* ml;
    int i;
    ccEvMsgData* em;
    ccChar* cmnd;
    int x;

    ml = &menuList[menu];
    if (saveData->parodyFlag) {
        em = evMsgTblM1p[3];
    }
    else {
        em = evMsgTblM1[3];
    }

    switch (proccess) {
    case 0:
#if defined(VERSION_KR) || defined(VERSION_PAL)
        OpenEvMsg(EvMsgAt(em, 45), em[45].name, 3, 45);
#else
        OpenEvMsg(&em[45], em[45].name, 3, 45);
#endif
        proccess++;
        break;
    case 1:
        if (ccSys->pad[0].push & saveData->assignPADchat) {
            ccEvVoiceStop();
            ccSeOn(16);
            if (!still) {
                ccSleepAllThread();
                StillOn();
            }

            cmndTargetFix = 1;
            targetForbid = 0;
            ccChangeCmndTarget(0);
            bgStatus = 1;
            menuStatus = 1;
            ml->disp = 9;
            ml->select = 0;
            ml->page = 0;
            ml->pageNum = 3;
            ml->x = 12;
#ifdef VERSION_JP
            ml->y = 8;
            ml->my = 8;
#else
            ml->y = 7;
            ml->my = 7;
#endif
            exceptionDisp = 2;
            reverseHead = 0xFFD;
#if defined(VERSION_KR) || defined(VERSION_PAL)
            ChangeEvMsg(EvMsgAt(em, 46), em[46].name, 3, 46);
#else
            ChangeEvMsg(&em[46], em[46].name, 3, 46);
#endif
            waitCount = 0;
            proccess++;
        }
        break;
    case 2:
        if (waitCount++ > 10) {
            proccess = 20;
        }
        break;
    case 20:
        x = ml->page;
        SelectScr(3, 0, 0);
        if (x != ml->page) {
            kanjiAlpha = -24;
        }

        switch (ml->page) {
        case 0:
            reverseHead = 0xFFD;
#ifdef VERSION_JP
            ml->my = 8;
#else
            ml->my = 7;
#endif
            break;
        case 1:
            reverseHead = 0xFFF;
            ml->my = 4;
            if (ml->select >= ml->my) {
                ml->select = ml->my - 1;
            }
            break;
        case 2:
            reverseHead = 0xFFF;
            if (ccPartyManager.num < 3) {
                ml->my = 1;
            }
            else {
                ml->my = 2;
            }

            if (ml->select >= ml->my) {
                ml->select = ml->my - 1;
            }
            break;
        }

        if (ccSys->pad[0].push & saveData->assignPADok) {
            if (ml->page == 0 && ml->select == 1) {
                ccEvVoiceStop();
                ccSeOn(18);
                cmnd = ccPartyManager.GetMemberChar(1);
                ((ccSpcChar*)cmnd)->ai->manualSW = 0;
                ccChat->OpenChat(plw.pw, ccKanjiStrSeparate(chatMenuStr, ml->select));
                ccChangeCmndTarget(0);
                ccMsg->Close();
                menuStatus = 3;
                bgStatus = 3;
                panelStatus = 3;
                if (still == 1) {
                    ccWakeAllThread();
                    Disp();
                    ccBreathThread(1);
                    StillOff();
                }

                for (i = 0; i < 4; i++) {
                    Disp();
                    ccBreathThread(1);
                }

#ifdef VERSION_JP
                ((ccSpcChar*)cmnd)->RequestChatCmd(5, plw.pw, 154);
#else
                ((ccSpcChar*)cmnd)->RequestChatCmd(5, plw.pw, 155);
#endif
                waitCount = 0;
                proccess++;
            }
            else {
                ccSeOn(20);
            }
        }
        break;
    case 21:
        if (waitCount++ > 10) {
            cmnd = ccPartyManager.GetMemberChar(1);
            ((ccSpcChar*)cmnd)->ManualModeAI(1);
            ((ccSpcChar*)cmnd)->ai->SetRemoteCmd(0);
            CloseMenu();
            panelStatus = 3;
        }
        break;
    }
}

// Tutorial treasure box
void ccMenuCtrl::ItemBoxMenuT()
{
    ccEvMsgData* em;
    ccEntryParam* ent;

    switch (proccess) {
    case 0:
        if (saveData->parodyFlag) {
            em = evMsgTblM1p[4];
        }
        else {
            em = evMsgTblM1[4];
        }

#ifdef VERSION_JP
        if (menu == 82) {
            OpenEvMsg(&em[16], em[16].name, 4, 16);
        }
#elif defined(VERSION_US)
        if (menu == 84) {
            OpenEvMsg(&em[16], em[16].name, 4, 16);
        }
#else
        if (menu == 84) {
            OpenEvMsg(EvMsgAt(em, 16), em[16].name, 4, 16);
        }
#endif
        else {
#if defined(VERSION_KR) || defined(VERSION_PAL)
            OpenEvMsg(EvMsgAt(em, 20), em[20].name, 4, 20);
#else
            OpenEvMsg(&em[20], em[20].name, 4, 20);
#endif
        }

        waitCount = 0;
        proccess++;
        break;
    case 1:
#ifdef VERSION_JP
        if (waitCount++ > 8 && (ccSys->pad[0].push & saveData->assignPADaction)) {
            ccSeOn(16);
            ccEvVoiceStop();
            ccMsg->Close();
            cmndTargetFix = 1;
            itemNum = -1;
            trapNum = -1;
            if (cmndTarget) {
                cmndTarget->EntryAffect(plw.pw, 11, 0, 0, 0);
                ent = &((ccEntryObj*)cmndTarget)->entParam;
                itemNum = ent->param[1];
            }

            ccChangeCmndTarget(0);
            waitCount = 0;
            proccess++;
        }
#elif defined(VERSION_KR)
        if (waitCount > 8) {
            if (ccSys->pad[0].push & saveData->assignPADaction) {
                ccSeOn(16);
                ccEvVoiceStop();
                ccMsg->Close();
                cmndTargetFix = 1;
                itemNum = -1;
                trapNum = -1;
                if (cmndTarget) {
                    cmndTarget->EntryAffect(plw.pw, 11, 0, 0, 0);
                    ent = &((ccEntryObj*)cmndTarget)->entParam;
                    itemNum = ent->param[1];
                }

                ccChangeCmndTarget(0);
                waitCount = 0;
                proccess++;
            }
        }
        else {
            waitCount++;
        }
#elif defined(VERSION_PAL)
        if (waitCount >= 8) {
            if (ccSys->pad[0].push & saveData->assignPADaction) {
                ccSeOn(16);
                ccEvVoiceStop();
                ccMsg->Close();
                cmndTargetFix = 1;
                itemNum = -1;
                trapNum = -1;
                if (cmndTarget) {
                    cmndTarget->EntryAffect(plw.pw, 11, 0, 0, 0);
                    ent = &((ccEntryObj*)cmndTarget)->entParam;
                    itemNum = ent->param[1];
                }

                ccChangeCmndTarget(0);
                waitCount = 0;
                proccess++;
            }
        }
        else {
            waitCount++;
        }
#else
        if (waitCount++ > 8) {
            if (ccSys->pad[0].push & saveData->assignPADaction) {
                ccSeOn(16);
                ccEvVoiceStop();
                ccMsg->Close();
                cmndTargetFix = 1;
                itemNum = -1;
                trapNum = -1;
                if (cmndTarget) {
                    cmndTarget->EntryAffect(plw.pw, 11, 0, 0, 0);
                    ent = &((ccEntryObj*)cmndTarget)->entParam;
                    itemNum = ent->param[1];
                }

                ccChangeCmndTarget(0);
                waitCount = 0;
                proccess++;
            }
        }
#endif
        break;
    case 2:
        if (waitCount++ > 20) {
            if (!still) {
                bgStatus = 1;
                mode = 0;
                ccSleepAllThread();
                StillOn();
            }

            proccess++;
        }
        break;
    case 3:
#ifdef VERSION_JP
        SelectAreaItem();
        AddItemBoxCount(saveData);
        ChangeMenu(27);
#else
        itemNum = AreaItem(itemNum, 0);
        AddItemBoxCount(saveData);
        ChangeMenu(29);
#endif
        break;
    }
}

void ccMenuCtrl::TransFieldMenu()
{
    switch (proccess) {
    case 0:
        menuStatus = 3;
        bgStatus = 3;

        if (still == 1) {
            ccWakeAllThread();
            Disp();
            ccBreathThread(1);
            StillOff();
        }
        waitCount = 0;
        proccess++;
        break;
    case 1:
        if (waitCount++ > 120) {
            waitCount = 120;
            if (!checkPartyAnnihilation() && !compulsionGameOver) {
                CloseMenu();

                worldman->GoField();
            }
        }
        break;
    }
}

void ccOpenGameOverMenu()
{
    game->ChangeRequest(1, 7);
}

#ifndef VERSION_JP
void ccMenuCtrl::AreaInfoMenu()
{
    switch (proccess) {
    case 0:
        exceptionDisp = 4;
        temp[0] = worldman->A;
        temp[1] = worldman->B;
        temp[2] = worldman->C;
        proccess++;
        break;
    case 1:
        if (ccSys->pad[0].push & saveData->assignPADcancel) {
            ccSeOn(19);
            BackMenu();
        }
        break;
    }
}

#ifndef VERSION_US
ccItemList pgRacePrizeTbl[4][5] = {
    { { 0, 13, 1 }, { 30, 12, 1 }, { 31, 12, 1 }, { 59, 11, 1 }, { 56, 11, 1 } },
    { { 0, 13, 1 }, { 30, 12, 1 }, { 31, 12, 1 }, { 20, 10, 1 }, { 2, 13, 1 } },
    { { 0, 13, 1 }, { 30, 12, 1 }, { 31, 12, 1 }, { 59, 11, 1 }, { 54, 11, 1 } },
    { { 0, 13, 1 }, { 30, 12, 1 }, { 31, 12, 1 }, { 20, 10, 1 }, { 55, 11, 1 } },
};
ccItemList pgRacePrizeTbl2[4][5] = {
    { { 0, 13, 1 }, { 4, 14, 1 }, { 3, 14, 1 }, { 2, 14, 1 }, { 56, 11, 1 } },
    { { 0, 13, 1 }, { 66, 11, 1 }, { 61, 11, 1 }, { 57, 11, 1 }, { 2, 13, 1 } },
    { { 0, 13, 1 }, { 68, 11, 1 }, { 63, 11, 1 }, { 58, 11, 1 }, { 54, 11, 1 } },
    { { 0, 13, 1 }, { 70, 11, 1 }, { 65, 11, 1 }, { 59, 11, 1 }, { 55, 11, 1 } },
};
short pgRaceWallPaperTbl[5] = { 55, 51, 52, 53, 54 };

// The Flag Race desk. Entry costs 100GP; then a rival Grunty is chosen, the race
// runs with a pause menu, and the result pays out a prize, the first first place a wallpaper
static inline void AddRacePrizeCount(int course, int rank)
{
    saveData->pgRacePrize[course - 1][rank - 1]++;
}

// FAKEMATCH: orders game->server load before saveData load for PgRaceMenu
static inline int RacePrizeCountOrdered(ccGame* g, int rank)
{
    ccSaveData* s;
    int course;
    course = *(int volatile*)&g->server;
    s = *(ccSaveData* volatile*)&saveData;
    return s->pgRacePrize[course - 1][rank - 1];
}

// FAKEMATCH: orders game->server load before saveData load while keeping caller rank in $a1
static inline int RacePrizeCountOrderedRef(ccGame* g, ccSaveData*& s, int rank)
{
    int course = *(int volatile*)&g->server;
    s = *(ccSaveData* volatile*)&saveData;
    return s->pgRacePrize[course - 1][rank - 1];
}

void ccMenuCtrl::PgRaceMenu()
{
    ccMenuList* ml;
    int i;
    int pad;
    ccMsgData m;

    ml = &menuList[menu];
    switch (proccess) {
    case 0:
        ml->disp = 4;
        menuStatus = 0;
        OpenTalk(breedRaceMsg1, CharBaseName(cmndTarget));
        proccess++;
        break;
    case 1:
        if (ccMsg->Check(1)) {
            ccChangeCmndTarget(0);
            waitCount = 0;
            proccess++;
        }
        break;
    case 2:
        if (waitCount++ >= 6) {
            ml->x = 6;
            ml->y = 2;
            ml->my = ml->y;
            ml->disp = 11;
            menuStatus = 1;
            exceptionDisp = 0;
            ml->select = 0;
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
            SetKanji(menuKanji, dialogDefault);
            OpenInfo1(ccKanjiStrSeparate(pgRaceMenuHelp[0], 0));
            proccess++;
        }
        break;
    case 3:
        Select(0, 0, 0);
        pad = OkCancelPush();
        if ((pad == saveData->assignPADok && ml->select == 1) || pad == saveData->assignPADcancel) {
            ccMsg->Close();
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
            menuStatus = 3;
            waitCount = 0;
            proccess += 2;
        }
        else if (pad == saveData->assignPADok && ml->select == 0) {
            ccMsg->Close();
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
            menuStatus = 3;
            int gold;
            ccChar* pw; // FAKEMATCH: keeps plw.pw in $a0 and gold in $a1 without CSE on pw->base
            pw = *(ccChar* volatile*)&plw.pw;
            gold = pw->base->gold;
            if (gold >= 100) {
                gold -= 100;
                if (gold > 9999999) {
                    gold = 9999999;
                }
                (*(ccCharBaseParam* volatile*)&pw->base)->gold = gold;
                proccess++;
                break;
            }

            waitCount = 1;
            proccess += 2;
        }
        break;
    case 4:
        if (!menuStatus) {
            ml->select = 0;
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
            proccess = 10;
        }
        break;
    case 5:
        if (!menuStatus) {
            ccChangeCmndTarget(cmndTargetPrev);
            m.emode = 0;
            m.str[0] = 0;
            m.str[1] = ccKanjiStrSeparate(pgRaceMenuHelp[waitCount + 1], 0);
            m.str[2] = ccKanjiStrSeparate(pgRaceMenuHelp[waitCount + 1], 1);
            m.str[3] = ccKanjiStrSeparate(pgRaceMenuHelp[waitCount + 1], 2);
            OpenTalk(&m, CharBaseName(cmndTarget));
            proccess++;
        }
        break;
    case 6:
        if (ccMsg->Check(0)) {
            BackMenu();
        }
        break;
    case 10:
#ifdef VERSION_KR
        ml->x = 20;
#else
        ml->x = 24;
#endif
        ml->y = 3;
        ml->my = ml->y;
        if (ml->select < 0) {
            ml->select = 0;
        }

        if (ml->select >= ml->y) {
            ml->select = ml->y - 1;
        }

        menuStatus = 1;
        ml->disp = 4;
        exceptionDisp = 1;
        ccChangeCmndTarget(0);
        proccess++;
        break;
    case 11:
        Select(0, 0, 0);
        if (OkPush()) {
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
            menuStatus = 3;
            proccess++;
            break;
        }

        m.emode = 0x100;
        m.str[0] = 0;
        m.str[1] = ccKanjiStrSeparate(pgRaceMenuHelp[3], 0);
        m.str[2] = 0;
        m.str[3] = 0;
        DispTalk(&m, CharBaseName(cmndTargetPrev));
        break;
    case 12:
        if (!menuStatus) {
            ml->page = ml->select;
            ml->select = 0;
            ml->x = 6;
            ml->y = 2;
            ml->my = ml->y;
            ml->disp = 11;
            menuStatus = 1;
            exceptionDisp = 0;
            SetKanji(menuKanji, dialogDefault);
            OpenInfo1(ccKanjiStrSeparate(pgRaceMenuHelp[4], 0));
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
            proccess++;
        }
        break;
    case 13:
        Select(0, 0, 0);
        pad = OkCancelPush();
        if ((pad == saveData->assignPADok && ml->select == 1) || pad == saveData->assignPADcancel) {
            ccMsg->Close();
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
            menuStatus = 3;
            proccess++;
        }
        else if (pad == saveData->assignPADok && ml->select == 0) {
            ccMsg->Close();
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
            menuStatus = 3;
            cmndTargetPrev->EntryAffect(plw.pw, 0, 0, 0, 0);
            proccess = 20;
        }
        break;
    case 14:
        if (!menuStatus) {
            ml->select = ml->page;
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
            proccess = 10;
        }
        break;
    case 20:
        ccPgRaceStart(ccGetPgRaceStatusTbl(game->server)[ml->page].pgid - 145);
        proccess++;
        break;
    case 21:
        if (pgRace) {
            if (pgRace->goalFlag == 2 || pgRace->goalFlag == 3) {
                proccess = 30;
                break;
            }

            if (pgRace->startFlag && CancelPush()) {
                ccSleepAllThread();
                StillOn();
                bgStatus = 1;
                ml->select = 0;
                proccess++;
            }
        }
        break;
    case 22:
        menuStatus = 1;
        ml->x = 8;
        ml->y = 2;
        ml->my = ml->y;
        SetKanji(menuKanji, dialogPgRace);
        OpenInfo1(ccKanjiStrSeparate(pgRaceMenuHelp[5], 0));
        menuWindow->InitCursol(1);
        menuWindowPr->InitCursol(1);
        proccess++;
        break;
    case 23:
        Select(0, 0, 0);
        pad = OkCancelPush();
        if ((pad == saveData->assignPADok && ml->select == 0) || pad == saveData->assignPADcancel) {
            menuStatus = 3;
            bgStatus = 3;
            ccMsg->Close();
            ccWakeAllThread();
            Disp();
            ccBreathThread(1);
            StillOff();
            proccess++;
        }
        else if (pad == saveData->assignPADok && ml->select == 1) {
            ml->page = ml->select;
            ccMsg->Close();
            menuStatus = 3;
            proccess += 2;
        }
        break;
    case 24:
        if (!menuStatus) {
            proccess = 21;
        }
        break;
    case 25:
        if (!menuStatus) {
            menuStatus = 1;
            ml->x = 6;
            ml->y = 2;
            ml->my = ml->y;
            ml->select = 1;
            SetKanji(menuKanji, dialogDefault);
            OpenInfo1(ccKanjiStrSeparate(pgRaceMenuHelp[6], 0));
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
            proccess++;
        }
        break;
    case 26:
        Select(0, 0, 0);
        pad = OkCancelPush();
        if ((pad == saveData->assignPADok && ml->select == 1) || pad == saveData->assignPADcancel) {
            ccMsg->Close();
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
            menuStatus = 3;
            proccess++;
        }
        else if (pad == saveData->assignPADok && ml->select == 0) {
            ccMsg->Close();
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
            menuStatus = 3;
            bgStatus = 3;
            ccMsg->Close();
            ccWakeAllThread();
            Disp();
            ccBreathThread(1);
            StillOff();
            pgRace->startFlag = 0;
            pgRace->goalFlag = 1;
            proccess += 2;
        }
        break;
    case 27:
        if (!menuStatus) {
            ml->select = ml->page;
            proccess = 22;
        }
        break;
    case 28:
        if (pgRace->goalFlag == 2 || pgRace->goalFlag == 3) {
            proccess = 40;
        }
        break;
    case 30: {
        char str[34];
        char strT[6];
        int t;
        int tt;

        str[0] = 0;
        t = pgRace->totalCnt;
        tt = t / RACE_TICKS_PER_MINUTE;
        dec2sjis(tt, strT, 2, 2);
        strcat(str, strT);
        strcat(str, ccKanjiStrSeparate(pgRaceMenuHelp[7], 1));
        t -= tt * RACE_TICKS_PER_MINUTE;
        tt = t / RACE_TICKS_PER_SECOND;
        dec2sjis(tt, strT, 2, 2);
        strcat(str, strT);
        strcat(str, ccKanjiStrSeparate(pgRaceMenuHelp[7], 2));
        t -= tt * RACE_TICKS_PER_SECOND;
        dec2sjis(t * 100 / RACE_TICKS_PER_SECOND, strT, 2, 2);
        strcat(str, strT);
        strcat(str, ccKanjiStrSeparate(pgRaceMenuHelp[7], 3));
        m.emode = 0;
        m.str[0] = 0;
        m.str[1] = ccKanjiStrSeparate(pgRaceMenuHelp[7], 0);
        m.str[2] = str;
        m.str[3] = 0;
        OpenTalk(&m, CharBaseName(cmndTargetPrev));
        proccess++;
        break;
    }
    case 31:
        if (ccMsg->Check(0)) {
            if (pgRace->ranking > 0 && pgRace->ranking < 4) {
                menuStatus = 1;
                ml->disp = 4;
                exceptionDisp = 2;
                proccess++;
                break;
            }

            proccess = 40;
        }
        break;
    case 32:
        if (OkCancelPush()) {
            menuStatus = 3;
            proccess = 40;
        }
        break;
    case 40:
        i = pgRace->ranking;
        if (i == 1 && !RacePrizeCountOrdered(game, i)) {
            i = 8;
        }

        ChangeEvMsg(breedRaceRankMsg[i], CharBaseName(cmndTargetPrev), -1, -1);
        proccess++;
        break;
    case 41:
        if (ccMsg->Check(1)) {
            waitCount = 0;
            proccess++;
        }
        break;
    case 42:
        if (waitCount++ > 6) {
            ccSaveData* s42; // FAKEMATCH: keeps rn in $a1 and saveData in $a3/$a2
            ccSaveData* s43;
            int rn = pgRace->ranking;

            if (rn == 1 && !RacePrizeCountOrderedRef(game, s42, rn)) {
                proccess = 50;
                break;
            }

            if (rn <= 0 || rn >= 4 || RacePrizeCountOrderedRef(game, s43, static_cast<char>(rn)) < 3) {
                proccess += 2;
                break;
            }

            ChangeEvMsg(breedRaceRankMsg[5], CharBaseName(cmndTargetPrev), -1, -1);
            proccess++;
        }
        break;
    case 43:
        if (ccMsg->Check(1)) {
            waitCount = 0;
            proccess++;
        }
        break;
    case 44:
        if (waitCount++ > 6) {
            int r = pgRace->ranking;
            ccItemList* il;

            pgRace->endFlag = 1;
            ccMenu->SetMenuForbid(1);
            ccSleepAllThread();
            StillOn();
            bgStatus = 1;
            // FAKEMATCH: the overload that reads saveData itself; retail colours this check apart from the others
            if (r <= 0 || r >= 4 || RacePrizeCount(game->server, r) < 3) {
                il = &pgRacePrizeTbl[game->server - 1][r];
                itemNum = il->category << 16 | il->id;
                if (r > 0 && r < 4) {
                    AddRacePrizeCount(game->GetServer(), r);
                }
            }
            else {
                il = &pgRacePrizeTbl2[game->server - 1][r];
                itemNum = il->category << 16 | il->id;
            }

            ChangeMenu(29);
        }
        break;
    case 50: {
        char str0[64];
        char str1[8];

        ccSleepAllThread();
        StillOn();
        bgStatus = 1;
        strcpy(str0, bookWallPaperAdd);
        dec2sjis(pgRaceWallPaperTbl[game->server], str1, 3, 0);
        strcat(str0, str1);
        OpenInfo2(str0, bookItemAddMsg);
        ccSeOn(74);
        SetWallFlag(saveData, pgRaceWallPaperTbl[game->server] - 1);
        proccess++;
        break;
    }
    case 51:
        if (ccMsg->Check(0)) {
            bgStatus = 3;
            ccWakeAllThread();
            Disp();
            ccBreathThread(1);
            StillOff();
            waitCount = 0;
            proccess++;
        }
        break;
    case 52:
        if (waitCount++ > 6) {
            proccess++;
        }
        break;
    case 53:
        waitCount = 0;
        for (i = 1; i <= 4; i++) {
            if (saveData->pgRacePrize[i - 1][0] > 0) {
                waitCount++;
            }
        }

        if (waitCount >= 3) {
            ChangeEvMsg(breedRaceRankMsg[7], CharBaseName(cmndTargetPrev), -1, -1);
            waitCount = 0;
            proccess++;
            break;
        }

        proccess = 60;
        break;
    case 54:
        if (ccMsg->Check(1)) {
            waitCount = 0;
            proccess++;
        }
        break;
    case 55:
        if (waitCount++ > 6) {
            char str0[64];
            char str1[8];

            ccSleepAllThread();
            StillOn();
            bgStatus = 1;
            strcpy(str0, bookWallPaperAdd);
            dec2sjis(pgRaceWallPaperTbl[0], str1, 3, 0);
            strcat(str0, str1);
            OpenInfo2(str0, bookItemAddMsg);
            ccSeOn(74);
            SetWallFlag(saveData, pgRaceWallPaperTbl[0] - 1);
            proccess++;
        }
        break;
    case 56:
        if (ccMsg->Check(0)) {
            bgStatus = 3;
            ccWakeAllThread();
            Disp();
            ccBreathThread(1);
            StillOff();
            waitCount = 0;
            proccess++;
        }
        break;
    case 57:
        if (waitCount++ > 6) {
            proccess = 60;
        }
        break;
    case 60:
        ChangeEvMsg(breedRaceRankMsg[6], CharBaseName(cmndTargetPrev), -1, -1);
        waitCount = 0;
        proccess = 43;
        break;
    }
}

// The Flag Race course list beside each course's three rivals and their placings
void ccMenuCtrl::PgRaceMenuDisp()
{
    ccMenuList* ml;
#ifdef VERSION_KR
    char str[146];
#else
    char str[160];
#endif
    int x;
    pgRaceStatusTbl* pgrs;
    int i;
#ifdef VERSION_PAL
    int ox;
#endif

    ml = &menuList[menu];
    switch (exceptionDisp) {
    case 1:
        menuWindow->SetColor(7);
        x = 256 - (ml->x + 2) * 14 / 2;
        menuWindow->SetType(1);
        menuWindow->SetPos(x, 144.0f);
        menuWindow->DispSquare(ml->x, ml->y + 1, 0);
        settingKanji[0]->SetColor(7);
        settingKanji[0]->SetAlpha(alpha);
        settingKanji[0]->SetClm(MENU_TEXT_COLUMNS, 0, 0, 1);
        settingKanji[0]->SetPos(x + 28, 180.0f);
        settingKanji[0]->MakePacket(0, 1);
        settingKanji[0]->SetPos(x + 28, 200.0f);
        settingKanji[0]->MakePacket(1, 1);
        settingKanji[0]->SetPos(x + 28, 220.0f);
        settingKanji[0]->MakePacket(2, 1);
#ifdef VERSION_KR
        settingKanji[0]->SetPos(x + 161, 160.0f);
        settingKanji[0]->MakePacket(3, 1);
        settingKanji[0]->SetPos(x + 203, 160.0f);
        settingKanji[0]->MakePacket(4, 1);
        settingKanji[0]->SetPos(x + 245, 160.0f);
        settingKanji[0]->MakePacket(5, 1);
        settingKanji[0]->SetClm(1, 0, 6, 4);
#else
        settingKanji[0]->SetPos(x + 150, 160.0f);
        settingKanji[0]->MakePacket(3, 1);
        settingKanji[0]->SetPos(x + 204, 160.0f);
        settingKanji[0]->MakePacket(4, 1);
        settingKanji[0]->SetPos(x + 300, 160.0f);
        settingKanji[0]->MakePacket(5, 1);
        settingKanji[1]->SetColor(7);
        settingKanji[1]->SetAlpha(alpha);
        SetKanjiType(settingKanji[1], 3);
        settingKanji[1]->SetClm(2, 0, 0, 8);
#endif
        str[0] = 0;
        pgrs = ccGetPgRaceStatusTbl(game->server);
        for (i = 0; i < 3; i++) {
#ifdef VERSION_KR
            ccKanjiStrcat(str, ccGetNpcParam(pgrs[i].pgid)->base.name, MENU_TEXT_COLUMNS);
            settingKanji[0]->SetPos(x + 168, i * 20 + 180);
            settingKanji[0]->MakePacket(pgrs[i].spd, 1);
            settingKanji[0]->SetPos(x + 210, i * 20 + 180);
            settingKanji[0]->MakePacket(pgrs[i].acl, 1);
            settingKanji[0]->SetPos(x + 252, i * 20 + 180);
            settingKanji[0]->MakePacket(pgrs[i].trn, 1);
#else
            ccKanjiStrcat(str, ccGetNpcParam(pgrs[i].pgid)->base.name, MENU_TEXT_COLUMNS);
            if (pgrs[i].spd == 3) {
                ox = x + 21;
            }
            else if (pgrs[i].spd == 0) {
                ox = x + 24;
            }
            else {
                ox = x + 28;
            }
            settingKanji[1]->SetPos(ox + 140, i * 20 + 178);
            settingKanji[1]->MakePacket(pgrs[i].spd, 1);
            if (pgrs[i].acl == 3) {
                ox = x + 21;
            }
            else if (pgrs[i].spd == 0) {
                ox = x + 24;
            }
            else {
                ox = x + 28;
            }
            settingKanji[1]->SetPos(ox + 216, i * 20 + 178);
            settingKanji[1]->MakePacket(pgrs[i].acl, 1);
            if (pgrs[i].trn == 3) {
                ox = x + 21;
            }
            else if (pgrs[i].spd == 0) {
                ox = x + 24;
            }
            else {
                ox = x + 28;
            }
            settingKanji[1]->SetPos(ox + 292, i * 20 + 178);
            settingKanji[1]->MakePacket(pgrs[i].trn, 1);
#endif
        }
        strcat(str, pgRaceStatusStr[2]);
        settingKanji[0]->Extract(str);
#ifdef VERSION_PAL
        settingKanji[1]->Extract(pgRaceStatusStr[3]);
        SetKanjiType(settingKanji[1], 0);
#endif
        menuWindow->DispSelectCursol(x + 14, ml->select * 20 + 180, ml->x - 2, ml->select, alpha, 3);
        break;
    case 2:
        PgRaceRankMenuDisp();
        break;
    }
}

// The Flag Race records stay up until a button is pressed
void ccMenuCtrl::PgRaceRankMenu()
{
    switch (proccess) {
    case 0:
        exceptionDisp = 1;
        ccChangeCmndTarget(0);
        proccess++;
        break;
    case 1:
        if (OkCancelPush()) {
            ccChangeCmndTarget(cmndTargetPrev);
            ccSeOn(19);
            BackMenu();
        }
        break;
    }
}

// The current course's best three Flag Race times, filled up with the default
// rankings; the line just set blinks after a race
void ccMenuCtrl::PgRaceRankMenuDisp()
{
    int y;
#ifdef VERSION_KR
    char str[56];
#endif
    int drn;
#ifdef VERSION_PAL
    pgRaceResult* pgr;
    char str[64];
    pgRaceResultTbl* pgrt;
#endif
    int t;
#ifdef VERSION_PAL
    int n;
#endif
    int tmin;
    int tsec;
    int tmsec;
#ifdef VERSION_KR
    pgRaceResult* pgr;
    pgRaceResultTbl* pgrt;
#endif
    int i;

    menuWindow->SetColor(7);
    menuKanji->SetColor(7);
    font->SetType(1);
    font->SetColor(7);
    font->SetAlpha(alpha);
    y = 96;
    menuWindow->SetType(1);
    menuWindow->SetPos(67.0f, y);
    menuWindow->DispSquare(24, 12, 0);
    menuWindow->SetPos(67.0f, y + 32);
    menuWindow->DispLineH(24);
    settingKanji[0]->Extract(pgRaceStatusStr[0]);
    settingKanji[0]->SetColor(7);
    settingKanji[0]->SetAlpha(alpha);
    settingKanji[0]->SetClm(MENU_TEXT_COLUMNS, 0, 0, 1);
    settingKanji[0]->SetPos(95.0f, y + 16);
    settingKanji[0]->MakePacket(0, 1);
    settingKanji[0]->SetPos(95.0f, y + 64);
    settingKanji[0]->MakePacket(1, 1);
    settingKanji[0]->SetPos(95.0f, y + 128);
    settingKanji[0]->MakePacket(2, 1);
    settingKanji[0]->SetPos(95.0f, y + 192);
    settingKanji[0]->MakePacket(3, 1);
    y += 80;
    drn = 0;
    pgr = RaceRecord(saveData, game->server);
    pgrt = ccGetPgRaceResultTbl(game->server);
    for (i = 0; i < 3; i++) {
#ifdef VERSION_KR
        int n;
#endif
        str[0] = 0;
        if (pgr[i].time) {
            ccKanjiStrcat(str, PlName(), MENU_TEXT_COLUMNS);
            ccKanjiStrcat(str, ccGetNpcParam(pgr[i].pgid)->base.name, MENU_TEXT_COLUMNS);
            t = pgr[i].time;
        }
        else {
            ccKanjiStrcat(str, pgrt[drn].name, MENU_TEXT_COLUMNS);
            ccKanjiStrcat(str, ccGetNpcParam(pgrt[drn].pgid)->base.name, MENU_TEXT_COLUMNS);
            t = pgrt[drn].time;
            drn++;
        }

        tmin = t / RACE_TICKS_PER_MINUTE;
        t -= tmin * RACE_TICKS_PER_MINUTE;
        tsec = t / RACE_TICKS_PER_SECOND;
        t -= tsec * RACE_TICKS_PER_SECOND;
        tmsec = t * 100 / RACE_TICKS_PER_SECOND;
#ifdef VERSION_KR
        ccKanjiStrcat(str, pgRaceStatusStr[1], MENU_TEXT_COLUMNS);
#endif
        n = i + 1;
        settingKanji[n]->Extract(str);
        settingKanji[n]->SetColor(7);
        settingKanji[n]->SetAlpha(alpha);
        settingKanji[n]->SetClm(MENU_TEXT_COLUMNS, 0, 0, 1);
        settingKanji[n]->SetPos(123.0f, y);
        settingKanji[n]->MakePacket(0, 1);
        settingKanji[n]->SetPos(123.0f, y + 16);
        settingKanji[n]->MakePacket(1, 1);
#ifdef VERSION_KR
        settingKanji[n]->SetPos(305.0f, y);
        settingKanji[n]->MakePacket(2, 1);
        font->SetPos(279, y);
        font->MakeNum(0, 2, tmin + 100);
        font->SetPos(321, y);
        font->MakeNum(0, 2, tsec + 100);
        font->SetPos(363, y);
#else
        font->SetPos(291, y);
        font->MakeNum(0, 2, tmin + 100);
        font->SetPos(315, y);
        font->MakePacketStr((char*)":", 0);
        font->SetPos(323, y);
        font->MakeNum(0, 2, tsec + 100);
        font->SetPos(347, y);
        font->MakePacketStr((char*)":", 0);
        font->SetPos(355, y);
#endif
        font->MakeNum(0, 2, tmsec + 100);
        if (exceptionDisp == 2 && pgRace->ranking - 1 == i) {
#ifdef VERSION_KR
            int a;
            a = ccSys->count % 24;
#else
            int a = ccSys->count % 24;
#endif
            if (a > 12) {
                a = 24 - a;
            }

            a = alpha * a / 12;
            settingKanji[n]->SetColor(6);
            settingKanji[n]->SetAlpha(a);
            settingKanji[n]->SetPos(123.0f, y);
            settingKanji[n]->MakePacket(0, 1);
            settingKanji[n]->SetPos(123.0f, y + 16);
            settingKanji[n]->MakePacket(1, 1);
#ifdef VERSION_KR
            settingKanji[n]->SetPos(305.0f, y);
            settingKanji[n]->MakePacket(2, 1);
#endif
            font->SetColor(6);
            font->SetAlpha(a);
#ifdef VERSION_KR
            font->SetPos(279, y);
            font->MakeNum(0, 2, tmin + 100);
            font->SetPos(321, y);
            font->MakeNum(0, 2, tsec + 100);
            font->SetPos(363, y);
#else
            font->SetPos(291, y);
            font->MakeNum(0, 2, tmin + 100);
            font->SetPos(315, y);
            font->MakePacketStr((char*)":", 0);
            font->SetPos(323, y);
            font->MakeNum(0, 2, tsec + 100);
            font->SetPos(347, y);
            font->MakePacketStr((char*)":", 0);
            font->SetPos(355, y);
#endif
            font->MakeNum(0, 2, tmsec + 100);
            font->SetColor(7);
            font->SetAlpha(alpha);
        }

        y += 64;
    }
}

// The registry keeper; talk, or open the item registry
void ccMenuCtrl::ItemCompleteMenu()
{
    ccMenuList* ml;
    ccCharBaseParam* base;
    ccEvMsgData** msgp;
    ccEvMsgData* msg;
    int i;
    ml = &menuList[menu];

    switch (proccess) {
    case 0:
        cmndTargetFix = 1;
        if (ccCheckTarget(cmndTarget) == 0) {
            CloseMenu();
            break;
        }
        ExtractListNames(this);
        if (firstTime) {
            base = cmndTarget->GetBaseParam();
            if (base->msg) {
                cmndTarget->EntryAffect(plw.pw, 14, 0, 0, 0);
                msgp = (ccEvMsgData**)base->msg;
                msg = msgp[game->GetServer()];
                OpenTalk(msg, CharBaseName(cmndTarget));
            }
            ml->select = 0;
        }
        talkNum = 1;
        mapStatus = 3;
        proccess++;
        break;
    case 1:
        Select(0, 0, 0);

        if (!ccCheckTarget(cmndTarget)) {
            mapStatus = 1;
            CloseMenu();
            ccMsg->Close();
            break;
        }
        i = OkCancelPush();
        if (i == saveData->assignPADcancel) {
            if (ccCheckTarget(cmndTarget)) {
                cmndTarget->EntryAffect(plw.pw, 0, 0, 0, 0);
            }
            mapStatus = 1;
            CloseMenu();
            ccMsg->Close();
        }
        else if (i == saveData->assignPADok) {
            if (ml->select) {
                if (!still) {
                    ccSleepAllThread();
                    StillOn();
                }
                ccChangeCmndTarget(0);
            }
            ChangeMenu();
            ccMsg->Close();
        }
        break;
    }
}

static int ccGetItemCompleteCategoryNum(int ca);
static int ccGetItemCompleteCategoryListNum(int ca);
static int ccCheckItemCompleteExcept(int ca, int id);
static void ccAnalyzeItemComplete(int ca, int& in, int& tn, int& nnum, int& mnum);

static int itemCompletePageNum[4] = { 6, 4, 3, 2 };
static int itemCompleteTagCategoryTbl[4][6] = {
    { 0, 1, 2, 3, 4, 5 },
    { 6, 7, 8, 9, -1, -1 },
    { -2, 11, 14, -1, -1, -1 },
    { -3, -4, -1, -1, -1, -1 },
};

// The item registry. Opening it flags everything the player holds, reports the new
// entries, and completing it once gives a wallpaper, a BGM and seven movies
void ccMenuCtrl::ItemListMenu()
{
    ccMenuList* ml;
    int i;
    int x;
    ccEquipment* eq;
    int id;
    int type;
    char str[2][80];
    ccMsgData m;
    char strN[8];

    ml = &menuList[menu];
    switch (proccess) {
    case 0:
        ml->disp = 4;
        menuStatus = 3;
        bgStatus = 1;
        ml->select = 0;
        ml->index = 0;
        itemNum = 0;
        trapNum = 0;
        temp[0] = 0;
        temp[1] = 0;
        ccAnalyzeItemComplete(0, itemNum, trapNum, temp[0], temp[1]);
        ccAnalyzeItemComplete(1, itemNum, trapNum, temp[0], temp[1]);
        ccAnalyzeItemComplete(2, itemNum, trapNum, temp[0], temp[1]);
        ccAnalyzeItemComplete(3, itemNum, trapNum, temp[0], temp[1]);
        ccAnalyzeItemComplete(4, itemNum, trapNum, temp[0], temp[1]);
        ccAnalyzeItemComplete(5, itemNum, trapNum, temp[0], temp[1]);
        ccAnalyzeItemComplete(6, itemNum, trapNum, temp[0], temp[1]);
        ccAnalyzeItemComplete(7, itemNum, trapNum, temp[0], temp[1]);
        ccAnalyzeItemComplete(8, itemNum, trapNum, temp[0], temp[1]);
        ccAnalyzeItemComplete(9, itemNum, trapNum, temp[0], temp[1]);
        ccAnalyzeItemComplete(11, itemNum, trapNum, temp[0], temp[1]);
        ccAnalyzeItemComplete(14, itemNum, trapNum, temp[0], temp[1]);
        ccAnalyzeItemComplete(-2, itemNum, trapNum, temp[0], temp[1]);
        ccAnalyzeItemComplete(-3, itemNum, trapNum, temp[0], temp[1]);
        ccAnalyzeItemComplete(-4, itemNum, trapNum, temp[0], temp[1]);

        // Kite's equipment counts as held
        eq = &saveData->GetSpcParam(0)->equipment;
        type = 0;
        id = eq->weapon;
        if (!ccCheckItemCompleteExcept(type, id) && !saveData4->CheckItemComplete(type, id)) {
            itemNum++;
            temp[0]++;
            saveData4->SetItemComplete(type, id);
        }

        type = 6;
        id = eq->head;
        if (!ccCheckItemCompleteExcept(type, id) && !saveData4->CheckItemComplete(type, id)) {
            itemNum++;
            temp[0]++;
            saveData4->SetItemComplete(type, id);
        }

        type = 7;
        id = eq->body;
        if (!ccCheckItemCompleteExcept(type, id) && !saveData4->CheckItemComplete(type, id)) {
            itemNum++;
            temp[0]++;
            saveData4->SetItemComplete(type, id);
        }

        type = 8;
        id = eq->arm;
        if (!ccCheckItemCompleteExcept(type, id) && !saveData4->CheckItemComplete(type, id)) {
            itemNum++;
            temp[0]++;
            saveData4->SetItemComplete(type, id);
        }

        type = 9;
        id = eq->leg;
        if (!ccCheckItemCompleteExcept(type, id) && !saveData4->CheckItemComplete(type, id)) {
            itemNum++;
            temp[0]++;
            saveData4->SetItemComplete(type, id);
        }

        if (!itemNum && !trapNum) {
            if (temp[0] >= temp[1]) {
                proccess = 40;
                break;
            }

            OpenInfo2(ccKanjiStrSeparate(itemCompleteMenuHelp[0], 0), ccKanjiStrSeparate(itemCompleteMenuHelp[0], 1));
            proccess++;
            break;
        }

        proccess += 3;
        break;
    case 1:
        if (ccMsg->Check(0)) {
            ccMsg->Close();
            waitCount = 0;
            proccess++;
        }
        break;
    case 2:
        if (waitCount++ > 6) {
            proccess = 40;
        }
        break;
    case 3:
        if (itemNum) {
            dec2sjis(itemNum, strN, 2, 0);
#ifdef VERSION_KR
            strcpy(str[0], ccKanjiStrSeparate(itemCompleteMenuHelp[1], 0));
            strcat(str[0], strN);
            strcat(str[0], ccKanjiStrSeparate(itemCompleteMenuHelp[1], 1));
            OpenInfo2(str[0], ccKanjiStrSeparate(itemCompleteMenuHelp[1], 2));
#else
            strcpy(str[0], strN);
            strcat(str[0], ccKanjiStrSeparate(itemCompleteMenuHelp[1], 0));
            OpenInfo2(str[0], ccKanjiStrSeparate(itemCompleteMenuHelp[1], 1));
#endif
            proccess++;
            break;
        }

        proccess += 3;
        break;
    case 4:
        if (ccMsg->Check(0)) {
            ccMsg->Close();
            waitCount = 0;
            proccess++;
        }
        break;
    case 5:
        if (waitCount++ > 6) {
            proccess++;
        }
        break;
    case 6:
        if (trapNum) {
            dec2sjis(trapNum, strN, 2, 0);
#ifdef VERSION_KR
            strcpy(str[0], ccKanjiStrSeparate(itemCompleteMenuHelp[2], 0));
            strcat(str[0], strN);
            strcat(str[0], ccKanjiStrSeparate(itemCompleteMenuHelp[2], 1));
            OpenInfo2(str[0], ccKanjiStrSeparate(itemCompleteMenuHelp[2], 2));
#else
            strcpy(str[0], strN);
            strcat(str[0], ccKanjiStrSeparate(itemCompleteMenuHelp[2], 0));
            OpenInfo2(str[0], ccKanjiStrSeparate(itemCompleteMenuHelp[2], 1));
#endif
            proccess++;
            break;
        }

        proccess = 10;
        break;
    case 7:
        if (ccMsg->Check(0)) {
            ccMsg->Close();
            waitCount = 0;
            proccess++;
        }
        break;
    case 8:
        if (waitCount++ > 6) {
            proccess = 10;
        }
        break;
    case 10:
        if (temp[0] < temp[1]) {
            proccess = 40;
            break;
        }

        ccChangeCmndTarget(cmndTargetPrev);
        bgStatus = 3;
        ccWakeAllThread();
        Disp();
        ccBreathThread(1);
        StillOff();
        waitCount = 0;
        proccess++;
        break;
    case 11:
        if (waitCount++ > 6) {
            OpenTalk(itemCompleteAllCompleteMsg, CharBaseName(cmndTarget));
            proccess++;
        }
        break;
    case 12:
        if (ccMsg->Check(1)) {
            ccMsg->Close();
            ccChangeCmndTarget(0);
            bgStatus = 1;
            ccSleepAllThread();
            StillOn();
            waitCount = 0;
            proccess++;
        }
        break;
    case 13:
        if (waitCount++ > 6) {
            strcpy(str[0], bookWallPaperAdd);
            dec2sjis(56, strN, 3, 0);
            strcat(str[0], strN);
            OpenInfo2(str[0], bookItemAddMsg);
            ccSeOn(74);
            SetWallFlag(saveData, 55);
            proccess++;
        }
        break;
    case 14:
        if (ccMsg->Check(0)) {
            ccMsg->Close();
            waitCount = 0;
            proccess++;
        }
        break;
    case 15:
        if (waitCount++ > 6) {
            strcpy(str[0], bookBgmAdd);
            dec2sjis(51, strN, 3, 0);
            strcat(str[0], strN);
            ChangeInfo2(str[0], bookItemAddMsg);
            ccSeOn(74);
            SetBgmFlag(saveData, 51);
            proccess++;
        }
        break;
    case 16:
        if (ccMsg->Check(0)) {
            ccMsg->Close();
            waitCount = 0;
            temp[2] = 0;
            proccess++;
        }
        break;
    case 17:
        if (waitCount++ > 6) {
            strcpy(str[0], bookMovieAdd);
            dec2sjis(temp[2] + 90, strN, 3, 0);
            strcat(str[0], strN);
            ChangeInfo2(str[0], bookItemAddMsg);
            ccSeOn(74);
            SetStrFlag(saveData, temp[2] + 89);
            proccess++;
        }
        break;
    case 18:
        if (ccMsg->Check(0)) {
            ccMsg->Close();
            if (temp[2] >= 6) {
                saveData->eventStatus[52] = 0;
                bgStatus = 3;
                ccWakeAllThread();
                Disp();
                ccBreathThread(1);
                StillOff();
                waitCount = 0;
                proccess++;
                break;
            }

            waitCount = 0;
            temp[2]++;
            proccess--;
        }
        break;
    case 19:
        if (waitCount++ > 90) {
            mapStatus = 1;
            CloseMenu();
        }
        break;
    case 40:
        ml->disp = 7;
        menuStatus = 1;
        ml->x = 9;
        ml->my = 4;
        ml->y = 4;
        ml->select = ml->index;
        SetKanji(menuKanji, itemCompleteMenuStr);
        menuWindow->InitCursol(1);
        menuWindowPr->InitCursol(1);
        proccess++;
        break;
    case 41:
        Select(0, 0, 0);
        i = OkCancelPush();

        if (i == saveData->assignPADcancel) {
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
            ccChangeCmndTarget(cmndTargetPrev);
            ccWakeAllThread();
            Disp();
            ccBreathThread(1);
            StillOff();
            bgStatus = 3;
            BackMenu();
            break;
        }

        if (i == saveData->assignPADok) {
            menuWindow->InitCursol(1);
            menuWindowPr->InitCursol(1);
            menuStatus = 3;
            waitCount = 0;
            proccess++;
            break;
        }

        strcpy(str[0], ccKanjiStrSeparate(itemCompleteMenuHelp[3], 0));
        dec2sjis(temp[0], strN, 3, 0);
        strcat(str[0], strN);
#ifdef VERSION_KR
        strcpy(str[1], ccKanjiStrSeparate(itemCompleteMenuHelp[3], 1));
#endif
        dec2sjis(temp[1] - temp[0], strN, 3, 0);
#ifdef VERSION_KR
        strcat(str[1], strN);
#else
        strcpy(str[1], strN);
        strcat(str[1], ccKanjiStrSeparate(itemCompleteMenuHelp[3], 1));
#endif
        m.emode = 0x100;
        m.str[0] = 0;
        m.str[1] = str[0];
        m.str[2] = str[1];
        m.str[3] = ccKanjiStrSeparate(itemCompleteMenuHelp[3], 2);
        ccMsg->DispMsg(&m, 0);
        break;
    case 42:
        if (waitCount++ > 6) {
            ml->index = ml->select;
            ml->select = 0;
            proccess = 50;
        }
        break;
    case 50:
        exceptionDisp = 1;
        ml->disp = 4;
        menuStatus = 1;
        ml->pageNum = itemCompletePageNum[ml->index];
        ml->page = 0;
        ml->x = 15;
        ml->y = 8;
        ml->my = ccGetItemCompleteCategoryListNum(itemCompleteTagCategoryTbl[ml->index][ml->page]);
        ml->select = 0;
        ml->dy = 0;
        menuWindow->InitCursol(1);
        menuWindowPr->InitCursol(1);
        proccess++;
        break;
    case 51:
        x = ml->page;
        SelectScr(ml->pageNum, 0, 0);
        if (x != ml->page) {
            kanjiAlpha = -24;
        }

        x = ml->select - ml->dy;
        ml->my = ccGetItemCompleteCategoryListNum(itemCompleteTagCategoryTbl[ml->index][ml->page]);
        if (ml->dy > ml->my - ml->y) {
            ml->dy = ml->my - ml->y;
            ml->select = ml->dy + x;
        }

        i = CancelPush();
        if (i == saveData->assignPADcancel) {
            menuStatus = 3;
            proccess++;
        }
        break;
    case 52:
        if (!menuStatus) {
            exceptionDisp = 0;
            proccess = 40;
        }
        break;
    }
}

// One page of a registry list; ids the player never had stay dark
void ccMenuCtrl::ItemListMenuDisp()
{
    ccMenuList* ml;
    int x;
    char str[177];
    int kn;
    int ski;
    int my;
    int ca;
    int cn;
    int i;
    int category;
    int id;
    int y;

    ml = &menuList[menu];
    font->SetType(1);
    font->SetColor(7);
    font->SetAlpha(kanjiAlpha);
    menuWindow->SetColor(7);
    menuKanji->SetColor(7);
    itemIcon->SetColor(7);
    menuWindow->SetAlpha(alpha);
    menuKanji->SetAlpha(kanjiAlpha);
    itemIcon->SetAlpha(kanjiAlpha);
    menuWindow->SetType(1);
    itemIcon->SetTexPos(0, 288, 9);
    itemIcon->SetSize(14, 16);
    menuWindow->SetPos(39.0f, 96.0f);
    menuWindow->DispSquareTag(ml->x, ml->y, ml->page, ml->pageNum, 8);
    if (ml->y < ml->my) {
        menuWindow->SetPos(39.0f, 96.0f);
        menuWindow->DispScrollBar(ml->x, ml->y, ml->dy, ml->my);
    }

    menuWindow->SetPos(55.0f, 64.0f);
    menuWindow->DispButton(4);
    menuWindow->SetPos((ml->x + 2) * 14 + 23, 64.0f);
    menuWindow->DispButton(6);
    menuWindow->SetCenter(0.0f, 0.0f);
    if (kanjiAlpha > 0) {
        menuKanji->SetClm(MENU_TEXT_COLUMNS, 0, 0, 1);
        menuKanji->SetPos((ml->page + 2) * 14 + 39, 84.0f);
        menuKanji->MakePacket(0, 1);
        menuKanji->Extract(ccKanjiStrSeparate(itemCompleteMenuTag[ml->index], ml->page));
    }

    x = ml->x;
    if (ml->y < ml->my) {
        x--;
    }

    menuWindow->DispSelectCursol(39.0f, (ml->select - ml->dy) * 20 + 112, x, ml->select + (ml->page << 8), alpha, 3);
    if (kanjiAlpha > 0) {
        kn = 0;
        ski = 0;
        settingKanji[0]->SetClm(MENU_TEXT_COLUMNS, 0, 0, 1);
        settingKanji[1]->SetClm(MENU_TEXT_COLUMNS, 0, 0, 1);
        str[0] = 0;
        my = 0;
        ca = itemCompleteTagCategoryTbl[ml->index][ml->page];
        cn = ccGetItemCompleteCategoryNum(ca);
        for (i = 0; i < cn; i++) {
            if (ccCheckItemCompleteExcept(ca, i)) {
                continue;
            }

            if (ml->dy <= my) {
                // Types 0 to 14 are item categories; the others map onto them
                category = ca;
                id = i;
                switch (ca) {
                case -1:
                case 0:
                case 1:
                case 2:
                case 3:
                case 4:
                case 5:
                case 6:
                case 7:
                case 8:
                case 9:
                case 10:
                case 11:
                case 12:
                case 13:
                case 14:
                    break;
                case -2:
                    if (i < 24) {
                        category = 10;
                    }
                    else {
                        category = 13;
                        id = i - 24;
                    }
                    break;
                case -3:
                    category = 15;
                    id = i + 26;
                    break;
                case -4:
                    category = 15;
                    break;
                }

                ccKanjiStrcat(str, ccGetItemName(category, id), MENU_TEXT_COLUMNS);
                if (!saveData4->CheckItemComplete(ca, i)) {
                    settingKanji[ski]->SetColor(0);
                    itemIcon->SetColor(0);
                }
                else {
                    settingKanji[ski]->SetColor(7);
                    itemIcon->SetColor(7);
                }

                settingKanji[ski]->SetAlpha(kanjiAlpha);
                itemIcon->SetAlpha(kanjiAlpha);
                y = (kn + ski * 8) * 20 + 112;
                if (category != 15) {
                    itemIcon->SetPos(51.0f, y);
                    itemIcon->MakePacket(ccGetItemIcon(category, id), 1);
                }

                settingKanji[ski]->SetPos(67.0f, y);
                settingKanji[ski]->MakePacket(kn, 1);
                kn++;
                if (kn >= 8) {
                    settingKanji[ski]->Extract(str);
                    str[0] = 0;
                    kn = 0;
                    ski++;
                }

                if (ski > 0) {
                    break;
                }
            }

            my++;
        }

        if (kn) {
            settingKanji[ski]->Extract(str);
        }
    }
}

// End of registry list type's item ids
static int ccGetItemCompleteCategoryNum(int ca)
{
    int mn;

    mn = 0;
    switch (ca) {
    case 0:
        mn = 83;
        break;
    case 1:
        mn = 77;
        break;
    case 2:
        mn = 97;
        break;
    case 3:
        mn = 76;
        break;
    case 4:
        mn = 74;
        break;
    case 5:
        mn = 77;
        break;
    case 6:
        mn = 69;
        break;
    case 7:
        mn = 68;
        break;
    case 8:
        mn = 67;
        break;
    case 9:
        mn = 68;
        break;
    case 11:
        mn = 72;
        break;
    case 14:
        mn = 22;
        break;
    case -2:
        mn = 27;
        break;
    case -3:
        mn = 16;
        break;
    case -4:
        mn = 12;
        break;
    }

    return mn;
}

// First item id of registry list type
static int ccGetItemCompleteCategoryListNum(int ca)
{
    int mn;

    mn = 0;
    switch (ca) {
    case 0:
        mn = 60;
        break;
    case 1:
        mn = 60;
        break;
    case 2:
        mn = 80;
        break;
    case 3:
        mn = 62;
        break;
    case 4:
        mn = 60;
        break;
    case 5:
        mn = 60;
        break;
    case 6:
        mn = 60;
        break;
    case 7:
        mn = 60;
        break;
    case 8:
        mn = 60;
        break;
    case 9:
        mn = 60;
        break;
    case 11:
        mn = 72;
        break;
    case 14:
        mn = 10;
        break;
    case -2:
        mn = 26;
        break;
    case -3:
        mn = 16;
        break;
    case -4:
        mn = 12;
        break;
    }

    return mn;
}

short iceTblHead[9] = { 60, 61, 62, 63, 64, 65, 66, 67, 68 };
short iceTblBody[8] = { 60, 61, 62, 63, 64, 65, 66, 67 };
short iceTblArm[7] = { 60, 61, 62, 63, 64, 65, 66 };
short iceTblLeg[8] = { 60, 61, 62, 63, 64, 65, 66, 67 };
short iceTblWeapon1[23] = { 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 77, 78, 79, 80, 81, 82 };
short iceTblWeapon2[17] = { 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76 };
short iceTblWeapon3[17] = { 80, 81, 82, 83, 84, 85, 86, 87, 88, 89, 90, 91, 92, 93, 94, 95, 96 };
short iceTblWeapon4[14] = { 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75 };
short iceTblWeapon5[14] = { 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73 };
short iceTblWeapon6[17] = { 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76 };
short iceTblTreasure[12] = { 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21 };
short iceTblPotion[1] = { 22 };

// Whether id is on the registry list of type
static int ccCheckItemCompleteExcept(int ca, int id)
{
    short* tbl;
    int tmn;
    int ret;
    int i;

    tbl = 0;
    tmn = 0;
    ret = 0;
    switch (ca) {
    case -4:
        break;
    case 0:
        tbl = iceTblWeapon1;
        tmn = 23;
        break;
    case 1:
        tbl = iceTblWeapon2;
        tmn = 17;
        break;
    case 2:
        tbl = iceTblWeapon3;
        tmn = 17;
        break;
    case 3:
        tbl = iceTblWeapon4;
        tmn = 14;
        break;
    case 4:
        tbl = iceTblWeapon5;
        tmn = 14;
        break;
    case 5:
        tbl = iceTblWeapon6;
        tmn = 17;
        break;
    case 6:
        tbl = iceTblHead;
        tmn = 9;
        break;
    case 7:
        tbl = iceTblBody;
        tmn = 8;
        break;
    case 8:
        tbl = iceTblArm;
        tmn = 7;
        break;
    case 9:
        tbl = iceTblLeg;
        tmn = 8;
        break;
    case 14:
        tbl = iceTblTreasure;
        tmn = 12;
        break;
    case -2:
        if (id < 24) {
            tbl = iceTblPotion;
            tmn = 1;
        }
        break;
    }

    if (tmn) {
        for (i = 0; i < tmn; i++) {
            if (id == tbl[i]) {
                ret = 1;
                break;
            }
        }
    }

    return ret;
}

// Flags the type's items that the player carries or keeps in the item box, counting
// the newly flagged ones, then counts the type's flagged and flaggable ids
static void ccAnalyzeItemComplete(int ca, int& in, int& tn, int& nnum, int& mnum)
{
    int i;
    int idx;
    ccItemList* il;
    int mn;

    mn = ccGetItemCompleteCategoryNum(ca);
    if (mn <= 0) {
        return;
    }

    if (ca == -2) {
        il = saveData->GetItemList(0);
        for (i = 0; i < 40; i++) {
            if (il->category == 10 && il->id >= 0 && !ccCheckItemCompleteExcept(ca, il->id) && !saveData4->CheckItemComplete(ca, il->id)) {
                in++;
                saveData4->SetItemComplete(ca, il->id);
            }

            if (il->category == 13 && il->id >= 0) {
                idx = il->id + 24;
                if (!ccCheckItemCompleteExcept(ca, idx) && !saveData4->CheckItemComplete(ca, idx)) {
                    in++;
                    saveData4->SetItemComplete(ca, idx);
                }
            }

            il++;
        }

        il = saveData->plItemList;
        for (i = 0; i < 99; i++) {
            if (il->category == 10 && il->id >= 0 && !ccCheckItemCompleteExcept(ca, il->id) && !saveData4->CheckItemComplete(ca, il->id)) {
                tn++;
                saveData4->SetItemComplete(ca, il->id);
            }

            if (il->category == 13 && il->id >= 0) {
                idx = il->id + 24;
                if (!ccCheckItemCompleteExcept(ca, idx) && !saveData4->CheckItemComplete(ca, idx)) {
                    tn++;
                    saveData4->SetItemComplete(ca, idx);
                }
            }

            il++;
        }
    }
    else if (ca == -3) {
        char* iil;

        iil = saveData->GetImpItemList();
        iil += 26;
        for (i = 26; i <= 41; i++) {
            if (*iil > 0) {
                idx = i - 26;
                if (!saveData4->CheckItemComplete(ca, idx)) {
                    in++;
                    saveData4->SetItemComplete(ca, idx);
                }
            }

            iil++;
        }
    }
    else if (ca == -4) {
        char* iil;

        iil = saveData->impItemList;
        for (i = 0; i <= 11; i++) {
            if (*iil > 0 && !saveData4->CheckItemComplete(ca, i)) {
                in++;
                saveData4->SetItemComplete(ca, i);
            }

            iil++;
        }
    }
    else {
        il = saveData->GetItemList(0);
        for (i = 0; i < 40; i++) {
            if (il->category == ca && il->id >= 0 && !ccCheckItemCompleteExcept(ca, il->id) && !saveData4->CheckItemComplete(ca, il->id)) {
                in++;
                saveData4->SetItemComplete(ca, il->id);
            }

            il++;
        }

        il = saveData->plItemList;
        for (i = 0; i < 99; i++) {
            if (il->category == ca && il->id >= 0 && !ccCheckItemCompleteExcept(ca, il->id) && !saveData4->CheckItemComplete(ca, il->id)) {
                tn++;
                saveData4->SetItemComplete(ca, il->id);
            }

            il++;
        }
    }

    for (i = 0; i < mn; i++) {
        if (!ccCheckItemCompleteExcept(ca, i)) {
            if (saveData4->CheckItemComplete(ca, i)) {
                nnum++;
            }

            mnum++;
        }
    }
}
#endif
#endif

#if defined(VERSION_KR) || defined(VERSION_PAL)
static char* menuFaceCcsList[44] = {
    "xwin_f00",     "TEX_xwin_f00", "xwin_f00",     "TEX_xwin_f01", "xwin_f00",     "TEX_xwin_f02", "xwin_f00",     "TEX_xwin_f03", "xwin_f00",
    "TEX_xwin_f04", "xwin_f00",     "TEX_xwin_f05", "xwin_f00",     "TEX_xwin_f06", "xwin_f00",     "TEX_xwin_f07", "xwin_f00",     "TEX_xwin_f08",
    "xwin_f00",     "TEX_xwin_f09", "xwin_f00",     "TEX_xwin_f10", "xwin_f00",     "TEX_xwin_f11", "xwin_f00",     "TEX_xwin_f12", "xwin_f00",
    "TEX_xwin_f13", "xwin_f00",     "TEX_xwin_f14", "xwin_f00",     "TEX_xwin_f15", "xwin_f00",     "TEX_xwin_f16", "xwin_f00",     "TEX_xwin_f17",
    "xwin_f00",     "TEX_xwin_f19", "xwin_f00",     "TEX_xwin_f20", "xwin_f00",     "TEX_xwin_f21", "xwin_f00",     "TEX_xwin_f18",
};
#else
static char* menuFaceCcsList[38] = {
    "xwin_f00", "TEX_xwin_f00", "xwin_f00", "TEX_xwin_f01", "xwin_f00", "TEX_xwin_f02", "xwin_f00", "TEX_xwin_f03", "xwin_f00", "TEX_xwin_f04",
    "xwin_f00", "TEX_xwin_f05", "xwin_f00", "TEX_xwin_f06", "xwin_f00", "TEX_xwin_f07", "xwin_f00", "TEX_xwin_f08", "xwin_f00", "TEX_xwin_f09",
    "xwin_f00", "TEX_xwin_f10", "xwin_f00", "TEX_xwin_f11", "xwin_f00", "TEX_xwin_f12", "xwin_f00", "TEX_xwin_f13", "xwin_f00", "TEX_xwin_f14",
    "xwin_f00", "TEX_xwin_f15", "xwin_f00", "TEX_xwin_f16", "xwin_f00", "TEX_xwin_f17", "xwin_f00", "TEX_xwin_f18",
};
#endif

// The last pair is the player portrait before color selection.
static char** ccCheckMenuFaceName(int num)
{
    if (num == 0 && !saveData->plcol) {
#if defined(VERSION_KR) || defined(VERSION_PAL)
        num = 21;
#else
        num = 18;
#endif
    }
    return &menuFaceCcsList[num * 2];
}

static char** ccCheckMenuFaceNameParty(int num)
{
    int id;

    id = ccPartyManager.GetMemberID(num);
    if (id == -1) {
        return 0;
    }

    if (id == 0 && !saveData->plcol) {
#if defined(VERSION_KR) || defined(VERSION_PAL)
        id = 21;
#else
        id = 18;
#endif
    }
    return &menuFaceCcsList[id * 2];
}

// Colour of a stat against its base
int ccGetParamColor(int n0, int n1)
{
    int col;

#ifndef VERSION_JP
    if (n0 > 990) {
        n0 = 990;
    }
    if (n1 > 990) {
        n1 = 990;
    }
#endif

    if (n0 > n1) {
        col = 20;
    }
    else if (n0 < n1) {
        col = 23;
    }
    else {
        col = 7;
    }

    return col;
}

// Gauge colour by fill percentage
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

#if defined(VERSION_KR) || defined(VERSION_PAL)
static char* spcAnmTbl[21] = {
    "ANM_ctu1nut2", "ANM_cbu3nut2", "ANM_cbu4nut2", "ANM_cbu2nut2", "ANM_chb2nut2", "ANM_cla1nut2", "ANM_cbu1nut2",
    "ANM_ctu3nut2", "ANM_cha1nut2", "ANM_cwm3nut2", "ANM_cwm1nut2", "ANM_ctu2nut2", "ANM_cbu5nut2", "ANM_cla2nut2",
    "ANM_cha2nut2", "ANM_chb1nut2", "ANM_cwm4nut2", "ANM_cwm2nut2", "ANM_cwm5nut2", "ANM_cha3nut2", "ANM_ctu4nut2",
};
#else
static char* spcAnmTbl[18] = {
    "ANM_ctu1nut2", "ANM_cbu3nut2", "ANM_cbu4nut2", "ANM_cbu2nut2", "ANM_chb2nut2", "ANM_cla1nut2", "ANM_cbu1nut2", "ANM_ctu3nut2", "ANM_cha1nut2",
    "ANM_cwm3nut2", "ANM_cwm1nut2", "ANM_ctu2nut2", "ANM_cbu5nut2", "ANM_cla2nut2", "ANM_cha2nut2", "ANM_chb1nut2", "ANM_cwm4nut2", "ANM_cwm2nut2",
};
#endif
#ifdef VERSION_JP
static char* spcDmyTbl[3] = { "OBJ_dmy_spc0", "OBJ_dmy_spc1", "OBJ_dmy_spc2" };
#else
static char* spcDmyTbl[3] = {
    "OBJ_dmy_spc0",
    "OBJ_dmy_spc1",
    "OBJ_dmy_spc2",
};
#endif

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

static inline int LayerReady(ccLayer* layer)
{
    if (layer->flipFlag > 0) {
        return 0;
    }
    else {
        return 1;
    }
}

// param: [0] draw switch, [1] party slot bits, [2] scene stream
static void ccThStrParty(ccTscb* tscb)
{
    ccStrParty* wk;
    int i;
    int strFlag;
    ccStream* strmccs;

    wk = new ccStrParty;
    for (i = 0; i < 3; i++) {
        wk->cmp[i] = 0;
        wk->anm[i] = 0;
    }

    tscb->mask |= 2;
    tscb->name = "STR PARTY";
    SetDeleteFunc(tscb, ccThStrPartyDelete, wk);
    strFlag = tscb->GetParamValue(1);
    strmccs = (ccStream*)tscb->GetParamValue(2);
    while (!(strmccs->state & 8)) {
        tscb->Breath(1);
    }

    {
        int dn;
        int i;
        ccChar* ch;
        ccStream* ccs;

        dn = 0;
        for (i = 0; i < 3; i++) {
            if (strFlag & (1 << i)) {
                ch = ccPartyManager.GetMemberChar(i);
                if (ch) {
                    ccs = ch->ccsc;
                    wk->cmp[i] = new ccClump((ccClumpChunk*)ccs->GetChunkAdrsF("CMP_trall", 0));
                    wk->anm[i] = new ccAnm;
                    wk->anm[i]->ApplyClump(wk->cmp[i], ccs);
                    wk->anm[i]->SetAnm((ccAnmChunk*)ccs->GetChunkAdrsF(spcAnmTbl[ch->base->id], 0), 0);
                    wk->anm[i]->AnimateForward();
                    wk->anm[i]->SetShadowSw(0);
                    dn++;
                }
            }
        }
    }

    for (;;) {
        tscb->Breath(1);
#if defined(VERSION_KR) || defined(VERSION_PAL)
        if (!strPtr || !ccStream::GetCCSAdrs(strmccs) || !(strmccs->state & 0x40)) {
            break;
        }
#else
        if (!ccStream::GetCCSAdrs(strmccs) || !(strmccs->state & 0x40)) {
            break;
        }
#endif

        if (strmccs->defaultLayer) {
            if (!LayerReady(strmccs->defaultLayer)) {
                continue;
            }

            ccLayer::active = strmccs->defaultLayer;
        }

        switch (tscb->param[0]) {
        case 0:
            break;
        case 1: {
            int pn;
            int i;
            ccObj* obj;

            ccDrawEnv::active = strmccs->drawEnv;
            pn = 0;
            for (i = 0; i < 3; i++) {
                if (wk->anm[i]) {
                    obj = (ccObj*)strmccs->GetSubstAdrsF(spcDmyTbl[pn], 0);
                    if (obj) {
#if defined(VERSION_KR) || defined(VERSION_PAL)
                        int sfn;
#endif
                        sceVu0CopyMatrix(wk->anm[i]->matrix, obj->matrix);
#if defined(VERSION_KR) || defined(VERSION_PAL)
                        sfn = ccGetStreamFrame();
                        // Stream 0x67 grows the party in from frame 70
                        if (tscb->param[3] == 0x67) {
                            float sc;
                            sceVu0FMATRIX m;

                            sc = sfn;
                            sc -= 70.0f;
                            if (sc < 0.0f) {
                                sc = 0.0f;
                            }

                            sc *= 2.0f;
                            sc += 40.0f;
                            if (!(sc < 100.0f)) {
                                sc = 100.0f;
                            }

                            sceVu0UnitMatrix(m);
                            m[0][0] = 1.0f;
                            m[1][1] = 1.0f;
                            m[2][2] = sc / 100.0f;
                            sceVu0MulMatrix(wk->anm[i]->matrix, wk->anm[i]->matrix, m);
                        }
#endif
                        wk->anm[i]->AnimateForward();
                        wk->anm[i]->UpdateLWMatrix();
#if defined(VERSION_KR) || defined(VERSION_PAL)
                        // and fades it out into fog from frame 410
                        if (tscb->param[3] == 0x67) {
                            float fr;

                            fr = sfn;
                            fr -= 410.0f;
                            if (fr < 0.0f) {
                                fr = 0.0f;
                            }

                            if (!(fr <= 40.0f)) {
                                fr = 40.0f;
                            }

                            fr = 80.0f - 2.0f * fr;
                            ccDrawEnv::active->SetFogBlend(fr, 0x103090);
                            wk->anm[i]->Draw();
                            ccDrawEnv::active->ResetFogBlend();
                        }
                        else {
                            wk->anm[i]->Draw();
                        }
#else
                        wk->anm[i]->Draw();
#endif
                    }

                    pn++;
                }
            }
            break;
        }
        }
    }

    for (;;) {
        tscb->Breath(1);
    }
}
