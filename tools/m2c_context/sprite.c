// C view of system/sprite.h: MWCC long fields use u64.
// ccMask embeds its base; GS registers use their full 64-bit value.
#include "types.h"

typedef struct ccBltGrp ccBltGrp;
typedef struct ccClutChunk ccClutChunk;
typedef union ccDma ccDma;
typedef struct ccLayer ccLayer;
typedef struct ccTexChunk ccTexChunk;
typedef u64 sceGsTex0;
typedef u64 sceGsTex1;

typedef struct ccSprite {
    /* 0x00 */ int flipFlag;
    /* 0x04 */ int ctrl;
    /* 0x08 */ int type;
    /* 0x0C */ int nreg;
    /* 0x10 */ u64 tag[2];
    /* 0x20 */ int packetNum;
    /* 0x24 */ int packetMax;
    /* 0x28 */ int packetSize;
    /* 0x2C */ ccDma* packet;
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
    /* 0x68 */ u64 color[4][2];
    /* 0xA8 */ ccLayer* layer;
    /* 0xAC */ int alphaBlendType;
    /* 0xB0 */ sceGsTex0 tex0;
    /* 0xB8 */ sceGsTex1 tex1;
    /* 0xC0 */ ccBltGrp* bltGrp;
    /* 0xC4 */ ccTexChunk* texChunk;
    /* 0xC8 */ ccClutChunk* clutChunk;
} ccSprite; /* size 0xD0 */

typedef struct ccMask {
    /* 0x00 */ ccSprite sprite;
    /* 0xD0 */ ccSprite* msp;
} ccMask; /* size 0xD8 */

int fptosi(float value);
void CopyTex__8ccSpriteFP8ccSprite(ccSprite* self, ccSprite* m);
void MakePacketStr__8ccSpriteFPci(ccSprite* sprite, char* str, int t);
void MakePacketS__6ccMaskFii(ccMask* self, int code, int t);
