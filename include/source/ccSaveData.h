// The save data (ccSaveData) and the classes it contains. Generated from the
// game's DWARF info by tools/dwarf_class.py; each class checks its size.
// The original header name is not in the debug info.
#ifndef CCSAVEDATA_H
#define CCSAVEDATA_H

#include "libvu0.h"

class ccItemList {  // size 0x4
public:
    /* 0x00 */ signed short id;
    /* 0x02 */ char category;
    /* 0x03 */ char num;
};
typedef char check_size_ccItemList[sizeof(ccItemList) == 0x4 ? 1 : -1];

class GROWTH_PARAM {  // size 0x18
public:
    /* 0x00 */ signed short level;
    /* 0x02 */ signed short size;
    /* 0x04 */ signed short smell;
    /* 0x06 */ signed short crooked;
    /* 0x08 */ signed short cruel;
    /* 0x0A */ signed short iq;
    /* 0x0C */ signed short pure;
    /* 0x0E */ signed short type[3];
    /* 0x14 */ int foodNum;
};
typedef char check_size_GROWTH_PARAM[sizeof(GROWTH_PARAM) == 0x18 ? 1 : -1];

class ccCharBaseParam {  // size 0x24
public:
    /* 0x00 */ char *name;
    /* 0x04 */ char *ccsname;
    /* 0x08 */ int type;
    /* 0x0C */ signed short id;
    /* 0x0E */ signed short level;
    /* 0x10 */ signed short exp;
    /* 0x14 */ int gold;
    /* 0x18 */ float height;
    /* 0x1C */ float width;
    /* 0x20 */ void *msg;
};
typedef char check_size_ccCharBaseParam[sizeof(ccCharBaseParam) == 0x24 ? 1 : -1];

class ccBattleAbility {  // size 0x10
public:
    /* 0x00 */ signed short pAtk;
    /* 0x02 */ signed short pDef;
    /* 0x04 */ signed short pHit;
    /* 0x06 */ signed short pEva;
    /* 0x08 */ signed short mAtk;
    /* 0x0A */ signed short mDef;
    /* 0x0C */ signed short mHit;
    /* 0x0E */ signed short mEva;
};
typedef char check_size_ccBattleAbility[sizeof(ccBattleAbility) == 0x10 ? 1 : -1];

class ccAttribute {  // size 0xc
public:
    /* 0x00 */ signed short soil;
    /* 0x02 */ signed short water;
    /* 0x04 */ signed short fire;
    /* 0x06 */ signed short wind;
    /* 0x08 */ signed short thunder;
    /* 0x0A */ signed short dark;
};
typedef char check_size_ccAttribute[sizeof(ccAttribute) == 0xc ? 1 : -1];

class ccTolerance {  // size 0x4
public:
    /* 0x00 */ signed short spirit;
    /* 0x02 */ signed short body;
};
typedef char check_size_ccTolerance[sizeof(ccTolerance) == 0x4 ? 1 : -1];

class ccCharParamElement {  // size 0x20
public:
    /* 0x00 */ ccBattleAbility battleAbility;
    /* 0x10 */ ccAttribute attribute;
    /* 0x1C */ ccTolerance tolerance;
};
typedef char check_size_ccCharParamElement[sizeof(ccCharParamElement) == 0x20 ? 1 : -1];

class ccEquipment {  // size 0xc
public:
    /* 0x00 */ signed short head;
    /* 0x02 */ signed short body;
    /* 0x04 */ signed short arm;
    /* 0x06 */ signed short leg;
    /* 0x08 */ signed short weapon;
    /* 0x0A */ signed short shield;
};
typedef char check_size_ccEquipment[sizeof(ccEquipment) == 0xc ? 1 : -1];

class ccSpcParam {  // size 0xdc
public:
    /* 0x00 */ ccCharBaseParam base;
    /* 0x24 */ signed short maxHP;
    /* 0x26 */ signed short maxSP;
    /* 0x28 */ ccCharParamElement elm;
    /* 0x48 */ ccCharParamElement real;
    /* 0x68 */ ccCharParamElement tune;
    /* 0x88 */ ccCharParamElement temp;
    /* 0xA8 */ ccCharParamElement time;
    /* 0xC8 */ ccEquipment equipment;
    /* 0xD4 */ float velocity;
    /* 0xD8 */ signed short job;
    /* 0xDA */ signed short friendship;
};
typedef char check_size_ccSpcParam[sizeof(ccSpcParam) == 0xdc ? 1 : -1];

