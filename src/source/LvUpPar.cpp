// Level-up parameters.

class ccBattleAbility {
public:
    /* 0x00 */ short pAtk;
    /* 0x02 */ short pDef;
    /* 0x04 */ short pHit;
    /* 0x06 */ short pEva;
    /* 0x08 */ short mAtk;
    /* 0x0A */ short mDef;
    /* 0x0C */ short mHit;
    /* 0x0E */ short mEva;
}; /* size 0x10 */
typedef char check_size_ccBattleAbility[sizeof(ccBattleAbility) == 0x10 ? 1 : -1];

class ccAttribute {
public:
    /* 0x00 */ short soil;
    /* 0x02 */ short water;
    /* 0x04 */ short fire;
    /* 0x06 */ short wind;
    /* 0x08 */ short thunder;
    /* 0x0A */ short dark;
}; /* size 0xC */
typedef char check_size_ccAttribute[sizeof(ccAttribute) == 0xC ? 1 : -1];

class ccTolerance {
public:
    /* 0x00 */ short spirit;
    /* 0x02 */ short body;
}; /* size 0x4 */
typedef char check_size_ccTolerance[sizeof(ccTolerance) == 0x4 ? 1 : -1];

class ccLevelUpTbl {
public:
    /* 0x00 */ short maxHP;
    /* 0x02 */ short maxSP;
    /* 0x04 */ ccBattleAbility battleAbility;
    /* 0x14 */ ccAttribute attribute;
    /* 0x20 */ ccTolerance tolerance;
}; /* size 0x24 */
typedef char check_size_ccLevelUpTbl[sizeof(ccLevelUpTbl) == 0x24 ? 1 : -1];

ccLevelUpTbl LevelUpParamTbl[18] = {
    { 18, 3, { 5, 4, 13, 13, 4, 4, 6, 6 }, { 2, 2, 2, 2, 2, 2 }, { 10, 10 } },
    { 20, 3, { 6, 6, 11, 11, 3, 3, 6, 6 }, { 0, 3, 0, 0, 0, 0 }, { 1, 10 } },
    { 20, 3, { 6, 6, 11, 11, 3, 3, 6, 6 }, { 3, 0, 0, 0, 0, 0 }, { 1, 10 } },
    { 20, 3, { 6, 6, 11, 11, 3, 3, 6, 6 }, { 0, 0, 0, 0, 0, 3 }, { 1, 10 } },
    { 20, 3, { 7, 5, 12, 10, 3, 3, 6, 6 }, { 0, 0, 0, 3, 0, 0 }, { 1, 10 } },
    { 20, 3, { 7, 6, 13, 12, 2, 4, 6, 6 }, { 0, 0, 0, 0, 3, 0 }, { 1, 10 } },
    { 20, 3, { 6, 6, 11, 11, 3, 3, 6, 6 }, { 0, 3, 0, 0, 0, 0 }, { 1, 10 } },
    { 18, 3, { 5, 4, 13, 13, 4, 4, 6, 6 }, { 0, 3, 0, 0, 0, 0 }, { 8, 3 } },
    { 25, 3, { 8, 4, 13, 8, 2, 3, 6, 6 }, { 3, 0, 0, 0, 0, 0 }, { 1, 10 } },
    { 15, 5, { 1, 4, 10, 11, 8, 3, 12, 8 }, { 0, 0, 0, 3, 0, 0 }, { 10, 2 } },
    { 15, 5, { 1, 4, 10, 11, 8, 3, 12, 8 }, { 0, 0, 0, 0, 0, 3 }, { 10, 2 } },
    { 18, 3, { 5, 4, 13, 13, 4, 4, 6, 6 }, { 0, 0, 0, 3, 0, 0 }, { 1, 10 } },
    { 20, 3, { 6, 4, 11, 11, 3, 3, 6, 6 }, { 0, 3, 0, 0, 0, 0 }, { 1, 10 } },
    { 20, 3, { 7, 4, 13, 12, 2, 4, 6, 6 }, { 0, 0, 0, 0, 0, 3 }, { 1, 10 } },
    { 25, 3, { 8, 4, 13, 13, 4, 4, 6, 6 }, { 0, 0, 0, 0, 0, 3 }, { 1, 10 } },
    { 20, 3, { 7, 5, 12, 10, 3, 3, 6, 6 }, { 0, 0, 2, 0, 0, 0 }, { 1, 10 } },
    { 15, 5, { 1, 4, 10, 11, 8, 3, 12, 8 }, { 0, 0, 0, 0, 3, 0 }, { 10, 2 } },
    { 1, 1, { 10, 10, 10, 10, 10, 10, 10, 10 }, { 10, 10, 10, 10, 10, 10 }, { 10, 10 } },
};
