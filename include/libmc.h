/* The PS2 SDK's memory card library (libmc.h), only what the game uses. */
#ifndef LIBMC_H
#define LIBMC_H

typedef struct {  /* size 0x3c4 */
    unsigned char Head[4];
    unsigned short Reserv1;
    unsigned short OffsLF;
    unsigned int Reserv2;
    unsigned int TransRate;
    int BgColor[4][4];
    float LightDir[3][4];
    float LightColor[3][4];
    float Ambient[4];
    unsigned char TitleName[68];
    unsigned char FnameView[64];
    unsigned char FnameCopy[64];
    unsigned char FnameDel[64];
    unsigned char Reserve3[512];
} sceMcIconSys;

typedef struct {  /* size 0x8 */
    unsigned char Resv2;
    unsigned char Sec;
    unsigned char Min;
    unsigned char Hour;
    unsigned char Day;
    unsigned char Month;
    unsigned short Year;
} sceMcStDateTime;

typedef struct {  /* size 0x40 */
    sceMcStDateTime _Create;
    sceMcStDateTime _Modify;
    unsigned int FileSizeByte;
    unsigned short AttrFile;
    unsigned short Reserve1;
    unsigned int Reserve2;
    unsigned int PdaAplNo;
    unsigned char EntryName[32];
} sceMcTblGetDir;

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
