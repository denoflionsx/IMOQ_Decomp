#line 2 "C:\\usr\\rpg\\progv1\\source\\kyviaCore2.cpp"

#include "source/kyviaCore.h"
#include "source/kyviaGomora.h"
#include "source/calc.h"
#include "source/sndlib.h"
#include "stdlib.h"
#include "math.h"
#include "source/gamectrl.h"
#include "source/party.h"
#include "source/camera.h"
#include "system/system.h"
#include "source/menu.h"
#include "source/bosscam.h"
#include "system/libcc3d.h"
#include "system/libccs.h"
#include "source/world_man.h"
#include "source/eventarea.h"
#include "source/player.h"
#include "source/common.h"
#include "source/effect2.h"
#include "source/skill.h"

void ccThkyviaCore2Delete(void*);

static char* kyviaCore2AnmTbl[18] = {
    "ANM_ex0cnut0", "ANM_ex0cdmg0", "ANM_ex0cdmg0", "ANM_ex0cmag0", "ANM_ex0cmag0", 0, 0, 0, 0, 0, 0, 0, "ANM_ex0cnut0", 0, "ANM_ex0cdwn0", 0, "ANM_ex0cnut0",
    "ANM_ex0cnut0",
};

void kyviaCore2::InitData()
{
    int no;
    StFlg = 1;
    Alpha = 0.0f;
    endFlg = 1;
    NO = 0;
    time = 0.0f;
    timeCount = 0.005f;
    timeFlg = 1.0f;
    timeMode = 1;
    NowGomoraNum = -1;
    Gomorahold = 0;
    CoreState = 0;
    GomoraMeter = 40;
    GomoraLock = 1;
    DmgCount = 0;
    ThinkProccess = 0;
    ImgFlg = 0;
    AFcou = 0;
    AFtiming = 6;
    DmgWait = 0;
    Dmgtime = 30;
    AtkMeter = 30;
    ThinkLock = 0;
    FadeFlg = 1;
    GomoraMode = 3;
    kAtkFlg = 0;
    for (no = 0; no < 5; no++) {
        GomoraFlg[no] = 0;
    }

    ZERO_VECTOR(SpVec1);
    ZERO_VECTOR(SpVec2);
    ZERO_VECTOR(SpVec3);
    ZERO_VECTOR(SpVec4);
}

void kyviaCore2::ResetData()
{
    StFlg = 1;
    Alpha = 0.0f;
    endFlg = 1;
    NO = 0;
    time = 0.0f;
    timeCount = 0.005f;
    timeFlg = 1.0f;
    timeMode = 1;
    NowGomoraNum = -1;
    CoreState = 0;
    GomoraMeter = 40;
    GomoraLock = 1;
    DmgCount = 0;
    ImgFlg = 0;
    AFcou = 0;
    DmgWait = 0;
    Dmgtime = 30;
    AtkMeter = 30;
    ThinkLock = 0;
    FadeFlg = 1;
}

typedef kyviaCore2 KyviaCore;
typedef kyviaGomora2 KyviaGomora;

#define KYVIA_STAGE 2

kyviaCore2::kyviaCore2()
{
    KyviaGomora* slv;
    int i;

    InitData();
    SetBaseParam(ccGetBossParam(13), &param);
    actAnmTbl = kyviaCore2AnmTbl;

    OffDraw();
    ((ccChar*)plw.pw)->GetPos(pos);
    ZERO_VECTOR(dirc);
    sceVu0CopyVector(bodyHit.pos, pos);
    bodyHit.radius = base->width;
    bodyHit.height = base->height;
    bodyHit.type = base->type;
    bodyHit.SetHitSW(bodyHitSW);

    ccsc = ccStream::GetCCSAdrs("x02");
    clump = 0;
    anm = new ccAnm;
    anm->SetAnm(ccsc, "ANM_ex0cnut0", 0);
    ChangeAction(0, 0, 4);
    anmw = new ccAnm;
    anmw->SetAnm(ccscEff, "ANM_xx11wave", 0);
    bossCamSW = 0;

    t.color = 0x7B7B31;
    t.colorAlpha = 30.0f;
    t.colorSpd = 0.0f;
    t.maxFrame = 80.0f;
    t.transparency = 0.5f;
    t.transSpd = -0.02f;
    InitAfterImage(anm, 80);

    slaveNum[0] = 5;
    slaveCtrl[0] = new KyviaGomora[5];
    slv = (KyviaGomora*)slaveCtrl[0];
    for (i = 0; i < 5; i++) {
        slv->SetMaster(this, i);
        slv->state = 2;
        slv->LifeFlg = &GomoraFlg[i] != 0;
        slv++;
    }
}

kyviaCore2::~kyviaCore2()
{
    if (clump) {
        delete clump;
    }

    delete anm;
    delete anmw;

    delete[] (KyviaGomora*)slaveCtrl[0];
}

#include "source/kyviaCoreEarly.inc"
