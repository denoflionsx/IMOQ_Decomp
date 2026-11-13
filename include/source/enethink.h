#line 2 "D:\\usr\\RpgUS\\prog\\source\\enethink.h"
// Split from enemy.h: extra declarations reorder MWCC literals
#ifndef ENETHINK_H
#define ENETHINK_H

class ccEnemyThinkParam {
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
}; /* size 0x28 */
typedef char check_size_ccEnemyThinkParam[sizeof(ccEnemyThinkParam) == 0x28 ? 1 : -1];

#endif
