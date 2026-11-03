// Sound sequences and volume (source/sndlib.cpp).
#ifndef SNDLIB_H
#define SNDLIB_H

void ccSetMainVol(int vol);
void ccSqPlay(int sqId);
void ccSqStop(int sqId);
void ccSqFade(int sqId, unsigned short per, int t, unsigned char sw);

#endif
