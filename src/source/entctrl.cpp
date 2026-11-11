#define ENTCTRL_IMPL
#define CCSTREAM_CHECK_ADRS
#define CCCLUMP_CHANGE_CLUT
#define CCENEMY_CLEAR_CONDITION
#define CCSAVEDATA_EVENT_ENTRY
#include "math.h"
#include "stdlib.h"
#include "string.h"
#include "include_asm.h"
#include "source/calc.h"
#include "source/ccSaveData.h"
#include "source/effect.h"
#include "source/enemy.h"
#include "source/entctrl.h"
#include "source/enetable.h"
#include "source/gamectrl.h"
#include "source/hit.h"
#include "source/mother.h"
#include "source/player.h"
#include "source/sndlib.h"
#include "source/world_man.h"
#include "system/libcc3d.h"
#include "system/libcc3d_clump.h"
#include "system/libccs.h"
#include "system/syslayer.h"
#include "system/libccs2.h"
#include "system/system.h"
#include "system/thread.h"

class ccDispDrainEnemy {
public:
    /* 0x00 */ int eflag;
    /* 0x04 */ ccClump* cmp1;
    /* 0x08 */ ccClump* cmp2;
    /* 0x0C */ ccClump* cmpd;
    /* 0x10 */ ccAnm* anm1;
    /* 0x14 */ ccAnm* anm2;
    /* 0x18 */ ccAnm* anmd;
}; /* size 0x1C */

class ccEnemyList {
public:
    /* 0x00 */ int* list;
    /* 0x04 */ int num;
}; /* size 0x8 */

class ccEntryList {
public:
    /* 0x00 */ int flag;
    /* 0x04 */ int enNum;
    /* 0x08 */ ccEntryObj* enHead;
    /* 0x0C */ ccEntryObj* enFoot;
    /* 0x10 */ int mcNum;
    /* 0x14 */ ccEntryObj* mcHead;
    /* 0x18 */ ccEntryObj* mcFoot;
    /* 0x1C */ int gimNum;
    /* 0x20 */ ccEntryObj* gimHead;
    /* 0x24 */ ccEntryObj* gimFoot;
    /* 0x28 */ int npcNum;
    /* 0x2C */ ccEntryObj* npcHead;
    /* 0x30 */ ccEntryObj* npcFoot;
}; /* size 0x34 */

extern ccEntryList g_entryList;
extern ccEnemyList ccEnemyListInfo[5][7];
int ccRegisterEnemyRange = -1;
extern int ccRegisterEnemyTbl[8];
int ccRegisterEnemyNum = -1;
extern int ccRegisterDrainTbl[16];
int ccRegisterDrainNum = -1;
extern int ccRegisterGimmickTbl[45];
int ccRegisterGimmickNum = -1;
extern int ccRegisterNpcTbl[16];
int ccRegisterNpcNum = -1;

void ccInitRegisterEnemy();
void ccInitRegisterGimmick();
void ccInitRegisterNpc();

int ccCheckActiveEnemy()
{
    ccEntryObj* lobj;
    int active;
    int i;

    active = 0;
    lobj = g_entCtrl->enHead;
    for (i = 0; i < g_entCtrl->enNum; i++) {
        if (lobj->objFlag == 1 && !lobj->freezeFlag) {
            active++;
        }
        lobj = lobj->next;
    }
    return active;
}

unsigned char ccCheckActiveObject()
{
    ccEntryObj* lobj;
    int i;

    lobj = g_entCtrl->enHead;
    for (i = 0; i < g_entCtrl->enNum; i++) {
        if (lobj->objFlag) {
            return 0;
        }
        lobj = lobj->next;
    }
    lobj = g_entCtrl->mcHead;
    for (i = 0; i < g_entCtrl->mcNum; i++) {
        if (lobj->objFlag) {
            return 0;
        }
        lobj = lobj->next;
    }
    return 1;
}

unsigned char ccCheckActiveObject(int floor, int block)
{
    ccEntryObj* lobj;
    int i;

    lobj = g_entCtrl->enHead;
    for (i = 0; i < g_entCtrl->enNum; i++) {
        if (lobj->entParam.floor == floor && lobj->entParam.block == block) {
            return 0;
        }
        lobj = lobj->next;
    }
    lobj = g_entCtrl->mcHead;
    for (i = 0; i < g_entCtrl->mcNum; i++) {
        if (lobj->entParam.floor == floor && lobj->entParam.block == block) {
            return 0;
        }
        lobj = lobj->next;
    }
    return 1;
}

unsigned char ccCheckFountain()
{
    ccEntryObj* lobj;
    int i;

    lobj = g_entCtrl->gimHead;
    for (i = 0; i < g_entCtrl->gimNum; i++) {
        if (lobj->entParam.id == 20) {
            return 1;
        }
        lobj = lobj->next;
    }
    return 0;
}

int ccCheckObjectSize(ccChar* tptr)
{
    int esize;
    ccEntry* entT;
    ccEntryParam* ep;
    ccEntryObj* tobj;

    tobj = (ccEntryObj*)tptr;
    ep = &tobj->entParam;
    switch (ep->type) {
    case 0:
        entT = &enemyTbl[ep->id].entry;
        esize = entT->esize;
        break;
    case 1:
        entT = &gimmickTbl[ep->id].entry;
        esize = entT->esize;
        break;
    case 2:
        entT = &npcTbl[ep->id].entry;
        esize = entT->esize;
        break;
    }
    return esize;
}

void ccEntryParamClear(ccEntryParam* p)
{
    memset(p, -1, sizeof(ccEntryParam));
    p->type = 0;
    p->id = 0;
    sceVu0CopyVector(p->pos, FZeroPosition);
    sceVu0CopyVector(p->dirc, FZeroPosition);
}

void ccEntryParamCopy(ccEntryParam* dst, ccEntryParam* src)
{
    memcpy(dst, src, sizeof(ccEntryParam));
}

int ccCheckMiddleBoss(int lid)
{
    ccCharBaseParam* bp;

    bp = &enemyTbl[lid].param.base;
    if (bp->type == 0x40) {
        return bp->gold;
    }
    return -1;
}

void ccGetEnemyRace(int id, int* race, int* raceId)
{
    int old;
    int total;
    int i;

    total = 0;
    for (i = 0; i < 22; i++) {
        old = total;
        total += ccEntryRaceTbl[i].raceNum;
        if (id < total) {
            *race = i;
            *raceId = id - old;
            return;
        }
    }
}

