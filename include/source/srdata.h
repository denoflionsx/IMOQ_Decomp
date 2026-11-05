// The staff roll's pages (source/srdata.cpp). Layouts from the game's DWARF
// info (docs/dwarf/source/stfroll.h).
#ifndef SRDATA_H
#define SRDATA_H

class ccSRData {  // size 0xc
public:
    /* 0x0 */ int x;
    /* 0x4 */ int y;
    /* 0x8 */ char* str;
};

class ccSRDataGrp {  // size 0xc
public:
    /* 0x0 */ ccSRData* data;
    /* 0x4 */ int dataNum;
    /* 0x8 */ char* bgName;
};

extern ccSRDataGrp g_srDataGrp[];

#endif
