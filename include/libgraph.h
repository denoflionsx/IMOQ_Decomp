// GS register types from the PS2 SDK's libgraph.h (only what the game uses so far).
#ifndef LIBGRAPH_H
#define LIBGRAPH_H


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
