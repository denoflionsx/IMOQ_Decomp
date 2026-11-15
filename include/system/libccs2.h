#line 2 "D:\\usr\\RpgUS\\prog\\system\\libccs2.h"
#ifndef LIBCCS2_H
#define LIBCCS2_H

#include "system/libcc3d.h"
#include "system/renderstate.h"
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

enum ccAnmOption {
    LIGHT_ENV_LOCAL = 0,
    LIGHT_ENV_GLOBAL = 1,
};

class ccAnmChunk : public ccChunkBasis {
public:
    /* 0x08 */ ccAnmChunk* next;
    /* 0x0C */ ccStream* stream;
    /* 0x10 */ unsigned int frameMax;
    /* 0x14 */ unsigned int size;
    /* 0x18 */ unsigned int* data;
    /* 0x1C */ ccAnmIndexTbl* indexTbl;
    /* 0x20 */ unsigned int indexNum;
    /* 0x24 */ unsigned int ambient;
    /* 0x28 */ signed short* parentTbl;
    /* 0x2C */ unsigned short flag;
    /* 0x2E */ signed short matNum;

    ~ccAnmChunk();
    void ConvLCNum2ALCNum(class ccStreamReader* readPtr, unsigned char*& dataPtr, class ccAnmIndexCntTbl* tbl, unsigned int& num, unsigned short version);
}; /* size 0x30 */
typedef char check_size_ccAnmChunk[sizeof(ccAnmChunk) == 0x30 ? 1 : -1];

class ccAnmNote {
public:
    /* 0x00 */ ccAnmNote* next;
    /* 0x04 */ unsigned int event;
    /* 0x08 */ unsigned int param;
    /* 0x0C */ unsigned int time;
    /* 0x10 */ ccCoord* coord;
    /* 0x14 */ unsigned short ccstag;

    void DelAll();
}; /* size 0x18 */
typedef char check_size_ccAnmNote[sizeof(ccAnmNote) == 0x18 ? 1 : -1];

class ccAnm : public ccCoord {
public:
    /* 0x90 */ ccAnm* next;
    /* 0x94 */ ccAnmChunk* anmChunk;
    /* 0x98 */ unsigned int frameNow;
    /* 0x9C */ unsigned short frameSpd;
    /* 0x9E */ unsigned short frameCnt;
    /* 0xA0 */ ccAnmNote* noteRoot;
    /* 0xA4 */ void (*funcNoteProcess)(ccAnmNote*);
    /* 0xA8 */ ccAnmClumpList* clumpListRoot;
    /* 0xAC */ ccAnmIndex* anmIndex;
    /* 0xB0 */ ccStreamReader reader;
    /* 0xF0 */ ccLightGrp lightGrp;
    /* 0xF8 */ ccStream* stream;
    /* 0xFC */ ccCam* cam;
    /* 0x100 */ ccAnmModifyMatAll* modifyMat;
    /* 0x104 */ ccAnmCtrlWork* workRoot;
    /* 0x108 */ unsigned char optFlag;

    ccAnm();
    ~ccAnm();
    void DeleteAnmIndex();
    void ResetAnmCtrlWork(ccAnmCtrlWork*);
    void InitAnmCtrlWork(class ccAnmCtrl*, ccAnmIndex*);
    void SetAnmCtrlWork(ccAnmCtrlWork*, int);
    void HitEnable(int);
    void HitDisable();
    void ChangeClut(class ccClutChunk*, class ccClutChunk*);
    void SetUV(int, int, class ccMaterialChunk*, int);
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
    void SetShadowSw(int sw);
    int _AnimateForward(unsigned int addframe);
    int _AnimateFrame(unsigned int frame);
    void NoteProcess();
    void Draw();
    void SetRenderState(CC_RENDER_STATE_TYPE type, int value);

    int AnimateForward()
    {
        if (anmIndex == 0) {
            return 0;
        }
        else {
            return _AnimateForward(frameSpd);
        }
    }

    unsigned int GetAnmFrameMax()
    {
        return anmChunk->frameMax;
    }

    unsigned int GetAnmFrameNow()
    {
        return frameNow;
    }
}; /* size 0x110 */
typedef char check_size_ccAnm[sizeof(ccAnm) == 0x110 ? 1 : -1];

class HIT_POLYGON {
public:
    /* 0x00 */ float xmin;
    /* 0x04 */ float ymin;
    /* 0x08 */ float zmin;
    /* 0x0C */ unsigned int attlibute;
    /* 0x10 */ float xmax;
    /* 0x14 */ float ymax;
    /* 0x18 */ float zmax;
    /* 0x1C */ float d;
    /* 0x20 */ sceVu0FVECTOR vp1;
    /* 0x30 */ sceVu0FVECTOR vp2;
    /* 0x40 */ sceVu0FVECTOR vp3;
    /* 0x50 */ sceVu0FVECTOR nv;
    /* 0x60 */ sceVu0FVECTOR dv1;
    /* 0x70 */ sceVu0FVECTOR dv2;
    /* 0x80 */ sceVu0FVECTOR dv3;
    /* 0x90 */ sceVu0FVECTOR dvs;
}; /* size 0xa0 */
typedef char check_size_HIT_POLYGON[sizeof(HIT_POLYGON) == 0xa0 ? 1 : -1];

class ccBoneData {
public:
    short x;
    short y;
    short z;
    unsigned short pow : 9;
    unsigned short flag : 1;
    unsigned short id : 6;
}; /* size 0x8 */

class S1 {
public:
    /* 0x00 */ float uf;
    /* 0x04 */ float vf;
    /* 0x08 */ unsigned short u;
    /* 0x0A */ unsigned short v;
}; /* size 0xC */

class ccCpathIndex {
public:
    char name[32];
}; /* size 0x20 */

extern ccStream* pcmTransStream;

inline void* GetSubst(ccAnm* anm, char* name)
{
    return anm->GetSubstAdrsF(name, 0);
}

inline void AddSubstMaterial(ccAnmModifyMatAll* mma, ccMaterial* material)
{
    int m;
    int n;

    for (m = 0; m < mma->modifyMatNum; m++) {
        if (ccCmpChunkName(*mma->modifyMatTbl[m].name, material->chunk->index->name)) {
            int num = mma->modifyMatTbl[m].substNum;
            ccMaterial** tbl = mma->modifyMatTbl[m].substTbl;

            for (n = 0; n < num; n++) {
                if (tbl[n] == material) {
                    return;
                }
            }

            mma->modifyMatTbl[m].substTbl[mma->modifyMatTbl[m].substNum++] = material;
            return;
        }
    }
}

#endif
