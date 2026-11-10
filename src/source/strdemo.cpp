#define CCOBJ_DRAW
#define CCOBJ_RENDER_STATE
#define CCEFF_DEFAULT_CTOR
#define CCSTREAM_CHUNK_SEARCH
#define CCSTREAM_LOOKUP_NE

#pragma inline_depth(4)

#include "cchalt.h"
#include "include_asm.h"
#include "system/thread.h"
#include "system/libccs2.h"
#include "system/libccs.h"
#include "system/libcc3d_eff.h"
#include "system/syshelper.h"
#include "system/system.h"
#include "system/syslayer.h"
#include "system/syslayer_ctor.h"
#include "system/sprite.h"
#include "system/fade.h"
#include "source/boss.h"
#include "source/mother.h"
#include "stdlib.h"
#include "string.h"

// Inferred random-range inline APIs. Names are ours.
static inline int StrRand(int num)
{
    return num ? rand() % num : 0;
}

static inline float StrRandF(float sc)
{
    return sc * rand() / RAND_MAX;
}

class BossSkillName;
class ccBufferShade_sc;

// Wrapper method names are inferred from their inlined callers.
class ccRasterNoize {
public:
    /* 0x00 */ ccLayer* layer;
    /* 0x04 */ signed short y;
    /* 0x06 */ signed short h;
    /* 0x08 */ unsigned int color;
    /* 0x0C */ unsigned short tbp0;
    /* 0x0E */ unsigned short tbw;
    /* 0x10 */ unsigned short tpsm;
    /* 0x12 */ signed short ampli[32];

    void Init(ccLayer* l_layer);
    void SetYH(int l_y, int l_h);
    void SetY(int l_y);
    void SetTex(unsigned int fx, unsigned int fy);
    void SetNoize(int max);
    void MakePacket();
}; /* size 0x54 */

class ccRasterNoizeSD : public ccRasterNoize {
public:
    /* 0x54 */ int moveY;
    /* 0x58 */ int offsY;
    /* 0x5C */ int posY;
    /* 0x60 */ int time;

    ccRasterNoizeSD()
    {
    }
    void Init(ccLayer* layer)
    {
        ccRasterNoize::Init(layer);
        moveY = 0;
        offsY = 0;
        posY = 0;
    }
    int Ctrl()
    {
        SetNoize(20);
        offsY += moveY;
        SetY(posY + (offsY >> 4));
        return --time <= 0;
    }
    void Setup(int py, int ph)
    {
        offsY = 0;
        posY = py;
        moveY = StrRand(32) - 16;
        time = StrRand(15) + 5;
        SetYH(py, ph);
    }
}; /* size 0x64 */

class ccRasterNoizeSDM {
public:
    /* 0x00 */ ccRasterNoizeSD noize[8];
}; /* size 0x320 */

class ccRasterNoizeSDM_sc : public ccRasterNoizeSDM {
public:
    /* 0x320 */ ccStream* ccs;
    /* 0x324 */ unsigned char flag;

    ccRasterNoizeSDM_sc(ccStream* stream, ccLayer* layer)
    {
        int i;

        for (i = 0; i < 8; i++) {
            noize[i].Init(layer);
        }
        ccs = stream;
        flag = 0;
        for (i = 0; i < 8; i++) {
            noize[i].SetTex(896, 0);
        }
    }
    void Ctrl()
    {
        int i;
        int py;
        int ph;

        if (flag) {
            if (!(ccs->ctrl & 1)) {
                for (i = 0; i < 8; i++) {
                    if (noize[i].Ctrl()) {
                        py = StrRand(50) + i * 48;
                        ph = StrRand(11) + 2;
                        noize[i].Setup(py, ph);
                    }
                }
            }
            for (i = 0; i < 8; i++) {
                noize[i].MakePacket();
            }
        }
    }
    void Enable()
    {
        int i;
        int py;
        int ph;

        for (i = 0; i < 8; i++) {
            py = StrRand(50) + i * 48;
            ph = StrRand(11) + 2;
            noize[i].Setup(py, ph);
        }
        flag = 1;
    }
}; /* size 0x328 */
typedef char check_size_ccRasterNoizeSDM_sc[sizeof(ccRasterNoizeSDM_sc) == 0x328 ? 1 : -1];

class ccBufferReverce {
public:
    ccBufferReverce();
    void Init();
    void MakePacket();
}; /* size 0x1 */

class ccBufferReverce_sc : public ccBufferReverce {
public:
    /* 0x00 */ ccStream* ccs;
    /* 0x04 */ ccLayer* layer;
    /* 0x08 */ unsigned char flag;

    ccBufferReverce_sc(ccStream* stream, ccLayer* l_layer)
    {
        ccs = stream;
        layer = l_layer;
        flag = 0;
    }
    void Ctrl()
    {
        if (flag) {
            ccLayer::active = layer;
            MakePacket();
        }
    }
}; /* size 0xC */
typedef char check_size_ccBufferReverce_sc[sizeof(ccBufferReverce_sc) == 0xC ? 1 : -1];

class ccBufferSampling_sc : public ccBufferSampling {
public:
    /* 0x38 */ ccStream* ccs;
    /* 0x3C */ ccLayer* layer;
    /* 0x40 */ int execTime;
    /* 0x44 */ int fadeTime;
    /* 0x48 */ int fadeAlpha1;
    /* 0x4C */ signed short fadeAlpha0;
    /* 0x4E */ unsigned char flag;

    ccBufferSampling_sc(ccStream* stream, ccLayer* l_layer)
    {
        ccs = stream;
        layer = l_layer;
        flag = 0;
        execTime = 0;
        fadeTime = 0;
        fadeAlpha0 = 0;
        fadeAlpha1 = 0;
    }
    void Ctrl()
    {
        int a;

        switch (flag) {
        case 1:
            MakePacket(layer);
            if (!(ccs->ctrl & 1)) {
                if (execTime) {
                    execTime--;
                    if (!execTime) {
                        flag = 2;
                    }
                }
            }
            break;
        case 2:
            if (!(ccs->ctrl & 1)) {
                fadeTime--;
                if (!fadeTime) {
                    flag = 0;
                    execTime = 0;
                    fadeTime = 0;
                    if (fadeAlpha0) {
                        flag = 1;
                    }
                }
            }
            a = fadeAlpha0 + ((fadeTime * fadeAlpha1) >> 12);
            if (a > 255) {
                a = 255;
            }
            if (a < 0) {
                a = 0;
            }
            color = (color & 0xFFFFFF) + (a << 24);
            MakePacket(layer);
            break;
        }
    }
    void Enable(float scale, float r, unsigned int abgr)
    {
        SetReflex(scale, r, abgr);
        flag = 1;
        execTime = 0;
        fadeTime = 0;
        fadeAlpha0 = 0;
        fadeAlpha1 = 0;
    }
    void FadeIn(int t)
    {
        fadeAlpha0 = 0;
        fadeAlpha1 = ((signed char)(color >> 24) << 12) / t;
        fadeTime = t;
    }
}; /* size 0x50 */
typedef char check_size_ccBufferSampling_sc[sizeof(ccBufferSampling_sc) == 0x50 ? 1 : -1];

class ccScFade_sc : public ccScFade {
public:
    /* 0x98 */ ccStream* ccs;
    /* 0x9C */ ccLayer* layer;
    /* 0xA0 */ unsigned char flag;
    /* 0xA4 */ int fdpn;

    ccScFade_sc(ccStream* stream, ccLayer* l_layer)
    {
        ccs = stream;
        layer = l_layer;
        flag = 0;
        fdpn = -1;
    }
    void Ctrl()
    {
        if (flag) {
            ccLayer::active = layer;
            SendPacket();
        }
    }
    void Clear()
    {
        if (fdpn != -1) {
            DeleteFade(fdpn);
            fdpn = -1;
        }
        flag = 0;
    }
    void Entry(int t, int c0, int c1)
    {
        Clear();
        flag = 1;
        fdpn = EntryFade(t ? t : 1, c0, c1, layer->view->x, layer->view->y, layer->view->w, layer->view->h);
    }
}; /* size 0xA8 */
typedef char check_size_ccScFade_sc[sizeof(ccScFade_sc) == 0xA8 ? 1 : -1];

class ccBufferShade_sc {
public:
    /* 0x00 */ ccBufferSampling bs[4];
    /* 0xE0 */ ccStream* ccs;
    /* 0xE4 */ ccLayer* layer;
    /* 0xE8 */ unsigned char flag;
    /* 0xEA */ signed short alpha;
    /* 0xEC */ signed short alphaFadeTime;
    /* 0xEE */ signed short alphaFadeEnd;
    /* 0xF0 */ int alphaFadeAdd;

    ccBufferShade_sc(ccStream* stream, ccLayer* l_layer)
    {
        ccs = stream;
        layer = l_layer;
        flag = 0;
        alphaFadeTime = 0;
    }
    void Enable()
    {
        float ofs = -0.0041f;
        int block = 2;
        int i;

        for (i = 0; i < 2; i++) {
            bs[i].SetShade(block, 1000.0f, ((4 - i) << 28) + 0x808080);
            bs[i].ox = ofs;
            bs[i].oy = ofs;
            bs[i].sx = 1.0f;
            bs[i].sy = 1.0f;
            ofs *= 2.0f;
            block *= 2;
        }
        flag = 2;
    }
    void Ctrl()
    {
        int i;

        if (alphaFadeTime) {
            alpha = alphaFadeEnd + ((alphaFadeAdd * alphaFadeTime) >> 16);
            for (i = flag - 1; i >= 0; i--) {
                bs[i].color = (alpha << 24) + (bs[i].color & 0xFFFFFF);
            }
            alphaFadeTime--;
        }
        for (i = flag - 1; i >= 0; i--) {
            bs[i].MakePacket(layer);
        }
    }
}; /* size 0xF8 */
typedef char check_size_ccBufferShade_sc[sizeof(ccBufferShade_sc) == 0xF8 ? 1 : -1];

class BossSkillNameTbl {
public:
    /* 0x00 */ char* ccsName;
    /* 0x04 */ char* texName;
    /* 0x08 */ int index;
}; /* size 0xC */

class BossSkillName {
public:
    /* 0x00 */ ccMask* mask;
    /* 0x04 */ ccLayer* layer;
    /* 0x08 */ signed short index;

    BossSkillName(const BossSkillNameTbl* tbl)
    {
        if (game && game->status != 2 && game->status != 7) {
            layer = new ccLayer(101, 0);
            mask = new ccMask(128, 0);
            mask->layer = layer;
            mask->SetTex(tbl->ccsName, tbl->texName, 1);
            index = tbl->index;
        }
        else {
            layer = 0;
            mask = 0;
        }
    }
    ~BossSkillName()
    {
        delete mask;
        delete layer;
    }
    void Ctrl()
    {
        if (mask) {
            mask->SendPacket();
            mask->transp = 1.0f;
            mask->SetTexPos(0, index * 20, 1);
            mask->SetDrawSize(256.0f, 20.0f);
            mask->SetTexelSize(256, 20);
            mask->SetPos(128.0f, 10.0f);
            mask->MakePacket(0, 1);
            mask->SendPacket();
        }
    }
}; /* size 0xC */

class ccStrEffectCtrl {
public:
    /* 0x00 */ ccStream* ccs;
    /* 0x04 */ ccLayer* layer;
    /* 0x08 */ ccRasterNoizeSDM_sc* rn;
    /* 0x0C */ ccScFade_sc* fd;
    /* 0x10 */ ccBufferSampling_sc* bs;
    /* 0x14 */ ccBufferReverce_sc* br;
    /* 0x18 */ ccBufferShade_sc* sd;
    /* 0x1C */ BossSkillName* bsn;

    ccStrEffectCtrl(ccStream* stream)
    {
        ccs = stream;
        layer = new ccLayer(100, ccs->defaultLayer->view);
        rn = new ccRasterNoizeSDM_sc(ccs, layer);
        fd = new ccScFade_sc(ccs, layer);
        bs = new ccBufferSampling_sc(ccs, layer);
        br = new ccBufferReverce_sc(ccs, layer);
        sd = new ccBufferShade_sc(ccs, layer);
        bsn = 0;
    }
    ~ccStrEffectCtrl()
    {
        delete bsn;
        delete sd;
        delete rn;
        delete fd;
        delete br;
        delete bs;
        delete layer;
    }
    void Ctrl()
    {
        bs->Ctrl();
        fd->Ctrl();
        rn->Ctrl();
        br->Ctrl();
        sd->Ctrl();
        if (bsn) {
            bsn->Ctrl();
        }
    }
}; /* size 0x20 */

class ccEventObjTbl {
public:
    /* 0x00 */ unsigned int eventNum;
    /* 0x04 */ char* name;
    /* 0x08 */ unsigned int type;
    /* 0x0C */ void* param;
}; /* size 0x10 */

class ccEventObj {
public:
    /* 0x00 */ ccStream* ccs;
    /* 0x04 */ ccCoord* coord;
    /* 0x08 */ const ccEventObjTbl* tbl;

    ccEventObj(ccStream* stream, const ccEventObjTbl* table)
    {
        ccCoord* c;

        ccs = stream;
        tbl = table;
        // Retail leaves the initial coordinate unspecified for a null name.
        if (tbl->name) {
            c = (ccCoord*)ccs->GetSubstAdrsF(tbl->name, 1);
        }
        coord = c;
    }
    ccCoord* SetObj(unsigned int eventNum);
}; /* size 0xC */

// Inferred inline API for scene-local object exclusion lists. The name is ours.
static inline void DisableSceneFog(ccStream* ccs, char** names)
{
    int i;
    ccObj* obj;

    for (i = 0; names[i][0]; i++) {
        obj = (ccObj*)ccs->GetSubstAdrsF(names[i], 0);
        if (obj) {
            obj->fogSW = 0;
        }
    }
}

class ccPartList {
public:
    /* 0x00 */ ccPartList* back;
    /* 0x04 */ ccPartList* next;

    ccPartList()
    {
        back = this;
        next = this;
    }

    ~ccPartList()
    {
        back->next = next;
        next->back = back;
    }
}; /* size 0x8 */

class ccStrPart : public ccPartList {
public:
    virtual ~ccStrPart();
    virtual int Ctrl();
}; /* size 0xC */
typedef char check_size_ccStrPart[sizeof(ccStrPart) == 0xC ? 1 : -1];

