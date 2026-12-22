#line 2 "D:\\usr\\RpgUS\\prog\\source\\webnews.h"
#ifndef SOURCE_WEBNEWS_H
#define SOURCE_WEBNEWS_H

#include "source/timing.h"
#include "msl_vector.h"
#include "source/rect.h"
#include "system/system.h"

class HtmlData;
class ccLayer;
class ccKanji;
class ccMask;
class ccAnm;
class ccTscb;
class ccStream;

class Web_control {
public:
    /* 0x00 */ std::vector<HtmlData*> htmllist;
    /* 0x0C */ int Webmode;
    /* 0x10 */ int htmlnumber;
    /* 0x14 */ int Numremit;
    /* 0x18 */ int pushflg;
    /* 0x1C */ int pushcnt;
    /* 0x20 */ int listNO;
    /* 0x24 */ int Hi;
    /* 0x28 */ int PreMode;
    /* 0x2C */ int delflg;
    /* 0x30 */ int HtmlProccess;
    /* 0x34 */ int ChangeFlg;
    /* 0x38 */ int MinMax;
#ifndef VERSION_JP
    /* 0x3C */ unsigned char WebFlg;
#endif
    /* 0x40, JP 0x3C */ int MovePoint;
    /* 0x44, JP 0x40 */ char KillFlg;
    /* 0x45, JP 0x41 */ char subkill;
#ifndef VERSION_JP
    /* 0x48 */ int NewWebNum;
#endif
    /* 0x4C, JP 0x44 */ ccLayer* Layer;
    /* 0x50, JP 0x48 */ ccKanji* kanji;
    /* 0x54, JP 0x4C */ ccMask* mask;
    /* 0x58, JP 0x50 */ ccMask* WebMask;
    /* 0x5C, JP 0x54 */ ccMask* WebScrmask;
    /* 0x60, JP 0x58 */ HtmlData* Html;
    /* 0x64, JP 0x5C */ RECT scrsize;
    /* 0x74, JP 0x6C */ RECT laysize;
    /* 0x84, JP 0x7C */ RECT scrweb;
    /* 0x94, JP 0x8C */ RECT websize;
    /* 0xA4, JP 0x9C */ ccAnm* PageBack;
    /* 0xA8, JP 0xA0 */ ccTscb* tscb;
    /* 0xAC, JP 0xA4 */ signed short RepeatCount;
    /* 0xB0, JP 0xA8 */ int shiftRemit;
    /* 0xB4, JP 0xAC */ int UpRemit;

    int MainWebNews();
    Web_control();
    ~Web_control();
    void AddHtmlList();
    void ResetWebNews();
    void SetData(ccStream* ccsc, ccLayer* layer);
    void WebDataSet();
    HtmlData* WebList();
    void HtmlDataSet();
    void DrawBack();
    void MoveCur();
    void WebMove();
    void WriteList();
    void TimeAlphaCurDraw(int x, int y, int Modeflg, ccMask* MaskData);
    void SetLength();
    void DrawPage();
    void SetWebLength();
    void SetWeb();
    int setPage();
    static void LoadHtml(ccTscb* tscb);
    void DeleteWeb();
    void PreviwWeb();

    unsigned char KeyRepeat(unsigned int key)
    {
        if (ccSys->pad[0].push & key) {
            pushflg = 1;
            return 1;
        }
        else if (ccSys->pad[0].unpush & key) {
            RepeatCount = GAME_FRAMES(30);
            pushflg = 0;
            return 0;
        }
        else if (ccSys->pad[0].repeat & key) {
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

        return 0;
    }
}; /* size 0xb8, JP 0xB0 */
#ifdef VERSION_JP
typedef char check_size_Web_control[sizeof(Web_control) == 0xB0 ? 1 : -1];
#else
typedef char check_size_Web_control[sizeof(Web_control) == 0xb8 ? 1 : -1];
#endif

#endif
