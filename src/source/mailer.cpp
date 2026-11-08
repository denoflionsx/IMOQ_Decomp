#define CCCOORD_TRANSPARENCY
#define CCCLUMP_STREAM_CTOR
#define CCSAVEDATA_MAIL
#define MSL_VECTOR_INSERT
#include "include_asm.h"
// Inline all three vector destructor levels.
#pragma inline_depth(4)
#include "msl_vector.h"
#include "string.h"
#include "stdio.h"
#include "source/ccSaveData.h"
#include "source/dtmenu.h"
#include "source/mailtbl.h"
#include "source/sndlib.h"
#include "system/font.h"
#include "system/libcc3d.h"
#include "system/libcc3d_clump.h"
#include "system/libccs.h"
#include "system/libccs2.h"
#include "system/sprite.h"
#include "system/syslayer.h"
#include "system/syslayer_ctor.h"
#include "system/sysview.h"
#include "system/system.h"

inline ccClump::ccClump(ccStream* ccsc, char* name)
{
    Init(static_cast<ccClumpChunk*>(ccsc->GetChunkAdrsF(name, 0)));
}

class RECT {
public:
    /* 0x00 */ float x;
    /* 0x04 */ float y;
    /* 0x08 */ float hi;
    /* 0x0C */ float wid;
}; /* size 0x10 */

class MailList_control {
public:
    /* 0x0 */ ccAnm* Mailview;
    /* 0x4 */ char* MailviewList;
    /* 0x8 */ ccClump* NowPhot;
    /* 0xC */ ccClump* OldPhot;
    /* 0x10 */ char* PhotName[27];
    /* 0x7C */ ccStream* Tempstream;
    /* 0x80 */ int PrePos;
    /* 0x84 */ int Predel;
    /* 0x88 */ int MinMax;
    /* 0x8C */ int RePos;
    /* 0x90 */ int Redel;
    /* 0x94 */ int shiftRemit;
    /* 0x98 */ int UpRemit;
    /* 0x9C */ float IconScale;
    /* 0xA0 */ unsigned char IconSFlg;
    /* 0xA2 */ signed short NewMailNum;
    /* 0xA4 */ int ResNo;
    /* 0xA8 */ int checkNo;
    /* 0xAC */ int lock;
    /* 0xB0 */ int ResMode;
    /* 0xB4 */ int PreResMode;
    /* 0xB8 */ int PreResPos;
    /* 0xBC */ unsigned char ChangePhotFlg;
    /* 0xBD */ unsigned char ResW_RDEL_Flg;
    /* 0xBE */ unsigned char ResW_DEL_Flg;
    /* 0xC0 */ signed short RepeatCount;
    /* 0xC4 */ ccMask* mask;
    /* 0xC8 */ std::vector<ccMailData*> NEWmaillist;
    /* 0xD4 */ std::vector<ccMailData*> maillist;
    /* 0xE0 */ ccLayer* kanjiLayer;
    /* 0xE4 */ ccLayer* resLayer;
    /* 0xE8 */ ccLayer* reskLayer;
    /* 0xEC */ int counter;
    /* 0xF0 */ int mailnumber;
    /* 0xF4 */ int Numremit;
    /* 0xF8 */ ccKanji* kMail;
    /* 0xFC */ ccKanji* kanji;
    /* 0x100 */ ccKanji* reskanji;
    /* 0x104 */ ccKanji* ResSen;
    /* 0x108 */ ccMask* resmask;
    /* 0x10C */ char** sentence;
    /* 0x110 */ char** ResSentence;
    /* 0x114 */ int ResubMode;
    /* 0x118 */ int preMode;
    /* 0x11C */ int MailMode;
    /* 0x120 */ int reflg;
    /* 0x124 */ int alpha;
    /* 0x128 */ int mailNO;
    /* 0x12C */ int pushflg;
    /* 0x130 */ int pushcnt;
    /* 0x134 */ int damyflg;
    /* 0x138 */ ccMailData* mail;
    /* 0x13C */ RECT scrsize;
    /* 0x14C */ RECT laysize;
    /* 0x15C */ RECT ressize;
    /* 0x16C */ RECT reLaysize;
    /* 0x17C */ ccKanji* tmp_ResSen;
    /* 0x180 */ char** tmp_ResSentence;
    /* 0x184 */ ccKanji* InfoKanji;
    /* 0x188 */ ccKanji* MailnumKanji;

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
    unsigned char TempResDataDel();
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
}; /* size 0x18C */
typedef char check_size_MailList_control[sizeof(MailList_control) == 0x18C ? 1 : -1];

static char* STR_YES = "YES\0";
static char* STR_NO = "NO\0";
static char* STR_NORES = "Don't reply\0";
static char* STR_SEND_COMP = "Reply sent.\0";
static char* STR_SEL_REMAIL = "Choose reply e-mail.\0";
static char* STR_SEND_MAIL = "Send e-mail?\0";
static char* STR_NEWMAIL = "You have new mail.\0";
static char* STR_MAIL = "You have \0 new mail.\0No new mail.\0 new mails.\0";

#include "source/namemsg.h"

static inline void SetViewFrame(ccLayer* l, float x, float y, float w, float h)
{
    l->view->SetFrame(x, y, w, h, w / 2.0f, h / 2.0f, 1.0f, 0.85714287f);
}

static inline float GetTransparency(ccCoord* c)
{
    if (c->flag & 1) {
        return c->_GetTransparency();
    }
    return c->worldtp;
}

static inline void SetLayer(ccSprite* s, ccLayer* l)
{
    s->layer = l;
}

static inline void ClearCtrl(ccSprite* s, int flag)
{
    s->ctrl &= ~flag;
}

static inline void SetMatrixPos(ccCoord* c, float* pos)
{
    sceVu0UnitMatrix(c->matrix);
    sceVu0TransMatrix(c->matrix, c->matrix, pos);
    c->matCalcSW = 1;
}

static inline void SetTexSize(ccSprite* s, int u, int v)
{
    s->su = u;
    s->sv = v;
}

static inline void SetScale(ccSprite* s, float w, float h)
{
    s->sx = w;
    s->sy = h;
}

static inline float Div(float a, float b)
{
    return a / b;
}


