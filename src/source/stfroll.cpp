#line 2 "D:\\usr\\RpgUS\\prog\\source\\stfroll.cpp"
#include "stdlib.h"
#include "source/calc.h"
#include "string.h"
#include "source/ccSaveData.h"
#include "source/filelib.h"
#include "source/mother.h"
#include "source/sndlib.h"
#include "source/srdata.h"
#include "source/world_man.h"
#include "system/font.h"
#include "system/sprite.h"
#include "system/syslayer.h"
#include "system/sysview.h"
#include "system/system.h"
#include "system/thread.h"

class ccThStaffRollCtrl;

static void ccTransCode2Name(unsigned char* outBuffer, unsigned char* inBuffer, int bufferSize);

class LINKELEMENT_T {
public:
    /* 0x000 */ ccSRData* data;
    /* 0x004 */ LINKELEMENT_T* next;
    /* 0x008 */ ccKanji kanji;
    /* 0x0F0 */ ccKanji kanjiBack;
    /* 0x1D8 */ int x;
    /* 0x1DC */ int y;
    /* 0x1E0 */ char convertBuffer[53];

    LINKELEMENT_T* Next()
    {
        return next;
    }
}; /* size 0x218 */
#ifdef __MWERKS__
typedef char check_size_LINKELEMENT_T[sizeof(LINKELEMENT_T) == 0x218 ? 1 : -1];
#endif

inline void SetKanjiTransp(ccSprite* k, float t)
{
    k->transp = t;
}

class ccThStaffRollLine {
public:
    /* 0x000 */ ccKanji* m_kanji;
    /* 0x004 */ ccLayer* m_setLayer;
    /* 0x008 */ ccThStaffRollCtrl* m_setCtrl;
    /* 0x00C */ char m_viewBuffer[53];
    /* 0x041 */ char m_strBuild[53];
    /* 0x076 */ char m_strStop[53];
    /* 0x0AB */ char m_stopFlgTbl[26];
    /* 0x0C5 */ char m_strFix[53];
    /* 0x0FC */ int m_lineIndex;
    /* 0x100 */ float m_transparency;
    /* 0x104 */ float m_backShadowAlpha;
    /* 0x108 */ int m_x;
    /* 0x10C */ int m_y;
    /* 0x110 */ LINKELEMENT_T* m_linkRoot;

    ccThStaffRollLine();
    ~ccThStaffRollLine();
    void Draw(const char* str);
    void Init();
    void SetLink(ccSRData* data);
    void ClearLink();
    void StopChar(int n);
    void Build();
    void DrawFix();
    void Except();
    void DrawBackShadow(ccMask*);

    char* ViewBuffer()
    {
        return m_viewBuffer;
    }

    char* StrBuild()
    {
        return m_strBuild;
    }

    char* StrStop()
    {
        return m_strStop;
    }

    char* StopFlgTbl()
    {
        return m_stopFlgTbl;
    }

    LINKELEMENT_T* LinkRoot()
    {
        return m_linkRoot;
    }

    float BackShadowAlpha()
    {
        return m_backShadowAlpha;
    }

    ccLayer* Layer()
    {
        return m_setLayer;
    }

    void SetLayer(ccLayer* l)
    {
        if (!l) {
            l = &sysLayer;
        }

        m_kanji->SetDrawLayer(l);
        m_setLayer = l;
    }

    void SetKt(short kt)
    {
        SetKanjiKt(m_kanji, kt);
    }

    unsigned char IsAllStop()
    {
        char* tbl = m_stopFlgTbl;
        int n = 26;

        while (n--) {
            if (*tbl == 0) {
                return 0;
            }

            tbl++;
        }

        return 1;
    }
}; /* size 0x114 */
typedef char check_size_ccThStaffRollLine[sizeof(ccThStaffRollLine) == 0x114 ? 1 : -1];

class ccThStaffRollCtrl {
public:
    /* 0x0000 */ ccThStaffRollLine m_lineTbl[19];
    /* 0x147C */ ccKanji* m_kDataTbl;
    /* 0x1480 */ ccLayer* m_layer;
    /* 0x1484 */ ccMask* m_maskBG;
    /* 0x1488 */ ccMask* m_maskBackShadow;
    /* 0x148C */ char m_lineBuffer[53];
    /* 0x14C4 */ ccBufferSampling* m_bs;
    /* 0x14C8 */ int m_status;
    /* 0x14CC */ int m_count;
    /* 0x14D0 */ int m_prevCount;
    /* 0x14D4 */ int m_proccess;
    /* 0x14D8 */ int m_pageIndex;
    /* 0x14DC */ int m_pageNum;

