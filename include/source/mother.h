// The game's top-level state machine (source/mother.cpp). Generated from the
// game's DWARF info by tools/dwarf_class.py.
#ifndef MOTHER_H
#define MOTHER_H


class ccLayer;
class ccScFade;

class ccGame {  // size 0x88
public:
    /* 0x00 */ int status;
    /* 0x04 */ int request[4];
    /* 0x14 */ int area;
    /* 0x18 */ int areaPrev;
    /* 0x1C */ int server;
    /* 0x20 */ int town;
    /* 0x24 */ int field;
    /* 0x28 */ int dungeon;
    /* 0x2C */ int floor;
    /* 0x30 */ int block;
    /* 0x34 */ int serverPrev;
    /* 0x38 */ int townPrev;
    /* 0x3C */ int fieldPrev;
    /* 0x40 */ int dungeonPrev;
    /* 0x44 */ int floorPrev;
    /* 0x48 */ int blockPrev;
    /* 0x4C */ int enableReset;
    /* 0x50 */ int setupMode;
    /* 0x54 */ int gametype;
    /* 0x58 */ int inBattle;
    /* 0x5C */ int inBattleCnt;
    /* 0x60 */ float inBattleDist;
    /* 0x64 */ int gameCnt[3];
    /* 0x70 */ int gameCntTotal;
    /* 0x74 */ int gameCntStop;
    /* 0x78 */ int areaLevel;
    /* 0x7C */ int pauseFlag;
    /* 0x80 */ ccLayer *layer;
    /* 0x84 */ ccScFade *fade;

    ccGame();  // inline in source/mother.cpp
    void Init();
    void ChangeRequest(int num, int sf);
    void InitScene();
    void ChangeScene(int a, int t, int fd, int d, int f, int b);
    void ChangeArea(int a, int n);
    int CheckSceneReplace();
    int CompArea();
    int CompTown();
    int CompField();
    int CompDungeon();
    void SetInBattle(int n);
    // Inline accessor: reading the area through it keeps the full-word load
    // the game has before a halfword store. The name is ours.
    int GetArea() { return area; }
    // Inline accessor: as an argument it loads before the plain ones
    // (source/mother.cpp ccThExecuteStream). The name is ours.
    int GetField() { return field; }
};
typedef char check_size_ccGame[sizeof(ccGame) == 0x88 ? 1 : -1];

// volumeNum is in mother.cpp's .data, not small data: other files address it
// with lui/lw, which this section attribute reproduces.
extern int volumeNum __attribute__((section(".data")));
extern unsigned char ResetOpFlg;
extern ccGame* game;

#endif