class ccPartCreate {
public:
    /* 0x00 */ ccPartList list;
    /* 0x08 */ int time;
    /* 0x0C */ int timeEnd;
    /* 0x10 */ int birthNum1;
    /* 0x14 */ int birthNum2;
    /* 0x18 */ int birthCnt1;
    /* 0x1C */ int birthCnt2;
    /* 0x20 */ int numCnt;
    /* 0x24 */ int NumCnt;
    /* 0x28 */ int maxNum;

    virtual ~ccPartCreate();
    virtual int Ctrl();
}; /* size 0x30 */
typedef char check_size_ccPartCreate[sizeof(ccPartCreate) == 0x30 ? 1 : -1];

class ccEffChunk : public ccChunkBasis {
public:
    /* 0x08 */ ccEffChunk* next;
    /* 0x0C */ ccChunkIndex* texIndex;
    /* 0x10 */ unsigned int succession;
    /* 0x14 */ ccChunkIndex* layerIndex;
    /* 0x18 */ unsigned short flag;
    /* 0x1A */ signed short zoffs;
    /* 0x1C */ unsigned short patNum;
    /* 0x1E */ unsigned char blendType;
    /* 0x20 */ float x0;
    /* 0x24 */ float y0;
    /* 0x28 */ float x1;
    /* 0x2C */ float y1;
    /* 0x30 */ unsigned int wh;
    /* 0x34 */ ccEffUVPat* pat;
}; /* size 0x38 */
typedef char check_size_ccEffChunk[sizeof(ccEffChunk) == 0x38 ? 1 : -1];

class ccStrPartGrp {
public:
    /* 0x00 */ ccPartList createrRoot;
    /* 0x08 */ ccPartList root;

    ~ccStrPartGrp()
    {
        ccPartList* pt;
        ccPartList* next;

        for (pt = createrRoot.next; pt != &createrRoot; pt = next) {
            next = pt->next;
            delete (ccPartCreate*)pt;
        }
        for (pt = root.next; pt != &root; pt = next) {
            next = pt->next;
            delete (ccStrPart*)pt;
        }
    }
    void Ctrl()
    {
        ccPartList* pt;
        ccPartList* next;

        for (pt = createrRoot.next; pt != &createrRoot; pt = next) {
            next = pt->next;
            if (((ccPartCreate*)pt)->Ctrl()) {
                delete (ccPartCreate*)pt;
            }
        }
        for (pt = root.next; pt != &root; pt = next) {
            next = pt->next;
            if (((ccStrPart*)pt)->Ctrl()) {
                delete (ccStrPart*)pt;
            }
        }
    }
}; /* size 0x10 */

class ccEffPartParam0580 {
public:
    /* 0x00 */ sceVu0FVECTOR spd;
    /* 0x10 */ sceVu0FVECTOR acl;
    /* 0x20 */ float xscale;
    /* 0x24 */ float yscale;
    /* 0x28 */ float xscaleSpd;
    /* 0x2C */ float yscaleSpd;
    /* 0x30 */ float tr;
    /* 0x34 */ float trSpd;
    /* 0x38 */ float offsetPosA;
    /* 0x3C */ float offsetPosR;
    /* 0x40 */ float offsetPosZ;
    /* 0x44 */ float offsetPosZ2;
    /* 0x48 */ int birthNum;
    /* 0x4C */ int birthNum2;
    /* 0x50 */ unsigned int color;
}; /* size 0x60 */
typedef char check_size_ccEffPartParam0580[sizeof(ccEffPartParam0580) == 0x60 ? 1 : -1];
class ccPartCreateParam {
public:
    /* 0x00 */ int birthNum1;
    /* 0x04 */ int birthNum2;
    /* 0x08 */ int timeEnd;
}; /* size 0xC */

class ccObjPartParam0580 {
public:
    /* 0x00 */ float xyspd;
    /* 0x04 */ float xyacl;
    /* 0x08 */ float zspd;
    /* 0x0C */ float zspd2;
    /* 0x10 */ float zacl;
    /* 0x14 */ float offsetPosR;
    /* 0x18 */ float yrot;
    /* 0x1C */ float yrot2;
    /* 0x20 */ float zrot;
    /* 0x24 */ float zrot2;
    /* 0x28 */ ccPartCreateParam create;
}; /* size 0x34 */
typedef char check_size_ccObjPartParam0580[sizeof(ccObjPartParam0580) == 0x34 ? 1 : -1];

class ccPartParam0580 {
public:
    /* 0x00 */ ccEffPartParam0580* param0;
    /* 0x04 */ ccObjPartParam0580* param1;
}; /* size 0x8 */

class ccObjPart0580 : public ccStrPart {
public:
    /* 0x10 */ ccObj obj;
    /* 0xC0 */ sceVu0FVECTOR pos;
    /* 0xD0 */ sceVu0FVECTOR spd;
    /* 0xE0 */ sceVu0FVECTOR acl;
    /* 0xF0 */ sceVu0FVECTOR rot;
    /* 0x100 */ sceVu0FVECTOR rotspd;
    /* 0x110 */ sceVu0FVECTOR scale;

    virtual ~ccObjPart0580();
    virtual int Ctrl();
}; /* size 0x120 */
typedef char check_size_ccObjPart0580[sizeof(ccObjPart0580) == 0x120 ? 1 : -1];

class ccEffPart0580 : public ccStrPart {
public:
    /* 0x10 */ ccEff eff;
    /* 0x80 */ sceVu0FVECTOR pos;
    /* 0x90 */ sceVu0FVECTOR spd;
    /* 0xA0 */ sceVu0FVECTOR acl;
    /* 0xB0 */ float xscale;
    /* 0xB4 */ float yscale;
    /* 0xB8 */ float xscaleSpd;
    /* 0xBC */ float yscaleSpd;
    /* 0xC0 */ float tr;
    /* 0xC4 */ float trSpd;
    /* 0xC8 */ signed short patNum;
    /* 0xCA */ signed short patNow;

    ccEffPart0580()
    {
        ClearVector(pos);
        ClearVector(spd);
        *(u_long128*)acl = 0;
        patNow = 0;
        patNum = 0;
        xscale = 1.0f;
        yscale = 1.0f;
        tr = 1.0f;
        xscaleSpd = 0.0f;
        yscaleSpd = 0.0f;
        trSpd = 0.0f;
    }
    static void Create(ccStrPartGrp* grp, ccEffChunk* chunk, ccCoord* coord, ccEffPartParam0580* param);
    virtual ~ccEffPart0580();
    virtual int Ctrl();
}; /* size 0xD0 */
typedef char check_size_ccEffPart0580[sizeof(ccEffPart0580) == 0xD0 ? 1 : -1];

class ccObjPartCreate0580 : public ccPartCreate {
public:
    /* 0x30 */ ccStrPartGrp* grp;
    /* 0x34 */ ccObjChunk** chunk;
    /* 0x38 */ ccCoord* coord;
    /* 0x3C */ ccObjPartParam0580* param;
    /* 0x40 */ ccObj* obj;

    static void Create(ccStrPartGrp* grp, ccObjChunk** chunk, ccCoord* coord, ccObjPartParam0580* param)
    {
        ccObjPartCreate0580* pt;

        pt = new ccObjPartCreate0580;
        pt->grp = grp;
        pt->chunk = chunk;
        pt->coord = coord;
        pt->param = param;
        pt->list.next = grp->createrRoot.next;
        pt->list.back = &grp->createrRoot;
        grp->createrRoot.next->back = &pt->list;
        grp->createrRoot.next = &pt->list;
        pt->time = 0;
        pt->birthCnt1 = 0;
        pt->birthCnt2 = 0;
        pt->birthNum1 = param->create.birthNum1;
        pt->birthNum2 = param->create.birthNum2;
        pt->timeEnd = param->create.timeEnd;
    }
    virtual ~ccObjPartCreate0580();
    virtual int Ctrl();
}; /* size 0x44 */
typedef char check_size_ccObjPartCreate0580[sizeof(ccObjPartCreate0580) == 0x44 ? 1 : -1];

#ifdef NON_MATCHING
static ccEffPartParam0580 p0580 = {
    { 0.0f, 0.0f, 12.0f, 0.0f }, { 0.0f, 0.0f, -0.01f, 0.0f }, 6.0f, 6.0f, 0.5f, 0.5f, 1.0f, -0.05f, 360.0f, 100.0f, 0.0f, 0.0f, 1, 1, 0x80606060
};
static ccEffPartParam0580 p0580_1 = {
    { 10.0f, 0.0f, 4.0f, 0.0f }, { 0.0f, 0.0f, -0.05f, 0.0f }, 2.0f, 2.0f, 0.1f, 0.1f, 1.0f, -0.05f, 360.0f, 70.0f, 0.0f, 0.0f, 3, 0, 0x80606060
};
static ccEffPartParam0580 p0580_2 = {
    { 0.0f, 0.0f, 25.0f, 0.0f }, { 0.0f, 0.0f, -0.01f, 0.0f }, 6.0f, 6.0f, 0.5f, 0.5f, 1.0f, -0.04f, 360.0f, 800.0f, 0.0f, -100.0f, 5, 0, 0x80606060
};
static ccEffPartParam0580 p0580_4 = {
    { 7.0f, -7.0f, 0.5f, 0.0f }, { 0.0f, 0.0f, 0.0f, 0.0f }, 2.0f, 1.0f, 0.1f, 0.1f, 1.0f, -0.01f, 360.0f, 300.0f, 0.0f, -100.0f, 20, 0, 0x40606060
};
static ccObjPartParam0580 p0580_3 = { 15.0f, -0.0f, 80.0f, 20.0f, -6.0f, 800.0f, 1.0f, 10.0f, 2.0f, 20.0f, { 12288, 8192, 1 } };
static ccPartParam0580 p0580_0 = { &p0580_2, &p0580_3 };
static float str0581Fog[2] = { 30000.0f, 50000.0f };

static const float charHeightTbl[18] = { 160.0f, 190.0f, 190.0f, 190.0f, 185.0f, 220.0f, 180.0f, 180.0f, 210.0f,
                                         190.0f, 150.0f, 170.0f, 170.0f, 175.0f, 170.0f, 165.0f, 160.0f, 210.0f };
static const BossSkillNameTbl bossSkillNameTbl[6] = {
    { "xeffect", "TEX_detadrain", 0 }, { "x01", "TEX_kbi_skl", 2 }, { "x02", "TEX_kbi_skl", 2 },
    { "x03", "TEX_kbi_skl", 2 },       { "x04", "TEX_kbi_skl", 2 }, { "x51", "TEX_gol_skl", 1 },
};
static const sceVu0FVECTOR hitRot0240[7] = {
    { 0.0f, 30.0f, 180.0f, 0.0f }, { 0.0f, 30.0f, 0.0f, 0.0f }, { 0.0f, 30.0f, 180.0f, 0.0f }, { 0.0f, 30.0f, 0.0f, 0.0f },
    { 0.0f, 30.0f, 180.0f, 0.0f }, { 0.0f, 30.0f, 0.0f, 0.0f }, { 0.0f, 30.0f, 180.0f, 0.0f },
};
static const sceVu0FVECTOR hitRot0250[1] = { { 0.0f, 0.0f, 0.0f, 0.0f } };
static const float rockScaleTbl[4] = { 0.2f, 0.4f, 1.0f, 1.0f };

