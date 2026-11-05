/* MPEG decoding from the PS2 SDK's libmpeg.h (only what the game uses). */
#ifndef LIBMPEG_H
#define LIBMPEG_H

typedef struct {  /* size 0x48 */
    int width;
    int height;
    int frameCount;
    long pts;
    long dts;
    unsigned long flags;
    long pts2nd;
    long dts2nd;
    unsigned long flags2nd;
    void* sys;
} sceMpeg;

typedef enum {
    sceMpegCbError = 0,
    sceMpegCbNodata = 1,
    sceMpegCbStopDMA = 2,
    sceMpegCbRestartDMA = 3,
    sceMpegCbBackground = 4,
    sceMpegCbTimeStamp = 5,
    sceMpegCbStr = 6
} sceMpegCbType;

typedef struct {
    sceMpegCbType type;
} sceMpegCbData;

typedef struct {
    sceMpegCbType type;
    char* errMessage;
} sceMpegCbDataError;

typedef struct {  /* size 0x18 */
    sceMpegCbType type;
    long pts;
    long dts;
} sceMpegCbDataTimeStamp;

typedef struct {  /* size 0x20 */
    sceMpegCbType type;
    unsigned char* header;
    unsigned char* data;
    unsigned int len;
    long pts;
    long dts;
} sceMpegCbDataStr;

typedef int (*sceMpegCallback)(sceMpeg* mp, sceMpegCbData* cbdata, void* anyData);

typedef struct {
    unsigned char c[64 * 4];
} sceIpuRGB32;

#ifdef __cplusplus
extern "C" {
#endif
int sceMpegInit(void);
int sceMpegCreate(sceMpeg* mp, unsigned char* work_area, int work_area_size);
int sceMpegDelete(sceMpeg* mp);
int sceMpegAddCallback(sceMpeg* mp, sceMpegCbType type, sceMpegCallback callback, void* anyData);
int sceMpegAddStrCallback(sceMpeg* mp, int strType, int ch, sceMpegCallback callback, void* anyData);
int sceMpegGetPicture(sceMpeg* mp, sceIpuRGB32* rgb32, int mbcount);
int sceMpegReset(sceMpeg* mp);
int sceMpegIsEnd(sceMpeg* mp);
int sceMpegIsRefBuffEmpty(sceMpeg* mp);
int sceMpegDemuxPssRing(sceMpeg* mp, unsigned char* buff, int size, unsigned char* buff_top, int buff_size);
#ifdef __cplusplus
}
#endif

#endif
