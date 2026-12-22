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
static_assert(sizeof(ccFont) == 0xd0);

class ccKanji : public ccSprite {
public:
    /* 0xCC */ ccBltData* biT;
    /* 0xD0 */ signed short kt;
    /* 0xD2 */ signed short clm;
    /* 0xD4 */ int texAdrsIndex;
    /* 0xD8 */ u_long128* texAdrs[2];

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
    void Disp(const char* str, int c = -1, float s0 = 1.0f, float s1 = 1.0f);
    void SetClm(int c, int u, int v, int wi);
    void Extract(const char* str, int columns = 16);
}; /* size 0xe0 */

void fontInit();
void fontSend(ccLayer* sl);
ccKanji* ccInitKanji(int m, int t);
int ccKanjiStrlen(const char* m);
const char* ccKanjiStrSeparate(const char* m, int n);
char* dec2sjis(int num, char* sj, int clm, int ctrl);
int ccKanjiStrWidth(const char* m, int kt);

extern ccFont* font;
extern ccFont* fontDef;
extern ccFont* fontSys;

void fontSetup();
void fontOnFlip();
void fontOffFlip();
void ccKanjiStrcat(char* destination, unsigned int capacity, const char* source, int cells);
int sjis2dec(char* sj);

template <unsigned int N>
inline void ccKanjiStrcat(char (&destination)[N], const char* source, int cells)
{
    ccKanjiStrcat(destination, N, source, cells);
}

extern ccLayer* fontLayer;
extern ccSprite* fontTex;

inline void SetKanjiType(ccKanji* k, int t)
{
    k->kt = t;
}

inline void SetKanjiKt(ccKanji* k, short kt)
{
    k->kt = kt;
}

#endif
