// Sound sequences and volume (source/sndlib.cpp).
#ifndef SNDLIB_H
#define SNDLIB_H

class ccChar;

void ccSetMainVol(int vol);
void ccSqPlay(int sqId);
void ccSqStop(int sqId);
void ccSqFade(int sqId, unsigned short per, int t, unsigned char sw);
void ccSeOn(int code);
void ccBgmPlay(int code);
void ccBgmStop();
void tobjSeLoopStart(float* pos);
void tobjSeLoop(float* pos, float alpha);
void ccSoundFadeOut();
void ccSeOn3D(int code, float* pos);
void ccSeOn3DNote(int code, float* pos, char note);
void ccVoicePgFood(int id);
void ccSeSetParamInu(unsigned int param, ccChar* ch);

#endif
