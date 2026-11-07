#include "include_asm.h"
#include "cchalt.h"
#include "libvu0.h"
#include "math.h"
#include "stdlib.h"
#include "string.h"
#include "source/area.h"
#include "source/boss.h"
#include "source/calc.h"
#include "source/camera.h"
#include "source/common.h"
#include "source/event.h"
#include "source/filelib.h"
#include "source/gamectrl.h"
#include "source/lattice.h"
#include "source/menu.h"
#include "source/mother.h"
#include "source/party.h"
#include "source/player.h"
#include "source/skill.h"
#include "source/sndlib.h"
#include "source/world_man.h"
#include "system/fade.h"
#include "system/libcc3d.h"
#include "system/libcc3d_clump.h"
#include "system/libccs.h"
#include "system/libccs2.h"
#include "system/syshelper.h"
#include "system/syslayer.h"
#include "system/syslayer_ctor.h"
#include "system/sysview.h"
#include "system/system.h"
#include "system/thread.h"

// Only the members this file uses.
class ccBossCam {  // size 0x140
public:
    /* 0x000 */ char unk_000[0x140];  // see bosscam.cpp

    ccBossCam(float* v, float (*p)[4]);
    ~ccBossCam();
    void CamMain();
};

extern "C" int _AnimateFrame__5ccAnmFUi(ccAnm* anm, unsigned int frame);

// A ccChar member missing from the shared header, which would shift other
// files' float order if declared there.
extern "C" void CalcReal__6ccCharFi(ccChar* ch, int n);
extern "C" void ClearCondition__6ccCharFv(ccChar* ch);

class ccDamUprStr;
ccDamUprStr* ccEntryFlyFontNew(int col, int num, float* pos, ccChar* ch, float sx, float sy);
void ccHitMarkDisp(ccChar* v, ccChar* p);
void ccClearSpcCondition();
extern int compulsionGameOver;
extern ccChar* cmndPcRoot;
ccChar* ccSearchNearPerson(ccChar* ch, int type, int n, float radius);

class ccBossBlur {  // size 0x30
public:
    /* 0x00 */ char unk_00[0x30];  // see boss01.cpp
};

class ccBossEffCinemaFade;

class ccBossEffManager {  // size 0x1038
public:
    /* 0x0000 */ ccBossEffCinemaFade* m_cinema;
    /* 0x0004 */ ccBossBlur m_blur;
    /* 0x0034 */ ccIBossEff* m_effTbl[1024];
    /* 0x1034 */ unsigned char m_bInitialized;
};

extern ccBossEffManager* _g_bossEffManager;

class ccSkillParam {
public:
    /* 0x00 */ char* name;
    /* 0x04 */ char* filename;
    /* 0x08 */ signed short atk;
    /* 0x0A */ signed short hit;
    /* 0x0C */ ccAttribute attribute;
    /* 0x18 */ int condition;
    /* 0x1C */ float triggerRange;
    /* 0x20 */ float targetRange;
    /* 0x24 */ int targetType;
    /* 0x28 */ int cost;
    /* 0x2C */ int type;
    /* 0x30 */ signed short level;
    /* 0x32 */ signed short dmgRate;
    /* 0x34 */ char* str;
}; /* size 0x38 */
typedef char check_size_ccSkillParam[sizeof(ccSkillParam) == 0x38 ? 1 : -1];

extern ccSkillParam BossSkillTbl[61];

// A ccChar overload missing from the shared header.
extern "C" int CalcBattleDamage__6ccCharFP6ccCharP12ccSkillParamfi(ccChar* ch, ccChar* t, ccSkillParam* s, float mag, int h);

// Takes the layer last so it is loaded before the frame's constants. The name is ours.
inline void SetFrameOf(float x, float y, float w, float h, float cx, float cy, float ax, float ay, ccLayer* l)
{
    l->view->SetFrame(x, y, w, h, cx, cy, ax, ay);
}

void ccThBoss01(ccTscb* tscb);
void ccThBoss02(ccTscb* tscb);
void ccThBoss03(ccTscb* tscb);
void ccThBoss04(ccTscb* tscb);
void ccThBoss05(ccTscb* tscb);
void ccThBoss06(ccTscb* tscb);
void ccThBoss07(ccTscb* tscb);
void ccThBoss08(ccTscb* tscb);
void ccThKyvia01(ccTscb* tscb);
void ccThKyvia02(ccTscb* tscb);
void ccThKyvia03(ccTscb* tscb);
void ccThKyvia04(ccTscb* tscb);
void ccThBossEffect(void* p);
int ccBossEffDeadCreate(float* pos, float* dirc, int n);
ccIBossEff* ccGetBossEffAdrs(int id);
static void bossAffectFunc(ccChar* ch);

static ccFileList bossFileList[16] = {
    { 14, "X11.CCS" }, { 14, "X21.CCS" }, { 14, "X31.CCS" }, { 14, "X41.CCS" },
    { 14, "X51.CCS" }, { 14, "X61.CCS" }, { 14, "X71.CCS" }, { 14, "X81.CCS" },
    { 0, "NULL" },     { 0, "NULL" },     { 0, "NULL" },     { 0, "NULL" },
    { 14, "X01.CCS" }, { 14, "X02.CCS" }, { 14, "X03.CCS" }, { 14, "X04.CCS" },
};
static ccFileList bossEffect = { 14, "XEFFECT.CCS" };

static void (*bossFunc[16])(ccTscb*) = {
    ccThBoss01, ccThBoss02, ccThBoss03, ccThBoss04, ccThBoss05, ccThBoss06, ccThBoss07, ccThBoss08,
    0,          0,          0,          0,          ccThKyvia01, ccThKyvia02, ccThKyvia03, ccThKyvia04,
};

void ccSetFileListBoss(int bn)
{
    ccAddFileListOne(&bossFileList[bn]);
    ccAddFileListOne(&bossEffect);
}

ccTscb* ccBossEntryStart(int bn)
{
    ccTscb* tscb;

    ccStartThread(ccThBossEffect, 0x42, 0x800);
    tscb = ccStartThread((void (*)(void*))bossFunc[bn], 0x42, 0x1000);
    tscb->param[0] = 0;
    return tscb;
}