    int PageNum()
    {
        return m_pageNum;
    }

    /* 0x14E0 */ int m_exit;
    /* 0x14E4 */ float m_scale;
    /* 0x14E8 */ float m_rot;
    /* 0x14EC */ float m_rad;
    /* 0x14F0 */ unsigned int m_abgr;
    /* 0x14F4 */ float m_w;
    /* 0x14F8 */ float m_h;
    /* 0x14FC */ float m_cx;
    /* 0x1500 */ float m_cy;
    /* 0x1504 */ float m_ax;
    /* 0x1508 */ float m_ay;
    /* 0x150C */ float m_transparency;
    /* 0x1510 */ float m_bgTransparency;
    /* 0x1514 */ int m_stopTimeRate;
    /* 0x1518 */ int m_stopNumRate;

    ccThStaffRollCtrl();
    ~ccThStaffRollCtrl();
    void Main();
    void ChangeStatus(int s);
    void ChangePage(int n);
    void BuildPage(int page);
    void _Random();
    void _Fix();
    void _End();
    void _BGOnly();

    char* LineBuffer()
    {
        return m_lineBuffer;
    }

    ccThStaffRollLine* LineTbl()
    {
        return m_lineTbl;
    }
}; /* size 0x151c */
typedef char check_size_ccThStaffRollCtrl[sizeof(ccThStaffRollCtrl) == 0x151c ? 1 : -1];

static int SR_RND_FADEIN_TIME = 66;
static int SR_RND_FADEOUT_TIME = 60;
static int SR_BG_FIX_TIME = 110;
static int SR_BG_FADEIN_TIME = 60;
static int SR_BG_FADEOUT_TIME = 30;
static int SR_ONLYBG_FADEIN_TIME = 60;
static int SR_ONLYBG_FADEOUT_TIME = 96;
static int SR_ONLYBG_FIX_TIME = 110;
static char* SR_CCS_NAME;

static ccFileList stfRollFileList[4] = {
    { 3, "stfroll1" },
    { 3, "stfroll2" },
    { 3, "stfroll3" },
    { 3, "stfroll3" },
};

static void ccTransCode2Name(unsigned char* outBuffer, unsigned char* inBuffer, int bufferSize)
{
    int writeIndex;
    char* playerName;
    char* playerRealName;
    int i;
    writeIndex = 0;

    for (i = 0; i < (int)(bufferSize & 0xFFFFFFFE) || writeIndex < (int)(bufferSize & 0xFFFFFFFE); i += 2) {
        if (inBuffer[i] == 0) {
            break;
        }
        if (inBuffer[i] == '#') {
            if (inBuffer[i + 1] == '0') {
                int readIndex = 0;
                playerName = PlName();
                for (;;) {
                    if (writeIndex >= (bufferSize & ~1) || playerName[readIndex] == 0) {
                        break;
                    }

                    outBuffer[writeIndex] = playerName[readIndex];
                    readIndex++;
                    writeIndex++;
                }
            }

            else if (inBuffer[i + 1] == '1') {
                int readIndex = 0;
                playerRealName = PlRealName();
                for (;;) {
                    if (writeIndex >= (bufferSize & ~1) || playerRealName[readIndex] == 0) {
                        break;
                    }

                    outBuffer[writeIndex] = playerRealName[readIndex];
                    readIndex++;
                    writeIndex++;
                }
            }
            else {
                outBuffer[writeIndex++] = inBuffer[i];
                outBuffer[writeIndex++] = inBuffer[i + 1];
            }
        }
        else {
            outBuffer[writeIndex++] = inBuffer[i];
            outBuffer[writeIndex++] = inBuffer[i + 1];
        }
    }
}

