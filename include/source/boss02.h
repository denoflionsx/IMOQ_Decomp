#ifndef BOSS02_H
#define BOSS02_H

#include "source/boss.h"

class ccBoss02Slave : public ccBoss {
public:
    /* 0x29350 */ char unk_29350[0x29410 - 0x29350]; // not reconstructed yet

    void GetPosRot(float (*Getpos)[4], float (*Getrot)[4]);
}; /* size 0x29410 */
typedef char check_size_ccBoss02Slave[sizeof(ccBoss02Slave) == 0x29410 ? 1 : -1];

#endif