static const ccEventObjTbl eventObjTbl_0580[104] = {
    { 0, "EXT_t0", 2, &p0580_0 },
    { 500, "OBJ_pas_center01", 2, &p0580_0 },
    { 501, "OBJ_pas_center02", 2, &p0580_0 },
    { 502, "OBJ_pas_center03", 2, &p0580_0 },
    { 503, "OBJ_pas_center05", 2, &p0580_0 },
    { 504, "OBJ_pas_center04", 2, &p0580_0 },
    { 505, "OBJ_pas_center26", 2, &p0580_0 },
    { 506, "OBJ_pas_center06", 2, &p0580_0 },
    { 507, "OBJ_pas_center07", 2, &p0580_0 },
    { 508, "OBJ_pas_center08", 2, &p0580_0 },
    { 509, "OBJ_pas_center09", 2, &p0580_0 },
    { 510, "OBJ_pas_center10", 2, &p0580_0 },
    { 511, "OBJ_pas_center11", 2, &p0580_0 },
    { 512, "OBJ_pas_center12", 2, &p0580_0 },
    { 513, "OBJ_pas_center13", 2, &p0580_0 },
    { 514, "OBJ_pas_center14", 2, &p0580_0 },
    { 515, "OBJ_pas_center15", 2, &p0580_0 },
    { 516, "OBJ_pas_center26", 2, &p0580_0 },
    { 517, "OBJ_pas_center06", 2, &p0580_0 },
    { 518, "OBJ_pas_center07", 2, &p0580_0 },
    { 519, "OBJ_pas_center08", 2, &p0580_0 },
    { 520, "OBJ_pas_center09", 2, &p0580_0 },
    { 521, "OBJ_pas_center10", 2, &p0580_0 },
    { 522, "OBJ_pas_center11", 2, &p0580_0 },
    { 523, "OBJ_pas_center12", 2, &p0580_0 },
    { 524, "OBJ_pas_center13", 2, &p0580_0 },
    { 525, "OBJ_pas_center14", 2, &p0580_0 },
    { 526, "OBJ_pas_center15", 2, &p0580_0 },
    { 527, "OBJ_pas_center16", 2, &p0580_0 },
    { 528, "OBJ_pas_center17", 2, &p0580_0 },
    { 529, "OBJ_pas_center18", 2, &p0580_0 },
    { 530, "OBJ_pas_center19", 2, &p0580_0 },
    { 531, "OBJ_pas_center20", 2, &p0580_0 },
    { 532, "OBJ_pas_center21", 2, &p0580_0 },
    { 533, "OBJ_pas_center27", 2, &p0580_0 },
    { 534, "OBJ_pas_center22", 2, &p0580_0 },
    { 535, "OBJ_pas_center23", 2, &p0580_0 },
    { 536, "OBJ_pas_center24", 2, &p0580_0 },
    { 537, "OBJ_pas_center25", 2, &p0580_0 },
    { 538, "OBJ_pas_center28", 2, &p0580_0 },
    { 539, "OBJ_pas_center30", 2, &p0580_0 },
    { 540, "OBJ_pas_center31", 2, &p0580_0 },
    { 541, "OBJ_pas_center32", 2, &p0580_0 },
    { 542, "OBJ_pas_center34", 2, &p0580_0 },
    { 543, "OBJ_pas_center35", 2, &p0580_0 },
    { 544, "OBJ_pas_center36", 2, &p0580_0 },
    { 545, "OBJ_pas_center37", 2, &p0580_0 },
    { 546, "OBJ_pas_center38", 2, &p0580_0 },
    { 547, "OBJ_pas_center39", 2, &p0580_0 },
    { 548, "OBJ_pas_center40", 2, &p0580_0 },
    { 549, "OBJ_pas_center41", 2, &p0580_0 },
    { 550, "OBJ_pas_center42", 2, &p0580_0 },
    { 551, "OBJ_pas_center43", 2, &p0580_0 },
    { 552, "OBJ_pas_center44", 2, &p0580_0 },
    { 553, "OBJ_pas_center45", 2, &p0580_0 },
    { 554, "OBJ_pas_center46", 2, &p0580_0 },
    { 555, "OBJ_pas_center47", 2, &p0580_0 },
    { 556, "OBJ_pas_center48", 2, &p0580_0 },
    { 557, "OBJ_pas_center49", 2, &p0580_0 },
    { 558, "OBJ_pas_center50", 2, &p0580_0 },
    { 559, "OBJ_pas_center51", 2, &p0580_0 },
    { 560, "EXT_ex0b_l06b", 2, &p0580_0 },
    { 561, "OBJ_pas_center53", 2, &p0580_0 },
    { 562, "EXT_ex0b_l04", 2, &p0580_0 },
    { 563, "OBJ_pas_center34", 2, &p0580_0 },
    { 564, "OBJ_pas_center35", 2, &p0580_0 },
    { 565, "OBJ_pas_center36", 2, &p0580_0 },
    { 566, "OBJ_pas_center37", 2, &p0580_0 },
    { 567, "OBJ_pas_center38", 2, &p0580_0 },
    { 568, "OBJ_pas_center39", 2, &p0580_0 },
    { 569, "OBJ_pas_center40", 2, &p0580_0 },
    { 570, "OBJ_pas_center41", 2, &p0580_0 },
    { 571, "OBJ_pas_center42", 2, &p0580_0 },
    { 572, "OBJ_pas_center43", 2, &p0580_0 },
    { 573, "OBJ_pas_center44", 2, &p0580_0 },
    { 574, "OBJ_pas_center45", 2, &p0580_0 },
    { 575, "OBJ_pas_center46", 2, &p0580_0 },
    { 576, "OBJ_pas_center47", 2, &p0580_0 },
    { 577, "OBJ_pas_center48", 2, &p0580_0 },
    { 578, "OBJ_pas_center49", 2, &p0580_0 },
    { 579, "OBJ_pas_center50", 2, &p0580_0 },
    { 580, "OBJ_pas_center51", 2, &p0580_0 },
    { 581, "EXT_ex0b_l06b", 2, &p0580_0 },
    { 582, "OBJ_pas_center01", 0, &p0580 },
    { 583, "EXT_ex0b_l03", 2, &p0580_0 },
    { 584, "EXT_ex0b_l04", 0, &p0580 },
    { 585, "EXT_ex0b_l02", 0, &p0580 },
    { 586, "EXT_ex0b_l01", 0, &p0580 },
    { 587, "OBJ_pas_center34", 2, &p0580_0 },
    { 588, "OBJ_pas_center35", 2, &p0580_0 },
    { 589, "OBJ_pas_center36", 2, &p0580_0 },
    { 590, "OBJ_pas_center37", 2, &p0580_0 },
    { 591, "OBJ_pas_center38", 2, &p0580_0 },
    { 592, "OBJ_pas_center39", 2, &p0580_0 },
    { 593, "OBJ_pas_center40", 2, &p0580_0 },
    { 594, "OBJ_pas_center41", 2, &p0580_0 },
    { 595, "OBJ_pas_center42", 2, &p0580_0 },
    { 596, "OBJ_pas_center43", 2, &p0580_0 },
    { 597, "OBJ_pas_center44", 2, &p0580_0 },
    { 598, "OBJ_pas_center45", 2, &p0580_0 },
    { 599, "OBJ_pas_center46", 2, &p0580_0 },
    { 600, "OBJ_pas_center47", 2, &p0580_0 },
    { 601, "OBJ_eda_center01", 2, &p0580_0 },
    { 100000, 0, 0, 0 },
};

static const sceVu0FVECTOR hitRot0301[1] = { { 0.0f, 30.0f, 180.0f, 0.0f } };

static const sceVu0FVECTOR hitRot0120a[3] = {
    { 0.0f, 30.0f, 180.0f, 0.0f },
    { 0.0f, 30.0f, 0.0f, 0.0f },
    { 0.0f, 30.0f, 180.0f, 0.0f },
};

static const ccEventObjTbl eventObjTbl_0581[6] = {
    { 0, "EXT_t0", 2, &p0580_0 },   { 602, "EXT_t0", 0, &p0580_1 },       { 603, "EXT_t0", 0, &p0580_1 },
    { 604, "EXT_t0", 0, &p0580_1 }, { 607, "OBJ_marker01", 0, &p0580_4 }, { 100000, 0, 0, 0 },
};

#endif

class demoFuncTbl {
public:
    /* 0x00 */ char* ccsName;
    /* 0x04 */ void (*func)(ccTscb*);
}; /* size 0x8 */

static void Func_str7100(ccTscb* tscb);
static void Func_str8000(ccTscb* tscb);
static void Func_str8800(ccTscb* tscb);
static void Func_str0001(ccTscb* tscb);
static void Func_str0090(ccTscb* tscb);
static void Func_str0110(ccTscb* tscb);
static void Func_str0120(ccTscb* tscb);
static void Func_str0130(ccTscb* tscb);
static void Func_str0150(ccTscb* tscb);
static void Func_str0240(ccTscb* tscb);
static void Func_str0250(ccTscb* tscb);
static void Func_str0300(ccTscb* tscb);
static void Func_str0301(ccTscb* tscb);
static void Func_str0305(ccTscb* tscb);
static void Func_str0350(ccTscb* tscb);
static void Func_str0570(ccTscb* tscb);
static void Func_str0580(ccTscb* tscb);
static void Func_str0581(ccTscb* tscb);
static void Func_str0610(ccTscb* tscb);
static void Func_str9001(ccTscb* tscb);
static void Func_str9000(ccTscb* tscb);

#ifdef NON_MATCHING
static const demoFuncTbl StreamDemoFuncTbl[23] = {
    { "str7100", Func_str7100 },
    { "str8000", Func_str8000 },
    { "str8800", Func_str8800 },
    { "str0001", Func_str0001 },
    { "str0090", Func_str0090 },
    { "str0110", Func_str0110 },
    { "str0120", Func_str0120 },
    { "str0130", Func_str0130 },
    { "str0150", Func_str0150 },
    { "str0240", Func_str0240 },
    { "str0250", Func_str0250 },
    { "str0300", Func_str0300 },
    { "str0301", Func_str0301 },
    { "str0305", Func_str0305 },
    { "str0350", Func_str0350 },
    { "str0570", Func_str0570 },
    { "str0580", Func_str0580 },
    { "str0581", Func_str0581 },
    { "str0610", Func_str0610 },
    { "str9101", Func_str9001 },
    { "str9104", Func_str9000 },
    { "str9102", Func_str8000 },
    { "", 0 },
};

#endif

ccLayer* strEffLayer;
extern int strEffectStopFlag;
extern int eventMsg;
static sceVu0FVECTOR vecWork[8];
static int vecWorkCnt;
static ccTscb* eventExTscb;
static ccTscb* eventExTscb2;
static ccAnmNote eventExNoteTbl[8];
static unsigned int eventExNoteParamTbl[8];
static unsigned int eventExNum;

INCLUDE_RODATA("asm/main/nonmatchings/source/strdemo", charHeightTbl);
INCLUDE_RODATA("asm/main/nonmatchings/source/strdemo", lit1876);
INCLUDE_RODATA("asm/main/nonmatchings/source/strdemo", lit1877);
INCLUDE_RODATA("asm/main/nonmatchings/source/strdemo", lit1878);
INCLUDE_RODATA("asm/main/nonmatchings/source/strdemo", lit1879);
INCLUDE_RODATA("asm/main/nonmatchings/source/strdemo", lit1880);
INCLUDE_RODATA("asm/main/nonmatchings/source/strdemo", lit1881_34E1D0);
INCLUDE_RODATA("asm/main/nonmatchings/source/strdemo", lit1882_34E1D8);
INCLUDE_RODATA("asm/main/nonmatchings/source/strdemo", lit1883_34E1E0);
INCLUDE_RODATA("asm/main/nonmatchings/source/strdemo", lit1884_34E1E8);
INCLUDE_RODATA("asm/main/nonmatchings/source/strdemo", bossSkillNameTbl);
INCLUDE_RODATA("asm/main/nonmatchings/source/strdemo", lit2153);
INCLUDE_RODATA("asm/main/nonmatchings/source/strdemo", lit2448_34E250);
INCLUDE_RODATA("asm/main/nonmatchings/source/strdemo", lit2730);
INCLUDE_RODATA("asm/main/nonmatchings/source/strdemo", lit2832_34E2B0);
INCLUDE_RODATA("asm/main/nonmatchings/source/strdemo", lit3383);
INCLUDE_RODATA("asm/main/nonmatchings/source/strdemo", lit3874);
INCLUDE_RODATA("asm/main/nonmatchings/source/strdemo", lit3885);
INCLUDE_RODATA("asm/main/nonmatchings/source/strdemo", lit3886);
INCLUDE_RODATA("asm/main/nonmatchings/source/strdemo", lit3887);
INCLUDE_RODATA("asm/main/nonmatchings/source/strdemo", lit3888);
INCLUDE_RODATA("asm/main/nonmatchings/source/strdemo", fogt$3889);
INCLUDE_RODATA("asm/main/nonmatchings/source/strdemo", lit4159);
INCLUDE_RODATA("asm/main/nonmatchings/source/strdemo", lit4160);
INCLUDE_RODATA("asm/main/nonmatchings/source/strdemo", lit4177);
INCLUDE_RODATA("asm/main/nonmatchings/source/strdemo", lit4704);
INCLUDE_RODATA("asm/main/nonmatchings/source/strdemo", hitRot0240);
INCLUDE_RODATA("asm/main/nonmatchings/source/strdemo", lit4953);
INCLUDE_RODATA("asm/main/nonmatchings/source/strdemo", hitRot0250);
INCLUDE_RODATA("asm/main/nonmatchings/source/strdemo", lit5614);
INCLUDE_RODATA("asm/main/nonmatchings/source/strdemo", rockScaleTbl);
INCLUDE_RODATA("asm/main/nonmatchings/source/strdemo", lit5820);
INCLUDE_RODATA("asm/main/nonmatchings/source/strdemo", lit5821);
INCLUDE_RODATA("asm/main/nonmatchings/source/strdemo", lit5822);
INCLUDE_RODATA("asm/main/nonmatchings/source/strdemo", lit5823);
INCLUDE_RODATA("asm/main/nonmatchings/source/strdemo", lit5824);
INCLUDE_RODATA("asm/main/nonmatchings/source/strdemo", lit5825);
INCLUDE_RODATA("asm/main/nonmatchings/source/strdemo", lit5826);
INCLUDE_RODATA("asm/main/nonmatchings/source/strdemo", lit5827);
INCLUDE_RODATA("asm/main/nonmatchings/source/strdemo", lit5828);
INCLUDE_RODATA("asm/main/nonmatchings/source/strdemo", lit5829);
INCLUDE_RODATA("asm/main/nonmatchings/source/strdemo", lit5830);
INCLUDE_RODATA("asm/main/nonmatchings/source/strdemo", lit5831);
INCLUDE_RODATA("asm/main/nonmatchings/source/strdemo", lit5832);
INCLUDE_RODATA("asm/main/nonmatchings/source/strdemo", lit5833);
INCLUDE_RODATA("asm/main/nonmatchings/source/strdemo", lit5834);
INCLUDE_RODATA("asm/main/nonmatchings/source/strdemo", lit5835);
INCLUDE_RODATA("asm/main/nonmatchings/source/strdemo", lit5836);
INCLUDE_RODATA("asm/main/nonmatchings/source/strdemo", lit5837);
INCLUDE_RODATA("asm/main/nonmatchings/source/strdemo", lit5838);
INCLUDE_RODATA("asm/main/nonmatchings/source/strdemo", lit5839);
INCLUDE_RODATA("asm/main/nonmatchings/source/strdemo", lit5840);
INCLUDE_RODATA("asm/main/nonmatchings/source/strdemo", lit5841);
INCLUDE_RODATA("asm/main/nonmatchings/source/strdemo", lit5842);
INCLUDE_RODATA("asm/main/nonmatchings/source/strdemo", lit5843);
INCLUDE_RODATA("asm/main/nonmatchings/source/strdemo", lit5844);
INCLUDE_RODATA("asm/main/nonmatchings/source/strdemo", lit5845);
INCLUDE_RODATA("asm/main/nonmatchings/source/strdemo", lit5846);
INCLUDE_RODATA("asm/main/nonmatchings/source/strdemo", lit5847);
INCLUDE_RODATA("asm/main/nonmatchings/source/strdemo", lit5848);
INCLUDE_RODATA("asm/main/nonmatchings/source/strdemo", lit5849);
INCLUDE_RODATA("asm/main/nonmatchings/source/strdemo", lit5850);
INCLUDE_RODATA("asm/main/nonmatchings/source/strdemo", lit5851);
INCLUDE_RODATA("asm/main/nonmatchings/source/strdemo", lit5852);
INCLUDE_RODATA("asm/main/nonmatchings/source/strdemo", lit5853);
INCLUDE_RODATA("asm/main/nonmatchings/source/strdemo", lit5854);
INCLUDE_RODATA("asm/main/nonmatchings/source/strdemo", lit5855);
INCLUDE_RODATA("asm/main/nonmatchings/source/strdemo", lit5856);
INCLUDE_RODATA("asm/main/nonmatchings/source/strdemo", lit5857);
INCLUDE_RODATA("asm/main/nonmatchings/source/strdemo", lit5858);
INCLUDE_RODATA("asm/main/nonmatchings/source/strdemo", lit5859);
INCLUDE_RODATA("asm/main/nonmatchings/source/strdemo", lit5860);
INCLUDE_RODATA("asm/main/nonmatchings/source/strdemo", lit5861);
INCLUDE_RODATA("asm/main/nonmatchings/source/strdemo", lit5862);
INCLUDE_RODATA("asm/main/nonmatchings/source/strdemo", lit5863);
INCLUDE_RODATA("asm/main/nonmatchings/source/strdemo", lit5864);
INCLUDE_RODATA("asm/main/nonmatchings/source/strdemo", lit5865);
INCLUDE_RODATA("asm/main/nonmatchings/source/strdemo", lit5866);
INCLUDE_RODATA("asm/main/nonmatchings/source/strdemo", lit5867);
INCLUDE_RODATA("asm/main/nonmatchings/source/strdemo", lit5868);
INCLUDE_RODATA("asm/main/nonmatchings/source/strdemo", lit5869);
INCLUDE_RODATA("asm/main/nonmatchings/source/strdemo", lit5870);
INCLUDE_RODATA("asm/main/nonmatchings/source/strdemo", lit5871);
INCLUDE_RODATA("asm/main/nonmatchings/source/strdemo", lit5872);
INCLUDE_RODATA("asm/main/nonmatchings/source/strdemo", lit5873);
INCLUDE_RODATA("asm/main/nonmatchings/source/strdemo", lit5874);
INCLUDE_RODATA("asm/main/nonmatchings/source/strdemo", lit5875);
INCLUDE_RODATA("asm/main/nonmatchings/source/strdemo", lit5876);
INCLUDE_RODATA("asm/main/nonmatchings/source/strdemo", eventObjTbl_0580);
INCLUDE_RODATA("asm/main/nonmatchings/source/strdemo", lit5877);
INCLUDE_RODATA("asm/main/nonmatchings/source/strdemo", eventObjTbl_0581);
INCLUDE_RODATA("asm/main/nonmatchings/source/strdemo", lit6704);
INCLUDE_RODATA("asm/main/nonmatchings/source/strdemo", lit6705);
INCLUDE_RODATA("asm/main/nonmatchings/source/strdemo", lit6706);
INCLUDE_RODATA("asm/main/nonmatchings/source/strdemo", lit6707);
INCLUDE_RODATA("asm/main/nonmatchings/source/strdemo", lit6739);
INCLUDE_RODATA("asm/main/nonmatchings/source/strdemo", lit6740);
INCLUDE_RODATA("asm/main/nonmatchings/source/strdemo", lit6741);
INCLUDE_RODATA("asm/main/nonmatchings/source/strdemo", lit7164);
INCLUDE_RODATA("asm/main/nonmatchings/source/strdemo", hitRot0301);
INCLUDE_RODATA("asm/main/nonmatchings/source/strdemo", hitRot0120a);
INCLUDE_RODATA("asm/main/nonmatchings/source/strdemo", lit8680);
INCLUDE_RODATA("asm/main/nonmatchings/source/strdemo", lit10113);
INCLUDE_RODATA("asm/main/nonmatchings/source/strdemo", lit10114);
INCLUDE_RODATA("asm/main/nonmatchings/source/strdemo", lit10115);
INCLUDE_RODATA("asm/main/nonmatchings/source/strdemo", lit10116);
INCLUDE_RODATA("asm/main/nonmatchings/source/strdemo", lit10117);
INCLUDE_RODATA("asm/main/nonmatchings/source/strdemo", lit10118);
INCLUDE_RODATA("asm/main/nonmatchings/source/strdemo", lit10119);
INCLUDE_RODATA("asm/main/nonmatchings/source/strdemo", lit10120);
INCLUDE_RODATA("asm/main/nonmatchings/source/strdemo", lit10121);
INCLUDE_RODATA("asm/main/nonmatchings/source/strdemo", lit10122);
INCLUDE_RODATA("asm/main/nonmatchings/source/strdemo", lit10123);
INCLUDE_RODATA("asm/main/nonmatchings/source/strdemo", lit10124);
INCLUDE_RODATA("asm/main/nonmatchings/source/strdemo", lit10125);
INCLUDE_RODATA("asm/main/nonmatchings/source/strdemo", lit10126);
INCLUDE_RODATA("asm/main/nonmatchings/source/strdemo", lit10127);
INCLUDE_RODATA("asm/main/nonmatchings/source/strdemo", lit10128);
INCLUDE_RODATA("asm/main/nonmatchings/source/strdemo", lit10129);
INCLUDE_RODATA("asm/main/nonmatchings/source/strdemo", lit10130);
INCLUDE_RODATA("asm/main/nonmatchings/source/strdemo", lit10131);
INCLUDE_RODATA("asm/main/nonmatchings/source/strdemo", lit10132);
INCLUDE_RODATA("asm/main/nonmatchings/source/strdemo", lit10133);
INCLUDE_RODATA("asm/main/nonmatchings/source/strdemo", lit10134);
INCLUDE_RODATA("asm/main/nonmatchings/source/strdemo", StreamDemoFuncTbl);

