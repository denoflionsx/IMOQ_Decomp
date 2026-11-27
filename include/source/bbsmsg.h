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
static_assert(sizeof(ccBBSMsgList) == 0x14);

class ccBBSThreadList {
public:
    /* 0x00 */ char* title;
    /* 0x04 */ ccBBSMsgList* msgList;
    /* 0x08 */ int msgNum;
}; /* size 0xc */
static_assert(sizeof(ccBBSThreadList) == 0xC);

extern ccBBSThreadList bbsThreadTbl[];
extern ccBBSThreadList bbsThreadTblP[];

int ccGetBbsThreadCount(bool parody);

#endif