// Fills the buffer with random double-byte characters
static void ccGetRandomSJIS(char* buffer, int size)
{
    unsigned char* str = (unsigned char*)buffer;
    int i;

    size = size / 2 * 2;
    if (size <= 0) {
        return;
    }

    for (i = 0; i < size; i += 2) {
        switch (abs(rand() % 6)) {
        case 0:
            // Kanji
            str[i] = abs(rand()) % 11 + 0x88;
            switch (str[i]) {
            case 0x88:
                str[i + 1] = abs(rand()) % 96 + 0x9F;
                break;
            default:
                str[i + 1] = abs(rand()) % 191 + 0x40;
                break;
            }
            break;
        case 2:
            // Hiragana
            str[i] = 0x82;
            str[i + 1] = abs(rand()) % 82 + 0x9F;
            break;
        case 1:
            // Katakana
            str[i] = 0x83;
            str[i + 1] = abs(rand()) % 87 + 0x40;
            break;
        case 5:
            // Digits
            str[i] = 0x82;
            str[i + 1] = abs(rand()) % 10 + 0x4F;
            break;
        case 4:
            // Upper case
            str[i] = 0x82;
            str[i + 1] = abs(rand()) % 26 + 0x60;
            break;
        case 3:
            // Lower case
            str[i] = 0x82;
            str[i + 1] = abs(rand()) % 26 + 0x81;
            break;
        }
    }
}

void ccThStaffRollDelete(void* data)
{
    delete (ccThStaffRollCtrl*)data;
    ccFileListDeleteOne(&stfRollFileList[volumeNum - 1]);
}

void ccThStaffRoll(void* data)
{
    char* ccsNameTbl[4] = { "stfroll1", "stfroll2", "stfroll3", "stfroll3" };
    ccTscb* tsm;
    ccThStaffRollCtrl* sr;
    tsm = (ccTscb*)data;
    SR_CCS_NAME = ccsNameTbl[volumeNum - 1];

    ccLoadFLAddOne(&stfRollFileList[volumeNum - 1]);

    sr = new ccThStaffRollCtrl;

    ((ccTscb*)data)->name = "STAFF ROLL";
    ((ccTscb*)data)->func = ccThStaffRollDelete;
    ((ccTscb*)data)->tmng = sr;

    ccBgmPlay(1);
    ((ccTscb*)data)->Breath(2);
    do {
        ((ccTscb*)data)->Breath(1);

        sr->Main();
    } while (sr->m_exit == 0);

    ccBgmStop();

    for (((ccTscb*)data)->param[0] = 1;;) {
        ((ccTscb*)data)->Breath(1);
    }
}

static inline char* CcsName()
{
    return SR_CCS_NAME;
}

ccThStaffRollCtrl::ccThStaffRollCtrl()
{
    int i;
    ccThStaffRollLine* lineTbl;
    int x, y;
    ccSRDataGrp* grp;
    srand(ccSys->count);

    lineTbl = LineTbl();

    m_layer = new ccLayer(0xC8, 0);
    m_layer->SetFrame(0.0f, 0.0f, 512.0f, 384.0f, 256.0f, 192.0f, 1.0f, 1.0f);
    for (i = 0; i < 19; i++) {
        lineTbl->SetLayer(m_layer);
        lineTbl->m_setCtrl = this;
        lineTbl->m_lineIndex = i;
        x = -256;
        lineTbl->m_x = x;
        y = i * 20 - 192;
        lineTbl->m_y = y;
        lineTbl++;
    }

    grp = g_srDataGrp;
    m_pageNum = 0;
    m_pageIndex = 0;
    while (1) {
        if (!grp->data && !grp->dataNum && !grp->bgName) {
            break;
        }
        m_pageNum++;
        grp++;
    }

    m_bs = new ccBufferSampling;
    m_scale = 0.0f;
    m_rot = 0.0f;
    m_abgr = 0x40808080;
    m_rad = 0.0f;

    m_maskBG = new ccMask(1, 0);
    m_maskBG->layer = m_layer;

    m_maskBackShadow = 0;

    ChangeStatus(3);
    ChangePage(0);
    m_exit = 0;

    m_stopNumRate = 26 / SR_RND_FADEIN_TIME;
    if (m_stopNumRate == 0) {
        m_stopNumRate = 1;
    }
    m_stopTimeRate = SR_RND_FADEIN_TIME / 26;
}

ccThStaffRollCtrl::~ccThStaffRollCtrl()
{
    delete m_bs;
    delete m_maskBG;
    delete m_layer;

    if (m_maskBackShadow) {
        delete m_maskBackShadow;
    }
}

