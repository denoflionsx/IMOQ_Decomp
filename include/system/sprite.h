// 2-D sprites and masks (system/sprite.cpp). Generated from the game's DWARF
// info by tools/dwarf_class.py.
#ifndef SPRITE_H
#define SPRITE_H

#include "libgraph.h"

class ccBltGrp;
class ccClutChunk;
union ccDma;
class ccLayer;
class ccSprite;
class ccTexChunk;

extern unsigned long ccSpriteColorTable[];

class ccSprite {  // size 0xd0
public:
    /* 0x00 */ int flipFlag;
    /* 0x04 */ int ctrl;
    /* 0x08 */ int type;
    /* 0x0C */ int nreg;
    /* 0x10 */ unsigned long tag[2];
    /* 0x20 */ int packetNum;
    /* 0x24 */ int packetMax;
    /* 0x28 */ int packetSize;
    /* 0x2C */ ccDma *packet;
    /* 0x30 */ float transp;
    /* 0x34 */ float cx;
    /* 0x38 */ float cy;
    /* 0x3C */ float rot;
    /* 0x40 */ float dx;
    /* 0x44 */ float dy;
    /* 0x48 */ float sx;
    /* 0x4C */ float sy;
    /* 0x50 */ int su;
    /* 0x54 */ int sv;
    /* 0x58 */ int wu;
    /* 0x5C */ int wv;
    /* 0x60 */ int wi;
    /* 0x68 */ unsigned long color[4][2];
    /* 0xA8 */ ccLayer *layer;
    /* 0xAC */ int alphaBlendType;
    /* 0xB0 */ sceGsTex0 tex0;
    /* 0xB8 */ sceGsTex1 tex1;
    /* 0xC0 */ ccBltGrp *bltGrp;
    /* 0xC4 */ ccTexChunk *texChunk;
    /* 0xC8 */ ccClutChunk *clutChunk;

    ccSprite();
    ~ccSprite();
    void SetTag(class ccSpriteTex* t);
    void CopyTex(ccSprite* m);
    void Trans();
    void SetPrim(int m, int t);
    void SetTex(char* ccs, char* chunk, int tr);
    void MakePacket(int code, int t);
    void MakePacketStr(char* str, int t);
    void SendPacket();

    // Inline setters. The game's code shows them (each reloads the sprite
    // pointer after its arguments, as inline calls do); the names are ours.
    void SetColor(int n)
    {
        unsigned long col = ccSpriteColorTable[n];

        color[0][0] = (col & 0xFF) | ((col & 0xFF00) << 24);
        color[0][1] = (color[0][1] & 0xFFFFFFFF00000000) | ((col & 0xFF0000) >> 16);
    }
    void SetAlpha(int a)
    {
        color[0][1] = (color[0][1] & 0xFF) | ((unsigned long)a << 32);
    }
    void SetSize(int w, int h)
    {
        sx = w;
        su = w;
        sy = h;
        sv = h;
    }
    void SetTexPos(int u, int v, int i)
    {
        wu = u << 4;
        wv = v << 4;
        wi = i;
    }
    void SetCenter(float x, float y)
    {
        cx = x;
        cy = y;
    }
    void Scale(float s)
    {
        sx *= s;
        sy *= s;
        cx *= s;
        cy *= s;
    }
    void SetPos(float x, float y)
    {
        dx = x;
        dy = y;
    }
};
typedef char check_size_ccSprite[sizeof(ccSprite) == 0xd0 ? 1 : -1];

class ccMask : public ccSprite {  // size 0xd8
public:
    /* 0xD0 */ ccSprite *msp;

    ccMask(int m, int ms);
    ~ccMask();
    void MakePacketS(int code, int t);
    void SendPacketS();
};
typedef char check_size_ccMask[sizeof(ccMask) == 0xd8 ? 1 : -1];

#endif
