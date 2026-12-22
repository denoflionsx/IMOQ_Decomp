#line 2 "D:\\usr\\RpgUS\\prog\\source\\mailer.cpp"
#include "msl_vector.h"
#include "string.h"
#include "stdio.h"
#include "source/ccSaveData.h"
#include "source/dtmenu.h"
#include "source/mailtbl.h"
#include "source/sndlib.h"
#include "system/font.h"
#include "system/libcc3d.h"
#include "system/libccs.h"
#include "system/libccs2.h"
#include "system/sprite.h"
#include "system/syslayer.h"
#include "system/sysview.h"
#include "system/system.h"
#include "source/timing.h"

#include "source/mailer.h"

#include "source/namemsg.h"

#ifdef VERSION_PAL
// Width in pixels of the title column of the mail list
static int MailTitleWidth = 170;
#endif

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

#ifdef VERSION_US
// Y of a window's bottom tile row
static inline float BottomRowY(float hi, int y)
{
    return hi - 8.0f + y;
}
#endif

int MailList_control::MainMailer()
{
    int replyflg;
    ccMailData* tempmail;
#ifndef VERSION_JP
    int m;
#endif
    switch (MailMode) {
    case 0:
        if (maillist.size() == 0) {
#ifdef VERSION_JP
            if (ccSys->pad[0].push & saveData->assignPADcancel) {
                MailMode = 4;
                return 0;
            }
#else
            if ((ccSys->pad[0].push & saveData->assignPADcancel) && dtMenu->CheckMenuType() == -1) {
                MailMode = 4;
                return 0;
            }
#endif
            return 0;
        }

        ccSeOn(5);
        SetPhot();

#ifdef VERSION_JP
        kanji = new ccKanji[mailnumber * 2];
#else
        kanji = new ccKanji[Numremit * 2];
#endif

        MailMode = 1;

#ifndef VERSION_JP
        for (m = 0; m < Numremit * 2; m++) {
            SetLayer(&kanji[m], kanjiLayer);
            kanji[m].SetColor(7);
        }
#endif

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

#ifdef VERSION_US
#pragma stale_hascall(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1)
#endif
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
#ifdef VERSION_JP
    RepeatCount = 30;
#else
    RepeatCount = GAME_FRAMES(30);
    tmp_ResSen = 0;
    tmp_ResSentence = 0;
#endif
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

    SetViewFrame(resLayer, reLaysize.x, reLaysize.y, reLaysize.wid, reLaysize.hi, 0.85714287f);
    SetViewFrame(reskLayer, reLaysize.x, reLaysize.y, reLaysize.wid, reLaysize.hi, 0.85714287f);

    resmask = new ccMask(300, 0);
    resmask->layer = resLayer;
#ifdef VERSION_PAL
    resmask->SetTex("xddesk01" LANGUAGE_SUFFIX, "TEX_xddcurs1", 1);
#else
    resmask->SetTex("xddesk01", "TEX_xddcurs1", 1);
#endif

    InfoKanji = new ccKanji[1];

    for (n = 0; n < 1; n++) {
        InfoKanji[n].SetDrawLayer(resLayer);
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
#if defined(VERSION_KR) || defined(VERSION_PAL)
    PhotName[27] = "CMP_xddphot28";
    PhotName[28] = "CMP_xddphot29";
    PhotName[29] = "CMP_xddphot30";
#endif
}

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
#if defined(VERSION_KR) || defined(VERSION_PAL)
        ResSentence = 0;
#endif
    }
    if (ResSen) {
        delete[] ResSen;
#if defined(VERSION_KR) || defined(VERSION_PAL)
        ResSen = 0;
#endif
    }

#ifndef VERSION_JP
    TempResDataDel();
#endif

    delete[] InfoKanji;
    delete MailnumKanji;
    delete resLayer;
    delete reskLayer;
    delete resmask;
}

