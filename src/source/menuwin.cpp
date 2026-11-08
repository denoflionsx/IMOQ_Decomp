#include "include_asm.h"
#include "source/ccSaveData.h"
#include "source/dtmenu.h"
#include "source/menuwin.h"
#include "system/font.h"
#include "system/sprite.h"
#include "system/syslayer.h"
#include "system/system.h"
#include "system/syslayer_ctor.h"
#include "source/sndlib.h"

#pragma inline_depth(4)

#include "stdlib.h"
#include "source/mother.h"

// Draws the frame buffer mirrored.
class ccBufferReverce {
public:
    ccBufferReverce();
    void Init();
    void MakePacket();
}; /* size 0x1 */

// Horizontal wave distortion of the frame buffer, one offset per line band.
class ccRasterNoize {
public:
    /* 0x00 */ ccLayer* layer;
    /* 0x04 */ short y;
    /* 0x06 */ short h;
    /* 0x08 */ unsigned int color;
    /* 0x0C */ unsigned short tbp0;
    /* 0x0E */ unsigned short tbw;
    /* 0x10 */ unsigned short tpsm;
    /* 0x12 */ short ampli[32];

    void Init(ccLayer* l_layer);
    void SetYH(int l_y, int l_h);
    void SetY(int l_y);
    void SetTex(unsigned int fx, unsigned int fy);
    void SetNoize(int max);
    void MakePacket();
}; /* size 0x54 */

class ccRasterNoizeMenuSD : public ccRasterNoize {
public:
    /* 0x54 */ unsigned int moveY;
    /* 0x58 */ unsigned int offsY;
    /* 0x5C */ unsigned int posY;

    ccRasterNoizeMenuSD()
    {
    }
}; /* size 0x60 */

class ccRasterNoizeMenuSDM {
public:
    /* 0x000 */ ccRasterNoizeMenuSD noize[8];

    ccRasterNoizeMenuSDM(ccLayer* layer)
    {
        int i;

        for (i = 0; i < 8; i++) {
            ccRasterNoizeMenuSD* n = &noize[i];

            n->Init(layer);
            n->moveY = 0;
            n->offsY = 0;
            n->posY = 0;
        }
    }

    // The names of these inline helpers are ours.
    void SetTex(unsigned int fx, unsigned int fy)
    {
        int i;

        for (i = 0; i < 8; i++) {
            noize[i].SetTex(fx, fy);
        }
    }

    void MakePacket()
    {
        int i;

        for (i = 0; i < 8; i++) {
            noize[i].MakePacket();
        }
    }
}; /* size 0x300 */

class ccFacePanel {
public:
    /* 0x0 */ ccSprite* face;
    /* 0x4 */ ccMenuWindow* win;
    /* 0x8 */ ccKanji* kanji;

    ccFacePanel(ccLayer* layer);
    ~ccFacePanel();
    void Draw(float x, float y, int a);
}; /* size 0xc */

ccSprite* menuWin;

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



ccMenuWindow::ccMenuWindow()
{
    CopyTex(menuWin);
    InitCursol(0);
}

void ccMenuWindow::InitCursol(int f)
{
    int i;

    if (f) {
        cursolSelNum = -1;
    }
    else {
        cursolSelNum = -2;
    }
    cursolIndex = 0;
    for (i = 0; i < 12; i++) {
        cursolAlpha[i] = 0;
    }
    pageCursolAlpha = 0;
    pageCursolAlphaCnt = 0;
}

