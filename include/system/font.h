// Fonts (system/font.cpp). Only what other files use so far.
#ifndef FONT_H
#define FONT_H

#include "eetypes.h"
#include "system/sprite.h"

class ccBltData;

class ccFont : public ccSprite {  // size 0xd0
public:
    void SetType(int t);
    void MakeNum(int t, int clm, unsigned long num);
    void MakeSignedNum(int clm, long num);

    // Inline: the game's code shows it (the font pointer is loaded once for
    // all four products); the name is ours.
    void Scale(float sx, float sy)
    {
        this->sx *= sx;
        this->sy *= sy;
        cx *= sx;
        cy *= sy;
    }
    // Inline: the game converts both coordinates after computing them.
    void SetPos(int x, int y)
    {
        dx = x;
        dy = y;
    }
};
typedef char check_size_ccFont[sizeof(ccFont) == 0xd0 ? 1 : -1];

class ccKanji : public ccSprite {  // size 0xe8
public:
    /* 0xD0 */ ccBltData *biT;
    /* 0xD4 */ signed short kt;
    /* 0xD6 */ signed short clm;
    /* 0xD8 */ int texAdrsIndex;
    /* 0xDC */ u_long128 *texAdrs[2];

    // Inline: the game emits a copy of it in each file that constructs
    // kanji arrays.
    ccKanji() { Init(3, 16); }
    ccKanji(int l, int m) { Init(l, m); }
    ~ccKanji();
    void Init(int l, int m);
    void Disp(char* str, int c, float sx, float sy);
};
typedef char check_size_ccKanji[sizeof(ccKanji) == 0xe8 ? 1 : -1];

void fontInit();
void fontSend(ccLayer* layer);
ccKanji* ccInitKanji(int l, int m);
int ccKanjiStrlen(char* str);
char* ccKanjiStrSeparate(char* str, int n);
void dec2sjis(int n, char* str, int keta, int zero);
int ccKanjiStrWidth(char* m, int kt);

extern ccFont* font;
extern ccFont* fontDef;
extern ccFont* fontSys;

#endif
