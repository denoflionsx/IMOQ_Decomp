#line 2 "include/libmpeg.h"
#ifndef LIBMPEG_H
#define LIBMPEG_H

#include "types.h"

typedef struct {
    int width;
    int height;
    int frameCount;
    slong pts;
    slong dts;
    ulong flags;
    slong pts2nd;
    slong dts2nd;
    ulong flags2nd;
    void* sys;
} sceMpeg; /* size 0x48 */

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
    char* errMessage;
} sceMpegCbDataError;

typedef struct {
    sceMpegCbType type;
    slong pts;
    slong dts;
} sceMpegCbDataTimeStamp; /* size 0x18 */

typedef struct {
    sceMpegCbType type;
    unsigned char* header;
    unsigned char* data;
    unsigned int len;
    slong pts;
    slong dts;
} sceMpegCbDataStr; /* size 0x20 */

typedef union {
    sceMpegCbType type;
    sceMpegCbDataError error;
    sceMpegCbDataTimeStamp ts;
    sceMpegCbDataStr str;
} sceMpegCbData; /* size 0x20 */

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
sceMpegCallback sceMpegAddCallback(sceMpeg* mp, sceMpegCbType type, sceMpegCallback callback, void* anyData);
sceMpegCallback sceMpegAddStrCallback(sceMpeg* mp, int strType, int ch, sceMpegCallback callback, void* anyData);
int sceMpegGetPicture(sceMpeg* mp, sceIpuRGB32* rgb32, int mbcount);
int sceMpegReset(sceMpeg* mp);
int sceMpegIsEnd(sceMpeg* mp);
int sceMpegIsRefBuffEmpty(sceMpeg* mp);
int sceMpegDemuxPssRing(sceMpeg* mp, unsigned char* buff, int size, unsigned char* buff_top, int buff_size);
#ifdef __cplusplus
}
#endif

#endif
