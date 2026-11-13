#line 2 "D:\\usr\\RpgUS\\prog\\source\\enesub.h"
#ifndef ENESUB_H
#define ENESUB_H

#include "eetypes.h"
#include "libvu0.h"

class ccChar;
class ccOmniLight;
class ccPrimPart;
class ccPrimRadInfo;
class cczQW {
public:
    union {
        /* 0x00 */ u_long128 ul128;
        /* 0x00 */ ulong ul64[2];
        /* 0x00 */ unsigned int ui32[4];
        /* 0x00 */ int i32[4];
        /* 0x00 */ float fv[4];
    };
}; /* size 0x10 */
typedef char check_size_cczQW[sizeof(cczQW) == 0x10 ? 1 : -1];

class ccPrimPacket {
public:
    /* 0x00 */ int flip;
    /* 0x04 */ float sortZ;
    /* 0x08 */ int packetNum;
    /* 0x0C */ int packetSize;
    /* 0x10 */ cczQW* packetTop;

    ccPrimPacket()
    {
        flip = 0;
        sortZ = 0.0f;
        packetNum = 0;
        packetSize = 0;
        packetTop = 0;
    }
    ~ccPrimPacket()
    {
    }
    bool open(int pnum);
    void makePacket(cczQW v1, cczQW c1, cczQW v2, cczQW c2, int k);
    void sendPacket(int sw);
}; /* size 0x14 */
typedef char check_size_ccPrimPacket[sizeof(ccPrimPacket) == 0x14 ? 1 : -1];

class ccPrimRadiate {
public:
    /* 0x00 bit 0 */ unsigned char radFlag : 1;
    /* 0x00 bit 1 */ unsigned char lgtFlag : 1;
    /* 0x02 */ signed short type;
    /* 0x04 */ signed short pnum;
    /* 0x08 */ float center;
    /* 0x0C */ float scale;
    /* 0x10 */ float lscale;
    /* 0x14 */ float angle;
    /* 0x18 */ float bank;
    /* 0x1C */ float alpha;
    /* 0x20 */ float length;
    /* 0x24 */ float width;
    /* 0x28 */ float fzoom;
    /* 0x2C */ float dpLength;
    /* 0x30 */ float dpBank;
    /* 0x34 */ ccChar* user;
    /* 0x38 */ ccPrimRadInfo* info;
    /* 0x3C */ ccPrimPart* part;
    /* 0x40 */ ccPrimPart* partC;
    /* 0x44 */ ccPrimPacket packet;
    /* 0x58 */ ccOmniLight* lgt;
    /* 0x60 */ sceVu0FVECTOR pos;
    /* 0x70 */ sceVu0FVECTOR rot;
    /* 0x80 */ signed short attr;
    /* 0x82 */ signed short life;
    /* 0x84 */ signed short actNum;
    /* 0x86 */ signed short actCnt;
    /* 0x88 */ float param[4];

    ccPrimRadiate(ccPrimRadInfo* info, ccChar* user);
    ~ccPrimRadiate();
    void init();
    void setColorRadiate(unsigned int col0, unsigned int col1);
    void setLight(float* pos);
    void delLight();
    void create();
    void createPlate(float (*mat0)[4]);
    void createRing(float (*mat0)[4]);
    void disp(ccPrimPart* ptop);
    void main();
    void start(float* p, int a, int l, float sc);
    virtual void ctrl()
    {
    }
    /* 0x98: vtable pointer */
}; /* size 0xa0 */
typedef char check_size_ccPrimRadiate[sizeof(ccPrimRadiate) == 0xa0 ? 1 : -1];

ccPrimRadiate* entryBoxRadiate(ccChar* user);
void ccEnemyEffDust(float* lpos, int num, float scale, int life, int ptcl);
void ccEnemyEffDustRing(float* lpos, float scale, float radius, int div, int life, int ptcl);
void ccEnemyEffDustRing(ccChar* chr, float* opos, float scale, float radius, int div, int life, int ptcl);
class ccEnemyBrPart;
class ccEntryObj;
class ccObj;
class ccStream;

class ccEnemyBrInfo {
public:
    /* 0x00 */ int axis;
    /* 0x04 */ int effType;
    /* 0x08 */ ccObj* objp;
    /* 0x0C */ ccStream* ccsc;
    /* 0x10 */ char* objName;
    /* 0x14 */ char* effName;
    /* 0x18 */ char* cltName;
}; /* size 0x1c */
typedef char check_size_ccEnemyBrInfo[sizeof(ccEnemyBrInfo) == 0x1c ? 1 : -1];

class ccEnemyBrParam {
public:
    /* 0x00 */ unsigned short life;
    /* 0x02 */ unsigned short start;
    /* 0x04 */ unsigned short end;
    /* 0x06 */ unsigned short inter;
    /* 0x10 */ sceVu0FVECTOR param0;
    /* 0x20 */ sceVu0FVECTOR param1;
    /* 0x30 */ sceVu0FVECTOR param2;
}; /* size 0x40 */
typedef char check_size_ccEnemyBrParam[sizeof(ccEnemyBrParam) == 0x40 ? 1 : -1];

class ccEnemyBreath {
public:
    /* 0x00 */ int breathNum;
    /* 0x04 */ ccObj* objMouth;
    /* 0x08 */ ccEnemyBrInfo* binfo;
    /* 0x0C */ ccEnemyBrPart* bpart;

    ccEnemyBreath();
    ~ccEnemyBreath();
    void ctrlBreath();
    void initBreath(ccEnemyBrInfo* bi);
    void setBreath(ccEnemyBrParam* pa, ccEntryObj* en);
}; /* size 0x10 */
typedef char check_size_ccEnemyBreath[sizeof(ccEnemyBreath) == 0x10 ? 1 : -1];

float ccPiLimit(float rot);

class ccPrimRadInfo {
public:
    /* 0x00 */ signed short type;
    /* 0x02 */ signed short pnum;
    /* 0x04 */ float center;
    /* 0x08 */ float length;
    /* 0x0C */ float width;
    /* 0x10 */ float fzoom;
    /* 0x14 */ unsigned int col0;
    /* 0x18 */ unsigned int col1;
}; /* size 0x1c */
typedef char check_size_ccPrimRadInfo[sizeof(ccPrimRadInfo) == 0x1c ? 1 : -1];

unsigned int ccFractionalHsv(unsigned int hsv, float rate, float alpha);
void eneSplineB(float* dp, float* p0, float* p1, float* p2, float* p3, float t);
void eneSplineH(float* dp, float* p0, float* p1, float* p2, float* p3, float t, float alpha);
int ccCheckDustColor(ccChar* tp);
void lwmat2lmat(float (*lmat)[4], int type);
void ccSetMat2Rot(float (*mat)[4], float* rot);

unsigned int hsv2rgb(unsigned int hsv);

#endif
