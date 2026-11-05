// D:\usr\RpgUS\prog\source\tobj.cpp
// Field objects that wander over the map: clouds and shadows that drift with
// the wind, a running pair of dogs, and a bird circling overhead.

#include "include_asm.h"
#include "libvu0.h"
#include "math.h"
#include "source/calc.h"
#include "source/player.h"
#include "source/sndlib.h"
#include "source/world_man.h"
#include "system/libcc3d.h"
#include "system/libcc3d_clump.h"
#include "system/libcc3d_eff.h"
#include "system/libccs.h"
#include "system/libccs2.h"
#include "system/syshelper.h"

class TOBJ {  // size 0x50
public:
    /* 0x00 */ int type;
    /* 0x04 */ int life;
    /* 0x08 */ int clip;
    /* 0x0C */ int sleep;
    /* 0x10 */ sceVu0FVECTOR pos;
    /* 0x20 */ sceVu0FVECTOR rot;
    /* 0x30 */ float r;
    /* 0x34 */ float speed;
    /* 0x38 */ float alpha;
    /* 0x3C */ float pai;
    /* 0x40 */ ccAnm* anm;
    /* 0x44 */ ccAnm* dog[2];
    /* 0x4C */ ccStream* ccs;

    TOBJ();
    ~TOBJ();
    void Init(ccStream* ccsp, char* name, int t);
    void Draw();
    void Move();
};
typedef char check_size_TOBJ[sizeof(TOBJ) == 0x50 ? 1 : -1];

class BIRD {  // size 0x50
public:
    /* 0x00 */ int type;
    /* 0x04 */ int clip;
    /* 0x08 */ int speed;
    /* 0x0C */ float center;
    /* 0x10 */ float step;
    /* 0x14 */ float bank;
    /* 0x20 */ sceVu0FVECTOR startpos;
    /* 0x30 */ sceVu0FVECTOR pos;
    /* 0x40 */ float rot;
    /* 0x44 */ ccClump* clump;

    BIRD();
    ~BIRD();
    void Init(ccStream* ccs, char* name, int t);
    void SetPos(float x, float y);
    void Draw();
    void Move();
};
typedef char check_size_BIRD[sizeof(BIRD) == 0x50 ? 1 : -1];

// Inline, taking the object first: the game loads it before the value it
// stores. The names are ours.
inline void SetTp(ccCoord* c, float t)
{
    c->localtp = t;
}

inline void SetShadowPacket(ccDrawEnv* e, ccShadowPacket* p)
{
    e->shadowPacket = p;
}

inline void SetShadowAlpha(ccDrawEnv* e, float a)
{
    e->shadowAlpha = ((int)(256.0f * a) + 1) >> 1;
}

// A float as a 12-bit fixed-point integer, by the VU0. Inline: the game
// sign-extends the result. The name is ours.
inline long Ftoi12(float f)
{
    int i;

    __asm__ volatile("qmtc2.ni %1, $vf1; vftoi12.x $vf1, $vf1; qmfc2.ni %0, $vf1" : "=r"(i) : "r"(f));
    return i;
}

TOBJ::TOBJ()
{
    anm = 0;
}

TOBJ::~TOBJ()
{
    delete anm;
    delete dog[0];
    delete dog[1];
}

void TOBJ::Init(ccStream* ccsp, char* name, int t)
{
    int tmp;

    type = t;
    pai = 0.0f;
    ccs = ccsp;
    rot[0] = 0.0f;
    rot[1] = 0.0f;
    rot[2] = 0.0f;
    rot[3] = 1.0f;
    anm = new ccAnm;
    anm->SetAnm((ccAnmChunk*)ccs->GetChunkAdrsF(name, 0), 0);
    dog[0] = 0;
    dog[1] = 0;
    if (type == 4) {
        dog[0] = new ccAnm;
        dog[0]->SetAnm((ccAnmChunk*)ccs->GetChunkAdrsF("ANM_sft5run0", 0), 0);
        dog[1] = new ccAnm;
        dog[1]->SetAnm((ccAnmChunk*)ccs->GetChunkAdrsF("ANM_sft5run0", 0), 0);
    }
    tmp = fieldrand(360) - 180;
    r = tmp / 57.295776f;
    speed = 10.0f;
    life = fieldrand(600) + 630;
    if (type != 3) {
        pos[0] = fieldrand(12000);
        pos[1] = fieldrand(12000);
    } else {
        pos[0] = fieldrand(5000);
        pos[1] = fieldrand(5000);
        pos[0] -= 2500.0f;
        pos[1] -= 2500.0f;
    }
    alpha = 0.0f;
    rot[2] = r;
    sleep = 0;
    if (type == 3) {
        rot[0] = 1.0471976f;
        rot[1] = 0.0f;
        rot[2] = 0.0f;
        life = 1;
    }
    if (type == 0 || type == 2) {
        tobjSeLoopStart(pos);
    }
}

