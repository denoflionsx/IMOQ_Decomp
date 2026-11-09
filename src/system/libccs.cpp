#define LIBCCS_IMPL
#define CCSHADOWCHUNK_CTOR

#include "include_asm.h"
#include "libvu0.h"
#include "system/libcc3d.h"
#include "system/libccs.h"
#include "system/ringbuff.h"
#include "system/shadow.h"
#include "system/syshelper.h"
#include "system/sysmem.h"

class _sceDmaTag;
class ccBoneData;
class ccModelDmaNormal;
class HIT_MODEL;

class ccMmatChunk : public ccChunkBasis {
public:
    /* 0x08 */ ccChunkIndex* materialIndex;
    /* 0x0C */ unsigned int vertexNum;
    /* 0x10 */ unsigned short dmaTagSize;
    /* 0x14 */ _sceDmaTag* dmaTagData;
    /* 0x18 */ ccModelDmaVertex* vertexData;
    /* 0x1C */ ccModelDmaNormal* normalData;
    /* 0x20 */ ccModelDmaColor* colorData;
    /* 0x24 */ ccModelDmaST* stData;
    /* 0x28 */ ccChunkIndex** boneData;
    /* 0x2C */ unsigned int boneNum;
    /* 0x30 */ ccBoneData* offsetTbl;
    /* 0x34 */ unsigned int offsetNum;
    /* 0x38 */ ccBoneData** bone2Id;
    /* 0x3C */ unsigned short matrixNum;
    /* 0x40 */ void* csBoneData;
    /* 0x44 */ unsigned int csBoneSize;
} __attribute__((aligned(16))); /* size 0x50 */

class ccModelChunk : public ccChunkBasis {
public:
    /* 0x08 */ ccModelChunk* next;
    /* 0x0C */ ccChunkIndex* hitIndex;
    /* 0x10 */ ccBbox bbox;
    /* 0x40 */ float vertexScale;
    /* 0x44 */ ccChunkIndex** objIndexTbl;
    /* 0x48 */ signed int objIndexNum;
    /* 0x4C */ unsigned char blendType;
    /* 0x4E */ signed short zoffs;
    /* 0x50 */ unsigned short type;
    /* 0x52 */ unsigned short mmatNum;
    /* 0x60 */ ccMmatChunk mmat[1];
};

class ccHitChunk : public ccChunkBasis {
public:
    /* 0x08 */ ccHitChunk* next;
    /* 0x0C */ ccChunkIndex* modelIndex;
    /* 0x10 */ HIT_MODEL* hitModel;
}; /* size 0x14 */

INCLUDE_RODATA("asm/main/nonmatchings/system/libccs", lit3285);