void ccSndStreamSE(ccAnmNote* anmNote);

class ccEffect;
ccEffect* effHitMarkStr(float* pos, float* rot, ccLayer* layerPtr);
ccEffect* effTransferStr(float* pos, float offZ, ccLayer* layerPtr);

// Inferred lookup API accepting the optional stream suffix. The name is ours.
static inline ccStream* GetSceneStream(const char* name)
{
    ccStream* stream;
    char ccsName[32];
    int len;

    stream = ccStream::GetCCSAdrsNE(name);
    if (!stream) {
        len = strlen(name);
        strcpy(ccsName, name);
        ccsName[len] = 'p';
        ccsName[len + 1] = 0;
        stream = ccStream::GetCCSAdrs(ccsName);
    }
    return stream;
}

// Inferred inline API for stream-note hit effects. The name is ours.
static inline void EmitSceneHit(ccAnmNote* note, const float* angles)
{
    sceVu0FVECTOR rot;
    ccLayer* layer;

    layer = strEffLayer;
    if (layer) {
        rot[0] = (3.1415927f * angles[0]) / 180.0f;
        rot[1] = (3.1415927f * angles[1]) / 180.0f;
        rot[2] = (3.1415927f * angles[2]) / 180.0f;
        note->coord->UpdateLWMatrix();
        sceVu0CopyVector(vecWork[vecWorkCnt], note->coord->lwMatrix[3]);
        effHitMarkStr(vecWork[vecWorkCnt], rot, layer);
        vecWorkCnt++;
        if (vecWorkCnt >= 8) {
            vecWorkCnt = 0;
        }
    }
}

// Inferred inline API for transfer notes. The name is ours.
static inline void EmitSceneTransfer(ccAnmNote* note, float offZ)
{
    ccLayer* layer;

    layer = strEffLayer;
    if (layer) {
        note->coord->UpdateLWMatrix();
        sceVu0CopyVector(vecWork[vecWorkCnt], note->coord->lwMatrix[3]);
        effTransferStr(vecWork[vecWorkCnt], offZ, layer);
        vecWorkCnt++;
        if (vecWorkCnt >= 8) {
            vecWorkCnt = 0;
        }
    }
}

#ifdef NON_MATCHING
ccCoord* ccEventObj::SetObj(unsigned int eventNum)
{
    const ccEventObjTbl* l_tbl;
    ccCoord* c;

    l_tbl = tbl;
    if (l_tbl->eventNum < eventNum) {
        do {
            l_tbl++;
            if (eventNum == l_tbl->eventNum) {
                goto found;
            }
        } while (eventNum < l_tbl->eventNum);
    }
    else if (eventNum < l_tbl->eventNum) {
        do {
            l_tbl--;
            if (eventNum == l_tbl->eventNum) {
                goto found;
            }
        } while (l_tbl->eventNum < eventNum);
    }
    return 0;

found:
    // Retail leaves the coordinate value uninitialized when the name is null.
    if (l_tbl->name) {
        c = (ccCoord*)ccs->GetSubstAdrsF(l_tbl->name, 1);
    }
    coord = c;
    tbl = l_tbl;
    return coord;
}
#else
INCLUDE_ASM("asm/main/nonmatchings/source/strdemo", SetObj__10ccEventObjFUi);
#endif

ccStrPart::~ccStrPart()
{
}

ccPartCreate::~ccPartCreate()
{
}

int ccStrPart::Ctrl()
{
    return 1;
}

int ccPartCreate::Ctrl()
{
    return 1;
}

static void ccSetStreamDemoNote(ccAnmNote* anmNote)
{
    switch (anmNote->event) {
    case 0x8010:
        if (eventExTscb && eventExNum < 8) {
            eventExNoteTbl[eventExNum] = *anmNote;
            eventExNoteParamTbl[eventExNum] = anmNote->param;
            eventExNum++;
        }
        break;
    case 0x8011:
        eventMsg = -1;
        break;
    case 0x8001:
        eventMsg = anmNote->param;
        break;
    }
    ccSndStreamSE(anmNote);
}

int ccGetStreamDemoMsg()
{
    int value;

    value = eventMsg;
    eventMsg = -2;
    return value;
}

#ifdef NON_MATCHING
static void Func_str8000(ccTscb* tscb)
{
    ccStream* ccs;
    ccStrEffectCtrl* ectrl;
    ccRasterNoizeSDM_sc* rn;
    ccScFade_sc* fd;
    ccBufferSampling_sc* bs;
    ccBufferReverce_sc* br;
    ccAnmNote* eventExNote;
    unsigned int eventExNoteParam;
    unsigned int tim;

    ccs = (ccStream*)tscb->param[0];
    ectrl = new ccStrEffectCtrl(ccs);
    rn = ectrl->rn;
    fd = ectrl->fd;
    bs = ectrl->bs;
    br = ectrl->br;
    while (!tscb->param[1]) {
        for (;;) {
            if (eventExNum) {
                eventExNum--;
                eventExNoteParam = eventExNoteParamTbl[eventExNum];
                eventExNote = &eventExNoteTbl[eventExNum];
            }
            else {
                eventExNoteParam = 0;
                eventExNote = 0;
            }
            if (!eventExNote) {
                break;
            }
            if (eventExNoteParam != 999) {
                if (eventExNoteParam != 55) {
                    switch (eventExNoteParam % 10) {
                    case 1:
                        rn->Enable();
                        break;
                    case 2:
                        rn->flag = 0;
                        break;
                    case 3:
                        br->flag = 1;
                        break;
                    case 4:
                        br->flag = 0;
                        break;
                    case 5:
                        bs->Enable(1.015f, 0.0f, 0x50808080);
                        break;
                    case 6:
                        bs->flag = 0;
                        bs->execTime = 0;
                        bs->fadeTime = 0;
                        break;
                    case 7:
                        fd->Entry(1, 0xFFFFFF, 0x80FFFFFF);
                        break;
                    case 8:
                        fd->Entry(1, 0x80FFFFFF, 0xFFFFFF);
                        break;
                    }
                }
                else {
                    bs->Enable(1.125f, 0.0f, 0x48808080);
                }
            }
            else {
                tim = ccs->frameEnd - ccs->frameNow;
                fd->Entry(tim, 0xFFFFFF, 0x80FFFFFF);
            }
        }
        ectrl->Ctrl();
        tscb->Breath(1);
    }
    tscb->Breath(1);
    delete ectrl;
    ccDeleteThread(tscb);
    for (;;) {
        tscb->Breath(1);
    }
}
#else
INCLUDE_ASM("asm/main/nonmatchings/source/strdemo", Func_str8000__FP6ccTscb);
#endif

#ifdef NON_MATCHING
static void Func_str8800(ccTscb* tscb)
{
    ccStream* ccs;
    ccStrEffectCtrl* ectrl;
    ccRasterNoizeSDM_sc* rn;
    ccScFade_sc* fd;
    ccBufferSampling_sc* bs;
    ccBufferReverce_sc* br;
    ccAnmNote* eventExNote;
    unsigned int eventExNoteParam;
    unsigned int tim;

    ccs = (ccStream*)tscb->param[0];
    ectrl = new ccStrEffectCtrl(ccs);
    rn = ectrl->rn;
    fd = ectrl->fd;
    bs = ectrl->bs;
    br = ectrl->br;
    while (!tscb->param[1]) {
        for (;;) {
            if (eventExNum) {
                eventExNum--;
                eventExNoteParam = eventExNoteParamTbl[eventExNum];
                eventExNote = &eventExNoteTbl[eventExNum];
            }
            else {
                eventExNoteParam = 0;
                eventExNote = 0;
            }
            if (!eventExNote) {
                break;
            }
            if (eventExNoteParam != 999) {
                switch (eventExNoteParam % 10) {
                case 1:
                    rn->Enable();
                    break;
                case 2:
                    rn->flag = 0;
                    break;
                case 3:
                    br->flag = 1;
                    break;
                case 4:
                    br->flag = 0;
                    break;
                case 5:
                    bs->Enable(1.005f, 0.0f, 0x60808080);
                    break;
                case 6:
                    bs->flag = 0;
                    bs->execTime = 0;
                    bs->fadeTime = 0;
                    break;
                case 7:
                    fd->Entry(1, 0xFFFFFF, 0x80FFFFFF);
                    break;
                case 8:
                    fd->Entry(1, 0x80FFFFFF, 0xFFFFFF);
                    break;
                }
            }
            else {
                tim = ccs->frameEnd - ccs->frameNow;
                fd->Entry(tim, 0xFFFFFF, 0x80FFFFFF);
            }
        }
        ectrl->Ctrl();
        tscb->Breath(1);
    }
    tscb->Breath(1);
    delete ectrl;
    ccDeleteThread(tscb);
    for (;;) {
        tscb->Breath(1);
    }
}
#else
INCLUDE_ASM("asm/main/nonmatchings/source/strdemo", Func_str8800__FP6ccTscb);
#endif