void TOBJ::Draw()
{
    ccSubstSearchResult result;
    ccCoord* coord;
    float dogPos[4];
    float dogRot[4];

    if (sleep) {
        return;
    }
    anm->AnimateForward();
    if (type == 4) {
        dog[0]->AnimateForward();
        dog[1]->AnimateForward();
    }
    if (type == 0) {
        SetTp(anm, 0.8f);
    } else {
        SetTp(anm, 1.0f);
    }
    if (life > 100 && alpha < 1.0f) {
        alpha += 0.01f;
        if (type == 0 || type == 2) {
            if (alpha > 0.8f) {
                alpha = 0.8f;
            }
        } else {
            if (alpha > 1.0f) {
                alpha = 1.0f;
            }
        }
        anm->localtp = alpha;
        if (type == 4) {
            dog[0]->localtp = alpha;
            dog[1]->localtp = alpha;
        }
    }
    if (life < 100) {
        alpha -= 0.01f;
        if (alpha < 0.0f) {
            alpha = 0.0f;
        }
        anm->localtp = alpha;
        if (type == 4) {
            dog[0]->localtp = alpha;
            dog[1]->localtp = alpha;
        }
    }
    if (type != 3) {
        anm->SetMatrix_PosRotZYX(pos, rot);
        if (type == 4) {
            dogRot[0] = rot[0];
            dogRot[1] = 0.0f;
            dogRot[2] = rot[2];
            result.num = 0;
            anm->GetSubstAdrs("OBJ_dummy_rei0", &result);
            coord = (ccCoord*)result.tbl[0].adrs;
            coord->UpdateLWMatrix();
            sceVu0CopyVector(dogPos, coord->lwMatrix[3]);
            dog[0]->SetMatrix_PosRotZYX(dogPos, dogRot);
            result.num = 0;
            anm->GetSubstAdrs("OBJ_dummy_rei1", &result);
            coord = (ccCoord*)result.tbl[0].adrs;
            coord->UpdateLWMatrix();
            sceVu0CopyVector(dogPos, coord->lwMatrix[3]);
            dog[1]->SetMatrix_PosRotZYX(dogPos, dogRot);
        }
    } else {
        rot[0] = 1.0471976f;
        rot[1] = 0.0f;
        rot[2] = 0.0f;
        anm->SetMatrix_PosRotZYX(pos, rot);
    }
    if ((type == 0 || type == 2 || type == 4) && alpha != 0.0f) {
        tobjSeLoop(pos, alpha);
    }
    if (clip == 0) {
        ccDrawEnv::active->shadowLength = 3.0f * pos[2];
        SetShadowAlpha(ccDrawEnv::active, alpha);
        SetShadowPacket(ccDrawEnv::active, worldman->shadow2);
        anm->Draw();
        if (type == 4) {
            dog[0]->Draw();
            dog[1]->Draw();
        }
        SetShadowPacket(ccDrawEnv::active, worldman->shadow);
    }
}

