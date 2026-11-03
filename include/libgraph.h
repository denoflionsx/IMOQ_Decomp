// GS register types from the PS2 SDK's libgraph.h (only what the game uses so far).
#ifndef LIBGRAPH_H
#define LIBGRAPH_H


class sceGsTex0 {  // size 0x8
public:
    /* 0x00 bit 0 */ unsigned long TBP0 : 14;
    /* 0x00 bit 14 */ unsigned long TBW : 6;
    /* 0x00 bit 20 */ unsigned long PSM : 6;
    /* 0x00 bit 26 */ unsigned long TW : 4;
    /* 0x00 bit 30 */ unsigned long TH : 4;
    /* 0x00 bit 34 */ unsigned long TCC : 1;
    /* 0x00 bit 35 */ unsigned long TFX : 2;
    /* 0x00 bit 37 */ unsigned long CBP : 14;
    /* 0x00 bit 51 */ unsigned long CPSM : 4;
    /* 0x00 bit 55 */ unsigned long CSM : 1;
    /* 0x00 bit 56 */ unsigned long CSA : 5;
    /* 0x00 bit 61 */ unsigned long CLD : 3;
};
typedef char check_size_sceGsTex0[sizeof(sceGsTex0) == 0x8 ? 1 : -1];

class sceGsTex1 {  // size 0x8
public:
    /* 0x00 bit 0 */ unsigned long LCM : 1;
    /* 0x00 bit 1 */ unsigned long pad01 : 1;
    /* 0x00 bit 2 */ unsigned long MXL : 3;
    /* 0x00 bit 5 */ unsigned long MMAG : 1;
    /* 0x00 bit 6 */ unsigned long MMIN : 3;
    /* 0x00 bit 9 */ unsigned long MTBA : 1;
    /* 0x00 bit 10 */ unsigned long pad10 : 9;
    /* 0x00 bit 19 */ unsigned long L : 2;
    /* 0x00 bit 21 */ unsigned long pad21 : 11;
    /* 0x00 bit 32 */ unsigned long K : 12;
    /* 0x00 bit 44 */ unsigned long pad44 : 20;
};
typedef char check_size_sceGsTex1[sizeof(sceGsTex1) == 0x8 ? 1 : -1];

#endif
