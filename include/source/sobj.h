// Static map models and objects (source/sobj.cpp). Generated from the game's
// DWARF info by tools/dwarf_class.py.
#ifndef SOBJ_H
#define SOBJ_H

#include "system/libcc3d.h"

class ccAnm;
class ccClump;
class ccModel;
class ccStream;

class STATIC_MODEL_INFO {  // size 0x14
public:
    /* 0x00 */ int type;
    /* 0x04 */ char *modelname;
    /* 0x08 */ int postype;
    /* 0x0C */ char *posname;
    /* 0x10 */ float clip;
};
typedef char check_size_STATIC_MODEL_INFO[sizeof(STATIC_MODEL_INFO) == 0x14 ? 1 : -1];

class STATIC_OBJ_INFO {  // size 0x18
public:
    /* 0x00 */ int type;
    /* 0x04 */ char *clumpname;
    /* 0x08 */ char *anmname;
    /* 0x0C */ int postype;
    /* 0x10 */ char *posname;
    /* 0x14 */ float clip;
};
typedef char check_size_STATIC_OBJ_INFO[sizeof(STATIC_OBJ_INFO) == 0x18 ? 1 : -1];

class STATICMODEL {  // size 0x220
public:
    /* 0x00 */ int type;
    /* 0x04 */ ccModel *model;
    /* 0x10 */ sceVu0FVECTOR pos;
    /* 0x20 */ sceVu0FVECTOR rot;
    /* 0x30 */ float clip;
    /* 0x40 */ sceVu0FVECTOR local_world[4];
    /* 0x80 */ ccDrawModelParam param;

    STATICMODEL(ccStream* ccs, STATIC_MODEL_INFO* info);
    ~STATICMODEL();
    void Draw();
    void DrawWithOutFog();
    void SetPos(float* p);
    void GetPos(float* p);
};
typedef char check_size_STATICMODEL[sizeof(STATICMODEL) == 0x220 ? 1 : -1];

class STATICOBJECT {  // size 0x40
public:
    /* 0x00 */ int type;
    /* 0x04 */ ccClump *clump;
    /* 0x08 */ ccAnm *anm;
    /* 0x10 */ sceVu0FVECTOR pos;
    /* 0x20 */ sceVu0FVECTOR rot;
    /* 0x30 */ float clip;

    STATICOBJECT(ccStream* ccs, STATIC_OBJ_INFO* info);
    STATICOBJECT(ccStream* ccs, STATIC_OBJ_INFO* info, int);
    ~STATICOBJECT();
    void Draw();
    void SetPos(float* p);
};
typedef char check_size_STATICOBJECT[sizeof(STATICOBJECT) == 0x40 ? 1 : -1];

#endif