unsigned char ccCheckDrainEnemy(int id)
{
    int raceId;
    int race;

    ccGetEnemyRace(id, &race, &raceId);
    if (raceId == 0) {
        return 1;
    }
    return 0;
}

int ccGetDrainId(int id)
{
    int drainId;
    int race;
    int raceId;
    int i;

    drainId = ccCheckMiddleBoss(id);
    if (drainId < 0) {
        ccGetEnemyRace(id, &race, &raceId);
        drainId = 0;
        for (i = 0; i < race; i++) {
            drainId += ccEntryRaceTbl[i].raceNum;
        }
        switch (id) {
        case 0xCB:
        case 0xCC:
        case 0xCD:
        case 0xCE:
            drainId = 0xCB;
            break;
        }
    }
    return drainId;
}

void ccClearConditionAllEnemy()
{
    ccEnemy* lene;
    int i;

    lene = (ccEnemy*)g_entCtrl->enHead;
    for (i = 0; i < g_entCtrl->enNum; i++) {
        if (lene->objFlag == 1 && !lene->freezeFlag) {
            lene->clearConditionEnemy();
        }
        lene = (ccEnemy*)lene->next;
    }
}

void ccGetNameBossAnm(char* sp, char* dp)
{
    char* cp;
    char cname[30];

    strcpy(cname, sp);
    cp = cname;
    cp[7] = 'x';
    strcpy(dp, cp);
}

unsigned char ccCheckNameExtObject(const char* name)
{
    char* cp;
    char cname[30];

    strcpy(cname, name);
    cp = strchr(cname, '_');
    if (cp) {
        while (*cp) {
            *cp++ = 0;
        }
    }
    if (strcmp(cname, "EXT") == 0) {
        return 1;
    }
    return 0;
}

void ccEntryChangeCLUT(ccEntry* ent, ccClump* clump)
{
    ccStream* ccsc;
    ccClutChunk* clut;
    char* cp;
    ccMaterialChunk* mater;

    ccsc = ent->ccsc;
    cp = ent->clut;
    if (*cp) {
        mater = (ccMaterialChunk*)ccsc->GetChunkAdrsF("MAT_clut", 0);
        clut = (ccClutChunk*)ccsc->GetChunkAdrsF(cp, 0);
        clump->Duplicate(0x2000);
        clump->ChangeClut(clut, mater);
    }
}

void ccInitRegisterAll()
{
    ccInitRegisterEnemy();
    ccInitRegisterGimmick();
    ccInitRegisterNpc();
}

void ccInitRegisterEnemy()
{
    ccEntry* ent;
    int i;
    int race;
    int raceId;

    for (i = 0; i < 0x12F; i++) {
        ent = &enemyTbl[i].entry;
        ccGetEnemyRace(i, &race, &raceId);
        ent->func = ccEntryRaceTbl[race].func;
    }
    for (i = 0; i < 0x12F; i++) {
        ent = &enemyTbl[i].entry;
        ent->exist = 0;
    }
    for (i = 0; i < 8; i++) {
        ccRegisterEnemyTbl[i] = -1;
    }
    for (i = 0; i < 16; i++) {
        ccRegisterDrainTbl[i] = -1;
    }
    ccRegisterEnemyRange = 3;
    ccRegisterEnemyNum = 0;
    ccRegisterDrainNum = 0;
}

// Inferred helper; the name is ours. Marks an enemy table entry as present.
static inline void ccSetEntryExist(int id)
{
    ccEntry* ent;

    ent = &enemyTbl[id].entry;
    ent->exist = 1;
}

// Inferred helper; retail expands it at both drain registrations.
inline void ccRegisterDrain(int did)
{
    int i;

    ccSetEntryExist(did);
    for (i = 0; i < ccRegisterDrainNum; i++) {
        if (did == ccRegisterDrainTbl[i]) {
            return;
        }
    }
    ccRegisterDrainTbl[ccRegisterDrainNum++] = did;
}

#pragma push
#pragma inline_depth(4)
void ccRegisterEnemyOne(int lid)
{
    int mid;
    int did;

    ccSetEntryExist(lid);
    ccRegisterEnemyTbl[ccRegisterEnemyNum++] = lid;
    mid = ccCheckMiddleBoss(lid);
    if (mid >= 0) {
        mid = ccGetDrainId(lid);
        ccRegisterDrain(mid);
        did = ccGetDrainId(mid);
    }
    else {
        did = ccGetDrainId(lid);
    }
    ccRegisterDrain(did);
}
#pragma pop

#pragma push
#pragma inline_depth(4)
void ccRegisterEnemyList(int lsv, int ltp, int lrk)
{
    int i;
    int lid;
    int* registerTable;
    ccEnemyList* eneList;
    int* eneListP;
    int eneListEnd;

    eneList = &ccEnemyListInfo[lsv][ltp];
    eneListP = eneList->list;
    registerTable = &eneListP[lrk];
    for (i = 0; i < ccRegisterEnemyRange; i++) {
        lid = *registerTable;
        ccRegisterEnemyOne(lid);
        registerTable++;
        eneListEnd = eneList->num;
        if (++lrk == eneListEnd) {
            lrk--;
            registerTable--;
        }
    }
}
#pragma pop
int ccAnalyzeEnemyList(int lsv, int ltp, int lrk)
{
    int i;
    ccCharBaseParam* bParam;
    int ret;
    int eneLevel[3];
    int eneListEnd;
    int* eneListP;
    int* registerTable;
    ccEnemyList* eneList;
    int lid;

    eneList = &ccEnemyListInfo[lsv][ltp];
    eneListP = eneList->list;
    registerTable = &eneListP[lrk];
    for (i = 0; i < 3; i++) {
        lid = *registerTable;
        bParam = &enemyTbl[lid].param.base;
        eneLevel[i] = bParam->level;
        registerTable++;
        eneListEnd = eneList->num;
        if (++lrk == eneListEnd) {
            lrk--;
            registerTable--;
        }
    }
    for (i = 0, ret = 0; i < 3; i++) {
        if (ret < eneLevel[i]) {
            ret = eneLevel[i];
        }
    }
    return ret;
}
void ccInitRegisterGimmick()
{
    int i;
    ccEntry* ent;

    for (i = 0; i < 45; i++) {
        ent = &gimmickTbl[i].entry;
        ent->exist = 0;
    }
    for (i = 0; i < 45; i++) {
        ccRegisterGimmickTbl[i] = -1;
    }
    ccRegisterGimmickNum = 0;
}