#ifdef VERSION_US
#pragma stale_hascall(1, 1)
#endif
void MailList_control::SetBack(ccStream* ccsc, ccLayer* layer, ccMask* mask1)
{
    mask = mask1;
    kanjiLayer = layer;
    SetViewFrameAx(kanjiLayer, laysize.x, laysize.y, laysize.wid, laysize.hi, 1.0f, 0.85714287f);

    MailnumKanji->SetDrawLayer(kanjiLayer);
    MailnumKanji->SetColor(7);

    MailviewList = "ANM_xddphot0";

    Mailview = new ccAnm;

    Mailview->SetAnm(ccsc, MailviewList, 0);
    Mailview->AnimateForward();

    Tempstream = ccsc;
}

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

    if ((Sw = ccSys->GetFrameRate()) == 2) {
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

#ifdef VERSION_JP
inline unsigned char MailList_control::CurRepeat(unsigned int key)
#else
unsigned char MailList_control::CurRepeat(unsigned int key)
#endif
{
#ifdef VERSION_JP
    if (ccSys->pad[0].push & key) {
        pushflg = 1;
        return 1;
    }
    if (ccSys->pad[0].unpush & key) {
        RepeatCount = 30;
        pushflg = 0;
        return 0;
    }

    if (ccSys->pad[0].repeat & key) {
        pushcnt++;
        if (pushcnt == RepeatCount) {
            RepeatCount = 9;
            pushcnt = 2;
            return 1;
        }
    }
#else
    if ((ccSys->pad[0].push & key) && dtMenu->CheckMenuType() == -1) {
        pushflg = 1;
        return 1;
    }
    if ((ccSys->pad[0].unpush & key) && dtMenu->CheckMenuType() == -1) {
        RepeatCount = GAME_FRAMES(30);
        pushflg = 0;
        return 0;
    }

    if ((ccSys->pad[0].repeat & key) && dtMenu->CheckMenuType() == -1) {
        pushcnt++;
        if (pushcnt == RepeatCount) {
#ifdef VERSION_PAL
            RepeatCount = 10 * 5 / 6;
#else
            RepeatCount = 9;
#endif
            pushcnt = 2;
            return 1;
        }
    }
#endif

    return 0;
}

void MailList_control::SetPhot()
{
    sceVu0FVECTOR pos;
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
        NowPhot->SetTransMatrix(pos);
    }
    else {
        ccObj* tmp;

        OldPhot = NowPhot;

        NowPhot = new ccClump(Tempstream, PhotName[tempmail->fromNO]);

        tmp = (ccObj*)Mailview->GetSubstAdrsF("OBJ_xddphoto", 0);
        sceVu0CopyVector(pos, tmp->matrix[3]);
        NowPhot->SetTransMatrix(pos);
    }
}