int MailList_control::MainMailer()
{
    int replyflg;
    ccMailData* tempmail;
    int m;

    switch (MailMode) {
    case 0:
        if (maillist.size() == 0) {
            if ((ccSys->pad[0].push & saveData->assignPADcancel) && dtMenu->CheckMenuType() == -1) {
                MailMode = 4;
                return 0;
            }
            return 0;
        }
        ccSeOn(5);
        SetPhot();
        kanji = new ccKanji[Numremit * 2];
        MailMode = 1;
        for (m = 0; m < Numremit * 2; m++) {
            SetLayer(&kanji[m], kanjiLayer);
            kanji[m].SetColor(7);
        }
    case 1:
        tempmail = MailList();
        if (tempmail) {
            mail = tempmail;
            replyflg = FlgCheck(mail);
        }
        break;
    case 2:
        PreviewMail(mail);
        break;
    case 3:
        ReplyMail(mail);
        break;
    case 4:
        Resetmail();
        return -1;
    }
    return 0;
}

#ifdef NON_MATCHING
MailList_control::MailList_control()
{
    int n;

    reflg = 0;
    mailnumber = 0;
    mail = 0;
    preMode = 5;
    MailMode = 1;
    mailNO = 0;
    pushflg = 0;
    pushcnt = 0;
    counter = 0;
    kanji = 0;
    Numremit = 14;
    Mailview = 0;
    kMail = 0;
    NowPhot = 0;
    OldPhot = 0;
    kMail = 0;
    sentence = 0;
    ResSentence = 0;
    ResSen = 0;
    shiftRemit = 9;
    UpRemit = 4;
    IconScale = 1.0f;
    IconSFlg = 1;
    NewMailNum = 0;
    reskanji = 0;
    RepeatCount = 30;
    tmp_ResSen = 0;
    tmp_ResSentence = 0;
    Resetmail();
    laysize.x = 167.0f;
    laysize.y = 70.0f;
    laysize.wid = 318.0f;
    laysize.hi = 250.0f;
    scrsize.x = 5.0f;
    scrsize.y = 0.0f;
    scrsize.wid = 4.0f;
    scrsize.hi = 224.0f;
    resLayer = new ccLayer(128, 0);
    reskLayer = new ccLayer(129, 0);
    ressize.x = 90.0f;
    ressize.y = 230.0f;
    ressize.wid = 224.0f;
    ressize.hi = 72.0f;
    reLaysize.x = 90.0f;
    reLaysize.y = 270.0f;
    reLaysize.wid = 224.0f;
    reLaysize.hi = 80.0f;
    SetViewFrame(resLayer, reLaysize.x, reLaysize.y, reLaysize.wid, reLaysize.hi);
    SetViewFrame(reskLayer, reLaysize.x, reLaysize.y, reLaysize.wid, reLaysize.hi);
    resmask = new ccMask(300, 0);
    resmask->layer = resLayer;
    resmask->SetTex("xddesk01", "TEX_xddcurs1", 1);
    InfoKanji = new ccKanji[1];
    for (n = 0; n < 1; n++) {
        InfoKanji[n].layer = resLayer;
        InfoKanji[n].SetColor(7);
    }
    MailnumKanji = new ccKanji;
    PhotName[0] = "CMP_xddphot01";
    PhotName[1] = "CMP_xddphot02";
    PhotName[2] = "CMP_xddphot03";
    PhotName[3] = "CMP_xddphot04";
    PhotName[4] = "CMP_xddphot05";
    PhotName[5] = "CMP_xddphot06";
    PhotName[6] = "CMP_xddphot07";
    PhotName[7] = "CMP_xddphot08";
    PhotName[8] = "CMP_xddphot09";
    PhotName[9] = "CMP_xddphot10";
    PhotName[10] = "CMP_xddphot11";
    PhotName[11] = "CMP_xddphot12";
    PhotName[12] = "CMP_xddphot13";
    PhotName[13] = "CMP_xddphot14";
    PhotName[14] = "CMP_xddphot15";
    PhotName[15] = "CMP_xddphot16";
    PhotName[16] = "CMP_xddphot17";
    PhotName[17] = "CMP_xddphot18";
    PhotName[18] = "CMP_xddphot19";
    PhotName[19] = "CMP_xddphot20";
    PhotName[20] = "CMP_xddphot21";
    PhotName[21] = "CMP_xddphot22";
    PhotName[22] = "CMP_xddphot23";
    PhotName[23] = "CMP_xddphot24";
    PhotName[24] = "CMP_xddphot25";
    PhotName[25] = "CMP_xddphot26";
    PhotName[26] = "CMP_xddphot27";
}
#else
INCLUDE_ASM("asm/desktop/nonmatchings/source/mailer", __ct__16MailList_controlFv);
#endif

MailList_control::~MailList_control()
{
    if (kanji) {
        delete[] kanji;
    }
    if (Mailview) {
        delete Mailview;
    }
    if (OldPhot) {
        delete OldPhot;
        OldPhot = 0;
    }
    if (NowPhot) {
        delete NowPhot;
        NowPhot = 0;
    }
    if (reskanji) {
        delete[] reskanji;
    }
    if (sentence) {
        delete[] sentence;
    }
    if (kMail) {
        delete[] kMail;
    }
    if (ResSentence) {
        delete[] ResSentence;
    }
    if (ResSen) {
        delete[] ResSen;
    }
    TempResDataDel();
    delete[] InfoKanji;
    delete MailnumKanji;
    delete resLayer;
    delete reskLayer;
    delete resmask;
}

#ifdef NON_MATCHING
void MailList_control::SetBack(ccStream* ccsc, ccLayer* layer, ccMask* mask1)
{
    mask = mask1;
    kanjiLayer = layer;
    SetViewFrame(kanjiLayer, laysize.x, laysize.y, laysize.wid, laysize.hi);
    MailnumKanji->layer = kanjiLayer;
    MailnumKanji->SetColor(7);
    MailviewList = "ANM_xddphot0";
    Mailview = new ccAnm;
    Mailview->SetAnm(ccsc, MailviewList, 0);
    Mailview->AnimateForward();
    Tempstream = ccsc;
}
#else
INCLUDE_ASM("asm/desktop/nonmatchings/source/mailer", SetBack__16MailList_controlFP8ccStreamP7ccLayerP6ccMask);
#endif

