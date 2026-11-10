#define CCCLUMP_CHANGE_CLUT
#define CCENEMY_CLEAR_CONDITION
#define CCSAVEDATA_EVENT_ENTRY
#include "string.h"
#include "include_asm.h"
#include "source/ccSaveData.h"
#include "source/enemy.h"
#include "source/entctrl.h"
#include "source/enetable.h"
#include "source/gamectrl.h"
#include "system/libcc3d.h"
#include "system/libccs.h"
#include "system/system.h"

extern int ccRegisterEnemyRange;
extern int ccRegisterEnemyTbl[8];
extern int ccRegisterEnemyNum;
extern int ccRegisterDrainTbl[16];
extern int ccRegisterDrainNum;
extern int ccRegisterGimmickTbl[45];
extern int ccRegisterGimmickNum;
extern int ccRegisterNpcTbl[16];
extern int ccRegisterNpcNum;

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
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/entctrl", lit1616_6A7B78);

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

// Inferred helper; retail expands it at both drain registrations.
inline void ccRegisterDrain(int did)
{
    ccEntry* ent;
    int i;

    ent = &enemyTbl[did].entry;
    ent->exist = 1;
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
    ccEntry* ent;
    int mid;
    int did;

    ent = &enemyTbl[lid].entry;
    ent->exist = 1;
    ccRegisterEnemyTbl[ccRegisterEnemyNum++] = lid;
    if (ccCheckMiddleBoss(lid) >= 0) {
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

INCLUDE_ASM("asm/gcmn/nonmatchings/source/entctrl", ccRegisterEnemyList__Fiii);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/entctrl", ccAnalyzeEnemyList__Fiii);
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

INCLUDE_ASM("asm/gcmn/nonmatchings/source/entctrl", ccAddRequestFileListEntry__Fv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/entctrl", __ct__10ccEntryObjFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/entctrl", __dt__10ccEntryObjFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/entctrl", routine__10ccEntryObjFv);
void ccEntryObj::deleteCmnd(int flg)
{
    if (!cmndFlag) {
        ccDeleteCmnd(this);
        cmndFlag = flg != 0;
    }
}
INCLUDE_ASM("asm/gcmn/nonmatchings/source/entctrl", initEntryCCS__11ccEntryCtrlFv);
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
INCLUDE_ASM("asm/gcmn/nonmatchings/source/entctrl", entryEnemyObject__11ccEntryCtrlFP10ccEntryObj);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/entctrl", entryCircleObject__11ccEntryCtrlFP10ccEntryObj);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/entctrl", entryObjectCheck__11ccEntryCtrlFP12ccEntryParamP10ccEntryObj);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/entctrl", entryObject__11ccEntryCtrlFP12ccEntryParami);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/entctrl", entryObject__11ccEntryCtrlFP12ccEntryParam);
void ccEntryCtrl::deleteAllObject()
{
    deleteAllEnemy();
    deleteAllMagicCircle();
    deleteAllGimmick();
    deleteAllNpc();
}
INCLUDE_ASM("asm/gcmn/nonmatchings/source/entctrl", initObject__11ccEntryCtrlFP10ccEntryObj);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/entctrl", restoreEntry__11ccEntryCtrlFv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/entctrl", entryEnemy__11ccEntryCtrlFP12ccEntryParam);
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
INCLUDE_ASM("asm/gcmn/nonmatchings/source/entctrl", entryMagicCircle__11ccEntryCtrlFP12ccEntryParam);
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
INCLUDE_ASM("asm/gcmn/nonmatchings/source/entctrl", entryGimmick__11ccEntryCtrlFP12ccEntryParam);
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
INCLUDE_ASM("asm/gcmn/nonmatchings/source/entctrl", entryNpc__11ccEntryCtrlFP12ccEntryParam);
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
INCLUDE_ASM("asm/gcmn/nonmatchings/source/entctrl", ccThEntryCtrl__FPv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/entctrl", ccThEntryCtrlDelete__FPv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/entctrl", ccThDrainEnemy__FPv);
INCLUDE_ASM("asm/gcmn/nonmatchings/source/entctrl", ccThDrainEnemyDelete__FPv);
