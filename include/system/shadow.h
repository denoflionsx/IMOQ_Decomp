#line 2 "D:\\usr\\RpgUS\\prog\\system\\shadow.h"
#ifndef SHADOW_H
#define SHADOW_H

#include "libdma.h"
#include "system/syslayer.h"
#ifdef WORLD_MAN_INIT_API
#include "system/system.h"
#endif

class ccView;

class ccShadowChunk {
public:
    /* 0x00 */ char base[8]; // ccChunkBasis
    /* 0x08 */ signed short pri;
    /* 0x0A */ unsigned short buffx;
    /* 0x0C */ unsigned short buffy;
    /* 0x0E */ unsigned short buffw;
    /* 0x10 */ unsigned short buffh;
    /* 0x12 */ unsigned short zbuffx;
    /* 0x14 */ unsigned short zbuffy;
    /* 0x16 */ unsigned char multi;
    /* 0x17 */ unsigned char shift;
    /* 0x18 */ float length;

    ccShadowChunk();
}; /* size 0x1c */

class ccShadowPacketList {
public:
    /* 0x00 */ ccShadowPacketList* next;
    /* 0x04 */ unsigned char alpha;
    /* 0x08 */ sceDmaTag* tags;
    /* 0x0C */ sceDmaTag* tage;
}; /* size 0x10 */
typedef char check_size_ccShadowPacketList[sizeof(ccShadowPacketList) == 0x10 ? 1 : -1];

class ccShadowPacket {
public:
    /* 0x000 */ ccShadowPacket* next;
    /* 0x010 */ ccLayer layer;
    /* 0x050 */ ccShadowPacketList plistTbl[16];
    /* 0x150 */ ccShadowPacketList* plistRoot;
    /* 0x154 */ signed short plistNum;
    /* 0x156 */ signed short buffAdrs;
    /* 0x158 */ signed short zbuffAdrs;
    /* 0x15A */ unsigned char buffTw;
    /* 0x15B */ unsigned char buffTh;
    /* 0x15C */ unsigned char type;
    /* 0x15D */ unsigned char alpha;
    /* 0x15E */ unsigned char multi;
    /* 0x15F */ unsigned char shift;

    ccShadowPacket(short pri, ccView* view);
    ccShadowPacket(ccShadowChunk* chunk, ccView* view);
    ~ccShadowPacket();
    void SetShadowGSReg(ccLayer* layer, short tbp0, short zbp0, short tpsm, unsigned char tw, unsigned char th);
    void TransShadowTex(int flag);
    void FillShadowBuff(unsigned char alpha);
    void SetShadowPacket();
    static void SetShadowPacketAll();
    ccShadowPacketList* GetPacketList(int alpha);
    void AddPacket(int alpha, void* tag1, void* tag2);
    void SetBuffer(int x, int y, int w, int h);
#ifdef WORLD_MAN_INIT_API
    void SetZBuffer(unsigned char type, short x, short y)
    {
        zbuffAdrs = ccGetPageAdrs(type, x, y) << 5;
    }
    void SetShift(unsigned char value)
    {
        shift = value;
    }
    void SetAlpha(unsigned char value)
    {
        alpha = value;
    }
    void SetMulti(unsigned char value)
    {
        multi = value;
    }
#endif
    static ccShadowPacket* root;
}; /* size 0x160 */
typedef char check_size_ccShadowPacket[sizeof(ccShadowPacket) == 0x160 ? 1 : -1];

class gss_Packet {
public:
    /* 0x00 */ ulong nextTag;
    /* 0x08 */ unsigned int nextTagP[2];
    /* 0x10 */ unsigned int vif0Tag[4];
    /* 0x20 */ ulong g0Tag[2];
    /* 0x30 */ ulong frame;
    /* 0x38 */ ulong framea;
    /* 0x40 */ ulong zbuf;
    /* 0x48 */ ulong zbufa;
    /* 0x50 */ ulong fba;
    /* 0x58 */ ulong fbaa;
    /* 0x60 */ ulong xyoffset;
    /* 0x68 */ ulong xyoffseta;
    /* 0x70 */ ulong test;
    /* 0x78 */ ulong testa;
    /* 0x80 */ ulong rgbaq;
    /* 0x88 */ ulong rgbaqa;
    /* 0x90 */ ulong scissor;
    /* 0x98 */ ulong scissora;
} __attribute__((aligned(16))); /* size 0xa0 */