#ifdef NON_MATCHING
static void Func_str9001sub(unsigned int eventExNoteParam, ccStrEffectCtrl* ectrl, ccStream* ccs)
{
    unsigned int tim;

    if (eventExNoteParam != 999) {
        switch (eventExNoteParam % 10) {
        case 0:
            break;
        case 1:
            ectrl->rn->Enable();
            break;
        case 2:
            ectrl->rn->flag = 0;
            break;
        case 3:
            ectrl->br->flag = 1;
            break;
        case 4:
            ectrl->br->flag = 0;
            break;
        case 5:
            ectrl->bs->Enable(1.0f, 0.0f, 0x48808080);
            ectrl->bs->FadeIn(60);
            break;
        case 6:
            ectrl->bs->flag = 2;
            break;
        case 7:
            ectrl->fd->Entry(1, 0xFFFFFF, 0x80FFFFFF);
            break;
        case 8:
            ectrl->fd->Entry(1, 0x80FFFFFF, 0xFFFFFF);
            break;
        }
    }
    else {
        tim = ccs->frameEnd - ccs->frameNow;
        ectrl->fd->Entry(tim, 0xFFFFFF, 0x80FFFFFF);
    }
}
#else
INCLUDE_ASM("asm/main/nonmatchings/source/strdemo", Func_str9001sub__FUiP15ccStrEffectCtrlP8ccStream);
#endif

#ifdef NON_MATCHING
static void Func_str9001(ccTscb* tscb)
{
    ccStream* ccs;
    ccStrEffectCtrl* ectrl;
    ccRasterNoizeSDM_sc* rn;
    ccScFade_sc* fd;
    ccBufferSampling_sc* bs;
    ccBufferReverce_sc* br;
    ccAnmNote* eventExNote;
    unsigned int eventExNoteParam;

    ccs = (ccStream*)tscb->param[0];
    ectrl = new ccStrEffectCtrl(ccs);
    while (!tscb->param[1]) {
        for (;;) {
            if (eventExNum) {
                eventExNum--;
                eventExNoteParam = eventExNoteParamTbl[eventExNum];
                eventExNote = &eventExNoteTbl[eventExNum];
            }
            else {
                eventExNoteParam = 0;
                eventExNote = 0;
            }
            if (!eventExNote) {
                break;
            }
            Func_str9001sub(eventExNoteParam, ectrl, ccs);
        }
        ectrl->Ctrl();
        tscb->Breath(1);
    }
    tscb->Breath(1);
    delete ectrl;
    ccDeleteThread(tscb);
    for (;;) {
        tscb->Breath(1);
    }
}
#else
INCLUDE_ASM("asm/main/nonmatchings/source/strdemo", Func_str9001__FP6ccTscb);
#endif

#ifdef NON_MATCHING
static void Func_str9000(ccTscb* tscb)
{
    ccStream* ccs;
    ccView* view;
    ccStrEffectCtrl* ectrl;
    ccRasterNoizeSDM_sc* rn;
    ccScFade_sc* fd;
    ccBufferSampling_sc* bs;
    ccBufferReverce_sc* br;
    ccAnmNote* eventExNote;
    unsigned int eventExNoteParam;
    unsigned int tim;

    ccs = (ccStream*)tscb->param[0];
    view = ccs->defaultLayer->view;
    view->SetFrame(0.0f, 30.0f, 512.0f, 324.0f, 256.0f, 162.0f, 1.0f, 0.84375f);
    ccs->drawEnv->SetFog(1500.0f, 12000.0f, 0.0f, 70.0f, 0x1E1E1E);
    ectrl = new ccStrEffectCtrl(ccs);
    rn = ectrl->rn;
    fd = ectrl->fd;
    bs = ectrl->bs;
    br = ectrl->br;
    ectrl->bsn = new BossSkillName(&bossSkillNameTbl[0]);
    while (!tscb->param[1]) {
        for (;;) {
            if (eventExNum) {
                eventExNum--;
                eventExNoteParam = eventExNoteParamTbl[eventExNum];
                eventExNote = &eventExNoteTbl[eventExNum];
            }
            else {
                eventExNoteParam = 0;
                eventExNote = 0;
            }
            if (!eventExNote) {
                break;
            }
            switch (eventExNoteParam) {
            default:
                switch (eventExNoteParam % 10) {
                case 1:
                    rn->Enable();
                    break;
                case 2:
                    rn->flag = 0;
                    break;
                case 3:
                    br->flag = 1;
                    break;
                case 4:
                    br->flag = 0;
                    break;
                case 5:
                    bs->Enable(1.01f, 0.0f, 0x50808080);
                    bs->FadeIn(15);
                    break;
                case 6:
                    bs->flag = 2;
                    break;
                case 7:
                    fd->Entry(1, 0xFFFFFF, 0x80FFFFFF);
                    break;
                case 8:
                    fd->Entry(1, 0x80FFFFFF, 0xFFFFFF);
                    break;
                }
                break;
            case 989:
                fd->Entry(4, 0xFFFFFF, 0x80FFFFFF);
                break;
            case 910:
                fd->Entry(12, 0x80FFFFFF, 0xFFFFFF);
                break;
            case 999:
                tim = ccs->frameEnd - ccs->frameNow;
                fd->Entry(tim, 0xFFFFFF, 0x80FFFFFF);
                break;
            }
        }
        ectrl->Ctrl();
        tscb->Breath(1);
    }
    tscb->Breath(1);
    view->SetFrame(0.0f, 0.0f, 512.0f, 384.0f, 256.0f, 192.0f, 1.0f, 1.0f);
    delete ectrl;
    ccDeleteThread(tscb);
    for (;;) {
        tscb->Breath(1);
    }
}
#else
INCLUDE_ASM("asm/main/nonmatchings/source/strdemo", Func_str9000__FP6ccTscb);
#endif

#ifdef NON_MATCHING
static void Func_str7100(ccTscb* tscb)
{
    ccStream* ccs;
    int ccsnum;
    ccStrEffectCtrl* ectrl;
    ccRasterNoizeSDM_sc* rn;
    ccScFade_sc* fd;
    ccBufferSampling_sc* bs;
    ccBufferReverce_sc* br;
    ccAnmNote* eventExNote;
    unsigned int eventExNoteParam;

    ccs = (ccStream*)tscb->param[0];
    ccsnum = ccs->ccsName[4] - '0';
    ectrl = new ccStrEffectCtrl(ccs);
    rn = ectrl->rn;
    bs = ectrl->bs;
    br = ectrl->br;
    while (!tscb->param[1]) {
        for (;;) {
            if (eventExNum) {
                eventExNum--;
                eventExNoteParam = eventExNoteParamTbl[eventExNum];
                eventExNote = &eventExNoteTbl[eventExNum];
            }
            else {
                eventExNoteParam = 0;
                eventExNote = 0;
            }
            if (!eventExNote) {
                break;
            }
            switch (eventExNoteParam % 10) {
            case 5:
                // Retail uses the same blur parameters in both branches.
                if (ccsnum == 2) {
                    bs->Enable(1.015f, 0.0f, 0x50808080);
                }
                else {
                    bs->Enable(1.015f, 0.0f, 0x50808080);
                }
                break;
            case 6:
                bs->flag = 0;
                bs->execTime = 0;
                bs->fadeTime = 0;
                break;
            case 3:
                br->flag = 1;
                break;
            case 4:
                br->flag = 0;
                break;
            case 1:
                rn->Enable();
                break;
            case 2:
                rn->flag = 0;
                break;
            }
        }
        ectrl->Ctrl();
        tscb->Breath(1);
    }
    tscb->Breath(1);
    delete ectrl;
    ccDeleteThread(tscb);
    for (;;) {
        tscb->Breath(1);
    }
}
#else
INCLUDE_ASM("asm/main/nonmatchings/source/strdemo", Func_str7100__FP6ccTscb);
#endif

#ifdef NON_MATCHING
static void Func_str0001(ccTscb* tscb)
{
    static char* fogOffObj[5] = { "OBJ_se1_6bac1", "OBJ_se1_6clo1_1", "OBJ_se1_6clo1_2", "OBJ_se1_6moo1", "" };
    static const float fogt[2] = { 7500.0f, 20000.0f };
    ccStream* ccs;
    ccObj* obj;
    ccStrEffectCtrl* ectrl;
    ccRasterNoizeSDM_sc* rn;
    ccScFade_sc* fd;
    ccBufferSampling_sc* bs;
    ccBufferReverce_sc* br;
    ccAnmNote* eventExNote;
    unsigned int eventExNoteParam;
    unsigned int tim;

    ccs = (ccStream*)tscb->param[0];
    obj = (ccObj*)ccs->GetSubstAdrsF("OBJ_se1_6flo1", 0);
    obj->SetRenderState(S_ZWRITEENABLE, 0);
    DisableSceneFog(ccs, fogOffObj);
    ccs->drawEnv->SetFog(7500.0f, fogt[1], 0);
    ectrl = new ccStrEffectCtrl(ccs);
    rn = ectrl->rn;
    fd = ectrl->fd;
    bs = ectrl->bs;
    bs->layer = (ccLayer*)ccs->GetSubstAdrsF("LYR_jm", 0);
    bs->Enable(1.015f, 0.0f, 0x58808080);
    fd->Entry(30, 0x80000000, 0);
    while (!tscb->param[1] && (ccs->state & 0x40)) {
        for (;;) {
            if (eventExNum) {
                eventExNum--;
                eventExNoteParam = eventExNoteParamTbl[eventExNum];
                eventExNote = &eventExNoteTbl[eventExNum];
            }
            else {
                eventExNoteParam = 0;
                eventExNote = 0;
            }
            if (!eventExNote) {
                break;
            }
            switch (eventExNoteParam) {
            case 5:
                bs->Enable(1.015f, 0.0f, 0x58808080);
                break;
            case 15:
                bs->Enable(1.015f, 0.0f, 0x60808080);
                break;
            case 6:
                bs->Enable(1.015f, 0.0f, 0x50808080);
                break;
            case 11:
                rn->Enable();
                break;
            case 12:
                rn->flag = 0;
                break;
            case 999:
                tim = ccs->frameEnd - ccs->frameNow;
                fd->Entry(tim, 0xFFFFFF, 0x80FFFFFF);
                break;
            }
        }
        ectrl->Ctrl();
        tscb->Breath(1);
    }
    tscb->Breath(1);
    delete ectrl;
    ccDeleteThread(tscb);
}
#else
INCLUDE_ASM("asm/main/nonmatchings/source/strdemo", Func_str0001__FP6ccTscb);
#endif

#ifdef NON_MATCHING
static void Func_str0150(ccTscb* tscb)
{
    static char* fogObj0150[2] = { "OBJ_sfp7bac2", "" };
    ccStream* ccs;
    ccStrEffectCtrl* ectrl;
    ccScFade_sc* fd;
    ccAnmNote* eventExNote;
    unsigned int eventExNoteParam;
    unsigned int tim;

    ccs = (ccStream*)tscb->param[0];
    if (strEffLayer) {
        strEffLayer->view = ccs->defaultLayer->view;
    }
    ccs->drawEnv->SetFog(1000.0f, 7500.0f, 0.0f, 85.0f, 0x144870);
    DisableSceneFog(ccs, fogObj0150);
    ectrl = new ccStrEffectCtrl(ccs);
    fd = ectrl->fd;
    while (!tscb->param[1]) {
        for (;;) {
            if (eventExNum) {
                eventExNum--;
                eventExNoteParam = eventExNoteParamTbl[eventExNum];
                eventExNote = &eventExNoteTbl[eventExNum];
            }
            else {
                eventExNoteParam = 0;
                eventExNote = 0;
            }
            if (!eventExNote) {
                break;
            }
            switch (eventExNoteParam) {
            case 500:
                EmitSceneTransfer(eventExNote, 160.0f);
                break;
            case 899:
                tim = ccs->frameEnd - ccs->frameNow;
                fd->Entry(tim, 0, 0x80000000);
                break;
            }
        }
        ectrl->Ctrl();
        tscb->Breath(1);
    }
    tscb->Breath(1);
    delete ectrl;
    ccDeleteThread(tscb);
    for (;;) {
        tscb->Breath(1);
    }
}
#else
INCLUDE_ASM("asm/main/nonmatchings/source/strdemo", Func_str0150__FP6ccTscb);
#endif

#ifdef NON_MATCHING
static void Func_str0300(ccTscb* tscb)
{
    ccStream* ccs;
    ccStrEffectCtrl* ectrl;
    ccRasterNoizeSDM_sc* rn;
    ccScFade_sc* fd;
    ccBufferSampling_sc* bs;
    ccBufferReverce_sc* br;
    ccAnmNote* eventExNote;
    unsigned int eventExNoteParam;
    unsigned int tim;

    ccs = (ccStream*)tscb->param[0];
    ectrl = new ccStrEffectCtrl(ccs);
    rn = ectrl->rn;
    fd = ectrl->fd;
    bs = ectrl->bs;
    br = ectrl->br;
    while (!tscb->param[1] && (ccs->state & 0x40)) {
        for (;;) {
            if (eventExNum) {
                eventExNum--;
                eventExNoteParam = eventExNoteParamTbl[eventExNum];
                eventExNote = &eventExNoteTbl[eventExNum];
            }
            else {
                eventExNoteParam = 0;
                eventExNote = 0;
            }
            if (!eventExNote) {
                break;
            }
            switch (eventExNoteParam) {
            case 55:
                bs->Enable(1.125f, 0.0f, 0x48808080);
                break;
            case 75:
                bs->Enable(1.015f, 0.0f, 0x40808080);
                break;
            case 999:
                tim = ccs->frameEnd - ccs->frameNow;
                fd->Entry(tim, 0xFFFFFF, 0x80FFFFFF);
                break;
            default:
                switch (eventExNoteParam % 10) {
                case 1:
                    rn->Enable();
                    break;
                case 2:
                    rn->flag = 0;
                    break;
                case 3:
                    br->flag = 1;
                    break;
                case 4:
                    br->flag = 0;
                    break;
                case 5:
                    bs->Enable(1.015f, 0.0f, 0x50808080);
                    break;
                case 6:
                    bs->flag = 0;
                    bs->execTime = 0;
                    bs->fadeTime = 0;
                    break;
                case 7:
                    fd->Entry(1, 0xFFFFFF, 0x80FFFFFF);
                    break;
                case 8:
                    fd->Entry(1, 0x80FFFFFF, 0xFFFFFF);
                    break;
                }
                break;
            }
        }
        ectrl->Ctrl();
        tscb->Breath(1);
    }
    tscb->Breath(1);
    delete ectrl;
    ccDeleteThread(tscb);
}
#else
INCLUDE_ASM("asm/main/nonmatchings/source/strdemo", Func_str0300__FP6ccTscb);
#endif

