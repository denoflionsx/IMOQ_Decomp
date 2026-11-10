#define CCCHAR_ENEMY_PARAM
#define CCCHAR_BOSS_PARAM
#define ENTRYAFTERIMAGE_T_CTOR
#include "include_asm.h"
#include "libvu0.h"
#include "source/areabk0.h"
#include "source/boss.h"
#include "source/bosscam.h"
#include "source/calc.h"
#include "source/camera.h"
#include "source/gamectrl.h"
#include "source/kyviaCore.h"
#include "source/menu.h"
#include "source/particle.h"
#include "source/party.h"
#include "source/player.h"
#include "source/skill.h"
#include "source/sndlib.h"
#include "source/world_man.h"
#include "system/fade.h"
#include "system/libcc3d.h"
#include "system/libccs.h"
#include "system/libccs2.h"
#include "system/syshelper.h"
#include "system/thread.h"
#include "math.h"
#include "stdlib.h"

extern int compulsionGameOver;
extern ccChar* cmndPcRoot;
extern ccParticleGeneratorParam KyviaDmgGenerator[];
extern ccParticleGeneratorParam KyviaGenerator[];
extern ccParticleGeneratorParam MissileSmokeGenerator[];
extern ccParticleForceFieldParam MissileSmokeForceField[];
extern ccParticleForceFieldParam KyviaGeneratorForceField[];
extern ccParticleForceFieldParam KyviaDmgGeneratorForceField[];

void ccClearSpcCondition();
void ccSeOnNote(int code, char note);
int ccBossEffMagicalBallCreate(float r, float* pos, ccBossBlur* blur, int (*func)(float*, int));
int ccBossEffMeteoriteMissileCreate(float (*pos)[4], float r, int n, int type, int (*func)(float*), ccBossCam* cam);

// Inferred inline APIs; the names are ours.
static inline void SetForbid(short f, ccMenuCtrl* m)
{
    m->forbid = f;
}

// Inferred inline API; the name is ours.
static inline void StopBoss(ccBoss* boss)
{
    boss->SpdDown(0.0f, 5.0f);
}

// Inferred inline API; the name is ours.
static inline float XrotOf(ccBossCam* cam)
{
    return cam->Xrot;
}

// Inferred inline API; the name is ours.
static inline void SetCursolOff(short f, ccMenuCtrl* m)
{
    m->cursolOff = f;
}

inline void SetSyncPos(ccParticleGenerator* gp, float* p)
{
    gp->syncPosType = 0;
    gp->syncPos = p;
}

inline void CopyPosOf(float* d, ccChar* c)
{
    sceVu0CopyVector(d, c->pos);
}

inline void CopyWorldPos(float* d, ccCoord* c)
{
    c->UpdateLWMatrix();
    sceVu0CopyVector(d, c->lwMatrix[3]);
}

static inline void SetInitLock(ccBossCam* c, unsigned char f)
{
    c->InitLock = f;
}

// Opens a boss menu stream. The name is ours.
static inline void OpenBossMenu(ccMenuCtrl* m, int stream, int flag)
{
    m->streamNum = stream;
    m->streamFlag = flag;
    m->openReqNum = 0x104A;
    m->mode = 0;
    m->firstTime = 1;
}

static inline short HPOf(ccChar* c)
{
    return c->HP;
}

static inline void SetBossCamMode(ccBoss* b, int m)
{
    b->bossCam->SetMode(m, 0.0f, 0, 0);
}

// Inferred inline API; the name is ours.
static inline void SetCamRotXLimit(ccBoss* b)
{
    b->bossCam->SetRotXLimit(0.6f);
}

static inline void SetDammyCam(kyviaCore* c, ccBossCam* cam)
{
    c->DammyBossCam = cam;
}

// Inferred inline API; the name is ours.
static inline void SetPause(ccParticleGenerator* gp, int f)
{
    gp->pauseFlag = f;
}

// Inferred inline API; the name is ours.
static inline void SetDistSW(ccParticleGenerator* gp, int f)
{
    gp->distSW = f;
}

static inline void SetZrotControl(ccBossCam* c, unsigned char f)
{
    c->ZrotControlFlg = f;
}

static inline void SetAtkFlg(kyviaCore* c, short f)
{
    c->kAtkFlg = f;
}

class ccAnm;
class ccBufferSampling;
class ccClump;
class ccCoord;
class ccParticleGenerator;

class ccBossBlur {
public:
    /* 0x00 */ ccLayer* m_defLayer;
    /* 0x04 */ ccLayer* m_setLayer;
    /* 0x08 */ ccBufferSampling* m_bs;
    /* 0x0C */ float m_scale;
    /* 0x10 */ float m_endScale;
    /* 0x14 */ float m_rot;
    /* 0x18 */ float m_endRot;
    /* 0x1C */ unsigned int m_abgr;
    /* 0x20 */ unsigned int m_endAbgr;
    /* 0x24 */ int m_enabled;
    /* 0x28 */ int m_exit;
    /* 0x2C */ void (*m_func)(float*, float*, unsigned int*);

    void Enable()
    {
        m_enabled = 1;
        m_exit = 0;
    }
    void Disable()
    {
        m_enabled = 0;
        m_endScale = m_scale;
        m_endRot = m_rot;
        m_endAbgr = m_abgr;
    }
    void SetAbgr(unsigned int abgr)
    {
        m_abgr = abgr;
    }
    void SetScale(float scale)
    {
        m_scale = scale;
    }
}; /* size 0x30 */

class ccBossEffCinemaFade;

class ccBossEffManager {
public:
    /* 0x0000 */ ccBossEffCinemaFade* m_cinema;
    /* 0x0004 */ ccBossBlur m_blur;
};

extern ccBossEffManager* _g_bossEffManager;

// Full-screen lightning flash. The name is ours.
static inline void ThunderFlash(int t, int c)
{
    scFadeDef->EntryFlash(t, c, 0.0f, 0.0f, 512.0f, 384.0f);
}

// Inferred inline API; the name is ours.
static inline int CheckFadeOf(int id)
{
    return scFadeDef->CheckFade(id);
}

class ThunderData {
public:
    /* 0x00 */ float DefaultAngle;
    /* 0x04 */ float RandAngle;
    /* 0x08 */ int DefaultScale;
    /* 0x0C */ int RandScale;
    /* 0x10 */ int Mode;
    /* 0x14 */ unsigned char EFF_SW;
    /* 0x20 */ sceVu0FVECTOR RndPoint;
    /* 0x30 */ sceVu0FVECTOR OffSet;
}; /* size 0x40 */

class ccBossEffThunderbolt : public ccIBossEff {
public:
    /* 0x010 */ sceVu0FVECTOR CenterPos;
    /* 0x020 */ sceVu0FVECTOR TopPos;
    /* 0x030 */ sceVu0FVECTOR* Spot;
    /* 0x034 */ sceVu0FVECTOR* Pos;
    /* 0x038 */ sceVu0FVECTOR* Scale;
    /* 0x03C */ int TopRange;
    /* 0x040 */ int BottomRange;
    /* 0x044 */ int Thunder_Mode;
    /* 0x048 */ signed short Num;
    /* 0x04A */ unsigned char flg;
    /* 0x04B */ unsigned char flg2;
    /* 0x04C */ signed short* BreakPoint;
    /* 0x050 */ int hoge;
    /* 0x060 */ ThunderData DefaultData;
    /* 0x0A0 */ float DefaultAngle;
    /* 0x0A4 */ float RandAngle;
    /* 0x0A8 */ int DefaultScale;
    /* 0x0AC */ int RandScale;
    /* 0x0B0 */ sceVu0FVECTOR RndPoint;
    /* 0x0C0 */ sceVu0FMATRIX SpMat;
    /* 0x100 */ ccStream* Effccsc;
    /* 0x104 */ ccClump* EffCmp;
    /* 0x108 */ int Time;
    /* 0x10C */ unsigned char EndFlg;
}; /* size 0x110 */

int ccBossEffThunderboltCreate(float* vec, int time, int ran, short num, ThunderData* dat);
ccIBossEff* ccGetBossEffAdrs(int id);

class HeDataSet {
public:
    /* 0x00 */ ccBossBlur* blur;
    /* 0x04 */ ccBossCam* bossCam;
    /* 0x08 */ void (*cbFunc)(ccChar*);
    /* 0x0C */ ccChar* target;
    /* 0x10 */ int KyviaLV;
}; /* size 0x14 */

int HellSpecialExpressCreate(float* pos, HeDataSet* data);

class ccBossKyvia04 : public ccBoss {
public:
    /* 0x29350 */ ccBossEffCinemaFade* CinemaFade;
    /* 0x29354 */ ccClump* clumpx;
    /* 0x29358 */ ccClump* clumpw;
    /* 0x2935C */ ccAnm* anmw;
    /* 0x29360 */ ccAnm* DiscAnm;
    /* 0x29370 */ sceVu0FVECTOR DiscPos;
    /* 0x29380 */ signed short DiscLV;
    /* 0x29382 */ signed short DiscMaxLV;
    /* 0x29390 */ sceVu0FVECTOR CamPos;
    /* 0x293A0 */ sceVu0FVECTOR dummypos;
    /* 0x293B0 */ sceVu0FVECTOR tesPOS;
    /* 0x293C0 */ sceVu0FVECTOR tesDIRC;
    /* 0x293D0 */ sceVu0FVECTOR SndPOS_L;
    /* 0x293E0 */ sceVu0FVECTOR SndPOS_R;
    /* 0x293F0 */ int AtkPatMode;
    /* 0x29400 */ sceVu0FVECTOR LPos;
    /* 0x29410 */ sceVu0FVECTOR LOffset;
    /* 0x29420 */ sceVu0FVECTOR LPoint[6];
    /* 0x29480 */ sceVu0FVECTOR LChar[3];
    /* 0x294B0 */ sceVu0FVECTOR LBpos[3];
    /* 0x294E0 */ sceVu0FVECTOR LBposSub[3];
    /* 0x29510 */ ccParticleGenerator* gp;
    /* 0x29514 */ ccParticleGenerator* Bgp[3];
    /* 0x29520 */ ccParticleGenerator* Bgp2[3];
    /* 0x2952C */ float Btime;
    /* 0x29530 */ float AddTime;
    /* 0x29534 */ float SubBtime;
    /* 0x29538 */ int ThunderType;
    /* 0x2953C */ int ThunderTime;
    /* 0x29540 */ ThunderData dat;
    /* 0x29580 */ ThunderData Sdat;
    /* 0x295C0 */ signed short T_NUM;
    /* 0x295C4 */ int T_Range;
    /* 0x295C8 */ ccParticleGenerator* ThunderGp;
    /* 0x295CC */ int MaxHP;
    /* 0x295D0 */ int SwitchHp;
    /* 0x295D4 */ int HpProccess;
    /* 0x295D8 */ int DmgAnmFlg;
    /* 0x295E0 */ sceVu0FVECTOR DedDmgVec;
    /* 0x295F0 */ sceVu0FVECTOR DeadSetPos;
    /* 0x29600 */ ccParticleGenerator* DmgGp[4];
    /* 0x29610 */ ccParticleGenerator* DeadGp;
    /* 0x29614 */ ccParticleGenerator* RebirthGp[6];
    /* 0x2962C */ float CamRotX;
    /* 0x29630 */ unsigned char EffCameraFlg;
    /* 0x29640 */ sceVu0FVECTOR MoveTransfer;
    /* 0x29650 */ float Z;
    /* 0x29654 */ float Y;
    /* 0x29658 */ float X;
    /* 0x29660 */ sceVu0FMATRIX Atk_mat;
    /* 0x296A0 */ sceVu0FVECTOR Atk_vec;
    /* 0x296B0 */ sceVu0FVECTOR QuakeVector;
    /* 0x296C0 */ int timeMode;
    /* 0x296C4 */ int BeamCount;
    /* 0x296D0 */ sceVu0FVECTOR SPoint;
    /* 0x296E0 */ kyviaCore* SlaveCore;
    /* 0x296F0 */ sceVu0FVECTOR CoreAppearPos[4];
    /* 0x29730 */ int CoreLvCount;
    /* 0x29740 */ sceVu0FVECTOR WallPos[4];
    /* 0x29780 */ sceVu0FVECTOR WallPos2[4];
    /* 0x297C0 */ ccParticleGenerator* WallGp[4];
    /* 0x297D0 */ ccParticleGenerator* WallGp2[4];
    /* 0x297E0 */ ccParticleGenerator* CoreAppGp[4];
    /* 0x297F0 */ ccParticleGenerator* CoreAppGp2[4];
    /* 0x29800 */ int WallGpFlg;
    /* 0x29810 */ ENTRYAFTERIMAGE_T t;
    /* 0x29860 */ unsigned char StFlg;
    /* 0x29864 */ int AFcou;
    /* 0x29868 */ int AFtiming;
    /* 0x2986C */ unsigned int DefaultARGB;
    /* 0x29870 */ unsigned int ExARGB;
    /* 0x29874 */ ccCoord* coord;
    /* 0x29878 */ signed short WaitDiscCount;
    /* 0x2987A */ unsigned char LiveFlg;
    /* 0x2987B */ unsigned char FightFlg;
    /* 0x2987C */ signed short NowPoint;
    /* 0x2987E */ signed short MaxPoint;
    /* 0x29880 */ int StageID;
    /* 0x29884 */ int FadeNum;


    static kyviaCore* CORE_THIS;
    static ccBossKyvia04* KYVIATHIS;