ccBossAfterImageManager::ccBossAfterImageManager()
{
    int i;

    bInitialized = 0;
    blendType = 0;
    m_setPreDrawCB = 0;
    for (i = 0; i < 256; i++) {
        afterImgs[i].SetManager(this);
    }
}

ccBossAfterImageManager::~ccBossAfterImageManager()
{
    Release();
}

ccBossAfterImageEx* ccBossAfterImageManager::EntryAfterImageAnm(ccAnm* a, ENTRYAFTERIMAGE_T* eai, float* p, float* d)
{
    int m;
    int newImage;
    ccBossAfterImageEx* img;
    int i;
    ENTRYAFTERIMAGE_T t;

    m = maxAfterImgs;
    newImage = -1;
    img = afterImgs;
    for (i = 0; i < m; img++, i++) {
        if (!img->m_bDrawing) {
            newImage = i;
            break;
        }
    }
    if (newImage == -1) {
        return 0;
    }
    if (eai) {
        img->Init(a, p, d, eai, 0);
    }
    else {
        t.color = -1;
        t.colorAlpha = 0.0f;
        t.colorSpd = 0.0f;
        t.maxFrame = 0.0f;
        t.transparency = 0.0f;
        t.transSpd = 0.0f;
        ClearVector(t.ss);
        ClearVector(t.es);
        t.scaleTime = 0.0f;
        t.maxFrame = 40.0f;
        t.color = 0x505000;
        t.colorAlpha = 100.0f;
        t.colorSpd = 0.0f;
        t.transparency = 1.0f;
        t.transSpd = -0.0125f;
        img->Init(a, p, d, &t, 0);
    }
    return img;
}

void ccBossAfterImageManager::Release()
{
    maxAfterImgs = 0;
    bInitialized = 0;
}

ccBossAfterImageEx::ccBossAfterImageEx()
{
    m_eai.color = -1;
    m_eai.colorAlpha = 0.0f;
    m_eai.colorSpd = 0.0f;
    m_eai.maxFrame = 0.0f;
    m_eai.transparency = 0.0f;
    m_eai.transSpd = 0.0f;
    ClearVector(m_eai.ss);
    ClearVector(m_eai.es);
    m_eai.scaleTime = 0.0f;
    m_bDrawing = 0;
    m_mngr = 0;
    ClearVector(m_pos);
    ClearVector(m_dirc);
    memset(&m_eai, 0, sizeof(ENTRYAFTERIMAGE_T));
}

ccBossAfterImageEx::~ccBossAfterImageEx()
{
    Release();
}

void ccBossAfterImageEx::Init(ccAnm* l_anm, float* p, float* d, ENTRYAFTERIMAGE_T* eai, unsigned int sw)
{
    ccAnm* anm;
    int anmEnd;

    anm = &m_anm;
    Release();
    m_bDrawing = 1;
    anm->SetAnm(l_anm->anmChunk, 0);
    if (l_anm->frameNow == 0) {
        anm->AnimateForward();
    }
    else {
        anmEnd = _AnimateFrame__5ccAnmFUi(anm, l_anm->frameNow << 8);
        if (anmEnd) {
            anm->SetAnm(l_anm->anmChunk, 0);
            _AnimateFrame__5ccAnmFUi(anm, (l_anm->anmChunk->frameMax - 1) << 8);
        }
    }
    if (m_mngr->blendType != -1) {
        anm->SetBlendType(m_mngr->blendType);
    }
    m_preDrawCB = m_mngr->m_setPreDrawCB;
    m_eai = *eai;
    sceVu0CopyVector(m_pos, p);
    sceVu0CopyVector(m_dirc, d);
    sceVu0CopyVector(m_scale, m_eai.ss);
    if (eai->scaleTime <= 0.0f) {
        m_scale[0] = m_scale[1] = m_scale[2] = 1.0f;
    }
    SetMatrix_PosRotZYXScale(p, d, m_scale);
}

void ccBossAfterImageEx::Release()
{
    m_bDrawing = 0;
    ClearVector(m_pos);
    ClearVector(m_dirc);
    memset(&m_eai, 0, sizeof(ENTRYAFTERIMAGE_T));
}

#ifdef NON_MATCHING
// Differs only in swapping the shadow packet and ccDrawEnv::active between v0 and a0.
// The name is ours.
inline ccShadowPacket* ShadowOf(WORLD_MAN* w)
{
    return w->shadow;
}