#ifdef NON_MATCHING
static void Func_str0240(ccTscb* tscb)
{
    ccStream* ccs;
    ccObj* kite;
    int hitRotCnt;
    ccStrEffectCtrl* ectrl;
    ccRasterNoizeSDM_sc* rn;
    ccScFade_sc* fd;
    ccBufferSampling_sc* bs;
    ccBufferReverce_sc* br;
    ccAnmNote* eventExNote;
    unsigned int eventExNoteParam;
    unsigned int tim;

    ccs = (ccStream*)tscb->param[0];
    kite = (ccObj*)ccs->GetSubstAdrsF("OBJ_trall", 0);
    if (strEffLayer) {
        strEffLayer->view = ccs->defaultLayer->view;
    }
    hitRotCnt = 0;
    ectrl = new ccStrEffectCtrl(ccs);
    fd = ectrl->fd;
    while (!tscb->param[1] && (ccs->state & 0x40)) {
        for (;;) {
            if (eventExNum) {
                eventExNum--;
                eventExNoteParam = eventExNoteParamTbl[eventExNum];
                eventExNote = &eventExNoteTbl[eventExNum];
            }
            else {
                eventExNoteParam = 0;
                eventExNote = 0;
            }
            if (!eventExNote) {
                break;
            }
            switch (eventExNoteParam) {
            case 600:
            case 601:
            case 602:
            case 603:
            case 604:
            case 605:
            case 610:
            case 611:
                EmitSceneHit(eventExNote, hitRot0240[hitRotCnt++]);
                break;
            case 899:
                tim = ccs->frameEnd - ccs->frameNow;
                fd->Entry(tim, 0, 0x80000000);
                break;
            }
        }
        ectrl->Ctrl();
        tscb->Breath(1);
    }
    tscb->Breath(1);
    delete ectrl;
    ccDeleteThread(tscb);
}
#else
INCLUDE_ASM("asm/main/nonmatchings/source/strdemo", Func_str0240__FP6ccTscb);
#endif

#ifdef NON_MATCHING
static void Func_str0250(ccTscb* tscb)
{
    ccStream* ccs;
    ccStrEffectCtrl* ectrl;
    ccRasterNoizeSDM_sc* rn;
    ccScFade_sc* fd;
    ccBufferSampling_sc* bs;
    ccBufferReverce_sc* br;
    ccAnmNote* eventExNote;
    unsigned int eventExNoteParam;
    unsigned int tim;

    ccs = (ccStream*)tscb->param[0];
    if (strEffLayer) {
        strEffLayer->view = ccs->defaultLayer->view;
    }
    ectrl = new ccStrEffectCtrl(ccs);
    rn = ectrl->rn;
    fd = ectrl->fd;
    bs = ectrl->bs;
    br = ectrl->br;
    while (!tscb->param[1] && (ccs->state & 0x40)) {
        for (;;) {
            if (eventExNum) {
                eventExNum--;
                eventExNoteParam = eventExNoteParamTbl[eventExNum];
                eventExNote = &eventExNoteTbl[eventExNum];
            }
            else {
                eventExNoteParam = 0;
                eventExNote = 0;
            }
            if (!eventExNote) {
                break;
            }
            switch (eventExNoteParam) {
            case 5:
                bs->Enable(1.015f, 0.0f, 0x50808080);
                bs->FadeIn(15);
                break;
            case 15:
                bs->Enable(1.03f, 0.0f, 0x40808080);
                bs->FadeIn(15);
                break;
            case 25:
                bs->Enable(1.015f, 0.0f, 0x40808080);
                break;
            case 900:
                fd->Entry(10, 0x80FFFFFF, 0xFFFFFF);
                break;
            case 910:
            case 920:
            case 930:
                bs->Enable(1.0f, (3.1415927f * 0.4f) / 180.0f, 0x50808080);
                fd->Entry(10, 0x80FFFFFF, 0xFFFFFF);
                break;
            case 940:
                bs->flag = 0;
                bs->execTime = 0;
                bs->fadeTime = 0;
                fd->Entry(10, 0x80FFFFFF, 0xFFFFFF);
                break;
            case 989:
                tim = ccs->frameEnd - ccs->frameNow;
                fd->Entry(tim, 0xFFFFFF, 0x80FFFFFF);
                break;
            case 601:
                EmitSceneHit(eventExNote, hitRot0250[0]);
                break;
            default:
                switch (eventExNoteParam % 10) {
                case 1:
                    rn->Enable();
                    break;
                case 2:
                    rn->flag = 0;
                    break;
                case 3:
                    br->flag = 1;
                    break;
                case 4:
                    br->flag = 0;
                    break;
                case 6:
                    bs->flag = 2;
                    break;
                case 7:
                    fd->Entry(1, 0xFFFFFF, 0x80FFFFFF);
                    break;
                case 8:
                    fd->Entry(1, 0x80FFFFFF, 0xFFFFFF);
                    break;
                }
                break;
            }
        }
        ectrl->Ctrl();
        tscb->Breath(1);
    }
    tscb->Breath(1);
    delete ectrl;
    ccDeleteThread(tscb);
}
#else
INCLUDE_ASM("asm/main/nonmatchings/source/strdemo", Func_str0250__FP6ccTscb);
#endif

#ifdef NON_MATCHING
static void Func_str0570(ccTscb* tscb)
{
    ccStream* ccs;
    ccStrEffectCtrl* ectrl;
    ccRasterNoizeSDM_sc* rn;
    ccScFade_sc* fd;
    ccBufferSampling_sc* bs;
    ccBufferReverce_sc* br;
    ccAnmNote* eventExNote;
    unsigned int eventExNoteParam;
    unsigned int tim;

    ccs = (ccStream*)tscb->param[0];
    if (strEffLayer) {
        strEffLayer->view = ccs->defaultLayer->view;
    }
    ectrl = new ccStrEffectCtrl(ccs);
    rn = ectrl->rn;
    fd = ectrl->fd;
    bs = ectrl->bs;
    br = ectrl->br;
    while (!tscb->param[1] && (ccs->state & 0x40)) {
        if (ccs->frameNow == 1455) {
            fd->Entry(10, 0x80FFFFFF, 0xFFFFFF);
        }
        if (ccs->frameNow == 1470) {
            fd->Clear();
        }
        for (;;) {
            if (eventExNum) {
                eventExNum--;
                eventExNoteParam = eventExNoteParamTbl[eventExNum];
                eventExNote = &eventExNoteTbl[eventExNum];
            }
            else {
                eventExNoteParam = 0;
                eventExNote = 0;
            }
            if (!eventExNote) {
                break;
            }
            switch (eventExNoteParam) {
            case 15:
                bs->Enable(1.001f, 0.0f, 0x61808080);
                break;
            case 25:
                bs->Enable(1.001f, 0.0f, 0x61808080);
                bs->FadeIn(64);
                break;
            case 45:
                bs->Enable(1.015f, 0.0f, 0x40808080);
                break;
            case 55:
                bs->Enable(1.015f, 0.0f, 0x40808080);
                bs->FadeIn(32);
                break;
            case 999:
                tim = ccs->frameEnd - ccs->frameNow;
                fd->Entry(tim, 0xFFFFFF, 0x80FFFFFF);
                break;
            case 500:
                EmitSceneTransfer(eventExNote, 160.0f);
                break;
            default:
                switch (eventExNoteParam % 10) {
                case 1:
                    rn->Enable();
                    break;
                case 2:
                    rn->flag = 0;
                    break;
                case 3:
                    br->flag = 1;
                    break;
                case 4:
                    br->flag = 0;
                    break;
                case 5:
                    bs->Enable(1.015f, 0.0f, 0x50808080);
                    break;
                case 6:
                    bs->flag = 2;
                    break;
                case 7:
                    fd->Entry(1, 0xFFFFFF, 0x80FFFFFF);
                    break;
                case 8:
                    fd->Entry(1, 0x80FFFFFF, 0xFFFFFF);
                    break;
                }
                break;
            }
        }
        ectrl->Ctrl();
        tscb->Breath(1);
    }
    tscb->Breath(1);
    delete ectrl;
    ccDeleteThread(tscb);
}
#else
INCLUDE_ASM("asm/main/nonmatchings/source/strdemo", Func_str0570__FP6ccTscb);
#endif

int ccObjPart0580::Ctrl()
{
    sceVu0AddVector(pos, pos, spd);
    sceVu0AddVector(spd, spd, acl);
    ccRotate(rot[1], rotspd[1]);
    ccRotate(rot[2], rotspd[2]);
    obj.SetMatrix_PosRotXYZScale(pos, rot, scale);
    if (!obj.CheckBoundingBox()) {
        return 1;
    }
    obj.Draw(1.0f);
    return 0;
}

#ifdef NON_MATCHING
int ccObjPartCreate0580::Ctrl()
{
    class S {
    public:
        sceVu0FMATRIX m0;
        sceVu0FVECTOR v0;
        sceVu0FVECTOR v1;
        sceVu0FVECTOR v2;
    };
    int i;
    int num;
    S* s;
    ccObjPart0580* op;
    float opa;
    int rnum;

    if (coord && param) {
        birthCnt1 = birthNum1 + (birthCnt1 & 0xFFF);
        birthCnt2 = birthNum2 + (birthCnt2 & 0xFFF);
        num = (birthCnt1 >> 12) + StrRand(birthCnt2 >> 12);
        for (i = 0; i < num; i++) {
            s = (S*)ccSpadAlloc(sizeof(S));
            op = new ccObjPart0580;
            op->next = grp->root.next;
            op->back = &grp->root;
            grp->root.next->back = op;
            grp->root.next = op;
            coord->UpdateLWMatrix();
            *(u_long128*)s->v0 = 0;
            *(u_long128*)s->v1 = 0;
            *(u_long128*)s->v2 = 0;
            sceVu0UnitMatrix(s->m0);
            opa = (3.1415927f * (StrRandF(360.0f) - 180.0f)) / 180.0f;
            sceVu0RotMatrixZ(s->m0, s->m0, opa);
            s->v0[0] = StrRandF(param->offsetPosR);
            s->v1[0] = StrRandF(param->xyspd);
            s->v2[0] = StrRandF(param->xyacl);
            sceVu0ApplyMatrix(s->v0, s->m0, s->v0);
            sceVu0ApplyMatrix(s->v1, s->m0, s->v1);
            sceVu0ApplyMatrix(s->v2, s->m0, s->v2);
            sceVu0AddVector(s->v0, s->v0, coord->lwMatrix[3]);
            s->v1[2] = param->zspd + StrRandF(param->zspd2);
            s->v2[2] = param->zacl;
            sceVu0CopyVector(op->pos, s->v0);
            sceVu0CopyVector(op->spd, s->v1);
            sceVu0CopyVector(op->acl, s->v2);
            *(u_long128*)s->v0 = 0;
            *(u_long128*)s->v1 = 0;
            s->v0[0] = (3.1415927f * (-180.0f + StrRandF(360.0f))) / 180.0f;
            s->v0[1] = (3.1415927f * (-180.0f + StrRandF(360.0f))) / 180.0f;
            s->v1[1] = (3.1415927f * (param->yrot + StrRandF(param->yrot2))) / 180.0f;
            s->v1[2] = (3.1415927f * (param->zrot + StrRandF(param->zrot2))) / 180.0f;
            sceVu0CopyVector(op->rot, s->v0);
            sceVu0CopyVector(op->rotspd, s->v1);
            rnum = rand() % 3;
            s->v0[0] = s->v0[1] = s->v0[2] = rockScaleTbl[rnum];
            sceVu0CopyVector(op->scale, s->v0);
            op->obj.Init(chunk[rnum], 0, 0);
            ccSys->spadAdrs = (unsigned int)s;
        }
    }
    time++;
    if (time < timeEnd) {
        return 0;
    }
    return 1;
}
#else
INCLUDE_ASM("asm/main/nonmatchings/source/strdemo", Ctrl__19ccObjPartCreate0580Fv);
#endif

int ccEffPart0580::Ctrl()
{
    sceVu0AddVector(pos, pos, spd);
    sceVu0AddVector(spd, spd, acl);
    xscale += xscaleSpd;
    yscale += yscaleSpd;
    tr += trSpd;
    if (tr < 0.01f) {
        return 1;
    }
    eff.transparency = tr;
    eff.scaleX = xscale;
    eff.scaleY = yscale;
    eff.Draw(pos, patNow);
    return 0;
}

void ccEffPart0580::Create(ccStrPartGrp* grp, ccEffChunk* chunk, ccCoord* coord, ccEffPartParam0580* param)
{
    class S {
    public:
        sceVu0FMATRIX m0;
        sceVu0FVECTOR v0;
    };
    S* s;
    int num;
    int i;
    ccEffPart0580* pt;
    float opa;

    if (coord && param) {
        s = (S*)ccSpadAlloc(sizeof(S));
        num = param->birthNum + StrRand(param->birthNum2);
        for (i = 0; i < num; i++) {
            pt = new ccEffPart0580;
            pt->next = grp->root.next;
            pt->back = &grp->root;
            grp->root.next->back = pt;
            grp->root.next = pt;
            coord->UpdateLWMatrix();
            *(u_long128*)s->v0 = 0;
            sceVu0UnitMatrix(s->m0);
            opa = (3.1415927f * ((StrRandF(param->offsetPosA)) - 180.0f)) / 180.0f;
            sceVu0RotMatrixZ(s->m0, s->m0, opa);
            s->v0[0] = StrRandF(param->offsetPosR);
            sceVu0ApplyMatrix(s->v0, s->m0, s->v0);
            sceVu0AddVector(s->v0, s->v0, coord->lwMatrix[3]);
            s->v0[2] += param->offsetPosZ + StrRandF(param->offsetPosZ2);
            pt->eff.Init(chunk, 1);
            sceVu0CopyVector(pt->pos, s->v0);
            sceVu0CopyVector(pt->spd, param->spd);
            sceVu0CopyVector(pt->acl, param->acl);
            pt->xscale = param->xscale;
            pt->yscale = param->yscale;
            pt->xscaleSpd = param->xscaleSpd;
            pt->yscaleSpd = param->yscaleSpd;
            pt->tr = param->tr;
            pt->trSpd = param->trSpd;
            pt->patNow = rand() % 4;
            pt->patNum = chunk->patNum;
            pt->eff.color = param->color;
        }
        ccSys->spadAdrs = (unsigned int)s;
    }
}