void MailList_control::SetResPhot()
{
    sceVu0FVECTOR pos;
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
        NowPhot->SetTransMatrix(pos);
    }
    else {
        ccObj* tmp;

        OldPhot = NowPhot;

        NowPhot = new ccClump(Tempstream, PhotName[0]);

        tmp = (ccObj*)Mailview->GetSubstAdrsF("OBJ_xddphoto", 0);
        sceVu0CopyVector(pos, tmp->matrix[3]);
        NowPhot->SetTransMatrix(pos);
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

int MailList_control::AddMailList()
{
    int Flg;
    int NewFlg;
    int mn;
    int parodyFlag;
    int no;
    NewFlg = 0;

    parodyFlag = saveData->parodyFlag;

#ifdef VERSION_JP
    for (no = 0; no < 320; no++) {
        mn = saveData->GetMailOrder(no);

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
#elif defined(VERSION_US)
    for (no = 0; no < 326; no++) {
        mn = saveData->GetMailOrder(no);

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
#else
    for (no = 0; no < 375; no++) {
        mn = saveData->GetMailOrder(no);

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
            ccMailData* p = &MailTblp[mn];
            std::vector<ccMailData*>::iterator it = maillist.begin();
            maillist.insert(it, p);
            mailnumber = maillist.size();
        }
        else {
            ccMailData* p = &MailTbl[mn];
            std::vector<ccMailData*>::iterator it = maillist.begin();
            maillist.insert(it, p);
            mailnumber = maillist.size();
        }
    }
#endif

    return NewFlg;
}

ccMailData* MailList_control::MailList()
{
    ccMailData* mail;
#ifdef VERSION_JP
    int m;

    for (m = 0; m < mailnumber * 2; m++) {
        SetLayer(&kanji[m], kanjiLayer);
        kanji[m].SetColor(7);
    }
#endif

    MoveLine();

    if (ChangePhotFlg) {
        SetPhot();
    }

    SetLength(MinMax);

    WriteTitle(MinMax);

#ifdef VERSION_JP
    if (reflg == 1 && (ccSys->pad[0].push & saveData->assignPADok)) {
        ccSeOn(4);

        mail = maillist.at(mailNO);

        pushflg = 0;
        pushcnt = 0;

        return mail;
    }
    if (ccSys->pad[0].push & saveData->assignPADcancel) {
        MailMode = 4;
        return 0;
    }
#else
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
#endif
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
#ifdef VERSION_KR
        sentence[n] = ccKanjiStrSeparate(token, n);
#else
        sentence[n] = token;
        token = strchr(token, 0);
        token++;
#endif
        kMail[n].SetDrawLayer(kanjiLayer);
        kMail[n].SetColor(7);
    }

    kMail[mail->line].SetDrawLayer(kanjiLayer);

#ifdef VERSION_JP
    kMail[mail->line].SetColor(15);
#else
    kMail[mail->line].SetColor(7);
#endif

    kMail[mail->line].OffCtrl(0x10);

    (&(kMail + mail->line)[1])->SetDrawLayer(kanjiLayer);

#ifdef VERSION_JP
    (kMail + mail->line)[1].SetColor(15);
#else
    (kMail + mail->line)[1].SetColor(7);
#endif

    (&(kMail + mail->line)[1])->OffCtrl(0x10);
}

void MailList_control::SetMailData(ccReMailData* mail)
{
    char* token;
    int n;
    ResSentence = new char*[mail->line];
    ResSen = new ccKanji[mail->line + 2];
    token = mail->sentence;

    for (n = 0; n < mail->line; n++) {
#ifdef VERSION_KR
        ResSentence[n] = ccKanjiStrSeparate(token, n);
#else
        ResSentence[n] = token;
        token = strchr(token, 0);
        token++;
#endif
        ResSen[n].SetDrawLayer(kanjiLayer);
        ResSen[n].SetColor(7);
    }

    ResSen[mail->line].SetDrawLayer(kanjiLayer);

#ifdef VERSION_JP
    ResSen[mail->line].SetColor(15);
#else
    ResSen[mail->line].SetColor(7);
#endif

    ResSen[mail->line].OffCtrl(0x10);

    (&(ResSen + mail->line)[1])->SetDrawLayer(kanjiLayer);

#ifdef VERSION_JP
    (ResSen + mail->line)[1].SetColor(15);
#else
    (ResSen + mail->line)[1].SetColor(7);
#endif

    (&(ResSen + mail->line)[1])->OffCtrl(0x10);
}

#ifndef VERSION_JP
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
#endif

void MailList_control::WriteMail(int pos, ccMailData* mail)
{
    int remitpos;
    int n;
    remitpos = 0;

    for (n = pos; n < mail->line; n++) {
#if defined(VERSION_JP) || defined(VERSION_KR)
        kMail[n].SetPos(15.0f, remitpos * 17 + 44);
#else
        kMail[n].SetPos(8.0f, remitpos * 17 + 48);
#endif
        kMail[n].Disp(sentence[n]);
        remitpos++;
        if (Numremit == remitpos) {
            break;
        }
    }

#ifdef VERSION_PAL
    kMail[mail->line].SetPos(140.0f, 22.0f);
    kMail[mail->line].Disp(mail->title);

    (kMail + mail->line)[1].SetPos(22.0f, 22.0f);
#elif defined(VERSION_US)
    kMail[mail->line].SetPos(140.0f, 24.0f);
    kMail[mail->line].Disp(mail->title);

    (kMail + mail->line)[1].SetPos(22.0f, 24.0f);
#else
    kMail[mail->line].SetPos(134.0f, 22.0f);
    kMail[mail->line].Disp(mail->title);

    (kMail + mail->line)[1].SetPos(15.0f, 22.0f);
#endif
    (kMail + mail->line)[1].Disp(mail->from);

    if (mail->mailFlg == 0) {
        mask->SetTexPos(0, 13, 1);
        mask->SetSize(13, 10);
#ifdef VERSION_PAL
        mask->SetPos(0.0f, 26.0f);
#else
        mask->SetPos(0.0f, 27.0f);
#endif
        mask->MakePacket(0, 1);
    }
    else {
        mask->SetTexPos(12, 13, 1);
        mask->SetSize(13, 10);
#ifdef VERSION_PAL
        mask->SetPos(0.0f, 26.0f);
#else
        mask->SetPos(0.0f, 27.0f);
#endif
        mask->MakePacket(0, 1);
    }
}

void MailList_control::WriteTitle(int breakRemit)
{
    int counter = 0;
    int n = 0;
    char colortitle[34] = "";
    char colorfrom[20] = "";
#ifdef VERSION_PAL
    char title[34];
    int width;
    char* last;
#endif
    int csr;
#if defined(VERSION_KR) || defined(VERSION_PAL)
    std::vector<ccMailData*>::iterator theIterator;
#else
    ccMailData** theIterator;
#endif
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

#ifdef VERSION_PAL
            strcpy(title, mail->title);
            width = ccKanjiStrWidth(title, 0);
            if (width > MailTitleWidth) {
                last = title + strlen(title) - 1;
                while (last > title && width > MailTitleWidth) {
                    *last-- = 0;
                    width = ccKanjiStrWidth(title, 0);
                }
            }
#endif

            if (mailNO == counter + breakRemit) {
#ifdef VERSION_PAL
                strcat(colortitle, title);
                kanji[n].SetPos(139.0f, counter * 17 + 48);
#elif defined(VERSION_US)
                strcat(colortitle, mail->title);
                kanji[n].SetPos(139.0f, counter * 17 + 48);
#else
                strcat(colortitle, mail->title);
                kanji[n].SetPos(134.0f, counter * 17 + 44);
#endif
                kanji[n].Disp(colortitle);

                strcat(colorfrom, mail->from);
#if defined(VERSION_JP) || defined(VERSION_KR)
                (kanji + n)[1].SetPos(15.0f, counter * 17 + 44);
#else
                (kanji + n)[1].SetPos(20.0f, counter * 17 + 48);
#endif
                (kanji + n)[1].Disp(colorfrom);

                csr = counter;
            }
            else {
#ifdef VERSION_PAL
                kanji[n].SetPos(139.0f, counter * 17 + 48);
                kanji[n].Disp(title);

                (kanji + n)[1].SetPos(20.0f, counter * 17 + 48);
#elif defined(VERSION_US)
                kanji[n].SetPos(139.0f, counter * 17 + 48);
                kanji[n].Disp(mail->title);

                (kanji + n)[1].SetPos(20.0f, counter * 17 + 48);
#else
                kanji[n].SetPos(134.0f, counter * 17 + 44);
                kanji[n].Disp(mail->title);

                (kanji + n)[1].SetPos(15.0f, counter * 17 + 44);
#endif
                (kanji + n)[1].Disp(mail->from);
            }

            if (mail->mailFlg == 0) {
                mask->SetTexPos(0, 13, 1);
                mask->SetSize(13, 10);

                mask->SetCenter(-6.0f, -17.0f);
                mask->Scale(IconScale);
#ifdef VERSION_PAL
                mask->SetPos(8.0f, 52.0f + 9.0f * (IconScale - 1.0f) + (counter + 1) * 17);
#elif defined(VERSION_US)
                mask->SetPos(8.0f, 48.0f + 9.0f * (IconScale - 1.0f) + (counter + 1) * 17);
#else
                mask->SetPos(8.0f, 47.0f + 9.0f * (IconScale - 1.0f) + (counter + 1) * 17);
#endif

                mask->MakePacket(0, 1);

                mask->SetCenter(0.0f, 0.0f);
            }
            else {
                mask->SetTexPos(12, 13, 1);
                mask->SetSize(13, 10);
#ifdef VERSION_PAL
                mask->SetPos(0.0f, counter * 17 + 52);
#elif defined(VERSION_US)
                mask->SetPos(0.0f, counter * 17 + 48);
#else
                mask->SetPos(0.0f, counter * 17 + 47);
#endif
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
#if defined(VERSION_JP) || defined(VERSION_KR)
        sprintf(STR, "%s%s", NUM, STR_MAIL);
        MailnumKanji->SetPos(15.0f, 1.0f);
#else
        if (NewMailNum == 1) {
            sprintf(STR, "%s%s%s", ccKanjiStrSeparate(STR_MAIL, 0), NUM, ccKanjiStrSeparate(STR_MAIL, 1));
        }
        else {
            sprintf(STR, "%s%s%s", ccKanjiStrSeparate(STR_MAIL, 0), NUM, ccKanjiStrSeparate(STR_MAIL, 3));
        }
        MailnumKanji->SetPos(20.0f, 3.0f);
#endif
        MailnumKanji->Disp(STR);
    }
    else {
#if defined(VERSION_JP) || defined(VERSION_KR)
        MailnumKanji->SetPos(15.0f, 1.0f);
        MailnumKanji->Disp(ccKanjiStrSeparate(STR_MAIL, 1));
#else
        MailnumKanji->SetPos(20.0f, 3.0f);
        MailnumKanji->Disp(ccKanjiStrSeparate(STR_MAIL, 2));
#endif
    }

#if defined(VERSION_JP) || defined(VERSION_KR)
    TimeAlphaCurDraw(0, csr * 17 + 49, 0, 0);
#else
    TimeAlphaCurDraw(0, csr * 17 + 53, 0, 0);
#endif
}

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

        breakRemit = PrePos;

        SetLength(PrePos, breakRemit, mail);

        WriteMail(PrePos, mail);

#ifdef VERSION_JP
        if (ccSys->pad[0].push & saveData->assignPADcancel) {
            preMode = 7;
            ccSeOn(7);
        }
#else
        if ((ccSys->pad[0].push & saveData->assignPADcancel) && dtMenu->CheckMenuType() == -1) {
            preMode = 7;
            ccSeOn(7);
        }
#endif
        break;
    case 7:

        if (preMode == 7) {
            if (Redel < 3) {
                SetLength(PrePos, 0, mail);
                Redel++;
            }
            else {
                SetLength(PrePos, 0, mail);
                Redel = 0;
                PrePos = 0;

#if defined(VERSION_KR) || defined(VERSION_PAL)
                {
                    int no = mail->NO;
                    char* list = saveData->mailList;
                    if (list[no] != 5 && list[no] != 6) {
                        list[no] = 4;
                    }
                }
#else
                check = saveData->GetMailStatus(mail->NO);
                if (check != 5 && check != 6) {
                    saveData->mailList[mail->NO] = 4;
                }
#endif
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
        }
        break;
    }
}