void MailList_control::DrawBack()
{
    ccObj* tmp;

    tmp = (ccObj*)Mailview->GetSubstAdrsF("OBJ_xddphoto", 0);
    if (NowPhot) {
        NowPhot->SetTransparency(GetTransparency(tmp));
        NowPhot->Draw();
    }
    if (Mailview) {
        Mailview->AnimateForward();
        Mailview->Draw();
    }
    mask->SendPacket();
    resmask->SendPacket();
}
#ifdef NON_MATCHING
void MailList_control::TimeAlphaCurDraw(int x, int y, int Modeflg, ccMask* MaskData)
{
    int TmpAlpha;
    int tp0;
    int tp1;
    int Sw;
    ccMask* TempMask;

    if (MaskData) {
        TempMask = MaskData;
    }
    else {
        TempMask = mask;
    }
    Sw = ccSys->GetFrameRate();
    if (Sw == 2) {
        TmpAlpha = ccSys->count & 0x7F;
        tp0 = 0x40;
        tp1 = 0x80;
    }
    else {
        TmpAlpha = (ccSys->count * 5) % 0xA0;
        tp0 = 0x50;
        tp1 = 0xA0;
    }
    if (TmpAlpha >= tp0) {
        TmpAlpha = tp1 - TmpAlpha;
    }
    if (Modeflg) {
        TempMask->SetAlpha((int)(48.0f + TmpAlpha));
        TempMask->SetTexPos(0, 0, 1);
        TempMask->SetSize(13, 10);
    }
    else {
        TempMask->SetAlpha((int)(48.0f + TmpAlpha));
        TempMask->SetTexPos(13, 0, 1);
        TempMask->SetSize(14, 11);
    }
    TempMask->SetPos(x, y);
    TempMask->MakePacket(0, 1);
    TempMask->SendPacket();
    TempMask->SetAlpha(0x80);
}
#else
INCLUDE_ASM("asm/desktop/nonmatchings/source/mailer", TimeAlphaCurDraw__16MailList_controlFiiiP6ccMask);
#endif


unsigned char MailList_control::CurRepeat(unsigned int key)
{
    if ((ccSys->pad[0].push & key) && dtMenu->CheckMenuType() == -1) {
        pushflg = 1;
        return 1;
    }
    if ((ccSys->pad[0].unpush & key) && dtMenu->CheckMenuType() == -1) {
        RepeatCount = 30;
        pushflg = 0;
        return 0;
    }
    if ((ccSys->pad[0].repeat & key) && dtMenu->CheckMenuType() == -1) {
        pushcnt++;
        if (pushcnt == RepeatCount) {
            RepeatCount = 9;
            pushcnt = 2;
            return 1;
        }
    }
    return 0;
}

void MailList_control::SetPhot()
{
    float pos[4];
    ccMailData* tempmail;

    tempmail = maillist.at(mailNO);
    if (OldPhot) {
        delete OldPhot;
        OldPhot = 0;
    }
    if (NowPhot == 0) {
        ccObj* tmp;

        NowPhot = new ccClump(Tempstream, PhotName[tempmail->fromNO]);
        tmp = (ccObj*)Mailview->GetSubstAdrsF("OBJ_xddphoto", 0);
        sceVu0CopyVector(pos, tmp->matrix[3]);
        SetMatrixPos(NowPhot, pos);
    }
    else {
        ccObj* tmp;

        OldPhot = NowPhot;
        NowPhot = new ccClump(Tempstream, PhotName[tempmail->fromNO]);
        tmp = (ccObj*)Mailview->GetSubstAdrsF("OBJ_xddphoto", 0);
        sceVu0CopyVector(pos, tmp->matrix[3]);
        SetMatrixPos(NowPhot, pos);
    }
}

void MailList_control::SetResPhot()
{
    float pos[4];
    ccMailData* tempmail;

    tempmail = maillist.at(mailNO);
    if (OldPhot) {
        delete OldPhot;
        OldPhot = 0;
    }
    if (NowPhot == 0) {
        ccObj* tmp;

        NowPhot = new ccClump(Tempstream, PhotName[0]);
        tmp = (ccObj*)Mailview->GetSubstAdrsF("OBJ_xddphoto", 0);
        sceVu0CopyVector(pos, tmp->matrix[3]);
        SetMatrixPos(NowPhot, pos);
    }
    else {
        ccObj* tmp;

        OldPhot = NowPhot;
        NowPhot = new ccClump(Tempstream, PhotName[0]);
        tmp = (ccObj*)Mailview->GetSubstAdrsF("OBJ_xddphoto", 0);
        sceVu0CopyVector(pos, tmp->matrix[3]);
        SetMatrixPos(NowPhot, pos);
    }
}

void MailList_control::Resetmail()
{
    MailMode = 0;
    PreResMode = 16;
    ResMode = 8;
    ResubMode = 8;
    reflg = 0;
    mailNO = 0;
    pushflg = 0;
    pushcnt = 0;
    PreResPos = 0;
    lock = 0;
    ResNo = 0;
    checkNo = 0;
    RePos = 0;
    Redel = 0;
    PrePos = 0;
    Predel = 0;
    MinMax = 0;
    alpha = 0;
    if (mailnumber) {
        delete[] kanji;
        kanji = 0;
    }
    delete Mailview;
    Mailview = 0;
    if (OldPhot) {
        delete OldPhot;
        OldPhot = 0;
    }
    if (NowPhot) {
        delete NowPhot;
        NowPhot = 0;
    }
}

#ifdef NON_MATCHING
int MailList_control::AddMailList()
{
    int Flg;
    int NewFlg;
    int mn;
    int parodyFlag;
    int no;

    NewFlg = 0;
    parodyFlag = saveData->parodyFlag;
    for (no = 0; no < 326; no++) {
        mn = saveData->mailOrderList[no];
        if (mn < 0) {
            break;
        }
        Flg = saveData->CheckMail(mn);
        if (Flg == 0) {
            continue;
        }
        switch (Flg) {
        case 4:
        case 5:
        case 6:
            if (parodyFlag) {
                MailTblp[mn].reFlg = 0;
                MailTblp[mn].mailFlg = 1;
            }
            else {
                MailTbl[mn].reFlg = 0;
                MailTbl[mn].mailFlg = 1;
            }
            break;
        case 2:
            NewMailNum++;
            break;
        case 1:
            NewFlg = 1;
            NewMailNum++;
            break;
        }
        if (parodyFlag) {
            maillist.insert(maillist.begin(), &MailTblp[mn]);
            mailnumber = maillist.size();
        }
        else {
            maillist.insert(maillist.begin(), &MailTbl[mn]);
            mailnumber = maillist.size();
        }
    }
    return NewFlg;
}
#else
INCLUDE_ASM("asm/desktop/nonmatchings/source/mailer", AddMailList__16MailList_controlFv);
#endif

