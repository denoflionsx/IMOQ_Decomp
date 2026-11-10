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

inline ccClump::ccClump(ccStream* ccsc, const char* name)
{
    Init(static_cast<ccClumpChunk*>(ccsc->GetChunkAdrsF(name, 0)));
}

#include "source/mailer.h"

static char* STR_YES = "YES\0";
static char* STR_NO = "NO\0";
static char* STR_NORES = "Don't reply\0";
static char* STR_SEND_COMP = "Reply sent.\0";
static char* STR_SEL_REMAIL = "Choose reply e-mail.\0";
static char* STR_SEND_MAIL = "Send e-mail?\0";
static char* STR_NEWMAIL = "You have new mail.\0";
static char* STR_MAIL = "You have \0 new mail.\0No new mail.\0 new mails.\0";

#include "source/namemsg.h"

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

// Y of a window's bottom tile row. The name is ours; retail inlines it, which makes MWCC
// evaluate this SetPos argument before resmask.
static inline float BottomRowY(float hi, int y)
{
    return hi - 8.0f + y;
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

MailList_control::MailList_control()
{
    int n;

    // The explicit this-> on each store sets MWCC's float-constant order for the SetFrame calls.
    this->reflg = 0;
    this->mailnumber = 0;
    this->mail = 0;
    this->preMode = 5;
    this->MailMode = 1;
    this->mailNO = 0;
    this->pushflg = 0;
    this->pushcnt = 0;
    this->counter = 0;
    this->kanji = 0;
    this->Numremit = 14;
    this->Mailview = 0;
    this->kMail = 0;
    this->NowPhot = 0;
    this->OldPhot = 0;
    this->kMail = 0;
    this->sentence = 0;
    this->ResSentence = 0;
    this->ResSen = 0;
    this->shiftRemit = 9;
    this->UpRemit = 4;
    this->IconScale = 1.0f;
    this->IconSFlg = 1;
    this->NewMailNum = 0;
    this->reskanji = 0;
    this->RepeatCount = 30;
    this->tmp_ResSen = 0;
    this->tmp_ResSentence = 0;
    Resetmail();
    this->laysize.x = 167.0f;
    this->laysize.y = 70.0f;
    this->laysize.wid = 318.0f;
    this->laysize.hi = 250.0f;
    this->scrsize.x = 5.0f;
    this->scrsize.y = 0.0f;
    this->scrsize.wid = 4.0f;
    this->scrsize.hi = 224.0f;
    this->resLayer = new ccLayer(128, 0);
    this->reskLayer = new ccLayer(129, 0);
    this->ressize.x = 90.0f;
    this->ressize.y = 230.0f;
    this->ressize.wid = 224.0f;
    this->ressize.hi = 72.0f;
    this->reLaysize.x = 90.0f;
    this->reLaysize.y = 270.0f;
    this->reLaysize.wid = 224.0f;
    this->reLaysize.hi = 80.0f;
    SetViewFrame(resLayer, reLaysize.x, reLaysize.y, reLaysize.wid, reLaysize.hi, 0.85714287f);
    SetViewFrame(reskLayer, reLaysize.x, reLaysize.y, reLaysize.wid, reLaysize.hi, 0.85714287f);
    this->resmask = new ccMask(300, 0);
    resmask->layer = resLayer;
    resmask->SetTex("xddesk01", "TEX_xddcurs1", 1);
    this->InfoKanji = new ccKanji[1];
    for (n = 0; n < 1; n++) {
        SetLayer(&InfoKanji[n], resLayer);
        InfoKanji[n].SetColor(7);
    }
    this->MailnumKanji = new ccKanji;
    this->PhotName[0] = "CMP_xddphot01";
    this->PhotName[1] = "CMP_xddphot02";
    this->PhotName[2] = "CMP_xddphot03";
    this->PhotName[3] = "CMP_xddphot04";
    this->PhotName[4] = "CMP_xddphot05";
    this->PhotName[5] = "CMP_xddphot06";
    this->PhotName[6] = "CMP_xddphot07";
    this->PhotName[7] = "CMP_xddphot08";
    this->PhotName[8] = "CMP_xddphot09";
    this->PhotName[9] = "CMP_xddphot10";
    this->PhotName[10] = "CMP_xddphot11";
    this->PhotName[11] = "CMP_xddphot12";
    this->PhotName[12] = "CMP_xddphot13";
    this->PhotName[13] = "CMP_xddphot14";
    this->PhotName[14] = "CMP_xddphot15";
    this->PhotName[15] = "CMP_xddphot16";
    this->PhotName[16] = "CMP_xddphot17";
    this->PhotName[17] = "CMP_xddphot18";
    this->PhotName[18] = "CMP_xddphot19";
    this->PhotName[19] = "CMP_xddphot20";
    this->PhotName[20] = "CMP_xddphot21";
    this->PhotName[21] = "CMP_xddphot22";
    this->PhotName[22] = "CMP_xddphot23";
    this->PhotName[23] = "CMP_xddphot24";
    this->PhotName[24] = "CMP_xddphot25";
    this->PhotName[25] = "CMP_xddphot26";
    this->PhotName[26] = "CMP_xddphot27";
}

MailList_control::~MailList_control()
{
    if (kanji != 0) {
        delete[] kanji;
    }
    if (Mailview != 0) {
        delete Mailview;
    }
    if (OldPhot != 0) {
        delete OldPhot;
        OldPhot = 0;
    }
    if (NowPhot != 0) {
        delete NowPhot;
        NowPhot = 0;
    }
    if (reskanji != 0) {
        delete[] reskanji;
    }
    if (sentence != 0) {
        delete[] sentence;
    }
    if (kMail != 0) {
        delete[] kMail;
    }
    if (ResSentence != 0) {
        delete[] ResSentence;
    }
    if (ResSen != 0) {
        delete[] ResSen;
    }
    TempResDataDel();
    delete[] InfoKanji;
    delete MailnumKanji;
    delete resLayer;
    delete reskLayer;
    delete resmask;
}

void MailList_control::SetBack(ccStream* ccsc, ccLayer* layer, ccMask* mask1)
{
    // The explicit this-> here and the destructor's != 0 tests set MWCC's float-argument order
    // for the SetFrame call.
    this->mask = mask1;
    this->kanjiLayer = layer;
    this->SetViewFrameAx(kanjiLayer, laysize.x, laysize.y, laysize.wid, laysize.hi, 1.0f, 0.85714287f);
    SetLayer(MailnumKanji, kanjiLayer);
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
    return NewFlg;
}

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

void MailList_control::WriteMail(int pos, ccMailData* mail)
{
    int remitpos;
    int n;

    remitpos = 0;
    for (n = pos; n < mail->line; n++) {
        kMail[n].SetPos(8.0f, remitpos * 17 + 48);
        kMail[n].Disp(sentence[n]);
        remitpos++;
        if (Numremit == remitpos) {
            break;
        }
    }
    kMail[mail->line].SetPos(140.0f, 24.0f);
    kMail[mail->line].Disp(mail->title);
    (kMail + mail->line)[1].SetPos(22.0f, 24.0f);
    (kMail + mail->line)[1].Disp(mail->from);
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
                kanji[n].Disp(colortitle);
                strcat(colorfrom, mail->from);
                (kanji + n)[1].SetPos(20.0f, counter * 17 + 48);
                (kanji + n)[1].Disp(colorfrom);
                csr = counter;
            }
            else {
                kanji[n].SetPos(139.0f, counter * 17 + 48);
                kanji[n].Disp(mail->title);
                (kanji + n)[1].SetPos(20.0f, counter * 17 + 48);
                (kanji + n)[1].Disp(mail->from);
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
        MailnumKanji->Disp(STR);
    }
    else {
        MailnumKanji->SetPos(20.0f, 3.0f);
        MailnumKanji->Disp(ccKanjiStrSeparate(STR_MAIL, 2));
    }
    TimeAlphaCurDraw(0, csr * 17 + 53, 0, 0);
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
        SetLength(PrePos, PrePos, mail);
        WriteMail(PrePos, mail);
        if ((ccSys->pad[0].push & saveData->assignPADcancel) && dtMenu->CheckMenuType() == -1) {
            preMode = 7;
            ccSeOn(7);
        }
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
                check = saveData->GetMailStatus(mail->NO);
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
        }
        break;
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
        if (ResNo > 2) {
            ResNo = 0;
        }
        if (ResNo < 0) {
            ResNo = 2;
        }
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
        ResWindow(&reLaysize, 0);
        ReplyList(mail, ResNo);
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
        if (checkNo > 1) {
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
                    A_Point = mail->NO;
                    saveData->SetMailStatus(A_Point, 5);
                }
                if (ResNo == 1) {
                    PreviewRes(&mail->twoRes, checkNo);
                    A_Point = mail->NO;
                    saveData->SetMailStatus(A_Point, 6);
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
        if (ResMode == 15) {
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
    if ((ccSys->pad[0].unpush & (saveData->assignPADok | saveData->assignPADcancel)) && dtMenu->CheckMenuType() == -1) {
        lock = 2;
    }
    return -1;
}

static inline void SetPosition(ccKanji* kanji, int x, int y)
{
    kanji->dx = x;
    kanji->dy = y;
}

inline void MailList_control::WriteMail(int pos, ccReMailData* mail)
{
    int remitpos;
    int n;

    remitpos = 0;
    for (n = pos; n < mail->line; n++) {
        SetPosition(&ResSen[n], 20, remitpos * 17 + 48);
        ResSen[n].Disp(ResSentence[n]);
        remitpos++;
        if (Numremit == remitpos) {
            break;
        }
    }
    SetPosition(&ResSen[mail->line], 139, 22);
    ResSen[mail->line].Disp(mail->title);
    SetPosition(&(ResSen + mail->line)[1], 20, 22);
    (ResSen + mail->line)[1].Disp(mail->from);
}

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
        if (PreResMode == 19) {
            mail->mailFlg = 1;
            tmp_ResSen = ResSen;
            tmp_ResSentence = ResSentence;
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
        if (X > 7) {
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
        if (X > 7) {
            resmask->SetTexPos(8, 47, 1);
        }
        else {
            resmask->SetTexPos(0, 47, 1);
        }
        if (!(X < wid - 8.0f)) {
            resmask->SetTexPos(16, 47, 1);
        }
        resmask->SetPos(X, BottomRowY(hi, Sety));
        resmask->MakePacket(0, 1);
    }
}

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

int MailList_control::InfoWindow()
{
    // FAKEMATCH: the dead local and empty if shift arena state for SetViewFrame's float order.
    int dummy;

    if (0) {
    }
    SetViewFrame(resLayer, 160.0f, 50.0f, ressize.wid, ressize.hi, 0.85714287f);
    InfoKanji->SetPos(48.0f, 28.0f);
    InfoKanji->Disp(STR_NEWMAIL, -1, 1.0f, 1.0f);
    ResWindow(0, 0);
    resmask->SendPacket();
    counter++;
    return counter;
}

void MailList_control::InfoWindowEnd()
{
    // FAKEMATCH: the dead local and empty if shift arena state for SetViewFrame's float order.
    int dummy;

    if (0) {
    }
    SetViewFrame(resLayer, 200.0f, 150.0f, ressize.wid, ressize.hi, 0.85714287f);
    InfoKanji->SetPos(72.0f, 30.0f);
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
