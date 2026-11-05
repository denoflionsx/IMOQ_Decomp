// Game control (source/gamectrl.cpp). Only what other files use so far.
#ifndef GAMECTRL_H
#define GAMECTRL_H

class ccChar;

unsigned char ccCheckTarget(ccChar* cmnd);
void ccDeleteCmnd(ccChar* cmnd);
int ccCalcTagPosChar(ccChar* cmnd, int (&hv)[4], float* ofs, int fl);

#endif
