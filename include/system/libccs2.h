// Animations (system/libccs2.cpp). Generated from the game's DWARF info by
// tools/dwarf_class.py.
#ifndef LIBCCS2_H
#define LIBCCS2_H

#include "system/libcc3d.h"
#include "system/ringbuff.h"
#include "system/syshelper.h"

class ccAnm;
class ccClump;
class ccAnmIndexTbl;
class ccAnmChunk;
class ccAnmClumpList;
class ccAnmCtrlWork;
class ccAnmIndex;
class ccAnmModifyMatAll;
class ccAnmNote;
class ccCam;
class ccStream;

enum ccAnmOption { ccAnmOption_1 = 1 };  // the dump's values are unreadable

class ccAnmChunk : public ccChunkBasis {  // size 0x30
public:
    /* 0x08 */ ccAnmChunk *next;
    /* 0x0C */ ccStream *stream;
    /* 0x10 */ unsigned int frameMax;
    /* 0x14 */ unsigned int size;
    /* 0x18 */ unsigned int *data;
    /* 0x1C */ ccAnmIndexTbl *indexTbl;
    /* 0x20 */ unsigned int indexNum;
    /* 0x24 */ unsigned int ambient;
    /* 0x28 */ signed short *parentTbl;
    /* 0x2C */ unsigned short flag;
    /* 0x2E */ signed short matNum;
};
typedef char check_size_ccAnmChunk[sizeof(ccAnmChunk) == 0x30 ? 1 : -1];

class ccAnmNote {  // size 0x18
public:
    /* 0x00 */ ccAnmNote* next;
    /* 0x04 */ unsigned int event;
    /* 0x08 */ unsigned int param;
    /* 0x0C */ unsigned int time;
    /* 0x10 */ ccCoord* coord;
    /* 0x14 */ unsigned short ccstag;
};
typedef char check_size_ccAnmNote[sizeof(ccAnmNote) == 0x18 ? 1 : -1];

class ccAnm : public ccCoord {  // size 0x110
public:
    /* 0x90 */ ccAnm *next;
    /* 0x94 */ ccAnmChunk *anmChunk;
    /* 0x98 */ unsigned int frameNow;
    /* 0x9C */ unsigned short frameSpd;
    /* 0x9E */ unsigned short frameCnt;
    /* 0xA0 */ ccAnmNote *noteRoot;
    /* 0xA4 */ void (*funcNoteProcess)(ccAnmNote *);
    /* 0xA8 */ ccAnmClumpList *clumpListRoot;
    /* 0xAC */ ccAnmIndex *anmIndex;
    /* 0xB0 */ ccStreamReader reader;
    /* 0xF0 */ ccLightGrp lightGrp;
    /* 0xF8 */ ccStream *stream;
    /* 0xFC */ ccCam *cam;
    /* 0x100 */ ccAnmModifyMatAll *modifyMat;
    /* 0x104 */ ccAnmCtrlWork *workRoot;
    /* 0x108 */ unsigned char optFlag;

    ccAnm();
    ~ccAnm();
    void SetLightEnv(ccAnmOption opt);
    void* GetSubstAdrsF(const char* name, bool f);
    void GetSubstAdrs(const char* name, ccSubstSearchResult* result);
    void GetAmbient(float* amb);
    void ApplyClump(ccClump* clump, ccStream* ccsc);
    void SetBlendType(unsigned char type);
    void SetAnm(ccAnmChunk* chunk, unsigned int f);
    void SetAnm(ccStream* ccs, char* name, unsigned int f);
    void SetHitMatrix();
    void HitEnable();
    void SetFogSw(int sw);
    int _AnimateForward(unsigned int addframe);
    void NoteProcess();
    void Draw();
    // Advance the animation if one is set. Inline: the game's code tests
    // anmIndex and calls _AnimateForward with frameSpd. The name is ours.
    int AnimateForward()
    {
        if (anmIndex == 0) {
            return 0;
        } else {
            return _AnimateForward(frameSpd);
        }
    }
};
typedef char check_size_ccAnm[sizeof(ccAnm) == 0x110 ? 1 : -1];

#endif