void MailList_control::ReplyMail(ccMailData* mail)
{
    switch (preMode) {
    case 5:
        preMode = 6;

        SetMailData(mail);
        alpha = 0;

#ifdef VERSION_US
#pragma stale_hascall(1)
#elif defined(VERSION_KR) || defined(VERSION_PAL)
        if (ResSentence) {
            delete[] ResSentence;
            ResSentence = 0;
        }
        if (ResSen) {
            delete[] ResSen;
            ResSen = 0;
        }
        PreResMode = 16;
#endif
        SetViewFrame(resLayer, reLaysize.x, reLaysize.y, reLaysize.wid, reLaysize.hi, 0.85714287f);

    case 6:
        SubReplyMail(mail);

        break;
    case 7:

        if (preMode == 7) {
            if (Redel != 1) {
                Redel = 1;
                break;
            }

            if (lock != 1) {
#ifdef VERSION_JP
                if (ccSys->pad[0].push & saveData->assignPADok) {
                    SetPhot();
                    pushflg = 0;
                    pushcnt = 0;
                }
#else
                if ((ccSys->pad[0].push & saveData->assignPADok) && dtMenu->CheckMenuType() == -1) {
                    SetPhot();
                    pushflg = 0;
                    pushcnt = 0;
                }
#endif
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
        }
    }
}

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

        breakRemit = RePos;

        SetLength(RePos, breakRemit, Mail);

        WriteMail(RePos, Mail);

#ifdef VERSION_JP
        if (ResubMode == 8 && (ccSys->pad[0].push & (saveData->assignPADok | saveData->assignPADcancel))) {
            if (Resflg != 2) {
                ccSeOn(4);
                ResubMode = 9;
            }
        }
#else
        if (ResubMode == 8 && (ccSys->pad[0].push & (saveData->assignPADok | saveData->assignPADcancel)) && dtMenu->CheckMenuType() == -1) {
            if (Resflg != 2) {
                ccSeOn(4);
                ResubMode = 9;
            }
        }
#endif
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

#ifdef VERSION_JP
        else if (ccSys->pad[0].push & saveData->assignPADok) {
            ResubMode = 14;
        }
#else
        else if ((ccSys->pad[0].push & saveData->assignPADok) && dtMenu->CheckMenuType() == -1) {
            ResubMode = 14;
        }
#endif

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
            reskanji[n].SetDrawLayer(reskLayer);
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
#ifdef VERSION_JP
            ResMode = 9;
#else
            if (TempResDataDel() == 0) {
                ResMode = 9;
            }
#endif
        }
        SetA(reskanji, alpha);
        ResWindow(&reLaysize, 0);
        ReplyList(mail, ResNo);
        break;
    case 9:
