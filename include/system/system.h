#line 2 "D:\\usr\\RpgUS\\prog\\system\\system.h"
#ifndef SYSTEM_H
#define SYSTEM_H

#include "eetypes.h"
#include "libdma.h"
#include "libgraph.h"
#include "system/syslayer.h"
#include "system/fade.h"

class ccBltGrp;
class ccBltGrpChunk;
class ccBltGrpTbl;
class ccDrawPacketTag;
class ccFBSwapTbl;

class ccSysMenuItem {
public:
    /* 0x00 */ ccSysMenuItem* next;
    /* 0x04 */ char* name;
    /* 0x08 */ signed short x;
    /* 0x0A */ signed short y;
    /* 0x0C */ unsigned int event;
    /* 0x10 */ signed short status;

    ccSysMenuItem();
    static unsigned int activeCol;
    static unsigned int normalCol;
    static unsigned int resetEvent;
    virtual int MenuFunc();
    /* 0x14: vtable pointer */
}; /* size 0x18 */
typedef char check_size_ccSysMenuItem[sizeof(ccSysMenuItem) == 0x18 ? 1 : -1];

class ccSysMenu : public ccSysMenuItem {
public:
    /* 0x18 */ ccSysMenuItem* root;
    /* 0x1C */ int activeItem;
    /* 0x20 */ int itemMax;

    ccSysMenu();
    int MenuFunc();
    int ItemFunc(short x, short y);
}; /* size 0x24 */
typedef char check_size_ccSysMenu[sizeof(ccSysMenu) == 0x24 ? 1 : -1];

class ccSysSubMenu : public ccSysMenu {
public:
    /* 0x24 */ unsigned char flag;

    ccSysSubMenu();
    int MenuFunc();
}; /* size 0x28 */
typedef char check_size_ccSysSubMenu[sizeof(ccSysSubMenu) == 0x28 ? 1 : -1];

class ccSysMenuItemPush : public ccSysMenuItem {
public:
    /* 0x18 */ void* func;

    ccSysMenuItemPush();
    int MenuFunc();
}; /* size 0x1c */
typedef char check_size_ccSysMenuItemPush[sizeof(ccSysMenuItemPush) == 0x1c ? 1 : -1];

class ccSysMenuItemOnOff : public ccSysMenuItem {
public:
    /* 0x18 */ unsigned char sw;

    ccSysMenuItemOnOff();
    int MenuFunc();
}; /* size 0x1c */
#ifdef __MWERKS__
typedef char check_size_ccSysMenuItemOnOff[sizeof(ccSysMenuItemOnOff) == 0x1c ? 1 : -1];
#endif

class ccSysMenuItemSel : public ccSysMenuItem {
public:
    /* 0x18 */ char** swmes;
    /* 0x1C */ unsigned char swnum;
    /* 0x1D */ unsigned char sw;
    /* 0x20 */ void* func;

    ccSysMenuItemSel();
    int MenuFunc();
}; /* size 0x24 */
typedef char check_size_ccSysMenuItemSel[sizeof(ccSysMenuItemSel) == 0x24 ? 1 : -1];

class ccPadActCtrl {
public:
    /* 0x00 */ unsigned short time;
    /* 0x02 bit 0 */ unsigned char issue : 1;
    /* 0x02 bit 1 */ unsigned char act0 : 1;
    /* 0x03 */ unsigned char act1;
}; /* size 0x4 */
typedef char check_size_ccPadActCtrl[sizeof(ccPadActCtrl) == 0x4 ? 1 : -1];

