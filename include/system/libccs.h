// CCS streams (system/libccs.cpp). Signatures from the game's DWARF info
// (docs/dwarf/system/libccs.h).
#ifndef LIBCCS_H
#define LIBCCS_H

// size 0x190. Its members (33 classes deep) aren't declared yet: use it
// through pointers only.
class ccChunkBasis;

class ccStreamReader;

class ccStream {  // size 0x190
public:
    /* 0x00 */ char pad[0x190];

    ccStream(ccStreamReader* rb);
    ~ccStream();
    void DecodeSetup();
    static ccStream* GetCCSAdrs(const char* name);
    ccChunkBasis* GetChunkAdrsF(const char* name, int f);
    void* GetSubstAdrsF(const char* name, int f);
};

#endif
