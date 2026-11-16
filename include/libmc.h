#line 2 "include/libmc.h"
#ifndef LIBMC_H
#define LIBMC_H

typedef int _iconVu0IVECTOR[4];
typedef float _iconVu0FVECTOR[4];

typedef struct {
    unsigned char Head[4];
    unsigned short Reserv1;
    unsigned short OffsLF;
    unsigned int Reserv2;
    unsigned int TransRate;
    _iconVu0IVECTOR BgColor[4];
    _iconVu0FVECTOR LightDir[3];
    _iconVu0FVECTOR LightColor[3];
    _iconVu0FVECTOR Ambient;
    unsigned char TitleName[68];
    unsigned char FnameView[64];
    unsigned char FnameCopy[64];
    unsigned char FnameDel[64];
    unsigned char Reserve3[512];
} sceMcIconSys; /* size 0x3c4 */

typedef struct {
    unsigned char Resv2;
    unsigned char Sec;
    unsigned char Min;
    unsigned char Hour;
    unsigned char Day;
    unsigned char Month;
    unsigned short Year;
} sceMcStDateTime; /* size 0x8 */

typedef struct {
    sceMcStDateTime _Create;
    sceMcStDateTime _Modify;
    unsigned int FileSizeByte;
    unsigned short AttrFile;
    unsigned short Reserve1;
    unsigned int Reserve2;
    unsigned int PdaAplNo;
    unsigned char EntryName[32];
} sceMcTblGetDir; /* size 0x40 */

#ifdef __cplusplus
extern "C" {
#endif
int sceMcInit(void);
int sceMcGetInfo(int port, int slot, int* type, int* free, int* format);
int sceMcOpen(int port, int slot, const char* name, int mode);
int sceMcClose(int fd);
int sceMcRead(int fd, void* buff, int size);
int sceMcWrite(int fd, const void* buff, int size);
int sceMcFlush(int fd);
int sceMcMkdir(int port, int slot, const char* name);
int sceMcChdir(int port, int slot, const char* newDir, char* oldDir);
int sceMcGetDir(int port, int slot, const char* name, unsigned int mode, int maxent, sceMcTblGetDir* table);
int sceMcFormat(int port, int slot);
int sceMcSync(int mode, int* cmd, int* result);
#ifdef __cplusplus
}
#endif

#endif