// Copies the frame buffer into the shadow buffer
class tfb_Packet {
public:
    /* 0x00 */ ulong nextTag;
    /* 0x08 */ unsigned int nextTagP[2];
    /* 0x10 */ unsigned int vif0Tag[4];
    /* 0x20 */ ulong g0Tag[2];
    /* 0x30 */ ulong frame;
    /* 0x38 */ ulong framea;
    /* 0x40 */ ulong zbuf;
    /* 0x48 */ ulong zbufa;
    /* 0x50 */ ulong fba;
    /* 0x58 */ ulong fbaa;
    /* 0x60 */ ulong xyoffset;
    /* 0x68 */ ulong xyoffseta;
    /* 0x70 */ ulong tex1;
    /* 0x78 */ ulong tex1a;
    /* 0x80 */ ulong clamp;
    /* 0x88 */ ulong clampa;
    /* 0x90 */ ulong test;
    /* 0x98 */ ulong testa;
    /* 0xA0 */ ulong rgbaq;
    /* 0xA8 */ ulong rgbaqa;
    /* 0xB0 */ ulong texflush;
    /* 0xB8 */ ulong texflusha;
    /* 0xC0 */ ulong tex0;
    /* 0xC8 */ ulong tex0a;
    /* 0xD0 */ ulong scissor;
    /* 0xD8 */ ulong scissora;
    /* 0xE0 */ ulong uv0;
    /* 0xE8 */ ulong uv0a;
    /* 0xF0 */ ulong xyz0;
    /* 0xF8 */ ulong xyz0a;
    /* 0x100 */ ulong uv1;
    /* 0x108 */ ulong uv1a;
    /* 0x110 */ ulong xyz1;
    /* 0x118 */ ulong xyz1a;
} __attribute__((aligned(16))); /* size 0x120 */

// Fills the shadow buffer with a sprite
class ftb_Packet {
public:
    /* 0x00 */ ulong nextTag;
    /* 0x08 */ unsigned int nextTagP[2];
    /* 0x10 */ unsigned int vif0Tag[4];
    /* 0x20 */ sceGifTag g0Tag;
    /* 0x30 */ ulong frame;
    /* 0x38 */ ulong framea;
    /* 0x40 */ ulong xyoffset;
    /* 0x48 */ ulong xyoffseta;
    /* 0x50 */ ulong fba;
    /* 0x58 */ ulong fbaa;
    /* 0x60 */ ulong test;
    /* 0x68 */ ulong testa;
    /* 0x70 */ ulong zbuf;
    /* 0x78 */ ulong zbufa;
    /* 0x80 */ ulong alpha;
    /* 0x88 */ ulong alphaa;
    /* 0x90 */ ulong rgbaq;
    /* 0x98 */ ulong rgbaqa;
    /* 0xA0 */ ulong scissor;
    /* 0xA8 */ ulong scissora;
    /* 0xB0 */ ulong xyz0;
    /* 0xB8 */ ulong xyz0a;
    /* 0xC0 */ ulong xyz1;
    /* 0xC8 */ ulong xyz1a;
} __attribute__((aligned(16))); /* size 0xd0 */

class fsb_Sprite {
public:
    /* 0x00 */ ulong uv0;
    /* 0x08 */ ulong uv0a;
    /* 0x10 */ ulong xyz0;
    /* 0x18 */ ulong xyz0a;
    /* 0x20 */ ulong uv1;
    /* 0x28 */ ulong uv1a;
    /* 0x30 */ ulong xyz1;
    /* 0x38 */ ulong xyz1a;
}; /* size 0x40 */

class fsb_Packet {
public:
    /* 0x00 */ ulong nextTag;
    /* 0x08 */ unsigned int nextTagP[2];
    /* 0x10 */ unsigned int vif0Tag[4];
    /* 0x20 */ ulong f1Tag[2];
    /* 0x30 */ ulong frame;
    /* 0x38 */ ulong framea;
    /* 0x40 */ ulong zbuf;
    /* 0x48 */ ulong zbufa;
    /* 0x50 */ ulong xyoffset;
    /* 0x58 */ ulong xyoffseta;
    /* 0x60 */ ulong scissor;
    /* 0x68 */ ulong scissora;
    /* 0x70 */ ulong fba;
    /* 0x78 */ ulong fbaa;
    /* 0x80 */ ulong texflush;
    /* 0x88 */ ulong texflusha;
    /* 0x90 */ ulong texa;
    /* 0x98 */ ulong texaa;
    /* 0xA0 */ ulong tex0;
    /* 0xA8 */ ulong tex0a;
    /* 0xB0 */ ulong tex1;
    /* 0xB8 */ ulong tex1a;
    /* 0xC0 */ ulong test;
    /* 0xC8 */ ulong testa;
    /* 0xD0 */ ulong alpha;
    /* 0xD8 */ ulong alphaa;
    /* 0xE0 */ ulong rgbaq;
    /* 0xE8 */ ulong rgbaqa;
    /* 0xF0 */ fsb_Sprite sp[1];
} __attribute__((aligned(16))); /* size 0x130 */

class BuffTransShdSprite {
public:
    /* 0x00 */ ulong clamp;
    /* 0x08 */ ulong clampa;
    /* 0x10 */ ulong uv0;
    /* 0x18 */ ulong uv0a;
    /* 0x20 */ ulong xyz0;
    /* 0x28 */ ulong xyz0a;
    /* 0x30 */ ulong uv1;
    /* 0x38 */ ulong uv1a;
    /* 0x40 */ ulong xyz1;
    /* 0x48 */ ulong xyz1a;
}; /* size 0x50 */