void ccRegisterGimmick(int lid)
{
    int i;
    ccEntry* ent;

    ent = &gimmickTbl[lid].entry;
    ent->exist = 1;
    for (i = 0; i < ccRegisterGimmickNum; i++) {
        if (lid == ccRegisterGimmickTbl[i]) {
            return;
        }
    }
    ccRegisterGimmickTbl[ccRegisterGimmickNum++] = lid;
}

void ccInitRegisterNpc()
{
    int i;
    ccEntry* ent;

    for (i = 0; i < 175; i++) {
        ent = &npcTbl[i].entry;
        ent->exist = 0;
    }
    for (i = 0; i < 16; i++) {
        ccRegisterNpcTbl[i] = -1;
    }
    ccRegisterNpcNum = 0;
}

void ccRegisterNpc(int lid)
{
    int i;
    ccEntry* ent;

    ent = &npcTbl[lid].entry;
    ent->exist = 1;
    for (i = 0; i < ccRegisterNpcNum; i++) {
        if (lid == ccRegisterNpcTbl[i]) {
            return;
        }
    }
    ccRegisterNpcTbl[ccRegisterNpcNum++] = lid;
}

void ccAddRtpcWeapon(int id);

class ccEntryClutName {
public:
    char name[30];
};

// A middle boss's stream name is its base name with 'X' as the fourth letter. Retail records no locals for these
// conversions, so they are inline functions; the reference parameters keep each argument evaluated at its use.
static inline void ccGetNameBossCCS(char*& sp, char*& dp)
{
    char* np;
    char* cp;
    char cname[30];

    np = cname;
    strcpy(np, sp);
    cp = cname;
    cp[3] = 'X';
    strcpy(dp, cp);
}

// A stream's lookup name is its lowercase file name without the extension.
static inline void ccGetNameCCS(char*& sp, char* dp)
{
    char* cp;
    char* np;
    char cname[30];

    np = cname;
    strcpy(np, sp);
    cp = strchr(cname, '.');
    if (cp) {
        while (*cp) {
            *cp++ = 0;
        }
    }
    strlwr(cname);
    strcpy(dp, cname);
}

void ccAddRequestFileListEntry()
{
    ccEntry* ent;
    int i;
    int bid;
    ccEntry* entB;

    for (i = 0; i < 0x12F; i++) {
        ent = &enemyTbl[i].entry;
        if (ent->exist) {
            ccFileList bossFileList = { 13, "EUGX.CCS" };

            bid = ccCheckMiddleBoss(i);
            if (bid >= 0) {
                entB = &enemyTbl[bid].entry;
                ent->anm = entB->anm;
                // FAKEMATCH: retail copies the CLUT name as a 30-byte aggregate, not through memcpy.
                *(ccEntryClutName*)ent->clut = *(ccEntryClutName*)entB->clut;
                ent->fileList = entB->fileList;
            }
            ccAddFileListOne(&ent->fileList);
            if (bid >= 0) {
                bossFileList.category = ent->fileList.category;
                ccGetNameBossCCS(ent->fileList.name, bossFileList.name);
                bossFileList.category = ent->fileList.category;
                ccAddFileListOne(&bossFileList);
            }
        }
    }
    for (i = 0; i < 0x2D; i++) {
        ent = &gimmickTbl[i].entry;
        if (ent->exist) {
            ccAddFileListOne(&ent->fileList);
        }
    }
    for (i = 0; i < 0xAF; i++) {
        ent = &npcTbl[i].entry;
        if (ent->exist) {
            ccAddFileListOne(&ent->fileList);
            ccAddRtpcWeapon(i);
        }
    }
}
ccEntryObj::ccEntryObj()
{
    objFlag = 0;
    initFlag = 0;
    freezeFlag = 0;
    affectFlag = 0;
    dispSW = 1;
    destFlag = 0;
    cmndFlag = 0;
    ccs2Flag = 0;
    alpha = 0x80;
    fadeFlag = 0;
    fadeCnt = 0;
    grotDeg = 0;
    grotSpd = 0;
    anmTbl = 0;
    ccsc2 = 0;
    clump2 = 0;
    anm2 = 0;
    destFunc = 0;
}
ccEntryObj::~ccEntryObj()
{
    if (destFunc != 0) {
        destFunc(this);
    }
    if (ccs2Flag) {
        if (anm2 != 0) {
            delete anm2;
        }
        if (clump2 != 0) {
            delete clump2;
        }
    }
    if (anm != 0) {
        delete anm;
    }
    if (clump != 0) {
        delete clump;
    }
}
void ccEntryObj::routine()
{
    class S {
    public:
        /* 0x00 */ float pos[4];
        /* 0x10 */ float rad;
    };
    float ltr;
    S* s;
    float trad;
    float grad[4];

    if (grotSpd != 0) {
        sceVu0CopyVector(grad, dirc);
        trad = DEG2RAD(grotDeg);
        ccSetDirc(&grad[2], trad, grotSpd);
        sceVu0CopyVector(dirc, grad);
        if (fabs(grad[2] - trad) < 0.003f) {
            grotSpd = 0;
        }
    }
    s = (S*)ccSpadAlloc(sizeof(S));
    ccTransPosW2P(s->pos, pos);
    s->pos[0] *= -1.0f;
    s->pos[1] *= -1.0f;
    s->pos[2] = 0.0f;
    s->pos[3] = 1.0f;
    plDist = sqrtf(sceVu0InnerProduct(s->pos, s->pos));
    s->rad = 1.5707964f + atan2f(s->pos[1], s->pos[0]);
    if (s->rad > 3.1415927f) {
        s->rad -= 6.2831855f;
    }
    if (s->rad < -3.1415927f) {
        s->rad += 6.2831855f;
    }
    plDirc = s->rad;
    ccSys->spadAdrs = (unsigned int)s;
    if (plDist > 7000.0f) {
        dispSW = 0;
    }
    else {
        dispSW = 1;
    }
    if (plDist > 10000.0f) {
        freezeFlag = 1;
        if (entParam.entRoot != -1 && entParam.entRoot != 0) {
            deleteCmnd(1);
        }
        else {
            deleteCmnd(0);
        }
    }
    else {
        freezeFlag = 0;
        if (!cmndFlag) {
            ccEntryCmnd(this);
        }
    }
    switch (fadeFlag) {
    case 0:
        break;
    case 1:
        ltr = setTransparency;
        ltr += 1.0f / fadeCnt;
        if (ltr > 1.0f) {
            ltr = 1.0f;
            fadeFlag = 0;
        }
        transparency = ltr;
        setTransparency = ltr;
        break;
    case 2:
        ltr = setTransparency;
        ltr -= 1.0f / fadeCnt;
        if (ltr < 0.0f) {
            ltr = 0.0f;
            fadeFlag = 0;
        }
        transparency = ltr;
        setTransparency = ltr;
        break;
    }
}
void ccEntryObj::deleteCmnd(int flg)
{
    if (!cmndFlag) {
        ccDeleteCmnd(this);
        cmndFlag = flg != 0;
    }
}
void ccEntryCtrl::initEntryCCS()
{
    ccEntry* ent;
    int i;
    // FAKEMATCH: the alignment lays both name buffers out with the small objects, above the inlined buffers as retail does.
    char ccsName[30] __attribute__((aligned(8)));

    for (i = 0; i < 0x12F; i++) {
        ent = &enemyTbl[i].entry;
        if (ent->exist) {
            int ctype;

            ccGetNameCCS(ent->fileList.name, ccsName);
            ent->ccsc = ccStream::GetCCSAdrs(ccsName);
            ccFileList bossFileList = { 13, "EUGX.CCS" };
            ctype = enemyTbl[i].param.base.type;
            if (ctype == 0x40) {
                // FAKEMATCH: aligned like the outer buffer for retail's frame layout.
                char ccsName[30] __attribute__((aligned(8)));

                bossFileList.category = ent->fileList.category;
                ccGetNameBossCCS(ent->fileList.name, bossFileList.name);
                bossFileList.category = ent->fileList.category;
                ccGetNameCCS(bossFileList.name, ccsName);
                ent->ccsc2 = ccStream::GetCCSAdrs(ccsName);
            }
        }
    }
    for (i = 0; i < 0x2D; i++) {
        ent = &gimmickTbl[i].entry;
        if (ent->exist) {
            ccGetNameCCS(ent->fileList.name, ccsName);
            ent->ccsc = ccStream::GetCCSAdrs(ccsName);
        }
    }
    for (i = 0; i < 0xAF; i++) {
        ent = &npcTbl[i].entry;
        if (ent->exist) {
            ccGetNameCCS(ent->fileList.name, ccsName);
            ent->ccsc = ccStream::GetCCSAdrs(ccsName);
        }
    }
}
void ccEntryCtrl::deleteEventEntry(ccEntryParam* ep)
{
    switch (ep->entRoot) {
    case 0:
        if (ep->param[0] != -1) {
            saveData->ClearEventEntry(ep->param[0]);
        }
        break;
    }
}
void ccEntryCtrl::entryEnemyObject(ccEntryObj* obj)
{
    ccEntryParam ep;
    int lid;

    if (obj->entParam.param[2] != 0 && (ccRand() & 3) == 0) {
        switch (ccRand() & 1) {
        case 0:
            lid = 0;
            break;
        case 1:
            lid = 1;
            break;
        }
        ccEntryParamCopy(&ep, &obj->entParam);
        sceVu0CopyVector(ep.pos, obj->pos);
        sceVu0CopyVector(ep.dirc, obj->dirc);
        ep.type = 1;
        ep.id = lid;
        ep.entRoot = 1;
        ep.land = -1;
        ep.param[3] = -1;
        ep.param[2] = -1;
        ep.param[1] = -1;
        ep.param[0] = -1;
        entryObject(&ep);
        effRemoveTrap(ep.pos, 0x67, 0x79);
        ccSeOn3D(0xD7, ep.pos);
    }
}
// Inferred helper; both random entries expand it inline.
inline int ccRandomRegisterEnemy()
{
    int r;

    r = ccRand() % ccRegisterEnemyNum;
    if (r < 0) {
        r = -r;
    }
    return ccRegisterEnemyTbl[r];
}