#ifdef NON_MATCHING
// Registers: the game moves the VU0 result into a0 and sign-extends it there;
// ours moves it into v1 first.
void TOBJ::Move()
{
    ccMaterial* mat;
    int tmp;
    float add[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    float lp[4];
    float h;
    float tp[4];
    static float u = 0.0f;
    static float v = 0.0f;

    if (sleep) {
        sleep--;
        return;
    }
    switch (type) {
    case 0:
    case 2:
    case 4:
        add[0] = speed * sinf(r);
        add[1] = -speed * cosf(r);
        sceVu0AddVector(pos, pos, add);
        ccTransPosW2P(lp, pos);
        ccTransPosP2W(pos, lp);
        clip = 0;
        if (sqrt(lp[0] * lp[0] + lp[1] * lp[1]) > 19200.0) {
            clip = 1;
        }
        h = worldman->GetHeight(pos[0], pos[1]);
        if (h > 0.0f) {
            pos[2] = 2400.0f + h;
        } else {
            pos[2] = 2400.0f;
        }
        break;
    case 1:
        clip = 0;
        mat = (ccMaterial*)ccs->GetSubstAdrsF("MAT_sft2clo1", 0);
        mat->v = Ftoi12(u) - mat->chunk->cropV;
        u += 0.003f;
        if (u > 1.0f) {
            u -= 1.0f;
        }
        mat = (ccMaterial*)ccs->GetSubstAdrsF("MAT_sft2clo2", 0);
        mat->v = Ftoi12(v) - mat->chunk->cropV;
        v += 0.0015f;
        if (v > 1.0f) {
            v -= 1.0f;
        }
        ccTransPosW2P(lp, pos);
        ccTransPosP2W(pos, lp);
        h = worldman->GetHeight(pos[0], pos[1]);
        if (h > 0.0f) {
            pos[2] = 4000.0f + h;
        } else {
            pos[2] = 4000.0f;
        }
        break;
    case 3:
        clip = 0;
        ccTransPosW2P(lp, pos);
        ccTransPosP2W(pos, lp);
        h = worldman->GetHeight(pos[0], pos[1]);
        if (h > 0.0f) {
            pos[2] = 6000.0f + h;
        } else {
            pos[2] = 6000.0f;
        }
        break;
    }
    life--;
    if (life == 0) {
        r = (int)(fieldrand(360) - 180) / 57.295776f;
        rot[2] = r;
        life = fieldrand(500) + 230;
        alpha = 0.0f;
        sceVu0CopyVector(pos, plw.pw->pos);
        tmp = fieldrand(15000) - 7500;
        pos[0] = pos[0] + tmp;
        tmp = fieldrand(15000) - 7500;
        pos[1] = pos[1] + tmp;
        h = worldman->GetHeight(pos[0], pos[1]);
        if (h > 0.0f) {
            pos[2] = 2400.0f + h;
        } else {
            pos[2] = 2400.0f;
        }
        if (type == 1) {
            pos[2] += 1600.0f;
            rot[2] = 0.0f;
            tp[0] = pos[0];
            tp[1] = pos[1];
            rot[0] = ccGetDirc(tp, lp);
            rot[0] = rot[0] / 4.0f;
            tp[0] = pos[0];
            tp[1] = pos[2];
        }
        if (type == 3) {
            sceVu0CopyVector(pos, plw.pw->pos);
            tmp = fieldrand(4000);
            pos[0] = pos[0] + (tmp - 2000.0f);
            tmp = fieldrand(4000);
            pos[1] = pos[1] + (tmp - 2000.0f);
        }
        sleep = fieldrand(100) + 30;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/source/tobj/Move__4TOBJFv.s")
#endif

BIRD::BIRD()
{
    clump = 0;
}

BIRD::~BIRD()
{
    delete clump;
}

void BIRD::Init(ccStream* ccs, char* name, int t)
{
    type = t;
    clump = new ccClump((ccClumpChunk*)ccs->GetChunkAdrsF(name, 0));
    step = 0.031415928f;
    rot = 3.1415927f;
    center = -200.0f;
    bank = 0.785f;
    startpos[0] = 24000.0f;
    startpos[1] = 24000.0f;
    startpos[2] = 800.0f;
    pos[0] = startpos[0];
    pos[1] = startpos[1];
    pos[2] = startpos[2];
}

void BIRD::SetPos(float x, float y)
{
    startpos[0] = x;
    startpos[1] = y;
    pos[0] = startpos[0];
    pos[1] = startpos[1];
}

void BIRD::Draw()
{
    clump->Draw();
}

void BIRD::Move()
{
    int x;
    int y;
    float add[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    float rot2[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
    float lp[4];

    x = 20.0f * sinf(rot);
    y = -20.0f * cosf(rot);
    add[0] = x;
    add[1] = y;
    ccTransPosW2P(lp, pos);
    ccTransPosP2W(pos, lp);
    sceVu0AddVector(pos, pos, add);
    clip = 0;
    if (sqrt(lp[0] * lp[0] + lp[1] + lp[1]) > 9600.0) {
        clip = 1;
    }
    rot2[2] = rot;
    clump->SetMatrix_PosRotZYX(pos, rot2);
    rot += step;
    if (step > 0.0f) {
        if (rot >= 3.1415927f) {
            rot -= step;
            step = -0.031415928f;
            pos[0] = startpos[0];
            pos[1] = startpos[1];
            pos[2] = startpos[2];
        }
    } else {
        if (rot <= -3.1415927f) {
            rot -= step;
            step = 0.031415928f;
            pos[0] = startpos[0];
            pos[1] = startpos[1];
            pos[2] = startpos[2];
        }
    }
}
