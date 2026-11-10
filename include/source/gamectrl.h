#ifndef GAMECTRL_H
#define GAMECTRL_H

class ccChar;

unsigned char ccCheckTarget(ccChar* cmnd);
void ccEntryCmnd(ccChar* cmnd);
void ccDeleteCmnd(ccChar* cmnd);
void ccChangeCmndTarget(ccChar* cmnd);
int ccCalcTagPosChar(ccChar* cmnd, int (&hv)[4], float* ofs, int fl);

#endif