class ccPad {
public:
    /* 0x00 */ u_long128* dmaBuff;
    /* 0x04 */ int status;
    /* 0x08 */ unsigned char data[32];
    /* 0x28 */ unsigned char actData[6];
    /* 0x2E */ unsigned char actFlag;
    /* 0x2F */ unsigned char actCtrlNum;
    /* 0x30 */ ccPadActCtrl actCtrl[4];
    /* 0x40 */ unsigned char actErr;
    /* 0x41 */ unsigned char press;
    /* 0x42 */ unsigned char id;
    /* 0x43 */ unsigned char connect;
    /* 0x44 */ unsigned char repeatCnt;
    /* 0x45 */ signed char retry;
    /* 0x46 */ unsigned char port;
    /* 0x47 */ unsigned char slot;
    /* 0x48 */ unsigned char powL;
    /* 0x49 */ unsigned char powR;
    /* 0x4C */ float dircL;
    /* 0x50 */ float dircR;
    /* 0x54 */ unsigned char pow[12];
    /* 0x60 */ unsigned int directSave;
    /* 0x64 */ unsigned int direct;
    /* 0x68 */ unsigned int push;
    /* 0x6C */ unsigned int unpush;
    /* 0x70 */ unsigned int repeat;
#ifdef VERSION_PAL
    /* 0x78 */ slong connectCnt;
#endif

    static unsigned char actuaterSw;
    void Init(unsigned char _port, unsigned char _slot);
    void Ctrl();
    void SetActuater(int act0, int act1, int time);
    void Read();
}; /* size 0x74, PAL 0x80 */
#ifdef VERSION_PAL
typedef char check_size_ccPad[sizeof(ccPad) == 0x80 ? 1 : -1];
#else
typedef char check_size_ccPad[sizeof(ccPad) == 0x74 ? 1 : -1];
#endif

class ccFBTex {
public:
    /* 0x00 */ ccFBTex* next;
    /* 0x04 */ ccFBTex* back;
    /* 0x08 */ int adrs;
    /* 0x0C */ int size;
    /* 0x10 */ signed short type;
    /* 0x12 */ signed short pad0;
}; /* size 0x14 */
typedef char check_size_ccFBTex[sizeof(ccFBTex) == 0x14 ? 1 : -1];

class ccFBSwapTbl {
public:
    /* 0x00 */ ccFBSwapTbl* next;
    /* 0x04 */ unsigned int num;
    /* 0x08 */ ccFBTex* tbl[1];
}; /* size 0xc */

class ccBltGrpTex {
public:
    /* 0x00 */ char* ccsName;
    /* 0x04 */ char* texName;
}; /* size 0x8 */

class ccBltGrpTbl {
public:
    /* 0x00 */ ccBltGrpTex* texTbl;
    /* 0x04 */ ccBltGrp* bltGrp;
}; /* size 0x8 */

class ccFBPage {
public:
    /* 0x00 */ signed short adrs;
    /* 0x02 */ signed short count;
}; /* size 0x4 */
typedef char check_size_ccFBPage[sizeof(ccFBPage) == 0x4 ? 1 : -1];

class ccFrameBuffer {
public:
    /* 0x00 */ ccFBTex root;
    /* 0x14 */ ccFBTex free;
    /* 0x28 */ ccFBTex page;
    /* 0x3C */ ccFBSwapTbl* swapTblRoot;
    /* 0x40 */ unsigned int bltGrpNum;
    /* 0x44 */ ccBltGrpTbl* bltGrpTbl;
    /* 0x48 */ ccFBPage fbPage[512];
    /* 0x848 */ ccBltGrpChunk* bltGrpChunkRoot;

    ccFrameBuffer();
}; /* size 0x84c */
typedef char check_size_ccFrameBuffer[sizeof(ccFrameBuffer) == 0x84c ? 1 : -1];

class ccFSAAInfo {
public:
    /* 0x00 */ tGS_DISPLAY1 display1;
    /* 0x08 */ tGS_DISPFB1 dispfb1;
}; /* size 0x10 */
typedef char check_size_ccFSAAInfo[sizeof(ccFSAAInfo) == 0x10 ? 1 : -1];