// Draws the selection cursor for item sn at (x, y), w cells wide. Bit 1 of df draws
// fading bars behind recent selections, bit 0 the trailing wings, bit 2 the arrow.
void ccMenuWindow::DispSelectCursol(float x, float y, int w, int sn, int a, int df)
{
    int i;

    if (cursolSelNum == -2) {
        int j;

        for (j = 0; j < 6; j++) {
            wingX[j] = x - 16.0f;
            wingY[j] = y - 18.0f;
        }
    }
    if (sn != cursolSelNum) {
        short m;
        int j;

        cursolSelNum = sn;
        m = 0xFF;
        for (j = 0; j < 12; j++) {
            if (m > cursolAlpha[j]) {
                m = cursolAlpha[j];
                cursolIndex = j;
            }
        }
        cursolAlpha[cursolIndex] = 128;
        cursolW[cursolIndex] = (w - 1) * 14;
        cursolX[cursolIndex] = 6.0f + x;
        cursolY[cursolIndex] = y - 2.0f;
    }
    SetTexPos(96, 96, 3);
    su = 16;
    sv = 20;
    for (i = 0; i < 12; i++) {
        if (!cursolAlpha[i]) {
            continue;
        }
        if (i == cursolIndex) {
            if (cursolAlpha[i] < 48) {
                cursolAlpha[i] = 96;
            }
            else {
                int d = (32 - cursolAlpha[i]) / 16;

                d /= 3 - ccSys->GetFrameRate();
                if (d >= 0) {
                    d = -1;
                }
                cursolAlpha[i] += d;
            }
        }
        else {
            int d = cursolAlpha[i] / 8;

            d /= 3 - ccSys->GetFrameRate();
            if (d < 4) {
                d = 4;
            }
            cursolAlpha[i] -= d;
            if (cursolAlpha[i] < 8) {
                cursolAlpha[i] = 0;
                continue;
            }
        }
        if (cursolAlpha[i] > a) {
            cursolAlpha[i] = a;
        }
        if (df & 2) {
            SetAlpha(cursolAlpha[i]);
            sx = 16.0f;
            sy = 20.0f;
            SetPos(cursolX[i], cursolY[i]);
            MakePacket(0, 1);
            sx = cursolW[i];
            sy = 20.0f;
            SetPos(16.0f + cursolX[i], cursolY[i]);
            MakePacket(1, 1);
            sx = 16.0f;
            sy = 20.0f;
            SetPos(16.0f + cursolX[i] + cursolW[i], cursolY[i]);
            MakePacket(2, 1);
        }
    }
    if (df & 1) {
        float s;

        SetAlpha(a);
        SetType(2);
        sx = 20.0f;
        sy = 20.0f;
        s = cursolAlpha[cursolIndex];
        if (s > 96.0) {
            s /= 10.0f;
        }
        else {
            s /= 12.0f;
            s -= 4.0f;
        }
        x += s - 16.0f;
        y += s - 18.0f;
        for (i = 5; i >= 0; i--) {
            if (i) {
                float f = 3.0f - ccSys->GetFrameRate();
                int c;
                int al;

                wingX[i] = wingX[i - 1] + (x - wingX[i - 1]) / ((10.0f - i) * f);
                wingY[i] = wingY[i - 1] + (y - wingY[i - 1]) / ((10.0f - i) * f);
                c = 128 - i * 8;
                c = c << 16 | c << 8 | c;
                SetColor((unsigned long)c);
                al = 48 - i * 8;
                if (a < al) {
                    al = a;
                }
                SetAlpha(al);
            }
            else {
                wingX[0] += (x - wingX[0]) / (4.5f / ccSys->GetFrameRate());
                wingY[0] += (y - wingY[0]) / (4.5f / ccSys->GetFrameRate());
                SetColor(7);
                SetAlpha(a);
            }
            SetPos(wingX[i], wingY[i]);
            MakePacket(10, 1);
        }
    }
    if (df & 4) {
        float sc;

        SetAlpha(a);
        sc = cursolAlpha[cursolIndex];
        sc /= 96.0f;
        sc += 1.0f;
        SetPos(x - 10.0f, 8.0f + y);
        SetType(1);
        SetCenter(-7.0f, -8.0f);
        Scale(sc);
        MakePacket(26, 1);
        cx = 0.0f;
        cy = 0.0f;
    }
}

void ccMenuWindow::SetType(int t)
{
    switch (t) {
    case 0:
        su = 9;
        sv = 16;
        sx = 9.0f;
        sy = 16.0f;
        SetTexPos(0, 32, 28);
        break;
    case 2:
        su = 16;
        sv = 16;
        sx = 16.0f;
        sy = 16.0f;
        SetTexPos(0, 48, 16);
        break;
    case 3:
        su = 24;
        sv = 24;
        sx = 24.0f;
        sy = 24.0f;
        SetTexPos(128, 64, 2);
        break;
    case 1:
    default:
        su = 14;
        sv = 16;
        sx = 14.0f;
        sy = 16.0f;
        SetTexPos(0, 0, 18);
        break;
    }
}

// Draws one label character: digits, capitals, or a blank tile. The name is ours.
inline void PutLabelChar(ccMenuWindow* w, char c)
{
    if (c >= '0' && c <= '9') {
        w->MakePacket(c - 20, 1);
    }
    else if (c >= 'A' && c <= 'Z') {
        w->MakePacket(c - 'A', 1);
    }
    else {
        w->MakePacket(38, 1);
    }
}