void ccEntryCtrl::entryCircleObject(ccEntryObj* obj)
{
    ccEntryParam ep;
    int ltype;
    int lid;
    int lnum;

    ltype = obj->entParam.param[1];
    if (ltype == -1) {
        if ((ccRand() & 7) == 3) {
            ltype = 1;
        }
        else {
            ltype = 0;
        }
    }
    lid = obj->entParam.param[2];
    if (lid == -1) {
        switch (ltype) {
        case 1:
            switch (ccRand() & 1) {
            case 0:
                lid = 0;
                break;
            case 1:
            default:
                lid = 1;
                break;
            }
            break;
        case 0:
            lid = ccRandomRegisterEnemy();
            break;
        }
    }
    ccEntryParamCopy(&ep, &obj->entParam);
    ep.type = ltype;
    ep.id = lid;
    ep.entRoot = 2;
    ep.land = -1;
    ClearVector(ep.dirc);
    ep.dirc[2] = obj->plDirc;
    ep.param[3] = -1;
    ep.param[2] = -1;
    ep.param[1] = -1;
    ep.param[0] = -1;
    if (obj->entParam.entRoot == 0 && ep.type == 0) {
        ep.param[2] = 0;
        ep.entRoot = 0;
    }
    lnum = obj->entParam.param[3];
    if (lnum == -1) {
        entryObject(&ep);
    }
    else {
        entryObject(&ep, lnum);
    }
}
// Inferred helper; retail expands this event-entry test inline.
inline int ccCheckEntryEvent(ccEntryParam* ep)
{
    unsigned char ret;

    ret = 1;
    switch (ep->entRoot) {
    case 0:
        if (ep->param[0] != -1 && !saveData->CheckEventEntry(ep->param[0])) {
            ret = 0;
        }
        break;
    }
    return ret;
}

