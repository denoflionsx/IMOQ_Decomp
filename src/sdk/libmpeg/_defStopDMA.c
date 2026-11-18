#include "libipu.h"
#include "libmpeg.h"

// Partial decoder state
typedef struct {
    /* 0x00 */ unsigned char unk_00[0x4C];
    /* 0x4C */ sceIpuDmaEnv dmaEnv;
} MpegSys;

extern void sceIpuStopDMA(sceIpuDmaEnv* env);
extern void sceIpuRestartDMA(sceIpuDmaEnv* env);

unsigned char _defIQM[64] __attribute__((aligned(64))) = {
    8,  16, 16, 19, 16, 19, 22, 22, 22, 22, 22, 22, 26, 24, 26, 27, 27, 27, 26, 26, 26, 26, 27, 27, 27, 29, 29, 29, 34, 34, 34, 29,
    29, 29, 27, 27, 29, 29, 32, 32, 34, 34, 37, 38, 37, 35, 35, 34, 35, 38, 38, 40, 40, 40, 48, 48, 46, 46, 56, 56, 58, 69, 69, 83,
};

unsigned char _defNIQM[64] __attribute__((aligned(8))) = {
    16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16,
    16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16,
};

// These callbacks return no value
int _defStopDMA(sceMpeg* mp, sceMpegCbData* cbdata, void* anyData)
{
    sceIpuStopDMA(&((MpegSys*)mp->sys)->dmaEnv);
}

int _defRestartDMA(sceMpeg* mp, sceMpegCbData* cbdata, void* anyData)
{
    sceIpuRestartDMA(&((MpegSys*)mp->sys)->dmaEnv);
}