// Draws one row of a window. str holds tile codes ending in -1: 0 skips the next
// byte's count of cells, and the row's stretch code repeats a tile that many cells.
// Row 0 draws str as a label, and row 5 takes a width in place of str.
void ccMenuWindow::DispLine(int cn, int len, char* str)
{
    float x = dx;
    float y = dy;
    int k;
    char c;

    switch (cn) {
    case 0:
        SetType(0);
        dx -= 6.0f;
        dy -= 8.0f;
        MakePacket(26, 1);
        MakePacket(38, 1);
        len = 0;
        if (str) {
            for (;;) {
                if ((k = *str++) == 0) {
                    break;
                }
                PutLabelChar(this, k);
                len++;
            }
        }
        MakePacket(38, 1);
        MakePacket(27, 1);
        dx = x;
        dy = y;
        SetType(1);
        break;
    case 5:
        su = 14;
        sv = 16;
        SetTexPos(176, 84, 4);
        SetScale(su, sv);
        MakePacket(1, 1);
        SetScale(su * (int)str, sv);
        MakePacket(2, 1);
        SetScale(su, sv);
        MakePacket(3, 1);
        SetPos(x, dy + sv);
        SetScale(su, sv);
        MakePacket(4, 1);
        SetScale(su * (int)str, sv);
        MakePacket(5, 1);
        SetScale(su, sv);
        MakePacket(6, 1);
        SetPos(x, dy + sv);
        SetType(1);
        break;
    case 6:
        for (;;) {
            c = *str++;
            if (c == -1) {
                break;
            }
            if (c == 0) {
                k = *str++;
                dx += su * k;
                continue;
            }
            if (c >= 110) {
                SetTexPos(176, 68, 5);
                su = 14;
                sv = 16;
            }
            else if (c >= 100) {
                SetTexPos(176, 48, 5);
                su = 14;
                sv = 20;
            }
            else {
                SetTexPos(0, 0, 18);
                su = 14;
                sv = 16;
            }
            if (c == 'f' || c == 'p') {
                k = *str++;
                SetScale(su * k, sv);
            }
            else if (c == 6) {
                k = *str++;
                SetScale(su * k, sv);
            }
            else {
                SetScale(su, sv);
            }
            if (c >= 110) {
                c -= 110;
            }
            else if (c >= 100) {
                c -= 100;
            }
            MakePacket(c, 1);
        }
        SetPos(x, y + sv);
        SetType(1);
        break;
    case 1:
        for (;;) {
            c = *str++;
            if (c == -1) {
                break;
            }
            if (c == 0) {
                k = *str++;
                dx += su * k;
                continue;
            }
            if (c == 6) {
                k = *str++;
                SetScale(su * k, sv);
            }
            else {
                SetScale(su, sv);
            }
            MakePacket(c, 1);
        }
        SetPos(x, y + sv);
        break;
    case 2:
        for (;;) {
            c = *str++;
            if (c == -1) {
                break;
            }
            if (c == 0) {
                k = *str++;
                dx += su * k;
                continue;
            }
            if (c == 7) {
                k = *str++;
                SetScale(su * k, sv);
            }
            else {
                SetScale(su, sv);
            }
            MakePacket(c, 1);
        }
        SetPos(x, y + sv);
        break;
    case 3:
        len = sv + (len - 1) * 20;
        for (;;) {
            c = *str++;
            if (c == -1) {
                break;
            }
            if (c == 0) {
                k = *str++;
                dx += su * k;
                continue;
            }
            if (c == 1) {
                k = *str++;
                SetScale(su * k, len);
            }
            else {
                SetScale(su, len);
            }
            MakePacket(c, 1);
        }
        SetPos(x, y + len);
        break;
    case 4:
        for (;;) {
            c = *str++;
            if (c == -1) {
                break;
            }
            if (c == 0) {
                k = *str++;
                dx += su * k;
                continue;
            }
            if (c == 21) {
                k = *str++;
                SetScale(su * k, sv);
            }
            else {
                SetScale(su, sv);
            }
            MakePacket(c, 1);
        }
        SetPos(x, y + sv);
        break;
    }
}

void ccMenuWindow::DispSquare(int w, int h, char* str)
{
    float x = dx;
    float y = dy;

    SetType(1);
    {
        char s[] = { 2, 6, w, 3, -1 };

        DispLine(1, 0, s);
    }
    if (h > 0) {
        char s[] = { 8, 1, w, 9, -1 };

        DispLine(3, h, s);
    }
    {
        char s[] = { 4, 7, w, 5, -1 };

        DispLine(2, 0, s);
    }
    if (str) {
        dx = x;
        dy = y;
        DispLine(0, w, str);
    }
}

void ccMenuWindow::DispSquareName(int w, int h)
{
    float x = dx;
    float y = dy;

    SetType(1);
    dy += 20.0f;
    if (h > 0) {
        char s[] = { 8, 1, w, 9, -1 };

        DispLine(3, h + 1, s);
    }
    {
        char s[] = { 4, 7, w, 5, -1 };

        DispLine(2, 0, s);
    }
    dx = x;
    dy = y;
    DispLine(5, 0, (char*)w);
}

