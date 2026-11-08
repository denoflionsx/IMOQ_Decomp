#include "libipu.h"
#include "libmpeg.h"

// Partial private decoder state.
typedef struct {
    /* 0x00 */ unsigned char unk_00[0x4C];
    /* 0x4C */ sceIpuDmaEnv dmaEnv;
} MpegSys;

extern void sceIpuStopDMA(sceIpuDmaEnv* env);
extern void sceIpuRestartDMA(sceIpuDmaEnv* env);

// The SDK callbacks leave their return values unspecified.
int _defStopDMA(sceMpeg* mp, sceMpegCbData* cbdata, void* anyData)
{
    sceIpuStopDMA(&((MpegSys*)mp->sys)->dmaEnv);
}

int _defRestartDMA(sceMpeg* mp, sceMpegCbData* cbdata, void* anyData)
{
    sceIpuRestartDMA(&((MpegSys*)mp->sys)->dmaEnv);
}
