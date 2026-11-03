// Static map models and objects (source/sobj.cpp). Generated from the game's
// DWARF info by tools/dwarf_class.py.
#ifndef SOBJ_H
#define SOBJ_H

#include "system/libcc3d.h"

class ccAnm;
class ccClump;
class ccModel;

class STATICMODEL {  // size 0x220
public:
    /* 0x00 */ int type;
    /* 0x04 */ ccModel *model;
    /* 0x10 */ sceVu0FVECTOR pos;
    /* 0x20 */ sceVu0FVECTOR rot;
    /* 0x30 */ float clip;
    /* 0x40 */ sceVu0FVECTOR local_world[4];
    /* 0x80 */ ccDrawModelParam param;

    ~STATICMODEL();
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

    ~STATICOBJECT();
};
typedef char check_size_STATICOBJECT[sizeof(STATICOBJECT) == 0x40 ? 1 : -1];

#endif
