#line 2 "D:\\usr\\RpgUS\\prog\\source\\acces.h"
#ifndef SOURCE_ACCES_H
#define SOURCE_ACCES_H

#include "source/timing.h"
#include "msl_vector.h"
#include "source/rect.h"
#include "system/system.h"

class WallData;
class ccAnm;
class ccLayer;
class ccMask;
class ccKanji;
class ccTscb;

class Acces_control {
public:
    /* 0x00 */ std::vector<WallData*> wallList;
    /* 0x0C */ int pushflg;
    /* 0x10 */ int pushcnt;
    /* 0x14 */ int listNO;
    /* 0x18 */ int Numremit;
    /* 0x1C */ int WallNumber;
    /* 0x20 */ int Accesmode;
    /* 0x24 */ int wallProccess;
    /* 0x28 */ int ChangeFlg;
    /* 0x2C */ int MinMax;
    /* 0x30 */ char KillFlg;
    /* 0x34 */ ccAnm* ScrBack;
    /* 0x38 */ ccAnm* Temp;
    /* 0x3C */ RECT scrsize;
    /* 0x4C */ RECT laysize;
    /* 0x5C */ signed short RepeatCount;
    /* 0x60 */ int shiftRemit;
    /* 0x64 */ int UpRemit;
#ifndef VERSION_JP
    /* 0x68 */ unsigned char PhantomFlg;
    /* 0x69 */ char PhantomCharFlg[9];
    /* 0x74 */ ccAnm* PhantomAnm;
    /* 0x78 */ char* HideCharStr[9];
    /* 0x9C */ char* ViewCharStr[9];
#endif
    /* 0xC0, JP 0x68 */ ccKanji* kanji;
    /* 0xC4, JP 0x6C */ ccLayer* layer;
    /* 0xC8, JP 0x70 */ ccLayer* ScrLayer;
    /* 0xCC, JP 0x74 */ ccMask* mask;
    /* 0xD0, JP 0x78 */ ccMask* scrmask;
    /* 0xD4, JP 0x7C */ WallData* TempWall;
    /* 0xD8, JP 0x80 */ WallData* OldWall;
    /* 0xDC, JP 0x84 */ ccTscb* tscb;

    int MainAcces_control();
    Acces_control();
    ~Acces_control();
    void ResetData();
    void SetData();
    void ControlDataSet(ccLayer* TempLayer, ccAnm* Back, WallData* wall);
    void DelData();
    void AddWallList();
    void WallList();
    void TimeAlphaCurDraw(int x, int y, int Modeflg);
#ifndef VERSION_JP
    void CheckPhantomWall(WallData* Data);
#endif
    int ChangeWall();
    static void ccThWallLoad(void* tscbtemp);
    void DrawBack();
#ifndef VERSION_JP
    void PhantomDrawBack();
#endif
    void SetLength();
    void WriteList();
    void ListMove();

    unsigned char KeyRepeat(unsigned int key)
    {
        if (ccSys->pad[0].push & key) {
            pushflg = 1;
            return 1;
        }
        else if (ccSys->pad[0].unpush & key) {
            RepeatCount = GAME_FRAMES(30);
            pushflg = 0;
            return 0;
        }
        else if (ccSys->pad[0].repeat & key) {
            pushcnt++;
            if (pushcnt == RepeatCount) {
#ifdef VERSION_PAL
                RepeatCount = 10 * 5 / 6;
#else
                RepeatCount = 9;
#endif
                pushcnt = 2;
                return 1;
            }
        }

        return 0;
    }
}; /* size 0xe0, JP 0x88 */

#endif