int ccBossAfterImageEx::Draw()
{
    ENTRYAFTERIMAGE_T* eai;
    unsigned int color;
    float maxFrame;
    float colorAlpha;
    float colorSpd;
    float transparency;
    float transSpd;
    float scaleTime;
    sceVu0FVECTOR ss;
    sceVu0FVECTOR es;
    sceVu0FVECTOR s;
    sceVu0FVECTOR sv;
    int i;
    ccBossAfterImageManager* mngr;
    ccAnm* anm;

    if (!m_bDrawing) {
        return 0;
    }
    eai = &m_eai;
    color = eai->color;
    maxFrame = eai->maxFrame;
    colorAlpha = eai->colorAlpha;
    colorSpd = eai->colorSpd;
    transparency = eai->transparency;
    transSpd = eai->transSpd;
    scaleTime = eai->scaleTime;
    sceVu0CopyVector(ss, eai->ss);
    sceVu0CopyVector(es, eai->es);
    maxFrame -= 1.0f;
    if (maxFrame <= 0.0f) {
        maxFrame = 0.0f;
    }
    if (colorSpd != 0.0f) {
        colorAlpha += colorSpd;
        if (colorAlpha < 0.0f) {
            colorAlpha = 0.0f;
        }
        if (colorAlpha > 100.0f) {
            colorAlpha = 100.0f;
        }
    }
    transparency += transSpd;
    if (transparency <= 0.0f) {
        transparency = 0.0f;
        m_bDrawing = 0;
    }
    if (transparency >= 1.0f) {
        transparency = 1.0f;
        m_bDrawing = 0;
    }
    if (scaleTime > 0.0f) {
        sceVu0SubVector(sv, es, ss);
        sceVu0ScaleVector(sv, sv, 1.0f / scaleTime);
        sceVu0CopyVector(s, m_scale);
        sceVu0AddVector(s, s, sv);
        for (i = 0; i < 3; i++) {
            if (fabs(s[i]) > fabs(es[i])) {
                s[i] = es[i];
            }
        }
        sceVu0CopyVector(m_scale, s);
    }
    if (color != -1) {
        ccDrawEnv::active->SetFogBlend(colorAlpha, color);
    }
    mngr = m_mngr;
    ccDrawEnv::active->shadowPacket = ShadowOf(worldman);
    ccDrawEnv::active->shadowLength = mngr->m_shadowLength;
    ccDrawEnv::active->shadowAlpha = 0;
    anm = &m_anm;
    anm->localtp = transparency;
    anm->SetMatrix_PosRotZYXScale(m_pos, m_dirc, m_scale);
    if (m_preDrawCB) {
        m_preDrawCB(anm);
    }
    anm->Draw();
    if (color != -1) {
        ccDrawEnv::active->ResetFogBlend();
    }
    eai->maxFrame = maxFrame;
    eai->colorAlpha = colorAlpha;
    eai->transparency = transparency;
    return 1;
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss", Draw__18ccBossAfterImageExFv);
#endif

ccBoss::ccBoss()
{
    int i;

    ClearVector(targetPos);
    moveSpd = 0.0f;
    moveVector[0] = 0.0f;
    moveVector[1] = 0.0f;
    moveVector[2] = 0.0f;
    moveVector[3] = 0.0f;
    actNum = 0;
    actProccess = 0;
    actCount = 0;
    actForbid = 0;
    anmStatus = 0;
    stopCount = 0;
    stop = 0;
    lockPlayer = 0;
    OnExit();
    OffDraw();
    OffBodyHit();
    OffCheatHP();
    stageSW = 0;
    effSW = 0;
    bossCamSW = 0;
    master = 0;
    for (i = 0; i < 4; i++) {
        slaveNum[i] = 0;
        slaveCtrl[i] = 0;
    }
    affectFunc = bossAffectFunc;
    m_bUseAfterImage = 0;
    useBossEffect = 0;
    ccscEff = ccStream::GetCCSAdrs("xeffect");
    bossCam = 0;
    stageLayer = 0;
    scStageFade = 0;
    useStageEff = 0;
    bStageEffFlag = 0;
    bossBlur = &_g_bossEffManager->m_blur;
    m_stopTime = 0;
    m_stopCounter = 0;
    epitaph = 0;
    waitPatNum = -2;
    SetPatternTbl(0);
    patIndex = 0;
    patNum = 13;
    menuForbid = 0;
    sceVu0CopyVector(dashPos, pos);
    sceVu0CopyVector(dashPrevPos, pos);
    m_bEraseTarget = 0;
    m_bBodyHitOnErase = 0;
    ClearVector(actPos);
    ClearVector(actDirc);
    bReserveForbidMenu = 0;
    bReserveForbidChatExcept = 0;
}

ccBoss::~ccBoss()
{
    if (useStageEff) {
        delete stageLayer;
        delete scStageFade;
    }
    if (bossCam) {
        delete bossCam;
        bossCam = 0;
        ccIBossEff::cmn_bossCam = 0;
    }
    UnlockPlayer();
    ReleaseAfterImage();
}

// Takes the menu last so it is loaded before the value. The name is ours.
inline void SetForbid(short f, ccMenuCtrl* m)
{
    m->forbid = f;
}

void ccBoss::Main()
{
    int i;
    ccChar* ch;

    if (!exit) {
        CalcReal__6ccCharFi(this, 0);
        CalcTargetInfo();
        ccTransPosW2P(centerPosP, centerPos);
        centerDist = ccGetDist(posP, centerPosP);
        centerDirc = ccGetDirc(posP, centerPosP);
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
        Slave();
        condition.hold = 0;
    }
}

void ccBoss::Move()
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
            bodyHit.offset[2] = 0.0f;
            sceVu0AddVector(pos, pos, bodyHit.offset);
            sceVu0AddVector(posP, posP, bodyHit.offset);
            sceVu0CopyVector(bodyHit.pos, pos);
        }
    }
}

inline void SetPP(ccBossParam* p, short pp)
{
    p->PP = pp;
}

inline short MaxHPOf(ccChar* c)
{
    return c->maxHP;
}

inline short Param0Of(ccChar* c)
{
    return c->affectParam[0];
}

inline ccChar* PersonOf(ccChar* c)
{
    return c->affectPerson;
}

