// Shadow packets (system/shadow.cpp). Layouts from the game's DWARF info
// (docs/dwarf/system/system.h). Only what other files use so far.
#ifndef SHADOW_H
#define SHADOW_H

#include "libdma.h"
#include "system/syslayer.h"

class ccShadowPacketList {  // size 0x10
public:
    /* 0x00 */ ccShadowPacketList* next;
    /* 0x04 */ unsigned char alpha;
    /* 0x08 */ sceDmaTag* tags;
    /* 0x0C */ sceDmaTag* tage;
};
typedef char check_size_ccShadowPacketList[sizeof(ccShadowPacketList) == 0x10 ? 1 : -1];

class ccShadowPacket {  // size 0x160
public:
    /* 0x000 */ ccShadowPacket* next;
    /* 0x010 */ ccLayer layer;
    /* 0x050 */ ccShadowPacketList plistTbl[16];
    /* 0x150 */ ccShadowPacketList* plistRoot;
    /* 0x154 */ signed short plistNum;
    /* 0x156 */ signed short buffAdrs;
    /* 0x158 */ signed short zbuffAdrs;
    /* 0x15A */ unsigned char buffTw;
    /* 0x15B */ unsigned char buffTh;
    /* 0x15C */ unsigned char type;
    /* 0x15D */ unsigned char alpha;
    /* 0x15E */ unsigned char multi;
    /* 0x15F */ unsigned char shift;

    static void SetShadowPacketAll();
};
typedef char check_size_ccShadowPacket[sizeof(ccShadowPacket) == 0x160 ? 1 : -1];

#endif
