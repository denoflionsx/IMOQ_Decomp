#line 2 "D:\\usr\\RpgUS\\prog\\source\\NameEntry.h"
#ifndef SOURCE_NAMEENTRY_H
#define SOURCE_NAMEENTRY_H

#include "source/NameCodeTbl.h"
#include "source/cur_xy.h"

class ccLayer;
class ccKanji;
class ExtCutInData;
class ccMenuWindow;
class ccFacePanel;

#ifdef VERSION_JP
typedef char NameBuf[18];
#elif defined(VERSION_KR)
typedef char NameBuf[20];

class HangulCode {
public:
    /* 0x00 */ unsigned short ncode;
    /* 0x02 */ unsigned short pcode;
    /* 0x04 */ unsigned short dcode;
    /* 0x06 */ char lst[8];
    /* 0x10 */ int index;
    /* 0x14 */ int result;

    void Init();
    void InputCode(unsigned short code);
    void DeleteCode();
    unsigned short Analyze(int ln0, int ln1, int ln2);
    unsigned short Lnum2Code(int lnum);
    int Code2Lnum(unsigned short code);
}; /* size 0x18 */
#else
typedef char NameBuf[20];
#endif

class NameEntry_Control {
public:
    /* 0x000 */ short m_NowMode;
    /* 0x002 */ short m_TmpNowMode;
    /* 0x004 */ int m_NO;
    /* 0x008 */ NameBlock* m_Blockbuf;
    /* 0x00C */ NameBlockL* m_Blockbuf_L;
    /* 0x010 */ NameBuf m_MyName;
    /* 0x024, JP 0x022 */ NameBuf m_SurName;
    /* 0x038, JP 0x034 */ NameBuf m_GameName;
    /* 0x04C, JP 0x046 */ NameBuf m_TempName;
    /* 0x060, JP 0x058 */ NameBuf m_TrueName;
    /* 0x074, JP 0x06A */ NameBuf m_TrueSurName;
    /* 0x088, JP 0x07C */ NameBuf m_TrueGameName;
    /* 0x09C, JP 0x08E */ NameBlockL m_EntryName;
    /* 0x0C2, JP 0x0B4 */ NameBlockL m_EntrySurName;
    /* 0x0E8, JP 0x0DA */ NameBlockL m_EntryGameName;
    /* 0x10E, JP 0x100 */ short m_NameNum;
    /* 0x110, JP 0x102 */ short m_Pushflg;
    /* 0x112, JP 0x104 */ short m_Pushcnt;
    /* 0x114, JP 0x106 */ short m_RepeatCount;
    /* 0x118, JP 0x108 */ ccLayer* m_KanjiLayer;
    /* 0x11C, JP 0x10C */ ccKanji* m_menu;
    /* 0x120, JP 0x110 */ ccKanji* m_List;
    /* 0x124, JP 0x114 */ ccKanji* m_EnterEnd;
    /* 0x128, JP 0x118 */ ccKanji* m_KanjiList;
    /* 0x12C, JP 0x11C */ ccKanji* m_kanjiName;
    /* 0x130, JP 0x120 */ ccKanji* m_Info;
    /* 0x134, JP 0x124 */ ccKanji* m_NameInfo;
    /* 0x138, JP 0x128 */ ccKanji* m_RealName;
    /* 0x13C, JP 0x12C */ ccKanji* m_NamePrev;
    /* 0x140, JP 0x130 */ ccKanji* m_KanjiInfo;
    /* 0x144, JP 0x134 */ ccKanji* m_DamyList;
    /* 0x148, JP 0x138 */ short m_SW;
    /* 0x14C, JP 0x13C */ CUR_XY m_CurPos;
    /* 0x154, JP 0x144 */ CUR_XY m_Max;
    /* 0x15C, JP 0x14C */ CUR_XY m_Min;
    /* 0x164, JP 0x154 */ CUR_XY m_tempCur;
    /* 0x16C, JP 0x15C */ CUR_XY m_DispCurPos;
    /* 0x174, JP 0x164 */ CUR_XY m_DispMax;
    /* 0x17C, JP 0x16C */ CUR_XY m_ListPos;
    /* 0x184, JP 0x174 */ CUR_XY m_EnterEndPos;
    /* 0x18C, JP 0x17C */ CUR_XY m_NamePos;
    /* 0x194, JP 0x184 */ CUR_XY m_ModePos;
    /* 0x19C, JP 0x18C */ CUR_XY m_InfoPos;
    /* 0x1A4, JP 0x194 */ CUR_XY m_MsgInfoPos;
    /* 0x1AC, JP 0x19C */ CUR_XY m_AffPos;
    /* 0x1B4, JP 0x1A4 */ CUR_XY m_F_AffPos;
    /* 0x1BC, JP 0x1AC */ CUR_XY m_NameInfoPos;
    /* 0x1C4, JP 0x1B4 */ CUR_XY m_NamePrevPos;
    /* 0x1CC, JP 0x1BC */ CUR_XY m_KanjiInfoPos;
    /* 0x1D4, JP 0x1C4 */ CUR_XY m_FacePos;
    /* 0x1DC, JP 0x1CC */ int m_hi;
    /* 0x1E0, JP 0x1D0 */ short ReserveACT;
    /* 0x1E2, JP 0x1D2 */ char m_cbuf[3];
    /* 0x1E8, JP 0x1D8 */ int m_XY;
    /* 0x1EC, JP 0x1DC */ unsigned char Cur_SW;
    /* 0x1F0, JP 0x1E0 */ int m_TmpX;
    /* 0x1F4, JP 0x1E4 */ short m_dialog;
    /* 0x1F8, JP 0x1E8 */ int m_Transparency;
    /* 0x1FC, JP 0x1EC */ int m_SubTrans;
    /* 0x200, JP 0x1F0 */ int m_winTrans;
    /* 0x204, JP 0x1F4 */ int m_KanjiFlg;
    /* 0x208, JP 0x1F8 */ int m_ChangeFLg;
    /* 0x20C, JP 0x1FC */ int m_InfoCount;
    /* 0x210, JP 0x200 */ int m_Play_Lock;
    /* 0x214, JP 0x204 */ int m_Move_Lock;
    /* 0x218, JP 0x208 */ short m_ALL_Lock;
    /* 0x21A, JP 0x20A */ short m_NameFlg;
    /* 0x21C, JP 0x20C */ int m_Err;
    /* 0x220, JP 0x210 */ int m_winFlg;
    /* 0x224, JP 0x214 */ int m_TimeCount;
    /* 0x228, JP 0x218 */ int m_switch;
    /* 0x22C, JP 0x21C */ short m_StrMaxNum;
    /* 0x22E, JP 0x21E */ unsigned char m_ExKanjiLock;
    /* 0x230, JP 0x220 */ short m_MainAct;
    /* 0x232, JP 0x222 */ short m_TempMainAct;
    /* 0x234, JP 0x224 */ short m_KanjiAct;
    /* 0x236, JP 0x226 */ short m_CurAct;
    /* 0x238, JP 0x228 */ short m_TmpCurAct;
    /* 0x23A, JP 0x22A */ short m_NameAct;
    /* 0x23C, JP 0x22C */ short m_WinAct;
    /* 0x23E, JP 0x22E */ short m_TmpWinAct;
    /* 0x240, JP 0x230 */ short m_Q_Act;
    /* 0x242, JP 0x232 */ short m_Tlans_Act;
    /* 0x244, JP 0x234 */ int* m_ListNum;
    /* 0x248, JP 0x238 */ int* m_KanjiCordNum;
    /* 0x24C, JP 0x23C */ int m_BreakNum;
    /* 0x250, JP 0x240 */ int m_MaxLine;
    /* 0x254, JP 0x244 */ int m_RemitLine;
    /* 0x258, JP 0x248 */ ExtCutInData* m_dat;
    /* 0x25C, JP 0x24C */ ccMenuWindow* m_Windows;
    /* 0x260, JP 0x250 */ ccMenuWindow* m_WinWaku;
    /* 0x264, JP 0x254 */ ccFacePanel* m_Face;
#ifdef VERSION_KR
    /* 0x268 */ HangulCode m_HangulCode;
#endif

