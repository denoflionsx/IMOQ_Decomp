// D:\usr\RpgUS\prog\system\syslayer.cpp
// Draw layers, their sorted display lists and packet groups, and the buffer
// effects (raster noise, reverse and sampling) drawn through them. Not
// decompiled yet: every function is still the original assembly. The file is
// compiled as part of system.cpp, which includes it.

#include "include_asm.h"
#include "system/libcc3d.h"
#include "system/sysdl.h"
#include "system/syslayer.h"
#include "system/syslayer_ctor.h"
#include "system/sysview.h"

unsigned char* ccDrawPacket::checkAdrs;
int ccDrawPacket::checkSize;
ccDrawPacketTag* ccDrawPacket::checkTag;
ccDrawPacketTag** ccDrawPacket::checkRoot;
unsigned short ccDrawPacket::delGrpNum;
ccView* ccView::root;
ccDrawEnv* cc3d;
ccDrawEnv* ccDrawEnv::active;
ccDLSortNode* ccDLSort::buffTop;
ccDLSortNode* ccDLSort::buffNow;
ccDLSortNode* ccDLSort::buffEnd;
ccLayer* ccLayer::root;
ccLayer* ccLayer::active;

ccDrawPacketTag* ccDrawPacket::delGrpTbl[64];
ccLayer sysLayer;

INCLUDE_ASM("asm/nonmatchings/system/syslayer/Init__13ccRasterNoizeFP7ccLayer.s")
INCLUDE_ASM("asm/nonmatchings/system/syslayer/SetYH__13ccRasterNoizeFii.s")
INCLUDE_ASM("asm/nonmatchings/system/syslayer/SetY__13ccRasterNoizeFi.s")
INCLUDE_ASM("asm/nonmatchings/system/syslayer/SetTex__13ccRasterNoizeFUiUi.s")
INCLUDE_ASM("asm/nonmatchings/system/syslayer/SetNoize__13ccRasterNoizeFi.s")
INCLUDE_ASM("asm/nonmatchings/system/syslayer/MakePacket__13ccRasterNoizeFv.s")
INCLUDE_ASM("asm/nonmatchings/system/syslayer/__ct__15ccBufferReverceFv.s")
INCLUDE_ASM("asm/nonmatchings/system/syslayer/Init__15ccBufferReverceFv.s")
INCLUDE_ASM("asm/nonmatchings/system/syslayer/MakePacket__15ccBufferReverceFv.s")
INCLUDE_ASM("asm/nonmatchings/system/syslayer/__ct__16ccBufferSamplingFv.s")
INCLUDE_ASM("asm/nonmatchings/system/syslayer/Init__16ccBufferSamplingFv.s")
INCLUDE_ASM("asm/nonmatchings/system/syslayer/SetReflex__16ccBufferSamplingFffUi.s")
INCLUDE_ASM("asm/nonmatchings/system/syslayer/SetShade__16ccBufferSamplingFifUi.s")
INCLUDE_ASM("asm/nonmatchings/system/syslayer/SetShade__16ccBufferSamplingFiiiiifUi.s")
INCLUDE_ASM("asm/nonmatchings/system/syslayer/iFuncBuffSampling0__FP9bsPacket0.s")
INCLUDE_ASM("asm/nonmatchings/system/syslayer/iFuncBuffSampling1__FP9bsPacket1.s")
INCLUDE_ASM("asm/nonmatchings/system/syslayer/MakePacket__16ccBufferSamplingFP7ccLayer.s")
INCLUDE_ASM("asm/nonmatchings/system/syslayer/StoreDLNode__12ccDLSortNodeFP16ccDrawPacketCtrl.s")
INCLUDE_ASM("asm/nonmatchings/system/syslayer/AddPacketBack__16ccDrawPacketCtrlFP10_sceDmaTagP10_sceDmaTag.s")
INCLUDE_ASM("asm/nonmatchings/system/syslayer/Add__8ccDLSortFfP10_sceDmaTagP10_sceDmaTag.s")
INCLUDE_ASM("asm/nonmatchings/system/syslayer/Init__7ccLayerFsP6ccView.s")
INCLUDE_ASM("asm/nonmatchings/system/syslayer/__dt__7ccLayerFv.s")
INCLUDE_ASM("asm/nonmatchings/system/syslayer/Refresh__7ccLayerFv.s")
INCLUDE_ASM("asm/nonmatchings/system/syslayer/AddAll__7ccLayerFP10_sceDmaTag.s")
INCLUDE_ASM("asm/nonmatchings/system/syslayer/OffFlipExcept__7ccLayerFv.s")
INCLUDE_ASM("asm/nonmatchings/system/syslayer/OnFlipExcept__7ccLayerFv.s")
INCLUDE_ASM("asm/nonmatchings/system/syslayer/Add__7ccLayerFv.s")
INCLUDE_ASM("asm/nonmatchings/system/syslayer/Del__7ccLayerFv.s")
INCLUDE_ASM("asm/nonmatchings/system/syslayer/iFuncDrawBuffTrans__FP15BuffTransPacket.s")
INCLUDE_ASM("asm/nonmatchings/system/syslayer/ccMakePacketDrawBuffTrans__FUiUiUiUiUiPiP7ccLayer.s")
INCLUDE_ASM("asm/nonmatchings/system/syslayer/MakePacketDrawBuffTrans__7ccLayerFP10ccTexChunk.s")