unsigned char ccEntryCtrl::entryObjectCheck(ccEntryParam* ep, ccEntryObj* ret)
{
    switch (ep->type) {
    case 1:
        switch (ep->id) {
        case 15:
            entryMagicCircle(ep);
            return 1;
        case 20:
            if (saveData->CheckFountain(worldman->wordparam->ID)) {
                return 1;
            }
            break;
        case 0x26:
        case 0x27:
        case 0x28:
        case 0x29:
        case 0x2A:
        case 0x2B:
        case 0x2C:
            if (!ccCheckEntryEvent(ep)) {
                ep->param[2] = 0;
            }
            break;
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
            if (!ccCheckEntryEvent(ep)) {
                ep->param[1] = -1;
            }
            break;
        case 6:
            if (!ccCheckEntryEvent(ep)) {
                return 1;
            }
            break;
        }
        break;
    case 0:
        if (ep->id == -1) {
            ep->id = ccRandomRegisterEnemy();
        }
        break;
    case 2:
        break;
    }
    return 0;
}
ccEntryObj* ccEntryCtrl::entryObject(ccEntryParam* ep, int objNum)
{
    ccEntryObj* ret;
    float lpos[4];
    float ldirc[4];
    int i;
    float czd;
    float ezd;
    float rzd;
    float epos[4];
    float lmat[4][4];
    ccEntry* entT;
    int lid;

    ret = 0;
    if (entryObjectCheck(ep, ret)) {
        return ret;
    }
    if (objNum == 1) {
        if (ep->land == -1) {
            sceVu0CopyVector(lpos, ep->pos);
            lpos[2] = ccLandHitCheck(lpos, 0x20000002);
            sceVu0CopyVector(ep->pos, lpos);
        }
        switch (ep->type) {
        case 0:
            ep->param[3] = 0;
            ret = entryEnemy(ep);
            break;
        case 1:
            ret = entryGimmick(ep);
            break;
        case 2:
            ret = entryNpc(ep);
            break;
        }
    }
    else {
        sceVu0CopyVector(epos, ep->pos);
        ezd = ep->dirc[2];
        czd = DEG2RAD(RAD2DEG(6.2831855f / objNum));
        ezd = DEG2RAD(RAD2DEG(ezd) - 0x4000);
        for (i = 0; i < objNum; i++) {
            sceVu0UnitMatrix(lmat);
            rzd = ezd + czd * i + czd / 2.0f;
            if (rzd > 3.1415927f) {
                rzd -= 6.2831855f;
            }
            if (rzd < -3.1415927f) {
                rzd += 6.2831855f;
            }
            sceVu0RotMatrixZ(lmat, lmat, rzd);
            ClearVector(lpos);
            lpos[0] = 300.0f;
            sceVu0ApplyMatrix(lpos, lmat, lpos);
            sceVu0AddVector(lpos, lpos, epos);
            if (ep->land == -1) {
                lpos[2] = ccLandHitCheck(lpos, 0x20000002);
            }
            ClearVector(ldirc);
            ldirc[2] = DEG2RAD(RAD2DEG(rzd) + 0x4000);
            sceVu0CopyVector(ep->pos, lpos);
            sceVu0CopyVector(ep->dirc, ldirc);
            switch (ep->type) {
            case 0:
                ep->param[3] = i;
                ret = entryEnemy(ep);
                if (ep->entRoot != 0 && ep->entRoot != 3) {
                    lid = ccRandomRegisterEnemy();
                    entT = &enemyTbl[lid].entry;
                    switch (entT->esize) {
                    case 4:
                    case 3:
                        ep->id = lid;
                        break;
                    case 1:
                        break;
                    }
                }
                break;
            case 1:
                ret = entryGimmick(ep);
                break;
            case 2:
                ret = entryNpc(ep);
                break;
            }
        }
    }
    return ret;
}
ccEntryObj* ccEntryCtrl::entryObject(ccEntryParam* ep)
{
    int objNum;
    ccEntry* entT;

    switch (ep->type) {
    case 0:
        if (ep->id == -1) {
            ep->id = ccRandomRegisterEnemy();
        }
        entT = &enemyTbl[ep->id].entry;
        objNum = entT->esize;
        objNum = ccRand() % objNum;
        if (objNum < 0) {
            objNum = -objNum;
        }
        objNum++;
        switch (entT->esize) {
        case 4:
            if (objNum == 1) {
                objNum++;
            }
            break;
        case 3:
            if (objNum == 1 && (ccRand() >> 2) & 1) {
                objNum++;
            }
            break;
        case 1:
            break;
        }
        break;
    case 1:
        entT = &gimmickTbl[ep->id].entry;
        objNum = entT->esize;
        break;
    case 2:
        entT = &npcTbl[ep->id].entry;
        objNum = entT->esize;
        break;
    }
    return entryObject(ep, objNum);
}
void ccEntryCtrl::deleteAllObject()
{
    deleteAllEnemy();
    deleteAllMagicCircle();
    deleteAllGimmick();
    deleteAllNpc();
}
void ccEntryCtrl::initObject(ccEntryObj* lobj)
{
    float lpos[4];
    float lposp[4];
    ccEntryParam* ep;

    if (lobj->entParam.area == area && lobj->entParam.areaNum == areaNum && lobj->entParam.floor == floor && lobj->entParam.block == block) {
        lobj->objFlag = 1;
        lobj->initFlag = 1;
        lobj->bodyHit.SetHitSW(1);
        ep = &lobj->entParam;
        if (ep->land == -1) {
            sceVu0CopyVector(lpos, lobj->pos);
            lpos[2] = ccLandHitCheck(lpos, 0x20000002);
            if (ep->type == 1 && ep->id == 15) {
                lpos[2] += 250.0f;
            }
            sceVu0CopyVector(ep->pos, lpos);
            sceVu0CopyVector(lobj->pos, ep->pos);
            ccTransPosW2P(lposp, ep->pos);
            sceVu0CopyVector(lobj->posP, lposp);
        }
    }
    else {
        lobj->objFlag = 0;
        lobj->initFlag = 0;
        lobj->bodyHit.SetHitSW(0);
    }
}
void ccEntryCtrl::restoreEntry()
{
    ccEntryList* el;
    ccEntryObj* lobj;
    int i;

    el = &g_entryList;
    enNum = el->enNum;
    enHead = el->enHead;
    enFoot = el->enFoot;
    mcNum = el->mcNum;
    mcHead = el->mcHead;
    mcFoot = el->mcFoot;
    gimNum = el->gimNum;
    gimHead = el->gimHead;
    gimFoot = el->gimFoot;
    npcNum = el->npcNum;
    npcHead = el->npcHead;
    npcFoot = el->npcFoot;
    for (i = 0, lobj = enHead; i < enNum; i++) {
        initObject(lobj);
        lobj = lobj->next;
    }
    for (i = 0, lobj = mcHead; i < mcNum; i++) {
        initObject(lobj);
        lobj = lobj->next;
    }
    for (i = 0, lobj = gimHead; i < gimNum; i++) {
        initObject(lobj);
        lobj = lobj->next;
    }
    for (i = 0, lobj = npcHead; i < npcNum; i++) {
        initObject(lobj);
        lobj = lobj->next;
    }
}
ccEntryObj* ccEntryCtrl::entryEnemy(ccEntryParam* param)
{
    int eneId;
    ccEntry* entT;
    ccEntryObj* lenNow;
    ccEntryObj* lenPre;

    eneId = param->id;
    entT = &enemyTbl[eneId].entry;
    entT->ep = param;
    lenNow = (ccEntryObj*)entT->func(entT);
    initObject(lenNow);
    lenPre = enFoot;
    if (lenPre == 0) {
        enHead = lenNow;
    }
    else {
        lenPre->next = lenNow;
    }
    lenNow->pre = lenPre;
    lenNow->next = 0;
    enFoot = lenNow;
    enNum++;
    return lenNow;
}
void ccEntryCtrl::deleteEnemy(ccEntryObj* obj)
{
    ccEntryObj* pre;
    ccEntryObj* next;

    pre = obj->pre;
    next = obj->next;
    if (pre == 0) {
        if (next != 0) {
            next->pre = 0;
        }
        enHead = next;
    }
    else {
        pre->next = next;
    }
    if (next == 0) {
        if (pre != 0) {
            pre->next = 0;
        }
        enFoot = pre;
    }
    else {
        next->pre = pre;
    }
    enNum--;
    delete obj;
}
unsigned char ccEntryObj::main()
{
    return 0;
}
void ccEntryCtrl::deleteAllEnemy()
{
    ccEntryObj* obj;
    ccEntryObj* next;
    int i;
    int num;

    obj = enHead;
    num = enNum;
    for (i = 0; i < num; i++) {
        next = obj->next;
        deleteEnemy(obj);
        obj = next;
    }
}
ccEntryObj* ccEntryCtrl::entryMagicCircle(ccEntryParam* param)
{
    float lpos[4];
    ccEntry* entT;
    ccEntryObj* lmcNow;
    ccEntryObj* lmcPre;

    entT = &gimmickTbl[15].entry;
    sceVu0CopyVector(lpos, param->pos);
    lpos[2] = ccLandHitCheck(lpos, 0x20000002);
    lpos[2] += 250.0f;
    sceVu0CopyVector(param->pos, lpos);
    entT->ep = param;
    lmcNow = (ccEntryObj*)entT->func(entT);
    initObject(lmcNow);
    lmcPre = mcFoot;
    if (lmcPre == 0) {
        mcHead = lmcNow;
    }
    else {
        lmcPre->next = lmcNow;
    }
    lmcNow->pre = lmcPre;
    lmcNow->next = 0;
    mcFoot = lmcNow;
    mcNum++;
    return lmcNow;
}
void ccEntryCtrl::deleteMagicCircle(ccEntryObj* obj)
{
    ccEntryObj* pre;
    ccEntryObj* next;

    pre = obj->pre;
    next = obj->next;
    if (pre == 0) {
        if (next != 0) {
            next->pre = 0;
        }
        mcHead = next;
    }
    else {
        pre->next = next;
    }
    if (next == 0) {
        if (pre != 0) {
            pre->next = 0;
        }
        mcFoot = pre;
    }
    else {
        next->pre = pre;
    }
    mcNum--;
    delete obj;
}
void ccEntryCtrl::deleteAllMagicCircle()
{
    ccEntryObj* obj;
    ccEntryObj* next;
    int i;
    int num;

    obj = mcHead;
    num = mcNum;
    for (i = 0; i < num; i++) {
        next = obj->next;
        deleteMagicCircle(obj);
        obj = next;
    }
}
ccEntryObj* ccEntryCtrl::entryGimmick(ccEntryParam* param)
{
    int gimId;
    ccEntry* entT;
    ccEntryObj* lgimNow;
    ccEntryObj* lgimPre;

    gimId = param->id;
    entT = &gimmickTbl[gimId].entry;
    entT->ep = param;
    lgimNow = (ccEntryObj*)entT->func(entT);
    initObject(lgimNow);
    lgimPre = gimFoot;
    if (lgimPre == 0) {
        gimHead = lgimNow;
    }
    else {
        lgimPre->next = lgimNow;
    }
    lgimNow->pre = lgimPre;
    lgimNow->next = 0;
    gimFoot = lgimNow;
    gimNum++;
    return lgimNow;
}
void ccEntryCtrl::deleteGimmick(ccEntryObj* obj)
{
    ccEntryObj* pre;
    ccEntryObj* next;

    pre = obj->pre;
    next = obj->next;
    if (pre == 0) {
        if (next != 0) {
            next->pre = 0;
        }
        gimHead = next;
    }
    else {
        pre->next = next;
    }
    if (next == 0) {
        if (pre != 0) {
            pre->next = 0;
        }
        gimFoot = pre;
    }
    else {
        next->pre = pre;
    }
    gimNum--;
    delete obj;
}
void ccEntryCtrl::deleteAllGimmick()
{
    ccEntryObj* obj;
    ccEntryObj* next;
    int i;
    int num;

    obj = gimHead;
    num = gimNum;
    for (i = 0; i < num; i++) {
        next = obj->next;
        deleteGimmick(obj);
        obj = next;
    }
}
ccEntryObj* ccEntryCtrl::entryNpc(ccEntryParam* param)
{
    int npcId;
    ccEntry* entT;
    ccEntryObj* lnpcNow;
    ccEntryObj* lnpcPre;

    npcId = param->id;
    entT = &npcTbl[npcId].entry;
    entT->ep = param;
    lnpcNow = (ccEntryObj*)entT->func(entT);
    initObject(lnpcNow);
    lnpcPre = npcFoot;
    if (lnpcPre == 0) {
        npcHead = lnpcNow;
    }
    else {
        lnpcPre->next = lnpcNow;
    }
    lnpcNow->pre = lnpcPre;
    lnpcNow->next = 0;
    npcFoot = lnpcNow;
    npcNum++;
    return lnpcNow;
}
void ccEntryCtrl::deleteNpc(ccEntryObj* obj)
{
    ccEntryObj* pre;
    ccEntryObj* next;

    pre = obj->pre;
    next = obj->next;
    if (pre == 0) {
        if (next != 0) {
            next->pre = 0;
        }
        npcHead = next;
    }
    else {
        pre->next = next;
    }
    if (next == 0) {
        if (pre != 0) {
            pre->next = 0;
        }
        npcFoot = pre;
    }
    else {
        next->pre = pre;
    }
    npcNum--;
    delete obj;
}
void ccEntryCtrl::deleteAllNpc()
{
    ccEntryObj* obj;
    ccEntryObj* next;
    int i;
    int num;

    obj = npcHead;
    num = npcNum;
    for (i = 0; i < num; i++) {
        next = obj->next;
        deleteNpc(obj);
        obj = next;
    }
}
void ccEntryEventMng();
void ccThEntryCtrlDelete(void* t);

