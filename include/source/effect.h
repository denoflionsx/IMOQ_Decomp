#ifndef EFFECT_H
#define EFFECT_H

class ccChar;
class ccEffect;

int effStatueOfGod(float* p, int* sw);
ccEffect* effRemoveTrap(float* p, int t1, int t2);
int effOpenBox(float* pos);
int effUseSymbol(float* p);
int effSmoke(float* pos, float* speed, float scale, int life, int id, unsigned short f_in, unsigned short f_out);
int effSmokeN(float* pos, float* speed, float scale, int life, int id, unsigned short f_in, unsigned short f_out);
ccEffect* effTransfer(ccChar* t);
int effCrushBarrel(float* p, int c);
int effCrushPot(float* p, int c);
int effCrushCorpse(float* p, int c);
int effCrushEgg(float* p, int c);
ccEffect* effOpenTrapBox(float* p, int bc, int sc);
ccEffect* effVirusCrystal(float* pos);
ccEffect* effSkillExecForceRing(ccChar* tp, int atr, int flag);
ccEffect* effSkillExecForceRing2(ccChar* tp, int atr, int flag);
ccEffect* effSkillTornadeRings(ccChar* tp, int atr, int level);

#endif