ccMailData* MailList_control::MailList()
{
    ccMailData* mail;

    MoveLine();
    if (ChangePhotFlg) {
        SetPhot();
    }
    SetLength(MinMax);
    WriteTitle(MinMax);
    if (reflg == 1 && (ccSys->pad[0].push & saveData->assignPADok) && dtMenu->CheckMenuType() == -1) {
        ccSeOn(4);
        mail = maillist.at(mailNO);
        pushflg = 0;
        pushcnt = 0;
        return mail;
    }
    if ((ccSys->pad[0].push & saveData->assignPADcancel) && dtMenu->CheckMenuType() == -1) {
        MailMode = 4;
        return 0;
    }
    return 0;
}

void MailList_control::SetMailData(ccMailData* mail)
{
    char* token;
    int n;

    sentence = new char*[mail->line];
    kMail = new ccKanji[mail->line + 2];
    token = mail->sentence;
    for (n = 0; n < mail->line; n++) {
        sentence[n] = token;
        token = strchr(token, 0);
        token++;
        SetLayer(&kMail[n], kanjiLayer);
        kMail[n].SetColor(7);
    }
    SetLayer(&kMail[mail->line], kanjiLayer);
    kMail[mail->line].SetColor(7);
    ClearCtrl(&kMail[mail->line], 0x10);
    SetLayer(&(kMail + mail->line)[1], kanjiLayer);
    (kMail + mail->line)[1].SetColor(7);
    ClearCtrl(&(kMail + mail->line)[1], 0x10);
}

void MailList_control::SetMailData(ccReMailData* mail)
{
    char* token;
    int n;

    ResSentence = new char*[mail->line];
    ResSen = new ccKanji[mail->line + 2];
    token = mail->sentence;
    for (n = 0; n < mail->line; n++) {
        ResSentence[n] = token;
        token = strchr(token, 0);
        token++;
        SetLayer(&ResSen[n], kanjiLayer);
        ResSen[n].SetColor(7);
    }
    SetLayer(&ResSen[mail->line], kanjiLayer);
    ResSen[mail->line].SetColor(7);
    ClearCtrl(&ResSen[mail->line], 0x10);
    SetLayer(&(ResSen + mail->line)[1], kanjiLayer);
    (ResSen + mail->line)[1].SetColor(7);
    ClearCtrl(&(ResSen + mail->line)[1], 0x10);
}

unsigned char MailList_control::TempResDataDel()
{
    unsigned char flg;

    flg = 0;
    if (tmp_ResSen) {
        delete[] tmp_ResSen;
        tmp_ResSen = 0;
        flg = 1;
    }
    if (tmp_ResSentence) {
        delete[] tmp_ResSentence;
        tmp_ResSentence = 0;
        flg = 1;
    }
    return flg;
}

#ifdef NON_MATCHING
void MailList_control::WriteMail(int pos, ccMailData* mail)
{
    int remitpos;
    int n;

    remitpos = 0;
    for (n = pos; n < mail->line; n++) {
        kMail[n].SetPos(8.0f, remitpos * 17 + 48);
        kMail[n].Disp(sentence[n], -1, 1.0f, 1.0f);
        remitpos++;
        if (Numremit == remitpos) {
            break;
        }
    }
    kMail[mail->line].SetPos(140.0f, 24.0f);
    kMail[mail->line].Disp(mail->title, -1, 1.0f, 1.0f);
    (kMail + mail->line)[1].SetPos(22.0f, 24.0f);
    (kMail + mail->line)[1].Disp(mail->from, -1, 1.0f, 1.0f);
    if (mail->mailFlg == 0) {
        mask->SetTexPos(0, 13, 1);
        mask->SetSize(13, 10);
        mask->SetPos(0.0f, 27.0f);
        mask->MakePacket(0, 1);
    }
    else {
        mask->SetTexPos(12, 13, 1);
        mask->SetSize(13, 10);
        mask->SetPos(0.0f, 27.0f);
        mask->MakePacket(0, 1);
    }
}
#else
INCLUDE_ASM("asm/desktop/nonmatchings/source/mailer", WriteMail__16MailList_controlFiP10ccMailData);
#endif

#ifdef NON_MATCHING
void MailList_control::WriteTitle(int breakRemit)
{
    int counter = 0;
    int n = 0;
    char colortitle[34] = "";
    char colorfrom[20] = "";
    int csr;
    ccMailData** theIterator;

    csr = 0;
    strcpy(colortitle, "#G");
    strcpy(colorfrom, "#G");
    if (IconSFlg) {
        IconScale += 0.012f;
        if (!(IconScale <= 1.3f)) {
            IconScale = 1.3f;
            IconSFlg = 0;
        }
    }
    else {
        IconScale -= 0.012f;
        if (IconScale < 1.0f) {
            IconScale = 1.0f;
            IconSFlg = 1;
        }
    }
    if (maillist.size()) {
        for (theIterator = maillist.begin() + breakRemit; theIterator != maillist.end(); theIterator++) {
            mail = *theIterator;
            if (mailNO == counter + breakRemit) {
                strcat(colortitle, mail->title);
                kanji[n].SetPos(139.0f, counter * 17 + 48);
                kanji[n].Disp(colortitle, -1, 1.0f, 1.0f);
                strcat(colorfrom, mail->from);
                (kanji + n)[1].SetPos(20.0f, counter * 17 + 48);
                (kanji + n)[1].Disp(colorfrom, -1, 1.0f, 1.0f);
                csr = counter;
            }
            else {
                kanji[n].SetPos(139.0f, counter * 17 + 48);
                kanji[n].Disp(mail->title, -1, 1.0f, 1.0f);
                (kanji + n)[1].SetPos(20.0f, counter * 17 + 48);
                (kanji + n)[1].Disp(mail->from, -1, 1.0f, 1.0f);
            }
            if (mail->mailFlg == 0) {
                mask->SetTexPos(0, 13, 1);
                mask->SetSize(13, 10);
                mask->SetCenter(-6.0f, -17.0f);
                mask->Scale(IconScale);
                mask->SetPos(8.0f, 48.0f + 9.0f * (IconScale - 1.0f) + (counter + 1) * 17);
                mask->MakePacket(0, 1);
                mask->SetCenter(0.0f, 0.0f);
            }
            else {
                mask->SetTexPos(12, 13, 1);
                mask->SetSize(13, 10);
                mask->SetPos(0.0f, counter * 17 + 48);
                mask->MakePacket(0, 1);
            }
            counter++;
            if (counter == Numremit) {
                break;
            }
            n += 2;
        }
    }
    char NUM[10] = "";
    char STR[80] = "";

    if (NewMailNum > 0) {
        dec2sjis(NewMailNum, NUM, 3, 0);
        if (NewMailNum == 1) {
            sprintf(STR, "%s%s%s", ccKanjiStrSeparate(STR_MAIL, 0), NUM, ccKanjiStrSeparate(STR_MAIL, 1));
        }
        else {
            sprintf(STR, "%s%s%s", ccKanjiStrSeparate(STR_MAIL, 0), NUM, ccKanjiStrSeparate(STR_MAIL, 3));
        }
        MailnumKanji->SetPos(20.0f, 3.0f);
        MailnumKanji->Disp(STR, -1, 1.0f, 1.0f);
    }
    else {
        MailnumKanji->SetPos(20.0f, 3.0f);
        MailnumKanji->Disp(ccKanjiStrSeparate(STR_MAIL, 2), -1, 1.0f, 1.0f);
    }
    TimeAlphaCurDraw(0, csr * 17 + 53, 0, 0);
}
#else
INCLUDE_ASM("asm/desktop/nonmatchings/source/mailer", WriteTitle__16MailList_controlFi);
#endif

