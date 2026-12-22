#ifndef GMGATE_H
#define GMGATE_H

#include "source/gimmick.h"

class ccEntry;

class ccChgate : public ccGimmick {
public:
    /* 0x1CC */ ccClump* clump1;
    /* 0x1D0 */ ccAnm* anm1;
    /* 0x1D4 */ unsigned char anm1end;
    /* 0x1D8 */ int gateSw;
    /* 0x1DC */ int seCnt;
    /* 0x1E0 */ sceVu0FVECTOR gatePos;
    /* 0x1F0 */ sceVu0FVECTOR gateDirc;

    ccChgate(ccEntry* ent);
    unsigned char main();
    void gateAnm();
}; /* size 0x200 */

void ccSetChaosGate();
ccChar* ccEntryGimGate(ccEntry* ent);
void ccGetChgatePosDirc(float* p, float* d);

#endif