    int Main();
    void MoveCur();
    void NormalMoveCur();
    void MenuMoveCUr();
    void EXMoveCur(int key, int Cur_SW);
    void DiaMoveCur();
    void InfoMoveCur();
    int CheckSpace();
    void SetSaveData();
    void NameSelSet();
    void SelName();
    void AllTlans();
    void DrawWindow();
    void KanjiDraw();
    void DrawCur();
    void JudgmentProcess();
    int CheckName(NameBuf* TmpName, int NameAct);
    void SetBufBlock();
    void CutInBlock(char* cblk, int point);
    NameEntry_Control();
    ~NameEntry_Control();
    void Init();
    void Delete();
    void SetALLPos();
    void SearchPoint();
    void InitCurXY(CUR_XY& xypos);
    void ChangeACT();
#ifdef VERSION_KR
    unsigned char CurRepeat(unsigned int key);
    void ChangeMode(int mode);
#elif defined(VERSION_PAL)
    void ChangeMode(int mode);
    unsigned char CurRepeat(unsigned int key);
#else
    unsigned char CurRepeat(unsigned int key);
#endif
    void SetNameOne();
    void PlayNameOne();
    void SetNameTwo();
    void PlayNameTwo();
    void SetNameThree();
    void PlayNameThree();
    void SetStartInfoMsg();
    void PlayStartInfoMsg();
    void SetInfoMsg();
    void PlayInfoMsg();
    void SetKana();
    void PlayKana();
    void SetHira();
    void PlayHira();
    void SetEigo();
    void PlayEigo();
#ifdef VERSION_PAL
    void SetLatin();
    void PlayLatin();
#endif
    void SetKanji();
    void PlayKanji();
    void SubSetKanji(int mode);
    void SetKigou();
    void PlayKigou();
#ifdef VERSION_KR
    void SetHangul();
    void PlayHangul();
    void SubSetHangul();
    void NameSelSetHangul();
#elif defined(VERSION_US) || defined(VERSION_JP)
    void SetReserveACT();
#endif
}; /* size 0x268, JP 0x258, KR 0x280 */
#ifdef VERSION_JP
typedef char check_size_NameEntry_Control[sizeof(NameEntry_Control) == 0x258 ? 1 : -1];
#elif defined(VERSION_KR)
typedef char check_size_NameEntry_Control[sizeof(NameEntry_Control) == 0x280 ? 1 : -1];
#else
typedef char check_size_NameEntry_Control[sizeof(NameEntry_Control) == 0x268 ? 1 : -1];
#endif

class ExtCutInData {
public:
    /* 0x0 */ int Wid;
    /* 0x4 */ int NullFlg;
    /* 0x8 */ int ResetFlg;
}; /* size 0xC */

#endif