    ccBossKyvia04(int kLv);
    ~ccBossKyvia04();
    void Action();
    void DeadKyviaVoice();
    void DeadKyviaCam();
    void Move();
    void DeadCheck();
    void InitWallGpStart();
    void KyviaSwitchActionPattern();
    void TogetherCharPos(float* Pos, int ExFlg);
    static void Kyvia_HellE_Damage(ccChar* target);
    int CheckCorePoint();
    ccChar* KyviaRndTarget();
    void SwitchGateON(int n);
    void HellE_Atk();
    int KyviaScene();
    void Skill_Atk();
    void BIGMegidFlame();
    void DeadKyviaRipus();
    void SwitchGateOFF(int n);
    void Main();
    void Think();
    void SwitchActionPattern();
    void SwitchDeadCheck();
    void CheckDiscMove();
    int CheckDmgSmokeEff();
    static int KyviaMagicDamage(float* pos);
    void SetBPos();
    void HandAtk();
    void LightAtk();
    void MegidFlame();
    void Slave();
    void ThunderboltAtk();
    void ThunderDmg();
    unsigned char ThunderSound();
    static int KyviaMagicalBallDamage(float* pos, int n);
    void MagicBallAtk();
    int EntrySlave(int sn, int on);
}; /* size 0x29890 */
typedef char check_size_ccBossKyvia04[sizeof(ccBossKyvia04) == 0x29890 ? 1 : -1];






static signed short Skill_KYVIA_VARIOUS[7] = { 0x9C, 0x9D, 0x9E, 0x9F, 0xA0, 0xA1, 0xA2 };
static char* Kyvia04AnmTbl[24] = {
    "ANM_ex04nut0", "ANM_ex04dmg0", "ANM_ex04dmg0", "ANM_ex04nut0", "ANM_ex04nut0", "ANM_ex04nut0", 0, 0, 0, 0, 0, 0,
    "ANM_ex04nut0", 0, "ANM_ex04atc0", 0, 0, 0, 0, 0, "ANM_ex04nut0", "ANM_ex04nut0", "ANM_ex04nut0", "ANM_ex04nut0",
};
static char* Kyvia04AnmTbl_EX[24] = {
    "ANM_ex04nut1", "ANM_ex04dmg0", "ANM_ex04dmg0", "ANM_ex04atc0", "ANM_ex04atc0", "ANM_ex04atc0", 0, "ANM_ex04act0", 0, 0, 0, 0,
    "ANM_ex04nut0", 0, "ANM_ex04atc0", 0, 0, 0, 0, 0, "ANM_ex04atc0", "ANM_ex04atc0", "ANM_ex04atc0", "ANM_ex04atc0",
};

