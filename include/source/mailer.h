#line 2 "D:\\usr\\RpgUS\\prog\\source\\mailer.h"
#ifndef SOURCE_MAILER_H
#define SOURCE_MAILER_H

#include "msl_vector.h"
#include "source/rect.h"
#include "system/syslayer.h"

class ccAnm;
class ccClump;
class ccStream;
class ccMask;
class ccKanji;
class ccMailData;
class ccReMailData;

class MailList_control {
public:
    /* 0x0 */ ccAnm* Mailview;
    /* 0x4 */ char* MailviewList;
    /* 0x8 */ ccClump* NowPhot;
    /* 0xC */ ccClump* OldPhot;
#if defined(VERSION_KR) || defined(VERSION_PAL)
    /* 0x10 */ char* PhotName[30];
#else
    /* 0x10 */ char* PhotName[27];
#endif
    /* 0x7C, KR/PAL 0x88 */ ccStream* Tempstream;
    /* 0x80, KR/PAL 0x8C */ int PrePos;
    /* 0x84, KR/PAL 0x90 */ int Predel;
    /* 0x88, KR/PAL 0x94 */ int MinMax;
    /* 0x8C, KR/PAL 0x98 */ int RePos;
    /* 0x90, KR/PAL 0x9C */ int Redel;
    /* 0x94, KR/PAL 0xA0 */ int shiftRemit;
    /* 0x98, KR/PAL 0xA4 */ int UpRemit;
    /* 0x9C, KR/PAL 0xA8 */ float IconScale;
    /* 0xA0, KR/PAL 0xAC */ unsigned char IconSFlg;
    /* 0xA2, KR/PAL 0xAE */ signed short NewMailNum;
    /* 0xA4, KR/PAL 0xB0 */ int ResNo;
    /* 0xA8, KR/PAL 0xB4 */ int checkNo;
    /* 0xAC, KR/PAL 0xB8 */ int lock;
    /* 0xB0, KR/PAL 0xBC */ int ResMode;
    /* 0xB4, KR/PAL 0xC0 */ int PreResMode;
    /* 0xB8, KR/PAL 0xC4 */ int PreResPos;
    /* 0xBC, KR/PAL 0xC8 */ unsigned char ChangePhotFlg;
    /* 0xBD, KR/PAL 0xC9 */ unsigned char ResW_RDEL_Flg;
    /* 0xBE, KR/PAL 0xCA */ unsigned char ResW_DEL_Flg;
    /* 0xC0, KR/PAL 0xCC */ signed short RepeatCount;
    /* 0xC4, KR/PAL 0xD0 */ ccMask* mask;
    /* 0xC8, KR/PAL 0xD4 */ std::vector<ccMailData*> NEWmaillist;
    /* 0xD4, KR/PAL 0xE0 */ std::vector<ccMailData*> maillist;
    /* 0xE0, KR/PAL 0xEC */ ccLayer* kanjiLayer;
    /* 0xE4, KR/PAL 0xF0 */ ccLayer* resLayer;
    /* 0xE8, KR/PAL 0xF4 */ ccLayer* reskLayer;
    /* 0xEC, KR/PAL 0xF8 */ int counter;
    /* 0xF0, KR/PAL 0xFC */ int mailnumber;
    /* 0xF4, KR/PAL 0x100 */ int Numremit;
    /* 0xF8, KR/PAL 0x104 */ ccKanji* kMail;
    /* 0xFC, KR/PAL 0x108 */ ccKanji* kanji;
    /* 0x100, KR/PAL 0x10C */ ccKanji* reskanji;
    /* 0x104, KR/PAL 0x110 */ ccKanji* ResSen;
    /* 0x108, KR/PAL 0x114 */ ccMask* resmask;
    /* 0x10C, KR/PAL 0x118 */ char** sentence;
    /* 0x110, KR/PAL 0x11C */ char** ResSentence;
    /* 0x114, KR/PAL 0x120 */ int ResubMode;
    /* 0x118, KR/PAL 0x124 */ int preMode;
    /* 0x11C, KR/PAL 0x128 */ int MailMode;
    /* 0x120, KR/PAL 0x12C */ int reflg;
    /* 0x124, KR/PAL 0x130 */ int alpha;
    /* 0x128, KR/PAL 0x134 */ int mailNO;
    /* 0x12C, KR/PAL 0x138 */ int pushflg;
    /* 0x130, KR/PAL 0x13C */ int pushcnt;
    /* 0x134, KR/PAL 0x140 */ int damyflg;
    /* 0x138, KR/PAL 0x144 */ ccMailData* mail;
    /* 0x13C, KR/PAL 0x148 */ RECT scrsize;
    /* 0x14C, KR/PAL 0x158 */ RECT laysize;
    /* 0x15C, KR/PAL 0x168 */ RECT ressize;
    /* 0x16C, KR/PAL 0x178 */ RECT reLaysize;
#ifndef VERSION_JP
    /* 0x188, US 0x17C */ ccKanji* tmp_ResSen;
    /* 0x18C, US 0x180 */ char** tmp_ResSentence;
#endif
    /* 0x190, US 0x184, JP 0x17C */ ccKanji* InfoKanji;
    /* 0x194, US 0x188, JP 0x180 */ ccKanji* MailnumKanji;

