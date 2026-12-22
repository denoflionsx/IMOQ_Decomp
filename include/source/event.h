#line 2 "D:\\usr\\RpgUS\\prog\\source\\event.h"
#ifndef EVENT_H
#define EVENT_H

#include "types.h"
#include "source/common.h"

class ccTscb;
class ccEntryObj;
class ccSpcChar;

class ccEvTarget {
public:
    /* 0x00 */ signed short type;
    /* 0x02 */ signed short code;
    int GetType()
    {
        return type;
    }
}; /* size 0x4 */
typedef char check_size_ccEvTarget[sizeof(ccEvTarget) == 0x4 ? 1 : -1];

class ccEvEntry {
public:
    /* 0x00 */ signed short type;
    /* 0x02 */ signed short code;
    /* 0x04 */ signed short marker;
    /* 0x06 */ signed short param;
}; /* size 0x8 */
typedef char check_size_ccEvEntry[sizeof(ccEvEntry) == 0x8 ? 1 : -1];

class ccEvEntryMc {
public:
    /* 0x00 */ signed short type;
    /* 0x02 */ signed short code;
    /* 0x04 */ signed short marker;
#ifndef VERSION_JP
    /* 0x06 */ signed short param;
#endif
}; /* size 0x8, JP 0x6 */
#ifdef VERSION_JP
typedef char check_size_ccEvEntryMc[sizeof(ccEvEntryMc) == 0x6 ? 1 : -1];
#else
typedef char check_size_ccEvEntryMc[sizeof(ccEvEntryMc) == 0x8 ? 1 : -1];
#endif

class ccEvAreaCode {
public:
    /* 0x00 */ signed short code;
    /* 0x02 */ signed short except;
}; /* size 0x4 */
typedef char check_size_ccEvAreaCode[sizeof(ccEvAreaCode) == 0x4 ? 1 : -1];

class ccEvPos {
public:
    /* 0x00 */ signed short floor;
    /* 0x02 */ signed short block;
    /* 0x04 */ int posnum;
    /* 0x08 */ float dirc;
    /* 0x10 */ sceVu0FVECTOR pos;
}; /* size 0x20 */
typedef char check_size_ccEvPos[sizeof(ccEvPos) == 0x20 ? 1 : -1];

class ccEvPoint {
public:
    /* 0x00 */ signed short floor;
    /* 0x02 */ signed short block;
    /* 0x04 */ int evnum;
}; /* size 0x8 */
typedef char check_size_ccEvPoint[sizeof(ccEvPoint) == 0x8 ? 1 : -1];

class ccEvCamz {
public:
    /* 0x00 */ signed short ctrlType;
    /* 0x02 */ signed short spdType;
    /* 0x04 */ signed short inpNum;
    /* 0x06 */ signed short pad;
    /* 0x08 */ float inpAlpha;
    /* 0x0C */ float rate;
    /* 0x10 */ float cnt;
    /* 0x20 */ sceVu0FVECTOR now;
    /* 0x30 */ sceVu0FVECTOR start;
    /* 0x40 */ sceVu0FVECTOR target;
    /* 0x50 */ sceVu0FVECTOR inpPos[16];
}; /* size 0x150 */
typedef char check_size_ccEvCamz[sizeof(ccEvCamz) == 0x150 ? 1 : -1];

class ccEvCamCtrl {
public:
    /* 0x00 */ signed short vpCtrl;
    /* 0x02 */ signed short cpCtrl;
    /* 0x04 */ int charType;
    /* 0x08 */ int charID;
    /* 0x0C */ float height;
    /* 0x10 */ float vpRate;
    /* 0x20 */ sceVu0FVECTOR vp;
    /* 0x30 */ sceVu0FVECTOR vpTarget;
    /* 0x40 */ float cpRate;
    /* 0x44 */ float dist;
    /* 0x48 */ float distTarget;
    /* 0x4C */ float rot[2];
    /* 0x54 */ signed short rotTarget[2];
    /* 0x60 */ sceVu0FVECTOR cp;
    /* 0x70 */ ccEvCamz zcam[2];
}; /* size 0x310 */
typedef char check_size_ccEvCamCtrl[sizeof(ccEvCamCtrl) == 0x310 ? 1 : -1];

class ccEvPhase {
public:
    /* 0x00 */ signed short phase;
    /* 0x02 */ signed short comp;
}; /* size 0x4 */
typedef char check_size_ccEvPhase[sizeof(ccEvPhase) == 0x4 ? 1 : -1];

class ccEvGstatus {
public:
    /* 0x00 */ signed short status;
}; /* size 0x2 */
typedef char check_size_ccEvGstatus[sizeof(ccEvGstatus) == 0x2 ? 1 : -1];

class ccEvScene {
public:
    /* 0x00 */ signed short area;
    /* 0x02 */ signed short town;
    /* 0x04 */ signed short field;
    /* 0x06 */ signed short dungeon;
    /* 0x08 */ signed short floor;
    /* 0x0A */ signed short block;
}; /* size 0xc */
typedef char check_size_ccEvScene[sizeof(ccEvScene) == 0xc ? 1 : -1];

class ccEvFlagLocal {
public:
    /* 0x00 */ signed short num;
}; /* size 0x2 */
typedef char check_size_ccEvFlagLocal[sizeof(ccEvFlagLocal) == 0x2 ? 1 : -1];

class ccEvOpenStatus {
public:
    /* 0x00 */ signed short index;
    /* 0x02 */ signed short num;
    /* 0x04 */ signed short comp;
}; /* size 0x6 */
typedef char check_size_ccEvOpenStatus[sizeof(ccEvOpenStatus) == 0x6 ? 1 : -1];