ccStreamReader::ccStreamReader()
{
}
ccStreamReader::~ccStreamReader()
{
}
void ccStreamReader::SetStreamBuffer(void* blockAdrs, int blockSize, short blockNum, short (*check)(), short flag)
{
    OpenBuffer(blockAdrs, blockSize, blockNum);
}
void ccStreamReader::SetDataAdrs(void* dataAdrs)
{
    OpenData(dataAdrs);
}
INCLUDE_ASM("asm/main/nonmatchings/system/libccs", Init__8ccStreamFP14ccStreamReader);
ccStream::ccStream(ccStreamReader* reader)
{
    Init(reader);
    dataTop = 0;
}
INCLUDE_ASM("asm/main/nonmatchings/system/libccs", GetCCSAdrs__8ccStreamFPCc);
INCLUDE_ASM("asm/main/nonmatchings/system/libccs", GetCCSAdrsNE__8ccStreamFPCc);
INCLUDE_ASM("asm/main/nonmatchings/system/libccs", GetCCSAdrs__8ccStreamFP8ccStream);
INCLUDE_ASM("asm/main/nonmatchings/system/libccs", __dt__8ccStreamFv);
void ccStream::DelBboxChunk(ccBboxChunk* chunk)
{
    ccFree(chunk);
}
void ccStream::DelModelChunk(ccModelChunk* modelChunk)
{
    ccMmatChunk* mmatChunk;

    for (mmatChunk = modelChunk->mmat; mmatChunk < &modelChunk->mmat[modelChunk->mmatNum]; mmatChunk++) {
        ccFree(mmatChunk->csBoneData);
        ccFree(mmatChunk->stData);
        ccFree(mmatChunk->colorData);
        ccFree(mmatChunk->normalData);
        ccFree(mmatChunk->vertexData);
        ccFree(mmatChunk->dmaTagData);
        ccFree(mmatChunk->offsetTbl);
        ccFree(mmatChunk->boneData);
        ccFree(mmatChunk->bone2Id);
    }
    ccFree(modelChunk);
}
void ccStream::DelClumpChunk(ccClumpChunk* chunk)
{
    ccFree(chunk->parentTbl);
    ccFree(chunk);
}
void ccStream::DelPartChunk(ccPartChunk* chunk)
{
    ccFree(chunk);
}
void ccStream::DelObjChunk(ccObjChunk* chunk)
{
    ccFree(chunk);
}
void ccStream::DelEffChunk(ccEffChunk* chunk)
{
    ccFree(chunk);
}
void ccStream::DelHitChunk(ccHitChunk* chunk)
{
    ccFree(chunk->hitModel);
    ccFree(chunk);
}
void ccStream::DelMaterialChunk(ccMaterialChunk* chunk)
{
    ccFree(chunk);
}
void ccStream::DelCamChunk(ccCamChunk* chunk)
{
    ccFree(chunk);
}
void ccStream::DelLightChunk(void* chunk)
{
    ccFree(chunk);
}
INCLUDE_ASM("asm/main/nonmatchings/system/libccs", DecodeSetup__8ccStreamFv);
INCLUDE_ASM("asm/main/nonmatchings/system/libccs", GetChunkAdrs__8ccStreamFPCcP19ccChunkSearchResult);
INCLUDE_ASM("asm/main/nonmatchings/system/libccs", GetChunkAdrsF__8ccStreamFPCci);
INCLUDE_ASM("asm/main/nonmatchings/system/libccs", GetSubstAdrsF__8ccStreamFPCci);
INCLUDE_ASM("asm/main/nonmatchings/system/libccs", ConvALCNum_Obj__FP14ccStreamReaderRPUcP16ccAnmIndexCntTblRUi);
INCLUDE_ASM("asm/main/nonmatchings/system/libccs", ConvALCNum_Camera__FP14ccStreamReaderRPUcP16ccAnmIndexCntTblRUi);
INCLUDE_ASM("asm/main/nonmatchings/system/libccs", ConvALCNum_ModelVertex__FP14ccStreamReaderRPUcP16ccAnmIndexCntTblRUi);
INCLUDE_ASM("asm/main/nonmatchings/system/libccs", ConvALCNum_FsetMatCtrl__FP14ccStreamReaderRPUcP16ccAnmIndexCntTblRUiUi);
INCLUDE_ASM("asm/main/nonmatchings/system/libccs", ConvLCNum2ALCNum__10ccAnmChunkFP14ccStreamReaderRPUcP16ccAnmIndexCntTblRUiUs);
INCLUDE_ASM("asm/main/nonmatchings/system/libccs", ccAnmCtrlColor_GetSize__FUi);
INCLUDE_ASM("asm/main/nonmatchings/system/libccs", ccAnmCtrlColor_Init__FRPcPvUi);
INCLUDE_ASM("asm/main/nonmatchings/system/libccs", ccAnmCtrlColor_Set__FPfRPcUiUi);
INCLUDE_ASM("asm/main/nonmatchings/system/libccs", ccAnmCtrlColor_SetCtrl__FP14ccStreamReaderRPUcUiUi);
INCLUDE_ASM("asm/main/nonmatchings/system/libccs", ccAnmCtrlFloat_GetSize__FUi);
INCLUDE_ASM("asm/main/nonmatchings/system/libccs", ccAnmCtrlFloat_Init__FRPcPvUi);
INCLUDE_ASM("asm/main/nonmatchings/system/libccs", ccAnmCtrlFloat_Set__FRfRPcUiUif);
INCLUDE_ASM("asm/main/nonmatchings/system/libccs", ccAnmCtrlFloat_SetCtrl__FP14ccStreamReaderRPUcUiUi);
INCLUDE_ASM("asm/main/nonmatchings/system/libccs", ccAnmCtrlFVec3_GetSize__FUi);
INCLUDE_ASM("asm/main/nonmatchings/system/libccs", ccAnmCtrlFVec3_Init__FRPcPvUi);
INCLUDE_ASM("asm/main/nonmatchings/system/libccs", ccAnmCtrlFVec3_Set__FPfRPcUiUi);
INCLUDE_ASM("asm/main/nonmatchings/system/libccs", ccAnmCtrlFVec3_Set__FPA4_fRPcUiUi);
INCLUDE_ASM("asm/main/nonmatchings/system/libccs", ccAnmCtrlFVec3_SetCtrl__FP14ccStreamReaderRPUcUiUi);
INCLUDE_ASM("asm/main/nonmatchings/system/libccs", ccAnmCtrlRot_GetSize__FUi);
INCLUDE_ASM("asm/main/nonmatchings/system/libccs", ccAnmCtrlRot_Init__FRPcPvUi);
INCLUDE_ASM("asm/main/nonmatchings/system/libccs", ccAnmCtrlRot_Set__FPA4_fRPcUiUi);
INCLUDE_ASM("asm/main/nonmatchings/system/libccs", ccAnmCtrlRot_SetCtrl__FP14ccStreamReaderRPUcUiUi);
INCLUDE_ASM("asm/main/nonmatchings/system/libccs", MakeAnimeIndex__8ccStreamFP10ccAnmChunk);
INCLUDE_ASM("asm/main/nonmatchings/system/libccs", CompleteIndexChunkAdrs__8ccStreamFv);
INCLUDE_ASM("asm/main/nonmatchings/system/libccs", CompleteChunkAdrs__8ccStreamFv);
INCLUDE_ASM("asm/main/nonmatchings/system/libccs", CompleteChunk__8ccStreamFv);
INCLUDE_ASM("asm/main/nonmatchings/system/libccs", CompleteDecodeSetup__8ccStreamFv);
INCLUDE_ASM("asm/main/nonmatchings/system/libccs", DelAll__9ccAnmNoteFv);
INCLUDE_ASM("asm/main/nonmatchings/system/libccs", DeleteAnmIndex__8ccStreamFv);
INCLUDE_ASM("asm/main/nonmatchings/system/libccs", DelSceneObject__8ccStreamFv);
INCLUDE_ASM("asm/main/nonmatchings/system/libccs", __dt__21ccStreamDrawLayerListFv);
INCLUDE_ASM("asm/main/nonmatchings/system/libccs", Draw__21ccStreamDrawLayerListFv);
INCLUDE_ASM("asm/main/nonmatchings/system/libccs", SetTransparency__21ccStreamDrawLayerListFf);
ccShadowChunk::ccShadowChunk()
{
    pri = buffx = buffy = buffw = buffh = zbuffx = zbuffy = 0;
    multi = 1;
    shift = 0;
    length = 1000.0f;
}
INCLUDE_ASM("asm/main/nonmatchings/system/libccs", InitScene__8ccStreamFP7ccLayerP9ccDrawEnv);
INCLUDE_ASM("asm/main/nonmatchings/system/libccs", ccStream_PlaySceneThread__FP6ccTscb);
INCLUDE_ASM("asm/main/nonmatchings/system/libccs", PlayScene__8ccStreamFUiPvUi);
INCLUDE_ASM("asm/main/nonmatchings/system/libccs", PlaySceneMain__8ccStreamFP6ccTscbPvUi);
INCLUDE_ASM("asm/main/nonmatchings/system/libccs", EndScene__8ccStreamFv);
INCLUDE_ASM("asm/main/nonmatchings/system/libccs", ResetScene__8ccStreamFv);
INCLUDE_ASM("asm/main/nonmatchings/system/libccs", PrtDebugStatus__8ccStreamFii);