void ccThKyvia04Delete(void* bs)
{
    delete (ccBossKyvia04*)bs;
}
void ccThKyvia04(ccTscb* tscb)
{
    ccBossKyvia04* bs;

    tscb->name = "Kyvia04";
    bs = new ccBossKyvia04(4);
    tscb->func = ccThKyvia04Delete;
    tscb->tmng = bs;
    tscb->param[1] = (int)bs;
    do {
        tscb->Breath(1);
        bs->Main();
    } while (!bs->CheckExit());
    tscb->param[0] = 1;
    for (;;) {
        tscb->Breath(1);
    }
}
ccBossKyvia04::ccBossKyvia04(int kLv)
{
    ccDummyPosChunk* dmy;
    kyviaCore* slv;
    int i;
    int n;

    SetBaseParam(ccGetBossParam(15), &param);
    StFlg = 1;
    timeMode = 1;
    bossCam = 0;
    NowPoint = 1;
    MaxPoint = 1;
    WaitDiscCount = 0;
    LiveFlg = 1;
    AtkPatMode = 1;
    DmgAnmFlg = 0;
    WallGpFlg = 1;
    FightFlg = 0;
    DiscLV = 1;
    DiscMaxLV = 4;
    CoreLvCount = 0;
    AFcou = 0;
    AFtiming = 2;
    actAnmTbl = Kyvia04AnmTbl;
    OffExit();
    OnDraw();
    OnCheatHP();
    ClearVector(dirc);
    sceVu0CopyVector(bodyHit.pos, pos);
    bodyHit.radius = 400.0f;
    bodyHit.height = base->height;
    bodyHit.type = base->type;
    bodyHit.SetHitSW(bodyHitSW);
    ccsc = ccStream::GetCCSAdrs("x04");
    clump = 0;
    anm = new ccAnm;
    anm->SetAnm(ccsc, "ANM_ex04nut0", 0);
    ChangeAction(0, 0, 4);
    dmy = (ccDummyPosChunk*)worldman->eventmap->ccs->GetChunkAdrsF("DMY_marker01", 0);
    sceVu0CopyVector(dummypos, dmy->pos);
    ClearVector(pos);
    DiscAnm = ((EVENTAREAB8*)worldman->eventmap)->discAnm;
    InitBossCamera(250.0f, 700.0f);
    CamRotX = 0.13f;
    bossCam->Xrot = CamRotX;
    SetZrotControl(bossCam, 1);
    anmw = new ccAnm;
    anmw->SetAnm(ccsc, "ANM_ex0batc0", 0);
    transDist = 0;
    t.color = 0x525221;
    t.colorAlpha = 30.0f;
    t.colorSpd = 0.0f;
    t.maxFrame = 80.0f;
    t.transparency = 0.5f;
    t.transSpd = -0.02f;
    InitAfterImage(anmw, 40);
    InitStageEffect();
    DefaultARGB = 0x30808080;
    ExARGB = 0x70808080;
    bossBlur = &_g_bossEffManager->m_blur;
    bossBlur->Enable();
    bossBlur->SetScale(1.0f);
    bossBlur->SetAbgr(DefaultARGB);
    KYVIATHIS = this;
    slaveNum[0] = 1;
    slaveCtrl[0] = new kyviaCore[1];
    slv = (kyviaCore*)slaveCtrl[0];
    SlaveCore = slv;
    CORE_THIS = SlaveCore;
    for (i = 0; i < 1; i++) {
        SetDammyCam(slv, bossCam);
        slv->CoreInit(kLv);
        slv->SetMaster(this, i);
        slv->kAtkFlg = 0;
        slv++;
    }
    MaxHP = SlaveCore->maxHP;
    SwitchHp = MaxHP / 5;
    HpProccess = 0;
    QuakeVector[0] = 10.0f;
    QuakeVector[1] = 10.0f;
    QuakeVector[2] = 10.0f;
    for (n = 0; n < 4; n++) {
        DmgGp[n] = 0;
        WallGp[n] = 0;
        ClearVector(CoreAppearPos[n]);
        ClearVector(WallPos[n]);
        ClearVector(WallPos2[n]);
    }
    // Core appearance points and the gate walls on each floor.
    CoreAppearPos[0][0] = -576.0f;
    CoreAppearPos[0][1] = -9903.0f;
    CoreAppearPos[0][2] = 910.0f;
    CoreAppearPos[0][3] = 1.0f;
    CoreAppearPos[1][0] = -2975.0f;
    CoreAppearPos[1][1] = -7733.0f;
    CoreAppearPos[1][2] = 910.0f;
    CoreAppearPos[1][3] = 1.0f;
    CoreAppearPos[2][0] = -733.0f;
    CoreAppearPos[2][1] = -4163.0f;
    CoreAppearPos[2][2] = 900.0f;
    CoreAppearPos[2][3] = 1.0f;
    CoreAppearPos[3][0] = 145.0f;
    CoreAppearPos[3][1] = -2176.0f;
    CoreAppearPos[3][2] = 900.0f;
    CoreAppearPos[3][3] = 1.0f;
    WallPos[0][0] = -1633.0f;
    WallPos[0][1] = -9180.0f;
    WallPos[0][2] = 1000.0f;
    WallPos[0][3] = 1.0f;
    WallPos2[0][0] = -1205.0f;
    WallPos2[0][1] = -8812.0f;
    WallPos2[0][2] = 1000.0f;
    WallPos2[0][3] = 1.0f;
    WallPos[1][0] = -3061.0f;
    WallPos[1][1] = -6186.0f;
    WallPos[1][2] = 1000.0f;
    WallPos[1][3] = 1.0f;
    WallPos2[1][0] = -2593.0f;
    WallPos2[1][1] = -6346.0f;
    WallPos2[1][2] = 1000.0f;
    WallPos2[1][3] = 1.0f;
    WallPos[2][0] = -720.0f;
    WallPos[2][1] = -3601.0f;
    WallPos[2][2] = 1000.0f;
    WallPos[2][3] = 1.0f;
    WallPos2[2][0] = 16.0f;
    WallPos2[2][1] = -4126.0f;
    WallPos2[2][2] = 1000.0f;
    WallPos2[2][3] = 1.0f;
    DeadSetPos[0] = 7.0f;
    DeadSetPos[1] = -1545.0f;
    DeadSetPos[2] = 1000.0f;
    DeadSetPos[3] = 1.0f;
}
ccBossKyvia04::~ccBossKyvia04()
{
    if (clump) {
        delete clump;
    }
    delete anm;
    delete anmw;
    delete[] (kyviaCore*)slaveCtrl[0];
}
void ccBossKyvia04::Action()
{
    int Note;
    float dmyX;

    dmyX = 0.0f;
    switch (actNum) {
    case 0:
        break;
    case 1:
        switch (actProccess) {
        case 0:
            LockPlayer(0);
            if (CheckDmgSmokeEff() != -1) {
                actProccess = 1;
                DmgAnmFlg = 1;
                QuakeVector[0] = 10.0f;
                QuakeVector[1] = 10.0f;
                QuakeVector[2] = 10.0f;
                bossBlur->SetAbgr(ExARGB);
                ClearVector(LOffset);
                ClearVector(MoveTransfer);
                sceVu0CopyVector(LOffset, pos);
                ClearVector(Atk_vec);
                sceVu0UnitMatrix(Atk_mat);
                LOffset[1] -= 1050.0f;
                LOffset[2] += 1600.0f;
                Atk_vec[1] = -900.0f;
                bossCam->SetMode(5, 0.0f, 0, 0);
                Z = ccRandF(1.0f);
                sceVu0RotMatrixZ(Atk_mat, Atk_mat, Z);
                sceVu0ApplyMatrix(Atk_vec, Atk_mat, Atk_vec);
                sceVu0AddVector(Atk_vec, LOffset, Atk_vec);
                bossCam->SetFreeCamPosView(Atk_vec, LOffset);
                bossCam->Xrot = 0.0f;
            }
            else {
                actProccess = 50;
            }
            ccSeOn3DNote(0xBF, pos, 0x48);
            break;
        case 1:
            actProccess = 2;
            actCount = 0;
            break;
        case 2:
            if (anmStatus) {
                actProccess = 50;
                bossBlur->SetAbgr(DefaultARGB);
                bossCam->SetMode(6, 0.0f, 0, 0);
                bossCam->Xrot = CamRotX;
            }
            break;
        case 50:
            if (anmStatus) {
                bossCam->Xrot = CamRotX;
                ChangeAction(0, 0, 4);
                DmgAnmFlg = 0;
                UnlockPlayer();
            }
            break;
        }
        if (DmgAnmFlg) {
            bossCam->QuakeCam(QuakeVector);
        }
        SpdDown(0.0f, 5.0f);
        break;
    case 2:
        switch (actProccess) {
        case 0:
            Note = 65;
            Note += ccRand() % 5;
            ccSeOn3DNote(0xBF, pos, Note);
            actProccess++;
            affectPerson = this;
            affectType = 1;
            affectColorCnt = -10;
            affectColorRate = 70;
            affectColor = 0xFF;
            break;
        }
        affectColorCnt = -10;
        if (anmStatus) {
            affectColorFix = 0;
            affectColor = 0;
            affectColorRate = 0;
            ChangeAction(0, 0, 4);
            if (!FightFlg && SlaveCore->kDmgFlg == 4) {
                SlaveCore->kDmgFlg = 0;
            }
        }
        StopBoss(this);
        break;
    case 3:
        HandAtk();
        break;
    case 4:
        LightAtk();
        StopBoss(this);
        break;
    case 5:
        MegidFlame();
        SpdDown(0.0f, 5.0f);
        break;
    case 6:
        ThunderboltAtk();
        break;
    case 20:
        MagicBallAtk();
        break;
    case 21:
        HellE_Atk();
        break;
    case 22:
        BIGMegidFlame();
        break;
    case 23:
        Skill_Atk();
        break;
    case 11:
    case 12:
    case 13:
        break;
    case 14:
        switch (actProccess) {
        case 0:
            LockPlayer(0);
            ccMenu->dummyTarget = this;
            SetCursolOff(1, ccMenu);
            HP = SlaveCore->HP;
            DeadGp = 0;
            actProccess++;
            actCount = 0;
            ccSeOn3DNote(0xC0, pos, 48);
            scFadeDef->EntryFlash3(5, 5, 5, 0x80FFFFFF);
            bossBlur->SetAbgr(0x70808080);
            bossBlur->SetScale(1.02f);
            ccSqFade(0, 0, 30, 3);
            QuakeVector[0] = 20.0f;
            QuakeVector[1] = 10.0f;
            QuakeVector[2] = 20.0f;
            break;
        case 1:
            actCount++;
            if (actCount == 60) {
                if (DmgGp[0]) {
                    DmgGp[0]->ParticleKill();
                }
                if (DmgGp[1]) {
                    DmgGp[1]->ParticleKill();
                }
                if (DmgGp[2]) {
                    DmgGp[2]->ParticleKill();
                }
                if (DmgGp[3]) {
                    DmgGp[3]->ParticleKill();
                }
            }
            if (actCount == 11) {
                TogetherCharPos(DeadSetPos, 1);
            }
            if (actCount < 11) {
                DedDmgVec[0] += 5.0f;
            }
            if (actCount >= 135) {
                DedDmgVec[0] += 1.0f;
                DedDmgVec[1] -= 0.5f;
            }
            if (1.0f < 100.0f * XrotOf(bossCam)) {
                dmyX = XrotOf(bossCam) / 20.0f;
                dmyX = XrotOf(bossCam) - dmyX;
                bossCam->Xrot = dmyX;
            }
            DeadKyviaVoice();
            DeadKyviaCam();
            DeadKyviaRipus();
            DedDmgVec[2] -= 1.0f;
            DedDmgVec[1] += 4.0f;
            bossCam->QuakeCam(QuakeVector);
            if (SlaveCore->HP >= maxHP) {
                SlaveCore->HP = maxHP;
                actProccess++;
                actCount = 0;
            }
            else {
                SlaveCore->HP += 20;
            }
            HP = SlaveCore->HP;
            break;
        case 2:
            if (DeadGp) {
                DeadGp->ParticleKill();
            }
            DeadGp = 0;
            actProccess++;
            break;
        case 3:
            OnExit();
            UnlockPlayer();
            ccMenu->dummyTarget = 0;
            SetCursolOff(0, ccMenu);
            break;
        }
        break;
    default:
        ChangeAction(0, 0, 4);
        break;
    }
}
// Death cry: SE 0xBF/0xC0 at timed frames with varying notes.
void ccBossKyvia04::DeadKyviaVoice()
{
    if (actCount == 30) {
        ccSeOn3DNote(0xC0, pos, 60);
    }
    if (actCount == 50) {
        ccSeOn3DNote(0xC0, pos, 48);
    }
    if (actCount == 70) {
        ccSeOn3DNote(0xBF, pos, 72);
    }
    if (actCount == 90) {
        ccSeOn3DNote(0xBF, pos, 69);
    }
    if (actCount == 100) {
        ccSeOn3DNote(0xC0, pos, 69);
    }
    if (actCount == 120) {
        ccSeOn3DNote(0xBF, pos, 69);
    }
    if (actCount == 130) {
        ccSeOn3DNote(0xC0, pos, 58);
    }
    if (actCount == 150) {
        ccSeOn3DNote(0xC0, pos, 48);
    }
    if (actCount == 170) {
        ccSeOn3DNote(0xBF, pos, 72);
    }
    if (actCount == 190) {
        ccSeOn3DNote(0xBF, pos, 69);
    }
    if (actCount == 200) {
        ccSeOn3DNote(0xC0, pos, 65);
    }
    if (actCount == 220) {
        ccSeOn3DNote(0xBF, pos, 72);
    }
    if (actCount == 230) {
        ccSeOn3DNote(0xC0, pos, 61);
    }
    if (actCount == 250) {
        ccSeOn3DNote(0xC0, pos, 48);
    }
    if (actCount == 270) {
        ccSeOn3DNote(0xBF, pos, 72);
    }
    if (actCount == 290) {
        ccSeOn3DNote(0xBF, pos, 69);
    }
    if (actCount == 300) {
        ccSeOn3DNote(0xC0, pos, 72);
    }
    if (actCount == 320) {
        ccSeOn3DNote(0xBF, pos, 69);
    }
    if (actCount == 330) {
        ccSeOn3DNote(0xC0, pos, 72);
    }
}
// Death camera: two random orbit shots around the body, then a slow rise.
void ccBossKyvia04::DeadKyviaCam()
{
    if (actCount == 60) {
        bossBlur->SetAbgr(0x50808080);
        bossBlur->SetScale(1.02f);
        ClearVector(LOffset);
        ClearVector(MoveTransfer);
        sceVu0CopyVector(LOffset, pos);
        ClearVector(Atk_vec);
        sceVu0UnitMatrix(Atk_mat);
        LOffset[1] -= 1050.0f;
        LOffset[2] += 1600.0f;
        Atk_vec[1] = -1200.0f;
        bossCam->SetMode(5, 0.0f, 0, 0);
        Z = fabs(ccRandF(1.0f));
        sceVu0RotMatrixZ(Atk_mat, Atk_mat, Z);
        sceVu0ApplyMatrix(Atk_vec, Atk_mat, Atk_vec);
        sceVu0AddVector(Atk_vec, LOffset, Atk_vec);
        bossCam->SetFreeCamPosView(Atk_vec, LOffset);
    }
    if (actCount == 150) {
        ClearVector(LOffset);
        ClearVector(MoveTransfer);
        sceVu0CopyVector(LOffset, pos);
        ClearVector(Atk_vec);
        sceVu0UnitMatrix(Atk_mat);
        LOffset[1] -= 500.0f;
        LOffset[2] += 800.0f;
        Atk_vec[1] -= 2800.0f;
        Atk_vec[2] += 1000.0f;
        Z = -fabs(ccRandF(1.0f));
        sceVu0RotMatrixZ(Atk_mat, Atk_mat, Z);
        sceVu0ApplyMatrix(Atk_vec, Atk_mat, Atk_vec);
        sceVu0AddVector(Atk_vec, LOffset, Atk_vec);
        bossCam->SetFreeCamPosView(Atk_vec, LOffset);
    }
    if (actCount > 160) {
        Atk_vec[2] += 8.0f;
        bossCam->SetFreeCamPosView(Atk_vec, LOffset);
    }
}
// Death bursts around the body at fixed frames.
void ccBossKyvia04::DeadKyviaRipus()
{
    ccParticleGenerator* gp;
    float OffSet[4];
    float GpPos[4];

    if (actCount == 30) {
        ClearVector(OffSet);
        OffSet[1] = -700.0f;
        OffSet[2] = 1500.0f;
        sceVu0AddVector(GpPos, OffSet, pos);
        gp = new ccParticleGenerator(&KyviaGenerator[12], &KyviaGeneratorForceField[21], &KyviaGeneratorForceField[20], 0, 0);
        sceVu0CopyVector(gp->pos, GpPos);
        gp->distSW = 0;
        startParticleGenerator(gp);
    }
    if (actCount == 50) {
        ClearVector(OffSet);
        OffSet[1] = -700.0f;
        OffSet[2] = 1500.0f;
        sceVu0AddVector(GpPos, OffSet, pos);
        gp = new ccParticleGenerator(&KyviaGenerator[13], &KyviaGeneratorForceField[2], 0, 0, 0);
        sceVu0CopyVector(gp->pos, GpPos);
        gp->distSW = 0;
        startParticleGenerator(gp);
        gp = new ccParticleGenerator(&KyviaGenerator[14], &KyviaGeneratorForceField[2], 0, 0, 0);
        sceVu0CopyVector(gp->pos, GpPos);
        gp->distSW = 0;
        startParticleGenerator(gp);
    }
    if (actCount == 170) {
        ClearVector(OffSet);
        OffSet[1] = -700.0f;
        OffSet[2] = 1500.0f;
        sceVu0AddVector(GpPos, OffSet, pos);
        gp = new ccParticleGenerator(&KyviaGenerator[15], &KyviaGeneratorForceField[22], 0, 0, 0);
        sceVu0CopyVector(gp->pos, GpPos);
        gp->distSW = 0;
        startParticleGenerator(gp);
        gp = new ccParticleGenerator(&KyviaGenerator[16], &KyviaGeneratorForceField[21], &KyviaGeneratorForceField[20], 0, 0);
        sceVu0CopyVector(gp->pos, GpPos);
        gp->distSW = 0;
        startParticleGenerator(gp);
        gp = new ccParticleGenerator(&KyviaGenerator[16], &KyviaGeneratorForceField[20], 0, 0, 0);
        sceVu0CopyVector(gp->pos, GpPos);
        gp->distSW = 0;
        startParticleGenerator(gp);
    }
}
void ccBossKyvia04::Move()
{
    float spd;

    ccTransPosW2P(posP, pos);
    spd = moveSpd;
    if (spd != 0.0f) {
        posP[0] += spd * sinf(moveDirc);
        posP[1] -= spd * cosf(moveDirc);
    }
    sceVu0AddVector(posP, posP, moveVector);
    ccTransPosP2W(pos, posP);
    bodyHit.SetHitSW(bodyHitSW);
    if (bodyHitSW) {
        sceVu0CopyVector(bodyHit.pos, pos);
        if (bodyHit.CollisionDetection()) {
            sceVu0AddVector(pos, pos, bodyHit.offset);
            sceVu0AddVector(posP, posP, bodyHit.offset);
            sceVu0CopyVector(bodyHit.pos, pos);
        }
    }
}
void ccBossKyvia04::Main()
{
    int i;
    ccChar* ch;

    if (!exit) {
        CalcReal(0);
        CalcTargetInfo();
        ccTransPosW2P(centerPosP, centerPos);
        centerDist = ccGetDist(posP, centerPosP);
        centerDirc = ccGetDirc(posP, centerPosP);
        if (lockPlayer) {
            for (i = 0; i < 3; i++) {
                ch = ccPartyManager.memberChar[i];
                if (ccCheckTarget(ch)) {
                    ch->EntryAffect(this, 5, 0x7FFF, 0, 0);
                }
            }
            if ((bReserveForbidMenu == 1 ? 1 : 0) && !ccMenu->forbid && ccMenu->CheckMenuType() == -1) {
                SetForbid(1, ccMenu);
                if (bReserveForbidChatExcept) {
                    ccMenu->forbidChatExcept = 1;
                }
                bReserveForbidMenu = 0;
                bReserveForbidChatExcept = 0;
            }
        }
        else if ((bReserveForbidMenu == -1 ? 1 : 0) && ccMenu->CheckMenuType() == -1) {
            ccMenu->forbid = 0;
            ccMenu->forbidChatExcept = 0;
            bReserveForbidMenu = 0;
            bReserveForbidChatExcept = 0;
        }
        if (stop) {
            stopCount++;
            if (stopCount > 60) {
                stopCount = 0;
                stop = 0;
            }
            moveSpd = 0.0f;
        }
        else {
            stopCount = 0;
        }
        Think();
        Action();
        Move();
        if (bossCam && bossCamSW) {
            bossCam->CamMain();
        }
        if (stageSW) {
            DrawStageEffect();
        }
        if (drawSW) {
            PreDrawAnm();
            Draw();
            DrawAfterImages();
        }
        if (effSW) {
            DrawBossEffect();
        }
        Slave();
        condition.hold = 0;
    }
}
void ccBossKyvia04::Think()
{
    if (WallGpFlg) {
        InitWallGpStart();
    }
    AFcou++;
    if (AFcou > AFtiming) {
        AFcou = 0;
    }
    CheckDiscMove();
    DeadCheck();
    switch (actNum) {
    case 0:
        if (!checkPartyAnnihilation() && !compulsionGameOver) {
            if (FightFlg) {
                KyviaSwitchActionPattern();
            }
            else {
                SwitchActionPattern();
            }
        }
        break;
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 20:
    case 21:
    case 22:
    case 23:
    case 11:
    case 12:
    case 13:
    case 14:
        break;
    default:
        ChangeAction(0, 0, 4);
        break;
    }
}
void ccBossKyvia04::InitWallGpStart()
{
    int Num;
    float Setpos[4];
    float Offset[4];

    Num = 0;
    Offset[2] = 30.0f;
    for (; Num < 3; Num++) {
        ClearVector(Offset);
        sceVu0AddVector(Setpos, CoreAppearPos[Num], Offset);
        CoreAppGp[Num] = new ccParticleGenerator(&KyviaGenerator[10], &KyviaGeneratorForceField[16], 0, 0, 0);
        sceVu0CopyVector(CoreAppGp[Num]->pos, Setpos);
        SetDistSW(CoreAppGp[Num], 0);
        startParticleGenerator(CoreAppGp[Num]);
        CoreAppGp2[Num] = new ccParticleGenerator(&KyviaGenerator[9], &KyviaGeneratorForceField[15], &KyviaGeneratorForceField[17], 0, 0);
        sceVu0CopyVector(CoreAppGp2[Num]->pos, Setpos);
        SetDistSW(CoreAppGp2[Num], 0);
        startParticleGenerator(CoreAppGp2[Num]);
        WallGp[Num] = 0;
        WallGp2[Num] = 0;
        sceVu0AddVector(Setpos, WallPos[Num], Offset);
        WallGp[Num] = new ccParticleGenerator(&KyviaGenerator[11], &KyviaGeneratorForceField[18], &KyviaGeneratorForceField[6], 0, 0);
        sceVu0CopyVector(WallGp[Num]->pos, WallPos[Num]);
        sceVu0CopyVector(WallGp[Num]->pos2, WallPos2[Num]);
        SetDistSW(WallGp[Num], 0);
        startParticleGenerator(WallGp[Num]);
        Offset[2] = 60.0f;
        sceVu0AddVector(Setpos, WallPos[Num], Offset);
        WallGp2[Num] = new ccParticleGenerator(&KyviaGenerator[18], &KyviaGeneratorForceField[18], &KyviaGeneratorForceField[6], 0, 0);
        SetDistSW(WallGp2[Num], 0);
        sceVu0CopyVector(WallGp2[Num]->pos, Setpos);
        sceVu0AddVector(Setpos, WallPos2[Num], Offset);
        sceVu0CopyVector(WallGp2[Num]->pos2, Setpos);
        startParticleGenerator(WallGp2[Num]);
    }

    Num = 3;
    ClearVector(Offset);
    sceVu0AddVector(Setpos, CoreAppearPos[3], Offset);
    CoreAppGp[Num] = new ccParticleGenerator(&KyviaGenerator[23], &KyviaGeneratorForceField[16], 0, 0, 0);
    sceVu0CopyVector(CoreAppGp[Num]->pos, Setpos);
    SetDistSW(CoreAppGp[Num], 0);
    startParticleGenerator(CoreAppGp[Num]);
    CoreAppGp2[Num] = new ccParticleGenerator(
        &KyviaGenerator[24],
        &KyviaGeneratorForceField[20],
        &KyviaGeneratorForceField[7],
        &KyviaGeneratorForceField[17],
        0
    );
    sceVu0CopyVector(CoreAppGp2[Num]->pos, Setpos);
    SetDistSW(CoreAppGp2[Num], 0);
    startParticleGenerator(CoreAppGp2[Num]);
    sceVu0AddVector(Setpos, CoreAppearPos[3], Offset);
    WallGp[Num] = new ccParticleGenerator(&KyviaGenerator[25], &MissileSmokeForceField[17], 0, 0, 0);
    sceVu0CopyVector(WallGp[Num]->pos, Setpos);
    SetDistSW(WallGp[Num], 0);
    startParticleGenerator(WallGp[Num]);
    Offset[2] = 100.0f;
    sceVu0AddVector(Setpos, CoreAppearPos[3], Offset);
    WallGp2[Num] = new ccParticleGenerator(
        &KyviaGenerator[26],
        &KyviaGeneratorForceField[20],
        &KyviaGeneratorForceField[7],
        &KyviaGeneratorForceField[9],
        0
    );
    SetDistSW(WallGp2[Num], 0);
    sceVu0CopyVector(WallGp2[Num]->pos, Setpos);
    sceVu0AddVector(Setpos, WallPos2[Num], Offset);
    sceVu0CopyVector(WallGp2[Num]->pos2, Setpos);
    startParticleGenerator(WallGp2[Num]);

    for (Num = 1; Num < 4; Num++) {
        if (WallGp[Num]) {
            SetPause(WallGp[Num], 1);
        }
        if (WallGp2[Num]) {
            SetPause(WallGp2[Num], 1);
        }
        SetPause(CoreAppGp[Num], 1);
        SetPause(CoreAppGp2[Num], 1);
    }
    WallGpFlg = 0;
}
void ccBossKyvia04::DeadCheck()
{
    if (FightFlg && LiveFlg && SlaveCore->HP == 0 && !checkPartyAnnihilation() && !compulsionGameOver) {
        ccClearSpcCondition();
        ChangeAction(14, 2, 4);
        LiveFlg = 0;
    }
}
// Final form: reacts to the core's attack and damage flags, then cycles five attacks.
void ccBossKyvia04::KyviaSwitchActionPattern()
{
    signed short flg;

    flg = SlaveCore->kAtkFlg;
    if (flg == 2) {
        CheckDmgSmokeEff();
    }
    else if (flg == 1) {
        ChangeAction(1, 0, 4);
        SetAtkFlg(SlaveCore, 3);
    }
    else if (flg == 3) {
        SetAtkFlg(SlaveCore, 2);
    }
    else if (SlaveCore->kDmgFlg == 4) {
        if (actNum != 2 && actNum != 1) {
            ChangeAction(2, 0, 4);
        }
        SlaveCore->kDmgFlg = 0;
        SlaveCore->ChangeAction(0, 0, 4);
    }
    if (flg == 2) {
        switch (AtkPatMode) {
        case 1:
            AtkPatMode++;
            ChangeAction(20, 0, 4);
            break;
        case 2:
            AtkPatMode++;
            ChangeAction(23, 0, 4);
            break;
        case 3:
            AtkPatMode++;
            ChangeAction(4, 0, 4);
            break;
        case 4:
            AtkPatMode++;
            ChangeAction(21, 0, 4);
            break;
        case 5:
            ChangeAction(22, 0, 4);
            AtkPatMode = 1;
            break;
        }
        SlaveCore->kAtkFlg = 0;
    }
}
void ccBossKyvia04::SwitchActionPattern()
{
    SwitchDeadCheck();
    if (SlaveCore->kAtkFlg == 2 && !SlaveCore->CoreState) {
        switch (AtkPatMode) {
        case 1:
            switch (DiscLV) {
            case 1:
                ChangeAction(3, 0, 4);
                break;
            case 2:
                ChangeAction(3, 0, 4);
                break;
            case 3:
                ChangeAction(20, 0, 4);
                break;
            case 4:
                ChangeAction(20, 0, 4);
                break;
            }
            AtkPatMode++;
            break;
        case 2:
            switch (DiscLV) {
            case 1:
                ChangeAction(6, 0, 4);
                ThunderType = 0;
                break;
            case 2:
                ChangeAction(6, 0, 4);
                ThunderType = 1;
                break;
            case 3:
                ChangeAction(6, 0, 4);
                ThunderType = 2;
                break;
            case 4:
                break;
            }
            AtkPatMode++;
            break;
        case 3:
            switch (DiscLV) {
            case 1:
                ChangeAction(6, 0, 4);
                ThunderType = 0;
                break;
            case 2:
                ChangeAction(20, 0, 4);
                break;
            case 3:
                ChangeAction(21, 0, 4);
                break;
            case 4:
                break;
            }
            AtkPatMode = 1;
            break;
        case 4:
            ChangeAction(20, 0, 4);
            AtkPatMode = 2;
            break;
        }
        SlaveCore->kAtkFlg = 0;
    }
}
void ccBossKyvia04::SwitchDeadCheck()
{
    if (SlaveCore->kAtkFlg == 2) {
        CheckDmgSmokeEff();
    }
    else if (SlaveCore->kAtkFlg == 1) {
        ChangeAction(1, 0, 4);
        SetAtkFlg(SlaveCore, 3);
    }
    else if (SlaveCore->kAtkFlg == 3) {
        SetAtkFlg(SlaveCore, 2);
    }
    else if (SlaveCore->kDmgFlg == 4) {
        // Always true in retail.
        if (actNum != 2 || actNum != 1) {
            ChangeAction(2, 0, 4);
        }
        SlaveCore->kDmgFlg = 0;
    }
}
// The disc carries the player. At each core point the next core appears; after the last floor the
// intro scene starts the final form.
void ccBossKyvia04::CheckDiscMove()
{
    CopyPosOf(DiscPos, (ccChar*)plw.pw);
    if (StFlg == 1) {
        if (CheckCorePoint() == 1) {
            WaitDiscCount++;
            if (WaitDiscCount == 1) {
                ChangeAction(0, 0, 4);
                scFadeDef->EntryFlash3(10, 5, 10, 0x80FFFFFF);
                LockPlayer(0);
                if (DiscLV > CoreLvCount) {
                    CoreAppGp[CoreLvCount]->ParticleKill();
                    CoreAppGp2[CoreLvCount]->ParticleKill();
                    CoreAppGp[CoreLvCount] = 0;
                    CoreAppGp2[CoreLvCount] = 0;
                }
            }
            if (WaitDiscCount == 20) {
                TogetherCharPos(CoreAppearPos[DiscLV - 1], 0);
            }
            if (DiscMaxLV > CoreLvCount + 1 && WaitDiscCount == 30) {
                StFlg = 0;
                WaitDiscCount = 0;
                EntrySlave(0, 1);
                MaxHP = SlaveCore->maxHP;
                SwitchHp = MaxHP / 5;
                UnlockPlayer();
                SwitchGateOFF(DiscLV);
            }
            if (KyviaScene()) {
                StFlg = 0;
                WaitDiscCount = 0;
                FightFlg = 1;
                SlaveCore->SetCoreBaseParam(5, -1);
                EntrySlave(0, 1);
                MaxHP = SlaveCore->maxHP;
                SwitchHp = MaxHP / 5;
                actAnmTbl = Kyvia04AnmTbl_EX;
                ChangeAction(0, 0, 4);
                UnlockPlayer();
            }
        }
    }
    else if (SlaveCore->DeadFlg && DiscLV < DiscMaxLV) {
        WaitDiscCount++;
        switch (WaitDiscCount) {
        case 1:
            SwitchGateON(DiscLV);
            StFlg = 1;
            DiscLV++;
            WaitDiscCount = 0;
            AtkPatMode = 1;
            break;
        }
    }
}
// Final-form intro: opens the gate, frames the disc, and drifts the camera; returns 1 when done.
int ccBossKyvia04::KyviaScene()
{
    ccParticleGenerator* gp;
    float cView[4];
    float cPos[4];
    float OffSetPos[4];
    float dummypos[4];

    if (WaitDiscCount % 40 == 0) {
        ccSeOn(0xE8);
    }
    if (WaitDiscCount == 10) {
        SwitchGateOFF(DiscLV);
    }
    if (WaitDiscCount == 30) {
        ccDummyPosChunk* dmy;

        ClearVector(OffSetPos);
        ClearVector(dummypos);
        ClearVector(cView);
        ClearVector(cPos);
        OffSetPos[1] = -700.0f;
        OffSetPos[2] = 1100.0f;
        dmy = (ccDummyPosChunk*)worldman->eventmap->ccs->GetChunkAdrsF("DMY_marker01", 0);
        sceVu0AddVector(dummypos, dummypos, OffSetPos);
        dummypos[3] = 1.0f;
        sceVu0CopyVector(cView, dummypos);
        ClearVector(OffSetPos);
        OffSetPos[1] = -2000.0f;
        OffSetPos[2] = 100.0f;
        sceVu0AddVector(cPos, cView, OffSetPos);
        bossBlur->SetScale(1.02f);
        bossBlur->SetAbgr(ExARGB);
        bossCam->SetMode(5, 0.0f, 0, 0);
        bossCam->SetFreeCamPosView(cPos, cView);
    }
    if (WaitDiscCount >= 40) {
        ClearVector(OffSetPos);
        ClearVector(cPos);
        sceVu0CopyVector(cPos, bossCam->CamPos);
        if (WaitDiscCount < 155) {
            OffSetPos[1] = 5.0f;
        }
        else {
            OffSetPos[1] = 3.0f;
        }
        sceVu0AddVector(cPos, cPos, OffSetPos);
        if (bossCam->ResetFlg == 5) {
            sceVu0CopyVector(bossCam->CamPos, cPos);
        }
    }
    if (WaitDiscCount == 155) {
        ccDummyPosChunk* dmy;

        ClearVector(OffSetPos);
        ClearVector(dummypos);
        ClearVector(cView);
        ClearVector(cPos);
        OffSetPos[1] = -700.0f;
        OffSetPos[2] = 1100.0f;
        dmy = (ccDummyPosChunk*)worldman->eventmap->ccs->GetChunkAdrsF("DMY_marker01", 0);
        sceVu0AddVector(dummypos, dummypos, OffSetPos);
        dummypos[3] = 1.0f;
        gp = new ccParticleGenerator(&KyviaGenerator[27], &KyviaGeneratorForceField[7], &KyviaGeneratorForceField[25], 0, 0);
        sceVu0CopyVector(gp->pos, dummypos);
        gp->distSW = 0;
        startParticleGenerator(gp);
        anm->SetAnm(ccsc, "ANM_ex04act0", 0);
    }
    if (WaitDiscCount == 280) {
        bossBlur->SetAbgr(DefaultARGB);
        bossCam->SetMode(6, 0.0f, 0, 0);
        return 1;
    }
    return 0;
}
// Each time HP drops past another SwitchHp step, starts a smoke generator near the body.
int ccBossKyvia04::CheckDmgSmokeEff()
{
    int dmyProccess;
    sceVu0FMATRIX mat;
    sceVu0FVECTOR DmgOffset;
    sceVu0FVECTOR dmy;

    dmyProccess = HpProccess + 1;
    if (DiscLV != DiscMaxLV) {
        return -1;
    }
    if (MaxHP - SwitchHp * dmyProccess >= HPOf(SlaveCore)) {
        if (DmgGp[HpProccess]) {
            return -1;
        }
    }
    else {
        return -1;
    }
    ClearVector(DmgOffset);
    ClearVector(dmy);
    sceVu0UnitMatrix(mat);
    dmy[1] = -1100.0f;
    DmgOffset[1] = -fabs(ccRandF(300.0f));
    sceVu0RotMatrixZ(mat, mat, fabs(ccRandF(3.1415927f)));
    sceVu0ApplyMatrix(DmgOffset, mat, DmgOffset);
    DmgOffset[2] += 1200.0f;
    sceVu0AddVector(DmgOffset, DmgOffset, pos);
    sceVu0AddVector(DmgOffset, DmgOffset, dmy);
    DmgGp[HpProccess] = new ccParticleGenerator(KyviaDmgGenerator, &KyviaDmgGeneratorForceField[4], &KyviaDmgGeneratorForceField[1], 0, 0);
    sceVu0CopyVector(DmgGp[HpProccess]->pos, DmgOffset);
    startParticleGenerator(DmgGp[HpProccess]);
    HpProccess++;
    return HpProccess;
}
// Picks a random target; falls back to the first living party member.
ccChar* ccBossKyvia04::KyviaRndTarget()
{
    ccChar* target;
    int Retake;
    int num;
    int n;
    ccChar* pc;

    Retake = 0;
    num = 0;
    for (pc = cmndPcRoot; pc; pc = pc->cmndLink) {
        num++;
    }
retake:
    target = SelectTarget(abs(ccRand() % 15), 999999.0f);
    if (Retake > 0 && !target) {
        Retake--;
        ccInitRand();
        goto retake;
    }
    if ((Retake <= 0 && !target) || !target->HP) {
        for (pc = cmndPcRoot, n = 0; n < num; pc = pc->cmndLink, n++) {
            if (pc->HP > 0) {
                target = pc;
                break;
            }
        }
    }
    return target;
}
// Returns 1 once the disc is within 250 of the next core's appearance point.
int ccBossKyvia04::CheckCorePoint()
{
    if (DiscLV >= CoreLvCount && 250.0f > ccGetDist(DiscPos, CoreAppearPos[CoreLvCount])) {
        return 1;
    }
    return 0;
}
// Closes gate n: its wall effect resumes and the next gate's effects pause.
void ccBossKyvia04::SwitchGateON(int n)
{
    switch (n) {
    case 1:
        ((EVENTAREAB8*)worldman->eventmap)->HitDisable(0);
        SetPause(WallGp[0], 1);
        SetPause(WallGp2[0], 1);
        SetPause(WallGp[1], 0);
        SetPause(WallGp2[1], 0);
        SetPause(CoreAppGp[1], 0);
        SetPause(CoreAppGp2[1], 0);
        break;
    case 2:
        ((EVENTAREAB8*)worldman->eventmap)->HitDisable(1);
        SetPause(WallGp[1], 1);
        SetPause(WallGp2[1], 1);
        SetPause(WallGp[2], 0);
        SetPause(WallGp2[2], 0);
        SetPause(CoreAppGp[2], 0);
        SetPause(CoreAppGp2[2], 0);
        break;
    case 3:
        ((EVENTAREAB8*)worldman->eventmap)->HitDisable(2);
        SetPause(WallGp[2], 1);
        SetPause(WallGp2[2], 1);
        SetPause(WallGp[3], 0);
        if (WallGp2[3]) {
            SetPause(WallGp2[3], 0);
        }
        SetPause(CoreAppGp[3], 0);
        SetPause(CoreAppGp2[3], 0);
        break;
    }
}
// Opens gate n and removes the previous gate's wall effects.
void ccBossKyvia04::SwitchGateOFF(int n)
{
    switch (n) {
    case 2:
        ((EVENTAREAB8*)worldman->eventmap)->HitEnable(0);
        SetPause(WallGp[0], 0);
        SetPause(WallGp2[0], 0);
        break;
    case 3:
        ((EVENTAREAB8*)worldman->eventmap)->HitEnable(1);
        SetPause(WallGp[1], 0);
        SetPause(WallGp2[1], 0);
        WallGp[0]->ParticleKill();
        WallGp2[0]->ParticleKill();
        break;
    case 4:
        ((EVENTAREAB8*)worldman->eventmap)->HitEnable(2);
        SetPause(WallGp[2], 0);
        SetPause(WallGp2[2], 0);
        WallGp[1]->ParticleKill();
        WallGp2[1]->ParticleKill();
        WallGp[3]->ParticleKill();
        if (WallGp2[3]) {
            WallGp2[3]->ParticleKill();
        }
        break;
    }
}
// Pulls each party member to a random point around Pos.
void ccBossKyvia04::TogetherCharPos(float* Pos, int ExFlg)
{
    int i;
    float rot;
    ccChar* ch;
    float Offset[4];
    float TogetPos[4];
    float TempPos[4];
    float Mat[4][4];

    for (i = 0; i < 3; i++) {
        ch = ccPartyManager.memberChar[i];
        if (ccCheckTarget(ch)) {
            ClearVector(Offset);
            sceVu0UnitMatrix(Mat);
            rot = ccRandF(3.1415927f);
            if (ExFlg == 0) {
                Offset[1] = -150.0f;
            }
            else if (ExFlg == 1) {
                Offset[1] = 15.0f;
            }
            else if (ExFlg == 2) {
                Offset[1] = 15.0f;
            }
            sceVu0CopyVector(TempPos, ch->pos);
            Pos[2] = TempPos[2];
            sceVu0RotMatrixZ(Mat, Mat, rot);
            sceVu0ApplyMatrix(Offset, Mat, Offset);
            sceVu0AddVector(TogetPos, Offset, Pos);
            sceVu0CopyVector(ch->pos, TogetPos);
        }
    }
}
// Magic damage callback: hits every live, targetable party member.
int ccBossKyvia04::KyviaMagicDamage(float* pos)
{
    int i;
    ccChar* ch;

    for (i = 0; i < 3; i++) {
        ch = ccPartyManager.memberChar[i];
        if (ccCheckTarget(ch) && ch->HP > 0) {
            ccBossSkillDamage(CORE_THIS, ch, 0x26);
        }
    }
    return 1;
}
// Magical ball callback: n selects the hit (0 and 1) or the end of the attack (2).
int ccBossKyvia04::KyviaMagicalBallDamage(float* pos, int n)
{
    if (n == 0) {
        ccBossSkillDamage(CORE_THIS, pos, 0x2A);
    }
    else if (n == 1) {
        ccBossSkillDamage(CORE_THIS, pos, 0x2B);
    }
    else if (n == 2) {
        KYVIATHIS->actProccess++;
        CORE_THIS->SetCoreState(7);
        SetBossCamMode(KYVIATHIS, 4);
        return 1;
    }
    return 0;
}
static inline ccChar* PartyMemberOf(ccParty* party, int index)
{
    return party->memberChar[index];
}

