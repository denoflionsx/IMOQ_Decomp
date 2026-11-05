// An enemy's thinking parameters (ccEnemy::tParam). Layout from the game's
// DWARF info (docs/dwarf/source/enemyU.h). Kept out of enemy.h, whose edits
// move the float-argument knobs of the enemy files.
#ifndef ENETHINK_H
#define ENETHINK_H

class ccEnemyThinkParam {  // size 0x28
public:
    /* 0x00 */ float area;
    /* 0x04 */ float territory;
    /* 0x08 */ float viewRange;
    /* 0x0C */ float atkRangeA;
    /* 0x10 */ float atkRangeB;
    /* 0x14 */ float atkRangeC;
    /* 0x18 */ int attackDelay;
    /* 0x1C */ float maxSpd;
    /* 0x20 */ float anmSpd;
    /* 0x24 */ int targetType;
};
typedef char check_size_ccEnemyThinkParam[sizeof(ccEnemyThinkParam) == 0x28 ? 1 : -1];

#endif