void ccBoss::Affect()
{
    signed short hp;
    signed short mhp;
    signed short p0;

    if (affectType == 21 || (actForbid != 2 && !lockPlayer)) {
        hp = HP;
        mhp = MaxHPOf(this);
        p0 = Param0Of(this);
        switch (affectType) {
        case 1:
        case 3:
            if (!checkPartyAnnihilation() && !compulsionGameOver) {
                ccEntryFlyFontNew(2, (int)p0, pos, this, 1.0f, 1.0f);
                if (p0 >= 0) {
                    ccHitMarkDisp(this, PersonOf(this));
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
                        ClearCondition__6ccCharFv(this);
                        ChangeAction(14, 2, 4);
                    }
                    else if (affectType == 1) {
                        ChangeAction((unsigned char)((ccSys->count & 1) ? 1 : 2), 0, 4);
                    }
                    HP = hp;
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
            break;
        case 13:
            ChangeAction(11, 2, 4);
            affectType = 0;
            break;
        case 21:
            maxHP = HP = mhp / 10;
            SetPP((ccBossParam*)personality, -1);
            ((ccBossParam*)personality)->PPcount = 0;
            break;
        case 5:
            stop = 1;
            break;
        case 6:
            stop = 0;
            break;
        case 2:
        case 4:
        case 8:
        case 10:
        case 20:
        case 0:
            break;
        }
    }
}

int ccBoss::ExecPatternIndex(int* patTbl, int index)
{
    int _index;
    int pattern;
    int af;

    _index = index;
    pattern = patTbl[index++];
    // FAKEMATCH: DWARF has a local af in v1, where the game keeps the restart
    // index; its original use is unknown.
    af = 1;
    moveSpd = 0.0f;
    ClearVector(moveVector);
    if (pattern == -1) {
        pattern = patTbl[0];
        index = af;
    }
    patNum = pattern;
    switch (pattern) {
    case 2: {
        int st;
        int bAnm;

        st = patTbl[index++];
        if (st == -1) {
            bAnm = checkPartyAnnihilation();
            if (!bAnm) {
                st = 30;
            }
        }
        m_stopTime = st;
        m_stopCounter = 0;
        if (!CheckEpitaph()) {
            ChangeAction(0, 3, 4);
        }
        else {
            ChangeAction(12, 3, 4);
        }
        break;
    }
    case 4:
        ChangeAction(18, 3, 4);
        break;
    case 3:
        ChangeAction(16, 3, 4);
        break;
    case 7:
        ChangeAction(8, 3, 4);
        break;
    case 5:
        ChangeAction(17, 3, 4);
        break;
    case 6: {
        sceVu0FVECTOR tp;
        sceVu0FMATRIX mat;
        sceVu0FVECTOR offset;

        ClearVector(offset);
        offset[0] = patTbl[index++];
        sceVu0UnitMatrix(mat);
        sceVu0RotMatrixZ(mat, mat, centerDirc);
        sceVu0RotMatrixZ(mat, mat, -1.5707964f);
        sceVu0ApplyMatrix(offset, mat, offset);
        sceVu0AddVector(tp, offset, posP);
        ccTransPosP2W(tp, tp);
        sceVu0CopyVector(dashPos, tp);
        sceVu0CopyVector(dashPrevPos, pos);
        ChangeAction(7, 3, 1);
        break;
    }
    case 8:
        if (!CheckEpitaph()) {
            ChangeAction(0, 3, 4);
        }
        else {
            ChangeAction(12, 3, 4);
        }
        break;
    case 9:
    case 11: {
        int ttype;
        int id;
        ccChar* target;

        ttype = patTbl[index++];
        id = patTbl[index++];
        if (pattern == 9) {
            targetChar = SelectTarget(ttype, 999999.0f);
            if (!ccCheckTarget(targetChar) || targetChar->condition.dead) {
                ExecPattern(2, 30, 0, 0);
                return _index;
            }
            CalcTargetInfo();
        }
        if (pattern == 9) {
            target = targetChar;
        }
        else {
            target = this;
        }
        ccItemSkillRequest(this, target, id, 0);
        ExecPattern(2, 30, 0, 0);
        break;
    }
    case 12: {
        int id;
        ccChar* lastChar;

        id = patTbl[index++];
        lastChar = 0;
        {
            int i;
            ccChar* ch;

            for (i = 0; i < 3; i++) {
                ch = ccPartyManager.memberChar[i];
                if (ccCheckTarget(ch) && !ch->condition.dead) {
                    lastChar = ch;
                }
            }
        }
        {
            int i;
            ccChar* ch;

            for (i = 0; i < 3; i++) {
                ch = ccPartyManager.memberChar[i];
                if (ch != lastChar && ccCheckTarget(ch) && !ch->condition.dead) {
                    ccItemSkillRequest(this, ch, id, 0);
                }
            }
        }
        if (ccCheckTarget(lastChar) && !lastChar->condition.dead) {
            ccItemSkillRequest(this, lastChar, id, 1);
        }
        ExecPattern(2, -2, 0, 0);
        break;
    }
    default:
        if (!CheckEpitaph()) {
            ChangeAction(0, 1, 4);
        }
        else {
            ChangeAction(12, 3, 4);
        }
        break;
    }
    return index;
}

void ccBoss::ExecPattern(int pat, int p0, int p1, int p2)
{
    int patTbl[5] = { 0, 0, 0, 0, -1 };

    patTbl[0] = pat;
    patTbl[1] = p0;
    patTbl[2] = p1;
    patTbl[3] = p2;
    ExecPatternIndex(patTbl, 0);
}

void ccBoss::ChangeNextPattern()
{
    int action;
    int* tbl;

    tbl = patTbl;
    if (tbl[patIndex] == -1) {
        patIndex = 0;
    }
    moveSpd = 0.0f;
    ClearVector(moveVector);
    if (!CheckEpitaph()) {
        ChangeAction(0, 1, 4);
    }
    else {
        ChangeAction(12, 3, 4);
    }
    patIndex = ExecPatternIndex(tbl, patIndex);
}

void ccBoss::ChangeAction(short n, short forbid, int af)
{
    int chg;

    chg = 0;
    switch (forbid) {
    case 0:
        if (!actForbid) {
            chg = 1;
        }
        break;
    case 1:
        actForbid = 0;
        chg = 1;
        break;
    case 2:
        actForbid = forbid;
        chg = 1;
        break;
    case 3:
        actForbid = forbid;
        chg = 1;
        break;
    }
    if (chg) {
        actNum = n;
        actProccess = 0;
        actCount = 0;
        if (af && actAnmTbl[actNum]) {
            anm->SetAnm((ccAnmChunk*)ccsc->GetChunkAdrsF(actAnmTbl[actNum], 0), 0);
            if (!epitaph && actNum == 12) {
                epitaph = 1;
            }
        }
    }
}

void ccBoss::PreDrawAnm()
{
    anmStatus = anm->AnimateForward();
    anm->SetMatrix_PosRotZYX(pos, dirc);
}

inline void SetShadowAlpha(ccDrawEnv* e, float a)
{
    e->shadowAlpha = ((int)(256.0f * a) + 1) >> 1;
}

inline void ResetShadowAlpha(ccDrawEnv* e, int a)
{
    e->shadowAlpha = a;
}

void ccBoss::Draw()
{
    float rate;
    signed short conCol;
    int near;
    float limit;
    sceVu0FVECTOR amb;
    sceVu0FVECTOR ambs;

    worldman->SetActiveLayer(5);
    if (condition.dead != 0) {
        if (condition.dead == 4) {
            ccDrawEnv::active->SetFogBlend(60.0f, 0xC0C060);
        }
        else if (condition.dead == 5) {
            if (!affectColorFix) {
                affectColorRate = 0;
                affectColor = 0;
            }
        }
        else if (condition.dead != 5 && (condition.dead != 1 || !m_bEraseTarget)) {
            ccDrawEnv::active->SetFogBlend(60.0f, 0);
        }
    }
    else if (affectColorFix) {
        ccDrawEnv::active->SetFogBlend(affectColorRate, affectColor);
    }
    else if (affectColorRate) {
        affectColorRate += affectColorCnt;
        if (affectColorRate <= 0) {
            affectColorRate = 0;
            affectColor = 0;
        }
        ccDrawEnv::active->SetFogBlend(affectColorRate, affectColor);
    }
    else {
        conditionColor = 0;
        if (conditionNum != -1 && !eventMng->status) {
            switch (conditionNum) {
            case 0:
                conditionColor = 0x7000E0;
                break;
            case 1:
                conditionColor = 0xE0E0;
                break;
            case 3:
                conditionColor = 0xB070E0;
                break;
            case 4:
                conditionColor = 0xE0;
                break;
            case 5:
                conditionColor = 0xE0E0;
                break;
            case 6:
                conditionColor = 0x100010;
                break;
            }
        }
        if (conditionColor) {
            conditionColorRate += conditionColorCnt;
            if (conditionColorRate >= 60) {
                conditionColorRate = 60;
                conditionColorCnt = -2;
            }
            else if (conditionColorRate <= 0) {
                conditionColorRate = 0;
                conditionColorCnt = 12;
            }
            ccDrawEnv::active->SetFogBlend(conditionColorRate, conditionColor);
        }
    }
    near = 0;
    if (transDist && checkCameraType() != 1) {
        if (game->area == 0) {
            rate = ccGetCameraTransparency(pos, base->width, base->height, 4000.0f, 400.0f, near);
        }
        else {
            rate = ccGetCameraTransparency(pos, base->width, base->height, 7000.0f, 600.0f, near);
        }
        transparency = setTransparency * rate;
        if (near) {
            SetShadowAlpha(ccDrawEnv::active, setTransparency);
        }
        else {
            SetShadowAlpha(ccDrawEnv::active, transparency);
        }
    }
    else {
        transparency = setTransparency;
        SetShadowAlpha(ccDrawEnv::active, setTransparency);
    }
    anm->localtp = transparency;
    if (!(transparency < 0.05f) || near) {
        ccDrawEnv::active->shadowLength = base->height + 2.0f * base->height;
        if (hitAttribute & 0x40000) {
            ccDrawEnv::active->GetAmbient(amb);
            ambs[0] = amb[0];
            ambs[1] = amb[1];
            ambs[2] = amb[2];
            ccDrawEnv::active->SetAmbient(ambs);
            worldman->SleepDistantLight();
            anm->Draw();
            worldman->AwakeDistantLight();
            ccDrawEnv::active->SetAmbient(amb);
        }
        else {
            anm->Draw();
        }
    }
    ResetShadowAlpha(ccDrawEnv::active, 0x80);
    ccDrawEnv::active->ResetFogBlend();
    worldman->SetActiveLayer(0);
}

void ccBoss::DrawParts(ccAnm* pa, int cf)
{
    worldman->SetActiveLayer(1);
    if (cf) {
        if (affectColor) {
            ccDrawEnv::active->SetFogBlend(affectColorRate, affectColor);
        }
        else if (conditionColor) {
            ccDrawEnv::active->SetFogBlend(conditionColorRate, conditionColor);
        }
    }
    pa->Draw();
    ccDrawEnv::active->ResetFogBlend();
    worldman->SetActiveLayer(0);
}

void ccBoss::DrawPartsClump(ccClump* pa)
{
    worldman->SetActiveLayer(1);
    pa->Draw();
    worldman->SetActiveLayer(0);
}

void ccBoss::SpdUp(float ms, float rate)
{
    if (moveSpd < ms) {
        moveSpd += rate;
        if (!(moveSpd < ms)) {
            moveSpd = ms;
        }
    }
}

void ccBoss::SpdDown(float ms, float rate)
{
    if (!(moveSpd <= ms)) {
        moveSpd -= rate;
        if (moveSpd <= ms) {
            moveSpd = ms;
        }
    }
}

void ccBoss::InitAfterImage(ccAnm* anm, int n)
{
    ReleaseAfterImage();
    m_aiMngr.Release();
    m_aiMngr.maxAfterImgs = 256;
    m_aiMngr.bInitialized = 1;
    m_aiMngr.m_shadowLength = base->height + 2.0f * base->height;
    ClearVector(m_aiMngr.m_shadowVector);
    m_aiMngr.m_setPreDrawCB = 0;
    m_bUseAfterImage = 1;
    drawAfterImageSW = 1;
    SetBlendTypeAfterImage(1);
}

void ccBoss::ReleaseAfterImage()
{
    if (m_bUseAfterImage) {
        m_aiMngr.maxAfterImgs = 0;
        m_aiMngr.bInitialized = 0;
        m_bUseAfterImage = 0;
        drawAfterImageSW = 0;
    }
}

ccBossAfterImageEx* ccBoss::EntryAfterImage(ENTRYAFTERIMAGE_T* eai)
{
    if (m_bUseAfterImage == 1) {
        return m_aiMngr.EntryAfterImageAnm(anm, eai, pos, dirc);
    }
    return 0;
}

void ccBoss::DrawAfterImages()
{
    if (m_bUseAfterImage && drawAfterImageSW) {
        worldman->SetActiveLayer(3);
        m_aiMngr.Draw();
        worldman->SetActiveLayer(0);
    }
}

void ccBoss::SetBlendTypeAfterImage(unsigned char t)
{
    m_aiMngr.blendType = t;
}

ccBossAfterImageEx* ccBoss::EntryAfterImageAnm(ccAnm* a, float* p, float* d, ENTRYAFTERIMAGE_T* eai)
{
    if (m_bUseAfterImage == 1) {
        return m_aiMngr.EntryAfterImageAnm(a, eai, p, d);
    }
    return 0;
}

int ccBoss::IsValidArea(float* _posP)
{
    float mx;
    float my;
    float x;
    float y;
    sceVu0FVECTOR _pos;
    // FAKEMATCH: a shared constant local loads 3000.0f first; DWARF does not list it.
    const float w = 3000.0f;

    ccTransPosP2W(_pos, _posP);
    mx = w + centerPos[0] - 500.0f;
    my = w + centerPos[1] - 500.0f;
    x = fabs(_pos[0]);
    y = fabs(_pos[1]);
    if (x < mx && y < my) {
        return 1;
    }
    return 0;
}

void ccBoss::EraseCmndTarget()
{
    if (!condition.dead && ccCheckTarget(this)) {
        condition.dead = 1;
        m_bBodyHitOnErase = bodyHitSW;
        OffBodyHit();
        m_bEraseTarget = 1;
    }
}

void ccBoss::EntryCmndTarget()
{
    if (!CheckExit() && ccCheckTarget(this)) {
        condition.dead = 0;
        if (m_bBodyHitOnErase) {
            OnBodyHit();
            m_bBodyHitOnErase = 0;
        }
        m_bEraseTarget = 0;
    }
}

#ifdef NON_MATCHING
// Differs in register allocation (this and pc swap), re-extending HP, and
// case-label alignment.
ccChar* ccBoss::SelectTarget(int targetType, float radius)
{
    int pcnum;
    ccChar* pc;

    pc = cmndPcRoot;
    pcnum = 0;
    {
        ccChar* tt;

        for (tt = pc; tt; tt = tt->cmndLink) {
            pcnum++;
        }
    }
    if (pcnum == 1) {
        ccCondition* tcon = &pc->condition;

        if (tcon->dead) {
            targetDirc = dirc[2];
            moveDirc = dirc[2];
            return 0;
        }
    }
    if (targetType == 0) {
        return ccSearchNearPerson(this, 3, 0, radius);
    }
    if (targetType == 1) {
        ccChar* ret;
        float dist0;
        float dist1;

        dist0 = 1.17549435e-38f;
        ret = 0;
        for (; pc; pc = pc->cmndLink) {
            ccCondition* cd = &pc->condition;

            if (!cd->dead) {
                sceVu0FVECTOR tposP;

                sceVu0CopyVector(tposP, pc->posP);
                dist1 = ccGetDist(posP, tposP);
                if (dist0 < dist1) {
                    dist0 = dist1;
                    ret = pc;
                }
            }
        }
        return ret;
    }
    else {
        ccChar* minChar;
        ccChar* maxChar;
        signed short minV;
        signed short maxV;
        ccBattleAbility* tba;
        ccCondition* cd;
        int i;
        ccChar* ret;

        minV = 0x7FFF;
        maxV = -0x8000;
        maxChar = 0;
        minChar = 0;
        for (i = 0; i < pcnum; i++) {
            if (pc->HP <= 0) {
                pc = pc->cmndLink;
                continue;
            }
            tba = &((ccSpcParam*)pc->personality)->real.battleAbility;
            cd = &pc->condition;
            switch (targetType) {
            case 2:
                if (maxV < pc->HP) {
                    maxV = pc->HP;
                    maxChar = pc;
                }
                break;
            case 3:
                if (pc->HP < minV) {
                    minV = pc->HP;
                    minChar = pc;
                }
                break;
            case 4:
                if (maxV < tba->pAtk) {
                    maxV = tba->pAtk;
                    maxChar = pc;
                }
                break;
            case 5:
                if (tba->pAtk < minV) {
                    minV = tba->pAtk;
                    minChar = pc;
                }
                break;
            case 6:
                if (maxV < tba->pDef) {
                    maxV = tba->pDef;
                    maxChar = pc;
                }
                break;
            case 7:
                if (tba->pDef < minV) {
                    minV = tba->pDef;
                    minChar = pc;
                }
                break;
            case 8:
                if (maxV < tba->mAtk) {
                    maxV = tba->mAtk;
                    maxChar = pc;
                }
                break;
            case 9:
                if (tba->mAtk < minV) {
                    minV = tba->mAtk;
                    minChar = pc;
                }
                break;
            case 10:
                if (maxV < tba->mDef) {
                    maxV = tba->mDef;
                    maxChar = pc;
                }
                break;
            case 11:
                if (tba->mDef < minV) {
                    minV = tba->mDef;
                    minChar = pc;
                }
                break;
            case 12:
                if (!cd->curse && !cd->sleep && !cd->confusion && !cd->charm && !cd->poison && !cd->paralysis && !cd->speed) {
                    if (!(cd->speed && cd->speedValue < 1.0f)) {
                        minChar = pc;
                    }
                }
                break;
            case 13: {
                signed short sn;

                sn = 0;
                if (cd->curse) {
                    sn++;
                }
                if (cd->sleep) {
                    sn++;
                }
                if (cd->confusion) {
                    sn++;
                }
                if (cd->charm) {
                    sn++;
                }
                if (cd->poison) {
                    sn++;
                }
                if (cd->paralysis) {
                    sn++;
                }
                if (cd->speed && cd->speedValue < 1.0f) {
                    sn++;
                }
                if (maxV < sn) {
                    maxV = sn;
                    maxChar = pc;
                }
                break;
            }
            case 14: {
                signed short sn;

                sn = 0;
                if (cd->curse) {
                    sn++;
                }
                if (cd->sleep) {
                    sn++;
                }
                if (cd->confusion) {
                    sn++;
                }
                if (cd->charm) {
                    sn++;
                }
                if (cd->poison) {
                    sn++;
                }
                if (cd->paralysis) {
                    sn++;
                }
                if (cd->speed && cd->speedValue < 1.0f) {
                    sn++;
                }
                if (minV < sn) {
                    minV = sn;
                    minChar = pc;
                }
                break;
            }
            }
            pc = pc->cmndLink;
        }
        ret = 0;
        if (minChar) {
            ret = minChar;
        }
        else if (maxChar) {
            ret = maxChar;
        }
        if (ret && radius != 0.0f) {
            sceVu0FVECTOR tposP;
            sceVu0FVECTOR p;

            sceVu0CopyVector(tposP, ret->posP);
            ccTransPosW2P(p, pos);
            if (!(ccGetDist(p, tposP) <= radius)) {
                ret = 0;
            }
        }
        return ret;
    }
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss", SelectTarget__6ccBossFif);
#endif

void ccBoss::InitBossEffect(int n)
{
}

void ccBoss::DrawBossEffect()
{
}

void ccBoss::InitBossCamera(float height, float depth)
{
    sceVu0FVECTOR v;

    ClearVector(v);
    v[2] = height;
    v[1] = depth;
    if (bossCam) {
        delete bossCam;
    }
    bossCam = new ccBossCam(v, &pos);
    bossCamSW = 1;
    if (bossCam) {
        changeCamera(2);
    }
    ccIBossEff::cmn_bossCam = bossCam;
}

void ccBoss::InitCenterPos()
{
    ccDummyPosChunk* dmy;

    dmy = (ccDummyPosChunk*)worldman->eventmap->ccs->GetChunkAdrsF("DMY_center01", 0);
    sceVu0CopyVector(centerPos, dmy->pos);
    centerPos[3] = 1.0f;
    ccTransPosW2P(centerPosP, centerPos);
}

void ccBoss::LockPlayer(int chatExcept)
{
    menuForbid = ccMenu->forbid;
    lockPlayer = 1;
    bReserveForbidMenu = 1;
    bReserveForbidChatExcept = chatExcept;
}

void ccBoss::UnlockPlayer()
{
    lockPlayer = 0;
    bReserveForbidMenu = -1;
}

int ccBoss::BeginStageEffect(int rgba, int t0, int t1, int t2)
{
    if (useStageEff) {
        bStageEffFlag = 1;
        return scStageFade->EntryFlash3(t0, t1, t2, rgba, 0.0f, 0.0f, 512.0f, 384.0f);
    }
    return -1;
}

int ccBoss::CheckStageEffect(int id)
{
    if (id < 0 || id >= 4) {
        return 0;
    }
    return scStageFade->CheckFade(id);
}

void ccBoss::EndStageEffect(int& id, int rgba, int t)
{
    if (useStageEff) {
        if (CheckStageEffect(id)) {
            scStageFade->DeleteFade(id);
            if (t > 0) {
                bStageEffFlag = 0;
                scStageFade->EntryFlash(t, rgba, 0.0f, 0.0f, 512.0f, 384.0f);
            }
            id = -1;
        }
    }
}

#ifdef NON_MATCHING
// Differs only in SetFrame's float constant order.
void ccBoss::InitStageEffect()
{
    stageLayer = new ccLayer;
    scStageFade = new ccScFade;
    stageLayer->Init(2, sysLayer.view);
    SetFrameOf(0.0f, 0.0f, 512.0f, 384.0f, 256.0f, 192.0f, 1.0f, 1.0f, stageLayer);
    scStageFade->Init();
    scStageFade->layer = stageLayer;
    useStageEff = 1;
    bStageEffFlag = 0;
    stageSW = 1;
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss", InitStageEffect__6ccBossFv);
#endif

void ccBoss::DrawStageEffect()
{
    if (useStageEff) {
        scStageFade->SendPacket();
    }
}

void ccBoss::CalcTargetInfo()
{
    if (ccCheckTarget(targetChar)) {
        sceVu0CopyVector(targetPosP, targetChar->posP);
        sceVu0CopyVector(targetPos, targetChar->pos);
        targetDirc = ccGetDirc(posP, targetPosP);
        targetDist = ccGetDist(posP, targetPosP);
    }
}

void ccBoss::CalcEffectCameraPos(float* tpos, float d, float* p)
{
    sceVu0FVECTOR tposP;
    sceVu0FMATRIX mat;
    sceVu0FVECTOR offset;
    float tdirc;

    ccTransPosW2P(tposP, tpos);
    tdirc = ccGetDirc(tposP, centerPosP);
    ClearVector(offset);
    offset[0] = d;
    sceVu0UnitMatrix(mat);
    sceVu0RotMatrixZ(mat, mat, -1.5707964f);
    sceVu0RotMatrixZ(mat, mat, tdirc);
    sceVu0ApplyMatrix(offset, mat, offset);
    sceVu0AddVector(p, tposP, offset);
    ccTransPosP2W(p, p);
}

void ccBoss::OffBossCamera()
{
    sceVu0FVECTOR cp;
    sceVu0FVECTOR cv;
    sceVu0FVECTOR cr;

    if (bossCamSW) {
        if (bossCam) {
            cameraGetPos(cp, 2);
            cameraGetView(cv, 2);
            cameraGetRot(cr, 2);
            cameraSetPos(cp, 1);
            cameraSetView(cv, 1);
            cameraSetRot(cr, 1);
        }
        changeCamera(1);
    }
    bossCamSW = 0;
}

ccIBossEff* ccBoss::BeginDeadEffect(float dist, float height)
{
    sceVu0FVECTOR offset;
    sceVu0FVECTOR cp;
    sceVu0FMATRIX mat;
    signed short bossID;

    ClearVector(offset);
    sceVu0UnitMatrix(mat);
    offset[0] = dist;
    offset[2] = height;
    sceVu0RotMatrixZ(mat, mat, dirc[2]);
    sceVu0RotMatrixZ(mat, mat, -1.5707964f);
    sceVu0ApplyMatrix(offset, mat, offset);
    sceVu0AddVector(cp, posP, offset);
    ccTransPosP2W(cp, cp);
    OffBossCamera();
    changeCamera(3);
    cameraSetPos(cp, 3);
    cameraSetView(pos, camID);
    LockPlayer(0);
    bossID = base->id;
    if (bossID < 7 || bossID > 9) {
        ccSqFade(0, 0, 30, 3);
    }
    return ccGetBossEffAdrs(ccBossEffDeadCreate(pos, pos, 0));
}

static void bossAffectFunc(ccChar* ch)
{
    ((ccBoss*)ch)->Affect();
}

ccSkillParam* ccGetBossSkillParam(int skillID)
{
    return &BossSkillTbl[skillID];
}

inline ccChar* MemberOf(int i)
{
    return ccPartyManager.memberChar[i];
}

inline float DistXY(float* v, ccCharBaseParam* b)
{
    return sqrtf(sceVu0InnerProduct(v, v)) - b->width;
}

static int _ccBossSkillDamage(ccBoss* attacker, ccChar* target, ccSkillParam* skillParam)
{
    struct S {
        float dist;
        sceVu0FVECTOR pos0;
        sceVu0FVECTOR pos1;
    };
    S* s;
    ccChar* cmnd;
    int rType;
    int result;
    int halfDmgFlag;
    float range;
    signed short damage;

    s = (S*)ccSpadAlloc(sizeof(S));
    result = 0;
    if (!ccCheckTarget(attacker) || attacker->condition.dead) {
        ccSys->spadAdrs = (unsigned int)s;
        return 0;
    }
    rType = skillParam->type;
    halfDmgFlag = rType & 0x8000;
    range = skillParam->targetRange;
    if (range >= 0.0f) {
        if (!ccCheckTarget(target) || target->condition.dead) {
            ccSys->spadAdrs = (unsigned int)s;
            return 0;
        }
    }
    if (range > 0.0f) {
        int i;

        sceVu0CopyVector(s->pos0, target->posP);
        for (i = 0; i < 3; i++) {
            cmnd = MemberOf(i);
            if (ccCheckTarget(cmnd) && !cmnd->condition.dead) {
                sceVu0CopyVector(s->pos1, cmnd->posP);
                sceVu0SubVector(s->pos1, s->pos1, s->pos0);
                s->pos1[2] = 0.0f;
                s->pos1[3] = 1.0f;
                s->dist = DistXY(s->pos1, cmnd->base);
                if (s->dist <= range) {
                    damage = CalcBattleDamage__6ccCharFP6ccCharP12ccSkillParamfi(attacker, cmnd, skillParam, 1.0f, -1);
                    if (halfDmgFlag && target != cmnd) {
                        damage *= 0.5f;
                    }
                    cmnd->EntryAffect(attacker, 1, damage, 0, 0);
                    result++;
                }
            }
        }
    }
    else if (range < 0.0f) {
        int i;

        for (i = 0; i < 3; i++) {
            cmnd = MemberOf(i);
            if (ccCheckTarget(cmnd) && !cmnd->condition.dead) {
                damage = CalcBattleDamage__6ccCharFP6ccCharP12ccSkillParamfi(attacker, cmnd, skillParam, 1.0f, -1);
                cmnd->EntryAffect(attacker, 1, damage, 0, 0);
                result++;
            }
        }
    }
    else {
        damage = CalcBattleDamage__6ccCharFP6ccCharP12ccSkillParamfi(attacker, target, skillParam, 1.0f, -1);
        target->EntryAffect(attacker, 1, damage, 0, 0);
        result = 1;
    }
    ccSys->spadAdrs = (unsigned int)s;
    return result;
}

static int _ccBossSkillDamage(ccBoss* attacker, float* tPos, ccSkillParam* skillParam);
#ifdef NON_MATCHING
// Differs only in loading range before testing rType & 0x2000.
static int _ccBossSkillDamage(ccBoss* attacker, float* tPos, ccSkillParam* skillParam)
{
    struct S {
        float dist;
        sceVu0FVECTOR pos0;
        sceVu0FVECTOR pos1;
    };
    S* s;
    ccChar* cmnd;
    int rType;
    int result;
    int halfDmgFlag;
    float range;
    signed short damage;

    s = (S*)ccSpadAlloc(sizeof(S));
    result = 0;
    if (!ccCheckTarget(attacker)) {
        ccSys->spadAdrs = (unsigned int)s;
        return 0;
    }
    rType = skillParam->type;
    halfDmgFlag = rType & 0x8000;
    range = skillParam->targetRange;
    if (rType & 0x2000) {
        sceVu0CopyVector(s->pos0, attacker->posP);
    }
    else {
        ccTransPosW2P(s->pos0, tPos);
    }
    if (range > 0.0f) {
        int i;

        for (i = 0; i < 3; i++) {
            cmnd = MemberOf(i);
            if (ccCheckTarget(cmnd) && !cmnd->condition.dead) {
                sceVu0CopyVector(s->pos1, cmnd->posP);
                sceVu0SubVector(s->pos1, s->pos1, s->pos0);
                s->pos1[2] = 0.0f;
                s->pos1[3] = 1.0f;
                s->dist = DistXY(s->pos1, cmnd->base);
                if (s->dist <= range) {
                    damage = CalcBattleDamage__6ccCharFP6ccCharP12ccSkillParamfi(attacker, cmnd, skillParam, 1.0f, -1);
                    if (halfDmgFlag) {
                        damage *= 0.5f;
                    }
                    cmnd->EntryAffect(attacker, 1, damage, 0, 0);
                    result++;
                }
            }
        }
    }
    else if (range < 0.0f) {
        int i;

        for (i = 0; i < 3; i++) {
            cmnd = MemberOf(i);
            if (ccCheckTarget(cmnd) && !cmnd->condition.dead) {
                damage = CalcBattleDamage__6ccCharFP6ccCharP12ccSkillParamfi(attacker, cmnd, skillParam, 1.0f, -1);
                cmnd->EntryAffect(attacker, 1, damage, 0, 0);
                result++;
            }
        }
    }
    else {
        result = 0;
    }
    ccSys->spadAdrs = (unsigned int)s;
    return result;
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/boss", _ccBossSkillDamage__FP6ccBossPfP12ccSkillParam);
#endif

// The name is ours.
inline int IsEraseTarget(ccBoss* b)
{
    return b->m_bEraseTarget;
}

int ccBossSkillDamage(ccBoss* attacker, float* tPos, ccSkillParam* skillParam)
{
    int result;
    int bEraseCmnd;

    bEraseCmnd = IsEraseTarget(attacker);
    attacker->EntryCmndTarget();
    result = _ccBossSkillDamage(attacker, tPos, skillParam);
    if (bEraseCmnd) {
        attacker->EraseCmndTarget();
    }
    return result;
}

// Inlined into the skill-ID overload below and never emitted.
static inline int ccBossSkillDamage(ccBoss* attacker, ccChar* target, ccSkillParam* skillParam)
{
    int result;
    int bEraseCmnd;

    bEraseCmnd = IsEraseTarget(attacker);
    attacker->EntryCmndTarget();
    result = _ccBossSkillDamage(attacker, target, skillParam);
    if (bEraseCmnd) {
        attacker->EraseCmndTarget();
    }
    return result;
}

int ccBossSkillDamage(ccBoss* attacker, ccChar* target, int skillID)
{
    return ccBossSkillDamage(attacker, target, ccGetBossSkillParam(skillID));
}

int ccBossSkillDamage(ccBoss* attacker, float* tPos, int skillID)
{
    return ccBossSkillDamage(attacker, tPos, ccGetBossSkillParam(skillID));
}
