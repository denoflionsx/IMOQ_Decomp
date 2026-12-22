#line 2 "D:\\usr\\RpgUS\\prog\\source\\sdmng.h"
#ifndef SDMNG_H
#define SDMNG_H

class ccItemList;
class ccEquipment;
class ccSpcParam;
class ccTscb;

// Low 12 bits of ccSaveSys::result, in saveSysMsg order.
// 0x3000 waits for acknowledgement and 0x8000 opens a yes/no prompt.
enum SaveMessage {
    SAVE_NO_CARD_1 = 5,
#ifndef VERSION_JP
    SAVE_NO_CARD_2,
#endif
    SAVE_WRONG_CARD,
    SAVE_CARD_FULL,
    SAVE_SPACE_REQUIRED,
    SAVE_UNFORMATTED,
    SAVE_CONFIRM_FORMAT,
    SAVE_NO_DIRECTORY,
    SAVE_SELECT_CARD,

    SAVE_SELECT_LOAD = SAVE_SELECT_CARD + 3,
    SAVE_CONFIRM_LOAD,
    SAVE_CONFIRM_IMPORT,
    SAVE_READING_1,
#ifndef VERSION_JP
    SAVE_READING_2,
#endif
    SAVE_IMPORTING_1,
#ifndef VERSION_JP
    SAVE_IMPORTING_2,
#endif
    SAVE_READ_DONE,
    SAVE_READ_FAILED,
    SAVE_SELECT_WRITE,
    SAVE_WRITING_1,
#ifndef VERSION_JP
    SAVE_WRITING_2,
#endif
    SAVE_WRITE_DONE,
    SAVE_WRITE_FAILED,
    SAVE_CONFIRM_NEW,
    SAVE_CONFIRM_OVERWRITE,
    SAVE_FORMATTING_1,
#ifndef VERSION_JP
    SAVE_FORMATTING_2,
#endif
    SAVE_CARD_FORMATTED,
    SAVE_FORMAT_FAILED,
    SAVE_CREATING_DIRECTORY_1,
#ifndef VERSION_JP
    SAVE_CREATING_DIRECTORY_2,
#endif
    SAVE_DIRECTORY_CREATED,
    SAVE_DIRECTORY_FAILED,

    SAVE_BOOT_NO_CARD,
    SAVE_BOOT_CARD_FULL,
#ifdef VERSION_PAL
    SAVE_BOOT_CARD_FULL_1,
    SAVE_BOOT_CARD_FULL_2,
#endif
    SAVE_WARN_CLEAR_INFECTION,
    SAVE_OVERWRITE_CLEAR_INFECTION,
    SAVE_WARN_CLEAR_MUTATION,
    SAVE_OVERWRITE_CLEAR_MUTATION,
    SAVE_WARN_CLEAR_OUTBREAK,
    SAVE_OVERWRITE_CLEAR_OUTBREAK,
    SAVE_WARN_CLEAR_QUARANTINE,
    SAVE_OVERWRITE_CLEAR_QUARANTINE,
    SAVE_MISSING_INFECTION,
    SAVE_CREATE_INFECTION,
    SAVE_MISSING_MUTATION,
    SAVE_CREATE_MUTATION,
    SAVE_MISSING_OUTBREAK,
    SAVE_CREATE_OUTBREAK,
    SAVE_MISSING_QUARANTINE,
    SAVE_CREATE_QUARANTINE,
    SAVE_LOAD_UNFORMATTED,
    SAVE_LOAD_MISSING_INFECTION,
    SAVE_LOAD_MISSING_MUTATION,
    SAVE_LOAD_MISSING_OUTBREAK,
    SAVE_LOAD_MISSING_QUARANTINE,
    SAVE_DATA_CORRUPT,
    SAVE_MESSAGE_COUNT,
};

class ccSaveDataInfo {
public:
    /* 0x00 */ char status;
    /* 0x01 */ char level;
    /* 0x02 */ char clearFlag;
    /* 0x03 */ char parodyFlag;
    /* 0x04 */ char name[18];
    /* 0x16 */ unsigned short sum;
    /* 0x18 */ int playtime;
}; /* size 0x1c */
typedef char check_size_ccSaveDataInfo[sizeof(ccSaveDataInfo) == 0x1c ? 1 : -1];

class ccSaveSys {
public:
    /* 0x000 */ ccSaveDataInfo info[12];
    /* 0x150 */ ccSaveDataInfo infoPrev[12];
    /* 0x2A0 */ int port;
    /* 0x2A4 */ int fileNum;
    /* 0x2A8 */ int result;
    /* 0x2AC */ int proccess;
    /* 0x2B0 */ int operate;
    /* 0x2B4 */ ccTscb* tscb;

    int GetPort()
    {
        return port;
    }

    int GetFileNum()
    {
        return fileNum;
    }

    int GetResult()
    {
        return result;
    }

    int GetProccess()
    {
        return proccess;
    }

    ccSaveDataInfo* GetInfo(int n)
    {
        return &info[n];
    }

    ccSaveDataInfo* GetInfoPrev(int n)
    {
        return &infoPrev[n];
    }

    void InitInfo();
    int CheckRightInfo(ccSaveDataInfo* inf);
    void BootCheckProccess();
#ifndef VERSION_US
    int ClearFlagCheck();
#endif
    void MainProccess();
    ccSaveSys();
    void StartReq(int op);
    void EndReq();
    void SlotSelectReq();
    void LoadInfoReq(int pn);
    void LoadInfoPrevReq(int pn);
    void LoadSelectReq();
    void LoadDataReq(int fn);
    void LoadDataPrevReq(int fn);
    void SaveSelectReq();
    void SaveDataReq(int fn);
    void BootCheckReq();
    void NextProccess(int sel);
    char* GetMessage(int pn);
}; /* size 0x2b8 */
typedef char check_size_ccSaveSys[sizeof(ccSaveSys) == 0x2b8 ? 1 : -1];

extern ccSaveSys* saveSys;

void ccChangeEquipment(ccEquipment* eq, short* sl, int type, int e, ccSpcParam* d);
char* ccGetItemComment(int category, int id);
int ccGetItemTradeRate(short* tbl, int category, int id);
int ccGetItemEditCode(int code);

#ifndef VERSION_JP
extern short f_limitTbl[];
#endif

void ccAddSkill(short* sl, int n);
int ccCheckSkillCount(ccEquipment* eq, int sn, ccSpcParam* d);
void ccDelSkill(short* sl, int n);
int ccGetEquipmentNum(ccEquipment* eq, int type);

char* ccGetItemName(int category, int id);
char* ccGetItemName(ccItemList* il);
int ccGetItemIcon(int category, int id);
int ccGetItemIcon(ccItemList* il);
int ccGetItemPrice(int category, int id);
int ccGetItemPrice(ccItemList* il);

#ifdef VERSION_PAL
extern slong mcFormatted;
#endif

#endif