#ifdef VERSION_JP
        if (ResW_RDEL_Flg) {
            if (ResNo == 0) {
                PreviewRes(&mail->oneRes, -1);
            }
            if (ResNo == 1) {
                PreviewRes(&mail->twoRes, -1);
            }
            ResW_RDEL_Flg = 0;
        }
#endif

        if (CurRepeat(0x1000)) {
            ResNo--;
            ccSeOn(6);
        }

        if (CurRepeat(0x4000)) {
            ResNo++;
            ccSeOn(6);
        }

        if (ResNo > 2) {
            ResNo = 0;
        }
        if (ResNo < 0) {
            ResNo = 2;
        }

#ifdef VERSION_JP
        if (lock > 0 && (ccSys->pad[0].push & saveData->assignPADok)) {
            pushflg = 0;
            pushcnt = 0;
            ccSeOn(4);

            if (ResNo == 0 || ResNo == 1) {
                SetResPhot();

                ResMode = 13;
                return ResNo;
            }

            else if (ResNo == 2) {
                ResMode = 15;
                lock = 1;
                SetPhot();
                return 4;
            }
        }
#else
        if (lock > 0 && (ccSys->pad[0].push & saveData->assignPADok) && dtMenu->CheckMenuType() == -1) {
            pushflg = 0;
            pushcnt = 0;
            ccSeOn(4);

            if (ResNo == 0 || ResNo == 1) {
                SetResPhot();

                ResMode = 13;
                return ResNo;
            }

            else if (ResNo == 2) {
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
#endif

        ResWindow(&reLaysize, 0);

        ReplyList(mail, ResNo);
        break;
    case 13:
#ifdef VERSION_JP
        if (ccSys->pad[0].push & saveData->assignPADcancel) {
            ResMode = 9;
            ccSeOn(7);
            ResW_RDEL_Flg = 1;
        }
        if (ccSys->pad[0].push & saveData->assignPADok) {
            ccSeOn(4);
            ResMode = 11;
            alpha = 0;
        }
#endif

        if (ResNo == 0) {
            PreviewRes(&mail->oneRes, -1);
        }
        if (ResNo == 1) {
            PreviewRes(&mail->twoRes, -1);
        }

#ifndef VERSION_JP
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
#endif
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
        if (checkNo > 1) {
            checkNo = 0;
        }
        if (checkNo < 0) {
            checkNo = 1;
        }

#ifdef VERSION_JP
        if (ccSys->pad[0].push & saveData->assignPADok) {
            ccSeOn(4);

            if (checkNo == 1) {
                if (ResNo == 0) {
                    PreviewRes(&mail->oneRes, checkNo);
                    A_Point = mail->NO;
                    saveData->SetMailStatus(A_Point, 5);
                }
                if (ResNo == 1) {
                    PreviewRes(&mail->twoRes, checkNo);
                    A_Point = mail->NO;
                    saveData->SetMailStatus(A_Point, 6);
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
#else
        if ((ccSys->pad[0].push & saveData->assignPADok) && dtMenu->CheckMenuType() == -1) {
            ccSeOn(4);

            if (checkNo == 1) {
                if (ResNo == 0) {
                    PreviewRes(&mail->oneRes, checkNo);
#ifdef VERSION_US
                    A_Point = mail->NO;
                    saveData->SetMailStatus(A_Point, 5);
#else
                    saveData->mailList[mail->NO] = 5;
#endif
                }
                if (ResNo == 1) {
                    PreviewRes(&mail->twoRes, checkNo);
#ifdef VERSION_US
                    A_Point = mail->NO;
                    saveData->SetMailStatus(A_Point, 6);
#else
                    saveData->mailList[mail->NO] = 6;
#endif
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
#endif
        if (ResMode != 15) {
            if (ResNo == 0) {
                PreviewRes(&mail->oneRes, -1);
            }
            if (ResNo == 1) {
                PreviewRes(&mail->twoRes, -1);
            }
        }

#ifdef VERSION_JP
        if (ccSys->pad[0].push & saveData->assignPADcancel) {
            ccSeOn(7);
            ResMode = 13;
            return 1;
        }
#endif

        if (ResMode != 15) {
            ResWindow(0, 0);
            CheckList(checkNo);
        }

        break;
    case 15:
        if (ResMode == 15) {
#ifndef VERSION_JP
            TempResDataDel();
#endif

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

            if (endflg == 0) {
                return 2;
            }

            if (endflg == 1) {
                return 3;
            }

            if (endflg == 3) {
                return 5;
            }
        }
        break;
    }

#ifdef VERSION_JP
    if (lock > 0 && (ccSys->pad[0].push & saveData->assignPADcancel)) {
        ccSeOn(7);
        alpha = 0;
        ResMode = 10;
        lock = 1;
        SetPhot();
        return 2;
    }
    if (ccSys->pad[0].unpush & (saveData->assignPADok | saveData->assignPADcancel)) {
        lock = 2;
    }
#else
    if ((ccSys->pad[0].unpush & (saveData->assignPADok | saveData->assignPADcancel)) && dtMenu->CheckMenuType() == -1) {
        lock = 2;
    }
#endif
    return -1;
}

inline void MailList_control::WriteMail(int pos, ccReMailData* mail)
{
    int remitpos;
    int n;

    remitpos = 0;
    for (n = pos; n < mail->line; n++) {
#if defined(VERSION_JP) || defined(VERSION_KR)
        ResSen[n].SetDrawPos(15, remitpos * 17 + 44);
#else
        ResSen[n].SetDrawPos(20, remitpos * 17 + 48);
#endif
        ResSen[n].Disp(ResSentence[n]);
        remitpos++;
        if (Numremit == remitpos) {
            break;
        }
    }

#if defined(VERSION_JP) || defined(VERSION_KR)
    ResSen[mail->line].SetDrawPos(134, 22);
    ResSen[mail->line].Disp(mail->title);
    (&(ResSen + mail->line)[1])->SetDrawPos(15, 22);
#else
    ResSen[mail->line].SetDrawPos(139, 22);
    ResSen[mail->line].Disp(mail->title);
    (&(ResSen + mail->line)[1])->SetDrawPos(20, 22);
#endif
    (ResSen + mail->line)[1].Disp(mail->from);
}

void MailList_control::PreviewRes(ccReMailData* mail, int flg)
{
    int remitpos;
    int breakRemit;
    breakRemit = 0;

    switch (PreResMode) {
    case 16:
#ifdef VERSION_JP
        SetMailData(mail);
        PreResMode = 17;
#else
        if (tmp_ResSen == 0) {
            SetMailData(mail);
            PreResMode = 17;
        }
        else {
            break;
        }
#endif
    case 17:
        MoveLine(PreResPos, mail->line);

#ifdef VERSION_US
        if (Numremit < Numremit + PreResPos) {
            breakRemit = PreResPos;
        }
#else
        if (Numremit < PreResPos + Numremit) {
            breakRemit = PreResPos;
        }
#endif
        SetLength(PreResPos, breakRemit, mail);

#ifdef VERSION_JP
        if (ccSys->pad[0].push & saveData->assignPADok) {
            PreResMode = 18;
        }
        if (ccSys->pad[0].push & saveData->assignPADcancel) {
            PreResPos = 0;
            PreResMode = 19;
        }

        WriteMail(PreResPos, mail);
#else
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
#endif
        break;

    case 18:
#ifdef VERSION_JP
        if (ccSys->pad[0].push & saveData->assignPADcancel) {
            PreResMode = 17;
        }
        if (ccSys->pad[0].push & saveData->assignPADok) {
            if (flg == 1) {
                PreResMode = 19;
            }
            if (flg == 0) {
                PreResMode = 17;
            }
        }
#else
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
#endif

        if (flg == -1 || flg == 0) {
            WriteMail(PreResPos, mail);
            SetLength(PreResPos, 0, mail);
        }
        break;
    case 19:
        if (PreResMode == 19) {
            mail->mailFlg = 1;

#ifdef VERSION_JP
            delete[] ResSentence;
            delete[] ResSen;
#else
            tmp_ResSen = ResSen;
            tmp_ResSentence = ResSentence;
#endif

            ResSentence = 0;
            ResSen = 0;

            PreResMode = 16;
        }

        break;
    }
}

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

#ifdef VERSION_JP
// Y of a window's bottom tile row
static inline float BottomRowY(float hi, int y)
{
    return hi - 8.0f + y;
}
#endif

void MailList_control::ResWindow(RECT* SetSize, int Sety)
{
    int X;
    int Y;
    RECT size;
    resmask->SetSize(8, 8);

    if (SetSize == 0) {
        size.hi = ressize.hi;
        size.wid = ressize.wid;
    }
    else {
        size.hi = SetSize->hi;
        size.wid = SetSize->wid;
    }

    for (X = 0; X <= size.wid; X += 8) {
        if (X > 7) {
            resmask->SetTexPos(8, 31, 1);
        }
        else {
            resmask->SetTexPos(0, 31, 1);
        }
        if (!(X < size.wid - 8.0f)) {
            resmask->SetTexPos(16, 31, 1);
        }

        resmask->SetPos(X, Sety);
        resmask->MakePacket(0, 1);
    }

    for (Y = 8; Y < size.hi - 8.0f; Y += 8) {
        for (X = 0; X <= size.wid; X += 8) {
            if (X == 0) {
                resmask->SetTexPos(0, 39, 1);
            }
            else {
                resmask->SetTexPos(8, 39, 1);
            }
            if (!(X < size.wid - 8.0f)) {
                resmask->SetTexPos(16, 39, 1);
            }

            resmask->SetPos(X, Y + Sety);
            resmask->MakePacket(0, 1);
        }
    }

    for (X = 0; X <= size.wid; X += 8) {
        if (X > 7) {
            resmask->SetTexPos(8, 47, 1);
        }
        else {
            resmask->SetTexPos(0, 47, 1);
        }
        if (!(X < size.wid - 8.0f)) {
            resmask->SetTexPos(16, 47, 1);
        }

#if defined(VERSION_KR) || defined(VERSION_PAL)
        resmask->SetPos(X, size.hi - 8.0f + Sety);
#else
        resmask->SetPos(X, BottomRowY(size.hi, Sety));
#endif
        resmask->MakePacket(0, 1);
    }
}

void MailList_control::SetLength(int breakRemit)
{
#if defined(VERSION_US) || defined(VERSION_JP)
    float h;
#endif
    float T;
    float Temp;
    float x;
    float y;
    float moveY;
    float Len;
#if defined(VERSION_KR) || defined(VERSION_PAL)
    T = static_cast<float>(Numremit << 4) / static_cast<float>(mailnumber << 4);

    Temp = scrsize.hi * T;
    if (Temp > scrsize.hi) {
        Temp = scrsize.hi;
    }
#else
    Len = static_cast<float>(mailnumber << 4);
    T = static_cast<float>(Numremit << 4) / Len;

    h = scrsize.hi * T;
    Temp = h;
    if (!(h <= scrsize.hi)) {
        Temp = scrsize.hi;
    }
#endif

    mask->SetTexPos(0, 23, 1);
    mask->SetTexelSize(7, 7);
    mask->SetDrawSize(scrsize.wid, Temp);

    x = laysize.wid - scrsize.wid - 3.0f;
#if defined(VERSION_KR) || defined(VERSION_PAL)
    Len = scrsize.hi - Temp;
    Len /= static_cast<float>(mailnumber - Numremit);
#else
    moveY = static_cast<float>(mailnumber - Numremit);
    Len = (scrsize.hi - Temp) / moveY;
#endif
    if (mailNO == mailnumber - 1) {
        y = 52.0f + (scrsize.hi - Temp);
    }
    else {
        y = 52.0f + Len * breakRemit;
    }
    mask->SetPos(x, y);

    mask->MakePacket(0, 1);
}

void MailList_control::SetLength(int pos, int breakRemit, ccMailData* mail)
{
#if defined(VERSION_US) || defined(VERSION_JP)
    float h;
#endif
    float T;
    float Temp;
    float x;
    float y;
    float moveY;
    float Len;
#if defined(VERSION_KR) || defined(VERSION_PAL)
    T = static_cast<float>(Numremit << 4) / static_cast<float>(mail->line << 4);

    Temp = scrsize.hi * T;
    if (Temp > scrsize.hi) {
        Temp = scrsize.hi;
    }
#else
    Len = static_cast<float>(mail->line << 4);
    T = static_cast<float>(Numremit << 4) / Len;

    h = scrsize.hi * T;
    Temp = h;
    if (!(h <= scrsize.hi)) {
        Temp = scrsize.hi;
    }
#endif

    mask->SetTexPos(0, 23, 1);
    mask->SetTexelSize(7, 7);
    mask->SetDrawSize(scrsize.wid, Temp);

    x = laysize.wid - scrsize.wid - 3.0f;
#if defined(VERSION_KR) || defined(VERSION_PAL)
    Len = scrsize.hi - Temp;
    Len /= static_cast<float>(mail->line - Numremit);
#else
    moveY = static_cast<float>(mail->line - Numremit);
    Len = (scrsize.hi - Temp) / moveY;
#endif
    if (pos + Numremit >= mail->line) {
        y = 52.0f + (scrsize.hi - Temp);
    }
    else {
        y = 52.0f + Len * breakRemit;
    }
    mask->SetPos(x, y);

    mask->MakePacket(0, 1);
}

void MailList_control::SetLength(int pos, int breakRemit, ccReMailData* mail)
{
#if defined(VERSION_US) || defined(VERSION_JP)
    float h;
#endif
    float T;
    float Temp;
    float x;
    float y;
    float moveY;
    float Len;
#if defined(VERSION_KR) || defined(VERSION_PAL)
    T = static_cast<float>(Numremit << 4) / static_cast<float>(mail->line << 4);

    Temp = scrsize.hi * T;
    if (Temp > scrsize.hi) {
        Temp = scrsize.hi;
    }
#else
    Len = static_cast<float>(mail->line << 4);
    T = static_cast<float>(Numremit << 4) / Len;

    h = scrsize.hi * T;
    Temp = h;
    if (!(h <= scrsize.hi)) {
        Temp = scrsize.hi;
    }
#endif

    mask->SetTexPos(0, 23, 1);
    mask->SetTexelSize(7, 7);
    mask->SetDrawSize(scrsize.wid, Temp);

    x = laysize.wid - scrsize.wid - 3.0f;

#if defined(VERSION_KR) || defined(VERSION_PAL)
    Len = scrsize.hi - Temp;
    Len /= static_cast<float>(mail->line - Numremit);
#else
    moveY = static_cast<float>(mail->line - Numremit);
    Len = (scrsize.hi - Temp) / moveY;
#endif
    if (pos + Numremit >= mail->line) {
        y = 52.0f + (scrsize.hi - Temp);
    }
    else {
        y = 52.0f + Len * breakRemit;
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
    if (shiftRemit < mailNO - MinMax) {
        if (SW == 1 && Listremit > 0) {
            MinMax++;
        }
    }

    if (SW == 2 && MinMax > 0) {
        if (mailNO - UpRemit < MinMax) {
            MinMax--;
        }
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

int MailList_control::InfoWindow()
{
#ifdef VERSION_US
#pragma stale_hascall(1, 1, 1)
#endif
    SetViewFrame(resLayer, 160.0f, 50.0f, ressize.wid, ressize.hi, 0.85714287f);

#ifdef VERSION_PAL
    InfoKanji->SetPos(LOCALIZED(48.0f, 48.0f, 67.0f, 72.0f, 48.0f), 28.0f);
#elif defined(VERSION_US)
    InfoKanji->SetPos(48.0f, 28.0f);
#else
    InfoKanji->SetPos(24.0f, 25.0f);
#endif

    InfoKanji->Disp(STR_NEWMAIL, -1, 1.0f, 1.0f);
    ResWindow(0, 0);
    resmask->SendPacket();
    counter++;
    return counter;
}

void MailList_control::InfoWindowEnd()
{
#ifdef VERSION_US
#pragma stale_hascall(1, 1, 1)
#endif
    SetViewFrame(resLayer, 200.0f, 150.0f, ressize.wid, ressize.hi, 0.85714287f);

#ifdef VERSION_PAL
    InfoKanji->SetPos(LOCALIZED(72.0f, 52.0f, 52.0f, 55.0f, 46.0f), 30.0f);
#elif defined(VERSION_US)
    InfoKanji->SetPos(72.0f, 30.0f);
#else
    InfoKanji->SetPos(50.0f, 30.0f);
#endif

    InfoKanji->Disp(STR_SEND_COMP, -1, 1.0f, 1.0f);
    ResWindow(0, 0);
}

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
