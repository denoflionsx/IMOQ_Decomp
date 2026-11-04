// Effects (source/effect.cpp), only what the decompiled code calls so far.
#ifndef EFFECT_H
#define EFFECT_H

class ccEffect;

int effStatueOfGod(float* p, int* sw);
ccEffect* effRemoveTrap(float* p, int t1, int t2);
int effOpenBox(float* pos);
int effUseSymbol(float* p);
int effSmoke(float* pos, float* speed, float scale, int life, int id, unsigned short f_in, unsigned short f_out);

#endif