static inline int HellDamageOf(ccChar* ch, ccChar* target)
{
    int damage = ch->HP;

    if (ch == target) {
        damage = damage * 0.8;
    }
    else {
        damage = damage * 0.4;
    }
    if (damage <= 400) {
        damage = 400;
    }
    return damage;
}

void ccBossKyvia04::Kyvia_HellE_Damage(ccChar* target)
{
    ccChar* ch;
    int Damage;
    int i;

    for (i = 0; i < 3; i++) {
        ch = PartyMemberOf(&ccPartyManager, i);
        if (ccCheckTarget(ch) && ch->HP > 0) {
            Damage = HellDamageOf(ch, target);
            ch->EntryAffect(KYVIATHIS, 1, Damage, 0, 0);
        }
    }
    KYVIATHIS->actProccess = 5;
}

// Scatters the six beam points around the disc.
void ccBossKyvia04::SetBPos()
{
    sceVu0CopyVector(LPoint[0], DiscPos);
    sceVu0CopyVector(LPoint[1], DiscPos);
    sceVu0CopyVector(LPoint[2], DiscPos);
    sceVu0CopyVector(LPoint[3], DiscPos);
    sceVu0CopyVector(LPoint[4], DiscPos);
    sceVu0CopyVector(LPoint[5], DiscPos);
    LPoint[0][0] += ccRandF(700.0f);
    LPoint[1][0] += ccRandF(650.0f);
    LPoint[2][0] += ccRandF(520.0f);
    LPoint[3][0] += ccRandF(500.0f);
    LPoint[4][0] += ccRandF(750.0f);
    LPoint[5][0] += ccRandF(650.0f);
    LPoint[0][1] += ccRandF(400.0f);
    LPoint[1][1] += ccRandF(450.0f);
    LPoint[2][1] += ccRandF(590.0f);
    LPoint[3][1] += ccRandF(300.0f);
    LPoint[4][1] += ccRandF(550.0f);
    LPoint[5][1] += ccRandF(400.0f);
    LPoint[0][2] += 300.0f + ccRandF(340.0f);
    LPoint[1][2] += 300.0f + ccRandF(350.0f);
    LPoint[2][2] += 300.0f + ccRandF(390.0f);
    LPoint[3][2] += 100.0 + fabs(ccRandF(300.0f));
    LPoint[4][2] += 100.0 + fabs(ccRandF(550.0f));
    LPoint[5][2] += 100.0 + fabs(ccRandF(400.0f));
}
void ccBossKyvia04::HandAtk()
{
    int view;
    sceVu0FVECTOR tmpPOS;
    sceVu0FMATRIX mat;
    ccChar* ch;
    int i;

    switch (actProccess) {
    case 0:
        if (!FightFlg) {
            if (!SlaveCore->CoreState && SlaveCore->GetActNum()) {
                SlaveCore->SetCoreState(8);
                actProccess++;
                bossBlur->Enable();
                bossBlur->SetAbgr(DefaultARGB);
                LockPlayer(0);
            }
        }
        else {
            actProccess++;
            bossBlur->Enable();
            bossBlur->SetAbgr(DefaultARGB);
            LockPlayer(0);
        }
        break;
    case 1:
        if (!FightFlg) {
            if (SlaveCore->CoreState == 6) {
                actProccess++;
            }
        }
        else {
            actProccess++;
        }
        break;
    case 2:
        switch (DiscLV) {
        case 1:
            bossCam->SetMode(3, 2000.0f + ccGetDist(pos, DiscPos), 0, 0);
            break;
        case 2:
            bossCam->SetMode(3, 2000.0f + ccGetDist(pos, DiscPos), 0, 0);
            break;
        case 3:
            bossCam->SetMode(3, 2000.0f + ccGetDist(pos, DiscPos), 0, 0);
            break;
        }
        actProccess++;
        break;
    case 3:
        if (bossCam) {
            if (!bossCam->ResetFlg) {
                actProccess++;
            }
        }
        else {
            actProccess++;
        }
        break;
    case 4:
        sceVu0UnitMatrix(mat);
        ClearVector(tmpPOS);
        cameraGetPos(tesPOS, camID);
        cameraGetRot(tesDIRC, camID);
        tmpPOS[0] = 0.0f;
        tmpPOS[1] = -2900.0f;
        tmpPOS[2] = -300.0f;
        sceVu0RotMatrixZ(mat, mat, tesDIRC[2]);
        sceVu0ApplyMatrix(tmpPOS, mat, tmpPOS);
        tesDIRC[0] = 0.0f;
        tesDIRC[1] = 0.0f;
        tesDIRC[2] -= 3.1415927f;
        if (tesDIRC[2] > 3.1415927f) {
            tesDIRC[2] -= 6.2831855f;
        }
        if (tesDIRC[2] < -3.1415927f) {
            tesDIRC[2] += 6.2831855f;
        }
        sceVu0AddVector(tesPOS, tesPOS, tmpPOS);
        anmw->SetMatrix_PosRotZYX(tesPOS, tesDIRC);
        actProccess++;
        ClearVector(SndPOS_L);
        ClearVector(SndPOS_R);
        SndPOS_L[0] = -500.0f;
        SndPOS_R[0] = 500.0f;
        sceVu0ApplyMatrix(SndPOS_L, mat, SndPOS_L);
        sceVu0ApplyMatrix(SndPOS_R, mat, SndPOS_R);
        sceVu0AddVector(SndPOS_L, tesPOS, SndPOS_L);
        sceVu0AddVector(SndPOS_R, tesPOS, SndPOS_R);
        ccSeOn3DNote(0x28, pos, 60);
        break;
    case 5:
        if (AFcou == AFtiming) {
            EntryAfterImageAnm(anmw, tesPOS, tesDIRC, &t);
        }
        if (DiscLV != DiscMaxLV) {
            QuakeVector[0] = 30.0f;
            QuakeVector[1] = 40.0f;
            QuakeVector[2] = 60.0f;
        }
        else {
            QuakeVector[0] = 20.0f;
            QuakeVector[1] = 30.0f;
            QuakeVector[2] = 40.0f;
        }
        if (anmw->frameNow == 20) {
            ccSeOn3DNote(0xCE, SndPOS_R, 0x44);
        }
        if (anmw->frameNow == 12) {
            ccSeOn3DNote(0xCE, SndPOS_L, 0x44);
        }
        view = anmw->AnimateForward();
        DrawParts(anmw, 0);
        if (anmw->frameNow == 48) {
            for (i = 0; i < 3; i++) {
                ch = ccPartyManager.memberChar[i];
                if (ccCheckTarget(ch) && ch->HP > 0) {
                    ccBossSkillDamage(CORE_THIS, ch, 0x2C);
                }
            }
            ccSeOn3DNote(0x38, DiscPos, 0x48);
        }
        if (bossCam) {
            bossCam->QuakeCam(QuakeVector);
        }
        if (view) {
            if (bossCam) {
                bossCam->SetMode(4, 0.0f, 0, 0);
            }
            SlaveCore->SetCoreState(7);
            anmw->SetAnm(ccsc, "ANM_ex0batc0", 0);
            actProccess++;
        }
        break;
    case 6:
        if (bossCam) {
            if (!bossCam->ResetFlg) {
                actProccess++;
                bossBlur->SetAbgr(DefaultARGB);
            }
        }
        else {
            actProccess++;
        }
        break;
    case 7:
        if (!FightFlg) {
            if (SlaveCore->FadeCheck()) {
                ChangeAction(0, 1, 4);
                UnlockPlayer();
            }
        }
        else {
            SlaveCore->EndFadeEX();
            ChangeAction(0, 1, 4);
            UnlockPlayer();
        }
        break;
    }
}
// A point on the Catmull-Rom spline p1-p2-p3-p4; a zero time falls back to *base. The name is ours.
static inline void Spline(float* pos, float* p1, float* p2, float* p3, float* p4, float time, float* base)
{
    float b1;
    float b2;
    float b3;
    float b4;
    float T2;
    float T3;

    if (time == 0.0f) {
        time = *base;
    }
    T2 = time * time;
    T3 = T2 * time;
    b1 = -0.5f * T3 + T2 - 0.5f * time;
    b2 = 1.0f + (1.5f * T3 + -2.5f * T2);
    b3 = 0.5f * time + (-1.5f * T3 + 2.0f * T2);
    b4 = 0.5f * T3 - 0.5f * T2;
    pos[0] = p1[0] * b1 + p2[0] * b2 + p3[0] * b3 + p4[0] * b4;
    pos[1] = p1[1] * b1 + p2[1] * b2 + p3[1] * b3 + p4[1] * b4;
    pos[2] = p1[2] * b1 + p2[2] * b2 + p3[2] * b3 + p4[2] * b4;
    pos[3] = 1.0f;
}

