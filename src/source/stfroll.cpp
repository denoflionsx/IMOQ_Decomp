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
    /* 0xF0, JP 0xE8 */ ccKanji kanjiBack;
    /* 0x1D8, JP 0x1C8 */ int x;
    /* 0x1DC, JP 0x1CC */ int y;
#ifdef VERSION_JP
    /* 0x1D0 */ char convertBuffer[53];
#elif defined(VERSION_KR)
    /* 0x1E0 */ char convertBuffer[65];
#else
    /* 0x1E0 */ char convertBuffer[45];
#endif

    LINKELEMENT_T* Next()
    {
        return next;
    }
}; /* size 0x210, JP 0x208, KR 0x228 */
#ifdef __MWERKS__
#ifdef VERSION_JP
typedef char check_size_LINKELEMENT_T[sizeof(LINKELEMENT_T) == 0x208 ? 1 : -1];
#elif defined(VERSION_KR)
typedef char check_size_LINKELEMENT_T[sizeof(LINKELEMENT_T) == 0x228 ? 1 : -1];
#else
typedef char check_size_LINKELEMENT_T[sizeof(LINKELEMENT_T) == 0x210 ? 1 : -1];
#endif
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
#ifdef VERSION_JP
    /* 0x00C */ char m_viewBuffer[53];
    /* 0x041 */ char m_strBuild[53];
    /* 0x076 */ char m_strStop[53];
    /* 0x0AB */ char m_stopFlgTbl[26];
    /* 0x0C5 */ char m_strFix[53];
#elif defined(VERSION_KR)
    /* 0x00C */ char m_viewBuffer[65];
    /* 0x04D */ char m_strBuild[65];
    /* 0x08E */ char m_strStop[65];
    /* 0x0CF */ char m_stopFlgTbl[64];
    /* 0x10F */ char m_strFix[65];
#else
    /* 0x00C */ char m_viewBuffer[45];
    /* 0x039 */ char m_strBuild[45];
    /* 0x066 */ char m_strStop[45];
    /* 0x093 */ char m_stopFlgTbl[44];
    /* 0x0BF */ char m_strFix[45];
#endif
    /* 0x0EC, JP 0x0FC, KR 0x150 */ int m_lineIndex;
    /* 0x0F0, JP 0x100, KR 0x154 */ float m_transparency;
    /* 0x0F4, JP 0x104, KR 0x158 */ float m_backShadowAlpha;
    /* 0x0F8, JP 0x108, KR 0x15C */ int m_x;
    /* 0x0FC, JP 0x10C, KR 0x160 */ int m_y;
    /* 0x100, JP 0x110, KR 0x164 */ LINKELEMENT_T* m_linkRoot;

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
#ifdef VERSION_PAL
        m_kanji->kt = kt;
        buttonIconKt = -1;
#else
        SetKanjiKt(m_kanji, kt);
#endif
    }

    unsigned char IsAllStop()
    {
        char* tbl = m_stopFlgTbl;
#ifdef VERSION_JP
        int n = 26;
#elif defined(VERSION_KR)
        int n = 64;
#else
        int n = 44;
#endif

        while (n--) {
            if (*tbl == 0) {
                return 0;
            }

            tbl++;
        }

        return 1;
    }
}; /* size 0x104, JP 0x114, KR 0x168 */
#ifdef VERSION_JP
typedef char check_size_ccThStaffRollLine[sizeof(ccThStaffRollLine) == 0x114 ? 1 : -1];
#elif defined(VERSION_KR)
typedef char check_size_ccThStaffRollLine[sizeof(ccThStaffRollLine) == 0x168 ? 1 : -1];
#else
typedef char check_size_ccThStaffRollLine[sizeof(ccThStaffRollLine) == 0x104 ? 1 : -1];
#endif

