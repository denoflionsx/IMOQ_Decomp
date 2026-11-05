// CCS streams (system/libccs.cpp). Signatures from the game's DWARF info
// (docs/dwarf/system/libccs.h).
#ifndef LIBCCS_H
#define LIBCCS_H

// size 0x190. Its members (33 classes deep) aren't declared yet: use it
// through pointers only.
class ccChunkBasis;

class ccDrawEnv;
class ccLayer;
class ccStreamReader;

class ccStream {  // size 0x190
public:
    /* 0x00 */ char pad00[0xB8];
    /* 0xB8 */ ccStreamReader* reader;
    /* 0xBC */ char padBC[0x158 - 0xBC];
    /* 0x158 */ ccDrawEnv* drawEnv;
    /* 0x15C */ char pad15C[0x164 - 0x15C];
    /* 0x164 */ unsigned int frameNow;
    /* 0x168 */ char pad168[0x170 - 0x168];
    /* 0x170 */ signed short frameSpd;
    /* 0x172 */ char pad172[0x17E - 0x172];
    /* 0x17E */ unsigned short state;
    /* 0x180 */ char pad180[0x190 - 0x180];

    ccStream(ccStreamReader* rb);
    ~ccStream();
    void DecodeSetup();
    void EndScene();
    void InitScene(ccLayer* layer, ccDrawEnv* env);
    void PlayScene(unsigned int pri, void* p, unsigned int flag);
    static ccStream* GetCCSAdrs(const char* name);
    ccChunkBasis* GetChunkAdrsF(const char* name, int f);
    void* GetSubstAdrsF(const char* name, int f);
};

#endif