// Draws a box with m tabs above it; tab n is selected and sn cells wide.
void ccMenuWindow::DispSquareTag(int w, int h, int n, int m, int sn)
{
    char tag[32];
    char line[32];
    int ti;
    int li;
    int used;
    int i;

    SetType(1);
    tag[0] = 0;
    tag[1] = 1;
    line[0] = 2;
    ti = 2;
    li = 1;
    used = 1;
    for (i = 0; i < m; i++) {
        if (i < n) {
            if (i) {
                tag[ti++] = 0x65;
                line[li++] = 6;
                line[li++] = 1;
                used++;
            }
            else {
                tag[ti++] = 0x64;
                line[li++] = 6;
                line[li++] = 1;
                used++;
            }
        }
        else if (i == n) {
            if (i) {
                tag[ti++] = 0x65;
                line[li++] = 0x6F;
                used++;
            }
            else {
                tag[ti++] = 0x64;
                line[li++] = 0x6F;
                used++;
            }
            tag[ti++] = 0x66;
            tag[ti++] = sn;
            line[li++] = 0x70;
            line[li++] = sn;
            used += sn;
            if (i != m - 1) {
                tag[ti++] = 0x67;
                line[li++] = 0x71;
                used++;
            }
            else {
                tag[ti++] = 0x68;
                line[li++] = 0x71;
                used++;
            }
        }
        else if (i == m - 1) {
            tag[ti++] = 0x68;
            line[li++] = 6;
            line[li++] = 1;
            used++;
        }
        else if (i < m - 1) {
            tag[ti++] = 0x67;
            line[li++] = 6;
            line[li++] = 1;
            used++;
        }
    }
    tag[ti] = -1;
    line[li++] = 6;
    line[li++] = w + 1 - used;
    line[li++] = 3;
    line[li] = -1;
    dy -= 20.0f;
    DispLine(6, 0, tag);
    DispLine(6, 0, line);
    sx = 14.0f;
    sy = 16.0f;
    if (h > 0) {
        char s[] = { 8, 1, w, 9, -1 };

        DispLine(3, h, s);
    }
    {
        char s[] = { 4, 7, w, 5, -1 };

        DispLine(2, 0, s);
    }
}

void ccMenuWindow::DispSquareW2(int w0, int w1, int h, char* str)
{
    float x = dx;
    float y = dy;

    DispSquare(w0 + w1 + 1, h, str);
    dx = x;
    dy = y;
    {
        char s[] = { 0, w0 + 1, 10, 0, w1 + 1, -1 };

        DispLine(1, 0, s);
    }
    if (h > 0) {
        char s[] = { 0, w0 + 1, 22, 0, w1 + 1, -1 };

        DispLine(3, h, s);
    }
    {
        char s[] = { 0, w0 + 1, 18, 0, w1 + 1, -1 };

        DispLine(2, 0, s);
    }
}

void ccMenuWindow::DispSquareSB(int w, int h, int n0, int n1, int, char* str)
{
    float x = dx;
    float y = dy;

    DispSquare(w + 1, h, str);
    dx = x;
    dy = y;
    DispScrollBar(w + 1, h, n0, n1);
}

void ccMenuWindow::DispScrollBar(int w, int h, int n, int m)
{
    float x = dx + (w + 1) * su;
    float y = dy;
    float len;

    su = 8;
    sv = 16;
    SetTexPos(210, 0, 3);
    len = (h - 1) * 20;
    if (len < 0.0f) {
        len = 0.0f;
    }
    sx = 8.0f;
    sy = 12.0f;
    dx = x;
    dy = 8.0f + y;
    MakePacket(3, 1);
    sx = 8.0f;
    sy = len;
    dx = x;
    dy = 20.0f + y;
    MakePacket(4, 1);
    sx = 8.0f;
    sy = 12.0f;
    dx = x;
    dy = 20.0f + y + len;
    MakePacket(5, 1);
    if (h >= m) {
        sx = 8.0f;
        sy = 12.0f;
        dx = x;
        dy = 8.0f + y;
        MakePacket(0, 1);
        sx = 8.0f;
        sy = 0.5f + len;
        dx = x;
        dy = 20.0f + y;
        MakePacket(1, 1);
        sx = 8.0f;
        sy = 12.0f;
        dx = x;
        dy = 20.0f + y + len;
        MakePacket(2, 1);
    }
    else {
        y += n * len / m;
        len = h * len / m;
        sx = 8.0f;
        sy = 12.0f;
        dx = x;
        dy = 8.0f + y;
        MakePacket(0, 1);
        sx = 8.0f;
        sy = 0.5f + len;
        dx = x;
        y = 20.0f + y;
        dy = y;
        MakePacket(1, 1);
        sx = 8.0f;
        sy = 12.0f;
        dx = x;
        dy = y + len;
        MakePacket(2, 1);
    }
}

