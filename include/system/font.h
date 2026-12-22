#line 2 "D:\\usr\\RpgUS\\prog\\system\\font.h"
#ifndef FONT_H
#define FONT_H

#include "eetypes.h"
#include "system/sprite.h"

class ccBltData;

class ccFont : public ccSprite {
public:
    void SetType(int t);
    void MakeNum(int t, int clm, ulong num);
    void MakeSignedNum(int clm, slong num);

    void Scale(float sx, float sy)
    {
        this->sx *= sx;
        this->sy *= sy;
        cx *= sx;
        cy *= sy;
    }

    void SetPos(int x, int y)
    {
        dx = x;
        dy = y;
    }

    void SetLocate(float x, float y)
    {
        dx = x * sx;
        dy = y * sy;
    }
}; /* size 0xd0 */
typedef char check_size_ccFont[sizeof(ccFont) == 0xd0 ? 1 : -1];

class ccKanji : public ccSprite {
public:
    /* 0xD0 */ ccBltData* biT;
    /* 0xD4 */ signed short kt;
    /* 0xD6 */ signed short clm;
#ifdef VERSION_JP
    /* 0xD8 */ u_long128* texAdrs;
#else
    /* 0xD8 */ int texAdrsIndex;
    /* 0xDC */ u_long128* texAdrs[2];
#endif

    ccKanji()
    {
        Init(3, 16);
    }

    ccKanji(int l, int m)
    {
        Init(l, m);
    }

    ~ccKanji();
    void Init(int l, int m);
#ifdef VERSION_US
    void Disp(char* str, int c = -1, float sx = 1.0f, float sy = 1.0f);
#else
    void Disp(char* str, int c = -1, float s0 = 1.0f, float s1 = 1.0f);
#endif
    void SetClm(int c, int u, int v, int wi);
    void Extract(char* str);
}; /* size 0xe8, JP 0xE0 */
#ifdef __MWERKS__
#ifdef VERSION_JP
typedef char check_size_ccKanji[sizeof(ccKanji) == 0xE0 ? 1 : -1];
#else
typedef char check_size_ccKanji[sizeof(ccKanji) == 0xe8 ? 1 : -1];
#endif
#endif

void fontInit();
void fontSend(ccLayer* sl);
ccKanji* ccInitKanji(int m, int t);
int ccKanjiStrlen(char* m);
char* ccKanjiStrSeparate(char* m, int n);
char* dec2sjis(int num, char* sj, int clm, int ctrl);
int ccKanjiStrWidth(char* m, int kt);

extern ccFont* font;
extern ccFont* fontDef;
extern ccFont* fontSys;

void fontSetup();
void fontOnFlip();
void fontOffFlip();
void ccKanjiStrcat(char* s0, char* s1, int m);
int sjis2dec(char* sj);

extern ccLayer* fontLayer;
extern ccSprite* fontTex;

#ifdef VERSION_PAL
extern slong buttonIconFlag;
extern slong buttonIconKt;
#endif

inline void SetKanjiType(ccKanji* k, int t)
{
    k->kt = t;
#ifdef VERSION_PAL
    buttonIconKt = 0;
#endif
}

inline void SetKanjiKt(ccKanji* k, short kt)
{
    k->kt = kt;
#ifdef VERSION_PAL
    buttonIconKt = 0;
#endif
}

#endif