// Inferred helpers: run one list's active objects and delete those whose main() reports the end.
inline void ccRoutineEnemy(ccEntryCtrl* entc)
{
    ccEntryObj* obj;
    ccEntryObj* next;
    int i;
    int num;

    obj = entc->enHead;
    num = entc->enNum;
    for (i = 0; i < num; i++) {
        next = obj->next;
        if (obj->objFlag) {
            obj->routine();
            if (obj->main()) {
                entc->deleteEnemy(obj);
            }
        }
        obj = next;
    }
}

inline void ccRoutineMagicCircle(ccEntryCtrl* entc)
{
    ccEntryObj* obj;
    ccEntryObj* next;
    int i;
    int num;

    obj = entc->mcHead;
    num = entc->mcNum;
    for (i = 0; i < num; i++) {
        next = obj->next;
        if (obj->objFlag) {
            obj->routine();
            if (obj->main()) {
                entc->deleteMagicCircle(obj);
            }
        }
        obj = next;
    }
}

inline void ccRoutineGimmick(ccEntryCtrl* entc)
{
    ccEntryObj* obj;
    ccEntryObj* next;
    int i;
    int num;

    obj = entc->gimHead;
    num = entc->gimNum;
    for (i = 0; i < num; i++) {
        next = obj->next;
        if (obj->objFlag) {
            obj->routine();
            if (obj->main()) {
                entc->deleteGimmick(obj);
            }
        }
        obj = next;
    }
}

