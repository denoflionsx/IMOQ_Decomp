#line 2 "D:\\usr\\RpgUS\\prog\\source\\town06.h"
#ifndef TOWN06_H
#define TOWN06_H

#include "source/gimmick.h"
#include "source/roottown.h"

class ccEntry;
class ccGusoRace;
class ccTscb;

// Mutation's sixth root town, the Grunty race track.
class ROOTTOWN06 : public ROOTTOWN {
public:
    // Not yet recovered.
    /* 0x1B4 */ int unk1B4[44];
    /* 0x264 */ ccClump* bg2[5];

    ROOTTOWN06();
    ~ROOTTOWN06();
    void Draw();
    void DrawBG();
    void DrawObj();
    void DrawObj2();
    void DrawFloor();
    void DrawMap();
}; /* size 0x278 */
typedef char check_size_ROOTTOWN06[sizeof(ROOTTOWN06) == 0x278 ? 1 : -1];

// One of a race course's three flags, gimmick 0x2D.
class ccRaceFlag : public ccGimmick {
public:
    /* 0x1E0 */ int no;
    /* 0x1E4 */ int unk1E4;
    /* 0x1E8 */ int unk1E8;
    // Draw alpha, 0 to 1; the town maps scale it to their flag icons.
    /* 0x1EC */ float fadeAlpha;
    /* 0x1F0 */ unsigned char unk1F0;

    ccRaceFlag(ccEntry* ent);
    unsigned char main();
    float GetAlpha();
}; /* size 0x200 */
#ifdef __MWERKS__
typedef char check_size_ccRaceFlag[sizeof(ccRaceFlag) == 0x200 ? 1 : -1];
#endif

// A default ranking line of a race course.
class ccGusoRaceRecord {
public:
    /* 0x0 */ char* name;
    /* 0x4 */ short time;
    /* 0x6 */ short npcNum;
}; /* size 0x8 */

// A rival Grunty of a race course.
class ccGusoRaceRival {
public:
    /* 0x0 */ short npcNum;
    /* 0x2 */ short param[3];
}; /* size 0x8 */

// Flags by ccRaceFlag::no, 0 while not entered.
extern ccRaceFlag* raceFlag[3];

void ccSetRaceFlag(int no);
ccChar* ccEntryRaceFlag(ccEntry* ent);

void ccThGusoRace(ccTscb* tsm);
unsigned char ccCheckGusoRaceEnd();
unsigned char ccCheckGusoRace();
void ccInitGusoRace();
void ccStartGusoRace(int course);
// Courses are numbered from 1; each returns the course's three entries.
ccGusoRaceRecord* ccGetGusoRaceRecord(int course);
ccGusoRaceRival* ccGetGusoRaceRival(int course);

#endif
