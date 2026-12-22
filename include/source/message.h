#line 2 "D:\\usr\\RpgUS\\prog\\source\\message.h"
#ifndef MESSAGE_H
#define MESSAGE_H

#include "libvu0.h"

class ccEvMsgData;
class ccKanji;
class ccLayer;
class ccMenuWindow;

class ccMsgData {
public:
    /* 0x00 */ int emode;
    /* 0x04 */ ccMsgData* chain;
    /* 0x08 */ char* str[4];
}; /* size 0x18 */
typedef char check_size_ccMsgData[sizeof(ccMsgData) == 0x18 ? 1 : -1];

class ccMessage {
public:
    /* 0x00 */ ccMenuWindow* window;
    /* 0x04 */ ccKanji* kanji[4];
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
    /* 0x3C */ char* name;
    /* 0x40 */ ccLayer* layer;
    /* 0x44 */ void* data;
    /* 0x48 */ ccMsgData msg;
    /* 0x60 */ char msgStr[4][73];
    /* 0x184 */ float dx;
    /* 0x188 */ float dy;
    /* 0x18C */ int ln;
    /* 0x190 */ int grpNum;
    /* 0x194 */ int msgNum;

    ccMessage();
    ~ccMessage();
    void Disp();
    void Close();
#ifdef VERSION_JP
    void CloseInstatnt();
#else
    void CloseInstant();
#endif
    void SetMsg(ccMsgData* m, char* n);
    void Open(ccMsgData* m, char* n, int grp, int msgnum);
    void Change(ccMsgData* m, char* n, int grp, int msgnum);
    void SetMsg(ccEvMsgData* m, char* n);
    void Open(ccEvMsgData* m, char* n, int grp, int msgnum);
    void Change(ccEvMsgData* m, char* n, int grp, int msgnum);
    int Check(int chk);
    void DispMsg(ccMsgData* m, char* n);
    void DispMsg(ccEvMsgData* m, char* n);
    void SetInfo(char** mc);
    void OpenInfo(char* m0, char* m1, char* m2, char* m3, int grp, int msgnum);
    void ChangeInfo(char* m0, char* m1, char* m2, char* m3, int grp, int msgnum);

#ifndef VERSION_US
    void ChangeInfoNw(char* m0, char* m1, char* m2, char* m3, int g, int n)
    {
        ChangeInfo(m0, m1, m2, m3, g, n);
        windowStatus = 0;
        windowAlpha = 0;
    }
#endif
    void ChangeEpitaph(char* m0, char* m1, char* m2);
    void DispInfo(char* m0, char* m1, char* m2, char* m3);

    void SetDispPos(float x, float y)
    {
        dx = x;
        dy = y;
    }
}; /* size 0x198 */
typedef char check_size_ccMessage[sizeof(ccMessage) == 0x198 ? 1 : -1];

class ccEvMsgData {
public:
    /* 0x00 */ int emode;
    /* 0x04 */ char* name;
    /* 0x08 */ char* str;
    char* GetName()
    {
        return name;
    }
}; /* size 0xc */
typedef char check_size_ccEvMsgData[sizeof(ccEvMsgData) == 0xc ? 1 : -1];

class ccChar;
class ccSprite;

class ccChatMsg {
public:
    /* 0x000 */ ccSprite* window;
    /* 0x004 */ ccKanji* chat[4];
    /* 0x014 */ char data[4][71];
    /* 0x130 */ signed short cf[4];
    /* 0x138 */ signed short cn[4];
    /* 0x140 */ ccChar* chatChar[4];
    /* 0x150 */ ccLayer* layer;
    /* 0x160 */ sceVu0IVECTOR scope[4];

    ccChatMsg();
    ~ccChatMsg();
    void Disp(int t);
    void CheckScope();
    int OpenChat(ccChar* c, char* m);
    void CloseChat();
    void DrawWindow(int h, int v, int n, int col, int a);
}; /* size 0x1a0 */
typedef char check_size_ccChatMsg[sizeof(ccChatMsg) == 0x1a0 ? 1 : -1];

#ifdef VERSION_PAL
// Button icon met in a message string; ccMessage::Disp draws it once its text has been shown
class ccButtonIcon {
public:
    /* 0x00 */ int button;
    /* 0x04 */ int x;
    /* 0x08 */ int y;
    /* 0x0C */ void* str;
    /* 0x10 */ int index;
    /* 0x18 */ slong disp;
}; /* size 0x20 */

void ccSetButtonIcon(int button, int x, int y, void* str, int index);
void ccDispButtonIcon(void* str, int index);
#endif

extern ccMessage* ccMsg;
extern ccChatMsg* ccChat;

inline void SetCursol(ccMessage* m, int c)
{
    m->cursol = c;
}

#endif