void ccMenuWindow::DispSlideBar(int w, int now, int m)
{
    float x = dx;
    float y = dy;

    SetType(1);
    SetScale(su, sv);
    MakePacket(11, 1);
    SetScale(su * w, sv);
    MakePacket(12, 1);
    SetScale(su, sv);
    MakePacket(13, 1);
    dx = (x = 6.0f + x) - 5.0f + now * (su * w + 18) / m;
    dy = 6.0f + y;
    MakePacket(29, 1);
    SetColor(22);
    SetTexPos(84, 128, 1);
    sx = now * (su * w + 18) / m;
    sy = 8.0f;
    su = 8;
    sv = 8;
    dx = x;
    dy = 4.0f + y;
    MakePacket(0, 1);
    SetColor(7);
    SetType(1);
}

void ccMenuWindow::DispLineH(int h)
{
    float x = dx;
    float y = dy;
    float w;

    SetType(1);
    w = 14.0f * h;
    sx = 14.0f;
    sy = 16.0f;
    dx = x;
    dy = y;
    MakePacket(19, 1);
    sx = w;
    sy = 16.0f;
    x = 14.0f + x;
    dx = x;
    dy = y;
    MakePacket(21, 1);
    sx = 14.0f;
    sy = 16.0f;
    dx = x + w;
    dy = y;
    MakePacket(20, 1);
}

void ccMenuWindow::DispLineV(int v)
{
    float x = dx;
    float y = dy;
    float h;

    SetType(1);
    h = v * 20;
    sx = 14.0f;
    sy = 16.0f;
    dx = x;
    dy = y;
    MakePacket(10, 1);
    sx = 14.0f;
    sy = h;
    dx = x;
    y = 16.0f + y;
    dy = y;
    MakePacket(22, 1);
    sx = 14.0f;
    sy = 16.0f;
    dx = x;
    dy = y + h;
    MakePacket(18, 1);
}

// Draws controller button icon bn, pulsing in size with the frame count.
void ccMenuWindow::DispButton(int bn)
{
    float t;
    float half;
    float full;
    float x;
    float y;
    int a;

    if (ccSys->GetFrameRate() == 2) {
        t = ccSys->count % 24;
        half = 12.0f;
        full = 24.0f;
    }
    else {
        t = ccSys->count % 48;
        half = 24.0f;
        full = 48.0f;
    }
    if (!(t < half)) {
        t = full - t;
    }
    t = 16.0f + 112.0f * t / half;
    a = t;
    t = 128.0f - a;
    t /= 300.0f;
    t += 1.0f;
    x = dx;
    y = dy;
    switch (bn) {
    case 4:
        SetPos(x, y);
        SetType(2);
        SetCenter(-16.0f, -8.0f);
        Scale(t);
        MakePacket(32, 1);
        SetPos(x, y);
        SetType(2);
        SetCenter(0.0f, -8.0f);
        Scale(t);
        MakePacket(33, 1);
        break;
    case 5:
        SetPos(x, y);
        SetType(2);
        SetCenter(-16.0f, -8.0f);
        Scale(t);
        MakePacket(34, 1);
        SetPos(x, y);
        SetType(2);
        SetCenter(0.0f, -8.0f);
        Scale(t);
        MakePacket(35, 1);
        break;
    case 6:
        SetPos(x, y);
        SetType(2);
        SetCenter(-16.0f, -8.0f);
        Scale(t);
        MakePacket(36, 1);
        SetPos(x, y);
        SetType(2);
        SetCenter(0.0f, -8.0f);
        Scale(t);
        MakePacket(37, 1);
        break;
    case 7:
        SetPos(x, y);
        SetType(2);
        SetCenter(-16.0f, -8.0f);
        Scale(t);
        MakePacket(38, 1);
        SetPos(x, y);
        SetType(2);
        SetCenter(0.0f, -8.0f);
        Scale(t);
        MakePacket(39, 1);
        break;
    case 0:
        SetPos(x, y);
        SetType(2);
        SetCenter(-8.0f, -8.0f);
        Scale(t);
        MakePacket(16, 1);
        break;
    case 1:
        SetPos(x, y);
        SetType(2);
        SetCenter(-8.0f, -8.0f);
        Scale(t);
        MakePacket(17, 1);
        break;
    case 2:
        SetPos(x, y);
        SetType(2);
        SetCenter(-8.0f, -8.0f);
        Scale(t);
        MakePacket(18, 1);
        break;
    case 3:
        SetPos(x, y);
        SetType(2);
        SetCenter(-8.0f, -8.0f);
        Scale(t);
        MakePacket(19, 1);
        break;
    case 8:
        SetPos(x, y);
        SetType(2);
        SetCenter(-8.0f, -8.0f);
        Scale(t);
        MakePacket(8, 1);
        break;
    case 9:
        SetPos(x, y);
        SetType(2);
        SetCenter(-8.0f, -8.0f);
        Scale(t);
        MakePacket(9, 1);
        break;
    case 10:
        SetPos(x, y);
        SetType(1);
        SetCenter(-7.0f, -8.0f);
        Scale(t);
        MakePacket(24, 1);
        break;
    case 11:
        SetPos(x, y);
        SetType(1);
        SetCenter(-7.0f, -8.0f);
        Scale(t);
        MakePacket(25, 1);
        break;
    case 12:
        SetPos(x, y);
        SetType(1);
        SetCenter(-7.0f, -8.0f);
        Scale(t);
        MakePacket(26, 1);
        break;
    case 13:
        SetPos(x, y);
        SetType(1);
        SetCenter(-7.0f, -8.0f);
        Scale(t);
        MakePacket(27, 1);
        break;
    }
    cx = 0.0f;
    cy = 0.0f;
}