#ifdef NON_MATCHING
void MailList_control::PreviewMail(ccMailData* mail)
{
    int breakRemit;
    ccMailData* damymail;
    int check;

    switch (preMode) {
    case 5:
        SetMailData(mail);
        preMode = 6;
    case 6:
        MoveLine(PrePos, mail->line);
        SetLength(PrePos, PrePos, mail);
        WriteMail(PrePos, mail);
        if ((ccSys->pad[0].push & saveData->assignPADcancel) && dtMenu->CheckMenuType() == -1) {
            preMode = 7;
            ccSeOn(7);
        }
        break;
    case 7:
        if (Redel < 3) {
            SetLength(PrePos, 0, mail);
            Redel++;
        }
        else {
            SetLength(PrePos, 0, mail);
            Redel = 0;
            PrePos = 0;
            check = saveData->mailList[mail->NO];
            if (check != 5 && check != 6) {
                saveData->mailList[mail->NO] = 4;
            }
            if (mail->mailFlg == 0) {
                NewMailNum--;
            }
            mail->mailFlg = 1;
            delete[] sentence;
            delete[] kMail;
            sentence = 0;
            kMail = 0;
            preMode = 5;
            MailMode = 1;
        }
        break;
    }
}
#else
INCLUDE_ASM("asm/desktop/nonmatchings/source/mailer", PreviewMail__16MailList_controlFP10ccMailData);
#endif

#ifdef NON_MATCHING
void MailList_control::ReplyMail(ccMailData* mail)
{
    switch (preMode) {
    case 5:
        preMode = 6;
        SetMailData(mail);
        alpha = 0;
        SetViewFrame(resLayer, reLaysize.x, reLaysize.y, reLaysize.wid, reLaysize.hi);
    case 6:
        SubReplyMail(mail);
        break;
    case 7:
        if (Redel != 1) {
            Redel = 1;
            break;
        }
        if (lock != 1) {
            if ((ccSys->pad[0].push & saveData->assignPADok) && dtMenu->CheckMenuType() == -1) {
                SetPhot();
                pushflg = 0;
                pushcnt = 0;
            }
            else {
                if (alpha == 0) {
                    ccSeOn(15);
                }
                alpha += 5;
                if (alpha >= 128) {
                    alpha = 128;
                }
                SetA(InfoKanji, alpha);
                InfoWindowEnd();
                break;
            }
        }
        ReplyMailDel(mail);
        break;
    }
}
#else
INCLUDE_ASM("asm/desktop/nonmatchings/source/mailer", ReplyMail__16MailList_controlFP10ccMailData);
#endif

void MailList_control::ReplyMailDel(ccMailData* mail)
{
    Redel = 0;
    RePos = 0;
    MailMode = 1;
    if (lock != 1) {
        if (mail->mailFlg == 0) {
            NewMailNum--;
        }
        mail->reFlg = 0;
        mail->mailFlg = 1;
    }
    ResubMode = 8;
    lock = 0;
    delete[] sentence;
    delete[] kMail;
    sentence = 0;
    kMail = 0;
    preMode = 5;
}

void MailList_control::SubReplyMail(ccMailData* Mail)
{
    int n;
    int point;
    int remitpos;
    int breakRemit;
    int Resflg;

    Resflg = -1;
    switch (ResubMode) {
    case 8:
        MoveLine(RePos, Mail->line);
    case 9:
        damyflg = 1;
        if (ResubMode == 9) {
            Resflg = ResWindow_Control(Mail);
        }
        if (Resflg == 1 || Resflg == 0) {
            ResubMode = 13;
        }
        if (Resflg == 2) {
            ResubMode = 8;
        }
        if (Resflg == 5) {
            preMode = 7;
        }
        SetLength(RePos, RePos, Mail);
        WriteMail(RePos, Mail);
        if (ResubMode == 8 && (ccSys->pad[0].push & (saveData->assignPADok | saveData->assignPADcancel)) && dtMenu->CheckMenuType() == -1 && Resflg != 2) {
            ccSeOn(4);
            ResubMode = 9;
        }
        break;
    case 13:
        Resflg = ResWindow_Control(Mail);
        if (damyflg == 1) {
            SetLength(RePos, 0, Mail);
            damyflg = 0;
        }
        if (Resflg == 2) {
            ResubMode = 9;
        }
        else if ((ccSys->pad[0].push & saveData->assignPADok) && dtMenu->CheckMenuType() == -1) {
            ResubMode = 14;
        }
        break;
    case 14:
        Resflg = ResWindow_Control(Mail);
        if (Resflg == 1) {
            ResubMode = 13;
        }
        if (Resflg == 3) {
            preMode = 7;
        }
        break;
    }
}

