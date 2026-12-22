#ifndef VERSION_PAL
#line 2 "D:\\usr\\RpgUS\\prog\\source\\evWav3.cpp"
#endif
#include "source/seWavTbl.h"

#ifdef VERSION_JP
VOICE_DATA* evVoiceDataVol3M[1] = { 0 };

VOICE_DATA* evVoiceDataVol3S[1] = { 0 };

VOICE_DATA* evVoiceDataVol3P[1] = { 0 };
#elif defined(VERSION_KR)
VOICE_DATA* evVoiceDataVol3M[1] = { 0 };

VOICE_DATA* evVoiceDataVol3S[1] = { 0 };

VOICE_DATA* evVoiceDataVol3ME[1] = { 0 };

VOICE_DATA* evVoiceDataVol3SE[1] = { 0 };
#else
#include "source/evWav3.h"

// Event voice line tables (set 3): this set has no lines.

VOICE_DATA* evVoiceDataVol3M[] = { 0 };

VOICE_DATA* evVoiceDataVol3S[] = { 0 };

#ifdef VERSION_PAL
VOICE_DATA* evVoiceDataVol3ME[] = { 0 };

VOICE_DATA* evVoiceDataVol3SE[] = { 0 };
#else
VOICE_DATA* evVoiceDataVol3P[] = { 0 };
#endif
#endif
