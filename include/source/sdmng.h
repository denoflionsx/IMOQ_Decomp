#ifndef SDMNG_H
#define SDMNG_H

#include "source/constants.h"

#include <span>

class ccItemList;
class ccEquipment;
class ccSpcParam;
class ccTscb;

// Low 12 bits of ccSaveSys::result, in saveSysMsg order.
// 0x3000 waits for acknowledgement and 0x8000 opens a yes/no prompt.
enum SaveMessage : int {
    SAVE_NO_CARD_1 = 5,
    SAVE_NO_CARD_2,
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
    SAVE_READING_2,
    SAVE_IMPORTING_1,
    SAVE_IMPORTING_2,
    SAVE_READ_DONE,
    SAVE_READ_FAILED,
    SAVE_SELECT_WRITE,
    SAVE_WRITING_1,
    SAVE_WRITING_2,
    SAVE_WRITE_DONE,
    SAVE_WRITE_FAILED,
    SAVE_CONFIRM_NEW,
    SAVE_CONFIRM_OVERWRITE,
    SAVE_FORMATTING_1,
    SAVE_FORMATTING_2,
    SAVE_CARD_FORMATTED,
    SAVE_FORMAT_FAILED,
    SAVE_CREATING_DIRECTORY_1,
    SAVE_CREATING_DIRECTORY_2,
    SAVE_DIRECTORY_CREATED,
    SAVE_DIRECTORY_FAILED,

    SAVE_BOOT_NO_CARD,
    SAVE_BOOT_CARD_FULL,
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
    SAVE_LOAD_MISSING_IMOQ,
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
static_assert(sizeof(ccSaveDataInfo) == 0x1c);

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
    /* 0x2B8 */ int ImportVolume = 0;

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

    int ReadSlot(int vol = imoq::kUnifiedSaveVolume);
    int WriteSlot();
    bool ReadInfo(int vol = imoq::kUnifiedSaveVolume);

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
    int ClearFlagCheck();
    void MainProccess();
    ccSaveSys();
    void StartReq(int op);
    void EndReq();
    void SlotSelectReq();
    void LoadInfoReq(int pn);
    void LoadInfoPrevReq(int pn, int volume);
    void LoadSelectReq();
    void LoadDataReq(int fn);
    void LoadDataPrevReq(int fn);
    void SaveSelectReq();
    void SaveDataReq(int fn);
    void BootCheckReq();
    void NextProccess(int sel);
    const char* GetMessage(int pn);
}; /* size 0x2bc */
static_assert(sizeof(ccSaveSys) == 0x2bc);

extern ccSaveSys* saveSys;

void ccChangeEquipment(ccEquipment* eq, std::span<short> sl, int type, int e, ccSpcParam* d);
const char* ccGetItemComment(int category, int id);
int ccGetItemTradeRate(short* tbl, int category, int id);
int ccGetItemEditCode(int code);

extern short f_limitTbl[];

void ccAddSkill(std::span<short>, int);
int ccCheckSkillCount(ccEquipment* eq, int sn, ccSpcParam* d);
void ccDelSkill(std::span<short>, int);
int ccGetEquipmentNum(ccEquipment* eq, int type);

const char* ccGetItemName(int category, int id);
const char* ccGetItemName(ccItemList* il);
int ccGetItemIcon(int category, int id);
int ccGetItemIcon(ccItemList* il);
int ccGetItemPrice(int category, int id);
int ccGetItemPrice(ccItemList* il);

#endif
