#line 2 "D:\\usr\\RpgUS\\prog\\source\\seWavTbl.h"
#ifndef SEWAVTBL_H
#define SEWAVTBL_H

// VOICE bank line: 16-bit 48 kHz PCM, streamed by SEWORDS.IRX
class VOICE_DATA {
public:
    /* 0x0 */ int ofs;
    /* 0x4 */ int siz;
}; /* size 0x8 */
typedef char check_size_VOICE_DATA[sizeof(VOICE_DATA) == 0x8 ? 1 : -1];

#endif