void ccMenuWindow::DispTarget(int sn, int df)
{
    float rest;
    float w;

    if (!df) {
        SetTexPos(0, 96, 6);
        su = 16;
        sv = 24;
        sx = 16.0f;
        sy = 24.0f;
        MakePacket(0, 1);
        rest = 130.0f;
        if (sn) {
            sx = 16.0f;
            sy = 24.0f;
            MakePacket(3, 1);
            w = 8.0f * (sn - 1) - 10.0f;
            if (w > 0.0f) {
                sx = w;
                sy = 24.0f;
                MakePacket(4, 1);
            }
            sx = 16.0f;
            sy = 24.0f;
            MakePacket(5, 1);
            rest -= 32.0f + w;
        }
        if (rest > 0.0f) {
            sx = rest;
            sy = 24.0f;
            MakePacket(1, 1);
        }
        sx = 16.0f;
        sy = 24.0f;
        MakePacket(2, 1);
    }
    else {
        float x = dx;
        float y = dy;

        SetTexPos(64, 192, 2);
        su = 90;
        sv = 44;
        sx = 90.0f;
        sy = 44.0f;
        dx = x;
        dy = 44.0f + y;
        MakePacket(1, 1);
        dx = x;
        dy = y;
        MakePacket(0, 1);
        SetTexPos(0, 96, 6);
        su = 16;
        sv = 24;
        dx = 90.0f + x - 40.0f;
        dy = y;
        rest = 100.0f;
        if (sn) {
            w = 8.0f * (sn - 1) - 4.0f;
            if (w > 0.0f) {
                sx = w;
                sy = 24.0f;
                MakePacket(4, 1);
                rest -= w;
            }
        }
        sx = 16.0f;
        sy = 24.0f;
        MakePacket(5, 1);
        if (rest > 0.0f) {
            sx = rest;
            sy = 24.0f;
            MakePacket(1, 1);
        }
        SetTexPos(40, 96, 1);
        su = 8;
        sv = 24;
        sx = 8.0f;
        sy = 24.0f;
        MakePacket(0, 1);
    }
}

void ccMenuWindow::DispPageCursol(int f)
{
    SetType(1);
    pageCursolAlpha += pageCursolAlphaCnt;
    if (pageCursolAlpha <= 0) {
        if (ccSys->GetFrameRate() == 2) {
            pageCursolAlphaCnt = 16;
        }
        else {
            pageCursolAlphaCnt = 8;
        }
        pageCursolAlpha = 0;
    }
    else if (pageCursolAlpha >= 128) {
        if (ccSys->GetFrameRate() == 2) {
            pageCursolAlphaCnt = -8;
        }
        else {
            pageCursolAlphaCnt = -4;
        }
        pageCursolAlpha = 128;
    }
    if (!f) {
        float w = 20.0f * pageCursolAlpha / 128.0f;
        float h = 6.0f * pageCursolAlpha / 128.0f;

        SetType(1);
        SetAlpha(pageCursolAlpha);
        sx = w;
        sy = 20.0f;
        SetPos(dx - w / 2.0f, dy + h);
        MakePacket(24, 1);
    }
    else {
        int a;
        float fa;
        float w;
        float h;
        float x;
        float y;

        SetType(0);
        SetAlpha(pageCursolAlpha);
        a = pageCursolAlpha;
        fa = a;
        w = 1.0 + 0.2f * fa / 128.0f;
        h = 1.0 + 0.1f * a / 128.0f;
        x = dx;
        y = dy;
        SetPos(x, y);
        SetCenter(-27.0f, -8.0f);
        sx = 9.0f;
        sy = 16.0f;
        sx *= w;
        sy *= h;
        cx *= w;
        cy *= h;
        MakePacket(26, 1);
        SetPos(x, y);
        SetCenter(-18.0f, -8.0f);
        sx = 9.0f;
        sy = 16.0f;
        sx *= w;
        sy *= h;
        cx *= w;
        cy *= h;
        MakePacket(22, 1);
        SetPos(x, y);
        SetCenter(-9.0f, -8.0f);
        sx = 9.0f;
        sy = 16.0f;
        sx *= w;
        sy *= h;
        cx *= w;
        cy *= h;
        MakePacket(0, 1);
        SetPos(x, y);
        SetCenter(0.0f, -8.0f);
        sx = 9.0f;
        sy = 16.0f;
        sx *= w;
        sy *= h;
        cx *= w;
        cy *= h;
        MakePacket(8, 1);
        SetPos(x, y);
        SetCenter(9.0f, -8.0f);
        sx = 9.0f;
        sy = 16.0f;
        sx *= w;
        sy *= h;
        cx *= w;
        cy *= h;
        MakePacket(19, 1);
        SetPos(x, y);
        SetCenter(18.0f, -8.0f);
        sx = 9.0f;
        sy = 16.0f;
        sx *= w;
        sy *= h;
        cx *= w;
        cy *= h;
        MakePacket(27, 1);
        cx = 0.0f;
        cy = 0.0f;
    }
}

