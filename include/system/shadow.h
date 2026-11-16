#line 2 "D:\\usr\\RpgUS\\prog\\system\\shadow.h"
#ifndef SHADOW_H
#define SHADOW_H

#include "libdma.h"
#include "system/syshelper.h"
#include "system/syslayer.h"
#include "system/system.h"

class ccMmatChunk;
class ccStreamReader;
class ccVertexMinMum;

class ccView;

class ccShadowChunk : public ccChunkBasis {
public:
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

    static ccShadowPacket* root;
}; /* size 0x160 */
typedef char check_size_ccShadowPacket[sizeof(ccShadowPacket) == 0x160 ? 1 : -1];

class gss_Gif00 {
public:
    /* 0x00 */ sceGsFrame frame;
    /* 0x08 */ ulong framea;
    /* 0x10 */ sceGsZbuf zbuf;
    /* 0x18 */ ulong zbufa;
    /* 0x20 */ sceGsFba fba;
    /* 0x28 */ ulong fbaa;
    /* 0x30 */ sceGsXyoffset xyoffset;
    /* 0x38 */ ulong xyoffseta;
    /* 0x40 */ sceGsTest test;
    /* 0x48 */ ulong testa;
    /* 0x50 */ sceGsRgbaq rgbaq;
    /* 0x58 */ ulong rgbaqa;
    /* 0x60 */ sceGsScissor scissor;
    /* 0x68 */ ulong scissora;
}; /* size 0x70 */

class gss_Gif0 {
public:
    /* 0x00 */ sceGifTag g0Tag;
    /* 0x10 */ gss_Gif00 g0;
}; /* size 0x80 */

// GS setup for drawing into the shadow buffer
class gss_Packet {
public:
    /* 0x00 */ _sceDmaTag nextTag;
    /* 0x10 */ unsigned int vif0Tag[4];
    /* 0x20 */ gss_Gif0 gif0;
}; /* size 0xa0 */

class tfb_Gif00 {
public:
    /* 0x00 */ sceGsFrame frame;
    /* 0x08 */ ulong framea;
    /* 0x10 */ sceGsZbuf zbuf;
    /* 0x18 */ ulong zbufa;
    /* 0x20 */ sceGsFba fba;
    /* 0x28 */ ulong fbaa;
    /* 0x30 */ sceGsXyoffset xyoffset;
    /* 0x38 */ ulong xyoffseta;
    /* 0x40 */ sceGsTex1 tex1;
    /* 0x48 */ ulong tex1a;
    /* 0x50 */ sceGsClamp clamp;
    /* 0x58 */ ulong clampa;
    /* 0x60 */ sceGsTest test;
    /* 0x68 */ ulong testa;
    /* 0x70 */ sceGsRgbaq rgbaq;
    /* 0x78 */ ulong rgbaqa;
}; /* size 0x80 */

class tfb_Gif01 {
public:
    /* 0x00 */ sceGsTexflush texflush;
    /* 0x08 */ ulong texflusha;
    /* 0x10 */ sceGsTex0 tex0;
    /* 0x18 */ ulong tex0a;
    /* 0x20 */ sceGsScissor scissor;
    /* 0x28 */ ulong scissora;
    /* 0x30 */ sceGsUv uv0;
    /* 0x38 */ ulong uv0a;
    /* 0x40 */ sceGsXyz xyz0;
    /* 0x48 */ ulong xyz0a;
    /* 0x50 */ sceGsUv uv1;
    /* 0x58 */ ulong uv1a;
    /* 0x60 */ sceGsXyz xyz1;
    /* 0x68 */ ulong xyz1a;
}; /* size 0x70 */

class tfb_Gif0 {
public:
    /* 0x00 */ sceGifTag g0Tag;
    /* 0x10 */ tfb_Gif00 g0;
    /* 0x90 */ tfb_Gif01 g1[];
}; /* size 0x90 */

// Copies the frame buffer into the shadow buffer
class tfb_Packet {
public:
    /* 0x00 */ _sceDmaTag nextTag;
    /* 0x10 */ unsigned int vif0Tag[4];
    /* 0x20 */ tfb_Gif0 gif0;
}; /* size 0xb0 */