void ccBossKyvia04::LightAtk()
{
    float vec[4];
    int charNum;
    int i;
    ccChar* ch;
    int Rnd;

    switch (actProccess) {
    case 0:
        if (!FightFlg) {
            if (!SlaveCore->CoreState) {
                ClearVector(LOffset);
                ClearVector(MoveTransfer);
                sceVu0CopyVector(LOffset, pos);
                LOffset[1] -= 550.0f;
                LOffset[2] += 1350.0f;
                if (SlaveCore->GetActNum()) {
                    SlaveCore->SetCoreState(8);
                    actProccess++;
                    bossCam->SetMode(5, 0.0f, 0, 0);
                    ClearVector(Atk_vec);
                    sceVu0UnitMatrix(Atk_mat);
                    Atk_vec[1] = -550.0f;
                    Z = ccRandF(0.5f);
                    sceVu0RotMatrixZ(Atk_mat, Atk_mat, Z);
                    sceVu0ApplyMatrix(Atk_vec, Atk_mat, Atk_vec);
                    sceVu0AddVector(Atk_vec, LOffset, Atk_vec);
                    bossCam->SetFreeCamPosView(Atk_vec, LOffset);
                    LockPlayer(0);
                }
                bossBlur->Enable();
                bossBlur->SetAbgr(ExARGB);
            }
        }
        else {
            float TogetPos[4];

            ClearVector(LOffset);
            ClearVector(MoveTransfer);
            sceVu0CopyVector(LOffset, pos);
            LOffset[1] -= 800.0f;
            LOffset[2] += 1650.0f;
            actProccess++;
            bossCam->SetMode(5, 0.0f, 0, 0);
            ClearVector(Atk_vec);
            sceVu0UnitMatrix(Atk_mat);
            Atk_vec[1] = -550.0f;
            Z = ccRandF(0.2f);
            sceVu0RotMatrixZ(Atk_mat, Atk_mat, Z);
            sceVu0ApplyMatrix(Atk_vec, Atk_mat, Atk_vec);
            sceVu0AddVector(Atk_vec, LOffset, Atk_vec);
            bossCam->SetFreeCamPosView(Atk_vec, LOffset);
            bossBlur->Enable();
            bossBlur->SetAbgr(ExARGB);
            ClearVector(TogetPos);
            TogetPos[0] = 17.0f;
            TogetPos[1] = -1598.0f;
            TogetPos[2] = 1000.0f;
            TogetherCharPos(TogetPos, 2);
            LockPlayer(0);
        }
        break;
    case 1:
        if (!FightFlg) {
            if (SlaveCore->CoreState == 6) {
                actProccess++;
                ClearVector(Atk_vec);
                Atk_vec[1] = -350.0f;
                QuakeVector[0] = 10.0f;
                QuakeVector[1] = 10.0f;
                QuakeVector[2] = 10.0f;
            }
        }
        else {
            actProccess++;
            ClearVector(Atk_vec);
            Atk_vec[1] = -350.0f;
            QuakeVector[0] = 10.0f;
            QuakeVector[1] = 10.0f;
            QuakeVector[2] = 30.0f;
        }
        break;
    case 2:
        actProccess++;
        this->gp = new ccParticleGenerator(&KyviaGenerator[0], &KyviaGeneratorForceField[0], 0, 0, 0);
        sceVu0CopyVector(this->gp->pos, LOffset);
        this->gp->distSW = 0;
        startParticleGenerator(this->gp);
        charNum = 0;
        for (i = 0; i < 3; i++) {
            ch = ccPartyManager.memberChar[i];
            if (ccCheckTarget(ch) && ch->HP > 0) {
                sceVu0CopyVector(LChar[charNum], ch->pos);
                charNum++;
            }
        }
        SetBPos();
        switch (3 - charNum) {
        case 1:
            Rnd = ccRand() % 2;
            if (Rnd) {
                sceVu0CopyVector(LChar[2], LChar[0]);
            }
            else {
                sceVu0CopyVector(LChar[2], LChar[1]);
            }
            break;
        case 2:
            sceVu0CopyVector(LChar[1], LChar[0]);
            sceVu0CopyVector(LChar[2], LChar[0]);
            break;
        }
        AddTime = 0.04f;
        SubBtime = 1.5 * -AddTime;
        Btime = 0.0f;
        ccSeOn3DNote(0xBF, pos, 0x3C);
        break;
    case 3: {
        float xrot = 0.35f;
        float TogetPos[4];
        ccParticleGenerator* gp;

        bossCam->QuakeCam(QuakeVector);
        if (actCount++ == 40) {
            actCount = 0;
            actProccess++;
            sceVu0RotMatrixX(Atk_mat, Atk_mat, xrot);
            ClearVector(TogetPos);
            TogetPos[0] = 17.0f;
            TogetPos[1] = -1598.0f;
            TogetPos[2] = 1000.0f;
            gp = new ccParticleGenerator(&KyviaGenerator[19], &KyviaGeneratorForceField[25], 0, 0, 0);
            sceVu0CopyVector(gp->pos, TogetPos);
            gp->distSW = 0;
            startParticleGenerator(gp);
        }
        break;
    }
    case 4: {
        float Len;
        int ff = 2000;
        int Zmove = 450;
        float dmyview[4];
        ccParticleGenerator* gp;

        Len = ff - fabs(MoveTransfer[1]);
        if (Len > 8.0f) {
            MoveTransfer[1] += -1.0f * (Len / 4.0f);
        }
        sceVu0CopyVector(dmyview, LOffset);
        dmyview[2] -= Zmove;
        sceVu0ApplyMatrix(vec, Atk_mat, MoveTransfer);
        sceVu0AddVector(vec, vec, Atk_vec);
        sceVu0AddVector(vec, LOffset, vec);
        bossCam->SetFreeCamPosView(vec, dmyview);
        if (actCount++ == 30) {
            actProccess++;
            gp = new ccParticleGenerator(&KyviaGenerator[7], &KyviaGeneratorForceField[10], &KyviaGeneratorForceField[11], 0, 0);
            sceVu0CopyVector(gp->pos, LOffset);
            gp->distSW = 0;
            startParticleGenerator(gp);
            ccSeOn3DNote(0xC0, pos, 0x3C);
            ccSeOn3DNote(0x3D, pos, 0x30);
            for (i = 0; i < 3; i++) {
                Bgp[i] = 0;
                Bgp2[i] = 0;
                sceVu0CopyVector(LBpos[i], LOffset);
                sceVu0CopyVector(LBposSub[i], LOffset);
                Bgp[i] = new ccParticleGenerator(&KyviaGenerator[5], &KyviaGeneratorForceField[1], 0, 0, 0);
                SetSyncPos(Bgp[i], LBpos[i]);
                SetDistSW(Bgp[i], 0);
                startParticleGenerator(Bgp[i]);
                Bgp2[i] = new ccParticleGenerator(&KyviaGenerator[5], &KyviaGeneratorForceField[8], 0, 0, 0);
                SetSyncPos(Bgp2[i], LBposSub[i]);
                SetDistSW(Bgp2[i], 0);
                startParticleGenerator(Bgp2[i]);
                actCount = 0;
            }
        }
        break;
    }
    case 5:
        if (actCount++ < 10) {
            bossCam->QuakeCam(QuakeVector);
        }
        if (Btime > 1.0f) {
            timeMode++;
            if (timeMode == 3) {
                AddTime = 2.0f * AddTime;
            }
            Btime = 0.0f;
            SubBtime = 1.5 * -AddTime;
        }
        switch (timeMode) {
        case 1:
            Spline(LBpos[0], LOffset, LOffset, LPoint[0], LPoint[3], Btime, &Btime);
            Spline(LBpos[1], LOffset, LOffset, LPoint[1], LPoint[4], Btime, &Btime);
            Spline(LBpos[2], LOffset, LOffset, LPoint[2], LPoint[5], Btime, &Btime);
            if (SubBtime > 0.0f) {
                Spline(LBposSub[0], LOffset, LOffset, LPoint[0], LPoint[3], SubBtime, &Btime);
                Spline(LBposSub[1], LOffset, LOffset, LPoint[1], LPoint[4], SubBtime, &Btime);
                Spline(LBposSub[2], LOffset, LOffset, LPoint[2], LPoint[5], SubBtime, &Btime);
            }
            break;
        case 2:
            Spline(LBpos[0], LOffset, LPoint[0], LPoint[3], LChar[0], Btime, &Btime);
            Spline(LBpos[1], LOffset, LPoint[1], LPoint[4], LChar[1], Btime, &Btime);
            Spline(LBpos[2], LOffset, LPoint[2], LPoint[5], LChar[2], Btime, &Btime);
            if (SubBtime > 0.0f) {
                Spline(LBposSub[0], LOffset, LPoint[0], LPoint[3], LChar[0], SubBtime, &Btime);
                Spline(LBposSub[1], LOffset, LPoint[1], LPoint[4], LChar[1], SubBtime, &Btime);
                Spline(LBposSub[2], LOffset, LPoint[2], LPoint[5], LChar[2], SubBtime, &Btime);
            }
            break;
        case 3:
            Spline(LBpos[0], LPoint[0], LPoint[3], LChar[0], LChar[0], Btime, &Btime);
            Spline(LBpos[1], LPoint[1], LPoint[4], LChar[1], LChar[1], Btime, &Btime);
            Spline(LBpos[2], LPoint[2], LPoint[5], LChar[2], LChar[2], Btime, &Btime);
            if (SubBtime > 0.0f) {
                Spline(LBposSub[0], LPoint[0], LPoint[3], LChar[0], LChar[0], SubBtime, &Btime);
                Spline(LBposSub[1], LPoint[1], LPoint[4], LChar[1], LChar[1], SubBtime, &Btime);
                Spline(LBposSub[2], LPoint[2], LPoint[5], LChar[2], LChar[2], SubBtime, &Btime);
            }
            break;
        case 4:
            timeMode = 1;
            for (i = 0; i < 3; i++) {
                if (Bgp[i]) {
                    Bgp[i]->ParticleKill();
                }
                if (Bgp2[i]) {
                    Bgp2[i]->ParticleKill();
                }
                ch = ccPartyManager.memberChar[i];
                if (ccCheckTarget(ch) && ch->HP > 0) {
                    this->gp = new ccParticleGenerator(&KyviaGenerator[3], &KyviaGeneratorForceField[12], &KyviaGeneratorForceField[4], 0, 0);
                    sceVu0CopyVector(this->gp->pos, LBpos[i]);
                    startParticleGenerator(this->gp);
                }
            }
            actProccess++;
            break;
        }
        Btime += AddTime;
        SubBtime += AddTime;
        break;
    case 6:
        for (i = 0; i < 3; i++) {
            ch = ccPartyManager.memberChar[i];
            if (ccCheckTarget(ch) && ch->HP > 0) {
                ccBossSkillDamage(SlaveCore, ch, 0x34);
            }
        }
        actProccess++;
        actCount = 0;
        ccSeOn3DNote(0x23, pos, 0x3C);
        ccSeOn3DNote(0x38, pos, 0x3C);
        QuakeVector[0] = 10.0f;
        QuakeVector[1] = 10.0f;
        QuakeVector[2] = 100.0f;
        break;
    case 7:
        bossCam->QuakeCam(QuakeVector);
        if (actCount++ == 30) {
            actProccess++;
        }
        break;
    case 8:
        bossCam->SetMode(6, 0.0f, 0, 0);
        bossBlur->SetAbgr(DefaultARGB);
        if (!FightFlg) {
            SlaveCore->SetCoreState(7);
        }
        actProccess++;
        break;
    case 9:
        if (!FightFlg) {
            if (SlaveCore->FadeCheck()) {
                ChangeAction(0, 1, 4);
                UnlockPlayer();
            }
        }
        else {
            SlaveCore->EndFadeEX();
            ChangeAction(0, 1, 4);
            UnlockPlayer();
        }
        break;
    }
}

