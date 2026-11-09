#define ENTRYAFTERIMAGE_T_CTOR
#define CCCHAR_BOSS_PARAM

#include "include_asm.h"
#include "source/boss02.h"
#include "source/BreakMirror.h"
#include "system/libcc3d.h"
#include "system/thread.h"
#include "system/system.h"
#include "system/libccs.h"
#include "system/fade.h"
#include "source/particle.h"
#include "source/skillparam.h"
#include "source/skill.h"
#include "source/sndlib.h"
#include "source/world_man.h"
#include "source/area.h"
#include "source/menu.h"
#include "source/camera.h"
#include "source/bosscam.h"
#include "source/calc.h"
#include "source/party.h"
#include "source/gamectrl.h"
#include "source/player.h"
#include "math.h"
#include "stdlib.h"

class ccBufferSampling;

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
}; /* size 0x30 */

class ccBossEffCinemaFade;
class ccBossEffManager {
public:
    /* 0x00 */ ccBossEffCinemaFade* m_cinema;
    /* 0x04 */ ccBossBlur m_blur;
    /* 0x34 */ ccIBossEff* m_effTbl[1024];
    /* 0x1034 */ unsigned char m_bInitialized;
}; /* size 0x1038 */

extern ccBossEffManager* _g_bossEffManager;
void ccEntryCmnd(ccChar* ch);

class ccDamUprStr;
class ccEffectElement;
ccDamUprStr* ccEntryFlyFontNew(int col, int num, float* pos, ccChar* ch, float sx, float sy);
void ccHitMarkDisp(ccChar* v, ccChar* p);
void ccClearSpcCondition();
int ccSkillCheckType(int id);
ccEffectElement* effResistantShield(ccChar* ch, int type, int size);
extern int compulsionGameOver;

class ccEffSamonRing : public ccIBossEff {
public:
    /* 0x10 */ sceVu0FVECTOR Pos;
    /* 0x20 */ sceVu0FVECTOR Rot;
    /* 0x30 */ sceVu0FVECTOR Scale;
    /* 0x40 */ sceVu0FVECTOR Spoint;
    /* 0x50 */ char* CMPSTR;
    /* 0x54 */ char* CLUTSTR;
    /* 0x58 */ char* CLUT;
    /* 0x5C */ char* CCSSTR;
    /* 0x60 */ unsigned char EnyFlg;
    /* 0x64 */ int Flg;
    /* 0x68 */ int* FlgP;
    /* 0x6C */ float Transparency;
    /* 0x70 */ float Tpoint;
    /* 0x74 */ ccStream* Effccsc;
    /* 0x78 */ ccClump* EffCmp;

    void SetPosRot(float* pos, float* rot);
    void BurstTransparency(float t);
    void BurstScale(float* s);
}; /* size 0x80 */
typedef char check_size_ccEffSamonRing[sizeof(ccEffSamonRing) == 0x80 ? 1 : -1];

extern ccChar* cmndPcRoot;
extern ccParticleGeneratorParam InisFieldGenerator[5];
extern ccParticleForceFieldParam InisFieldForceField[];
extern ccParticleGeneratorParam TornadoGenerator;
extern ccParticleForceFieldParam TornadoForceField[3];
extern ccParticleGeneratorParam BurstGenerator[5];
extern ccParticleForceFieldParam BurstForceField[6];
extern ccScFade* scFadeDef;
ccSkillParam* ccGetBossSkillParam(int skillID);
int ccBossEffSamonRingCreate(float* pos, float* rot, float* scale, int mode);
ccIBossEff* ccGetBossEffAdrs(int id);
void ccBossEffWaveShockCreate(float* pos, float* dirc, float scale);
int ccRand();
int ccBossEffMagicSquareCreate(float* pos, int mode);
extern "C" void CalcReal__6ccCharFi(ccChar* ch, int n);
int ccBossEffIceMissileCreate(float (*Bdata)[4], int flg, int (*cbFunc)(float*, int), ccBossCam* Cam);
int ccBossEffLightningMissileCreate(float (*Bdata)[4], int flg, int (*cbFunc)(float*, int), ccBossCam* Cam);
int ccBossEffBlazeMissileCreate(float (*Bdata)[4], int flg, int (*cbFunc)(float*, int), ccBossCam* Cam);

void ccSeOn3DNote(int code, float* pos, char note);

static char* boss02AnmTbl[15] = { "ANM_ex21nut0", "ANM_ex21dmg0", "ANM_ex21dmg0", "ANM_ex21nut0", "ANM_ex21nut0", 0, 0, "ANM_ex21dmg0", 0, 0, 0, 0, "ANM_ex2xnut0", 0,
                                  "ANM_ex2xdea0" };

int Pattern[150] = { 6,   3,  25, 2,  11, 200, 7,  16,  26, 5,  1,  16, 3,  25, 27, 20, 0,  26, 13,  25, 27, 20, 0,  26, 1,  16, 8,  5,  25, 27,
                     20,  0,  26, 4,  25, 2,   11, 200, 7,  16, 26, 29, 1,  25, 27, 10, 28, 19, 26,  6,  3,  1,  16, 5,  25, 10, 17, 26, 6,  1,
                     16,  6,  25, 2,  11, 200, 7,  16,  26, 4,  25, 27, 20, 0,  26, 1,  25, 27, 10,  28, 19, 26, 6,  1,  5,  21, 13, 25, 2,  11,
                     200, 7,  16, 26, 3,  25,  27, 20,  0,  26, 1,  6,  29, 1,  16, 4,  1,  25, 27,  10, 28, 19, 26, 6,  1,  5,  25, 27, 20, 0,
                     26,  16, 3,  1,  16, 21,  3,  1,   25, 27, 10, 28, 19, 26, 6,  25, 2,  11, 400, 7,  26, 6,  5,  25, 10, 17, 26, 6,  29, 30 };

int EPITAPH_Pattern[53] = { 5,   1, 25, 27, 20, 0,  26, 5,  3, 2,  3, 16, 5, 4, 25, 27, 20, 0,   26, 3,  1,  16, 3, 1,  25, 2, 11,
                            200, 7, 16, 26, 3,  25, 27, 20, 0, 26, 2, 4,  5, 9, 25, 2,  11, 200, 7,  16, 26, 1,  4, 13, 16, 29 };

short Skill_VARIOUS_INIS[7] = { 156, 157, 158, 159, 160, 161, 162 };

short Skill_DOWNER_INIS[12] = { 163, 164, 165, 166, 167, 168, 169, 170, 171, 172, 173, 174 };

static void ccThBoss02Delete(void* bs)
{
    delete (ccBoss02*)bs;
}

void ccThBoss02(ccTscb* tscb)
{
    ccBoss02* bs;
    tscb->name = "BOSS02";
    bs = new ccBoss02;
    tscb->func = ccThBoss02Delete;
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

#ifdef NON_MATCHING
ccBoss02::ccBoss02()
{
    ccDummyPosChunk* dmy;
    ccBoss02Slave* slv;
    int Num;
    int PAT_NUM;
    int i;
    ActionStartFlg = 0.0f;
    m = 0.0f;
    PosB = 0.0f;
    PosA = 0.0f;
    cou = 0;
    DMGcou = 0;
    endFlg = 1;
    SubNO = 0;
    NO = 0;
    PFlg = 1;
    AFcou = 0;
    AFtiming = 3;
    MoveFlg = 0;
    MonsterID = 0;
    Alpha = 1.0f;
    ActionFlg = 0;
    EntryFlg = 0;
    bossCam = 0;
    EPITAPH_FLG = 0;
    ddFlg = 0;
    Escape = 0;
    PatEndFlg = 1;
    ExSpinBackFlg = 0;
    EscapeActCou = 0;
    DmgWait = 500;
    Dmgtime = 600;
    DmgCount = maxHP;
    BackStepDist = 0;
    NowMode = 0;
    LockTargetFlg = 2;
    ClearVector(InitVector);
    targetPOS = &InitVector;
    THIS = this;
    MAXRangeX = 2200.0f;
    MAXRangeY = 2200.0f;
    Num = 0;
    PatEndMode[0] = -1;
    PatEndMode[1] = -1;
    PatEndMode[2] = -1;
    for (i = 0; i < 150; i++) {
        if (Pattern[i] == 29) {
            PatEndMode[Num] = i;
            Num++;
        }
    }
    SetBaseParam(ccGetBossParam(1), &param);
    cheatHP = 1;
    actAnmTbl = boss02AnmTbl;
    OffExit();
    OnDraw();
    OnBodyHit();
    OnCheatHP();
    sceVu0CopyVector(pos, plw.pw->pos);
    sceVu0CopyVector(dirc, plw.pw->dirc);
    pos[1] += 1500.0f;
    pos[2] += 20.0f;
    Hipos = pos[2];
    InitBossCamera(200.0f, 900.0f);
    sceVu0CopyVector(bodyHit.pos, pos);
    bodyHit.radius = base->width;
    bodyHit.height = base->height;
    bodyHit.type = base->type;
    bodyHit.SetHitSW(1);
    ccsc = ccStream::GetCCSAdrs("x21");
    anm = new ccAnm;
    anm->SetAnm(ccsc, "ANM_ex21nut0", 0);
    ChangeAction(0, 0, 4);
    t.color = 0x187500;
    t.colorAlpha = 30.0f;
    t.colorSpd = 0.0f;
    t.maxFrame = 80.0f;
    t.transparency = 0.5f;
    t.transSpd = -0.02f;
    InitBossEffect(30);
    InitAfterImage(anm, 40);
    InitStageEffect();
    DefaultARGB = 0x30808080;
    ExARGB = 0x60808080;
    bossBlur = &_g_bossEffManager->m_blur;
    bossBlur->Enable();
    bossBlur->m_abgr = DefaultARGB;
    bossBlur->m_scale = 1.01f;
    bossBlur->m_rot = 0.02f;
    ClearVector(QuakeVector);
    QuakeVector[0] = 5.0f;
    QuakeVector[1] = 5.0f;
    QuakeVector[2] = 5.0f;
    anmw = new ccAnm;
    anmw->SetAnm(ccscEff, "ANM_xx11wave", 0);
    slaveNum[0] = 3;
    slaveCtrl[0] = new ccBoss02Slave[3];
    slv = (ccBoss02Slave*)slaveCtrl[0];
    for (i = 0; i < 3; i++) {
        slv->SetMaster(this, i);
        slv->MyNo = i;
        slv++;
    }
    dmy = (ccDummyPosChunk*)worldman->eventmap->ccs->GetChunkAdrsF("DMY_center01", 0);
    sceVu0CopyVector(vecCenter, dmy->pos);
    ccTransPosW2P(vecCenterP, vecCenter);
    bparam = (ccBossParam*)personality;
    bdata = ccGetBossParam(1);
    ccEntryCmnd(this);
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss02", __ct__8ccBoss02Fv);
#endif

ccBoss02::~ccBoss02()
{
    delete clump;
    delete anm;
    delete anmw;
    delete[] (ccBoss02Slave*)slaveCtrl[0];
}

void ccBoss02::Move()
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
            pos[2] = Hipos;
        }
    }
}

