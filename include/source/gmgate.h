// The chaos gate (source/gmgate.cpp). Generated from the game's DWARF info by
// tools/dwarf_class.py.
#ifndef GMGATE_H
#define GMGATE_H

#include "source/gimmick.h"

class ccEntry;

class ccChgate : public ccGimmick {  // size 0x220
public:
    /* 0x1E0 */ ccClump *clump1;
    /* 0x1E4 */ ccAnm *anm1;
    /* 0x1E8 */ unsigned char anm1end;
    /* 0x1EC */ int gateSw;
    /* 0x1F0 */ int seCnt;
    /* 0x200 */ sceVu0FVECTOR gatePos;
    /* 0x210 */ sceVu0FVECTOR gateDirc;

    ccChgate(ccEntry* ent);
    unsigned char main();
    void gateAnm();
};
typedef char check_size_ccChgate[sizeof(ccChgate) == 0x220 ? 1 : -1];

void ccSetChaosGate();
ccChar* ccEntryGimGate(ccEntry* ent);
void ccGetChgatePosDirc(float* p, float* d);

#endif
