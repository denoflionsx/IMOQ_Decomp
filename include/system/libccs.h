#ifndef LIBCCS_H
#define LIBCCS_H

// Members are unrecovered; use through pointers only.
class ccChunkBasis; /* size 0x190 */

class ccDrawEnv;
class ccLayer;
class ccStreamReader;

class ccStream {
public:
    /* 0x00 */ ccStream* next;
    /* 0x04 */ ccStream* grpNext;
    /* 0x08 */ char ccsName[32];
    /* 0x28 */ char pad28[0xB8 - 0x28];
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
}; /* size 0x190 */

#endif