void ccBossKyvia04::MegidFlame()
{
    float vec[4];

    switch (actProccess) {
    case 0:
        if (!FightFlg) {
            if (!SlaveCore->CoreState && SlaveCore->GetActNum()) {
                SlaveCore->SetCoreState(8);
                actProccess++;
                LockPlayer(0);
            }
        }
        else {
            actProccess++;
            LockPlayer(0);
        }
        break;
    case 1:
        if (!FightFlg) {
            if (SlaveCore->CoreState == 6) {
                actProccess++;
                if (bossCam) {
                    bossCam->SetMode(3, 2500.0f, 0, 0);
                }
                bossBlur->Enable();
                bossBlur->SetAbgr(ExARGB);
            }
        }
        else {
            actProccess++;
            if (bossCam) {
                bossCam->SetMode(3, 2500.0f, 0, 0);
            }
            bossBlur->Enable();
            bossBlur->SetAbgr(ExARGB);
        }
        break;
    case 2:
        if (bossCam) {
            if (!bossCam->ResetFlg) {
                actProccess++;
            }
        }
        else {
            actProccess++;
        }
        break;
    case 3:
        OpenBossMenu(ccMenu, 0x68, 0);
        if (bossCam) {
            bossCam->SetMode(5, 0.0f, 0, 0);
            sceVu0CopyVector(LOffset, pos);
            LOffset[1] -= 550.0f;
            LOffset[2] += 1100.0f;
            ClearVector(Atk_vec);
            sceVu0UnitMatrix(Atk_mat);
            Atk_vec[1] = -2800.0f;
            sceVu0RotMatrixZ(Atk_mat, Atk_mat, ccRandF(0.4f));
            sceVu0RotMatrixX(Atk_mat, Atk_mat, 0.2f);
            sceVu0ApplyMatrix(vec, Atk_mat, Atk_vec);
            sceVu0AddVector(vec, vec, LOffset);
            vec[3] = 1.0f;
            bossCam->SetFreeCamPosView(vec, LOffset);
        }
        actProccess++;
        break;
    case 4:
        actProccess++;
        sceVu0CopyVector(SPoint, DiscPos);
        SPoint[1] += 500.0f;
        SPoint[2] += 2500.0f;
        break;
    case 5:
        actProccess++;
        ccBossEffMeteoriteMissileCreate(&DiscPos, 500.0f, 7, 0, KyviaMagicDamage, bossCam);
        ccSeOn3DNote(0x39, DiscPos, 70);
        actCount = 0;
        break;
    case 6:
        if (actCount == 5) {
            ccSeOn3DNote(0x39, DiscPos, 60);
        }
        if (actCount == 20) {
            ccSeOn3DNote(0x28, DiscPos, 60);
            ccSeOn3DNote(0x38, DiscPos, 50);
        }
        if (actCount == 40) {
            ccSeOn3DNote(0x28, DiscPos, 60);
        }
        if (actCount == 60) {
            ccSeOn3DNote(0x28, DiscPos, 60);
        }
        if (actCount++ == 100) {
            actProccess++;
            bossCam->SetMode(6, 0.0f, 0, 0);
        }
        break;
    case 7:
        if (!FightFlg) {
            SlaveCore->SetCoreState(7);
        }
        if (bossCam) {
            bossCam->SetMode(4, 0.0f, 0, 0);
        }
        actProccess++;
        break;
    case 8:
        if (bossCam) {
            if (!bossCam->ResetFlg) {
                actProccess++;
                bossBlur->SetAbgr(DefaultARGB);
            }
        }
        else {
            actProccess++;
        }
        break;
    case 9:
        if (!FightFlg) {
            if (SlaveCore->FadeCheck()) {
                ChangeAction(0, 1, 4);
                UnlockPlayer();
            }
        }
        else {
            SlaveCore->EndFadeEX();
            ChangeAction(0, 1, 4);
            UnlockPlayer();
        }
        break;
    }
}
void ccBossKyvia04::MagicBallAtk()
{
    ccParticleGenerator* gp;
    float View[4];
    float dmyPos[4];
    float rot;
    float Mat[4][4];

    switch (actProccess) {
    case 0:
        if (!actCount) {
            gp = new ccParticleGenerator(&KyviaGenerator[8], &KyviaGeneratorForceField[13], 0, 0, 0);
            sceVu0CopyVector(gp->pos, DiscPos);
            startParticleGenerator(gp);
        }
        if (actCount == 20) {
            actProccess++;
            actCount = 0;
            FadeNum = scFadeDef->EntryFlash3(10, 5, 10, 0x80FFFFFF);
            LockPlayer(0);
        }
        actCount++;
        break;
    case 1:
        if (actCount == 11) {
            TogetherCharPos(CoreAppearPos[DiscLV - 1], 0);
        }
        if (actCount == 35) {
            actProccess++;
            actCount = 0;
            gp = new ccParticleGenerator(&KyviaGenerator[8], &KyviaGeneratorForceField[14], 0, 0, 0);
            sceVu0CopyVector(gp->pos, DiscPos);
            startParticleGenerator(gp);
        }
        actCount++;
        break;
    case 2:
        if (!CheckFadeOf(FadeNum)) {
            actProccess = 5;
        }
        break;
    case 5:
        if (!FightFlg) {
            if (!SlaveCore->CoreState && SlaveCore->GetActNum()) {
                SlaveCore->SetCoreState(8);
                actProccess++;
            }
        }
        else {
            actProccess++;
        }
        break;
    case 6:
        if (!FightFlg) {
            if (SlaveCore->CoreState == 6) {
                actProccess++;
                if (bossCam) {
                    bossCam->SetMode(3, ccGetDist(pos, DiscPos) + 2000.0f, 0, 0);
                }
                bossBlur->SetAbgr(0x60808080);
            }
        }
        else {
            actProccess++;
            bossCam->SetMode(5, 0.0f, 0, 0);
            bossBlur->SetAbgr(0x60808080);
            sceVu0UnitMatrix(Mat);
            ClearVector(View);
            dmyPos[2] = 800.0f;
            dmyPos[1] = -4500.0f;
            rot = ccRandF(0.15f);
            sceVu0CopyVector(View, SlaveCore->pos);
            sceVu0RotMatrixZ(Mat, Mat, rot);
            sceVu0ApplyMatrix(dmyPos, Mat, dmyPos);
            sceVu0AddVector(dmyPos, dmyPos, View);
            bossCam->SetFreeCamPosView(dmyPos, View);
        }
        break;
    case 7:
        if (!FightFlg) {
            if (!bossCam->ResetFlg) {
                actProccess++;
                ccBossEffMagicalBallCreate(40.0f, DiscPos, bossBlur, KyviaMagicalBallDamage);
            }
        }
        else {
            actProccess++;
            ccBossEffMagicalBallCreate(40.0f, DiscPos, bossBlur, KyviaMagicalBallDamage);
            QuakeVector[0] = 10.0f;
            QuakeVector[1] = 10.0f;
            QuakeVector[2] = 10.0f;
        }
        break;
    case 8:
        actCount++;
        if (FightFlg && actCount > 35) {
            bossCam->QuakeCam(QuakeVector);
        }
        break;
    case 9:
        if (!FightFlg) {
            if (!bossCam->ResetFlg) {
                actProccess++;
                bossBlur->SetAbgr(DefaultARGB);
            }
        }
        else {
            actProccess++;
            bossBlur->SetAbgr(DefaultARGB);
        }
        break;
    case 10:
        if (!FightFlg) {
            if (SlaveCore->FadeCheck()) {
                ChangeAction(0, 1, 4);
                UnlockPlayer();
            }
        }
        else {
            bossCam->SetMode(6, 0.0f, 0, 0);
            SlaveCore->EndFadeEX();
            ChangeAction(0, 1, 4);
            UnlockPlayer();
        }
        break;
    }
}
void ccBossKyvia04::ThunderboltAtk()
{
    int i;
    ccParticleGenerator* Gp;

    switch (actProccess) {
    case 0:
        if (!FightFlg) {
            if (SlaveCore->GetActNum()) {
                SlaveCore->SetCoreState(8);
                StageID = BeginStageEffect(0x64000000, 15, 15, 0x7E15);
                actProccess++;
                LockPlayer(0);
            }
        }
        else {
            StageID = BeginStageEffect(0x64000000, 15, 15, 0x7E15);
            actProccess++;
            LockPlayer(0);
        }
        QuakeVector[0] = 30.0f;
        QuakeVector[1] = 30.0f;
        QuakeVector[2] = 20.0f;
        Sdat.RndPoint[0] = 10.0f;
        Sdat.RndPoint[1] = 10.0f;
        Sdat.RndPoint[2] = 10.0f;
        Sdat.RndPoint[3] = 0.5f;
        Sdat.DefaultAngle = 0.5f;
        Sdat.RandAngle = 0.9f;
        Sdat.DefaultScale = 2;
        Sdat.RandScale = 3;
        Sdat.Mode = 1;
        Sdat.EFF_SW = 0;
        switch (ThunderType) {
        case 0:
            ThunderTime = 90;
            dat.RndPoint[0] = 0.0f;
            dat.RndPoint[1] = 0.0f;
            dat.RndPoint[2] = 50.0f;
            dat.RndPoint[3] = 0.8f;
            dat.DefaultAngle = 0.0f;
            dat.RandAngle = 3.1415927f;
            dat.DefaultScale = 1;
            dat.RandScale = 4;
            dat.Mode = 1;
            dat.EFF_SW = 0;
            T_NUM = 4;
            T_Range = 500;
            break;
        case 1:
            ThunderTime = 90;
            dat.RndPoint[0] = 100.0f;
            dat.RndPoint[1] = 100.0f;
            dat.RndPoint[2] = 50.0f;
            dat.RndPoint[3] = 0.2f;
            dat.DefaultAngle = 0.0f;
            dat.RandAngle = 3.1415927f;
            dat.DefaultScale = 2;
            dat.RandScale = 5;
            dat.Mode = 1;
            dat.EFF_SW = 1;
            T_NUM = 10;
            T_Range = 400;
            break;
        case 2:
            ThunderTime = 120;
            dat.RndPoint[0] = 50.0f;
            dat.RndPoint[1] = 50.0f;
            dat.RndPoint[2] = 50.0f;
            dat.RndPoint[3] = 1.0f;
            dat.DefaultAngle = 0.0f;
            dat.RandAngle = 3.1415927f;
            dat.DefaultScale = 3;
            dat.RandScale = 10;
            dat.Mode = 1;
            dat.EFF_SW = 1;
            T_NUM = 15;
            T_Range = 350;
            break;
        }
        break;
    case 1:
        if (!FightFlg) {
            if (SlaveCore->CoreState == 6) {
                float Lpos[4];
                float Lrot[4];
                float mat[4][4];

                sceVu0UnitMatrix(mat);
                ClearVector(Lpos);
                ClearVector(Lrot);
                if (ThunderType == 2) {
                    actProccess = 50;
                    bossCam->SetMode(5, 0.0f, 0, 0);
                    Lpos[1] = 3500.0f;
                    cameraGetRot(Lrot, camID);
                    sceVu0RotMatrixX(mat, mat, 0.6f);
                    sceVu0RotMatrixZ(mat, mat, Lrot[2]);
                    sceVu0ApplyMatrix(Lpos, mat, Lpos);
                    sceVu0AddVector(Lpos, DiscPos, Lpos);
                    bossCam->SetFreeCamPosView(Lpos, DiscPos);
                    actCount = 0;
                }
                else {
                    actProccess = 2;
                    switch (DiscLV) {
                    case 1:
                        bossCam->SetMode(3, ccGetDist(pos, DiscPos) + 2000.0f, 0, 0);
                        break;
                    case 2:
                        bossCam->SetMode(3, ccGetDist(pos, DiscPos) + 2000.0f, 0, 0);
                        break;
                    case 3:
                        bossCam->SetMode(3, ccGetDist(pos, DiscPos) + 2000.0f, 0, 0);
                        break;
                    }
                }
            }
        }
        else {
            float Lpos[4];
            float Lrot[4];
            float mat[4][4];

            sceVu0UnitMatrix(mat);
            ClearVector(Lpos);
            ClearVector(Lrot);
            if (ThunderType == 2) {
                actProccess = 50;
                bossCam->SetMode(5, 0.0f, 0, 0);
                Lpos[1] = 3500.0f;
                cameraGetRot(Lrot, camID);
                sceVu0RotMatrixX(mat, mat, 0.6f);
                sceVu0RotMatrixZ(mat, mat, Lrot[2]);
                sceVu0ApplyMatrix(Lpos, mat, Lpos);
                sceVu0AddVector(Lpos, DiscPos, Lpos);
                bossCam->SetFreeCamPosView(Lpos, DiscPos);
                actCount = 0;
            }
            else {
                actProccess = 2;
                switch (DiscLV) {
                case 1:
                    bossCam->SetMode(3, ccGetDist(pos, DiscPos) + 2000.0f, 0, 0);
                    break;
                case 2:
                    bossCam->SetMode(3, ccGetDist(pos, DiscPos) + 2000.0f, 0, 0);
                    break;
                case 3:
                    bossCam->SetMode(3, ccGetDist(pos, DiscPos) + 2000.0f, 0, 0);
                    break;
                }
            }
        }
        break;
    case 50: {
        float Ltemp[4];
        float Ltview[4];
        float Lpos[4];
        float Lrot[4];
        float dmy[4];
        float mat[4][4];

        cameraGetPos(Ltemp, camID);
        cameraGetView(Ltview, camID);
        sceVu0UnitMatrix(mat);
        ClearVector(Lpos);
        ClearVector(Lrot);
        ClearVector(dmy);
        cameraGetRot(Lrot, camID);
        Lpos[1] = -8.0f;
        Lpos[2] = -4.0f;
        Ltview[2] += 5.0f;
        sceVu0RotMatrixZ(mat, mat, Lrot[2]);
        sceVu0ApplyMatrix(Lpos, mat, Lpos);
        sceVu0AddVector(Ltemp, Ltemp, Lpos);
        bossCam->SetFreeCamPosView(Ltemp, Ltview);
        if (ThunderSound()) {
            int bossNo;
            float boltvec[4];
            ccBossEffThunderbolt* bolt;

            actProccess = 3;
            actCount = 0;
            ClearVector(boltvec);
            boltvec[2] = 500.0f;
            bossNo = ccBossEffThunderboltCreate(DiscPos, ThunderTime, T_Range, T_NUM, &dat);
            bolt = (ccBossEffThunderbolt*)ccGetBossEffAdrs(bossNo);
            sceVu0CopyVector(bolt->DefaultData.OffSet, boltvec);
        }
        break;
    }
    case 2: {
        ccChar* ch;
        int bossNo;
        float boltvec[4];
        float boltpos[4];
        ccBossEffThunderbolt* bolt;

        ClearVector(boltvec);
        boltvec[2] = 500.0f;
        if (ThunderSound() && !bossCam->ResetFlg) {
            for (i = 0; i < 3; i++) {
                ch = ccPartyManager.memberChar[i];
                if (ccCheckTarget(ch) && ch->HP > 0) {
                    CopyPosOf(boltpos, ch);
                    ccBossEffThunderboltCreate(boltpos, ThunderTime, 50, 3, &Sdat);
                    if (ThunderType == 0) {
                        MissileSmokeGenerator[17].gLife = ThunderTime;
                        MissileSmokeGenerator[17].gRadius = 50.0f;
                        MissileSmokeGenerator[17].pGenRate = 20.0f;
                        Gp = new ccParticleGenerator(&MissileSmokeGenerator[17], &MissileSmokeForceField[9], 0, 0, 0);
                        sceVu0CopyVector(Gp->pos, boltpos);
                        if (Gp) {
                            Gp->distSW = 0;
                        }
                        startParticleGenerator(Gp);
                    }
                }
            }
            if (ThunderType == 1) {
                bossNo = ccBossEffThunderboltCreate(DiscPos, ThunderTime, T_Range, T_NUM, &dat);
                bolt = (ccBossEffThunderbolt*)ccGetBossEffAdrs(bossNo);
                sceVu0CopyVector(bolt->DefaultData.OffSet, boltvec);
            }
            actProccess = 3;
        }
        break;
    }
    case 3:
        if (ThunderType == 2) {
            if (actCount < 5) {
                QuakeVector[0] = 30.0f;
                QuakeVector[1] = 30.0f;
                QuakeVector[2] = 400.0f;
            }
            if (actCount == 10) {
                QuakeVector[0] = 10.0f;
                QuakeVector[1] = 10.0f;
                QuakeVector[2] = 200.0f;
            }
            if (actCount == 20) {
                QuakeVector[0] = 10.0f;
                QuakeVector[1] = 10.0f;
                QuakeVector[2] = 100.0f;
            }
        }
        if (actCount == 30) {
            QuakeVector[0] = 10.0f;
            QuakeVector[1] = 10.0f;
            QuakeVector[2] = 20.0f;
        }
        if (actCount == ThunderTime / 2) {
            QuakeVector[0] = 30.0f;
            QuakeVector[1] = 30.0f;
            QuakeVector[2] = 40.0f;
        }
        ThunderDmg();
        bossCam->QuakeCam(QuakeVector);
        if (actCount++ == ThunderTime) {
            actProccess = 4;
            actCount = 0;
        }
        break;
    case 4:
        if (actCount++ == 30) {
            actProccess = 7;
            actCount = 0;
        }
        break;
    case 7:
        if (!FightFlg) {
            SlaveCore->SetCoreState(7);
        }
        if (ThunderType == 2) {
            if (bossCam) {
                bossCam->SetMode(6, 0.0f, 0, 0);
            }
        }
        else {
            if (bossCam) {
                bossCam->SetMode(4, 0.0f, 0, 0);
            }
        }
        actProccess++;
        EndStageEffect(StageID, 0x64000000, 35);
        break;
    case 8:
        if (bossCam) {
            if (!bossCam->ResetFlg) {
                actProccess++;
            }
        }
        else {
            actProccess++;
        }
        break;
    case 9:
        if (!FightFlg) {
            if (SlaveCore->FadeCheck()) {
                ChangeAction(0, 1, 4);
                UnlockPlayer();
            }
        }
        else {
            SlaveCore->EndFadeEX();
            ChangeAction(0, 1, 4);
            UnlockPlayer();
        }
        break;
    }
}
// Inferred inline API; the name is ours.
static inline ccChar* LeaderOf(ccParty* p)
{
    return p->memberChar[0];
}