class ccSystem {
public:
    /* 0x00 */ int frameRate;
    /* 0x04 */ int frameRateCnt;
    /* 0x08 */ unsigned short cpuPcount;
    /* 0x0A */ unsigned short vif1Pcount;
    /* 0x0C */ unsigned short screenW;
    /* 0x0E */ unsigned short screenH;
    /* 0x10 */ unsigned short displayH;
    /* 0x14 */ float screenAspect;
    /* 0x18 */ unsigned int bgColor;
    /* 0x1C */ signed short gsDisplayDx;
    /* 0x1E */ signed short gsDisplayDy;
    /* 0x20 */ signed short gsDisplayDxOffs;
    /* 0x22 */ signed short gsDisplayDyOffs;
    /* 0x24 */ char* dataFileDir;
    /* 0x28 */ unsigned char rootMenuFlag;
    /* 0x2C */ ccSysMenu rootMenu;
    /* 0x50 */ ccSysSubMenu systemMenu;
    /* 0x78 */ ccSysMenuItemPush memmapMenuItem;
    /* 0x94 */ ccSysMenuItemOnOff loadMenuItem;
    /* 0xB0 */ ccSysMenuItemOnOff stillMenuItem;
    /* 0xCC */ ccSysMenuItemSel memMenuItem;
    /* 0xF0 */ ccSysSubMenu modelMenu;
    /* 0x118 */ ccSysMenuItemOnOff bboxMenuItem;
    /* 0x134 */ ccDrawPacket* sysPacket;
    /* 0x140 */ ccLayer debugLayer;
    /* 0x180 */ ccLayer stillLayer;
    /* 0x1C0 */ _sceDmaTag* sendTagDMAOld;
    /* 0x1C4 */ _sceDmaTag* sendTagDMA1;
    /* 0x1C8 */ _sceDmaTag* rootTagDMA1;
    /* 0x1D0 */ sceDmaTag rootTagBuff[2][4];
    /* 0x250 */ unsigned char stillFlag;
    /* 0x251 */ unsigned char pMeterSW;
    /* 0x252 */ unsigned char memStatusSW;
    /* 0x253 */ unsigned char pad0[2];
    /* 0x258 */ unsigned int spadCallAdrs;
    /* 0x25C */ upointer spadAdrs;
    /* 0x260 */ upointer spadWork;
    /* 0x264 */ unsigned char spadSw;
    /* 0x268 */ ccPad pad[2];
    /* 0x350, PAL 0x368 */ int padfd;
    /* 0x354, PAL 0x36C */ unsigned int tick;
    /* 0x358, PAL 0x370 */ unsigned int count;
    /* 0x35C, PAL 0x374 */ ccFrameBuffer frameBuffer;
    /* 0xBA8, PAL 0xBC0 */ unsigned int texBase;
    /* 0xBAC, PAL 0xBC4 */ unsigned int fbuffAdrs[2];
    /* 0xBB4, PAL 0xBCC */ unsigned int zbuffAdrs;
    /* 0xBB8, PAL 0xBD0 */ unsigned int sbuffAdrs;
    /* 0xBBC, PAL 0xBD4 */ unsigned int buffEndAdrs;
    /* 0xBC0, PAL 0xBD8 */ unsigned char fbuffType;
    /* 0xBC1, PAL 0xBD9 */ unsigned char zbuffType;
    /* 0xBC2, PAL 0xBDA */ unsigned char sbuffType;
    /* 0xBC3, PAL 0xBDB */ unsigned char zbuffSw;
    /* 0xBC4, PAL 0xBDC */ unsigned char sbuffSw;
    /* 0xBC5, PAL 0xBDD */ unsigned char field;
    /* 0xBC6, PAL 0xBDE */ char pad1[2];
    /* 0xBC8, PAL 0xBE0 */ ulong zbuf_1;
    /* 0xBD0, PAL 0xBE8 */ unsigned short changeScreen_w;
    /* 0xBD2, PAL 0xBEA */ unsigned short changeScreen_h;
    /* 0xBD4, PAL 0xBEC */ signed char changeScreen_hf;
    /* 0xBD5, PAL 0xBED */ unsigned char vblankMode;
    /* 0xBD6, PAL 0xBEE */ unsigned char harfMode;
    /* 0xBD7, PAL 0xBEF */ unsigned char noendThreadCnt;
    /* 0xBD8, PAL 0xBF0 */ unsigned char page;
    /* 0xBE0, PAL 0xC00 */ sceGsDBuff db;
    /* 0xE10, PAL 0xE30 */ ccFSAAInfo fsaaInfo[2];
    /* 0xE30, PAL 0xE50 */ ccDrawPacket stillDL;