class ccEvCurrentOpen {
public:
    /* 0x00 */ ccEvPhase phase;
    /* 0x04 */ ccEvGstatus status;
    /* 0x06 */ ccEvScene scene;
    /* 0x12 */ ccEvFlagLocal flag;
    /* 0x14 */ ccEvOpenStatus openStatus;
    /* 0x1C */ int openStatusRangeFlag;
}; /* size 0x20 */
typedef char check_size_ccEvCurrentOpen[sizeof(ccEvCurrentOpen) == 0x20 ? 1 : -1];

class ccEvTbl {
public:
    /* 0x00 */ short* tbl;
    /* 0x04 */ char* str;
}; /* size 0x8 */
typedef char check_size_ccEvTbl[sizeof(ccEvTbl) == 0x8 ? 1 : -1];

class ccEvent {
public:
    /* 0x00 */ int actEvent;
    /* 0x04 */ int status;
    /* 0x08 */ int bossEntry;
    /* 0x0C */ int enablePhase;
    /* 0x10 */ int msgSelect;
    /* 0x14 */ int msgNum;
    /* 0x18 */ int entryNpcNum;
    /* 0x1C */ int registNpcNum;
    /* 0x20 */ signed short registNpc[16];
    /* 0x40 */ ccEvTarget target[16];
    /* 0x80 */ ccEvEntry entry[16];
    /* 0x100 */ ccEvEntryMc entryMc[16];
    /* 0x180, JP 0x160 */ ccEvAreaCode areaCode[16];
    /* 0x1C0, JP 0x1A0 */ ccEvPos evPos[16];
    /* 0x3C0, JP 0x3A0 */ ccEvPoint evPoint[16];
    /* 0x440, JP 0x420 */ ccEvCamCtrl cam;
    /* 0x750, JP 0x730 */ ccEvCurrentOpen currentOpen;
    /* 0x770, JP 0x750 */ ulong operate;
    /* 0x778, JP 0x758 */ signed short operateSet;
    /* 0x77A, JP 0x75A */ signed short areaCodeSet[3];
    /* 0x780, JP 0x760 */ ccChar* operateTarget;
    /* 0x784, JP 0x764 */ int crisis;
    /* 0x788, JP 0x768 */ int fadeNum;
    /* 0x78C, JP 0x76C */ int puppetShow;
    /* 0x790, JP 0x770 */ int entWorldType;
    /* 0x794, JP 0x774 */ int entServer;
    /* 0x798, JP 0x778 */ int entWorldRank;
    /* 0x79C, JP 0x77C */ int spcMode[6];
    /* 0x7B4, JP 0x794 */ int normalCamID;
    /* 0x7B8, JP 0x798 */ ccTscb* camTscb;
    /* 0x7BC, JP 0x79C */ ccTscb* bossTscb;
    /* 0x7C0, JP 0x7A0 */ ccTscb* holdTscb;
    /* 0x7C4, JP 0x7A4 */ float cloak[5];

    ccEvent();
    int GetEnablePhase()
    {
        return enablePhase;
    }

    void Init();
    void ClearCurrentOpen();
    int CheckCurrentOpen(int grp);
    void DispInfo(char* str0, char* str1, char* str2);
    signed short* SetCurrentOpen(signed short* tbl);
    int CheckOpen(signed short*& eot, int grp, int ev, int lv);
    int Execute(signed short*& eot, int grp, int ev, int lv);
    void CamCtrl();
    void CamzCtrl();
    void CamzInpCtrl();
    void CamzMovMain(ccEvCamz* lzp);
    void CamzInpMain(ccEvCamz* lzp);
    void DelAreaCode(ccEvAreaCode* e);
    void DelTarget(ccEvTarget* e);
    ccEntryObj* GetEnemy(int code);
    ccEntryObj* GetNpc(int code);
    ccSpcChar* GetSpc(int code);
    void AddAreaCode(ccEvAreaCode* e);
    int CheckAreaCode(signed short c0, signed short c1, signed short c2);
    int AddTarget(ccEvTarget* e);
#ifdef VERSION_JP
    void AddOperate(int num, int except);
    void DelOperate(int num, int except);
#else
    void AddOperate(int num, int except, int sf);
    void DelOperate(int num, int except, int sf);
#endif
    int AddEntry(ccEvEntry* e);
    int AddEntryMc(ccEvEntryMc* e);
    void MenuBan();
    int CheckOperate(int num, int flag);
    void MenuClr();
    void SetEventPoint(int floor, int block, int evnum);
    void SetEventPos(int floor, int block, int posnum, float dirc, float* pos);

    ccEvTarget* GetTarget(int n)
    {
        return &target[n];
    }

    ccEvEntry* GetEntry(int n)
    {
        return &entry[n];
    }

    ccEvEntryMc* GetEntryMc(int n)
    {
        return &entryMc[n];
    }

    ccEvAreaCode* GetAreaCode(int n)
    {
        return &areaCode[n];
    }

    ccEvPos* GetEvPos(int n)
    {
        return &evPos[n];
    }

    int GetBossEntry()
    {
        return bossEntry;
    }

    ccEvPoint* GetEvPoint(int index)
    {
        return &evPoint[index];
    }

    int GetFadeNum()
    {
        return fadeNum;
    }
}; /* size 0x7e0, JP 0x7C0 */
#ifdef VERSION_JP
typedef char check_size_ccEvent[sizeof(ccEvent) == 0x7C0 ? 1 : -1];
#else
typedef char check_size_ccEvent[sizeof(ccEvent) == 0x7e0 ? 1 : -1];
#endif

extern ccEvent* eventMng;

#endif