void ccInitMenuWindow(ccLayer* layer)
{
    menuWin = new ccSprite;
    if (game->status != 1) {
        menuWin->SetTex("xwindow", "TEX_xwindo00", 1);
    }
    else {
        menuWin->SetTex("xwindo10", "TEX_xwindo10", 1);
    }
    menuWin->layer = layer;
}

void ccDelMenuWindow()
{
    delete menuWin;
}

ccMenuList::ccMenuList()
{
    element = 0;
    data = 0;
    prev = -1;
    select = 0;
    page = 0;
    disp = 5;
    x = 0;
    y = 0;
    sx = 0;
    sy = 0;
    dy = 0;
    my = 0;
    index = 0;
}

ccNoiz::ccNoiz()
{
    cntRn = 0;
    cntBs = 0;
    cntBsRem = 0;
    cntBr = 0;
    noizLayer = new ccLayer(0xF1, sysLayer.view);
    raster = new ccRasterNoizeMenuSDM(noizLayer);
    raster->SetTex(0x380, 0);
    bsample = new ccBufferSampling;
    breverse = new ccBufferReverce;
}

ccNoiz::~ccNoiz()
{
    delete bsample;
    delete breverse;
    delete raster;
    delete noizLayer;
}

void ccNoiz::SetNoizRn(int rn)
{
    int i;

    if (rn > 0) {
        ccRasterNoizeMenuSDM* r;

        cntRn = rn;
        r = raster;
        for (i = 0; i < 8; i++) {
            int y = rand() % 50;
            int h;
            ccRasterNoizeMenuSD* n;

            y += i * 48;
            h = rand() % 11 + 2;
            n = &r->noize[i];
            n->offsY = 0;
            n->posY = y;
            n->moveY = rand() % 32 - 16;
            n->SetYH(y, h);
        }
    }
    else if (rn == 0) {
        cntRn = 0;
    }
}

void ccNoiz::SetNoizBs(int bs)
{
    if (bs > 0) {
        cntBs = bs;
        cntBsRem = 6;
        // FAKEMATCH: a provisional declaration alters MWCC's float argument order.
        struct zzSw_0 {
            int a;
        };
        bsample->SetReflex(1.028f, 0.0f, 0x50808080);
    }
    else if (bs == 0) {
        cntBs = 0;
    }
}

void ccNoiz::SetNoizBr(int br)
{
    if (br >= 0) {
        cntBr = br;
    }
    else if (br == 0) {
        cntBr = 0;
    }
}

void ccNoiz::SetNoiz(int rn, int bs, int br)
{
    int i;

    if (rn || bs || br) {
        ccSeOn(0x5E);
    }
    if (rn > 0) {
        ccRasterNoizeMenuSDM* r;

        cntRn = rn;
        r = raster;
        for (i = 0; i < 8; i++) {
            ccRasterNoizeMenuSD* n;
            int y;
            int h;

            y = rand() % 50;
            y += i * 48;
            h = rand() % 11 + 2;
            n = &r->noize[i];
            n->offsY = 0;
            n->posY = y;
            n->moveY = rand() % 32 - 16;
            n->SetYH(y, h);
        }
    }
    else if (rn == 0) {
        cntRn = 0;
    }
    SetNoizBs(bs);
    SetNoizBr(br);
}

void ccNoiz::Draw()
{
    ccLayer* old = ccLayer::active;

    ccLayer::active = noizLayer;
    if (cntRn) {
        cntRn--;
        if (cntRn < 0) {
            cntRn = 0;
        }
        raster->MakePacket();
    }
    if (cntBs) {
        cntBs--;
        if (cntBs < 0) {
            cntBs = 0;
        }
        bsample->MakePacket(noizLayer);
    }
    else if (cntBsRem) {
        int a = (cntBsRem * 80) / 6;

        bsample->SetReflex(1.028f, 0.0f, (a << 24) | 0x808080);
        bsample->MakePacket(noizLayer);
        cntBsRem--;
    }
    if (cntBr) {
        cntBr--;
        if (cntBr < 0) {
            cntBr = 0;
        }
        breverse->MakePacket();
    }
    ccLayer::active = old;
}