// Full-screen flash from the given origin. The name is ours.
static inline void FullFlash(int t, int c, float x, float y)
{
    scFadeDef->EntryFlash(t, c, x, y, 512.0f, 384.0f);
}

// Megid Flame at full strength: a long flash, then the blast hits the party leader.
void ccBossKyvia04::BIGMegidFlame()
{
    ccParticleGenerator* gp;
    float megidView[4];
    float megidPos[4];
    float megidMat[4][4];
    float TogetPos[4];
    float GpPos[4];
    unsigned int abgr;

    switch (actProccess) {
    case 0:
        actProccess++;
        OpenBossMenu(ccMenu, 0x69, 0);
        break;
    case 1:
        if (ccMenu->CheckMenuType() == -1) {
            actProccess++;
            FullFlash(50, 0x80FFFFFF, 0.0f, 0.0f);
            bossCam->SetMode(5, 0.0f, 0, 0);
            ClearVector(megidPos);
            ClearVector(megidView);
            sceVu0UnitMatrix(megidMat);
            megidView[1] = -700.0f;
            megidView[2] = 1200.0f;
            megidPos[1] = -4000.0f;
            megidPos[2] = 1400.0f;
            bossCam->SetFreeCamPosView(megidPos, megidView);
            bossBlur->SetAbgr(0x70808080);
            bossBlur->SetScale(1.02f);
            LockPlayer(0);
            if (FightFlg) {
                ClearVector(TogetPos);
                TogetPos[0] = 0.0f;
                TogetPos[1] = -1700.0f;
                TogetPos[2] = 1000.0f;
                TogetherCharPos(TogetPos, 0);
            }
        }
        break;
    case 2:
        actCount++;
        if (actCount == 90) {
            actProccess++;
        }
        if (actCount == 10) {
            ClearVector(GpPos);
            GpPos[1] = -700.0f;
            GpPos[2] = 1200.0f;
            gp = new ccParticleGenerator(&KyviaGenerator[20], &KyviaGeneratorForceField[22], 0, 0, 0);
            sceVu0CopyVector(gp->pos, GpPos);
            gp->distSW = 0;
            startParticleGenerator(gp);
            GpPos[1] = -400.0f;
            GpPos[2] = 1800.0f;
            gp = new ccParticleGenerator(&KyviaGenerator[21], &KyviaGeneratorForceField[22], &KyviaGeneratorForceField[26], &KyviaGeneratorForceField[27], 0);
            sceVu0CopyVector(gp->pos, GpPos);
            gp->distSW = 0;
            startParticleGenerator(gp);
            gp = new ccParticleGenerator(&KyviaGenerator[22], &KyviaGeneratorForceField[22], &KyviaGeneratorForceField[26], &KyviaGeneratorForceField[27], 0);
            sceVu0CopyVector(gp->pos, GpPos);
            gp->distSW = 0;
            startParticleGenerator(gp);
            ccBossSkillDamage(SlaveCore, LeaderOf(&ccPartyManager), 0x37);
        }
        break;
    case 3:
        abgr = bossBlur->m_abgr;
        if (abgr <= DefaultARGB && anmStatus) {
            bossBlur->SetScale(1.0f);
            bossBlur->SetAbgr(DefaultARGB);
            ChangeAction(0, 1, 4);
            UnlockPlayer();
            bossCam->SetMode(6, 0.0f, 0, 0);
            if (FightFlg) {
                SlaveCore->EndFadeEX();
            }
            actProccess++;
        }
        else if (DefaultARGB < abgr) {
            abgr -= 0x1000000;
            bossBlur->SetAbgr(abgr);
        }
        break;
    }
}
// Hell's Gate: before the final form it opens at the current core point; afterwards, on a target.
void ccBossKyvia04::HellE_Atk()
{
    switch (actProccess) {
    case 0:
        if (!FightFlg) {
            if (SlaveCore->GetActNum()) {
                SlaveCore->SetCoreState(8);
                actProccess++;
                LockPlayer(0);
            }
        }
        else {
            actProccess++;
            LockPlayer(0);
        }
        break;
    case 1:
        if (!FightFlg) {
            if (SlaveCore->CoreState == 6) {
                HeDataSet hdata;

                hdata.blur = bossBlur;
                hdata.bossCam = bossCam;
                hdata.cbFunc = Kyvia_HellE_Damage;
                hdata.target = KyviaRndTarget();
                hdata.KyviaLV = DiscLV - 1;
                HellSpecialExpressCreate(CoreAppearPos[DiscLV - 1], &hdata);
                TogetherCharPos(CoreAppearPos[DiscLV - 1], 1);
                actProccess++;
            }
        }
        else {
            float testpos[4];
            HeDataSet hdata;

            hdata.blur = bossBlur;
            hdata.bossCam = bossCam;
            hdata.cbFunc = Kyvia_HellE_Damage;
            hdata.target = KyviaRndTarget();
            sceVu0CopyVector(testpos, hdata.target->pos);
            hdata.KyviaLV = DiscLV - 1;
            HellSpecialExpressCreate(testpos, &hdata);
            TogetherCharPos(testpos, 0);
            actProccess++;
        }
        break;
    case 5:
        if (actCount++ == 60) {
            if (!FightFlg) {
                SlaveCore->SetCoreState(7);
            }
            actProccess++;
        }
        break;
    case 6:
        if (!FightFlg) {
            if (SlaveCore->FadeCheck()) {
                ChangeAction(0, 1, 4);
                UnlockPlayer();
            }
        }
        else {
            SlaveCore->EndFadeEX();
            ChangeAction(0, 1, 4);
            UnlockPlayer();
        }
        break;
    }
}
// Inferred inline API; the name is ours.
static inline int KyviaRndSkill()
{
    int num = 7;

    return Skill_KYVIA_VARIOUS[abs(ccRand() % num)];
}