void ccThStaffRollCtrl::Main()
{
    if (m_pageNum > m_pageIndex) {
        ccLayer::active = m_layer;

        switch (m_status) {
        case 0:
            _Random();
            break;

        case 1:
            _Fix();
            break;

        case 2:
            _End();
            break;

        case 3:
            _BGOnly();
            break;

        default:
            ChangeStatus(0);
            break;
        }

        worldman->SetActiveLayer(0);
    }
}

void ccThStaffRollCtrl::ChangeStatus(int s)
{
    m_status = s;
    m_count = 0;
    m_prevCount = 0;
    m_proccess = 0;
}

void ccThStaffRollCtrl::ChangePage(int n)
{
    int pn;
    ccSRDataGrp* grp;
    char* bgName;
    m_scale = 0.0f;
    m_rot = 0.0f;
    m_abgr = 0xC0808080;

    m_w = 512.0f;
    m_h = 384.0f;
    m_cx = 256.0f;
    m_cy = 192.0f;

    if (n == 0 || n == m_pageNum - 1) {
        m_ax = 1.0f;
        m_ay = 1.0f;
    }
    else {
        m_ax = 5.0f;
        m_ay = 5.0f;
    }

    m_layer->SetFrame(0.0f, 0.0f, m_w, m_h, m_cx, m_cy, m_ax, m_ay);
    m_layer->view->SetLayerCenter(m_cx, m_cy);
    m_transparency = 0.0f;

    pn = PageNum();

    if (pn <= n) {
        m_exit = 1;
        return;
    }
    grp = g_srDataGrp;

    bgName = grp[n].bgName;

    m_maskBG->SetTex(CcsName(), bgName, 1);
    m_bgTransparency = 0.0f;

    m_pageIndex = n;

    if (grp[n].data) {
        ChangeStatus(0);

        BuildPage(n);
    }
    else {
        ChangeStatus(3);
    }
}

void ccThStaffRollCtrl::BuildPage(int page)
{
    ccThStaffRollLine* lineTbl;
    int tblNum;
    ccSRDataGrp* grp;
    ccSRData* dataTbl;
    int dataNum;
    int lineIndex;

    lineTbl = m_lineTbl;
    tblNum = 19;
    while (tblNum--) {
        lineTbl->Init();
        lineTbl++;
    }

    grp = g_srDataGrp;
    dataTbl = grp[page].data;
    dataNum = grp[page].dataNum;

    lineTbl = m_lineTbl;
    while (dataNum--) {
        lineIndex = dataTbl->y;
        if (lineIndex == -1) {
            lineIndex = 9;
        }
        else if (lineIndex == -2) {
            lineIndex = 18;
        }

        lineTbl[lineIndex].SetLink(dataTbl);

        dataTbl++;
    }

    tblNum = 19;
    while (tblNum--) {
        lineTbl->Build();
        lineTbl++;
    }
}

void ccThStaffRollCtrl::_Random()
{
    ccThStaffRollLine* line;
    int i;
    char* lineBuffer;
    float t, w, h, cx, cy, ax, ay;
    int stopNum, allStop;
    line = m_lineTbl;

    lineBuffer = LineBuffer();
    t = m_transparency;

    w = m_w;
    h = m_h;
    cx = m_cx;
    cy = m_cy;
    ax = m_ax;
    ay = m_ay;

    ax -= 5.0f / SR_RND_FADEIN_TIME;
    ay -= 5.0f / SR_RND_FADEIN_TIME;
    if (ax < 1.0f) {
        ax = 1.0f;
    }
    if (ay < 1.0f) {
        ay = 1.0f;
    }
    m_ax = ax;
    m_ay = ay;

    t += 1.0f / SR_RND_FADEIN_TIME;
    if (!(t <= 1.0f)) {
        t = 1.0f;
    }
    m_transparency = t;

    m_layer->SetFrame(0.0f, 0.0f, w, h, cx, cy, ax, ay);

    for (i = 0; i < 19; i++) {
        ccGetRandomSJIS(lineBuffer, 53);
        lineBuffer[52] = 0;
        line->m_transparency = t;
        line->Draw(lineBuffer);
        line++;
    }

    stopNum = m_stopNumRate;
    allStop = 1;

    if (m_stopTimeRate == m_count - m_prevCount) {
        m_prevCount = m_count;

        line = m_lineTbl;
        for (i = 0; i < 19; i++) {
            if (line->IsAllStop() == 0) {
                allStop = 0;

                line->StopChar(stopNum);
            }
            line++;
        }
    }
    else if (m_count + m_stopTimeRate > SR_RND_FADEIN_TIME) {
        line = m_lineTbl;
        for (i = 0; i < 19; i++) {
            if (line->IsAllStop() == 0) {
                line->StopChar(26);
            }
            line++;
        }

        allStop = 1;
    }
    m_count++;

    if (allStop && t == 1.0f) {
        ChangeStatus(1);

        line = m_lineTbl;
        for (i = 0; i < 19; i++) {
            line->Except();
            line++;
        }
    }
}

