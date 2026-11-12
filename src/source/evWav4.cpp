// Event voice line tables (set 4): this set has no lines.

class VOICE_DATA {
public:
    /* 0x00 */ int ofs;
    /* 0x04 */ int siz;
}; /* size 0x8 */
typedef char check_size_VOICE_DATA[sizeof(VOICE_DATA) == 0x8 ? 1 : -1];

VOICE_DATA* evVoiceDataVol4M[1] = { 0 };

VOICE_DATA* evVoiceDataVol4S[1] = { 0 };

VOICE_DATA* evVoiceDataVol4P[1] = { 0 };
