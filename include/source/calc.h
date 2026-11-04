// Math helpers (source/calc.cpp).
#ifndef CALC_H
#define CALC_H

float DEG2RAD(short d);
short RAD2DEG(float r);
int ccRand();
float ccRandF(float sc);
void ccSetRadDisperse(float* nrp, float dsp);
void ccSetDist(float* ndp, float td, float param);
void ccSetRad(float* ndp, float td, float param);

#endif
