// Fonts (system/font.cpp). Only what other files use so far.
#ifndef FONT_H
#define FONT_H

#include "system/sprite.h"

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

extern ccFont* font;
extern ccFont* fontDef;
extern ccFont* fontSys;

#endif