#ifdef NON_MATCHING
static void Func_str0580(ccTscb* tscb)
{
    ccStream* ccs;
    ccStream* ccse;
    ccEffChunk* smeff;
    ccObjChunk* rockChunk[4];
    int i;
    ccChunkSearchResult res;
    ccEventObj* evobj;
    ccStrPartGrp* part;
    ccStrEffectCtrl* ectrl;
    ccRasterNoizeSDM_sc* rn;
    ccScFade_sc* fd;
    ccBufferSampling_sc* bs;
    ccBufferReverce_sc* br;
    ccBufferShade_sc* sd;
    ccAnmNote* eventExNote;
    unsigned int eventExNoteParam;

    ccs = (ccStream*)tscb->param[0];
    ccse = GetSceneStream("str0580e");
    smeff = (ccEffChunk*)ccse->GetChunkAdrsF("EFF_x001", 0);
    {
        res.tbl = 0;
        res.Reset(64);
        ccse->GetChunkAdrs("OBJ_se1_6ro*", &res);
        if (res.num != 4) {
            ccHalt();
        }
        for (i = 0; i < 4; i++) {
            rockChunk[i] = (ccObjChunk*)res.tbl[i].adrs;
        }
        if (res.tbl) {
            delete[] res.tbl;
        }
    }
    ccs->defaultLayer->view->divZ = 2000.0f;
    evobj = new ccEventObj(ccs, eventObjTbl_0580);
    part = new ccStrPartGrp;
    ectrl = new ccStrEffectCtrl(ccs);
    rn = ectrl->rn;
    fd = ectrl->fd;
    bs = ectrl->bs;
    br = ectrl->br;
    while (!tscb->param[1] && (ccs->state & 0x40)) {
        switch (ccs->frameNow) {
        case 1741:
        case 1730:
        case 1718:
        case 1706:
        case 1694:
        case 1682:
        case 1664:
        case 1630:
        case 1575:
        case 1500:
            bs->Enable(1.0f, 0.0f, 0x4C808080);
            bs->oy = 0.16f;
            break;
        case 1744:
        case 1733:
        case 1721:
        case 1709:
        case 1697:
        case 1685:
        case 1670:
        case 1640:
        case 1592:
        case 1565:
            bs->flag = 2;
            break;
        }
        for (;;) {
            if (eventExNum) {
                eventExNum--;
                eventExNoteParam = eventExNoteParamTbl[eventExNum];
                eventExNote = &eventExNoteTbl[eventExNum];
            }
            else {
                eventExNoteParam = 0;
                eventExNote = 0;
            }
            if (!eventExNote) {
                break;
            }
            if (eventExNoteParam >= 500 && eventExNoteParam < 611) {
                if (evobj->SetObj(eventExNoteParam)) {
                    switch (evobj->tbl->type) {
                    case 0:
                        ccEffPart0580::Create(part, smeff, evobj->coord, (ccEffPartParam0580*)evobj->tbl->param);
                        break;
                    case 1:
                        ccObjPartCreate0580::Create(part, rockChunk, evobj->coord, (ccObjPartParam0580*)evobj->tbl->param);
                        break;
                    case 2:
                        ccEffPart0580::Create(part, smeff, evobj->coord, ((ccPartParam0580*)evobj->tbl->param)->param0);
                        ccObjPartCreate0580::Create(part, rockChunk, evobj->coord, ((ccPartParam0580*)evobj->tbl->param)->param1);
                        break;
                    }
                }
            }
            else if (eventExNoteParam != 999) {
                switch (eventExNoteParam % 10) {
                case 1:
                    rn->Enable();
                    break;
                case 2:
                    rn->flag = 0;
                    break;
                case 3:
                    br->flag = 1;
                    break;
                case 4:
                    br->flag = 0;
                    break;
                case 5:
                    bs->Enable(1.0f, 0.0f, 0x4C808080);
                    bs->oy = 0.16f;
                    break;
                case 6:
                    bs->flag = 0;
                    bs->execTime = 0;
                    bs->fadeTime = 0;
                    break;
                case 7:
                    fd->Entry(1, 0xFFFFFF, 0x80FFFFFF);
                    break;
                case 8:
                    fd->Entry(1, 0x80FFFFFF, 0xFFFFFF);
                    break;
                }
            }
            else {
                fd->Entry(30, 0xFFFFFF, 0x80FFFFFF);
            }
        }
        ccLayer::active = ccs->defaultLayer;
        part->Ctrl();
        ectrl->Ctrl();
        tscb->Breath(1);
    }
    eventExTscb2 = tscb;
    bs->flag = 0;
    bs->execTime = 0;
    bs->fadeTime = 0;
    ectrl->Ctrl();
    tscb->Breath(1);
    delete part;
    delete evobj;
    while (tscb->param[1] != 2) {
        ectrl->Ctrl();
        tscb->Breath(1);
    }
    for (i = 0; i < 3; i++) {
        ectrl->Ctrl();
        tscb->Breath(1);
    }
    delete ectrl;
    ccDeleteThread(tscb);
}
#else
INCLUDE_ASM("asm/main/nonmatchings/source/strdemo", Func_str0580__FP6ccTscb);
#endif

#ifdef NON_MATCHING
static void Func_str0581(ccTscb* tscb)
{
    static char* fogOffObj[4] = { "EXT_se1_6bac1", "EXT_se1_6clo1_1", "EXT_se1_6clo1_2", "" };
    ccStream* ccs;
    ccStream* ccse;
    ccEffChunk* smeff;
    ccEventObj* evobj;
    ccStrPartGrp* part;
    ccStrEffectCtrl* ectrl;
    ccRasterNoizeSDM_sc* rn;
    ccScFade_sc* fd;
    ccBufferSampling_sc* bs;
    ccBufferReverce_sc* br;
    ccBufferShade_sc* sd;
    ccAnmNote* eventExNote;
    unsigned int eventExNoteParam;

    ccs = (ccStream*)tscb->param[0];
    if (strEffLayer) {
        strEffLayer->view = ccs->defaultLayer->view;
    }
    ccs->defaultLayer->view->divZ = 3000.0f;
    ccse = GetSceneStream("str0580e");
    smeff = (ccEffChunk*)ccse->GetChunkAdrsF("EFF_x001", 0);
    ccs->drawEnv->SetFog(30000.0f, 50000.0f, 0);
    DisableSceneFog(ccs, fogOffObj);
    evobj = new ccEventObj(ccs, eventObjTbl_0581);
    part = new ccStrPartGrp;
    ectrl = new ccStrEffectCtrl(ccs);
    rn = ectrl->rn;
    fd = ectrl->fd;
    bs = ectrl->bs;
    br = ectrl->br;
    sd = ectrl->sd;
    while (!tscb->param[1] && (ccs->state & 0x40)) {
        ccs->drawEnv->SetFog(str0581Fog[0], str0581Fog[1], 0);
        switch (ccs->frameNow) {
        case 2:
            break;
        case 1050:
            bs->Enable(1.005f, 0.0f, 0x58808080);
            break;
        case 1155:
            bs->flag = 0;
            bs->execTime = 0;
            bs->fadeTime = 0;
            break;
        }
        for (;;) {
            if (eventExNum) {
                eventExNum--;
                eventExNoteParam = eventExNoteParamTbl[eventExNum];
                eventExNote = &eventExNoteTbl[eventExNum];
            }
            else {
                eventExNoteParam = 0;
                eventExNote = 0;
            }
            if (!eventExNote) {
                break;
            }
            if (eventExNoteParam >= 600 && eventExNoteParam < 611) {
                if (evobj->SetObj(eventExNoteParam)) {
                    if (evobj->tbl->type == 0) {
                        ccEffPart0580::Create(part, smeff, evobj->coord, (ccEffPartParam0580*)evobj->tbl->param);
                    }
                }
            }
            else {
                switch (eventExNoteParam) {
                case 699:
                    EmitSceneTransfer(eventExNote, charHeightTbl[17]);
                    break;
                case 900:
                    fd->Entry(45, 0x80FFFFFF, 0xFFFFFF);
                    break;
                case 901:
                case 902:
                case 903:
                case 904:
                    fd->Entry(5, 0x80FFFFFF, 0xFFFFFF);
                    break;
                case 899:
                    fd->Entry(30, 0, 0x80000000);
                    break;
                case 55:
                    sd->Enable();
                    bs->Enable(1.01f, 0.0f, 0x50808080);
                    bs->z = 1000.0f;
                    break;
                case 56:
                    sd->flag = 0;
                    bs->flag = 0;
                    bs->execTime = 0;
                    bs->fadeTime = 0;
                    break;
                case 65:
                    bs->Enable(1.005f, 0.0f, 0x40808080);
                    bs->FadeIn(15);
                    break;
                default:
                    switch (eventExNoteParam % 10) {
                    case 1:
                        rn->Enable();
                        break;
                    case 2:
                        rn->flag = 0;
                        break;
                    case 3:
                        br->flag = 1;
                        break;
                    case 4:
                        br->flag = 0;
                        break;
                    case 5:
                        bs->Enable(1.02f, 0.0f, 0x40808080);
                        break;
                    case 6:
                        bs->flag = 2;
                        break;
                    case 7:
                        fd->Entry(1, 0xFFFFFF, 0x80FFFFFF);
                        break;
                    case 8:
                        fd->Entry(1, 0x80FFFFFF, 0xFFFFFF);
                        break;
                    }
                    break;
                }
            }
        }
        ccLayer::active = ccs->defaultLayer;
        part->Ctrl();
        ectrl->Ctrl();
        tscb->Breath(1);
    }
    bs->flag = 0;
    bs->execTime = 0;
    bs->fadeTime = 0;
    tscb->Breath(1);
    delete part;
    delete evobj;
    delete ectrl;
    ccDeleteThread(tscb);
}
#else
INCLUDE_ASM("asm/main/nonmatchings/source/strdemo", Func_str0581__FP6ccTscb);
#endif

#ifdef NON_MATCHING
static void Func_str0090(ccTscb* tscb)
{
    ccStream* ccs;
    ccStrEffectCtrl* ectrl;
    ccRasterNoizeSDM_sc* rn;
    ccScFade_sc* fd;
    ccBufferSampling_sc* bs;
    ccBufferReverce_sc* br;
    ccAnmNote* eventExNote;
    unsigned int eventExNoteParam;

    ccs = (ccStream*)tscb->param[0];
    ectrl = new ccStrEffectCtrl(ccs);
    bs = ectrl->bs;
    ccs->drawEnv->SetFog(200.0f, 7000.0f, 0x141E00);
    while (!tscb->param[1] && (ccs->state & 0x40)) {
        for (;;) {
            if (eventExNum) {
                eventExNum--;
                eventExNoteParam = eventExNoteParamTbl[eventExNum];
                eventExNote = &eventExNoteTbl[eventExNum];
            }
            else {
                eventExNoteParam = 0;
                eventExNote = 0;
            }
            if (!eventExNote) {
                break;
            }
            switch (eventExNoteParam) {
            case 5:
            case 15:
                bs->Enable(1.001f, 0.0f, 0x6C808080);
                break;
            case 6:
            case 16:
                bs->flag = 2;
                break;
            }
        }
        ectrl->Ctrl();
        tscb->Breath(1);
    }
    bs->flag = 0;
    bs->execTime = 0;
    bs->fadeTime = 0;
    tscb->Breath(1);
    delete ectrl;
    ccDeleteThread(tscb);
}
#else
INCLUDE_ASM("asm/main/nonmatchings/source/strdemo", Func_str0090__FP6ccTscb);
#endif

#ifdef NON_MATCHING
static void Func_str0301(ccTscb* tscb)
{
    ccStream* ccs;
    ccStrEffectCtrl* ectrl;
    ccScFade_sc* fd;
    ccAnmNote* eventExNote;
    unsigned int eventExNoteParam;
    unsigned int tim;

    ccs = (ccStream*)tscb->param[0];
    if (strEffLayer) {
        strEffLayer->view = ccs->defaultLayer->view;
    }
    ectrl = new ccStrEffectCtrl(ccs);
    fd = ectrl->fd;
    while (!tscb->param[1] && (ccs->state & 0x40)) {
        for (;;) {
            if (eventExNum) {
                eventExNum--;
                eventExNoteParam = eventExNoteParamTbl[eventExNum];
                eventExNote = &eventExNoteTbl[eventExNum];
            }
            else {
                eventExNoteParam = 0;
                eventExNote = 0;
            }
            if (!eventExNote) {
                break;
            }
            switch (eventExNoteParam) {
            case 601:
                EmitSceneHit(eventExNote, hitRot0301[0]);
                break;
            case 899:
                tim = ccs->frameEnd - ccs->frameNow;
                fd->Entry(tim, 0, 0x80000000);
                break;
            }
        }
        ectrl->Ctrl();
        tscb->Breath(1);
    }
    tscb->Breath(1);
    delete ectrl;
    ccDeleteThread(tscb);
}
#else
INCLUDE_ASM("asm/main/nonmatchings/source/strdemo", Func_str0301__FP6ccTscb);
#endif

#ifdef NON_MATCHING
static void Func_str0350(ccTscb* tscb)
{
    static char* fogOffObj[2] = { "OBJ_sfp7bac2", "" };
    ccStream* ccs;
    ccStrEffectCtrl* ectrl;
    ccScFade_sc* fd;
    ccAnmNote* eventExNote;
    unsigned int eventExNoteParam;
    unsigned int tim;

    ccs = (ccStream*)tscb->param[0];
    if (strEffLayer) {
        strEffLayer->view = ccs->defaultLayer->view;
    }
    ectrl = new ccStrEffectCtrl(ccs);
    fd = ectrl->fd;
    ccs->drawEnv->SetFog(1000.0f, 7500.0f, 0.0f, 85.0f, 0x144870);
    DisableSceneFog(ccs, fogOffObj);
    while (!tscb->param[1] && (ccs->state & 0x40)) {
        for (;;) {
            if (eventExNum) {
                eventExNum--;
                eventExNoteParam = eventExNoteParamTbl[eventExNum];
                eventExNote = &eventExNoteTbl[eventExNum];
            }
            else {
                eventExNoteParam = 0;
                eventExNote = 0;
            }
            if (!eventExNote) {
                break;
            }
            if (eventExNoteParam == 899) {
                tim = ccs->frameEnd - ccs->frameNow;
                fd->Entry(tim, 0, 0x80000000);
            }
        }
        ectrl->Ctrl();
        tscb->Breath(1);
    }
    tscb->Breath(1);
    delete ectrl;
    ccDeleteThread(tscb);
}
#else
INCLUDE_ASM("asm/main/nonmatchings/source/strdemo", Func_str0350__FP6ccTscb);
#endif

