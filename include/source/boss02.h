// The second boss (source/boss02.cpp). Only what other files use so far.
#ifndef BOSS02_H
#define BOSS02_H

#include "source/boss.h"

class ccBoss02Slave : public ccBoss {  // size 0x29410
public:
    /* 0x29350 */ char unk_29350[0x29410 - 0x29350];  // not reconstructed yet

    void GetPosRot(float (*Getpos)[4], float (*Getrot)[4]);
};
typedef char check_size_ccBoss02Slave[sizeof(ccBoss02Slave) == 0x29410 ? 1 : -1];

#endif
