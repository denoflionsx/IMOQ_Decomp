// Views: camera, projection and screen matrices (system/sysview.cpp).
// Generated from the game's DWARF info by tools/dwarf_class.py.
#ifndef SYSVIEW_H
#define SYSVIEW_H

#include "libvu0.h"
#include "libgraph.h"

class ccLayer;

class ccView {  // size 0x280
public:
    /* 0x00 */ ccView *next;
    /* 0x10 */ sceVu0FVECTOR fview[4];
    /* 0x50 */ sceVu0FVECTOR world_view[4];
    /* 0x90 */ sceVu0FVECTOR view_screen[4];
    /* 0xD0 */ sceVu0FVECTOR world_screen[4];
    /* 0x110 */ sceVu0FVECTOR world_clip[4];
    /* 0x150 */ sceVu0FVECTOR clip_screen[4];
    /* 0x190 */ sceVu0FVECTOR layer_screen[4];
    /* 0x1D0 */ sceVu0FVECTOR bboxClipMin;
    /* 0x1E0 */ sceVu0FVECTOR bboxClipMax;
    /* 0x1F0 */ sceVu0FVECTOR clipMin;
    /* 0x200 */ sceVu0FVECTOR clipMax;
    /* 0x210 */ sceVu0FVECTOR viewVector;
    /* 0x220 */ sceGsScissor scissor;
    /* 0x228 */ float scx;
    /* 0x22C */ float scy;
    /* 0x230 */ float ax;
    /* 0x234 */ float ay;
    /* 0x238 */ float cx;
    /* 0x23C */ float cy;
    /* 0x240 */ float x;
    /* 0x244 */ float y;
    /* 0x248 */ float w;
    /* 0x24C */ float h;
    /* 0x250 */ float zmin;
    /* 0x254 */ float zmax;
    /* 0x258 */ float viewRange;
    /* 0x25C */ float divZ;
    /* 0x260 */ float screenZ;
    /* 0x264 */ float nearClip;
    /* 0x268 */ float farClip;
    /* 0x26C */ float frot;
    /* 0x270 */ float fcx;
    /* 0x274 */ float fcy;
};
typedef char check_size_ccView[sizeof(ccView) == 0x280 ? 1 : -1];

#endif