ccFacePanel::ccFacePanel(ccLayer* layer)
{
    face = new ccSprite;
    face->SetPrim(2, 0);
    face->layer = layer;
    face->SetTex("xwin_f00", "TEX_xwin_f18", 1);
    face->SetTexPos(0, 0, 1);
    win = new ccMenuWindow;
    win->SetPrim(32, 0);
    win->layer = layer;
}

ccFacePanel::~ccFacePanel()
{
    delete win;
    delete face;
}

#ifdef NON_MATCHING
// The font reloads before both MakePacketStr calls are scheduled ahead of the string address.
void ccFacePanel::Draw(float x, float y, int a)
{
    float bx;
    int len;

    ccKanjiStrlen(saveData->spcParam[0].base.name);
    win->SetColor(7);
    win->SetAlpha(a);
    win->SetPos(x, y);
    win->DispTarget(8, 1);
    bx = 74.0f + x;
    win->SetTexPos(68, 128, 2);
    SetTexSize(win, 8, 16);
    SetScale(win, 8.0f, 25.0f);
    win->ctrl |= 0x20;
    win->SetPos(bx, 6.0f + (24.0f + y));
    win->MakePacket(1, 1);
    win->SetPos(10.0f + bx, 6.0f + (52.0f + y));
    win->MakePacket(1, 1);
    win->ctrl &= ~0x20;
    SetScale(win, 80.0f, 25.0f);
    win->SetPos(8.0f + bx, 6.0f + (24.0f + y));
    win->MakePacket(0, 1);
    SetScale(win, 60.0f, 25.0f);
    win->SetPos(8.0f + (10.0f + bx), 6.0f + (52.0f + y));
    win->MakePacket(0, 1);
    SetScale(win, 8.0f, 25.0f);
    win->SetPos(80.0f + (8.0f + bx), 6.0f + (24.0f + y));
    win->MakePacket(1, 1);
    win->SetPos(60.0f + (8.0f + (10.0f + bx)), 6.0f + (52.0f + y));
    win->MakePacket(1, 1);
    win->SetTexPos(0, 128, 1);
    SetScale(win, 84.0f, 16.0f);
    SetTexSize(win, 84, 16);
    win->SetPos(6.0f + bx, 24.0f + y);
    win->MakePacket(0, 1);
    win->SetPos(6.0f + bx, 52.0f + y);
    win->MakePacket(1, 1);
    win->SetTexPos(84, 128, 1);
    SetTexSize(win, 8, 8);
    len = saveData->spcParam[0].maxHP * 56 / saveData->spcParam[0].maxHP;
    SetScale(win, len, 8.0f);
    win->SetPos(84.0f + (6.0f + bx) - 56.0f - 2.0f, 4.0f + (24.0f + y));
    win->SetColor(0x508030ul);
    win->SetAlpha(a);
    win->MakePacket(0, 1);
    if (len < 56) {
        SetScale(win, 56 - len, 8.0f);
        win->SetColor(18);
        win->SetAlpha(a);
        win->MakePacket(0, 1);
    }
    len = saveData->spcParam[0].maxSP * 56 / saveData->spcParam[0].maxSP;
    SetScale(win, len, 8.0f);
    win->SetPos(84.0f + (6.0f + bx) - 56.0f - 2.0f, 4.0f + (52.0f + y));
    win->SetColor(0x805030ul);
    win->SetAlpha(a);
    win->MakePacket(0, 1);
    if (len < 56) {
        SetScale(win, 56 - len, 8.0f);
        win->SetColor(18);
        win->SetAlpha(a);
        win->MakePacket(0, 1);
    }
    win->SetColor(7);
    font->SetType(2);
    font->SetColor(22);
    font->SetAlpha(a);
    font->ccSprite::SetPos(16.0f + (6.0f + bx) - 10.0f, 38.0f + y);
    font->MakePacketStr("---/---", 0);
    font->SetColor(22);
    font->SetAlpha(a);
    font->ccSprite::SetPos(16.0f + (6.0f + bx) - 10.0f, 66.0f + y);
    font->MakePacketStr("---/---", 0);
    face->SetColor(7);
    face->SetAlpha(a);
    face->SetPos(x, y);
    SetTexSize(face, 96, 96);
    SetScale(face, 96.0f, 96.0f);
    face->MakePacket(0, 1);
    win->SendPacket();
    face->SendPacket();
}
#else
INCLUDE_ASM("asm/main/nonmatchings/source/menuwin", Draw__11ccFacePanelFffi);
#endif