class ccThStaffRollCtrl {
public:
    /* 0x0000 */ ccThStaffRollLine m_lineTbl[19];
    /* 0x134C, JP 0x147C, KR 0x1AB8 */ ccKanji* m_kDataTbl;
    /* 0x1350, JP 0x1480, KR 0x1ABC */ ccLayer* m_layer;
    /* 0x1354, JP 0x1484, KR 0x1AC0 */ ccMask* m_maskBG;
    /* 0x1358, JP 0x1488, KR 0x1AC4 */ ccMask* m_maskBackShadow;
#ifdef VERSION_JP
    /* 0x148C */ char m_lineBuffer[53];
#elif defined(VERSION_KR)
    /* 0x1AC8 */ char m_lineBuffer[65];
#else
    /* 0x135C */ char m_lineBuffer[45];
#endif
    /* 0x138C, JP 0x14C4, KR 0x1B0C */ ccBufferSampling* m_bs;
    /* 0x1390, JP 0x14C8, KR 0x1B10 */ int m_status;
    /* 0x1394, JP 0x14CC, KR 0x1B14 */ int m_count;
    /* 0x1398, JP 0x14D0, KR 0x1B18 */ int m_prevCount;
    /* 0x139C, JP 0x14D4, KR 0x1B1C */ int m_proccess;
    /* 0x13A0, JP 0x14D8, KR 0x1B20 */ int m_pageIndex;
    /* 0x13A4, JP 0x14DC, KR 0x1B24 */ int m_pageNum;

    int PageNum()
    {
        return m_pageNum;
    }

    /* 0x13A8, JP 0x14E0, KR 0x1B28 */ int m_exit;
    /* 0x13AC, JP 0x14E4, KR 0x1B2C */ float m_scale;
    /* 0x13B0, JP 0x14E8, KR 0x1B30 */ float m_rot;
    /* 0x13B4, JP 0x14EC, KR 0x1B34 */ float m_rad;
    /* 0x13B8, JP 0x14F0, KR 0x1B38 */ unsigned int m_abgr;
    /* 0x13BC, JP 0x14F4, KR 0x1B3C */ float m_w;
    /* 0x13C0, JP 0x14F8, KR 0x1B40 */ float m_h;
    /* 0x13C4, JP 0x14FC, KR 0x1B44 */ float m_cx;
    /* 0x13C8, JP 0x1500, KR 0x1B48 */ float m_cy;
    /* 0x13CC, JP 0x1504, KR 0x1B4C */ float m_ax;
    /* 0x13D0, JP 0x1508, KR 0x1B50 */ float m_ay;
    /* 0x13D4, JP 0x150C, KR 0x1B54 */ float m_transparency;
    /* 0x13D8, JP 0x1510, KR 0x1B58 */ float m_bgTransparency;
    /* 0x13DC, JP 0x1514, KR 0x1B5C */ int m_stopTimeRate;
    /* 0x13E0, JP 0x1518, KR 0x1B60 */ int m_stopNumRate;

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
}; /* size 0x13e4, JP 0x151c, KR 0x1b64 */
#ifdef VERSION_JP
typedef char check_size_ccThStaffRollCtrl[sizeof(ccThStaffRollCtrl) == 0x151c ? 1 : -1];

static int SR_RND_FADEIN_TIME = 66;
static int SR_RND_FADEOUT_TIME = 60;
static int SR_BG_FIX_TIME = 110;
static int SR_BG_FADEIN_TIME = 60;
static int SR_BG_FADEOUT_TIME = 30;
static int SR_ONLYBG_FADEIN_TIME = 60;
static int SR_ONLYBG_FADEOUT_TIME = 96;
static int SR_ONLYBG_FIX_TIME = 110;
#elif defined(VERSION_PAL)
typedef char check_size_ccThStaffRollCtrl[sizeof(ccThStaffRollCtrl) == 0x13e4 ? 1 : -1];

static int SR_RND_FADEIN_TIME = 55;
static int SR_RND_FADEOUT_TIME = 41;
static int SR_BG_FIX_TIME = 91;
static int SR_BG_FADEIN_TIME = 41;
static int SR_BG_FADEOUT_TIME = 25;
static int SR_ONLYBG_FADEIN_TIME = 50;
static int SR_ONLYBG_FADEOUT_TIME = 80;
static int SR_ONLYBG_FIX_TIME = 75;
#else
#ifdef VERSION_KR
typedef char check_size_ccThStaffRollCtrl[sizeof(ccThStaffRollCtrl) == 0x1b64 ? 1 : -1];
#else
typedef char check_size_ccThStaffRollCtrl[sizeof(ccThStaffRollCtrl) == 0x13e4 ? 1 : -1];
#endif