void ccThStaffRollCtrl::_Fix()
{
    ccThStaffRollLine* line;
    int i;
    int allOut;
    float t;
    float bgt;
    line = m_lineTbl;

    t = m_transparency;

    bgt = m_bgTransparency;
    allOut = 0;

    for (i = 0; i < 19; i++) {
        line->m_transparency = 1.0f;
        line->DrawFix();
        line->m_transparency = t;
        line->Draw(0);
        line++;
    }
    {
        int i;
        ccMask* maskBG;
        line = m_lineTbl;
        for (i = 0; i < 19; i++) {
            line->m_backShadowAlpha = m_bgTransparency;
            line->DrawBackShadow(m_maskBackShadow);
            line++;
        }

        maskBG = m_maskBG;
        maskBG->transp = m_bgTransparency;
        maskBG->SetTexPos(0, 0, 1);
        maskBG->SetDrawSize(512.0f, 384.0f);
        maskBG->SetTexelSize(512, 512);
        maskBG->SetPos(-256.0f, -192.0f);
        maskBG->MakePacket(0, 1);
        maskBG->SendPacket();
    }

    if (t == 0.0f && bgt == 1.0f) {
        ChangeStatus(2);
        m_transparency = 1.0f;
    }
    else {
        t -= 1.0f / SR_RND_FADEOUT_TIME;
        if (t < 0.0f) {
            t = 0.0f;
        }
        m_transparency = t;

        bgt += 1.0f / SR_BG_FADEIN_TIME;
        if (bgt > 1.0f) {
            bgt = 1.0f;
        }
        m_bgTransparency = bgt;
    }
}

void ccThStaffRollCtrl::_End()
{
    ccThStaffRollLine* line;
    int tblNum;
    float t, bgt;
    int i;
    ccMask* maskBG;
    tblNum = 19;
    t = m_transparency;
    bgt = m_bgTransparency;

    switch (m_proccess) {
    case 0:

        m_layer->SetFrame(0.0f, 0.0f, m_w, m_h, m_cx, m_cy, m_ax, m_ay);

        if (m_count++ >= SR_BG_FIX_TIME) {
            m_ax -= 1.0f / SR_BG_FADEOUT_TIME;
            m_ay -= 1.0f / SR_BG_FADEOUT_TIME;
            if (m_ax < 0.0f) {
                m_ax = 0.0f;
            }
            if (m_ay < 0.0f) {
                m_ay = 0.0f;
            }

            t -= 1.0f / SR_BG_FADEOUT_TIME;
            if (t < 0.0f) {
                ChangePage(m_pageIndex + 1);
                return;
            }
            m_transparency = t;

            bgt -= 1.0f / SR_BG_FADEOUT_TIME;
            if (bgt < 0.0f) {
                bgt = 0.0f;
            }
            m_bgTransparency = bgt;
        }
        break;
    }

    line = m_lineTbl;
    while (tblNum--) {
        line->m_transparency = t;
        line->DrawFix();
        line++;
    }

    line = m_lineTbl;
    for (i = 0; i < 19; i++) {
        line->m_backShadowAlpha = m_bgTransparency;
        line->DrawBackShadow(m_maskBackShadow);
        line++;
    }

    maskBG = m_maskBG;
    maskBG->transp = m_bgTransparency;
    maskBG->SetTexPos(0, 0, 1);
    maskBG->SetDrawSize(512.0f, 384.0f);
    maskBG->SetTexelSize(512, 512);
    maskBG->SetPos(-256.0f, -192.0f);
    maskBG->MakePacket(0, 1);
    maskBG->SendPacket();
}

