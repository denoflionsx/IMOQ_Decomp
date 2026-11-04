// Field objects and covers (source/fobject.cpp). Generated from the game's DWARF
// info by tools/dwarf_class.py.
#ifndef FOBJECT_H
#define FOBJECT_H

#include "libvu0.h"

class FIELD;
class ccAnm;
class ccClump;
class ccModel;
class ccStream;

class FOBJECT {  // size 0x50
public:
    /* 0x00 */ int type;
    /* 0x04 */ int idx;
    /* 0x08 */ int mx;
    /* 0x0C */ int my;
    /* 0x10 */ sceVu0FVECTOR pos;
    /* 0x20 */ sceVu0FVECTOR rot;
    /* 0x30 */ sceVu0FVECTOR wp;
    /* 0x40 */ float x;
    /* 0x44 */ float y;
    /* 0x48 */ ccClump *clump;
    /* 0x4C */ ccAnm *anm;

    FOBJECT();
    ~FOBJECT();
    void SetPosition2(int x, int y, int w, int h, FIELD* f, ccStream* ccs, char* name, char* anmname);
    void Draw(float*);
};
typedef char check_size_FOBJECT[sizeof(FOBJECT) == 0x50 ? 1 : -1];

class FOBJECT2 {  // size 0x80
public:
    /* 0x00 */ int type;
    /* 0x04 */ int idx;
    /* 0x08 */ int mx;
    /* 0x0C */ int my;
    /* 0x10 */ int flag;
    /* 0x14 */ int disp;
    /* 0x20 */ sceVu0FVECTOR pos;
    /* 0x30 */ sceVu0FVECTOR rot;
    /* 0x40 */ sceVu0FVECTOR wp;
    /* 0x50 */ sceVu0FVECTOR lp;
    /* 0x60 */ int x;
    /* 0x64 */ int y;
    /* 0x68 */ float w;
    /* 0x6C */ float h;
    /* 0x70 */ ccClump *clump;
    /* 0x74 */ ccModel *model;
    /* 0x78 */ ccAnm *anm;

    FOBJECT2();
    ~FOBJECT2();
    void SetPosition2(int x, int y, int w, int h, FIELD* f, ccStream* ccs, char* name, char* anmname);
    void Draw();
    void HitEnable();
};
typedef char check_size_FOBJECT2[sizeof(FOBJECT2) == 0x80 ? 1 : -1];

class FCOVER {  // size 0x40
public:
    /* 0x00 */ int type;
    /* 0x10 */ sceVu0FVECTOR pos;
    /* 0x20 */ sceVu0FVECTOR rot;
    /* 0x30 */ float x;
    /* 0x34 */ float y;
    /* 0x38 */ ccModel *model;

    FCOVER();
    ~FCOVER();
    void SetPosition(int, int, int t, FIELD* f, ccStream* ccs, char* name, float z);
    void Draw(float* p);
};
typedef char check_size_FCOVER[sizeof(FCOVER) == 0x40 ? 1 : -1];

#endif
