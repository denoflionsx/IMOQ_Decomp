#ifndef DATACONTROL_H
#define DATACONTROL_H

#include "source/cur_xy.h"

class ccKanji;
class ccLayer;
class ccMask;
class ccSaveDataInfo;

class Data_Control {
public:
    /* 0x04 */ int m_tempPN;
    /* 0x08 */ signed short m_ImportVolume;
    /* 0x0A */ signed short m_pri;
    /* 0x0C */ unsigned char m_LoadFlg;
    /* 0x10 */ int m_Mask;
    /* 0x14 */ unsigned char m_StratProc;
    /* 0x18 */ int m_SlotProc;
    /* 0x1C */ signed short m_Max;
    /* 0x1E */ signed short m_Min;
    /* 0x20 */ int m_SW;
    /* 0x24 */ int m_SlotNO;
    /* 0x28 */ int m_DataNO;
    /* 0x2C */ signed short m_CurNo;
    /* 0x2E */ signed short m_dialog;
    /* 0x30 */ signed short m_Pushflg;
    /* 0x32 */ signed short m_Pushcnt;
    /* 0x34 */ signed short m_RepeatCount;
    /* 0x38 */ int m_hi;
    /* 0x3C */ ccLayer* m_KanjiLayer;
    /* 0x40 */ ccKanji* m_KanjiSlot;
    /* 0x44 */ ccKanji* m_KanjiData;
    /* 0x48 */ ccKanji* m_KanjiInfo;
    /* 0x4C */ ccKanji* m_KanjiDia;
    /* 0x50 */ ccKanji* m_MEMORYCARD;
    /* 0x54 */ ccKanji* m_KanjiPar;
    /* 0x58 */ ccMask* m_Cur;
    /* 0x5C */ int Slot_X;
    /* 0x60 */ int Slot_Y;
    /* 0x64 */ int Data_X;
    /* 0x68 */ int Data_Y;
    /* 0x6C */ int Info_X;
    /* 0x70 */ int Info_Y;
    /* 0x74 */ int Par_X;
    /* 0x78 */ int Par_Y;
    /* 0x7C */ CUR_XY m_CurXY;
    /* 0x84 */ unsigned char m_SelInitFlg;
    /* 0x85 */ unsigned char m_ExFlg;
    /* 0x88 */ ccSaveDataInfo* m_infoState;

    Data_Control();
    virtual ~Data_Control();
    virtual void Main();
    virtual void Init();
    virtual void Delete();
    int Slot_Select();
    int SlotStateData();
    int Data_Select();
    void LoadData();
    void DispButton(int dx, int dy);
    void TimeAlphaCurDraw(int x, int y, int Modeflg);
    void InfoMessage(int pn, bool FLG);
    void YesNoDialogue(int dialog, bool FLG);
    void WriteDataList();
    void SetLoadPar(ccSaveDataInfo* infoState, int no);
    unsigned char CurRepeat(unsigned int key);
}; /* size 0x8c */
static_assert(sizeof(Data_Control) == 0x8c);

class DataLoad_Control : public Data_Control {
public:
    /* 0x8C */ int m_DataAct;

    DataLoad_Control();
    ~DataLoad_Control();
    int Main_Control();
}; /* size 0x90 */

class NextDataLoad_Control : public Data_Control {
public:
    /* 0x8C */ int m_DataAct;

    NextDataLoad_Control();
    ~NextDataLoad_Control();
    int Main_Control();
}; /* size 0x90 */

class BootMem_Control : public Data_Control {
public:
    /* 0x8C */ int m_DataAct;
    /* 0x90 */ int m_DrawFlg;

    BootMem_Control();
    ~BootMem_Control();
    int Main_Control();
    void BootCheck();
    void Init();
    void Delete();
}; /* size 0x94 */
static_assert(sizeof(BootMem_Control) == 0x94);

#endif