static int SR_RND_FADEIN_TIME = 66;
static int SR_RND_FADEOUT_TIME = 50;
static int SR_BG_FIX_TIME = 110;
static int SR_BG_FADEIN_TIME = 50;
static int SR_BG_FADEOUT_TIME = 30;
static int SR_ONLYBG_FADEIN_TIME = 60;
static int SR_ONLYBG_FADEOUT_TIME = 96;
static int SR_ONLYBG_FIX_TIME = 90;
#endif
static char* SR_CCS_NAME;

#ifdef VERSION_JP
static ccFileList stfRollFileList[4] = { { 3, "stfroll1" }, { 3, "stfroll1" }, { 3, "stfroll1" }, { 3, "stfroll1" } };
#else
static ccFileList stfRollFileList[4] = {
    { 3, "stfroll1" },
    { 3, "stfroll2" },
    { 3, "stfroll3" },
    { 3, "stfroll4" },
};
#endif

static void ccTransCode2Name(unsigned char* outBuffer, unsigned char* inBuffer, int bufferSize)
{
    int writeIndex;
    char* playerName;
    char* playerRealName;
    int i;
    writeIndex = 0;

#ifdef VERSION_JP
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
#else
    for (i = 0; i < (int)(bufferSize & 0xFFFFFFFE) || writeIndex < (int)(bufferSize & 0xFFFFFFFE); i++) {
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
                i++;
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
                i++;
            }
            else {
                outBuffer[writeIndex] = inBuffer[i];
                writeIndex++;
            }
        }
        else {
            outBuffer[writeIndex] = inBuffer[i];
            writeIndex++;
        }
    }
#endif
}

#ifdef VERSION_JP
// Fills the buffer with random double-byte characters
static void ccGetRandomSJIS(char* _buffer, int buffSize)
{
    unsigned char* buffer = (unsigned char*)_buffer;
    int i;

    buffSize = buffSize / 2 * 2;
    if (buffSize <= 0) {
        return;
    }

    for (i = 0; i < buffSize; i += 2) {
        switch (abs(rand() % 6)) {
        case 0:
            // Kanji
            buffer[i] = abs(rand()) % 11 + 0x88;
            switch (buffer[i]) {
            case 0x88:
                buffer[i + 1] = abs(rand()) % 96 + 0x9F;
                break;
            default:
                buffer[i + 1] = abs(rand()) % 191 + 0x40;
                break;
            }
            break;
        case 2:
            // Hiragana
            buffer[i] = 0x82;
            buffer[i + 1] = abs(rand()) % 82 + 0x9F;
            break;
        case 1:
            // Katakana
            buffer[i] = 0x83;
            buffer[i + 1] = abs(rand()) % 87 + 0x40;
            break;
        case 5:
            // Digits
            buffer[i] = 0x82;
            buffer[i + 1] = abs(rand()) % 10 + 0x4F;
            break;
        case 4:
            // Upper case
            buffer[i] = 0x82;
            buffer[i + 1] = abs(rand()) % 26 + 0x60;
            break;
        case 3:
            // Lower case
            buffer[i] = 0x82;
            buffer[i + 1] = abs(rand()) % 26 + 0x81;
            break;
        }
    }
}
#endif

void ccThStaffRollDelete(void* data)
{
    delete (ccThStaffRollCtrl*)data;
    ccFileListDeleteOne(&stfRollFileList[volumeNum - 1]);
}