#ifdef NON_MATCHING
static void Func_str0305(ccTscb* tscb)
{
    ccStream* ccs;
    ccStrEffectCtrl* ectrl;
    ccRasterNoizeSDM_sc* rn;
    ccScFade_sc* fd;
    ccBufferSampling_sc* bs;
    ccBufferReverce_sc* br;
    ccAnmNote* eventExNote;
    unsigned int eventExNoteParam;
    unsigned int tim;

    ccs = (ccStream*)tscb->param[0];
    if (strEffLayer) {
        strEffLayer->view = ccs->defaultLayer->view;
    }
    ectrl = new ccStrEffectCtrl(ccs);
    fd = ectrl->fd;
    bs = ectrl->bs;
    while (!tscb->param[1] && (ccs->state & 0x40)) {
        for (;;) {
            if (eventExNum) {
                eventExNum--;
                eventExNoteParam = eventExNoteParamTbl[eventExNum];
                eventExNote = &eventExNoteTbl[eventExNum];
            }
            else {
                eventExNoteParam = 0;
                eventExNote = 0;
            }
            if (!eventExNote) {
                break;
            }
            switch (eventExNoteParam) {
            case 5:
                bs->Enable(1.001f, 0.0f, 0x40808080);
                bs->FadeIn(20);
                break;
            case 6:
                bs->flag = 2;
                break;
            case 500:
                EmitSceneTransfer(eventExNote, 160.0f);
                break;
            case 899:
                tim = ccs->frameEnd - ccs->frameNow;
                fd->Entry(tim, 0, 0x80000000);
                break;
            }
        }
        ectrl->Ctrl();
        tscb->Breath(1);
    }
    tscb->Breath(1);
    delete ectrl;
    ccDeleteThread(tscb);
}
#else
INCLUDE_ASM("asm/main/nonmatchings/source/strdemo", Func_str0305__FP6ccTscb);
#endif

#ifdef NON_MATCHING
static void Func_str0110(ccTscb* tscb)
{
    ccStream* ccs;
    ccStrEffectCtrl* ectrl;
    ccRasterNoizeSDM_sc* rn;
    ccScFade_sc* fd;
    ccBufferSampling_sc* bs;
    ccBufferReverce_sc* br;
    ccAnmNote* eventExNote;
    unsigned int eventExNoteParam;

    ccs = (ccStream*)tscb->param[0];
    ectrl = new ccStrEffectCtrl(ccs);
    rn = ectrl->rn;
    bs = ectrl->bs;
    br = ectrl->br;
    ccs->drawEnv->SetFog(200.0f, 7000.0f, 0x141E00);
    while (!tscb->param[1] && (ccs->state & 0x40)) {
        for (;;) {
            if (eventExNum) {
                eventExNum--;
                eventExNoteParam = eventExNoteParamTbl[eventExNum];
                eventExNote = &eventExNoteTbl[eventExNum];
            }
            else {
                eventExNoteParam = 0;
                eventExNote = 0;
            }
            if (!eventExNote) {
                break;
            }
            switch (eventExNoteParam) {
            case 5:
                bs->Enable(1.015f, 0.0f, 0x40808080);
                bs->execTime = 10;
                bs->FadeIn(15);
                break;
            case 15:
                bs->Enable(1.04f, 0.0f, 0x66808080);
                bs->execTime = 44;
                bs->FadeIn(32);
                break;
            case 16:
                bs->flag = 2;
                break;
            case 25:
                bs->Enable(1.02f, 0.0f, 0x40808080);
                break;
            default:
                switch (eventExNoteParam % 10) {
                case 1:
                    rn->Enable();
                    break;
                case 2:
                    rn->flag = 0;
                    break;
                case 3:
                    ccs->drawEnv->SetFog(0.0f, 0.0f, 0.0f, 0.0f, 0);
                    br->flag = 1;
                    break;
                case 4:
                    br->flag = 0;
                    break;
                case 6:
                    bs->flag = 2;
                    break;
                }
                break;
            }
        }
        ectrl->Ctrl();
        tscb->Breath(1);
    }
    tscb->Breath(1);
    delete ectrl;
    ccDeleteThread(tscb);
}
#else
INCLUDE_ASM("asm/main/nonmatchings/source/strdemo", Func_str0110__FP6ccTscb);
#endif

#ifdef NON_MATCHING
static void Func_str0120(ccTscb* tscb)
{
    ccStream* ccs;
    ccStrEffectCtrl* ectrl;
    ccRasterNoizeSDM_sc* rn;
    ccScFade_sc* fd;
    ccBufferSampling_sc* bs;
    ccBufferReverce_sc* br;
    int hitRotCntA;
    int hitRotCntB;
    ccAnmNote* eventExNote;
    unsigned int eventExNoteParam;

    ccs = (ccStream*)tscb->param[0];
    if (strEffLayer) {
        strEffLayer->view = ccs->defaultLayer->view;
    }
    ectrl = new ccStrEffectCtrl(ccs);
    rn = ectrl->rn;
    fd = ectrl->fd;
    bs = ectrl->bs;
    br = ectrl->br;
    hitRotCntA = 0;
    hitRotCntB = 0;
    while (!tscb->param[1] && (ccs->state & 0x40)) {
        for (;;) {
            if (eventExNum) {
                eventExNum--;
                eventExNoteParam = eventExNoteParamTbl[eventExNum];
                eventExNote = &eventExNoteTbl[eventExNum];
            }
            else {
                eventExNoteParam = 0;
                eventExNote = 0;
            }
            if (!eventExNote) {
                break;
            }
            switch (eventExNoteParam) {
            case 999:
                fd->Entry(9, 0xFFFFFF, 0x80FFFFFF);
                break;
            case 899:
                fd->Entry(1, 0x80000000, 0x80000000);
                break;
            case 800:
                fd->Entry(10, 0x80FFFFFF, 0xFFFFFF);
                break;
            case 601:
            case 602:
            case 603:
                EmitSceneHit(eventExNote, hitRot0120a[hitRotCntA++]);
                break;
            case 610:
            case 611:
            case 612:
            case 613:
            case 614:
                // Retail uses the A table for both hit sequences.
                EmitSceneHit(eventExNote, hitRot0120a[hitRotCntB++]);
                bs->Enable(1.02f, 0.0f, 0x60808080);
                bs->execTime = 2;
                bs->FadeIn(10);
                break;
            case 5:
                bs->Enable(1.04f, 0.0f, 0x66808080);
                bs->execTime = 24;
                bs->FadeIn(32);
                break;
            case 12:
                ccs->defaultLayer->view->divZ = 500.0f;
                rn->flag = 0;
                break;
            default:
                switch (eventExNoteParam % 10) {
                case 1:
                    rn->Enable();
                    break;
                case 2:
                    rn->flag = 0;
                    break;
                case 3:
                    br->flag = 1;
                    break;
                case 4:
                    br->flag = 0;
                    break;
                case 5:
                    bs->Enable(1.03f, 0.0f, 0x30808080);
                    break;
                case 6:
                    bs->flag = 0;
                    bs->execTime = 0;
                    bs->fadeTime = 0;
                    break;
                }
                break;
            }
        }
        ectrl->Ctrl();
        tscb->Breath(1);
    }
    tscb->Breath(1);
    delete ectrl;
    ccDeleteThread(tscb);
}
#else
INCLUDE_ASM("asm/main/nonmatchings/source/strdemo", Func_str0120__FP6ccTscb);
#endif

#ifdef NON_MATCHING
static void Func_str0130(ccTscb* tscb)
{
    ccStream* ccs;
    ccView* view;
    ccStrEffectCtrl* ectrl;
    ccRasterNoizeSDM_sc* rn;
    ccScFade_sc* fd;
    ccBufferSampling_sc* bs;
    ccBufferReverce_sc* br;
    ccAnmNote* eventExNote;
    unsigned int eventExNoteParam;
    unsigned int tim;

    ccs = (ccStream*)tscb->param[0];
    view = ccs->defaultLayer->view;
    view->SetFrame(0.0f, 48.0f, 512.0f, 288.0f, 256.0f, 192.0f, 0.75f, 0.75f);
    ectrl = new ccStrEffectCtrl(ccs);
    fd = ectrl->fd;
    bs = ectrl->bs;
    while (!tscb->param[1] && (ccs->state & 0x40)) {
        for (;;) {
            if (eventExNum) {
                eventExNum--;
                eventExNoteParam = eventExNoteParamTbl[eventExNum];
                eventExNote = &eventExNoteTbl[eventExNum];
            }
            else {
                eventExNoteParam = 0;
                eventExNote = 0;
            }
            if (!eventExNote) {
                break;
            }
            if (eventExNoteParam == 899) {
                tim = ccs->frameEnd - ccs->frameNow;
                fd->Entry(tim, 0, 0x80000000);
            }
        }
        ectrl->Ctrl();
        tscb->Breath(1);
    }
    bs->flag = 0;
    bs->execTime = 0;
    bs->fadeTime = 0;
    view->SetFrame(0.0f, 0.0f, 512.0f, 384.0f, 256.0f, 192.0f, 1.0f, 1.0f);
    tscb->Breath(1);
    delete ectrl;
    ccDeleteThread(tscb);
}
#else
INCLUDE_ASM("asm/main/nonmatchings/source/strdemo", Func_str0130__FP6ccTscb);
#endif

#ifdef NON_MATCHING
static void Func_str0610(ccTscb* tscb)
{
    static char* fogObj0610[2] = { "OBJ_sfp7bac2", "" };
    ccStream* ccs;
    ccStrEffectCtrl* ectrl;
    ccScFade_sc* fd;
    ccBufferSampling_sc* bs;
    ccAnmNote* eventExNote;
    unsigned int eventExNoteParam;
    unsigned int tim;

    ccs = (ccStream*)tscb->param[0];
    if (strEffLayer) {
        strEffLayer->view = ccs->defaultLayer->view;
    }
    ccs->drawEnv->SetFog(1000.0f, 7500.0f, 0.0f, 85.0f, 0x144870);
    DisableSceneFog(ccs, fogObj0610);
    ectrl = new ccStrEffectCtrl(ccs);
    fd = ectrl->fd;
    bs = ectrl->bs;
    while (!tscb->param[1] && (ccs->state & 0x40)) {
        for (;;) {
            if (eventExNum) {
                eventExNum--;
                eventExNoteParam = eventExNoteParamTbl[eventExNum];
                eventExNote = &eventExNoteTbl[eventExNum];
            }
            else {
                eventExNoteParam = 0;
                eventExNote = 0;
            }
            if (!eventExNote) {
                break;
            }
            switch (eventExNoteParam) {
            case 500:
                EmitSceneTransfer(eventExNote, 160.0f);
                break;
            case 510:
                EmitSceneTransfer(eventExNote, charHeightTbl[17]);
                break;
            case 5:
                bs->Enable(1.01f, 0.0f, 0x40808080);
                bs->FadeIn(10);
                break;
            case 6:
                bs->flag = 2;
                break;
            case 899:
                fd->Entry(30, 0, 0x80000000);
                break;
            case 800:
                fd->Entry(20, 0x80000000, 0);
                break;
            case 889:
                tim = ccs->frameEnd - ccs->frameNow;
                fd->Entry(tim, 0, 0x80000000);
                break;
            }
        }
        ectrl->Ctrl();
        tscb->Breath(1);
    }
    tscb->Breath(1);
    delete ectrl;
    ccDeleteThread(tscb);
}
#else
INCLUDE_ASM("asm/main/nonmatchings/source/strdemo", Func_str0610__FP6ccTscb);
#endif

void ccInitStreamDemoThread()
{
    eventExTscb = 0;
}

void ccEndStreamDemoThread()
{
    if (eventExTscb) {
        eventExTscb->param[1] = 1;
        eventExTscb = 0;
    }
}

#ifdef NON_MATCHING
void ccSetStreamDemoThread(ccStream* ccs)
{
    char ccsName[16];
    int sl;
    const demoFuncTbl* funcTbl;

    ccs->defaultLayer->view->divZ = 1000.0f;
    strEffectStopFlag = 0;
    ccEndStreamDemoThread();
    if (eventExTscb2) {
        eventExTscb2->param[1] = 2;
        eventExTscb2 = 0;
    }
    eventExNum = 0;
    eventMsg = -2;
    vecWorkCnt = 0;
    strcpy(ccsName, ccs->ccsName);
    sl = strlen(ccsName) - 1;
    if (ccsName[sl] == 'p') {
        ccsName[sl] = 0;
    }
    if (ccsName[3] == '7' && ccsName[4] >= '0' && ccsName[4] < '5') {
        // Retail writes digit 5 twice here.
        ccsName[5] = '1';
        ccsName[5] = '0';
        ccsName[6] = '0';
    }
    else if (ccsName[3] == '8') {
        if (ccsName[4] == '8') {
            ccsName[4] = '8';
            ccsName[5] = '0';
            ccsName[6] = '0';
        }
        else if (ccsName[4] >= '1' && ccsName[4] < '4') {
            ccsName[4] = '0';
            ccsName[5] = '0';
            ccsName[6] = '0';
        }
    }
    ccs->funcNoteProcess = ccSetStreamDemoNote;
    funcTbl = StreamDemoFuncTbl;
    for (;;) {
        if (!funcTbl->ccsName[0]) {
            return;
        }
        if (!strcmp(funcTbl->ccsName, ccsName)) {
            break;
        }
        funcTbl++;
    }
    if (funcTbl->func) {
        eventExTscb = ccStartThread((void (*)(void*))funcTbl->func, 96, 2048);
        eventExTscb->name = funcTbl->ccsName;
        eventExTscb->param[0] = (int)ccs;
        eventExTscb->param[1] = 0;
    }
}
#else
INCLUDE_ASM("asm/main/nonmatchings/source/strdemo", ccSetStreamDemoThread__FP8ccStream);
#endif

ccEffPart0580::~ccEffPart0580()
{
}

ccObjPartCreate0580::~ccObjPartCreate0580()
{
}

ccObjPart0580::~ccObjPart0580()
{
}