void ccThStaffRollCtrl::_BGOnly()
{
    float t;
    ccMask* maskBG;
    t = m_bgTransparency;

    switch (m_proccess) {
    case 0:
        t += 1.0f / SR_ONLYBG_FADEIN_TIME;
        if (t > 1.0f) {
            t = 1.0f;
            m_proccess++;
        }
        break;
    case 1:

        if (m_count++ == SR_ONLYBG_FIX_TIME) {
            m_proccess++;
        }
        break;
    case 2:

        t -= 1.0f / SR_ONLYBG_FADEOUT_TIME;
        if (t < 0.0f) {
            ChangePage(m_pageIndex + 1);
            return;
        }
        break;
    }

    maskBG = m_maskBG;
    maskBG->transp = m_bgTransparency;
    maskBG->SetTexPos(0, 0, 1);

    if (m_pageIndex == PageNum() - 1) {
        maskBG->SetTexelSize(512, 20);
        maskBG->SetPos(-256.0f, -7.0f);
        maskBG->SetDrawSize(512.0f, 20.0f);
    }
    else {
        maskBG->SetTexelSize(512, 512);
        maskBG->SetPos(-256.0f, -192.0f);
        maskBG->SetDrawSize(512.0f, 384.0f);
    }
    maskBG->MakePacket(0, 1);
    maskBG->SendPacket();

    m_bgTransparency = t;
}

ccThStaffRollLine::ccThStaffRollLine()
{
    m_y = m_x = 0;
    m_linkRoot = 0;
    m_kanji = new ccKanji;

    SetKt(1);

    SetLayer(&sysLayer);
    Init();
    m_setCtrl = 0;
    m_lineIndex = 0;
    m_backShadowAlpha = 0.0f;
}

ccThStaffRollLine::~ccThStaffRollLine()
{
    delete m_kanji;
    ClearLink();
}

void ccThStaffRollLine::Draw(const char* str)
{
    ccKanji* kanji;
    char* stopFlgTbl;
    char* stopStrBuffer;
    char* viewBuffer;
    int i;
    kanji = m_kanji;
    stopFlgTbl = StopFlgTbl();
    stopStrBuffer = StrStop();
    viewBuffer = ViewBuffer();

    if (str) {
        memcpy(viewBuffer, str, 53);

        for (i = 0; i < 26; i++) {
            if (stopFlgTbl[i]) {
                if (stopStrBuffer[i * 2] != 0 && stopStrBuffer[i * 2 + 1] != 0 && stopStrBuffer[i * 2] != 0x81
                    && stopStrBuffer[i * 2 + 1] != 0x40) {
                    viewBuffer[i * 2] = stopStrBuffer[i * 2];
                    viewBuffer[i * 2 + 1] = stopStrBuffer[i * 2 + 1];
                }
                else {
                    stopStrBuffer[i * 2] = str[i * 2];
                    stopStrBuffer[i * 2 + 1] = str[i * 2 + 1];
                    viewBuffer[i * 2] = stopStrBuffer[i * 2];
                    viewBuffer[i * 2 + 1] = stopStrBuffer[i * 2 + 1];
                }
            }
        }
    }

    kanji->SetDrawPos(m_x, m_y);
    kanji->transp = m_transparency;
    kanji->Disp(viewBuffer, -1, 1.0f, 1.0f);
    kanji->SetColor(7);
}

void ccThStaffRollLine::Init()
{
    m_transparency = 1.0f;
    SetKanjiTransp(m_kanji, 1.0f);

    ClearLink();

    memset(m_viewBuffer, 0, 53);
    memset(m_strBuild, 0, 53);
    memset(m_strStop, 0, 53);
    memset(m_stopFlgTbl, 0, 26);
    memset(m_strFix, 0, 53);
}

void ccThStaffRollLine::SetLink(ccSRData* data)
{
    LINKELEMENT_T* newElm;
    LINKELEMENT_T* last;
    newElm = new LINKELEMENT_T;
    newElm->data = data;
    newElm->next = 0;
    newElm->kanji.SetDrawLayer(Layer());

    newElm->kanji.kt = 1;
    newElm->kanjiBack.SetDrawLayer(Layer());
    newElm->kanjiBack.kt = 1;

    last = m_linkRoot;
    while (last && last->next) {
        last = last->next;
    }

    if (last) {
        last->next = newElm;
    }
    else {
        m_linkRoot = newElm;
    }
}