// The core casts five random spells at random targets.
void ccBossKyvia04::Skill_Atk()
{
    float OffSetPos[4];
    float dummypos[4];
    ccDummyPosChunk* dmy;
    ccParticleGenerator* gp;
    float View[4];
    float dmyPos[4];
    float rot;
    float Mat[4][4];

    switch (actProccess) {
    case 0:
        actProccess++;
        ClearVector(OffSetPos);
        ClearVector(dummypos);
        OffSetPos[1] = -900.0f;
        OffSetPos[2] = 1500.0f;
        dmy = (ccDummyPosChunk*)worldman->eventmap->ccs->GetChunkAdrsF("DMY_marker01", 0);
        sceVu0AddVector(dummypos, dummypos, OffSetPos);
        dummypos[3] = 1.0f;
        gp = new ccParticleGenerator(&MissileSmokeGenerator[29], &MissileSmokeForceField[10], &MissileSmokeForceField[21], 0, 0);
        sceVu0CopyVector(gp->pos, dummypos);
        gp->distSW = 0;
        startParticleGenerator(gp);
        LockPlayer(0);
        bossCam->SetMode(5, 0.0f, 0, 0);
        sceVu0UnitMatrix(Mat);
        ClearVector(View);
        dmyPos[2] = 800.0f;
        dmyPos[1] = -4500.0f;
        rot = ccRandF(0.15f);
        sceVu0CopyVector(View, SlaveCore->pos);
        sceVu0RotMatrixZ(Mat, Mat, rot);
        sceVu0ApplyMatrix(dmyPos, Mat, dmyPos);
        sceVu0AddVector(dmyPos, dmyPos, View);
        bossCam->SetFreeCamPosView(dmyPos, View);
        break;
    case 1:
        actCount++;
        if (actCount == 3) {
            targetChar = KyviaRndTarget();
            ccItemSkillRequest(SlaveCore, targetChar, KyviaRndSkill(), 0);
        }
        if (actCount == 10) {
            targetChar = KyviaRndTarget();
            ccItemSkillRequest(SlaveCore, targetChar, KyviaRndSkill(), 0);
        }
        if (actCount == 20) {
            targetChar = KyviaRndTarget();
            ccItemSkillRequest(SlaveCore, targetChar, KyviaRndSkill(), 0);
        }
        if (actCount == 40) {
            targetChar = KyviaRndTarget();
            ccItemSkillRequest(SlaveCore, targetChar, KyviaRndSkill(), 0);
        }
        if (actCount == 50) {
            targetChar = KyviaRndTarget();
            ccItemSkillRequest(SlaveCore, targetChar, KyviaRndSkill(), 0);
        }
        if (anmStatus) {
            actProccess++;
        }
        break;
    case 2:
        bossCam->SetMode(6, 0.0f, 0, 0);
        UnlockPlayer();
        ChangeAction(0, 0, 4);
        SlaveCore->EndFadeEX();
        break;
    }
}
// Thunder strikes on a per-type schedule; the last one lands at ThunderTime.
void ccBossKyvia04::ThunderDmg()
{
    switch (ThunderType) {
    case 0:
        if (actCount == 10) {
            ThunderFlash(10, 0x50FFFFFF);
            ccBossSkillDamage(CORE_THIS, pos, 0x31);
        }
        if (actCount == 25) {
            ThunderFlash(10, 0x60FFFFFF);
            ccBossSkillDamage(CORE_THIS, pos, 0x31);
        }
        if (actCount == 30) {
            ThunderFlash(15, 0x30FFFFFF);
            ccBossSkillDamage(CORE_THIS, pos, 0x31);
        }
        if (actCount == 50) {
            ThunderFlash(10, 0x50FFFFFF);
            ccBossSkillDamage(CORE_THIS, pos, 0x31);
        }
        if (actCount == 78) {
            ThunderFlash(5, 0x60FFFFFF);
            ccBossSkillDamage(CORE_THIS, pos, 0x31);
        }
        if (actCount == ThunderTime) {
            ThunderFlash(10, 0x08FFFFFF);
            ccBossSkillDamage(CORE_THIS, pos, 0x31);
        }
        break;
    case 1:
        if (actCount == 5) {
            ThunderFlash(10, 0x50FFFFFF);
            ccBossSkillDamage(CORE_THIS, pos, 0x31);
        }
        if (actCount == 20) {
            ThunderFlash(10, 0x60FFFFFF);
            ccBossSkillDamage(CORE_THIS, pos, 0x31);
        }
        if (actCount == 40) {
            ThunderFlash(15, 0x30FFFFFF);
            ccBossSkillDamage(CORE_THIS, pos, 0x31);
        }
        if (actCount == 55) {
            ThunderFlash(10, 0x50FFFFFF);
            ccBossSkillDamage(CORE_THIS, pos, 0x31);
        }
        if (actCount == 80) {
            ThunderFlash(5, 0x60FFFFFF);
            ccBossSkillDamage(CORE_THIS, pos, 0x32);
        }
        if (actCount == ThunderTime) {
            ThunderFlash(10, 0x08FFFFFF);
            ccBossSkillDamage(CORE_THIS, pos, 0x32);
        }
        break;
    case 2:
        if (actCount == 25) {
            ThunderFlash(10, 0x50FFFFFF);
            ccBossSkillDamage(CORE_THIS, pos, 0x31);
        }
        if (actCount == 50) {
            ThunderFlash(10, 0x60FFFFFF);
            ccBossSkillDamage(CORE_THIS, pos, 0x31);
        }
        if (actCount == 75) {
            ThunderFlash(15, 0x30FFFFFF);
            ccBossSkillDamage(CORE_THIS, pos, 0x32);
        }
        if (actCount == 80) {
            ThunderFlash(10, 0x50FFFFFF);
            ccBossSkillDamage(CORE_THIS, pos, 0x32);
        }
        if (actCount == 90) {
            ThunderFlash(5, 0x60FFFFFF);
            ccBossSkillDamage(CORE_THIS, pos, 0x32);
        }
        if (actCount == ThunderTime) {
            ThunderFlash(10, 0x08FFFFFF);
            ccBossSkillDamage(CORE_THIS, pos, 0x32);
        }
        break;
    }
}
// Lightning flashes and thunder; returns 1 when the sequence ends.
unsigned char ccBossKyvia04::ThunderSound()
{
    actCount++;
    if (actCount == 10) {
        ThunderFlash(10, 0x50FFFFFF);
        ccSeOn3D(0x29, DiscPos);
    }
    if (actCount == 25) {
        ThunderFlash(2, 0x60FFFFFF);
    }
    if (actCount == 30) {
        ThunderFlash(10, 0x30FFFFFF);
    }
    if (actCount == 50) {
        ThunderFlash(6, 0x50FFFFFF);
    }
    if (actCount == 80) {
        ThunderFlash(5, 0x60FFFFFF);
        actCount = 0;
        return 1;
    }
    return 0;
}
void ccBossKyvia04::Slave()
{
    int sn;
    kyviaCore* slv;
    int i;

    for (sn = 0; sn < 1; sn++) {
        if (slaveNum[sn]) {
            slv = (kyviaCore*)slaveCtrl[sn];
            for (i = 0; i < slaveNum[sn]; i++) {
                slv->Main();
                slv++;
            }
        }
    }
}
// Starts the first idle core of group sn at the next appearance point; returns its slave ID or -1.
int ccBossKyvia04::EntrySlave(int sn, int on)
{
    int ret;
    kyviaCore* slv;
    int i;

    ret = -1;
    slv = (kyviaCore*)slaveCtrl[sn];
    for (i = 0; i < slaveNum[sn]; i++) {
        if (slv->CheckExit()) {
            slv->OffExit();
            slv->Order(on);
            if (FightFlg) {
                slv->KyviaExModeOn();
                slv->SetEnterPos(CoreAppearPos[CoreLvCount]);
            }
            else {
                slv->SetEnterPos(CoreAppearPos[CoreLvCount]);
            }
            CoreLvCount++;
            ret = slv->CheckSlaveID();
            break;
        }
        slv++;
    }
    return ret;
}