#ifdef NON_MATCHING
int MailList_control::ResWindow_Control(ccMailData* mail)
{
    int endflg;
    int A_Point;
    int n;

    endflg = 0;
    switch (ResMode) {
    case 8:
        reskanji = new ccKanji[4];
        for (n = 0; n < 4; n++) {
            SetLayer(&reskanji[n], reskLayer);
            reskanji[n].SetColor(7);
        }
        alpha = 0;
        ResMode = 10;
        ResW_RDEL_Flg = 0;
        ResW_DEL_Flg = 0;
    case 10:
        alpha += 8;
        if (alpha >= 128) {
            alpha = 128;
            if (TempResDataDel() == 0) {
                ResMode = 9;
            }
        }
        SetA(reskanji, alpha);
        ResWindow(&reLaysize, 0);
        ReplyList(mail, ResNo);
        break;
    case 9:
        if (CurRepeat(0x1000)) {
            ResNo--;
            ccSeOn(6);
        }
        if (CurRepeat(0x4000)) {
            ResNo++;
            ccSeOn(6);
        }
        if (ResNo >= 3) {
            ResNo = 0;
        }
        if (ResNo < 0) {
            ResNo = 2;
        }
        if (lock > 0 && (ccSys->pad[0].push & saveData->assignPADok) && dtMenu->CheckMenuType() == -1) {
            pushflg = 0;
            pushcnt = 0;
            ccSeOn(4);
            switch (ResNo) {
            case 0:
            case 1:
                SetResPhot();
                ResMode = 13;
                return ResNo;
            case 2:
                ResMode = 15;
                lock = 1;
                return 4;
            }
        }
        else if (lock > 0 && (ccSys->pad[0].push & saveData->assignPADcancel) && dtMenu->CheckMenuType() == -1) {
            ccSeOn(7);
            alpha = 0;
            ResMode = 10;
            lock = 1;
            return 2;
        }
        else {
            ResWindow(&reLaysize, 0);
            ReplyList(mail, ResNo);
        }
        break;
    case 13:
        if (ResNo == 0) {
            PreviewRes(&mail->oneRes, -1);
        }
        if (ResNo == 1) {
            PreviewRes(&mail->twoRes, -1);
        }
        if ((ccSys->pad[0].push & saveData->assignPADok) && dtMenu->CheckMenuType() == -1) {
            ccSeOn(4);
            ResMode = 11;
            alpha = 0;
        }
        else if ((ccSys->pad[0].push & saveData->assignPADcancel) && dtMenu->CheckMenuType() == -1) {
            ccSeOn(7);
            ResW_RDEL_Flg = 1;
            alpha = 0;
            ResMode = 10;
            lock = 1;
            SetPhot();
            if (ResW_RDEL_Flg) {
                if (ResNo == 0) {
                    PreviewRes(&mail->oneRes, -1);
                }
                if (ResNo == 1) {
                    PreviewRes(&mail->twoRes, -1);
                }
                ResW_RDEL_Flg = 0;
            }
            return 2;
        }
        break;
    case 11:
        alpha += 8;
        if (alpha >= 128) {
            alpha = 128;
            ResMode = 14;
        }
        SetA(reskanji, alpha);
        ResWindow(0, 0);
        CheckList(checkNo);
        if (ResNo == 0) {
            PreviewRes(&mail->oneRes, -1);
        }
        if (ResNo == 1) {
            PreviewRes(&mail->twoRes, -1);
        }
        break;
    case 14:
        if (CurRepeat(0x1000)) {
            checkNo++;
            ccSeOn(6);
        }
        else if (CurRepeat(0x4000)) {
            checkNo--;
            ccSeOn(6);
        }
        if (checkNo >= 2) {
            checkNo = 0;
        }
        if (checkNo < 0) {
            checkNo = 1;
        }
        if ((ccSys->pad[0].push & saveData->assignPADok) && dtMenu->CheckMenuType() == -1) {
            ccSeOn(4);
            if (checkNo == 1) {
                if (ResNo == 0) {
                    PreviewRes(&mail->oneRes, checkNo);
                    saveData->mailList[mail->NO] = 5;
                }
                if (ResNo == 1) {
                    PreviewRes(&mail->twoRes, checkNo);
                    saveData->mailList[mail->NO] = 6;
                }
                if (ResNo == 0) {
                    PreviewRes(&mail->oneRes, checkNo);
                }
                if (ResNo == 1) {
                    PreviewRes(&mail->twoRes, checkNo);
                }
                alpha = 0;
                ResMode = 15;
                ResW_DEL_Flg = 1;
            }
            if (checkNo == 0) {
                if (ResNo == 0) {
                    PreviewRes(&mail->oneRes, checkNo);
                }
                if (ResNo == 1) {
                    PreviewRes(&mail->twoRes, checkNo);
                }
                ResMode = 13;
                return 1;
            }
        }
        else if ((ccSys->pad[0].push & saveData->assignPADcancel) && dtMenu->CheckMenuType() == -1) {
            if (ResNo == 0) {
                PreviewRes(&mail->oneRes, -1);
            }
            if (ResNo == 1) {
                PreviewRes(&mail->twoRes, -1);
            }
            ccSeOn(7);
            ResMode = 13;
            return 1;
        }
        if (ResMode != 15) {
            if (ResNo == 0) {
                PreviewRes(&mail->oneRes, -1);
            }
            if (ResNo == 1) {
                PreviewRes(&mail->twoRes, -1);
            }
        }
        if (ResMode != 15) {
            ResWindow(0, 0);
            CheckList(checkNo);
        }
        break;
    case 15:
        TempResDataDel();
        if (lock == 1) {
            endflg = 3;
        }
        ResMode = 8;
        ResNo = 0;
        checkNo = 0;
        if (ResW_DEL_Flg) {
            endflg = 1;
        }
        delete[] reskanji;
        reskanji = 0;
        switch (endflg) {
        case 0:
            return 2;
        case 1:
            return 3;
        case 3:
            return 5;
        }
        break;
    }
    if ((ccSys->pad[0].unpush & (saveData->assignPADok | saveData->assignPADcancel)) && dtMenu->CheckMenuType() == -1) {
        lock = 2;
    }
    return -1;
}
#else
INCLUDE_ASM("asm/desktop/nonmatchings/source/mailer", ResWindow_Control__16MailList_controlFP10ccMailData);
#endif

inline void MailList_control::WriteMail(int pos, ccReMailData* mail)
{
    int remitpos;
    int n;

    remitpos = 0;
    for (n = pos; n < mail->line; n++) {
        ResSen[n].SetPos(20.0f, remitpos * 17 + 48);
        ResSen[n].Disp(ResSentence[n], -1, 1.0f, 1.0f);
        remitpos++;
        if (remitpos == Numremit) {
            break;
        }
    }
    ResSen[mail->line].SetPos(139.0f, 22.0f);
    ResSen[mail->line].Disp(mail->title, -1, 1.0f, 1.0f);
    (ResSen + mail->line)[1].SetPos(20.0f, 22.0f);
    (ResSen + mail->line)[1].Disp(mail->from, -1, 1.0f, 1.0f);
}

