// Bosses (source/boss.cpp). Only what other files use so far.
#ifndef BOSS_H
#define BOSS_H

#include "source/common.h"

class ccAnm;
class ccClump;

class ccBoss : public ccChar {  // size 0x29350
public:
    /* 0x000e0 */ char unk_e0[0x29324 - 0xE0];  // not reconstructed yet
    // 0x29324: vtable pointer (placed where the first virtual is declared)
    // In vtable order.
    virtual void PreDrawAnm();
    virtual ccChar* SelectTarget(int targetType, float radius);
    virtual int IsValidArea(float* _posP);
    virtual void CalcTargetInfo();
    virtual ~ccBoss();
    virtual void Main();
    virtual void Move();
    virtual void Affect();
    virtual void ChangeAction(short n, short forbid, int af);
    virtual int CheckActNum();
    virtual void DrawParts(ccAnm* pa, int cf);
    virtual void DrawPartsClump(ccClump* pa);
    virtual void ExecPattern(int pat, int p0, int p1, int p2);
    virtual int ExecPatternIndex(int* patTbl, int index);
    virtual void SetPatternTbl(int* tbl);
    virtual void ChangeNextPattern();

    /* 0x29328 */ char unk_29328[0x29350 - 0x29328];  // not reconstructed yet
};
typedef char check_size_ccBoss[sizeof(ccBoss) == 0x29350 ? 1 : -1];

#endif
