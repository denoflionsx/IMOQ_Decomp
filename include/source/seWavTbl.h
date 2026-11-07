#ifndef SEWAVTBL_H
#define SEWAVTBL_H

// A line in a VOICE bank: 16-bit PCM at 48 kHz, streamed by SEWORDS.IRX.
class VOICE_DATA {
public:
    /* 0x0 */ int ofs;
    /* 0x4 */ int siz;
}; /* size 0x8 */
typedef char check_size_VOICE_DATA[sizeof(VOICE_DATA) == 0x8 ? 1 : -1];

#endif