#ifdef NON_MATCHING
void MailList_control::PreviewRes(ccReMailData* mail, int flg)
{
    int remitpos;
    int breakRemit;

    breakRemit = 0;
    switch (PreResMode) {
    case 16:
        if (tmp_ResSen == 0) {
            SetMailData(mail);
            PreResMode = 17;
        }
        else {
            break;
        }
    case 17:
        MoveLine(PreResPos, mail->line);
        if (Numremit < Numremit + PreResPos) {
            breakRemit = PreResPos;
        }
        SetLength(PreResPos, breakRemit, mail);
        if (ResMode == 13) {
            if ((ccSys->pad[0].push & saveData->assignPADok) && dtMenu->CheckMenuType() == -1) {
                PreResMode = 18;
            }
            else if ((ccSys->pad[0].push & saveData->assignPADcancel) && dtMenu->CheckMenuType() == -1) {
                PreResPos = 0;
                PreResMode = 19;
            }
        }
        if (PreResMode != 19) {
            WriteMail(PreResPos, mail);
        }
        break;
    case 18:
        if (ResMode == 14) {
            if ((ccSys->pad[0].push & saveData->assignPADok) && dtMenu->CheckMenuType() == -1) {
                if (flg == 1) {
                    PreResMode = 19;
                }
                if (flg == 0) {
                    PreResMode = 17;
                }
            }
            else if ((ccSys->pad[0].push & saveData->assignPADcancel) && dtMenu->CheckMenuType() == -1) {
                PreResMode = 17;
            }
        }
        if (flg == -1 || flg == 0) {
            WriteMail(PreResPos, mail);
            SetLength(PreResPos, 0, mail);
        }
        break;
    case 19:
        mail->mailFlg = 1;
        tmp_ResSen = ResSen;
        tmp_ResSentence = ResSentence;
        ResSentence = 0;
        ResSen = 0;
        PreResMode = 16;
        break;
    }
}
#else
INCLUDE_ASM("asm/desktop/nonmatchings/source/mailer", PreviewRes__16MailList_controlFP12ccReMailDatai);
#endif

void MailList_control::SetA(ccKanji* kanji, int alpha)
{
    resmask->SetAlpha(alpha);
    kanji->SetAlpha(alpha);
    if (ResMode == 10 || ResMode == 11) {
        reskanji[0].SetAlpha(alpha);
        reskanji[1].SetAlpha(alpha);
        reskanji[2].SetAlpha(alpha);
        reskanji[3].SetAlpha(alpha);
    }
}

#ifdef NON_MATCHING
void MailList_control::ResWindow(RECT* SetSize, int Sety)
{
    int X;
    int Y;
    int na;
    float hi;
    float wid;

    resmask->SetSize(8, 8);
    if (SetSize == 0) {
        hi = ressize.hi;
        wid = ressize.wid;
    }
    else {
        hi = SetSize->hi;
        wid = SetSize->wid;
    }
    for (X = 0; X <= wid; X += 8) {
        if (X >= 8) {
            resmask->SetTexPos(8, 31, 1);
        }
        else {
            resmask->SetTexPos(0, 31, 1);
        }
        if (!(X < wid - 8.0f)) {
            resmask->SetTexPos(16, 31, 1);
        }
        resmask->SetPos(X, Sety);
        resmask->MakePacket(0, 1);
    }
    for (Y = 8; Y < hi - 8.0f; Y += 8) {
        for (X = 0; X <= wid; X += 8) {
            if (X == 0) {
                resmask->SetTexPos(0, 39, 1);
            }
            else {
                resmask->SetTexPos(8, 39, 1);
            }
            if (!(X < wid - 8.0f)) {
                resmask->SetTexPos(16, 39, 1);
            }
            resmask->SetPos(X, Y + Sety);
            resmask->MakePacket(0, 1);
        }
    }
    for (X = 0; X <= wid; X += 8) {
        if (X >= 8) {
            resmask->SetTexPos(8, 47, 1);
        }
        else {
            resmask->SetTexPos(0, 47, 1);
        }
        if (!(X < wid - 8.0f)) {
            resmask->SetTexPos(16, 47, 1);
        }
        resmask->SetPos(X, hi - 8.0f + Sety);
        resmask->MakePacket(0, 1);
    }
}
#else
INCLUDE_ASM("asm/desktop/nonmatchings/source/mailer", ResWindow__16MailList_controlFP4RECTi);
#endif

void MailList_control::SetLength(int breakRemit)
{
    float h;
    float T;
    float Temp;
    float x;
    float y;
    float moveY;
    float Len;

    T = Div(Numremit << 4, mailnumber << 4);
    h = scrsize.hi;
    Len = scrsize.hi * T;
    if (!(Len <= scrsize.hi)) {
        Len = scrsize.hi;
    }
    mask->SetTexPos(0, 23, 1);
    SetTexSize(mask, 7, 7);
    SetScale(mask, scrsize.wid, Len);
    x = laysize.wid - scrsize.wid - 3.0f;
    moveY = (Temp = scrsize.hi - Len) / (mailnumber - Numremit);
    if (mailNO == mailnumber - 1) {
        y = 52.0f + Temp;
    }
    else {
        y = 52.0f + moveY * breakRemit;
    }
    mask->SetPos(x, y);
    mask->MakePacket(0, 1);
}

void MailList_control::SetLength(int pos, int breakRemit, ccMailData* mail)
{
    float h;
    float T;
    float Temp;
    float x;
    float y;
    float moveY;
    float Len;

    T = Div(Numremit << 4, mail->line << 4);
    h = scrsize.hi;
    Len = scrsize.hi * T;
    if (!(Len <= scrsize.hi)) {
        Len = scrsize.hi;
    }
    mask->SetTexPos(0, 23, 1);
    SetTexSize(mask, 7, 7);
    SetScale(mask, scrsize.wid, Len);
    x = laysize.wid - scrsize.wid - 3.0f;
    moveY = (Temp = scrsize.hi - Len) / (mail->line - Numremit);
    if (pos + Numremit >= mail->line) {
        y = 52.0f + Temp;
    }
    else {
        y = 52.0f + moveY * breakRemit;
    }
    mask->SetPos(x, y);
    mask->MakePacket(0, 1);
}

