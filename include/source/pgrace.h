#line 2 "D:\\usr\\RpgUS\\prog\\source\\pgrace.h"
#ifndef PGRACE_H
#define PGRACE_H

#include "source/gimmick.h"

class ccEntry;
class ccTscb;

// One of a race course's three flags, gimmick 0x2D.
class ccRaceFlag : public ccGimmick {
public:
    /* 0x1E0 */ int no;
    /* 0x1E4 */ int unk1E4;
    /* 0x1E8 */ int cnt;
    // Draw alpha, 0 to 1; the town maps scale it to their flag icons.
    /* 0x1EC */ float fadeAlpha;
    /* 0x1F0 */ unsigned char passFlag;

    ccRaceFlag(ccEntry* ent);
    unsigned char main();
    float GetAlpha();
    void effect();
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

// The running Grunty race. Only the members other code uses are recovered.
class ccGusoRace {
public:
    /* 0x00 */ int unk0[25];
    // The course's ride tuning: speed limit, acceleration, and the movement
    // smoothing while steering and while stopping
    /* 0x64 */ float maxSpeed;
    /* 0x68 */ float accel;
    /* 0x6C */ float moveRate;
    /* 0x70 */ float stopRate;
    /* 0x74 */ int course;
    /* 0x78 */ char unk78[0x26];
    /* 0x9E */ char flagNum;
    // Flags passed so far, by ccRaceFlag::no
    /* 0x9F */ char flagOrder[8];
    /* 0xA7 */ unsigned char endFlag;
    /* 0xA8 */ int unkA8[2];

    ccGusoRace();
    ~ccGusoRace();
    void Main();
}; /* size 0xb0 */
typedef char check_size_ccGusoRace[sizeof(ccGusoRace) == 0xB0 ? 1 : -1];

// The race in progress, 0 when none runs.
extern ccGusoRace* gusoRace;
// Flags by ccRaceFlag::no, 0 while not entered.
extern ccRaceFlag* raceFlag[3];

void ccSetRaceFlag(int no);
ccChar* ccEntryPgFlag(ccEntry* ent);

void ccThGusoRace(ccTscb* tsm);
void ccPassGusoRaceFlag(int no);
unsigned char ccCheckGusoRaceEnd();
unsigned char ccCheckGusoRace();
void ccInitGusoRace();
void ccStartGusoRace(int course);
// Courses are numbered from 1; each returns the course's three entries.
ccGusoRaceRecord* ccGetGusoRaceRecord(int course);
ccGusoRaceRival* ccGetGusoRaceRival(int course);

#endif