class ccShortVector3 {
public:
    /* 0x0 */ signed short x;
    /* 0x2 */ signed short y;
    /* 0x4 */ signed short z;
}; /* size 0x6 */

class ccShadowVertWork {
public:
    /* 0x0 */ ccShortVector3 vec;
    /* 0x6 */ signed short nid;
}; /* size 0x8 */

class ccShadowWork {
public:
    /* 0x00 */ signed short flag;
    /* 0x04 */ signed int id1;
    /* 0x08 */ signed int id2;
    /* 0x0C */ signed int idn1;
    /* 0x10 */ signed int idn2;
}; /* size 0x14 */

class sdnVif0 {
public:
    /* 0x00 */ unsigned int vif[4];
}; /* size 0x10 */

class sdpVif0 {
public:
    /* 0x00 */ unsigned int vif[12];
}; /* size 0x30 */

class sdpVif1 {
public:
    /* 0x00 */ unsigned int vif[8];
}; /* size 0x20 */

class sdpVif2 {
public:
    /* 0x00 */ unsigned int vif[4];
}; /* size 0x10 */

class ccShadowDmaPoly {
public:
    /* 0x00 */ ccShortVector3 v1;
    /* 0x06 */ signed short nid;
    /* 0x08 */ ccShortVector3 v2;
    /* 0x0E */ signed short d1;
    /* 0x10 */ ccShortVector3 v3;
    /* 0x16 */ signed short d2;
}; /* size 0x18 */

class sdsVif0 {
public:
    /* 0x00 */ unsigned int vif[4];
}; /* size 0x10 */

class sdsVif1 {
public:
    /* 0x00 */ unsigned int vif[8];
}; /* size 0x20 */

class sdsVif2 {
public:
    /* 0x00 */ unsigned int vif[4];
}; /* size 0x10 */

class ccShadowDmaSide {
public:
    /* 0x00 */ ccShortVector3 v1;
    /* 0x06 */ signed short idn1;
    /* 0x08 */ ccShortVector3 v2;
    /* 0x0E */ signed short idn2;
}; /* size 0x10 */

class Spad01 {
public:
    /* 0x000 */ float cs[4][4];
    /* 0x040 */ float lc[4][4];
    /* 0x080 */ float ls[4][4];
    /* 0x0C0 */ float m0[4][4];
    /* 0x100 */ float m1[4][4];
    /* 0x140 */ float ln[4];
    /* 0x150 */ float bbox[3][4];
    /* 0x180 */ float sv[4];
    /* 0x190 */ float n[4];
    /* 0x1A0 */ float clipXY[4];
    /* 0x1B0 */ float clipZ[4];
    /* 0x1C0 */ ulong alpha0;
    /* 0x1C8 */ ulong alpha1;
    /* 0x1D0 */ ulong alpha2;
    /* 0x1D8 */ ulong color0;
    /* 0x1E0 */ ulong color1;
    /* 0x1E8 */ ulong color2;
    /* 0x1F0 */ ccShadowPacket* shd;
    /* 0x200 */ float spos[4] __attribute__((aligned(16)));
    /* 0x210 */ unsigned char nchk[494];
}; /* size 0x400 */
typedef char check_size_Spad01[sizeof(Spad01) == 0x400 ? 1 : -1];

class shdTransUp0 {
public:
    /* 0x00 */ float clipXY0[4];
    /* 0x10 */ float clipXY1[4];
    /* 0x20 */ float clipZ[4];
    /* 0x30 */ float clipMin[4];
    /* 0x40 */ float clipMax[4];
    /* 0x50 */ float local_screen[4][4];
    /* 0x90 */ ulong gtag0[2];
    /* 0xA0 */ ulong gtag1[2];
    /* 0xB0 */ ulong color0;
    /* 0xB8 */ ulong color0a;
    /* 0xC0 */ ulong color1;
    /* 0xC8 */ ulong color1a;
    /* 0xD0 */ ulong alpha0;
    /* 0xD8 */ ulong alpha0a;
    /* 0xE0 */ ulong alpha1;
    /* 0xE8 */ ulong alpha1a;
    /* 0xF0 */ float lightNormal[4];
    /* 0x100 */ float shadowVector[4];
}; /* size 0x110 */

class shdTransDma0 {
public:
    /* 0x00 */ sceDmaTag dmaTag;
    /* 0x10 */ unsigned int vifTag0[4];
    /* 0x20 */ shdTransUp0 up;
    /* 0x130 */ unsigned int vifTag1[4];
}; /* size 0x140 */

class shdTransDma1 {
public:
    /* 0x00 */ sceDmaTag dmaTag;
}; /* size 0x10 */

class shdTransDma4 {
public:
    /* 0x00 */ sceDmaTag dmaTag;
}; /* size 0x10 */

class shdTransPacket {
public:
    /* 0x000 */ shdTransDma0 d0;
    /* 0x140 */ shdTransDma1 d1;
    /* 0x150 */ shdTransDma4 d2;
}; /* size 0x160 */
typedef char check_size_shdTransPacket[sizeof(shdTransPacket) == 0x160 ? 1 : -1];

#endif