void ccThStaffRoll(void* data)
{
#ifdef VERSION_JP
    char* ccsNameTbl[4] = { "stfroll1", "stfroll1", "stfroll1", "stfroll1" };
#else
    char* ccsNameTbl[4] = { "stfroll1", "stfroll2", "stfroll3", "stfroll4" };
#endif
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
#ifdef VERSION_JP
        x = -256;
#else
        x = -262;
#endif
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

#ifdef VERSION_JP
    m_stopNumRate = 26 / SR_RND_FADEIN_TIME;
#elif defined(VERSION_KR)
    m_stopNumRate = 64 / SR_RND_FADEIN_TIME;
#else
    m_stopNumRate = 44 / SR_RND_FADEIN_TIME;
#endif
    if (m_stopNumRate == 0) {
        m_stopNumRate = 1;
    }

#ifdef VERSION_JP
    m_stopTimeRate = SR_RND_FADEIN_TIME / 26;
#elif defined(VERSION_KR)
    m_stopTimeRate = SR_RND_FADEIN_TIME / 64;
#else
    m_stopTimeRate = SR_RND_FADEIN_TIME / 44;
#endif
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
#if defined(VERSION_KR) || defined(VERSION_PAL)
#ifdef VERSION_PAL
    if (ccSys->pad[0].push & 0x800) {
        m_exit = 1;
    }
#endif
    if (m_pageIndex < m_pageNum) {
#else
    if (m_pageNum > m_pageIndex) {
#endif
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

#ifdef VERSION_US
        m_lineTbl[lineIndex].SetLink(dataTbl);
#else
        lineTbl[lineIndex].SetLink(dataTbl);
#endif

        dataTbl++;
    }

    tblNum = 19;
    while (tblNum--) {
        lineTbl->Build();
        lineTbl++;
    }
}

#ifdef VERSION_KR
// Avoids the # and % escapes
inline void SetRandomStr(char* buffer)
{
    int j;

    for (j = 0; j < 64; j++) {
        buffer[j] = abs(ccRand()) % 94 + 33;
        if ((unsigned char)buffer[j] == '#') {
            buffer[j] = '$';
        }

        if ((unsigned char)buffer[j] == '%') {
            buffer[j] = '&';
        }
    }
}
#elif defined(VERSION_US) || defined(VERSION_PAL)
// Avoids the # and % escapes
inline void SetRandomStr(char* buffer)
{
    int j;

    for (j = 0; j < 44; j++) {
        buffer[j] = abs(ccRand()) % 94 + 33;
        if ((unsigned char)buffer[j] == '#') {
            buffer[j] = '$';
        }

        if ((unsigned char)buffer[j] == '%') {
            buffer[j] = '&';
        }
    }
}
#endif

void ccThStaffRollCtrl::_Random()
{
    ccThStaffRollLine* line;
    int i;
#ifndef VERSION_KR
    char* lineBuffer;
#endif
    float t, w, h, cx, cy, ax, ay;
#ifndef VERSION_KR
    int stopNum, allStop;
#endif
    line = m_lineTbl;

#ifndef VERSION_KR
    lineBuffer = LineBuffer();
#endif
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

#ifdef VERSION_KR
    m_layer->SetFrame(0.0f, 0.0f, w, h, cx, cy, 1.0f, 1.0f);
#else
    m_layer->SetFrame(0.0f, 0.0f, w, h, cx, cy, ax, ay);
#endif

    for (i = 0; i < 19; i++) {
#ifdef VERSION_JP
        ccGetRandomSJIS(lineBuffer, 53);
        lineBuffer[52] = 0;
#elif defined(VERSION_US) || defined(VERSION_PAL)
        SetRandomStr(lineBuffer);
        lineBuffer[44] = 0;
#endif
        line->m_transparency = t;
#ifdef VERSION_KR
        line->DrawFix();
        line->m_transparency = t;
        line->Draw(0);
#else
        line->Draw(lineBuffer);
#endif
        line++;
    }

#ifdef VERSION_KR
    if (t == 1.0f) {
        ChangeStatus(1);
    }
#else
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
#ifdef VERSION_JP
                line->StopChar(26);
#else
                line->StopChar(44);
#endif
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
#endif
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

#if defined(VERSION_JP) || defined(VERSION_KR)
    SetKt(1);
#else
    SetKt(3);
#endif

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
#ifdef VERSION_JP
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
#elif defined(VERSION_KR)
        memcpy(viewBuffer, str, 65);

        for (i = 0; i < 64; i++) {
            if (stopFlgTbl[i]) {
                if (stopStrBuffer[i] != 0 && stopStrBuffer[i] != ' ') {
                    viewBuffer[i] = stopStrBuffer[i];
                }
                else {
                    stopStrBuffer[i] = str[i];
                    viewBuffer[i] = stopStrBuffer[i];
                }
            }
        }
#else
        memcpy(viewBuffer, str, 45);

        for (i = 0; i < 44; i++) {
            if (stopFlgTbl[i]) {
                if (stopStrBuffer[i] != 0 && stopStrBuffer[i] != ' ') {
                    viewBuffer[i] = stopStrBuffer[i];
                }
                else {
                    stopStrBuffer[i] = str[i];
                    viewBuffer[i] = stopStrBuffer[i];
                }
            }
        }
#endif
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

#ifdef VERSION_JP
    memset(m_viewBuffer, 0, 53);
    memset(m_strBuild, 0, 53);
    memset(m_strStop, 0, 53);
    memset(m_stopFlgTbl, 0, 26);
    memset(m_strFix, 0, 53);
#elif defined(VERSION_KR)
    memset(m_viewBuffer, 0, 65);
    memset(m_strBuild, 0, 65);
    memset(m_strStop, 0, 65);
    memset(m_stopFlgTbl, 0, 64);
    memset(m_strFix, 0, 65);
#else
    memset(m_viewBuffer, 0, 45);
    memset(m_strBuild, 0, 45);
    memset(m_strStop, 0, 45);
    memset(m_stopFlgTbl, 0, 44);
    memset(m_strFix, 0, 45);
#endif
}

void ccThStaffRollLine::SetLink(ccSRData* data)
{
    LINKELEMENT_T* newElm;
    LINKELEMENT_T* last;
    newElm = new LINKELEMENT_T;
    newElm->data = data;
    newElm->next = 0;
    newElm->kanji.SetDrawLayer(Layer());

#ifdef VERSION_PAL
    newElm->kanji.kt = 3;
    buttonIconKt = -1;
    newElm->kanjiBack.SetDrawLayer(Layer());
    newElm->kanjiBack.kt = 3;
    buttonIconKt = -1;
#elif defined(VERSION_US)
    newElm->kanji.kt = 3;
    newElm->kanjiBack.SetDrawLayer(Layer());
    newElm->kanjiBack.kt = 3;
#else
    newElm->kanji.kt = 1;
    newElm->kanjiBack.SetDrawLayer(Layer());
    newElm->kanjiBack.kt = 1;
#endif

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
#ifdef VERSION_JP
        tblNum = 26;
        tbl = StopFlgTbl();
#elif defined(VERSION_KR)
        tbl = StopFlgTbl();
        tblNum = 64;
#elif defined(VERSION_PAL)
        tbl = StopFlgTbl();
        tblNum = 44;
#else
        tblNum = 44;
#endif
        exitNum = tblNum;
#ifdef VERSION_US
        tbl = StopFlgTbl();
#endif
        while (1) {
            if (exitNum--) {
#ifdef VERSION_JP
                index = abs(rand() % 26);
#elif defined(VERSION_KR)
                index = abs(rand() % 64);
#else
                index = abs(rand() % 44);
#endif
                if (tbl[index] == 1) {
                    continue;
                }
            }
            else {
#ifdef VERSION_JP
                for (index = 0; index < 26; index++) {
                    if (tbl[index] == 0) {
                        break;
                    }
                }
#elif defined(VERSION_KR)
                for (index = 0; index < 64; index++) {
                    if (tbl[index] == 0) {
                        break;
                    }
                }
#else
                for (index = 0; index < 44; index++) {
                    if (tbl[index] == 0) {
                        break;
                    }
                }
#endif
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
#ifdef VERSION_JP
    int len, index, bytes, x;
    char tmpBuffer[54];
#elif defined(VERSION_KR)
    int len, index, bytes, x;
    char tmpBuffer[66];
#else
    int len, x, bytes, index;
    char tmpBuffer[46];
#endif
    buffer = StrBuild();
    link = LinkRoot();

#ifdef VERSION_JP
    memset(buffer, 0, 53);
#elif defined(VERSION_KR)
    memset(buffer, 0, 65);
#else
    memset(buffer, 0, 45);
#endif
    if (!link) {
        return;
    }
    {
        while (link) {
#ifdef VERSION_JP
            memset(tmpBuffer, 0, 54);

            data = link->data;

            x = data->x;

            ccTransCode2Name((unsigned char*)tmpBuffer, (unsigned char*)data->str, 52);
            tmpBuffer[52] = 0;
            memset(link->convertBuffer, 0, 53);

            bytes = strlen(tmpBuffer) & ~1;
            len = bytes / 2;

            if (x == -1) {
                x = (23 - len) / 2;
            }
            else if (x == -2) {
                x = 24 - len;
            }
            else if (x <= 0) {
                x = 1;
            }
            else if (x >= 24) {
                goto skip;
            }
            if (x + len > 24) {
                len = 24 - x;
            }
            bytes = len * 2;

            memcpy(buffer + x * 2, tmpBuffer, bytes);
#elif defined(VERSION_KR)
            memset(tmpBuffer, 0, 66);

            data = link->data;

            x = data->x;

            ccTransCode2Name((unsigned char*)tmpBuffer, (unsigned char*)data->str, 64);
            tmpBuffer[64] = 0;
            memset(link->convertBuffer, 0, 65);

            len = strlen(tmpBuffer);

            if (x == -1) {
                x = (61 - len) / 2;
            }
            else if (x == -2) {
                x = 62 - len;
            }
            else if (x <= 0) {
                x = 1;
            }
            else if (x >= 62) {
                goto skip;
            }
            bytes = len;
            if (x + bytes > 62) {
                bytes = 62 - x;
            }

            memcpy(buffer + x, tmpBuffer, bytes);
#else
            memset(tmpBuffer, 0, 46);

            data = link->data;

            index = data->x;

            ccTransCode2Name((unsigned char*)tmpBuffer, (unsigned char*)data->str, 44);
            tmpBuffer[44] = 0;
            memset(link->convertBuffer, 0, 45);

            len = strlen(tmpBuffer);

            if (index == -1) {
                index = (41 - len) / 2;
            }
            else if (index == -2) {
                index = 42 - len;
            }
            else if (index <= 0) {
                index = 1;
            }
            else if (index >= 42) {
                goto skip;
            }
            bytes = len;
            if (index + bytes > 42) {
                bytes = 42 - index;
            }

            memcpy(buffer + index, tmpBuffer, bytes);
#endif

            memcpy(link->convertBuffer, tmpBuffer, bytes);

        skip:
#ifdef VERSION_JP
            index = x * 20;
            link->x = index;
#elif defined(VERSION_KR)
            index = x * 12;
            link->x = index;
#else
            x = index * 12;
            link->x = x;
#endif
            link->y = m_y;

#ifdef VERSION_JP
            link = link->next;
#else
            link = link->Next();
#endif
        }

#ifdef VERSION_JP
        buffer[52] = 0;

        memcpy(m_strStop, buffer, 53);
#elif defined(VERSION_KR)
        buffer[64] = 0;

        memcpy(m_strStop, buffer, 65);
#else
        buffer[44] = 0;

        memcpy(m_strStop, buffer, 45);
#endif
    }
}

void ccThStaffRollLine::DrawFix()
{
    LINKELEMENT_T* link;
    int x;
    int y;

    link = LinkRoot();

    while (link) {
#ifdef VERSION_JP
        x = link->x - 256;
#else
        x = link->x - 262;
#endif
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
    unsigned char* a;
#ifdef VERSION_JP
    unsigned char* b;
#endif
    viewBuffer = ViewBuffer();
    link = LinkRoot();

    orgnStrBuffer = m_strBuild;

    while (link) {
        data = link->data;

#ifdef VERSION_JP
        if (link->x > 0 && link->x < 24) {
            index = link->x / 20 * 2;
            bytes = strlen(data->str);

            if (index + bytes > 52) {
                bytes = 52 - index;
            }

            for (i = index; i < index + bytes; i += 2) {
                a = (unsigned char*)&orgnStrBuffer[i];
                b = (unsigned char*)&orgnStrBuffer[i + 1];
                if (*a != 0x81 || *b != 0x40) {
                    viewBuffer[i] = 0x81;
                    viewBuffer[i + 1] = 0x40;
                }
            }
        }
#elif defined(VERSION_KR)
        if (link->x > 0 && link->x < 62) {
            index = link->x / 12;
            bytes = strlen(data->str);

            if (index + bytes > 64) {
                bytes = 64 - index;
            }

            for (i = index; i < index + bytes; i++) {
                a = (unsigned char*)&orgnStrBuffer[i];
                if (*a != ' ') {
                    viewBuffer[i] = ' ';
                }
            }
        }
#else
        if (link->x > 0 && link->x < 42) {
            index = link->x / 12;
            bytes = strlen(data->str);

            if (index + bytes > 44) {
                bytes = 44 - index;
            }

            for (i = index; i < index + bytes; i++) {
                a = (unsigned char*)&orgnStrBuffer[i];
                if (*a != ' ') {
                    viewBuffer[i] = ' ';
                }
            }
        }
#endif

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

#ifdef VERSION_JP
        kanji->SetDrawPos(x - 255, y + 1);
#else
        kanji->SetDrawPos(x - 261, y + 1);
#endif
        kanji->transp = t;
        kanji->Disp(link->convertBuffer, -1, 1.0f, 1.0f);
        kanji->SetColor(15);

        link = link->Next();
    }
}