inline void ccRoutineNpc(ccEntryCtrl* entc)
{
    ccEntryObj* obj;
    ccEntryObj* next;
    int i;
    int num;

    obj = entc->npcHead;
    num = entc->npcNum;
    for (i = 0; i < num; i++) {
        next = obj->next;
        if (obj->objFlag) {
            obj->routine();
            if (obj->main()) {
                entc->deleteNpc(obj);
            }
        }
        obj = next;
    }
}

// The entry thread: restores or creates the area's objects, then runs them every frame.
void ccThEntryCtrl(void* t)
{
    ccTscb* tscb;
    ccEntryCtrl* entc;

    tscb = (ccTscb*)t;
    tscb->name = "ENTRY";
    tscb->mask |= 0x10;
    entc = new ccEntryCtrl;
    g_entCtrl = entc;
    tscb->func = ccThEntryCtrlDelete;
    tscb->tmng = entc;
    entc->area = game->area;
    switch (entc->area) {
    case 0:
        entc->areaNum = game->town;
        break;
    case 1:
        entc->areaNum = game->field;
        break;
    case 2:
        entc->areaNum = game->dungeon;
        break;
    }
    entc->floor = game->floor;
    entc->block = game->block;
    if (g_entryList.flag) {
        entc->restoreEntry();
    }
    else {
        g_entryList.flag = 1;
    }
    entc->initEntryCCS();
    switch (entc->area) {
    case 0:
        break;
    case 1:
    case 2:
        worldman->EntryGimmick();
        break;
    }
    ccEntryEventMng();
    while (1) {
        tscb->Breath(1);
        ccRoutineEnemy(entc);
        ccRoutineMagicCircle(entc);
        ccRoutineGimmick(entc);
        ccRoutineNpc(entc);
    }
}

// Inferred helper: a field return keeps event-placed enemies.
inline void ccDeleteFieldEnemy(ccEntryCtrl* entc)
{
    ccEntryObj* obj;
    ccEntryObj* next;
    int i;
    int num;

    obj = entc->enHead;
    num = entc->enNum;
    for (i = 0; i < num; i++) {
        next = obj->next;
        if (obj->entParam.entRoot != -1 && obj->entParam.entRoot != 0) {
            entc->deleteEnemy(obj);
        }
        obj = next;
    }
}

// Inferred helper: a field return also drops gimmicks that are fading out.
inline void ccDeleteFieldGimmick(ccEntryCtrl* entc)
{
    ccEntryObj* obj;
    ccEntryObj* next;
    int i;
    int num;

    obj = entc->gimHead;
    num = entc->gimNum;
    for (i = 0; i < num; i++) {
        next = obj->next;
        if ((obj->entParam.entRoot != -1 && obj->entParam.entRoot != 0) || obj->fadeFlag == 2) {
            entc->deleteGimmick(obj);
        }
        obj = next;
    }
}

// Inferred inline API; the name is ours.
static inline int GameStatus(ccGame* g)
{
    return g->status;
}

#pragma push
#pragma inline_depth(4)
void ccThEntryCtrlDelete(void* t)
{
    ccEntryCtrl* entc;
    int gameSta;

    entc = (ccEntryCtrl*)t;
    gameSta = GameStatus(game);
    if (game->CheckSceneReplace() || gameSta != 5) {
        entc->deleteAllObject();
    }
    else {
        ccDeleteFieldEnemy(entc);
        ccDeleteFieldGimmick(entc);
        entc->deleteAllNpc();
    }
    g_entryList.enNum = entc->enNum;
    g_entryList.enHead = entc->enHead;
    g_entryList.enFoot = entc->enFoot;
    g_entryList.mcNum = entc->mcNum;
    g_entryList.mcHead = entc->mcHead;
    g_entryList.mcFoot = entc->mcFoot;
    g_entryList.gimNum = entc->gimNum;
    g_entryList.gimHead = entc->gimHead;
    g_entryList.gimFoot = entc->gimFoot;
    g_entryList.npcNum = entc->npcNum;
    g_entryList.npcHead = entc->npcHead;
    g_entryList.npcFoot = entc->npcFoot;
    if (entc) {
        delete entc;
    }
}
#pragma pop
void ccThDrainEnemyDelete(void* t);

// Inferred helper; a layer can be drawn to when it is not mid-flip.
inline int ccLayerDrawable(ccLayer* layer)
{
    return layer->flipFlag > 0 ? 0 : 1;
}

