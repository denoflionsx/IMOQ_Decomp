#ifndef PARTICLE_H
#define PARTICLE_H

#include "libvu0.h"

class ccParticleForceFieldParam;

class ccParticleForceField {
public:
    /* 0x00 */ ccParticleForceFieldParam* param;
    /* 0x10 */ sceVu0FVECTOR pos;
    /* 0x20 */ sceVu0FVECTOR scale;
}; /* size 0x30 */
typedef char check_size_ccParticleForceField[sizeof(ccParticleForceField) == 0x30 ? 1 : -1];

void ccParticleExplode(float* pos, float* speed, float scale, int type);

#endif