class ccSaveData {  // size 0x8530
public:
    /* 0x00 */ char plName[24];
    /* 0x18 */ char plRealName[24];
    /* 0x30 */ ccItemList itemList[18][40];
    /* 0xB70 */ ccItemList plItemList[99];
    /* 0xCFC */ char impItemList[320];
    /* 0xE3C */ ccItemList spcTradeList[17][16];
    /* 0x127C */ ccItemList npcTradeList[48][16];
    /* 0x1E7C */ char tpcTradeListSW[24][3];
    /* 0x1EC4 */ signed short skillList[18][20];
    /* 0x2194 */ GROWTH_PARAM growth[5];
    /* 0x220C */ char talkNum[18];
    /* 0x2220 */ int partyMemberFlag;
    /* 0x2224 */ int partyMemberCall;
    /* 0x2228 */ int partyMemberCallStore;
    /* 0x222C */ int partyMemberExp;
    /* 0x2230 */ int partyMemberSave;
    /* 0x2234 */ signed short townMoveFlag;
    /* 0x2236 */ char dtWallpaper;
    /* 0x2237 */ char dtBgm;
    /* 0x2238 */ int dtWallpaperList[3];
    /* 0x2244 */ int dtBgmList[3];
    /* 0x2250 */ int dtStrList[5];
    /* 0x2264 */ char mailList[512];
    /* 0x2464 */ signed short mailOrderList[512];
    /* 0x2864 */ char webnewsList[128];
    /* 0x28E4 */ char bbsList[128][48];
    /* 0x40E4 */ int eventEntry[160][6];
    /* 0x4FE4 */ int gateList[5][5];
    /* 0x5048 */ int gateListMark[5][5];
    /* 0x50AC */ int gateRecord[5][20];
    /* 0x523C */ int wordList[15];
    /* 0x5278 */ signed short gateOrderList[5][64];
    /* 0x54F8 */ long eventFlag[512];
    /* 0x64F8 */ char eventStatus[80];
    /* 0x6548 */ char areaBan[32][4];
    /* 0x65C8 */ int protectArea[5];
    /* 0x65DC */ int fountainRecord[100];
    /* 0x676C */ signed short fountainNum;
    /* 0x676E */ signed short erosion;
    /* 0x6770 */ char newGameFlag;
    /* 0x6771 */ char plcol;
    /* 0x6772 */ char crisis;
    /* 0x6773 */ char tactics;
    /* 0x6774 */ char timeIdolRank;
    /* 0x6775 */ char timeIdolRankStr[5][2][20];
    /* 0x683D */ char hyProccess[8][4];
    /* 0x685D */ unsigned char hyItem;
    /* 0x685E */ signed short drainCount;
    /* 0x6860 */ signed short drainEvolution;
    /* 0x6862 */ signed short areaCount;
    /* 0x6864 */ signed short circleCount;
    /* 0x6866 */ signed short circleCompleteFieldCount;
    /* 0x6868 */ signed short circleCompleteDungeonCount;
    /* 0x686A */ char pcTradeCount[77];
    /* 0x68B7 */ char enemyKillCount[313];
    /* 0x69F0 */ signed short enemyKillArea[313][4];
    /* 0x73B8 */ int partyTime[17];
    /* 0x73FC */ int spcPresent[17];
    /* 0x7440 */ signed short itemBoxCount;
    /* 0x7442 */ signed short itemObjCount;
    /* 0x7444 */ signed short symbolCount;
    /* 0x7446 */ signed short pucciFoodCount[20];
    /* 0x746E */ signed short itemIdolCount;
    /* 0x7470 */ signed short fountainCount[2];
    /* 0x7474 */ signed short inuCount[9];
    /* 0x7488 */ ccSpcParam spcParam[18];
    /* 0x8400 */ int playTime;
    /* 0x8404 */ signed short assignPADaction;
    /* 0x8406 */ signed short assignPADpersonal;
    /* 0x8408 */ signed short assignPADchat;
    /* 0x840A */ signed short assignPADoption;
    /* 0x840C */ signed short assignPADmap;
    /* 0x840E */ signed short assignPADok;
    /* 0x8410 */ signed short assignPADcancel;
    /* 0x8412 */ signed short assignPADcamIn;
    /* 0x8414 */ signed short assignPADcamOut;
    /* 0x8416 */ signed short assignPADcamReset;
    /* 0x8418 */ signed short assignPADcamMode;
    /* 0x841A */ signed short screenX;
    /* 0x841C */ signed short screenY;
    /* 0x841E */ signed short mainVol;
    /* 0x8420 */ signed short seVol;
    /* 0x8422 */ signed short bgmVol;
    /* 0x8424 */ signed short output;
    /* 0x8426 */ char lastTown;
    /* 0x8427 */ char drainDemo;
    /* 0x8428 */ char vibration;
    /* 0x8429 */ char camType;
    /* 0x842A */ char clearFlag;
    /* 0x842B */ char parodyFlag;
    /* 0x842C */ char voice;
    /* 0x842D */ char mapMode[3];
    /* 0x8430 */ char strWinMode;
    /* 0x8431 */ char cameraMode;
    /* 0x8432 */ char reserved[250];
};
typedef char check_size_ccSaveData[sizeof(ccSaveData) == 0x8530 ? 1 : -1];

extern ccSaveData* saveData;  // source/dtmenu.cpp

#endif
