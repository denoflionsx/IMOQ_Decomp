#line 2 "D:\\usr\\RpgUS\\prog\\source\\bbsmsg.h"
#ifndef BBSMSG_H
#define BBSMSG_H

// Board post; message holds maxLines NUL-terminated lines
class ccBBSMsgList {
public:
    /* 0x00 */ int dateindex;
    /* 0x04 */ char* title;
    /* 0x08 */ char* transname;
    /* 0x0C */ int maxLines;
    /* 0x10 */ char* message;
}; /* size 0x14 */
typedef char check_size_ccBBSMsgList[sizeof(ccBBSMsgList) == 0x14 ? 1 : -1];

class ccBBSThreadList {
public:
    /* 0x00 */ char* title;
    /* 0x04 */ ccBBSMsgList* msgList;
    /* 0x08 */ int msgNum;
}; /* size 0xc */
typedef char check_size_ccBBSThreadList[sizeof(ccBBSThreadList) == 0xC ? 1 : -1];

extern ccBBSThreadList bbsThreadTbl[];
extern ccBBSThreadList bbsThreadTblP[];

#endif