    int MainMailer();
    MailList_control();
    ~MailList_control();
    void SetBack(ccStream* ccsc, ccLayer* layer, ccMask* mask1);
    void DrawBack();
    void TimeAlphaCurDraw(int x, int y, int Modeflg, ccMask* MaskData);
    unsigned char CurRepeat(unsigned int key);
    void SetPhot();
    void SetResPhot();
    void Resetmail();
    int AddMailList();
    ccMailData* MailList();
    void SetMailData(ccMailData* mail);
    void SetMailData(ccReMailData* mail);
#ifndef VERSION_JP
    unsigned char TempResDataDel();
#endif
    void WriteMail(int pos, ccMailData* mail);
    void WriteMail(int pos, ccReMailData* mail);
    void WriteTitle(int breakRemit);
    void PreviewMail(ccMailData* mail);
    void ReplyMail(ccMailData* mail);
    void ReplyMailDel(ccMailData* mail);
    void SubReplyMail(ccMailData* Mail);
    int ResWindow_Control(ccMailData* mail);
    void PreviewRes(ccReMailData* mail, int flg);
    void SetA(ccKanji* kanji, int alpha);
    void ResWindow(RECT* SetSize, int Sety);
    void SetLength(int breakRemit);
    void SetLength(int pos, int breakRemit, ccMailData* mail);
    void SetLength(int pos, int breakRemit, ccReMailData* mail);
    void MoveLine();
    void MoveLine(int& pos, int line);
    int ReplyList(ccMailData* mail, int ResNo);
    void CheckList(int CheckNo);
    int InfoWindow();
    void InfoWindowEnd();
    int FlgCheck(ccMailData* flgmail);

    ccKanji* ResKanji()
    {
        return reskanji;
    }

    void SetViewFrame(ccLayer* l, float x, float y, float w, float h, float ay)
    {
        l->SetFrame(x, y, w, h, w / 2.0f, h / 2.0f, 1.0f, ay);
    }

    void SetViewFrameAx(ccLayer* l, float x, float y, float w, float h, float ax, float ay)
    {
        l->SetFrame(x, y, w, h, w / 2.0f, h / 2.0f, ax, ay);
    }
}; /* size 0x198, US 0x18C, JP 0x184 */
#ifdef VERSION_JP
typedef char check_size_MailList_control[sizeof(MailList_control) == 0x184 ? 1 : -1];
#elif defined(VERSION_US)
typedef char check_size_MailList_control[sizeof(MailList_control) == 0x18C ? 1 : -1];
#else
typedef char check_size_MailList_control[sizeof(MailList_control) == 0x198 ? 1 : -1];
#endif

#endif