    void Ctrl();
    void Init();
    void RefrashDMA();
    void SendDMA();
    void SetDisplayOffset(int x, int y);
    void SwapDoubleBuffer(int l_page);
    void SetFrameRate(int frame);
    int GetFrameRate();
    void SetScreenMode(unsigned short w, unsigned short h, unsigned int hf);
    void SetScreenModeMain();

    void SetClearColor(unsigned int c)
    {
        bgColor = c;
        *(ulong*)&db.clear0.rgbaq = *(ulong*)&db.clear1.rgbaq = (ulong)(bgColor | 0x80000000) | ((ulong)0x3F800000 << 32);
    }
}; /* size 0xe40, PAL 0xe60 */
#ifdef __MWERKS__
#ifdef VERSION_PAL
typedef char check_size_ccSystem[sizeof(ccSystem) == 0xe60 ? 1 : -1];
#else
typedef char check_size_ccSystem[sizeof(ccSystem) == 0xe40 ? 1 : -1];
#endif
#endif

extern ccSystem* ccSys;
extern sceVu0FVECTOR ccDefAmbientColor;
extern sceVu0FVECTOR ccDefLightColor;
extern sceVu0FVECTOR ccDefBlackColor;
extern float col255to1Vector[4];
extern float FZeroVector[4];
extern float FZeroPosition[4];

void InitCCSys();

void ccSetColor(float* vec, unsigned int col, float rate);

int ccGetTexBuffSizeSub(unsigned char psm, unsigned short w, unsigned short h);
signed short ccGetBuffAdrs(unsigned char type, short fx, short fy);
signed short ccGetPageAdrs(unsigned char type, short fx, short fy);

// Free by restoring spadAdrs
inline void* ccSpadAlloc(int size)
{
    void* p;

    size = (size + 15) & ~15;
    p = (void*)ccSys->spadAdrs;
    ccSys->spadAdrs += size;
    return p;
}

#ifndef VERSION_JP
static inline char* ccSysMenuDash()
{
    return "----";
}
#endif

inline ccSysMenuItem::ccSysMenuItem()
{
    x = 0;
    y = 0;
    event = 0;
    status = 0;
    next = 0;
#ifdef VERSION_JP
    name = "----";
#else
    name = ccSysMenuDash();
#endif
}

inline ccSysMenu::ccSysMenu()
{
    x = 0;
    y = 0;
    event = 0;
    status = 0;
    next = 0;
#ifdef VERSION_JP
    name = "----";
#else
    name = ccSysMenuDash();
#endif
    root = 0;
    activeItem = 0;
    itemMax = 0;
}

inline ccSysSubMenu::ccSysSubMenu()
{
    x = 0;
    y = 0;
    event = 0;
    status = 0;
    next = 0;
#ifdef VERSION_JP
    name = "----";
#else
    name = ccSysMenuDash();
#endif
    root = 0;
    activeItem = 0;
    itemMax = 0;
    flag = 0;
}

inline ccSysMenuItemPush::ccSysMenuItemPush()
{
    x = 0;
    y = 0;
    event = 0;
    status = 0;
    next = 0;
#ifdef VERSION_JP
    name = "----";
#else
    name = ccSysMenuDash();
#endif
}

inline ccSysMenuItemOnOff::ccSysMenuItemOnOff()
{
    x = 0;
    y = 0;
    event = 0;
    status = 0;
    next = 0;
#ifdef VERSION_JP
    name = "----";
#else
    name = ccSysMenuDash();
#endif
    sw = 0;
}

inline ccSysMenuItemSel::ccSysMenuItemSel()
{
    x = 0;
    y = 0;
    event = 0;
    status = 0;
    next = 0;
#ifdef VERSION_JP
    name = "----";
#else
    name = ccSysMenuDash();
#endif
    sw = 0;
    swnum = 0;
    swmes = 0;
    func = 0;
}

extern ccChunkIndex nullClutIndex;
extern ccChunkIndex nullTexIndex;

#endif