class ftb_00 {
public:
    /* 0x00 */ sceGsFrame frame;
    /* 0x08 */ ulong framea;
    /* 0x10 */ sceGsXyoffset xyoffset;
    /* 0x18 */ ulong xyoffseta;
    /* 0x20 */ sceGsFba fba;
    /* 0x28 */ ulong fbaa;
    /* 0x30 */ sceGsTest test;
    /* 0x38 */ ulong testa;
    /* 0x40 */ sceGsZbuf zbuf;
    /* 0x48 */ ulong zbufa;
    /* 0x50 */ sceGsAlpha alpha;
    /* 0x58 */ ulong alphaa;
    /* 0x60 */ sceGsRgbaq rgbaq;
    /* 0x68 */ ulong rgbaqa;
    /* 0x70 */ sceGsScissor scissor;
    /* 0x78 */ ulong scissora;
    /* 0x80 */ sceGsXyz xyz0;
    /* 0x88 */ ulong xyz0a;
    /* 0x90 */ sceGsXyz xyz1;
    /* 0x98 */ ulong xyz1a;
}; /* size 0xa0 */

class ftb_0 {
public:
    /* 0x00 */ sceGifTag g0Tag;
    /* 0x10 */ ftb_00 g0;
}; /* size 0xb0 */

// Fills the shadow buffer with a sprite
class ftb_Packet {
public:
    /* 0x00 */ _sceDmaTag nextTag;
    /* 0x10 */ unsigned int vif0Tag[4];
    /* 0x20 */ ftb_0 gif0;
}; /* size 0xd0 */

class fsb_Gif00_Sprite {
public:
    /* 0x00 */ sceGsUv uv0;
    /* 0x08 */ ulong uv0a;
    /* 0x10 */ sceGsXyz xyz0;
    /* 0x18 */ ulong xyz0a;
    /* 0x20 */ sceGsUv uv1;
    /* 0x28 */ ulong uv1a;
    /* 0x30 */ sceGsXyz xyz1;
    /* 0x38 */ ulong xyz1a;
}; /* size 0x40 */

class fsb_Gif00 {
public:
    /* 0x00 */ sceGsFrame frame;
    /* 0x08 */ ulong framea;
    /* 0x10 */ sceGsZbuf zbuf;
    /* 0x18 */ ulong zbufa;
    /* 0x20 */ sceGsXyoffset xyoffset;
    /* 0x28 */ ulong xyoffseta;
    /* 0x30 */ sceGsScissor scissor;
    /* 0x38 */ ulong scissora;
    /* 0x40 */ sceGsFba fba;
    /* 0x48 */ ulong fbaa;
    /* 0x50 */ sceGsTexflush texflush;
    /* 0x58 */ ulong texflusha;
    /* 0x60 */ sceGsTexa texa;
    /* 0x68 */ ulong texaa;
    /* 0x70 */ sceGsTex0 tex0;
    /* 0x78 */ ulong tex0a;
    /* 0x80 */ sceGsTex1 tex1;
    /* 0x88 */ ulong tex1a;
    /* 0x90 */ sceGsTest test;
    /* 0x98 */ ulong testa;
    /* 0xA0 */ sceGsClamp alpha;
    /* 0xA8 */ ulong alphaa;
    /* 0xB0 */ sceGsRgbaq rgbaq;
    /* 0xB8 */ ulong rgbaqa;
    /* 0xC0 */ fsb_Gif00_Sprite sp[];
}; /* size 0xc0 */

class fsb_Gif0 {
public:
    /* 0x00 */ sceGifTag f1Tag;
    /* 0x10 */ fsb_Gif00 f1;
}; /* size 0xd0 */

// Clears the shadow buffer to one alpha level
class fsb_Packet {
public:
    /* 0x00 */ _sceDmaTag nextTag;
    /* 0x10 */ unsigned int vif0Tag[4];
    /* 0x20 */ fsb_Gif0 gif0;
}; /* size 0xf0 */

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
    /* 0x000 */ sceVu0FMATRIX cs;
    /* 0x040 */ sceVu0FMATRIX lc;
    /* 0x080 */ sceVu0FMATRIX ls;
    /* 0x0C0 */ sceVu0FMATRIX m0;
    /* 0x100 */ sceVu0FMATRIX m1;
    /* 0x140 */ float ln[4];
    /* 0x150 */ sceVu0FVECTOR bbox[3];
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
    /* 0x50 */ sceVu0FMATRIX local_screen;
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

int DecodeShadowModel(ccMmatChunk* mmat, ccChunkIndex* index, ccStreamReader* readBuff, ccVertexMinMum& vmm);

#endif