#ifdef NON_MATCHING
void ccBoss02::Action()
{
    int pn;
    float Z;
    sceVu0FVECTOR tempPos;
    ccBoss02Slave* slv;
    int dirCou;
    unsigned char check = 0;
    switch (actNum) {
    case 1:
        if (actProccess == 0) {
            dirCou = ccRand() % 4;
            ccSeOn3DNote(195, pos, dirCou + 63);
            actProccess++;
        }
        if (anmStatus) {
            if (EPITAPH_FLG == 0) {
                ChangeAction(0, 0, 4);
            }
            if (EPITAPH_FLG == 1) {
                ChangeAction(12, 0, 4);
            }
        }
        SpdDown(0.0f, 5.0f);
        return;
    case 2:
        if (actProccess == 0) {
            dirCou = ccRand() % 4;
            ccSeOn3DNote(195, pos, dirCou + 67);
            actProccess++;
        }
        if (anmStatus) {
            if (EPITAPH_FLG == 0) {
                ChangeAction(0, 0, 4);
            }
            if (EPITAPH_FLG == 1) {
                ChangeAction(12, 0, 4);
            }
        }
        SpdDown(0.0f, 5.0f);
        return;
    case 7:
        switch (actProccess) {
        case 0:
            anm->frameSpd = 0xF00;
            actProccess++;
            bossBlur->m_abgr = ExARGB;
            return;
        case 1:
            if (actCount++ < 121) {
                if (anmStatus) {
                    anm->SetAnm((ccAnmChunk*)ccsc->GetChunkAdrsF(actAnmTbl[actNum], 0), 0);
                    dirCou = ccRand() % 4;
                    ccSeOn3DNote(195, pos, dirCou + 67);
                    return;
                }
                return;
            }
            bossBlur->m_abgr = DefaultARGB;
            anm->frameSpd = 256;
            actProccess++;
            ChangeAction(0, 0, 4);
            return;
        }
        break;
    case 3:
        SpdDown(0.0f, 5.0f);
        switch (actProccess) {
        case 0:
            Rotate = 0.1f;
            Dircsub = dirc[2];
            SubHi = pos[2];
            flg = -1;
            temphi = 0;
            moveDirc = 0.0f;
            ccSetDirc(&dirc[2], targetDirc, 256);
            EraseCmndTarget();
            actProccess++;
            return;
        case 1:
            if (temphi < 25) {
                moveVector[2] = 50.0f;
                temphi++;
                Rotate += 0.6f;
                dirc[2] = Dircsub + Rotate;
                if (Rotate > 3.14) {
                    flg = 1;
                    temphi++;
                    Rotate = -3.14f;
                    return;
                }
            }
            else {
                ccSeOn3D(224, pos);
                actProccess = 2;
                return;
            }
            break;
        case 2:
            AllAttack();
            return;
        }
        break;
    case 4:
        SetCameraEyes();
        if (actProccess != 0) {
            return;
        }
        SpdDown(0.0f, 5.0f);
        LockPlayer(0);
        return;
    case 5:
        SetCameraEyes();
        SpdDown(0.0f, 5.0f);
        switch (actProccess) {
        case 0:
            LockPlayer(0);
            ((ccBoss02Slave*)slaveCtrl[0])->EnemyAttackStream(MonsterID);
            actProccess = 1;
            return;
        case 1:
            if (ccMenu->CheckMenuType() == -1) {
                actProccess = 5;
                ClearVector(ZoomVec);
                ClearVector(ZoomView);
                sceVu0UnitMatrix(CamMat);
                bossCam->SetMode(5, 0.0f, 0, 0);
                sceVu0RotMatrixZ(CamMat, CamMat, ccGetDirc(targetPos, pos));
                ZoomVec[1] += 1500.0f;
                ZoomVec[2] += 350.0f;
                sceVu0ApplyMatrix(tempPos, CamMat, ZoomVec);
                sceVu0AddVector(tempPos, targetPos, tempPos);
                bossCam->SetFreeCamPosView(tempPos, pos);
                return;
            }
            break;
        case 5: {
            slv = (ccBoss02Slave*)slaveCtrl[0];
            for (int i = 0; i < 3; i++) {
                slv->EndFlg = 0;
                slv->SetMonster(MonsterID);
                sceVu0CopyVector(slv->TargetPOS, *targetPOS);
                slv->bcamera = bossCam;
                EntrySlave(0, 1);
                slv++;
            }
            actProccess++;
        }
        case 6: {
            slv = (ccBoss02Slave*)slaveCtrl[0];
            for (int i = 0; i < 3; i++) {
                if (slv->EndFlg) {
                    if (i == 2 && slv->EndFlg == 1) {
                        check = 1;
                    }
                    slv++;
                }
                else {
                    break;
                }
            }
            if (check) {
                UnlockPlayer();
                bossCam->SetMode(6, 0.0f, 0, 0);
                actProccess = 0;
                cou = 0;
                endFlg = 0;
                ActionStartFlg = 1.0f;
                ExSpinBackFlg = 0;
                MonsterID++;
                if (MonsterID == 3) {
                    MonsterID = 0;
                }
                ChangeAction(0, 1, 4);
                return;
            }
            break;
        }
        }
        break;
    case 6:
        SetCameraEyes();
        switch (actProccess) {
        case 0:
            if (ccCheckTarget(targetChar)) {
                pn = ccPartyManager.CheckMemberID(targetChar->base->id);
                ccMenu->streamNum = 42;
                ccMenu->streamFlag = 1 << pn;
                ccMenu->openReqNum = 0x104A;
                ccMenu->mode = 0;
                ccMenu->firstTime = 1;
                actProccess = 1;
                return;
            }
            actProccess = 5;
            return;
        case 1:
            if (ccMenu->CheckMenuType() == -1) {
                ExSpinBackFlg = 0;
                targetChar->EntryAffect(this, 13, 0, 0, 0);
                ChangeAction(0, 1, 4);
                UnlockPlayer();
                return;
            }
            break;
        case 5:
            ExSpinBackFlg = 0;
            UnlockPlayer();
            ChangeAction(0, 1, 4);
            return;
        }
        break;
    case 11:
        cheatHP = 0;
        anm->SetAnm(ccsc, "ANM_ex2xnut0", 0);
        ChangeAction(12, 3, 4);
        ResetData();
        NO = -1;
        return;
    case 13:
        SpdDown(0.0f, 5.0f);
        switch (actProccess) {
        case 0:
            Rotate = 0.1f;
            Dircsub = dirc[2];
            SubHi = pos[2];
            flg = -1;
            temphi = 0;
            moveDirc = 0.0f;
            ccSetDirc(&dirc[2], targetDirc, 256);
            EraseCmndTarget();
            actProccess++;
            return;
        case 1:
            if (temphi < 25) {
                moveVector[2] = 50.0f;
                temphi++;
                Rotate += 0.6f;
                dirc[2] = Dircsub + Rotate;
                if (Rotate > 3.14) {
                    flg = 1;
                    temphi++;
                    Rotate = -3.14f;
                    return;
                }
            }
            else {
                AllAttack();
                return;
            }
            break;
        }
        break;
    case 14:
        switch (actProccess) {
        case 0:
            OffBodyHit();
            ccDeleteCmnd(this);
            moveSpd = 0.0f;
            ClearVector(moveVector);
            Alpha = 1.0f;
            DeadEff = BeginDeadEffect(3500.0f, 100.0f);
            actProccess++;
            return;
        case 1:
            if (!DeadEff->m_bEnabled) {
                actProccess++;
                return;
            }
            break;
        case 2:
            if (actCount++ == 30) {
                OnExit();
                return;
            }
            break;
        }
        break;
    default:
        ChangeAction(0, 0, 4);
        break;
    }
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss02", Action__8ccBoss02Fv);
#endif

#ifdef NON_MATCHING
void ccBoss02::Main()
{
    int i;
    ccChar* ch;
    if (!exit) {
        CalcReal__6ccCharFi(this, 0);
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
                ccMenu->forbid = 1;
                if (bReserveForbidChatExcept) {
                    ccMenu->forbidChatExcept = 1;
                }
                bReserveForbidMenu = 0;
                bReserveForbidChatExcept = 0;
            }
        }
        else {
            if ((bReserveForbidMenu == -1 ? 1 : 0) && ccMenu->CheckMenuType() == -1) {
                ccMenu->forbid = 0;
                ccMenu->forbidChatExcept = 0;
                bReserveForbidMenu = 0;
                bReserveForbidChatExcept = 0;
            }
        }
        if (stop) {
            stopCount++;
            if (stopCount >= 61) {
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
            anmStatus = anm->AnimateForward();
            transparency = Alpha;
            setTransparency = Alpha;
            anm->SetMatrix_PosRotZYX(pos, dirc);
            Draw();
            DrawAfterImages();
            DrawBossEffect();
        }
        Slave();
        condition.hold = 0;
    }
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss02", Main__8ccBoss02Fv);
#endif

#ifdef NON_MATCHING
void ccBoss02::Affect()
{
    int skillType;
    short skillID;
    short p0;
    short mhp;
    short hp;
    if (affectType == 21 || (actForbid != 2 && !lockPlayer)) {
        hp = HP;
        mhp = maxHP;
        p0 = affectParam[0];
        switch (affectType) {
        case 1:
        case 3:
            if (!checkPartyAnnihilation() && !compulsionGameOver) {
                ccEntryFlyFontNew(2, p0, pos, this, 1.0f, 1.0f);
                if (p0 >= 0) {
                    ccHitMarkDisp(this, affectPerson);
                    if (cheatHP) {
                        hp -= p0 / 10;
                        if (hp < mhp / 2) {
                            hp = mhp / 2;
                        }
                    }
                    else {
                        hp -= p0;
                    }
                    if (hp <= 0) {
                        hp = 0;
                        ccClearSpcCondition();
                        ClearCondition();
                        ChangeAction(14, 2, 4);
                    }
                    else if (affectType == 1) {
                        ChangeAction((unsigned char)((ccSys->count & 1) ? 1 : 2), 0, 4);
                    }
                    HP = hp;
                }
                skillID = affectParam[1];
                skillType = ccSkillCheckType(skillID);
                if (skillType == 1) {
                    effResistantShield(this, 1, -1);
                    return;
                }
            }
            break;
        case 7:
        case 9:
            ccEntryFlyFontNew(20, p0, pos, this, 1.0f, 1.0f);
            hp += p0;
            if (hp > mhp) {
                hp = mhp;
            }
            HP = hp;
            return;
        case 13:
            ChangeAction(11, 2, 4);
            affectType = 0;
            return;
        case 21:
            HP = maxHP = mhp / 10;
            ((ccBossParam*)personality)->PP = -1;
            ((ccBossParam*)personality)->PPcount = 0;
            return;
        case 5:
            stop = 1;
            return;
        case 6:
            stop = 0;
            break;
        }
    }
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss02", Affect__8ccBoss02Fv);
#endif

#ifdef NON_MATCHING
void ccBoss02::Think()
{
    AFcou++;
    if (AFtiming < AFcou) {
        AFcou = 0;
    }
    DmgCheckCount();
    switch (actNum) {
    case 0:
        if (!ExSpinBackFlg) {
            if (endFlg == 0 && ActionStartFlg == 1.0f) {
                ActionEnd();
            }
            if (endFlg == 1 && ActionStartFlg == 0.0f) {
                ActionDecision();
            }
        }
        if (ccCheckTarget(targetChar)) {
            if (ActionStartFlg != 0.0f) {
                if (condition.hold == 0 || ExSpinBackFlg || Escape) {
                    SwitchActionPattern(MoveFlg);
                    return;
                }
                moveSpd = 0.0f;
                return;
            }
        }
        else {
            SetCameraEyes();
            targetChar = RndTarget();
            if (targetChar) {
                moveDirc = targetDirc;
            }
            if (targetChar) {
                PosA = targetDist;
                return;
            }
        }
        break;
    case 1:
        ParticularCount();
        return;
    case 2:
        ParticularCount();
        return;
    case 11:
        EPITAPH_FLG = 1;
        NowMode = 3;
        return;
    case 12:
        if (!ExSpinBackFlg) {
            if (endFlg == 0 && ActionStartFlg == 1.0f) {
                ActionEnd();
            }
            if (endFlg == 1 && ActionStartFlg == 0.0f) {
                ActionDecision();
            }
        }
        if (ccCheckTarget(targetChar)) {
            if (ActionStartFlg != 0.0f) {
                if (condition.hold == 0 || ExSpinBackFlg || Escape) {
                    SwitchActionPattern(MoveFlg);
                    return;
                }
                moveSpd = 0.0f;
                return;
            }
        }
        else {
            SetCameraEyes();
            targetChar = RndTarget();
            if (targetChar) {
                moveDirc = targetDirc;
            }
            if (targetChar) {
                PosA = targetDist;
                return;
            }
        }
        break;
    default:
        ChangeAction(0, 0, 4);
        break;
    }
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss02", Think__8ccBoss02Fv);
#endif

void ccBoss02::ResetData()
{
    if (!lockPlayer && m_bEraseTarget) {
        OnBodyHit();
        EntryCmndTarget();
        EntryFlg = 0;
    }
    ActionFlg = 0;
    ActionStartFlg = 1.0f;
    cou = 0;
    moveSpd = 0.0f;
    endFlg = 0;
    PFlg = 1;
    EnyFlg = 1;
    Enyint = 0;
    Enyfloat = 0.0f;
    BackStepDist = 0;
    SpdUp(0.0f, 5.0f);
    DmgCount = HP;
    ExSpinBackFlg = 0;
    EscapeActCou = 0;
}

#ifdef NON_MATCHING
void ccBoss02::ActionDecision()
{
    int CharFlg;
    ExSpinBackFlg = 0;
    if (EPITAPH_FLG == 0) {
        if (bparam->PPcount == 0 && 0.2 * bdata->maxPP >= bparam->PP) {
            if (NowMode != 0) {
                NO = -1;
                NowMode = 0;
            }
        }
        else if (bparam->PPcount == 0 && 0.7 * bdata->maxPP >= bparam->PP) {
            if (NowMode != 1) {
                NO = PatEndMode[0] + 1;
                NowMode = 1;
            }
        }
        else if (NowMode != 2) {
            NO = PatEndMode[1] + 1;
            NowMode = 2;
        }
    }
    switch (EPITAPH_FLG) {
    case 0:
        if (MoveFlg == 0) {
            MoveFlg = Pattern[NO];
        }
        break;
    case 1:
        if (MoveFlg == 0) {
            MoveFlg = EPITAPH_Pattern[NO];
        }
        break;
    }
    if (MoveFlg == 7) {
        cou = 20;
    }
    switch (LockTargetFlg) {
    case 2:
        targetChar = RndTarget();
        if (targetChar) {
            moveDirc = targetDirc;
        }
        if (targetChar) {
            PosA = targetDist;
        }
        break;
    case 0:
        targetChar = RndTarget();
        if (targetChar) {
            moveDirc = targetDirc;
        }
        if (targetChar) {
            PosA = targetDist;
        }
        LockTargetFlg = 1;
        break;
    case 1:
    case 3:
        if (!ccCheckTarget(targetChar)) {
            targetChar = RndTarget();
            if (targetChar) {
                moveDirc = targetDirc;
            }
            if (targetChar) {
                PosA = targetDist;
            }
            LockTargetFlg = 3;
        }
        else if (LockTargetFlg == 3) {
            LockTargetFlg = 1;
        }
        break;
    }
    cou = 0;
    SubNO = 0;
    ActionStartFlg = 1.0f;
    if (targetChar) {
        targetPOS = &targetChar->pos;
    }
    else {
        endFlg = 0;
        ActionStartFlg = 1.0f;
    }
    if (Escape) {
        Escape = 0;
    }
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss02", ActionDecision__8ccBoss02Fv);
#endif

void ccBoss02::ActionEnd()
{
    if (targetChar) {
        NO++;
    }
    endFlg = 1;
    ActionStartFlg = 0.0f;
    if (SubNO == 0) {
        MoveFlg = 0;
    }
}

#ifdef NON_MATCHING
void ccBoss02::SwitchActionPattern(int pattern)
{
    SetCameraEyes();
    if (ddFlg == 0) {
        sceVu0FVECTOR tempoff = { 0.0f, 0.0f, 200.0f, 1.0f };
        ccParticleGenerator* gp;
        gp = new ccParticleGenerator(&InisFieldGenerator[2], &InisFieldForceField[0], &InisFieldForceField[1], 0, 0);
        sceVu0CopyVector(gp->pos, tempoff);
        startParticleGenerator(gp);
        gp = new ccParticleGenerator(&InisFieldGenerator[3], &InisFieldForceField[0], &InisFieldForceField[2], 0, 0);
        sceVu0CopyVector(gp->pos, tempoff);
        startParticleGenerator(gp);
        ddFlg = 1;
    }
    if (ddFlg == 1) {
        sceVu0FVECTOR tempoff = { 0.0f, 0.0f, 200.0f, 1.0f };
        ccParticleGenerator* gp;
        gp = new ccParticleGenerator(&InisFieldGenerator[0], &InisFieldForceField[0], &InisFieldForceField[1], 0, 0);
        sceVu0CopyVector(gp->pos, tempoff);
        startParticleGenerator(gp);
        gp = new ccParticleGenerator(&InisFieldGenerator[1], &InisFieldForceField[0], &InisFieldForceField[2], 0, 0);
        sceVu0CopyVector(gp->pos, tempoff);
        startParticleGenerator(gp);
        ddFlg = -1;
    }
    switch (pattern) {
    case 1:
        if (EntryFlg != -1) {
            EntryFlg = 1;
        }
        if (AFcou == AFtiming) {
            EntryAfterImage(&t);
        }
        Pattern01();
        break;
    case 2:
        if (EntryFlg != -1) {
            EntryFlg = 1;
        }
        if (AFcou == AFtiming) {
            EntryAfterImage(&t);
        }
        Pattern06();
        break;
    case 3:
        if (EntryFlg != -1) {
            EntryFlg = 1;
        }
        if (AFcou == AFtiming) {
            EntryAfterImage(&t);
        }
        Pattern02();
        break;
    case 7:
        if (EntryFlg != -1) {
            EntryFlg = 1;
        }
        if (AFcou == AFtiming) {
            EntryAfterImage(&t);
        }
        Pattern07();
        break;
    case 13:
        if (EntryFlg != -1) {
            EntryFlg = 1;
        }
        if (AFcou == AFtiming) {
            EntryAfterImage(&t);
        }
        Pattern08();
        break;
    case 8:
        if (EntryFlg != -1) {
            EntryFlg = 1;
        }
        if (AFcou == 1) {
            EntryAfterImage(&t);
        }
        Pattern05(0x898);
        break;
    case 9:
        if (EntryFlg != -1) {
            EntryFlg = 1;
        }
        Pattern05(0x1F4);
        break;
    case 10:
        if (EntryFlg != -1) {
            EntryFlg = 1;
        }
        if (AFcou == 1) {
            EntryAfterImage(&t);
        }
        Pattern11(0x898);
        break;
    case 11:
        if (EntryFlg != -1) {
            EntryFlg = 1;
        }
        if (BackStepDist == 0) {
            NO += 1;
            BackStepDist = Pattern[NO];
            if (BackStepDist <= 0) {
                BackStepDist = 1;
            }
        }
        Pattern05(BackStepDist);
        break;
    case 4:
        Pattern03(0xC8);
        break;
    case 5:
        Pattern03(0x64);
        break;
    case 6:
        Pattern03(0x14);
        break;
    case 22:
        Checkstate();
        break;
    case 16:
        if (EPITAPH_FLG == 0) {
            ChangeAction(3, 1, 4);
        }
        if (EPITAPH_FLG == 1) {
            ChangeAction(0xD, 3, 4);
        }
        ccSeOn3D(0xDF, pos);
        ExSpinBackFlg = 0;
        endFlg = 0;
        ActionStartFlg = 1.0f;
        break;
    case 17:
        MirrorPros = 0;
        if (EntryFlg != -1) {
            EntryFlg = 1;
        }
        EnemyAttack();
        break;
    case 19:
        if (EntryFlg != -1) {
            EntryFlg = 1;
        }
        MagicSquare();
        break;
    case 20:
        SkillAttack();
        break;
    case 21:
        DataDrainAtk();
        break;
    case 25:
        if (EntryFlg != -1) {
            EntryFlg = 1;
        }
        Escape = 1;
        LockTarget();
        break;
    case 26:
        UnLockTarget();
        if (EntryFlg != -1) {
            EntryFlg = 1;
        }
        break;
    case 27:
        Escape = 1;
        if (EntryFlg != -1) {
            EntryFlg = 1;
        }
        bossBlur->m_abgr = ExARGB;
        LockPlayer(0);
        ResetData();
        break;
    case 28:
        if (EntryFlg != -1) {
            EntryFlg = 1;
        }
        bossBlur->m_abgr = DefaultARGB;
        ResetData();
        UnlockPlayer();
        break;
    case 29:
        switch (NowMode) {
        case 0:
            NO = -1;
            break;
        case 1:
            NO = PatEndMode[0] + 1;
            break;
        case 2:
            NO = PatEndMode[1] + 1;
            break;
        case 3:
            NO = -1;
            break;
        }
        endFlg = 0;
        ActionStartFlg = 1.0f;
        PatEndFlg = 1;
        ExSpinBackFlg = 0;
        break;
    case 14:
        Pattern10();
        break;
    case 15:
        ExSpinBackFlg = 1;
        Pattern10();
        break;
    default:
        if (EntryFlg != -1) {
            EntryFlg = 1;
        }
        endFlg = 0;
        ActionStartFlg = 1.0f;
        ExSpinBackFlg = 0;
        PatEndFlg = 1;
        break;
    }
    if (EntryFlg == 1) {
        EraseCmndTarget();
        EntryFlg = -1;
    }
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss02", SwitchActionPattern__8ccBoss02Fi);
#endif

void ccBoss02::Pattern01()
{
    moveDirc = targetDirc;
    PosB = (PosA - PosB) / 8.0f;
    SpdUp(PosB, 5.0f);
    if (targetDist <= 500.0f) {
        ResetData();
    }
}

#ifdef NON_MATCHING
void ccBoss02::Pattern02()
{
    int SwitchFlg;
    float dd;
    unsigned char Rand;
    sceVu0FVECTOR tp;
    if (PFlg) {
        pDist = targetDist;
        PFlg = 0;
        Rand = ccRand() % 2 != 0;
        cameraGetRot(tp, camID);
        if (Rand == 1) {
            moveDirc = tp[2] - 1.0471976f;
        }
        else {
            moveDirc = 1.0471976f + tp[2];
        }
    }
    SpdUp(150.0f, 5.0f);
    if (CheckRange(pos) == 1) {
        ResetData();
        SubNO = NO;
        MoveFlg = 14;
        Enyint = 0;
        return;
    }
    if (900.0f + pDist < targetDist) {
        ResetData();
    }
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss02", Pattern02__8ccBoss02Fv);
#endif

void ccBoss02::Pattern03(int time)
{
    cou++;
    if (m_bEraseTarget) {
        OnBodyHit();
        EntryCmndTarget();
        EntryFlg = 0;
    }
    if (cou > time) {
        ResetData();
    }
}

#ifdef NON_MATCHING
void ccBoss02::Pattern05(int dist)
{
    float dd;
    sceVu0FVECTOR tp;
    if (PFlg) {
        pDist = targetDist;
        PFlg = 0;
        cameraGetRot(tp, camID);
        if (ActionFlg == 0) {
            moveDirc = tp[2];
        }
        else {
            moveDirc = 3.1415927f + tp[2];
        }
        if (!(moveDirc <= 3.1415927f)) {
            moveDirc -= 6.2831855f;
        }
        if (moveDirc < -3.1415927f) {
            moveDirc += 6.2831855f;
        }
    }
    SpdUp(200.0f, 30.0f);
    if (CheckRange(pos) == 1) {
        ResetData();
        SubNO = NO;
        MoveFlg = 14;
        Enyint = 0;
        return;
    }
    if (pDist + dist < targetDist) {
        ResetData();
    }
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss02", Pattern05__8ccBoss02Fi);
#endif

#ifdef NON_MATCHING
void ccBoss02::Pattern06()
{
    moveDirc = targetDirc;
    if (targetDist <= 500.0f) {
        ResetData();
        return;
    }
    if (Enyint < 20) {
        SpdUp(150.0f, 50.0f);
        Enyint++;
        return;
    }
    if (targetDist < 900.0f) {
        SpdUp(100.0f, 50.0f);
        Enyint = 30;
    }
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss02", Pattern06__8ccBoss02Fv);
#endif

#ifdef NON_MATCHING
void ccBoss02::Pattern07()
{
    float RotPoint;
    sceVu0FVECTOR sub;
    sceVu0FVECTOR Test;
    sceVu0FMATRIX Mat;
    ClearVector(Test);
    ClearVector(sub);
    sceVu0UnitMatrix(Mat);
    RotPoint = 18.0f;
    if (EnyFlg) {
        moveSpd = 0.0f;
        moveDirc = 0.0f;
        Rot = 0.0f;
        SubRot = 0.0f;
        Enyint = ccRand() % 2;
        Enyint = abs(Enyint);
        EnyFlg = 0;
        ClearVector(RotVec);
        ClearVector(SubVec);
        sceVu0CopyVector(RotVec, pos);
        if (targetChar) {
            sceVu0CopyVector(SubVec, targetChar->pos);
        }
    }
    if (Enyint == 1) {
        Rot += 3.1415927f / RotPoint;
    }
    else {
        Rot -= 3.1415927f / RotPoint;
    }
    SubRot += 3.1415927f / RotPoint;
    if (!(Rot <= 3.1415927f)) {
        Rot -= 6.2831855f;
    }
    if (Rot < -3.1415927f) {
        Rot += 6.2831855f;
    }
    if (6.2831855f - 3.1415927f / RotPoint < SubRot) {
        ResetData();
    }
    sceVu0SubVector(sub, RotVec, SubVec);
    sceVu0RotMatrixZ(Mat, Mat, Rot);
    sceVu0ApplyMatrix(Test, Mat, sub);
    sceVu0AddVector(pos, Test, SubVec);
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss02", Pattern07__8ccBoss02Fv);
#endif

#ifdef NON_MATCHING
void ccBoss02::Pattern08()
{
    int SwitchFlg;
    sceVu0FVECTOR tp;
    if (cou == 0 && CheckRange(pos) == 1) {
        ActionFlg = 1;
    }
    SpdUp(150.0f, 150.0f);
    if (cou >= 31) {
        ResetData();
        return;
    }
    if (cou % 10 == 0) {
        ccSeOn3DNote(57, pos, 55);
        cameraGetRot(tp, camID);
        if (EnyFlg) {
            moveDirc = 1.0471976f + tp[2];
            EnyFlg = 0;
        }
        else {
            moveDirc = tp[2] - 1.0471976f;
            EnyFlg = 1;
        }
        if (ActionFlg == 1) {
            moveDirc += 3.1415927f;
        }
        if (!(moveDirc <= 3.1415927f)) {
            moveDirc -= 6.2831855f;
        }
        if (moveDirc < -3.1415927f) {
            moveDirc += 6.2831855f;
        }
    }
    cou++;
    if (ActionFlg == 0 && CheckRange(pos) == 1) {
        ResetData();
        SwitchFlg = ccRandF(1.5f);
        if (SwitchFlg < 0) {
            SubNO = NO;
            MoveFlg = 14;
            Enyint = 0;
        }
    }
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss02", Pattern08__8ccBoss02Fv);
#endif

#ifdef NON_MATCHING
void ccBoss02::Pattern10()
{
    float Zrot;
    float APoint = 0.02f;
    float RotPoint = 8.0f;
    int WaitCount = 40;
    sceVu0FVECTOR sub;
    sceVu0FVECTOR Test;
    sceVu0FMATRIX Mat;
    ccParticleGenerator* gp;
    ClearVector(Test);
    ClearVector(sub);
    sceVu0UnitMatrix(Mat);
    switch (EscapeActCou) {
    case 0:
        moveSpd = 0.0f;
        moveDirc = 0.0f;
        Rot = dirc[2];
        SubRot = 0.0f;
        EnyFlg = 0;
        Alpha = 1.0f;
        EscapeActCou = 1;
        ClearVector(RotVec);
        ClearVector(SubVec);
        sceVu0CopyVector(RotVec, pos);
        if (ExSpinBackFlg == 0) {
            OnBodyHit();
            EntryCmndTarget();
            cou = 0;
        }
        else {
            cou = WaitCount;
            EraseCmndTarget();
        }
        break;
    case 1:
        cou++;
        if (cou >= WaitCount) {
            EscapeActCou = 2;
            gp = new ccParticleGenerator(&TornadoGenerator, &TornadoForceField[0], &TornadoForceField[1], &TornadoForceField[2], 0);
            sceVu0CopyVector(gp->pos, RotVec);
            if (gp) {
                gp->distSW = 0;
            }
            startParticleGenerator(gp);
            EraseCmndTarget();
        }
        SetCameraEyes();
        break;
    case 2:
        Rot += 3.1415927f / RotPoint;
        if (!(Rot <= 3.1415927f)) {
            Rot -= 6.2831855f;
            ccSeOn3DNote(169, pos, 52);
        }
        if (Rot < -3.1415927f) {
            Rot += 6.2831855f;
        }
        dirc[2] = Rot;
        Alpha -= APoint;
        if (!(Alpha >= 0.0f)) {
            Alpha = 0.0f;
            EscapeActCou = 3;
            sub[0] = 1100.0f;
            Zrot = ccRandF(3.1415927f);
            sceVu0RotMatrixZ(Mat, Mat, Zrot);
            sceVu0ApplyMatrix(Test, Mat, sub);
            sceVu0AddVector(pos, Test, SubVec);
            pos[2] = Hipos;
        }
        break;
    case 3:
        Alpha += APoint;
        Rot += 3.1415927f / RotPoint;
        if (!(Rot <= 3.1415927f)) {
            Rot -= 6.2831855f;
            ccSeOn3DNote(169, pos, 48);
        }
        if (Rot < -3.1415927f) {
            Rot += 6.2831855f;
        }
        dirc[2] = Rot;
        if (1.0 < (double)Alpha) {
            Alpha = 1.0f;
            EscapeActCou = 4;
            cou = 30;
            OnBodyHit();
            EntryCmndTarget();
        }
        break;
    case 4:
        cou++;
        SetCameraEyes();
        if (cou >= WaitCount) {
            EscapeActCou = 5;
        }
        break;
    case 5:
        if (ExSpinBackFlg == 0) {
            NO--;
        }
        ResetData();
        MoveFlg = 0;
        break;
    default:
        EscapeActCou = 0;
        break;
    }
    if (!(Alpha < 1.0f)) {
        Alpha = 1.0f;
    }
    if (Alpha <= 0.0f) {
        Alpha = 0.0f;
    }
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss02", Pattern10__8ccBoss02Fv);
#endif

#ifdef NON_MATCHING
void ccBoss02::Pattern11(int dist)
{
    float dd;
    sceVu0FVECTOR tp;
    if (cou == 0) {
        if (CheckRange(pos) == 1) {
            ActionFlg = 1;
            Enyint = 35;
        }
        cou++;
        if (dist < targetDist) {
            ResetData();
            return;
        }
    }
    if (PFlg) {
        pDist = targetDist;
        PFlg = 0;
        cameraGetRot(tp, camID);
        if (ActionFlg == 0) {
            moveDirc = tp[2];
        }
        else {
            moveDirc = 3.1415927f + tp[2];
        }
        if (!(moveDirc <= 3.1415927f)) {
            moveDirc -= 6.2831855f;
        }
        if (moveDirc < -3.1415927f) {
            moveDirc += 6.2831855f;
        }
    }
    CharALLHold();
    if (dist < targetDist) {
        if (!bossCam->CheckMoveCamera()) {
            ResetData();
            return;
        }
        moveSpd = 0.0f;
        return;
    }
    SpdUp(250.0f, 5.0f);
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss02", Pattern11__8ccBoss02Fi);
#endif

#ifdef NON_MATCHING
void ccBoss02::SkillAttack()
{
    float Z;
    sceVu0FVECTOR tempView;
    sceVu0FVECTOR tempPos;
    ccParticleGenerator* gp;
    int Skilltype;
    if (!ccCheckTarget(targetChar)) {
        UnlockPlayer();
        ResetData();
        EntryCmndTarget();
        return;
    }
    if (cou++ == 90) {
        bossBlur->m_abgr = DefaultARGB;
        bossCam->SetMode(6, 0.0f, 0, 0);
        bossCam->Xrot = 0.0f;
        UnlockPlayer();
        ResetData();
        EntryCmndTarget();
        return;
    }
    switch (cou) {
    case 60:
        ccItemSkillRequest(this, targetChar, SkillID, 0);
        return;
    case 30:
        ClearVector(ZoomVec);
        ZoomVec[2] += 250.0f;
        sceVu0AddVector(ZoomVec, ZoomVec, targetPos);
        gp = new ccParticleGenerator(&InisFieldGenerator[4], &InisFieldForceField[3], &InisFieldForceField[1], 0, 0);
        sceVu0CopyVector(gp->pos, ZoomVec);
        if (gp) {
            gp->distSW = 0;
        }
        startParticleGenerator(gp);
        ccSeOn3D(225, targetPos);
        ccSeOn3D(225, targetPos);
        ccSeOn3D(235, targetPos);
        return;
    case 1:
        LockPlayer(0);
        ClearVector(ZoomVec);
        ClearVector(ZoomView);
        sceVu0UnitMatrix(CamMat);
        cameraGetPos(CamPos, 2);
        cameraGetView(CamView, 2);
        sceVu0RotMatrixZ(CamMat, CamMat, ccGetDirc(targetPos, pos));
        bossCam->SetMode(5, 0.0f, 0, 0);
        ZoomVec[1] += 800.0f;
        ZoomVec[2] += 50.0f;
        // The retail sequence initializes only the height of this temporary.
        tempView[2] = 250.0f;
        sceVu0AddVector(tempView, tempView, pos);
        sceVu0ApplyMatrix(tempPos, CamMat, ZoomVec);
        sceVu0AddVector(tempPos, targetPos, tempPos);
        bossCam->SetFreeCamPosView(tempPos, tempView);
        EraseCmndTarget();
        switch (EPITAPH_FLG) {
        case 0:
            NO++;
            Skilltype = Pattern[NO];
            SkillID = GetRndSkill_INIS(Skilltype);
            return;
        case 1:
            NO++;
            Skilltype = EPITAPH_Pattern[NO];
            SkillID = GetRndSkill_INIS(Skilltype);
            return;
        }
        break;
    default:
        bossCam->Xrot = 0.01f + bossCam->Xrot;
        return;
    }
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss02", SkillAttack__8ccBoss02Fv);
#endif

void ccBoss02::DataDrainAtk()
{
    LockPlayer(0);
    ChangeAction(6, 0, 4);
    ResetData();
}

int ccBoss02::GetRndSkill_INIS(int atb)
{
    int NUM;
    switch (atb) {
    case 0:
        NUM = abs(ccRand() % 7);
        return Skill_VARIOUS_INIS[NUM];
    case 1:
        NUM = abs(ccRand() % 12);
        return Skill_DOWNER_INIS[NUM];
    default:
        return 1;
    }
}

void ccBoss02::Checkstate()
{
    if (!(targetDist <= 500.0f)) {
        NO -= 2;
    }
    ResetData();
}

#ifdef NON_MATCHING
unsigned char ccBoss02::CheckRange(float* pos)
{
    float MaxY;
    float MaxX;
    float PY;
    float PX;
    unsigned char PosFlg = 0;
    PX = fabs((double)pos[0]);
    PY = fabs((double)pos[1]);
    MaxX = (double)MAXRangeX + fabs((double)vecCenter[0]);
    MaxY = (double)MAXRangeY + fabs((double)vecCenter[1]);
    if (!(PX <= MaxX) || !(PY <= MaxY)) {
        PosFlg = 1;
    }
    return PosFlg;
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss02", CheckRange__8ccBoss02FPf);
#endif

#ifdef NON_MATCHING
ccChar* ccBoss02::RndTarget()
{
    int n;
    ccChar* pc;
    int CharFlg;
    int num = 0;
    int Retake = 0;
    ccChar* target;
    pc = cmndPcRoot;
    while (pc) {
        num++;
        pc = pc->cmndLink;
    }
    for (;;) {
        CharFlg = abs(ccRand() % 15);
        target = SelectTarget(CharFlg, 999999.0f);
        if (Retake > 0 && !target) {
            Retake--;
            ccInitRand();
            continue;
        }
        if (Retake <= 0 && !target) {
            pc = cmndPcRoot;
            for (n = 0; n < num; n++) {
                if (pc->HP > 0) {
                    return pc;
                }
                pc = pc->cmndLink;
            }
        }
        return target;
    }
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss02", RndTarget__8ccBoss02Fv);
#endif

#ifdef NON_MATCHING
void ccBoss02::ParticularCount()
{
    switch (MoveFlg) {
    case 4:
        cou += 2;
        return;
    case 5:
        cou++;
        return;
    case 15:
    case 14:
        cou++;
        return;
    }
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss02", ParticularCount__8ccBoss02Fv);
#endif

#ifdef NON_MATCHING
void ccBoss02::SetCameraEyes()
{
    float Yrot;
    cameraGetRot(CamRot, camID);
    Yrot = CamRot[2] + 3.1415927f;
    if (!(Yrot <= 3.1415927f)) {
        Yrot -= 6.2831855f;
    }
    if (Yrot < -3.1415927f) {
        Yrot += 6.2831855f;
    }
    ccSetDirc(&dirc[2], Yrot, 256);
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss02", SetCameraEyes__8ccBoss02Fv);
#endif

void ccBoss02::CharALLHold()
{
    int i;
    ccChar* ch;
    for (i = 0; i < 3; i++) {
        ch = ccPartyManager.memberChar[i];
        if (ccCheckTarget(ch)) {
            ch->EntryAffect(this, 5, -1, 0, 0);
        }
    }
}

void ccBoss02::LockTarget()
{
    LockTargetFlg = 0;
    ResetData();
}

void ccBoss02::UnLockTarget()
{
    LockTargetFlg = 2;
    ResetData();
}

#ifdef NON_MATCHING
void ccBoss02::DmgCheckCount()
{
    if (actNum == 11 && EPITAPH_FLG == 0) {
        DmgCount = HP;
        return;
    }
    switch (EPITAPH_FLG) {
    case 0:
        if ((DmgCount - HP) * 10 >= DmgWait * 2) {
            if (MoveFlg == 4 || MoveFlg == 5 || MoveFlg == 6) {
                DmgCount = HP;
                ChangeAction(0, 0, 4);
                MoveFlg = 15;
                Enyint = 0;
                ExSpinBackFlg = 1;
                EraseCmndTarget();
                return;
            }
            DmgCount = HP;
            ExSpinBackFlg = 1;
            if (actNum < 3) {
                ChangeAction(0, 0, 4);
                return;
            }
        }
        else {
            if (DmgCount - HP < 0) {
                DmgCount = HP;
                return;
            }
            return;
        }
        break;
    case 1:
        if (DmgCount - HP >= DmgWait) {
            if (MoveFlg == 4 || MoveFlg == 6) {
                DmgCount = HP;
                ChangeAction(12, 0, 4);
                ActionStartFlg = 1.0f;
                MoveFlg = 15;
                Enyint = 0;
                ExSpinBackFlg = 1;
                EraseCmndTarget();
                return;
            }
            DmgCount = HP;
            ExSpinBackFlg = 1;
            ChangeAction(12, 0, 4);
        }
        break;
    }
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss02", DmgCheckCount__8ccBoss02Fv);
#endif

#ifdef NON_MATCHING
void ccBoss02::MagicSquare()
{
    int n;
    float Z;
    sceVu0FVECTOR ansVec;
    sceVu0FVECTOR tempView;
    sceVu0FVECTOR tempPos;
    switch (cou) {
    case 0:
        LockPlayer(0);
        ClearVector(ZoomVec);
        ClearVector(ZoomView);
        sceVu0UnitMatrix(CamMat);
        cameraGetPos(CamPos, 2);
        cameraGetView(CamView, 2);
        sceVu0RotMatrixZ(CamMat, CamMat, dirc[2]);
        bossCam->SetMode(5, 0.0f, 0, 0);
        cou = 1;
        EnyFlg = 0;
        bossBlur->m_abgr = ExARGB;
        CamDist = ccGetDist(CamPos, pos);
        break;
    case 1:
        if (EnyFlg == 0) {
            sceVu0UnitMatrix(CamMat);
            sceVu0RotMatrixZ(CamMat, CamMat, dirc[2]);
            ZoomVec[1] = -1500.0f;
            ZoomVec[2] = 200.0f;
            ZoomView[1] = 1.0f + ZoomVec[1];
            sceVu0ApplyMatrix(tempPos, CamMat, ZoomVec);
            sceVu0ApplyMatrix(tempView, CamMat, ZoomView);
            sceVu0AddVector(tempPos, pos, tempPos);
            sceVu0AddVector(tempView, CamView, tempView);
            bossCam->SetFreeCamPosView(tempPos, tempView);
            sceVu0SubVector(ansVec, pos, tempView);
            cou++;
        }
        break;
    case 2:
        if (EnyFlg == 0) {
            bossBlur->m_abgr = DefaultARGB;
            EraseCmndTarget();
            Enyint = abs(ccRand() % 3);
            ccBossEffMagicSquareCreate(pos, Enyint);
            THIS = this;
            Enyfloat = BeginStageEffect(0x64000000, 15, 15, 0x7E15);
            ClearVector(ZoomVec);
            ClearVector(ZoomView);
            sceVu0UnitMatrix(CamMat);
            cameraGetPos(CamPos, 2);
            cameraGetView(CamView, 2);
            sceVu0RotMatrixZ(CamMat, CamMat, ccGetDirc(targetPos, pos));
            ZoomVec[1] += 700.0f;
            ZoomVec[2] += 50.0f;
            sceVu0ApplyMatrix(tempPos, CamMat, ZoomVec);
            sceVu0AddVector(tempPos, CamPos, tempPos);
            bossCam->SetFreeCamPosView(tempPos, pos);
            cou++;
        }
        break;
    case 50:
        if (EnyFlg == 0) {
            ClearVector(ZoomVec);
            ZoomVec[1] = 1150.0f;
            ZoomVec[2] = 150.0f;
            sceVu0ApplyMatrix(tempPos, CamMat, ZoomVec);
            sceVu0AddVector(tempPos, targetPos, tempPos);
            bossCam->SetFreeCamPosView(tempPos, pos);
            ZoomVec[1] += 90.0f;
            ZoomView[1] = ZoomVec[1] - 1.0f;
            EnyFlg = 1;
            cou = 1;
        }
        break;
    default:
        if (EnyFlg == 0) {
            cou++;
            cameraGetPos(tempPos, 2);
            tempPos[2] += 10.0f;
            bossCam->SetFreeCamPosView(tempPos, pos);
        }
        break;
    }
    if (EnyFlg) {
        cou++;
        if (cou == 10) {
            switch (Enyint) {
            case 0:
                IceAttack();
                break;
            case 1:
                ThunderAttack();
                break;
            case 2:
                BlazeAttack();
                break;
            }
            n = Enyfloat;
            EndStageEffect(n, 0x64000000, 35);
            ResetData();
            ChangeAction(4, 3, 4);
        }
    }
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss02", MagicSquare__8ccBoss02Fv);
#endif

#ifdef NON_MATCHING
int ccBoss02::MagicDamage(float*, int mode)
{
    if (THIS->Enyint == 0) {
        ccBossSkillDamage(THIS, THIS->targetChar, mode);
    }
    THIS->Enyint++;
    if (THIS->Enyint < 21) {
        THIS->bossCam->QuakeCam(THIS->QuakeVector);
    }
    if (THIS->Enyint == 60) {
        THIS->ChangeAction(0, 1, 4);
        THIS->UnlockPlayer();
        THIS->bossCam->SetMode(6, 0.0f, 0, 0);
        return 1;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss02", MagicDamage__8ccBoss02FPfi);
#endif

#ifdef NON_MATCHING
void ccBoss02::EnemyAttack()
{
    if (bparam->PP >= bdata->maxPP / 2 && (float)fabs((double)(ccRand() % 101)) < 30.0f) {
        ChangeAction(5, 3, 4);
    }
    else {
        ChangeAction(5, 3, 4);
    }
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss02", EnemyAttack__8ccBoss02Fv);
#endif

#ifdef NON_MATCHING
void ccBoss02::AllAttack()
{
    int aws;
    ccParticleGenerator* gp;
    int ID;
    sceVu0FVECTOR Spoint;
    sceVu0FVECTOR Tsca;
    sceVu0FVECTOR Trot;
    ccEffSamonRing* Sub1;
    switch (flg) {
    case 1:
        if (pos[2] <= -4.0f) {
            moveVector[2] = 0.0f;
            pos[2] = -4.0f;
            flg++;
            anmw->SetAnm((ccAnmChunk*)ccscEff->GetChunkAdrsF("ANM_xx11wave", 0), 0);
            QuakeVector[0] = 15.0f;
            QuakeVector[1] = 15.0f;
            QuakeVector[2] = 15.0f;
            SkAtk = ccGetBossSkillParam(4);
            return;
        }
        if (temphi) {
            moveVector[2] = -100.0f;
            return;
        }
        return;
    case 2: {
        int range = SkAtk->targetRange;
        for (int i = 0; i < 3; i++) {
            ccChar* ch = ccPartyManager.memberChar[i];
            if (ccCheckTarget(ch)) {
                sceVu0FVECTOR ppos;
                sceVu0CopyVector(ppos, ch->pos);
                if (!(range < ccGetDist(pos, ppos))) {
                    ch->EntryAffect(this, 5, -1, 0, 0);
                }
            }
        }
        actCount++;
        if (actCount < 51) {
            bossCam->QuakeCam(QuakeVector);
        }
        if (actCount == 3) {
            scFadeDef->EntryFlash(30, 0x80FFFFFF, 0.0f, 0.0f, 512.0f, 384.0f);
            ccBossEffWaveShockCreate(pos, dirc, 1.0f);
            EnyFlg = 0;
        }
        if (actCount == 30) {
            ClearVector(Trot);
            ClearVector(Tsca);
            Tsca[3] = Tsca[2] = Tsca[1] = Tsca[0] = 1.0f;
            Spoint[3] = Spoint[2] = Spoint[1] = Spoint[0] = 0.5f;
            ID = ccBossEffSamonRingCreate(pos, Trot, Tsca, 192);
            Sub1 = (ccEffSamonRing*)ccGetBossEffAdrs(ID);
            Sub1->BurstTransparency(0.02f);
            Sub1->BurstScale(Spoint);
            Sub1->EnyFlg = 1;
            gp = new ccParticleGenerator(&BurstGenerator[2], &BurstForceField[1], 0, 0, 0);
            sceVu0CopyVector(gp->pos, pos);
            if (gp) {
                gp->distSW = 0;
            }
            startParticleGenerator(gp);
        }
        if (actCount == 40) {
            ccBossSkillDamage(this, pos, 4);
        }
        if (!(Hipos < pos[2])) {
            pos[2] += 2.0f;
        }
        aws = anmw->AnimateForward();
        anmw->SetMatrix_PosRotZYX(pos, dirc);
        DrawParts(anmw, 0);
        if (aws) {
            pos[2] = Hipos;
            actProccess = 3;
            QuakeVector[0] = 5.0f;
            QuakeVector[1] = 5.0f;
            QuakeVector[2] = 5.0f;
            OnBodyHit();
            EntryCmndTarget();
            if (EPITAPH_FLG == 0) {
                ChangeAction(0, 0, 4);
            }
            if (EPITAPH_FLG == 1) {
                ChangeAction(12, 3, 4);
            }
        }
        break;
    }
    }
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss02", AllAttack__8ccBoss02Fv);
#endif

#ifdef NON_MATCHING
void ccBoss02::IceAttack()
{
    int n;
    float Rot2;
    float Rot;
    float Z;
    float Y;
    sceVu0FMATRIX Vec;
    sceVu0FMATRIX Mat;
    sceVu0UnitMatrix(Mat);
    ClearVector(Vec[0]);
    ClearVector(Vec[1]);
    ClearVector(Vec[2]);
    ClearVector(Vec[3]);
    Rot = dirc[2] + ccRandF(0.2f);
    if (!(Rot <= 3.1415927f)) {
        Rot -= 6.2831855f;
    }
    if (Rot < -3.1415927f) {
        Rot += 6.2831855f;
    }
    sceVu0CopyVector(Vec[0], pos);
    for (n = 0; n < 3; n++) {
        sceVu0UnitMatrix(Mat);
        Vec[1][0] = abs((int)(float)((ccRand() % 5) * 100 + 1200));
        Vec[2][0] = abs((int)(float)((ccRand() % 6) * 100));
        Vec[1][2] = 500.0f + abs((int)(float)((ccRand() % 5) * 100));
        Vec[2][2] = 800.0f + abs((int)(float)((ccRand() % 5) * 100));
        sceVu0CopyVector(Vec[3], targetChar->pos);
        Vec[3][2] = 10.0f;
        switch (n) {
        case 0:
            Vec[2][0] = abs(ccRand() % 5) * 100 + 900;
            break;
        case 1:
            Vec[1][0] = -Vec[1][0];
            Vec[2][0] = abs(ccRand() % 5) * -100 - 900;
            break;
        case 2:
            Vec[1][0] *= 0.5 + (double)ccRandF(1.0f);
            Vec[2][0] *= ccRandF(0.3f);
            Vec[1][2] = 50.0f + (abs(ccRand() % 5) * 100 + 1200);
            Vec[2][2] = 100.0f + abs(ccRand() % 5) * 100;
            break;
        }
        sceVu0RotMatrixZ(Mat, Mat, dirc[2]);
        sceVu0ApplyMatrix(Vec[1], Mat, Vec[1]);
        sceVu0RotMatrixZ(Mat, Mat, -3.1415927f);
        sceVu0ApplyMatrix(Vec[2], Mat, Vec[2]);
        sceVu0AddVector(Vec[1], Vec[1], pos);
        sceVu0AddVector(Vec[2], Vec[2], Vec[3]);
        if (n != 0) {
            ccBossEffIceMissileCreate(Vec, 0, 0, 0);
        }
        else {
            ccBossEffIceMissileCreate(Vec, 1, MagicDamage, bossCam);
        }
    }
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss02", IceAttack__8ccBoss02Fv);
#endif

#ifdef NON_MATCHING
void ccBoss02::ThunderAttack()
{
    int n;
    float Rot2;
    float Rot;
    float Z;
    float Y;
    sceVu0FMATRIX Vec;
    sceVu0FMATRIX Mat;
    sceVu0UnitMatrix(Mat);
    ClearVector(Vec[0]);
    ClearVector(Vec[1]);
    ClearVector(Vec[2]);
    ClearVector(Vec[3]);
    Rot = dirc[2] + ccRandF(0.2f);
    if (!(Rot <= 3.1415927f)) {
        Rot -= 6.2831855f;
    }
    if (Rot < -3.1415927f) {
        Rot += 6.2831855f;
    }
    sceVu0CopyVector(Vec[0], pos);
    for (n = 0; n < 3; n++) {
        sceVu0UnitMatrix(Mat);
        Vec[1][0] = abs((int)(float)((ccRand() % 5) * 100 + 1200));
        Vec[2][0] = abs((int)(float)((ccRand() % 6) * 100));
        Vec[1][2] = 500.0f + abs((int)(float)((ccRand() % 5) * 100));
        Vec[2][2] = 800.0f + abs((int)(float)((ccRand() % 5) * 100));
        sceVu0CopyVector(Vec[3], targetChar->pos);
        Vec[3][2] = 10.0f;
        switch (n) {
        case 0:
            Vec[2][0] = (ccRand() % 5) * 100 + 200;
            break;
        case 1:
            Vec[1][0] = -Vec[1][0];
            Vec[2][0] = (ccRand() % 5) * -100 + 200;
            break;
        case 2:
            Vec[1][0] *= 0.5 + (double)ccRandF(1.0f);
            Vec[2][0] *= ccRandF(0.3f);
            Rot = dirc[2];
            Vec[1][2] = 50.0f + abs((int)(float)((ccRand() % 5) * 100 + 800));
            Vec[2][2] = 100.0f + abs(ccRand() % 5) * 100;
            break;
        }
        sceVu0RotMatrixZ(Mat, Mat, Rot);
        sceVu0ApplyMatrix(Vec[1], Mat, Vec[1]);
        sceVu0ApplyMatrix(Vec[2], Mat, Vec[2]);
        sceVu0AddVector(Vec[1], Vec[1], pos);
        sceVu0AddVector(Vec[2], Vec[2], Vec[3]);
        if (n != 0) {
            ccBossEffLightningMissileCreate(Vec, 0, 0, 0);
        }
        else {
            ccBossEffLightningMissileCreate(Vec, 1, MagicDamage, bossCam);
        }
    }
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss02", ThunderAttack__8ccBoss02Fv);
#endif

#ifdef NON_MATCHING
void ccBoss02::BlazeAttack()
{
    int n;
    float Rot2;
    float Rot;
    float Z;
    float Y;
    sceVu0FMATRIX Vec;
    sceVu0FMATRIX Mat;
    sceVu0UnitMatrix(Mat);
    ClearVector(Vec[0]);
    ClearVector(Vec[1]);
    ClearVector(Vec[2]);
    ClearVector(Vec[3]);
    Rot = dirc[2] + ccRandF(0.2f);
    if (!(Rot <= 3.1415927f)) {
        Rot -= 6.2831855f;
    }
    if (Rot < -3.1415927f) {
        Rot += 6.2831855f;
    }
    sceVu0CopyVector(Vec[0], pos);
    for (n = 0; n < 3; n++) {
        sceVu0UnitMatrix(Mat);
        Vec[1][0] = abs((int)(float)((ccRand() % 5) * 100 + 1200));
        Vec[2][0] = abs((int)(float)((ccRand() % 6) * 100));
        Vec[1][2] = 500.0f + abs((int)(float)((ccRand() % 5) * 100));
        Vec[2][2] = 800.0f + abs((int)(float)((ccRand() % 5) * 100));
        sceVu0CopyVector(Vec[3], targetChar->pos);
        Vec[3][2] = 10.0f;
        switch (n) {
        case 0:
            Vec[2][0] = abs(ccRand() % 5) * 100 + 400;
            break;
        case 1:
            Vec[1][0] = -Vec[1][0];
            Vec[2][0] = abs(ccRand() % 5) * -100 - 400;
            break;
        case 2:
            Vec[1][0] *= 0.5 + (double)ccRandF(1.0f);
            Vec[2][0] *= ccRandF(0.3f);
            Rot = dirc[2];
            Vec[1][2] = 50.0f + abs((int)(float)((ccRand() % 5) * 100 + 800));
            Vec[2][2] = 100.0f + abs(ccRand() % 5) * 100;
            break;
        }
        sceVu0RotMatrixZ(Mat, Mat, Rot);
        sceVu0ApplyMatrix(Vec[1], Mat, Vec[1]);
        sceVu0ApplyMatrix(Vec[2], Mat, Vec[2]);
        sceVu0AddVector(Vec[1], Vec[1], pos);
        sceVu0AddVector(Vec[2], Vec[2], Vec[3]);
        if (n != 0) {
            ccBossEffBlazeMissileCreate(Vec, 0, 0, 0);
        }
        else {
            ccBossEffBlazeMissileCreate(Vec, 1, MagicDamage, bossCam);
        }
    }
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss02", BlazeAttack__8ccBoss02Fv);
#endif

#ifdef NON_MATCHING
void ccBoss02::Slave()
{
    int sn;
    ccBoss02Slave* slv;
    int i;
    for (i = 0; i < 4; i++) {
        if (slaveNum[i]) {
            slv = (ccBoss02Slave*)slaveCtrl[i];
            for (sn = 0; sn < slaveNum[i]; sn++) {
                slv->Main();
                slv++;
            }
        }
    }
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss02", Slave__8ccBoss02Fv);
#endif

#ifdef NON_MATCHING
int ccBoss02::EntrySlave(int sn, int on)
{
    int i;
    ccBoss02Slave* slv;
    int ret = -1;
    slv = (ccBoss02Slave*)slaveCtrl[sn];
    for (i = 0; i < slaveNum[sn]; i++) {
        if (slv->CheckExit()) {
            slv->OffExit();
            slv->Order(on);
            ret = slv->CheckSlaveID();
            break;
        }
        slv++;
    }
    return ret;
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss02", EntrySlave__8ccBoss02Fii);
#endif

static char* Mon1[15] = { "ANM_ex21mon1" };
static char* Mon2[15] = { "ANM_ex21mon2" };
static char* Mon3[15] = { "ANM_ex21mon3" };

#ifdef NON_MATCHING
ccBoss02Slave::ccBoss02Slave()
{
    samon = 0;
    flg = 0;
    EndFlg = 0;
    EffCmp = 0;
    EffAnm = 0;
    EnyFlg = 1;
    Dist = 0.0f;
    Dirc = 0.0f;
    Transparency = 1.0f;
    SetBaseParam(ccGetBossParam(10), &param);
    OffDraw();
    ccsc = ccStream::GetCCSAdrs("x21");
    anm = new ccAnm;
    anm->SetAnm(ccsc, "ANM_ex21mon1", 0);
    Mirror = new BreakMirror;
    Mirror->SlaveMaster = this;
    QuakeVector[0] = 20.0f;
    QuakeVector[1] = 16.0f;
    QuakeVector[2] = 14.0f;
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss02", __ct__13ccBoss02SlaveFv);
#endif

void ccBoss02Slave::SetMonster(int ID)
{
    switch (ID) {
    case 0:
        actAnmTbl = Mon1;
        anm->SetAnm(ccsc, Mon1[0], 0);
        Mirror->SetStream(ccsc, ID);
        break;
    case 1:
        actAnmTbl = Mon2;
        anm->SetAnm(ccsc, Mon2[0], 0);
        Mirror->SetStream(ccsc, ID);
        break;
    case 2:
        actAnmTbl = Mon3;
        anm->SetAnm(ccsc, Mon3[0], 0);
        Mirror->SetStream(ccsc, ID);
        break;
    }
    samonID = ID;
}

#ifdef NON_MATCHING
void ccBoss02Slave::EnemyAttackStream(int ID)
{
    switch (ID) {
    case 0:
        ccMenu->streamNum = 39;
        ccMenu->streamFlag = 0;
        ccMenu->openReqNum = 0x104A;
        ccMenu->mode = 0;
        ccMenu->firstTime = 1;
        return;
    case 1:
        ccMenu->streamNum = 40;
        ccMenu->streamFlag = 0;
        ccMenu->openReqNum = 0x104A;
        ccMenu->mode = 0;
        ccMenu->firstTime = 1;
        return;
    case 2:
        ccMenu->streamNum = 41;
        ccMenu->streamFlag = 0;
        ccMenu->openReqNum = 0x104A;
        ccMenu->mode = 0;
        ccMenu->firstTime = 1;
        return;
    }
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss02", EnemyAttackStream__13ccBoss02SlaveFi);
#endif

ccBoss02Slave::~ccBoss02Slave()
{
    delete Mirror;
    delete clump;
    delete anm;
    if (EffAnm) {
        delete EffAnm;
    }
    if (EffCmp) {
        delete EffCmp;
    }
}

#ifdef NON_MATCHING
void ccBoss02Slave::SetStartPosition()
{
    float Yrot;
    float ObjRot;
    sceVu0FVECTOR CamRot;
    sceVu0FVECTOR spd;
    sceVu0FMATRIX Mat;
    cameraGetRot(CamRot, camID);
    Yrot = 3.1415927f + CamRot[2];
    if (!(Yrot <= 3.1415927f)) {
        Yrot -= 6.2831855f;
    }
    if (Yrot < -3.1415927f) {
        Yrot += 6.2831855f;
    }
    dirc[2] = Yrot;
    sceVu0UnitMatrix(Mat);
    ClearVector(spd);
    switch (slaveID) {
    case 0:
        spd[2] += 500.0f;
        sceVu0RotMatrixZ(Mat, Mat, Yrot);
        sceVu0ApplyMatrix(spd, Mat, spd);
        sceVu0AddVector(pos, pos, spd);
        StartCount = 0;
        spin[0] = ccRandF(0.04f);
        spin[1] = ccRandF(0.1f);
        spin[2] = ccRandF(0.01f);
        scale[0] = 5.0f;
        scale[1] = 5.0f;
        scale[2] = 5.0f;
        sceVu0CopyVector(Pos, pos);
        Pos[2] += 150.0f;
        return;
    case 1:
        moveDirc = dirc[2];
        spd[0] += 500.0f;
        spd[2] += 500.0f;
        sceVu0RotMatrixZ(Mat, Mat, -3.1415927f);
        sceVu0RotMatrixZ(Mat, Mat, Yrot);
        sceVu0ApplyMatrix(spd, Mat, spd);
        sceVu0AddVector(pos, spd, pos);
        StartCount = 30;
        spin[0] = ccRandF(0.01f);
        spin[1] = ccRandF(0.2f);
        spin[2] = ccRandF(0.3f);
        scale[0] = 5.0f;
        scale[1] = 5.0f;
        scale[2] = 5.0f;
        sceVu0CopyVector(Pos, pos);
        Pos[2] += 150.0f;
        return;
    case 2:
        spd[0] -= 500.0f;
        spd[2] = 500.0f;
        sceVu0RotMatrixZ(Mat, Mat, -3.1415927f);
        sceVu0RotMatrixZ(Mat, Mat, Yrot);
        sceVu0ApplyMatrix(spd, Mat, spd);
        sceVu0AddVector(pos, spd, pos);
        StartCount = 60;
        spin[0] = ccRandF(0.03f);
        spin[1] = ccRandF(0.09f);
        spin[2] = ccRandF(0.3f);
        scale[0] = 5.0f;
        scale[1] = 5.0f;
        scale[2] = 5.0f;
        sceVu0CopyVector(Pos, pos);
        Pos[2] += 150.0f;
        return;
    }
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss02", SetStartPosition__13ccBoss02SlaveFv);
#endif

#ifdef NON_MATCHING
void ccBoss02Slave::Think()
{
    sceVu0FVECTOR sub;
    sceVu0FVECTOR Test;
    ClearVector(Test);
    switch (actNum) {
    case 0:
        if (orderNum) {
            Transparency = 1.0f;
            EnyFlg = 1;
            sceVu0CopyVector(pos, master->pos);
            sceVu0CopyVector(dirc, master->dirc);
            dirc[2] -= 3.1415927f;
            if (!(dirc[2] <= 3.1415927f)) {
                dirc[2] -= 6.2831855f;
            }
            if (dirc[2] < -3.1415927f) {
                dirc[2] += 6.2831855f;
            }
            ccTransPosW2P(posP, pos);
            OnDraw();
            ChangeAction(7, 0, 4);
            ClearVector(sub);
            ClearVector(Rot);
            ClearVector(scale);
            ClearVector(moveVector);
        }
        GetMasterTarget();
        SetStartPosition();
        return;
    case 7:
        if (StartCount > 0) {
            StartCount--;
        }
        targetDirc = ccGetDirc(pos, TargetPOS);
        targetDist = ccGetDist(pos, TargetPOS);
        Dist = targetDist;
        Dirc = targetDirc;
        if (StartCount == 1) {
            ccSeOn3DNote(61, pos, 53);
        }
        if (StartCount <= 0 && flg == 0) {
            SetLotate();
            SetTan();
            if (samon) {
                samon->SetPosRot(Pos, dirc);
            }
        }
        if (flg == 0 && targetDist < 70.0f) {
            flg = 1;
            OffDraw();
            EnemyBurst();
            QuakeTime = 40;
            QuakeVector[0] = 30.0f;
            QuakeVector[1] = 34.0f;
            QuakeVector[2] = 40.0f;
            ccBossSkillDamage(master, pos, 8);
        }
        if (flg) {
            Mirror->MainMirror();
            if (QuakeTime == 20) {
                QuakeVector[0] = 10.0f;
                QuakeVector[1] = 8.0f;
                QuakeVector[2] = 7.0f;
            }
            if (QuakeTime-- >= 0) {
                bcamera->QuakeCam(QuakeVector);
            }
            if (Mirror->CheckAnmEnd()) {
                ChangeAction(0, 0, 4);
                flg = 0;
                EndFlg = 1;
                actNum = 0;
                OnExit();
                actAnmTbl = 0;
            }
        }
        return;
    }
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss02", Think__13ccBoss02SlaveFv);
#endif

#ifdef NON_MATCHING
void ccBoss02Slave::EnemyBurst()
{
    int ringID;
    int IDlist[3] = { 191, 193, 191 };
    ccEffSamonRing* Sub2;
    ccEffSamonRing* Sub1;
    ccParticleGenerator* gp;
    int ID;
    sceVu0FVECTOR Vcam;
    sceVu0FVECTOR Spoint;
    sceVu0FVECTOR Tsca;
    sceVu0FVECTOR Trot;
    sceVu0FVECTOR Tpos;
    sceVu0FVECTOR offset;
    gp = new ccParticleGenerator(&BurstGenerator[3], &BurstForceField[4], &BurstForceField[3], 0, 0);
    sceVu0CopyVector(gp->pos, TargetPOS);
    startParticleGenerator(gp);
    ClearVector(offset);
    offset[2] = 50.0f;
    sceVu0AddVector(offset, offset, TargetPOS);
    gp = new ccParticleGenerator(&BurstGenerator[4], &BurstForceField[5], 0, 0, 0);
    sceVu0CopyVector(gp->pos, offset);
    startParticleGenerator(gp);
    if (samon) {
        samon->BurstTransparency(0.1f);
    }
    if (samon) {
        samon->EnyFlg = 1;
    }
    cameraGetRot(Vcam, camID);
    ClearVector(Trot);
    Trot[1] = 3.1415927f / 4.0 + ccRandF(0.2f);
    Trot[2] = 3.1415927f / 5.0 + Vcam[2];
    if (!(Trot[2] <= 3.1415927f)) {
        Trot[2] -= 6.2831855f;
    }
    if (Trot[2] < -3.1415927f) {
        Trot[2] += 6.2831855f;
    }
    sceVu0CopyVector(Tpos, Pos);
    sceVu0CopyVector(Tsca, scale);
    Tsca[3] = Tsca[2] = Tsca[1] = Tsca[0] = 1.5f;
    Spoint[3] = Spoint[2] = Spoint[1] = Spoint[0] = 0.5f;
    ringID = IDlist[samonID];
    ID = ccBossEffSamonRingCreate(Tpos, Trot, Tsca, ringID);
    Sub1 = (ccEffSamonRing*)ccGetBossEffAdrs(ID);
    Sub1->BurstTransparency(0.04f);
    Sub1->BurstScale(Spoint);
    Sub1->EnyFlg = 1;
    Trot[0] = -Trot[0];
    Trot[2] += 1.5707964f;
    if (!(Trot[2] <= 3.1415927f)) {
        Trot[2] -= 6.2831855f;
    }
    if (Trot[2] < -3.1415927f) {
        Trot[2] += 6.2831855f;
    }
    ID = ccBossEffSamonRingCreate(Tpos, Trot, Tsca, ringID);
    Sub2 = (ccEffSamonRing*)ccGetBossEffAdrs(ID);
    Sub2->BurstTransparency(0.04f);
    Sub2->BurstScale(Spoint);
    Sub2->EnyFlg = 1;
    ccSeOn3DNote(56, pos, 72);
    ccSeOn3DNote(66, pos, 45);
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss02", EnemyBurst__13ccBoss02SlaveFv);
#endif

void ccBoss02Slave::GetPosRot(float (*Getpos)[4], float (*Getrot)[4])
{
    *Getpos = pos;
    *Getrot = dirc;
}

void ccBoss02Slave::GetMasterTarget()
{
    targetChar = master->targetChar;
}

void ccBoss02Slave::SetTan()
{
    float tan;
    sceVu0FVECTOR Spd;
    sceVu0FMATRIX mtx;
    tan = atan2f(posP[2], Dist);
    if (!(tan <= 3.1415927f)) {
        tan -= 6.2831855f;
    }
    if (tan < -3.1415927f) {
        tan += 6.2831855f;
    }
    sceVu0UnitMatrix(mtx);
    ClearVector(Spd);
    ClearVector(moveVector);
    sceVu0RotMatrixY(mtx, mtx, tan);
    sceVu0RotMatrixZ(mtx, mtx, Dirc);
    sceVu0RotMatrixZ(mtx, mtx, -1.5707964f);
    if (!(Dist <= 100.0f)) {
        Spd[0] = 150.0f;
    }
    else {
        Spd[0] = 100.0f;
    }
    sceVu0ApplyMatrix(moveVector, mtx, Spd);
}

void ccBoss02Slave::SetLotate()
{
    dirc[0] += spin[0];
    dirc[2] += spin[2];
    if (!(dirc[0] <= 3.1415927f)) {
        dirc[0] -= 6.2831855f;
    }
    if (!(dirc[1] <= 3.1415927f)) {
        dirc[1] -= 6.2831855f;
    }
    if (!(dirc[2] <= 3.1415927f)) {
        dirc[2] -= 6.2831855f;
    }
    if (dirc[0] < -3.1415927f) {
        dirc[0] += 6.2831855f;
    }
    if (dirc[1] < -3.1415927f) {
        dirc[1] += 6.2831855f;
    }
    if (dirc[2] < -3.1415927f) {
        dirc[2] += 6.2831855f;
    }
    sceVu0CopyVector(Pos, pos);
    Pos[2] += 150.0f;
}
