#line 2 "D:\\usr\\RpgUS\\prog\\source\\pgrace.h"
#ifndef PGRACE_H
#define PGRACE_H

#include "source/gimmick.h"

class ccEntry;
class ccTscb;

// One of a race course's three flags, gimmick 0x2D.
class ccPgflag : public ccGimmick {
public:
    /* 0x1E0 */ int pfNum;
    /* 0x1E4 */ int actProcess;
    /* 0x1E8 */ int actCnt;
    // Alpha from 0 to 1, also used for the town map icon.
    /* 0x1EC */ float transrate;
    /* 0x1F0 */ unsigned char touch;

    ccPgflag(ccEntry* ent);
    unsigned char main();
    float getTransrate();
    void test();
}; /* size 0x200 */
#ifdef __MWERKS__
typedef char check_size_ccPgflag[sizeof(ccPgflag) == 0x200 ? 1 : -1];
#endif

// Default course record.
class pgRaceResultTbl {
public:
    /* 0x0 */ char* name;
    /* 0x4 */ short time;
    /* 0x6 */ short pgid;
}; /* size 0x8 */

// Rival Grunty stats.
class pgRaceStatusTbl {
public:
    /* 0x0 */ short pgid;
    /* 0x2 */ short spd;
    /* 0x4 */ short acl;
    /* 0x6 */ short trn;
}; /* size 0x8 */

#ifdef VERSION_PAL
#define RACE_TICKS_PER_SECOND 25
#else
#define RACE_TICKS_PER_SECOND 30
#endif
#define RACE_TICKS_PER_MINUTE (RACE_TICKS_PER_SECOND * 60)
#define RACE_TICKS_PER_HOUR (RACE_TICKS_PER_MINUTE * 60)

class T_SCORE {
public:
    /* 0x0 */ char hour;
    /* 0x1 */ char min;
    /* 0x2 */ char sec;
    /* 0x3 */ char msec; // Hundredths of a second
}; /* size 0x4 */

// The ride tuning of a race, copied to ccPgRace.
class specTable {
public:
    /* 0x0 */ float MaxSpeed;
    /* 0x4 */ float Acceleration;
    /* 0x8 */ float Turn1;
    /* 0xC */ float Turn2;
}; /* size 0x10 */

class ccAnm;
class ccLayer;
class ccMask;
class ccScFade;
class ccStream;

// The running Grunty race.
class ccPgRace {
public:
    /* 0x00 */ unsigned char raceFlag;
    /* 0x04 */ ccScFade* fade;
    // Start countdown, from xp_text.
    /* 0x08 */ ccAnm* startAnm;
    /* 0x0C */ ccStream* start;
    // Result cup and placing from xp_cup, created at the goal.
    /* 0x10 */ ccAnm* cupAnm;
    /* 0x14 */ ccStream* cup;
    /* 0x18 */ ccAnm* txtAnm;
    /* 0x1C */ ccStream* txt;
    /* 0x20 */ ccAnm* cflagAnm;
    /* 0x24 */ ccStream* cflag;
    // ANM_xp_out_a and ANM_xp_over_a from xp_text.
    /* 0x28 */ ccAnm* outRankAnm;
    /* 0x2C */ ccAnm* toverAnm;
    /* 0x30 */ ccStream* time;
    // HUD sprites from xp_text: race time, the three flag icons, three more times.
    /* 0x34 */ ccMask* tdisp;
    /* 0x38 */ ccMask* flagTex[3];
    /* 0x44 */ ccMask* rapTex[3];
    /* 0x50 */ ccLayer* startLayer;
    /* 0x54 */ ccLayer* timeLayer;
    // Copies of pgflag at the start.
    /* 0x58 */ ccPgflag* pgf[3];
    // The course's ride tuning: speed limit, acceleration, and the movement
    // smoothing while steering and while stopping
    /* 0x64 */ specTable spec;
    /* 0x74 */ int pgNum;
    /* 0x78 */ int fadeNum;
    // game->server when the race starts; indexes the per-course position tables.
    /* 0x7C */ int townNum;
    // 0 countdown, 1 running, 2 goal, 3 finished.
    /* 0x80 */ int actSw;
    /* 0x84 */ int actGoalSw;
    /* 0x88 */ int actGoalCnt;
    /* 0x8C */ short startTime;
    /* 0x8E */ short startCnt;
    // Race time in frames, at most 18000.
    /* 0x90 */ short totalCnt;
    // The race time at each flag passed.
    /* 0x92 */ short rapTime[3];
    // Camera scene of the opening and closing demos; 7 once the race is over.
    /* 0x98 */ short adultSw;
    /* 0x9A */ T_SCORE score;
    /* 0x9E */ char rapCnt;
    // Flags passed so far, by ccPgflag::pfNum
    /* 0x9F */ char pgflagNum[3];
    // Placing, 1 to 3, after the goal.
    /* 0xA2 */ char ranking;
    // 1 once the race stops (every flag passed or the time limit), 2 once the
    // result has been shown.
    /* 0xA3 */ char goalFlag;
    /* 0xA4 */ unsigned char startFlag;
    /* 0xA5 */ unsigned char endFlag;
    // Set to run the race again.
    /* 0xA6 */ unsigned char retryFlag;
    /* 0xA7 */ unsigned char pgExitFlag;
    /* 0xA8 */ int selSpec;
    /* 0xAC */ int selPg;

    ccPgRace();
    ~ccPgRace();
    void pgInit();
    void pgAdultCamera();
    void pgCountDown();
    void pgMain();
    void pgGoal();
    void checkRanking();
    void timeOver();
    void timeDisp();
    T_SCORE timeCalc(short time);
    void checkRetry();

    void SetTune(specTable* t)
    {
        spec.MaxSpeed = t->MaxSpeed;
        spec.Acceleration = t->Acceleration;
        spec.Turn1 = t->Turn1;
        spec.Turn2 = t->Turn2;
    }
}; /* size 0xb0 */
typedef char check_size_ccPgRace[sizeof(ccPgRace) == 0xB0 ? 1 : -1];

// The race in progress, 0 when none runs.
extern ccPgRace* pgRace;
// Flags by ccPgflag::pfNum, 0 while not entered.
extern ccPgflag* pgflag[3];

void ccSetPgFlag(int num);
ccChar* ccEntryGimPgflag(ccEntry* ent);

void ccPgRaceTh(void* data);
void ccPgRaceGetFlag(int fnum);
unsigned char ccPgRaceEndCheck();
unsigned char ccPgRaceStartCheck();
void ccPgRaceInit();
void ccPgRaceStart(int pgNum);
// Courses are numbered from 1; each returns the course's three entries.
pgRaceResultTbl* ccGetPgRaceResultTbl(int tn);
pgRaceStatusTbl* ccGetPgRaceStatusTbl(int tn);

#endif
