#line 2 "C:\\usr\\rpg\\progv1\\source\\kyviaGomora3.cpp"
#include "source/kyviaGomora.h"
#include "source/kyviaCore.h"
#include "source/calc.h"
#include "stdlib.h"
#include "source/sndlib.h"
#include "source/particle.h"
#include "system/system.h"
#include "source/party.h"
#include "source/menu.h"
#include "source/gamectrl.h"
#include "source/bosscam.h"
#include "system/libccs2.h"
#include "system/libccs.h"
#include "source/player.h"
#include "math.h"
#include "source/common.h"
#include "source/effect.h"
#include "source/skill.h"

void ccThkyviaGomora3Delete(void*);

struct Vec4 {
    float v[4];
};

inline void CopyVec4(float* d, float* s)
{
    *(Vec4*)d = *(Vec4*)s;
}

static char* kyviaGomora3AnmTbl[15] = {
    "ANM_ex0gnut0", "ANM_ex0gdmg0", "ANM_ex0gdmg0", "ANM_ex0gmag0", "ANM_ex0gmag0", 0, 0, 0, 0, 0, 0, "ANM_ex0gnut0", 0, 0, "ANM_ex0gmag0",
};

void kyviaGomora3::InitData()
{
    StFlg = 1;
    Alpha = 0.0f;
    endFlg = 1;
    NO = 0;
    time = 0.0f;
    timeCount = 0.005f;
    timeFlg = 0;
    timeMode = 1;
    state = 2;
    CorePos = 0;
    EnyFlg = 1;
    Enyint = 0;
    Enyfloat = 0.0f;
    AFcou = 0;
    AFtiming = 1;
    TmpAtkFlg = 0;
    AtkFlg = 0;
    ZERO_VECTOR(SpVec1);
    ZERO_VECTOR(SpVec2);
    ZERO_VECTOR(SpVec3);
    ZERO_VECTOR(SpVec4);
    ZERO_VECTOR(AtkVec1);
    ZERO_VECTOR(AtkVec2);
    ZERO_VECTOR(AtkVec3);
    ZERO_VECTOR(AtkVec4);
    ZERO_VECTOR(AtkVec5);
    ZERO_VECTOR(AtkVec6);
    ZERO_VECTOR(AtkVec7);
    ZERO_VECTOR(AtkVec8);
    ZERO_VECTOR(OffSet);
    OffSet[2] = 200.0f;

    SetBaseParam(ccGetBossParam(17), &param);

    t.color = 0x7B7B31;
    t.colorAlpha = 30.0f;
    t.colorSpd = 0.0f;
    t.maxFrame = 80.0f;
    t.transparency = 0.5f;
    t.transSpd = -0.02f;
    ZERO_VECTOR(HitOffSet);
    HitOffSet[2] = -200.0f;
}

kyviaGomora3::kyviaGomora3()
{
    InitData();
    actAnmTbl = kyviaGomora3AnmTbl;
    ZERO_VECTOR(pos);
    ZERO_VECTOR(dirc);
    dirc[0] = 1.5707964f;
    ccsc = ccStream::GetCCSAdrs("x03");
    clump = 0;
    anm = new ccAnm;
    anm->SetAnm(ccsc, "ANM_ex0gnut0", 0);
    ChangeAction(0, 0, 4);
    anmw = new ccAnm;
    anmw->SetAnm(ccscEff, "ANM_xx11wave", 0);
    InitAfterImage(anm, 40);
    bossCamSW = 0;
}

typedef kyviaGomora3 KyviaGomora;
enum { KyviaStage = 3 };

kyviaGomora3::~kyviaGomora3()
{
    if (clump) {
        delete clump;
    }

    delete anm;
    delete anmw;
}

void kyviaGomora3::MoveGomora()
{
    if (timeFlg) {
        if (time > 1.0f) {
            time = 0.0f;
            timeMode++;
        }

        switch (timeMode) {
        case 1:
            MoveSpline(SpVec1, SpVec1, SpVec2, SpVec3, 0.0f);
            endFlg = 0;
            break;

        case 2:
            MoveSpline(SpVec1, SpVec2, SpVec3, SpVec4, 0.0f);
            endFlg = 0;
            break;

        case 3:
            MoveSpline(SpVec2, SpVec3, SpVec4, SpVec4, 0.0f);
            endFlg = 0;
            break;

        case 4:
            SetSpPoint();
            timeMode = 1;
            endFlg = 0;
            break;
        }

        time += timeCount;
    }
}

#include "source/kyviaGomoraEarly.inc"
