// Sound sequences and volume (source/sndlib.cpp).
#ifndef SNDLIB_H
#define SNDLIB_H

class ccChar;
class WaveData;

// The sound system's state. Layout from the game's DWARF info
// (docs/dwarf/source/loaddisp.h); only the first fields are spelled out so far.
class ccSound {  // size 0x150
public:
    /* 0x000 */ int mainVol;
    /* 0x004 */ int bgmVol;
    /* 0x008 */ int seVol;
    /* 0x00C */ int outputMode;
    /* 0x010 */ int iopSQAddrOld;
    /* 0x014 */ unsigned char standby;
    /* 0x015 */ unsigned char loadFlag;
    /* 0x016 */ unsigned char sndDebugFlag;
    /* 0x017 */ unsigned char gameStart;
    /* 0x018 */ int fieldNum;
    /* 0x01C */ unsigned char rest[0x134];

    void strSeInit(int code);
    void strSeEnd();
};
typedef char check_size_ccSound[sizeof(ccSound) == 0x150 ? 1 : -1];

extern ccSound* ccSnd;

void ccSetMainVol(int vol);
void ccSqPlay(int sqId);
void ccSqStop(int sqId);
void ccSqFade(int sqId, unsigned short per, int t, unsigned char sw);
void ccSeOn(int code);
void ccSetInputVol(int vol);
void ccEvVoiceRequest(int grp, int num);
void ccEvVoiceStop();
void ccBgmPlay(int code);
void ccPgBgmInit();
void ccPgBgmEnd(int f);
void ccSndMoviePlayer(int sw, int bgm);
void ccSndChangeData(WaveData* wave, int old);
void ccBgmStop();
void tobjSeLoopStart(float* pos);
void tobjSeLoop(float* pos, float alpha);
void ccSoundFadeOut();
void ccSeOn3D(int code, float* pos);
void ccSeOn3DNote(int code, float* pos, char note);
void ccVoicePgFood(int id);
void ccSeSetParamInu(unsigned int param, ccChar* ch);

#endif