void ccThStaffRollLine::ClearLink()
{
    LINKELEMENT_T* elm;
    LINKELEMENT_T* next;
    elm = m_linkRoot;
    while (elm) {
        next = elm->next;
        delete elm;
        elm = next;
    }
    m_linkRoot = 0;
}

void ccThStaffRollLine::StopChar(int n)
{
    char* tbl;
    int tblNum;
    int index;
    int exitNum;

    while (n--) {
        tblNum = 26;
        tbl = StopFlgTbl();
        exitNum = tblNum;
        while (1) {
            if (exitNum--) {
                index = abs(rand() % 26);
                if (tbl[index] == 1) {
                    continue;
                }
            }
            else {
                for (index = 0; index < 26; index++) {
                    if (tbl[index] == 0) {
                        break;
                    }
                }
            }
            break;
        }
        tbl[index] = 1;
    }
}

void ccThStaffRollLine::Build()
{
    char* buffer;
    LINKELEMENT_T* link;
    ccSRData* data;
    int len, x, bytes, index;
    char tmpBuffer[54];
    buffer = StrBuild();
    link = LinkRoot();

    memset(buffer, 0, 53);
    if (!link) {
        return;
    }
    {
        while (link) {
            memset(tmpBuffer, 0, 54);

            data = link->data;

            index = data->x;

            ccTransCode2Name((unsigned char*)tmpBuffer, (unsigned char*)data->str, 52);
            tmpBuffer[52] = 0;
            memset(link->convertBuffer, 0, 53);

            bytes = strlen(tmpBuffer) & ~1;
            len = bytes / 2;

            if (index == -1) {
                index = (23 - len) / 2;
            }
            else if (index == -2) {
                index = 24 - len;
            }
            else if (index <= 0) {
                index = 1;
            }
            else if (index >= 24) {
                goto skip;
            }
            if (index + len > 24) {
                len = 24 - index;
            }
            bytes = len * 2;

            memcpy(buffer + index * 2, tmpBuffer, bytes);

            memcpy(link->convertBuffer, tmpBuffer, bytes);

        skip:
            x = index * 20;
            link->x = x;
            link->y = m_y;

            link = link->next;
        }

        buffer[52] = 0;

        memcpy(m_strStop, buffer, 53);
    }
}

void ccThStaffRollLine::DrawFix()
{
    LINKELEMENT_T* link;
    int x;
    int y;

    link = LinkRoot();

    while (link) {
        x = link->x - 256;
        y = link->y;
        link->kanji.SetPos(x, y);
        link->kanji.transp = m_transparency;
        link->kanji.Disp(link->convertBuffer, -1, 1.0f, 1.0f);
        link->kanji.SetColor(7);

        link = link->Next();
    }
}

void ccThStaffRollLine::Except()
{
    char* viewBuffer;
    LINKELEMENT_T* link;
    ccSRData* data;
    int index, bytes, i;
    char* orgnStrBuffer;
    unsigned char* hi;
    unsigned char* lo;
    viewBuffer = ViewBuffer();
    link = LinkRoot();

    orgnStrBuffer = m_strBuild;

    while (link) {
        data = link->data;

        if (link->x > 0 && link->x < 24) {
            index = link->x / 20 * 2;
            bytes = strlen(data->str);

            if (index + bytes > 52) {
                bytes = 52 - index;
            }

            for (i = index; i < index + bytes; i += 2) {
                hi = (unsigned char*)&orgnStrBuffer[i];
                lo = (unsigned char*)&orgnStrBuffer[i + 1];
                if (*hi != 0x81 || *lo != 0x40) {
                    viewBuffer[i] = 0x81;
                    viewBuffer[i + 1] = 0x40;
                }
            }
        }

        link = link->Next();
    }
}

void ccThStaffRollLine::DrawBackShadow(ccMask*)
{
    LINKELEMENT_T* link;
    ccKanji* kanji;
    int x, y;
    float t;
    link = LinkRoot();

    t = 0.5f * BackShadowAlpha();

    while (link) {
        x = link->x;
        y = link->y;
        kanji = &link->kanjiBack;

        kanji->SetDrawPos(x - 255, y + 1);
        kanji->transp = t;
        kanji->Disp(link->convertBuffer, -1, 1.0f, 1.0f);
        kanji->SetColor(15);

        link = link->Next();
    }
}