// Inferred inline API; the name is ours. A thread's parameters read from its untyped block.
static inline int ThreadParam(void* data, int i)
{
    return ((ccTscb*)data)->param[i];
}

// Inferred inline API; the name is ours. enemy.cpp loads its animation chunks the same way.
inline void* GetChunk(ccStream* s, char* name)
{
    return s->GetChunkAdrsF(name, 0);
}

// Inferred inline API; the name is ours.
static inline ccMaterialChunk* ClutMaterial(ccStream* s)
{
    return (ccMaterialChunk*)s->GetChunkAdrsF("MAT_clut", 0);
}

// FAKEMATCH: ccEntryChangeCLUT copy for the first CLUT change in ccThDrainEnemy; reading the material
// through ClutMaterial gives its spill slots retail's sizes.
static inline void DrainChangeCLUT(ccEntry* ent, ccClump* clump)
{
    ccStream* ccsc;
    ccClutChunk* clut;
    char* cp;
    ccMaterialChunk* mater;

    ccsc = ent->ccsc;
    cp = ent->clut;
    if (*cp) {
        mater = ClutMaterial(ccsc);
        clut = (ccClutChunk*)ccsc->GetChunkAdrsF(cp, 0);
        clump->Duplicate(0x2000);
        clump->ChangeClut(clut, mater);
    }
}

#pragma push
#pragma inline_depth(4)
// The data-drain cutscene's display thread: shows the enemy, its boss overlay, and the drained form.
void ccThDrainEnemy(void* data)
{
    ccTscb* tsm;
    ccEnemy* ene;
    ccEntry* ent1;
    ccEntry* entd;
    ccStream* ccs1;
    ccStream* ccs2;
    ccStream* ccsd;
    float pos[4];
    float dirc[4];
    int id;
    int did;
    ccDispDrainEnemy* wk;
    // FAKEMATCH: the alignment lays cname out with the small objects, above the inlined buffer as in retail.
    char cname[30] __attribute__((aligned(4)));
    ccStream* strmccs;

    tsm = (ccTscb*)data;
    wk = new ccDispDrainEnemy;
    wk->eflag = 0;
    tsm->mask |= 2;
    tsm->name = "DISP ENEMY";
    tsm->func = ccThDrainEnemyDelete;
    tsm->tmng = wk;
    pos[0] = 0.0f;
    pos[1] = -900.0f;
    pos[2] = 130.0f;
    pos[3] = 1.0f;
    dirc[0] = 0.0f;
    dirc[1] = 0.0f;
    dirc[2] = 3.1415927f;
    dirc[3] = 1.0f;
    ene = (ccEnemy*)ThreadParam(data, 0);
    id = ene->eneId;
    did = ccGetDrainId(id);
    ent1 = &enemyTbl[id].entry;
    ccs1 = ent1->ccsc;
    if (ene->ccsc2) {
        ccs2 = ene->ccsc2;
        wk->eflag = 1;
    }
    entd = &enemyTbl[did].entry;
    ccsd = entd->ccsc;
    wk->cmp1 = new ccClump((ccClumpChunk*)ccs1->GetChunkAdrsF("CMP_trall", 0));
    DrainChangeCLUT(ent1, wk->cmp1);
    wk->anm1 = new ccAnm;
    wk->anm1->ApplyClump(wk->cmp1, ccs1);
    wk->anm1->SetAnm((ccAnmChunk*)GetChunk(ccs1, ent1->anm[6]), 0);
    wk->anm1->AnimateForward();
    wk->anm1->SetShadowSw(0);
    if (wk->eflag) {
        ccGetNameBossAnm(ene->anmTbl[6], cname);
        wk->cmp2 = new ccClump((ccClumpChunk*)ccs2->GetChunkAdrsF("CMP_trall", 0));
        wk->anm2 = new ccAnm;
        wk->anm2->ApplyClump(wk->cmp2, ccs2);
        wk->anm2->SetAnm((ccAnmChunk*)ccs2->GetChunkAdrsF(cname, 0), 0);
        wk->anm2->AnimateForward();
        wk->anm2->SetShadowSw(0);
    }
    wk->cmpd = new ccClump((ccClumpChunk*)ccsd->GetChunkAdrsF("CMP_trall", 0));
    ccEntryChangeCLUT(entd, wk->cmpd);
    wk->anmd = new ccAnm;
    wk->anmd->ApplyClump(wk->cmpd, ccsd);
    wk->anmd->SetAnm((ccAnmChunk*)GetChunk(ccsd, entd->anm[6]), 0);
    wk->anmd->AnimateForward();
    wk->anmd->SetShadowSw(0);
    strmccs = (ccStream*)ThreadParam(data, 2);
    while (!(strmccs->state & 8)) {
        tsm->Breath(1);
    }
    while (1) {
        tsm->Breath(1);
        if (!ccStream::GetCCSAdrs(strmccs) || !(strmccs->state & 0x40)) {
            break;
        }
        if (strmccs->defaultLayer) {
            if (!ccLayerDrawable(strmccs->defaultLayer)) {
                continue;
            }
            ccLayer::active = strmccs->defaultLayer;
        }
        switch (ThreadParam(data, 1)) {
        case 0:
            break;
        case 1:
            ccDrawEnv::active = strmccs->drawEnv;
            if (wk->eflag) {
                wk->anm2->AnimateForward();
                wk->anm2->SetMatrix_PosRotZYX(pos, dirc);
                wk->anm2->Draw();
            }
            wk->anm1->AnimateForward();
            wk->anm1->SetMatrix_PosRotZYX(pos, dirc);
            wk->anm1->Draw();
            break;
        case 2:
            ccDrawEnv::active = strmccs->drawEnv;
            wk->anmd->AnimateForward();
            wk->anmd->SetMatrix_PosRotZYX(pos, dirc);
            wk->anmd->Draw();
            break;
        case 3:
            goto end;
        }
    }
end:
    while (1) {
        tsm->Breath(1);
    }
}
#pragma pop
void ccThDrainEnemyDelete(void* t)
{
    ccDispDrainEnemy* wk;

    wk = (ccDispDrainEnemy*)t;
    delete wk->anm1;
    delete wk->cmp1;
    if (wk->eflag) {
        delete wk->anm2;
        delete wk->cmp2;
    }
    delete wk->anmd;
    delete wk->cmpd;
    delete wk;
}
