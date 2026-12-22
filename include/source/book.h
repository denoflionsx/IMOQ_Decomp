#line 2 "D:\\usr\\RpgUS\\prog\\source\\book.h"
#ifndef BOOK_H
#define BOOK_H

#include "source/ccSaveData.h"
#include "source/menuwin.h"
#include "source/message.h"
#include "system/font.h"
#include "system/sprite.h"
#include "system/syslayer.h"

class CHARINFO {
public:
    /* 0x00 */ char name[32];
    /* 0x20 */ int tradeNum;
    /* 0x24 */ int isFriend;
    /* 0x28 */ int isOnline;
    /* 0x2C */ ccItemList item[16];
    /* 0x6C */ int friendship;
    /* 0x70 */ int partyTime;
    /* 0x74 */ int present;
}; /* size 0x78 */
typedef char check_size_CHARINFO[sizeof(CHARINFO) == 0x78 ? 1 : -1];

class ENEMYINFO {
public:
    /* 0x00 */ char name[32];
    /* 0x20 */ int killCnt;
}; /* size 0x24 */
typedef char check_size_ENEMYINFO[sizeof(ENEMYINFO) == 0x24 ? 1 : -1];

class BOOKITEM {
public:
    /* 0x00 */ int cnt;
    /* 0x04 */ int category;
    /* 0x08 */ int item;
}; /* size 0xC */
typedef char check_size_BOOKITEM[sizeof(BOOKITEM) == 0xC ? 1 : -1];

class BOOKITEMDATA {
public:
    /* 0x00 */ int category;
    /* 0x04 */ int item;
}; /* size 0x8 */
typedef char check_size_BOOKITEMDATA[sizeof(BOOKITEMDATA) == 0x8 ? 1 : -1];

class SCROLL_INFO {
public:
    /* 0x00 */ int pageIndexNum;
    /* 0x04 */ int pageIndex;
    /* 0x08 */ int allIndexNum;
    /* 0x0C */ int allIndex;
    /* 0x10 */ int pageTop;
}; /* size 0x14 */
typedef char check_size_SCROLL_INFO[sizeof(SCROLL_INFO) == 0x14 ? 1 : -1];

class BOOK {
public:
    /* 0x0000 */ int type;
    /* 0x0004 */ ccMask* bg;
    /* 0x0008 */ ccMenuWindow* win;
    /* 0x000C */ ccMenuWindow* button;
    /* 0x0010 */ ccLayer* buttonLayer;
    /* 0x0014 */ ccKanji* title;
    /* 0x0018 */ ccKanji* msg[140];
    /* 0x0248 */ int sel;
#ifdef VERSION_JP
    /* 0x024C */ CHARINFO charData[68];
#else
    /* 0x024C */ CHARINFO charData[77];
#endif
    /* 0x2664, JP 0x222C */ ENEMYINFO enemyData[303];
    /* 0x5100, JP 0x4CC8 */ int scrollTop;
    /* 0x5104, JP 0x4CCC */ int isSubWinOpen;
    /* 0x5108, JP 0x4CD0 */ int now;
    /* 0x510C, JP 0x4CD4 */ int wait;
    /* 0x5110, JP 0x4CD8 */ int msgDispFlag;
    /* 0x5114, JP 0x4CDC */ int countOver;
    /* 0x5118, JP 0x4CE0 */ int checkValue[5];
    /* 0x512C, JP 0x4CF4 */ int helpDisp;
    /* 0x5130, JP 0x4CF8 */ SCROLL_INFO scrollInfo;
    /* 0x5144, JP 0x4D0C */ int keyWait;
    /* 0x5148, JP 0x4D10 */ int curX;
    /* 0x514C, JP 0x4D14 */ int curY;
    /* 0x5150, JP 0x4D18 */ int selMax;
    /* 0x5154, JP 0x4D1C */ int cancelFlag;
#ifndef VERSION_JP
    // Set while book 8 shows its first reward message
    /* 0x5158 */ int puchigusoFlg;
#endif
    /* 0x515C, JP 0x4D20 */ int exit;

    BOOK(int t);
    ~BOOK()
    {
        int i;

        delete win;
        delete button;
        delete buttonLayer;
        delete bg;
        for (i = 0; i < 140; i++) {
            delete msg[i];
        }

        delete title;
    }

    int CheckBookLimit(int idx, int val);
    void Draw();
    void CheckItemGet();
    void PadControl();
    int BookAddItem(BOOKITEM* item);
    void GetBook01Item(BOOKITEM* itemtbl, int value, int type, int sel, int num);
    void GetBook02Item(BOOKITEM* itemtbl, int value, int type, int sel, int num);
    void GetBook03Item(BOOKITEM* itemtbl, int value, int type, int sel, int num);
    void GetBook04Item(BOOKITEM* itemtbl, int value, int type, int sel, int num);
    void GetBook05Item(BOOKITEM* itemtbl, int value, int type, int sel, int num);
    void GetBook06Item(BOOKITEM* itemtbl, int value, int type, int sel, int num);
    void GetBook07Item(BOOKITEM* itemtbl, int value, int type, int sel, int num);
    void GetBook08Item(BOOKITEM* itemtbl, int value, int type, int sel, int num);
    void GetBookItem(BOOKITEM* itemtbl, int value, int type, int sel);
    void Disp01();
    void CheckItemGet01();
    void PadControl01();
    void CheckItemGet02();
    void PadControl02();
    void CheckItemGet03();
    void PadControl03();
    void CheckItemGet04();
    void PadControl04();
    void PadControl05();
    void CheckItemGet05();
    void CheckItemGet06();
    void PadControl06();
    void CheckItemGet07();
    void CheckItemGet08();
    void PadControl07();
    void PadControl08();
    void Disp02();
    void Disp03();
    void Disp04();
    void Disp05();
    void Disp06();
    void Disp07();
    void Disp08();
}; /* size 0x5160, JP 0x4D24 */
#ifdef VERSION_JP
typedef char check_size_BOOK[sizeof(BOOK) == 0x4D24 ? 1 : -1];
#else
typedef char check_size_BOOK[sizeof(BOOK) == 0x5160 ? 1 : -1];
#endif

extern BOOK* book;

void ccThBook(void* data);

extern int BookOfs[24];
extern char* bookBgmAdd;
extern char* bookItemAddMsg;
extern char* bookMovieAdd;
extern char* bookWallPaperAdd;

#endif
