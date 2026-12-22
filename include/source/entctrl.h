#ifndef ENTCTRL_H
#define ENTCTRL_H

#include "types.h"
#include "source/common.h"
#include "source/filelib.h"

class ccAnm;
class ccClump;
class ccStream;

class ccEntryParam {
public:
    /* 0x00 */ sceVu0FVECTOR pos;
    /* 0x10 */ sceVu0FVECTOR dirc;
    /* 0x20 */ int type;
    /* 0x24 */ int id;
    /* 0x28 */ int area;
    /* 0x2C */ int areaNum;
    /* 0x30 */ int floor;
    /* 0x34 */ int block;
    /* 0x38 */ int x;
    /* 0x3C */ int y;
    /* 0x40 */ int entRoot;
    /* 0x44 */ int land;
    /* 0x48 */ spointer param[4];
}; /* size 0x60 */

class ccEntryObj : public ccChar {
public:
    /* 0xD8 */ unsigned char objFlag : 1;
    /* 0xD8 */ unsigned char initFlag : 1;
    /* 0xD8 */ unsigned char freezeFlag : 1;
    /* 0xD8 */ unsigned char affectFlag : 1;
    /* 0xD8 */ unsigned char dispSW : 1;
    /* 0xD8 */ unsigned char destFlag : 1;
    /* 0xD8 */ unsigned char cmndFlag : 1;
    /* 0xD8 */ unsigned char ccs2Flag : 1;
    /* 0xDC */ float plDist;
    /* 0xE0 */ float plDirc;
    /* 0xE4 */ int alpha;
    /* 0xE8 */ signed short fadeFlag;
    /* 0xEA */ signed short fadeCnt;
    /* 0xEC */ signed short grotDeg;
    /* 0xEE */ signed short grotSpd;
    /* 0x0F0 */ ccEntryParam entParam;
    /* 0x150 */ ccCharHit bodyHit;
    /* 0x1A0 */ ccChunkName* anmTbl;
    /* 0x1A4 */ ccStream* ccsc2;
    /* 0x1A8 */ ccClump* clump2;
    /* 0x1AC */ ccAnm* anm2;
    /* 0x1B0 */ ccEntryObj* pre;
    /* 0x1B4 */ ccEntryObj* next;
    /* 0x1B8 */ void (*destFunc)(ccEntryObj*);

    ccEntryObj();
    virtual ~ccEntryObj();
    virtual unsigned char main()
    {
        return 0;
    }

    void routine();
    void deleteCmnd(int flg);
}; /* size 0x1c0 */

class ccEntry {
public:
    /* 0x00 */ int exist;
    /* 0x04 */ ccChar* (*func)(ccEntry*);
    /* 0x08 */ int esize;
    /* 0x0C */ ccEntryParam* ep;
    /* 0x10 */ ccStream* ccsc;
    /* 0x14 */ ccStream* ccsc2;
    /* 0x18 */ ccChunkName* anm;
    /* 0x20 */ ccChunkName clut CHUNKNAME_ALIGN;
    /* 0x40 */ ccFileList fileList;
}; /* size 0x48 */
static_assert(sizeof(ccEntry) == 0x48);

class ccEntryCtrl {
public:
    /* 0x00 */ int area;
    /* 0x04 */ int areaNum;
    /* 0x08 */ int floor;
    /* 0x0C */ int block;
    /* 0x10 */ int enNum;
    /* 0x14 */ ccEntryObj* enHead;
    /* 0x18 */ ccEntryObj* enFoot;
    /* 0x1C */ int mcNum;
    /* 0x20 */ ccEntryObj* mcHead;
    /* 0x24 */ ccEntryObj* mcFoot;
    /* 0x28 */ int gimNum;
    /* 0x2C */ ccEntryObj* gimHead;
    /* 0x30 */ ccEntryObj* gimFoot;
    /* 0x34 */ int npcNum;
    /* 0x38 */ ccEntryObj* npcHead;
    /* 0x3C */ ccEntryObj* npcFoot;

    ccEntryCtrl()
    {
        enNum = 0;
        enHead = enFoot = 0;
        mcNum = 0;
        mcHead = mcFoot = 0;
        gimNum = 0;
        gimHead = gimFoot = 0;
        npcNum = 0;
        npcHead = npcFoot = 0;
    }

    ccEntryObj* entryObject(ccEntryParam* ep, int objNum);
    ccEntryObj* entryObject(ccEntryParam* ep);
    void deleteEventEntry(ccEntryParam* ep);
    void entryCircleObject(ccEntryObj* obj);
    void entryEnemyObject(ccEntryObj* obj);
    unsigned char entryObjectCheck(ccEntryParam* ep, ccEntryObj* ret);
    void initEntryCCS();
    void initObject(ccEntryObj* lobj);
    ccEntryObj* entryEnemy(ccEntryParam* param);
    ccEntryObj* entryGimmick(ccEntryParam* param);
    ccEntryObj* entryNpc(ccEntryParam* param);
    void restoreEntry();
    ccEntryObj* entryMagicCircle(ccEntryParam* param);
    void ctrlAllObject();
    void deleteAllObject();
    void deleteEnemy(ccEntryObj* en);
    void ctrlAllEnemy();
    void deleteAllEnemy();
    void deleteMagicCircle(ccEntryObj* mc);
    void ctrlAllMagicCircle();
    void deleteAllMagicCircle();
    void deleteGimmick(ccEntryObj* gim);
    void ctrlAllGimmick();
    void deleteAllGimmick();
    void deleteNpc(ccEntryObj* npc);
    void ctrlAllNpc();
    void deleteAllNpc();
}; /* size 0x40 */
static_assert(sizeof(ccEntryCtrl) == 0x40);

extern ccEntryCtrl* g_entCtrl;

void ccEntryParamCopy(ccEntryParam* dst, ccEntryParam* src);
void ccEntryParamClear(ccEntryParam* p);
int ccRegisterNpc(int lid);
void ccEntryChangeCLUT(ccEntry* ent, ccClump* clump);

int ccCheckActiveEnemy();
unsigned char ccCheckFountain();
int ccCheckObjectSize(ccChar* tptr);
int ccCheckMiddleBoss(int lid);
void ccGetEnemyRace(int id, int* race, int* raceId);
unsigned char ccCheckDrainEnemy(int id);
int ccGetDrainId(int id);
void ccClearConditionAllEnemy();
void ccGetNameBossAnm(char* sp, char* dp);
void ccInitRegisterAll();
void ccRegisterEnemyOne(int lid);
void ccRegisterEnemyList(int server, int category, int rank);
int ccAnalyzeEnemyList(int server, int category, int rank);
void ccRegisterGimmick(int lid);
void ccThDrainEnemy(void* data);

void ccInitRegisterEnemy();
void ccInitRegisterGimmick();
void ccInitRegisterNpc();
void ccThDrainEnemyDelete(void* t);
void ccThEntryCtrlDelete(void* t);

unsigned char ccCheckActiveObject();
unsigned char ccCheckActiveObject(int floor, int block);
void ccAddRequestFileListEntry();
void ccThEntryCtrl(void* data);

unsigned char ccCheckNameExtObject(const char* name);

// Frees the entity registration tables (called before the GCMN overlay is replaced)
void ccEntctrlReleaseTables();

#endif
