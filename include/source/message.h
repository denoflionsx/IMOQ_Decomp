// Message windows (source/message.cpp). Generated from the game's DWARF info
// by tools/dwarf_class.py.
#ifndef MESSAGE_H
#define MESSAGE_H

class ccEvMsgData;
class ccKanji;
class ccLayer;
class ccMenuWindow;

class ccMsgData {  // size 0x18
public:
    /* 0x00 */ int emode;
    /* 0x04 */ ccMsgData *chain;
    /* 0x08 */ char *str[4];
};
typedef char check_size_ccMsgData[sizeof(ccMsgData) == 0x18 ? 1 : -1];

class ccMessage {  // size 0x198
public:
    /* 0x00 */ ccMenuWindow *window;
    /* 0x04 */ ccKanji *kanji[4];
    /* 0x14 */ signed short sf[4];
    /* 0x1C */ signed short kanjiStatus;
    /* 0x1E */ signed short windowStatus;
    /* 0x20 */ signed short mode;
    /* 0x22 */ signed short type;
    /* 0x24 */ signed short cursol;
    /* 0x26 */ signed short strCnt;
    /* 0x28 */ signed short strLine;
    /* 0x2A */ signed short strClm[4];
    /* 0x32 */ signed short kanjiAlpha;
    /* 0x34 */ signed short windowAlpha;
    /* 0x36 */ signed short select;
    /* 0x38 */ signed short waitCnt;
    /* 0x3A */ signed short waitCloseCnt;
    /* 0x3C */ char *name;
    /* 0x40 */ ccLayer *layer;
    /* 0x44 */ void *data;
    /* 0x48 */ ccMsgData msg;
    /* 0x60 */ char msgStr[4][73];
    /* 0x184 */ float dx;
    /* 0x188 */ float dy;
    /* 0x18C */ int ln;
    /* 0x190 */ int grpNum;
    /* 0x194 */ int msgNum;

    void Open(ccEvMsgData* m, char* n, int grp, int msgnum);
    int Check(int chk);
};
typedef char check_size_ccMessage[sizeof(ccMessage) == 0x198 ? 1 : -1];

class ccEvMsgData {  // size 0xc
public:
    /* 0x00 */ int emode;
    /* 0x04 */ char *name;
    /* 0x08 */ char *str;
};
typedef char check_size_ccEvMsgData[sizeof(ccEvMsgData) == 0xc ? 1 : -1];

extern ccMessage* ccMsg;

#endif
