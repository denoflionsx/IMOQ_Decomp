// Lattices: strips of quads that follow a moving point, drawn as Gouraud
// triangles (source/lattice.cpp). Generated from the game's DWARF info by
// tools/dwarf_class.py.
#ifndef LATTICE_H
#define LATTICE_H

#include "eetypes.h"
#include "libvu0.h"

union ccQW {  // size 0x10
    /* 0x00 */ u_long128 ul128;
    /* 0x00 */ unsigned long ul64[2];
    /* 0x00 */ unsigned int ui32[4];
    /* 0x00 */ int i32[4];
    /* 0x00 */ sceVu0FVECTOR fv;
};
typedef char check_size_ccQW[sizeof(ccQW) == 0x10 ? 1 : -1];

class ccLatticeVertex {  // size 0x70
public:
    /* 0x00 */ sceVu0FVECTOR pos[3];
    /* 0x30 */ int pos2[3][4];
    /* 0x60 */ signed short calcFlag[3];
    /* 0x66 */ signed short cnt;
};
typedef char check_size_ccLatticeVertex[sizeof(ccLatticeVertex) == 0x70 ? 1 : -1];

class ccLattice {  // size 0x740
public:
    /* 0x00 */ signed short nFlag;
    /* 0x02 */ signed short num;
    /* 0x04 */ int color;
    /* 0x08 */ int packetSize;
    /* 0x0C */ float sortZ;
    /* 0x10 */ signed short maxX;
    /* 0x12 */ signed short maxY;
    /* 0x14 */ signed short subdivisionX;
    /* 0x16 */ signed short subdivisionY;
    /* 0x18 */ signed short alpha;
    /* 0x1A */ signed short flip;
    /* 0x20 */ ccLatticeVertex vertex[16];
    /* 0x720 */ u_long128* colorTbl;
    /* 0x724 */ ccQW* packetTop;
    /* 0x728 */ signed short iNum;
    /* 0x72A */ signed short iFlag;
    /* 0x72C */ signed short cFlag;
    /* 0x72E */ signed short head;
    /* 0x730 */ signed short tail;

    ccLattice(int n, int c);
    ~ccLattice();
    void Init(int n, int c);
    void ClearCnt();
    void MakePacket(int x, int a, int b, int k);
    void SendPacket();
    void SetPos(float* pos, int number);
    void NextVertex();
    void Disp();
    void ClearCalcFlag();
} __attribute__((aligned(16)));
typedef char check_size_ccLattice[sizeof(ccLattice) == 0x740 ? 1 : -1];

#endif
