/* CD/DVD access from the PS2 SDK's libcdvd.h (only what the game uses so far). */
#ifndef LIBCDVD_H
#define LIBCDVD_H

typedef struct sceCdRMode {  // size 0x4
    /* 0x00 */ unsigned char trycount;
    /* 0x01 */ unsigned char spindlctrl;
    /* 0x02 */ unsigned char datapattern;
    /* 0x03 */ unsigned char pad;
} sceCdRMode;
typedef char check_size_sceCdRMode[sizeof(sceCdRMode) == 0x4 ? 1 : -1];

typedef struct sceCdlFILE {  // size 0x24
    /* 0x00 */ unsigned int lsn;
    /* 0x04 */ unsigned int size;
    /* 0x08 */ char name[16];
    /* 0x18 */ unsigned char date[8];
    /* 0x20 */ unsigned int flag;
} sceCdlFILE;
typedef char check_size_sceCdlFILE[sizeof(sceCdlFILE) == 0x24 ? 1 : -1];

typedef struct sceCdCLOCK {  // size 0x8
    /* 0x00 */ unsigned char stat;
    /* 0x01 */ unsigned char second;
    /* 0x02 */ unsigned char minute;
    /* 0x03 */ unsigned char hour;
    /* 0x04 */ unsigned char pad;
    /* 0x05 */ unsigned char day;
    /* 0x06 */ unsigned char month;
    /* 0x07 */ unsigned char year;
} sceCdCLOCK;
typedef char check_size_sceCdCLOCK[sizeof(sceCdCLOCK) == 0x8 ? 1 : -1];

#ifdef __cplusplus
extern "C" {
#endif

int sceCdInit(int init_mode);
int sceCdMmode(int media);
int sceCdDiskReady(int mode);
int sceCdSearchFile(sceCdlFILE* fp, const char* name);
int sceCdRead(unsigned int lbn, unsigned int sectors, void* buf, sceCdRMode* mode);
int sceCdSync(int mode);
int sceCdGetError(void);
int sceCdStatus(void);
int sceCdStInit(unsigned int bufmax, unsigned int bankmax, unsigned int iop_bufaddr);
int sceCdStStart(unsigned int lbn, sceCdRMode* mode);
int sceCdStRead(unsigned int sectors, unsigned int* buf, unsigned int mode, unsigned int* err);
int sceCdStStop(void);

#ifdef __cplusplus
}
#endif

#endif