void MailList_control::SetLength(int pos, int breakRemit, ccReMailData* mail)
{
    float h;
    float T;
    float Temp;
    float x;
    float y;
    float moveY;
    float Len;

    T = Div(Numremit << 4, mail->line << 4);
    h = scrsize.hi;
    Len = scrsize.hi * T;
    if (!(Len <= scrsize.hi)) {
        Len = scrsize.hi;
    }
    mask->SetTexPos(0, 23, 1);
    SetTexSize(mask, 7, 7);
    SetScale(mask, scrsize.wid, Len);
    x = laysize.wid - scrsize.wid - 3.0f;
    moveY = (Temp = scrsize.hi - Len) / (mail->line - Numremit);
    if (pos + Numremit >= mail->line) {
        y = 52.0f + Temp;
    }
    else {
        y = 52.0f + moveY * breakRemit;
    }
    mask->SetPos(x, y);
    mask->MakePacket(0, 1);
}

void MailList_control::MoveLine()
{
    int SW;
    int Listremit;

    ChangePhotFlg = 0;
    SW = 0;
    if (reflg == 0 && !(ccSys->pad[0].direct & saveData->assignPADok)) {
        reflg = 1;
    }
    else if (ccSys->pad[0].push & saveData->assignPADcancel) {
        pushflg = 0;
        pushcnt = 0;
    }
    if (CurRepeat(0x1000)) {
        SW = 2;
        ccSeOn(6);
        mailNO--;
        ChangePhotFlg = 1;
        if (mailNO < 0) {
            mailNO = mailnumber - 1;
            MinMax = mailNO - Numremit + 1;
            if (MinMax < 0) {
                MinMax = 0;
            }
        }
    }
    else if (CurRepeat(0x4000)) {
        ccSeOn(6);
        mailNO++;
        SW = 1;
        ChangePhotFlg = 1;
        if (mailNO > mailnumber - 1) {
            mailNO = 0;
            MinMax = 0;
        }
    }
    Listremit = mailnumber - (MinMax + Numremit);
    if (shiftRemit < mailNO - MinMax && SW == 1 && Listremit > 0) {
        MinMax++;
    }
    if (SW == 2 && MinMax > 0 && mailNO - UpRemit < MinMax) {
        MinMax--;
    }
}

void MailList_control::MoveLine(int& pos, int line)
{
    if (reflg == 0 && !(ccSys->pad[0].direct & saveData->assignPADok)) {
        reflg = 1;
    }
    else if (ccSys->pad[0].push & saveData->assignPADcancel) {
        pushflg = 0;
        pushcnt = 0;
    }
    if (CurRepeat(0x1000)) {
        pos--;
        if (0 > pos) {
            pos = 0;
        }
        else {
            ccSeOn(6);
        }
    }
    else if (CurRepeat(0x4000)) {
        pos++;
        if (pos + Numremit > line) {
            pos--;
        }
        else {
            ccSeOn(6);
        }
        if (0 > pos) {
            pos = 0;
        }
    }
}

int MailList_control::ReplyList(ccMailData* mail, int ResNo)
{
    ccReMailData* one;
    ccReMailData* two;

    one = &mail->oneRes;
    two = &mail->twoRes;
    reskanji[0].SetPos(24.0f, 22.0f);
    reskanji[0].Disp(one->title, -1, 1.0f, 1.0f);
    reskanji[1].SetPos(24.0f, 40.0f);
    ResKanji()[1].Disp(two->title, -1, 1.0f, 1.0f);
    reskanji[2].SetPos(24.0f, 58.0f);
    ResKanji()[2].Disp(STR_NORES, -1, 1.0f, 1.0f);
    reskanji[3].SetPos(10.0f, 5.0f);
    ResKanji()[3].Disp(STR_SEL_REMAIL, -1, 1.0f, 1.0f);
    TimeAlphaCurDraw(8, ResNo * 17 + 26, 1, resmask);
    return 0;
}

void MailList_control::CheckList(int CheckNo)
{
    reskanji[0].SetPos(10.0f, 10.0f);
    reskanji[0].Disp(STR_SEND_MAIL, -1, 1.0f, 1.0f);
    reskanji[1].SetPos(24.0f, 28.0f);
    ResKanji()[1].Disp(STR_YES, -1, 1.0f, 1.0f);
    reskanji[2].SetPos(24.0f, 46.0f);
    ResKanji()[2].Disp(STR_NO, -1, 1.0f, 1.0f);
    TimeAlphaCurDraw(8, 49 - CheckNo * 17, 1, resmask);
}

#ifdef NON_MATCHING
int MailList_control::InfoWindow()
{
    SetViewFrame(resLayer, 160.0f, 50.0f, ressize.wid, ressize.hi);
    InfoKanji->SetPos(48.0f, 28.0f);
    InfoKanji->Disp(STR_NEWMAIL, -1, 1.0f, 1.0f);
    ResWindow(0, 0);
    resmask->SendPacket();
    counter++;
    return counter;
}
#else
INCLUDE_ASM("asm/desktop/nonmatchings/source/mailer", InfoWindow__16MailList_controlFv);
#endif

#ifdef NON_MATCHING
void MailList_control::InfoWindowEnd()
{
    SetViewFrame(resLayer, 200.0f, 150.0f, ressize.wid, ressize.hi);
    InfoKanji->SetPos(72.0f, 30.0f);
    InfoKanji->Disp(STR_SEND_COMP, -1, 1.0f, 1.0f);
    ResWindow(0, 0);
}
#else
INCLUDE_ASM("asm/desktop/nonmatchings/source/mailer", InfoWindowEnd__16MailList_controlFv);
#endif

int MailList_control::FlgCheck(ccMailData* flgmail)
{
    switch (flgmail->reFlg) {
    case 0:
        MailMode = 2;
        break;
    case 1:
        MailMode = 3;
        break;
    }
    return flgmail->reFlg;
}


#ifndef NON_MATCHING
INCLUDE_RODATA("asm/desktop/nonmatchings/source/mailer", lit2227_46A140);
INCLUDE_RODATA("asm/desktop/nonmatchings/source/mailer", lit2228_46A170);
INCLUDE_RODATA("asm/desktop/nonmatchings/source/mailer", lit2252_46A188);
INCLUDE_RODATA("asm/desktop/nonmatchings/source/mailer", lit2253_46A1A0);
#endif
