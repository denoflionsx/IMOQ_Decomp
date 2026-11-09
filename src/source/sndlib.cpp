#include "include_asm.h"
#include "source/sndlib.h"
#include "source/sndSYS.h"
#include "libsdr.h"
#include "source/common.h"
#include "source/skillparam.h"
#include "source/strtbl.h"
#include "source/stream.h"
#include "system/libccs2.h"
#include "system/libccs.h"
#include "source/event.h"
#include "source/ccSaveData.h"
#include "source/mother.h"
#include "source/camera.h"
#include "source/world_man.h"
#include "source/roottown.h"
#include "source/player.h"
#include "system/syshelper.h"
#include "source/calc.h"
#include "math.h"
#include "string.h"

class SE_NT {
public:
    /* 0x0 */ int code;
    /* 0x4 */ char note;
    /* 0x5 */ char velocity;
    /* 0x6 */ short dummy;
}; /* size 0x8 */

class VOICE_DATA {
public:
    /* 0x0 */ int ofs;
    /* 0x4 */ int siz;
}; /* size 0x8 */

extern SE_NT* spcSeTbl[];
extern SE_NT* enemySeTbl[];
extern SE_NT inuSeData[];
extern VOICE_DATA voiceFoodTbl[];
extern VOICE_DATA voiceFoodTblE[];
extern VOICE_DATA* vdRequest;
extern int voiceFile;
extern VOICE_DATA aquaTbl[];
extern VOICE_DATA aquaTblE[];
extern VOICE_DATA boneTbl[];
extern VOICE_DATA boneTblE[];
extern VOICE_DATA chibigusoTbl[];
extern VOICE_DATA chibigusoTblE[];
extern VOICE_DATA fidhellVoiceTbl[];
extern VOICE_DATA fidhellVoiceTblE[];
extern VOICE_DATA fountainVoiceTbl[];
extern VOICE_DATA fountainVoiceTblE[];
extern VOICE_DATA gusoponTbl[];
extern VOICE_DATA gusoponTblE[];
extern VOICE_DATA inu0VoiceTbl[];
extern VOICE_DATA inu0VoiceTblE[];
extern VOICE_DATA inu1VoiceTbl[];
extern VOICE_DATA inu1VoiceTblE[];
extern VOICE_DATA inu2VoiceTbl[];
extern VOICE_DATA inu2VoiceTblE[];
extern VOICE_DATA inu3VoiceTbl[];
extern VOICE_DATA inu3VoiceTblE[];
extern VOICE_DATA ironTbl[];
extern VOICE_DATA ironTblE[];
extern VOICE_DATA kizokuTbl[];
extern VOICE_DATA kizokuTblE[];
extern VOICE_DATA milkTbl[];
extern VOICE_DATA milkTblE[];
extern VOICE_DATA partyInOutVoiceTbl[];
extern VOICE_DATA partyInOutVoiceTblE[];
extern VOICE_DATA poisonTbl[];
extern VOICE_DATA poisonTblE[];
extern VOICE_DATA presentVoiceTbl[];
extern VOICE_DATA presentVoiceTblE[];
extern VOICE_DATA rockerTbl[];
extern VOICE_DATA rockerTblE[];
extern VOICE_DATA spcTalkVoiceTbl[];
extern VOICE_DATA spcTalkVoiceTblE[];
extern VOICE_DATA suneTbl[];
extern VOICE_DATA suneTblE[];
extern VOICE_DATA woodTbl[];
extern VOICE_DATA woodTblE[];

extern VOICE_DATA* evVoiceDataVol1M[];
extern VOICE_DATA* evVoiceDataVol1ME[];
extern VOICE_DATA* evVoiceDataVol1S[];
extern VOICE_DATA* evVoiceDataVol1SE[];
extern VOICE_DATA* evVoiceDataVol2M[];
extern VOICE_DATA* evVoiceDataVol2S[];
extern VOICE_DATA* evVoiceDataVol2P[];
extern VOICE_DATA* evVoiceDataVol3M[];
extern VOICE_DATA* evVoiceDataVol3S[];
extern VOICE_DATA* evVoiceDataVol3P[];
extern VOICE_DATA* evVoiceDataVol4M[];
extern VOICE_DATA* evVoiceDataVol4S[];
extern VOICE_DATA* evVoiceDataVol4P[];
void ccVoiceRequest(int id, int mesNum);
extern VOICE_DATA* voiceData[18];
extern VOICE_DATA* voiceDataE[18];
extern char* spcVoiceData[19];
extern char* spcVoiceDataE[19];
ccSkillParam* ccGetSkillParam(int id);
extern char* evVoiceFile[];
extern char* evVoiceFileE[];

void ccSeOn3DNote(int code, float* pos, char note);
void ccSeOnPCStep(ccChar* pc);
static int seHitAttr(int hitAttr);
void ccSndStreamBGM(int param);
void ccMesVoicePlay();

class VOICE_BANK {
public:
    /* 0x00 */ unsigned int ofs;
    /* 0x04 */ unsigned int siz;
    /* 0x08 */ unsigned int mode;
    /* 0x0C */ unsigned int vol;
    /* 0x10 */ char fName[48];
}; /* size 0x40 */

extern VOICE_BANK vBank;
extern int bgmParam[2][2];
extern VOICE_DATA bgmWavTbl[];

class ROOTTOWN01;

// Only the stream state used by the sound dispatcher.
class ccStreamLoadPlay {
public:
    /* 0x000 */ char unk000[0x25C];
    /* 0x25C */ int strcode;
};

class SETBL {
public:
    /* 0x0 */ char progNo;
    /* 0x1 */ char port;
    /* 0x2 */ char ch;
    /* 0x3 */ char note;
    /* 0x4 */ char velocity;
    /* 0x5 */ char dummy;
    /* 0x6 */ short decay;
}; /* size 0x8 */

class sceMSInHsMsg {
public:
    unsigned char d[7];
}; /* size 0x7 */

class sceCslCtx;
extern sceCslCtx* msinCtxPtr;
extern SETBL seData[];
extern "C" int sceMSIn_PutMsg(sceCslCtx* ctx, unsigned int port, unsigned int msg);
extern "C" int sceMSIn_PutHsMsg(sceCslCtx* ctx, unsigned int port, sceMSInHsMsg* msg);

extern int bgmWavCmd;
extern int looptest;
float ccGetDist(float* a, float* b);
extern unsigned short hdSynPortVol[4];
extern int sqStatus[3];

void ccPortVolSet(int port, unsigned short vol);
static int calcVel(float* pos, SETBL* se);
static int calcPan(float* pos);

void ccSetMainVol(int vol)
{
    int mainVol = ccSnd->mainVol;
    int volume;
    if (mainVol != vol) {
        volume = (vol * 0x3FFF) >> 8;
        ccSnd->mainVol = vol;
        ccSnd->sdRemote[0] = 1;
        ccSnd->sdData[0] = volume;
    }
}

#ifdef NON_MATCHING
void ccSetBgmVol(int vol)
{
    int volume = vol;
    if (vol < 0) {
        volume = 0;
    }
    if (vol > 256) {
        volume = 256;
    }
    if (vol != ccSnd->bgmVol) {
        ccSnd->bgmVol = volume;
        ccSnd->changeBgmVol = 1;
    }
}
#else
INCLUDE_ASM("asm/main/nonmatchings/source/sndlib", ccSetBgmVol__Fi);
#endif

#ifdef NON_MATCHING
void ccSetSeVol(int vol)
{
    int volume = vol;
    if (vol < 0) {
        volume = 0;
    }
    if (vol > 256) {
        volume = 256;
    }
    if (vol != ccSnd->seVol) {
        ccSnd->seVol = volume;
        ccSnd->changeSeVol = 1;
    }
}
#else
INCLUDE_ASM("asm/main/nonmatchings/source/sndlib", ccSetSeVol__Fi);
#endif

void ccSetInputVol(int vol)
{
    sceSdRemote(1, 0x8010, 0xF80, vol);
    sceSdRemote(1, 0x8010, 0x1080, vol);
}

void ccSetOutputMode(int mode)
{
    if (mode != ccSnd->outputMode && (unsigned int)mode < 2) {
        ccSnd->outputMode = mode;
        ccSnd->sdRemote[2] = 3;
        ccSnd->sdData[2] = mode;
    }
}

#ifdef NON_MATCHING
void ccSndChangeOption()
{
    int area;
    char playtype;

    if (ccSnd->changeBgmVol != 0) {
        if (game->status == 5) {
            area = game->area;
            switch (area) {
            case 0:
                if (ccSnd->stageParam == 3) {
                    if (ccSnd->free[0] == 0) {
                        ccPortVolSet(1, ccSnd->sqtbl[0].vol);
                        ccPortVolSet(3, ccSnd->sqtbl[2].vol);
                    }
                    else {
                        ccPortVolSet(2, ccSnd->sqtbl[1].vol);
                        ccPortVolSet(3, ccSnd->sqtbl[2].vol);
                    }
                }
                else {
                    ccPortVolSet(1, ccSnd->sqtbl[0].vol);
                    ccPortVolSet(2, ccSnd->sqtbl[1].vol);
                    ccPortVolSet(3, ccSnd->sqtbl[2].vol);
                }
                break;
            case 2:
            case 1:
                if (ccSnd->stageParam == 2) {
                    if (ccSnd->free[1] != 1) {
                        ccPortVolSet(2, ccSnd->sqtbl[1].vol);
                    }
                    else {
                        ccPortVolSet(1, ccSnd->sqtbl[0].vol);
                        ccPortVolSet(2, ccSnd->sqtbl[1].vol);
                    }
                }
                else {
                    playtype = ccSnd->playtype;
                    if ((playtype != 2) && (playtype != 1)) {
                        ccPortVolSet(1, ccSnd->sqtbl[0].vol);
                        ccPortVolSet(2, ccSnd->sqtbl[1].vol);
                        ccPortVolSet(3, ccSnd->sqtbl[2].vol);
                    }
                    else {
                        ccPortVolSet(1, ccSnd->sqtbl[0].vol);
                        ccPortVolSet(2, ccSnd->sqtbl[1].vol);
                        ccPortVolSet(3, ccSnd->sqtbl[2].vol);
                    }
                }
                break;
            default:
                ccPortVolSet(1, ccSnd->sqtbl[0].vol);
                ccPortVolSet(2, ccSnd->sqtbl[1].vol);
                ccPortVolSet(3, ccSnd->sqtbl[2].vol);
                break;
            }
        }
        else {
            ccPortVolSet(1, ccSnd->sqtbl[0].vol);
            ccPortVolSet(2, ccSnd->sqtbl[1].vol);
            ccPortVolSet(3, ccSnd->sqtbl[2].vol);
        }
        ccSnd->changeBgmVol = 0;
    }
    if (ccSnd->changeSeVol != 0) {
        ccPortVolSet(0, 256);
        ccSnd->changeSeVol = 0;
    }
}
#else
INCLUDE_ASM("asm/main/nonmatchings/source/sndlib", ccSndChangeOption__Fv);
#endif

void ccSqPlay(int sqId)
{
    int midiport;
    int hdport;
    if (sqId < ccSnd->sqNum) {
        if (sqStatus[sqId] == 1 || sqStatus[sqId] == 3) {
            return;
        }
        hdport = ccSnd->sqtbl[sqId].hdPort;
        midiport = ccSnd->sqtbl[sqId].midiPort;
        hdSynPortVol[hdport] = ccSnd->sqtbl[sqId].vol;
        ccPortVolSet(hdport, hdSynPortVol[hdport]);
        ccSndCmd3(midiport + 0x110, 0);
        sqStatus[sqId] = 1;
    }
}

void ccSqPlayVol(int sqId, unsigned short vol)
{
    int midiport;
    int hdport;
    if (sqId < ccSnd->sqNum) {
        if (sqStatus[sqId] == 1 || sqStatus[sqId] == 3) {
            return;
        }
        hdport = ccSnd->sqtbl[sqId].hdPort;
        midiport = ccSnd->sqtbl[sqId].midiPort;
        if (vol < 0) {
            vol = 0;
        }
        if (vol > ccSnd->sqtbl[sqId].vol) {
            vol = ccSnd->sqtbl[sqId].vol;
        }
        hdSynPortVol[hdport] = vol;
        ccPortVolSet(hdport, hdSynPortVol[hdport]);
        ccSndCmd3(midiport + 0x110, 0);
        sqStatus[sqId] = 1;
    }
}

void ccSqStop(int sqId)
{
    int midiport;
    if (sqId < ccSnd->sqNum) {
        midiport = ccSnd->sqtbl[sqId].midiPort;
        if (sqStatus[sqId] == 1 || sqStatus[sqId] == 3) {
            ccSndCmd3(midiport + 0x20, 0);
            ccSnd->fade[midiport].fadeSw = 0;
            sqStatus[sqId] = 0;
        }
    }
}

#ifdef NON_MATCHING
void ccSqFade(int sqId, unsigned short per, int t, unsigned char sw)
{
    int midiport;
    int hdport;
    int endVol;
    int nowVol;
    if (sqId < ccSnd->sqNum) {
        midiport = ccSnd->sqtbl[sqId].midiPort;
        ccSnd->fade[midiport].fadeSw = sw;
        ccSnd->fade[midiport].time = t;
        hdport = ccSnd->sqtbl[sqId].hdPort;
        nowVol = hdSynPortVol[hdport] << 8;
        endVol = (ccSnd->sqtbl[sqId].vol * per) & 0x1FF00;
        ccSnd->fade[midiport].rate = (nowVol - endVol) / t;
        ccSnd->fade[midiport].volume = nowVol;
        ccSnd->fade[midiport].endVol = endVol >> 8;
    }
}
#else
INCLUDE_ASM("asm/main/nonmatchings/source/sndlib", ccSqFade__FiUsiUc);
#endif

void ccSeOn(int code)
{
    SETBL* se = &seData[code];
    if (sceMSIn_PutMsg(msinCtxPtr, se->port, ((se->ch | 0xC0) & 0xFF) | ((se->progNo & 0x7F) << 8)) == 0) {
        sceMSIn_PutMsg(msinCtxPtr, se->port, ((se->ch | 0x90) & 0xFF) | ((se->note & 0x7F) << 8) | ((se->velocity & 0x7F) << 16));
    }
}

void ccSeOnNote(int code, char note)
{
    SETBL* se;
    if (note < 0) {
        note = 0;
    }
    if (note > 127) {
        note = 127;
    }
    se = &seData[code];
    if (sceMSIn_PutMsg(msinCtxPtr, se->port, ((se->ch | 0xC0) & 0xFF) | ((se->progNo & 0x7F) << 8)) == 0) {
        sceMSIn_PutMsg(msinCtxPtr, se->port, ((se->ch | 0x90) & 0xFF) | ((note & 0x7F) << 8) | ((se->velocity & 0x7F) << 16));
    }
}

#ifdef NON_MATCHING
void ccSeOn3D(int code, float* pos)
{
    unsigned short cdeg;
    int panpot;
    int velocity;
    SETBL* se;
    sceMSInHsMsg hsMsg;

    se = &seData[code];
    velocity = calcVel(pos, se);
    if (velocity > se->velocity) {
        velocity = se->velocity;
    }
    ccSnd->testVelocity = velocity;
    if (velocity < 0) {
        return;
    }
    panpot = calcPan(pos);
    cdeg = panpot;
    sceMSIn_PutMsg(msinCtxPtr, se->port, ((se->ch | 0xC0) & 0xFF) | ((se->progNo & 0x7F) << 8));
    hsMsg.d[0] = 0xF9;
    hsMsg.d[1] = 1;
    hsMsg.d[2] = se->ch;
    hsMsg.d[3] = panpot >> 16;
    hsMsg.d[4] = 0;
    sceMSIn_PutHsMsg(msinCtxPtr, se->port, &hsMsg);
    if (cdeg > 0x4000 && cdeg < 0xC000) {
        hsMsg.d[0] = 0xF9;
        hsMsg.d[1] = 2;
        hsMsg.d[2] = se->ch;
        hsMsg.d[3] = 120;
        hsMsg.d[4] = 63;
        sceMSIn_PutHsMsg(msinCtxPtr, se->port, &hsMsg);
    }
    hsMsg.d[0] = 0xFD;
    hsMsg.d[1] = 0x10;
    hsMsg.d[2] = se->ch;
    hsMsg.d[3] = se->note;
    hsMsg.d[4] = 0;
    hsMsg.d[5] = velocity;
    hsMsg.d[6] = 0;
    sceMSIn_PutHsMsg(msinCtxPtr, se->port, &hsMsg);
}
#else
INCLUDE_ASM("asm/main/nonmatchings/source/sndlib", ccSeOn3D__FiPf);
#endif

#ifdef NON_MATCHING
void ccSeOn3DNote(int code, float* pos, char note)
{
    unsigned short cdeg;
    int panpot;
    int velocity;
    SETBL* se;
    sceMSInHsMsg hsMsg;

    se = &seData[code];
    if (note < 0 || note > 127) {
        return;
    }
    velocity = calcVel(pos, se);
    if (velocity > se->velocity) {
        velocity = se->velocity;
    }
    if (velocity < 0) {
        return;
    }
    panpot = calcPan(pos);
    cdeg = panpot;
    sceMSIn_PutMsg(msinCtxPtr, se->port, ((se->ch | 0xC0) & 0xFF) | ((se->progNo & 0x7F) << 8));
    hsMsg.d[0] = 0xF9;
    hsMsg.d[1] = 1;
    hsMsg.d[2] = se->ch;
    hsMsg.d[3] = panpot >> 16;
    hsMsg.d[4] = 0;
    sceMSIn_PutHsMsg(msinCtxPtr, se->port, &hsMsg);
    if (cdeg > 0x4000 && cdeg < 0xC000) {
        hsMsg.d[0] = 0xF9;
        hsMsg.d[1] = 2;
        hsMsg.d[2] = se->ch;
        hsMsg.d[3] = 120;
        hsMsg.d[4] = 63;
        sceMSIn_PutHsMsg(msinCtxPtr, se->port, &hsMsg);
    }
    hsMsg.d[0] = 0xFD;
    hsMsg.d[1] = 0x10;
    hsMsg.d[2] = se->ch;
    hsMsg.d[3] = note;
    hsMsg.d[4] = 0;
    hsMsg.d[5] = velocity;
    hsMsg.d[6] = 0;
    sceMSIn_PutHsMsg(msinCtxPtr, se->port, &hsMsg);
}
#else
INCLUDE_ASM("asm/main/nonmatchings/source/sndlib", ccSeOn3DNote__FiPfc);
#endif

#ifdef NON_MATCHING
int ccSeOn3DLoop(int code, float* pos)
{
    int i;
    int id;
    unsigned short cdeg;
    int panpot;
    int velocity;
    SETBL* se;
    sceMSInHsMsg hsMsg;

    se = &seData[code];
    velocity = calcVel(pos, se);
    if (velocity == -1) {
        return -1;
    }
    panpot = calcPan(pos);
    cdeg = panpot;
    for (i = 0; i < 8; i++) {
        if (ccSnd->loopID[i] == -1) {
            ccSnd->loopID[i] = i;
            id = i;
            break;
        }
        if (i == 7) {
            return -1;
        }
    }
    sceMSIn_PutMsg(msinCtxPtr, se->port, ((se->ch | 0xC0) & 0xFF) | ((se->progNo & 0x7F) << 8));
    hsMsg.d[0] = 0xF9;
    hsMsg.d[1] = 1;
    hsMsg.d[2] = se->ch;
    hsMsg.d[3] = panpot >> 16;
    hsMsg.d[4] = 0;
    sceMSIn_PutHsMsg(msinCtxPtr, se->port, &hsMsg);
    if (cdeg > 0x4000 && cdeg < 0xC000) {
        hsMsg.d[0] = 0xF9;
        hsMsg.d[1] = 2;
        hsMsg.d[2] = se->ch;
        hsMsg.d[3] = 120;
        hsMsg.d[4] = 63;
        sceMSIn_PutHsMsg(msinCtxPtr, se->port, &hsMsg);
    }
    hsMsg.d[0] = 0xFD;
    hsMsg.d[1] = 0x10;
    hsMsg.d[2] = se->ch;
    hsMsg.d[3] = se->note;
    hsMsg.d[4] = id;
    hsMsg.d[5] = velocity;
    hsMsg.d[6] = 0;
    sceMSIn_PutHsMsg(msinCtxPtr, se->port, &hsMsg);
    return id;
}
#else
INCLUDE_ASM("asm/main/nonmatchings/source/sndlib", ccSeOn3DLoop__FiPf);
#endif

#ifdef NON_MATCHING
static int calcVel(float* pos, SETBL* se)
{
    float decay;
    float per;
    int velocity;
    float z;
    float y;
    float x;
    float dist;
    sceVu0FVECTOR cpos;
    if ((int)activeCamPtr <= 0) {
        return 127;
    }
    sceVu0CopyVector(cpos, activeCamPtr->pos);
    x = pos[0] - cpos[0];
    y = pos[1] - cpos[1];
    z = pos[2] - cpos[2];
    dist = sqrtf(x * x + y * y + z * z);
    decay = 5500.0f * se->decay / 256.0f - dist;
    if (decay < 0.0f) {
        decay = 0.0f;
    }
    per = decay / 10.0f;
    velocity = se->velocity * per / 100.0f;
    if (velocity <= 0) {
        return -1;
    }
    if (velocity >= 128) {
        velocity = 127;
    }
    return velocity;
}
#else
INCLUDE_ASM("asm/main/nonmatchings/source/sndlib", calcVel__FPfP5SETBL);
#endif

#ifdef NON_MATCHING
static int calcPan(float* pos)
{
    int param;
    int panpot;
    float pandeg;
    short degCam2;
    float degCam;
    unsigned short cdeg;
    float z;
    float y;
    float x;
    short deg2;
    float deg;
    sceVu0FVECTOR viewPos;
    sceVu0FVECTOR cpos;
    if ((int)activeCamPtr <= 0) {
        return 0x3F0000;
    }
    sceVu0CopyVector(cpos, activeCamPtr->pos);
    sceVu0CopyVector(viewPos, activeCamPtr->view);
    deg = atan2f(pos[1] - cpos[1], pos[0] - cpos[0]);
    if (deg == 0.0f && checkCameraType() == 1) {
        return 0x3F0000;
    }
    deg2 = RAD2DEG(deg);
    degCam = atan2f(viewPos[1] - cpos[1], viewPos[0] - cpos[0]);
    degCam2 = RAD2DEG(degCam);
    cdeg = deg2 - degCam2;
    pandeg = DEG2RAD(cdeg);
    panpot = 63.0f - 63.0f * sinf(pandeg);
    param = (panpot << 16) + cdeg;
    return param;
}
#else
INCLUDE_ASM("asm/main/nonmatchings/source/sndlib", calcPan__FPf);
#endif

void ccSeOffLoop(int code, int id)
{
    SETBL* se;
    sceMSInHsMsg hsMsg;
    se = &seData[code];
    hsMsg.d[0] = 0xFD;
    hsMsg.d[1] = 0x10;
    hsMsg.d[2] = se->ch;
    hsMsg.d[3] = se->note;
    hsMsg.d[4] = id;
    hsMsg.d[5] = 0;
    hsMsg.d[6] = 0;
    sceMSIn_PutHsMsg(msinCtxPtr, se->port, &hsMsg);
    ccSnd->loopID[id] = -1;
}

#ifdef NON_MATCHING
void ccSeOnPCStep(ccChar* pc)
{
    char note;
    int hitAttr;
    int code;
    int name;
    int type;
    int area;
    sceVu0FVECTOR pos;
    hitAttr = pc->hitAttribute;
    sceVu0CopyVector(pos, pc->pos);
    name = pc->base->id;
    code = seHitAttr(hitAttr);
    if (code == 202) {
        ccSeOn3DNote(code, pos, 67);
        return;
    }
    switch (name) {
    case 0:
        note = 60;
        break;
    case 1:
        note = 62;
        break;
    case 3:
    case 8:
    case 2:
        note = 58;
        break;
    case 6:
        note = 64;
        break;
    case 10:
        note = 61;
        break;
    case 15:
        note = 63;
        break;
    default:
        note = 61;
        break;
    }
    ccSeOn3DNote(code, pos, note);
}
#else
INCLUDE_ASM("asm/main/nonmatchings/source/sndlib", ccSeOnPCStep__FP6ccChar);
#endif

#ifdef NON_MATCHING
static int seHitAttr(int hitAttr)
{
    int code;

    code = hitAttr & 0xF0F0F0;
    switch (code) {
    case 0xC000:
        return 0x15;
    case 0x606060:
        return 0x16;
    case 0x505050:
        return 0x17;
    case 0x404040:
        return 0x17;
    case 0xE0E0E0:
        return 0x1C;
    case 0xD0D0D0:
        return 0x16;
    case 0xC0C0C0:
        return 0x1C;
    case 0x70C0E0:
        return 0x19;
    case 0x60B0D0:
        return 0x1A;
    case 0x5030:
    case 0x6040:
    case 0x4080:
        return 0x18;
    case 0x3060:
        return 0x18;
    case 0x2040:
        return 0x18;
    case 0x90B0C0:
        return 0x1B;
    case 0x20F0:
        return 0x18;
    case 0x405060:
        return 0x18;
    case 0x304050:
        return 0x18;
    case 0xC0D000:
        return 0x37;
    case 0xB06010:
        return 0x31;
    case 0x8080F0:
        return 0x32;
    default:
        return 0xCA;
    }
}
#else
INCLUDE_ASM("asm/main/nonmatchings/source/sndlib", seHitAttr__Fi);
#endif

#ifdef NON_MATCHING
void ccSeSetParamSPC(unsigned int param, ccChar* ch)
{
    sceVu0FVECTOR pos;
    SE_NT* setbl;
    ccCharBaseParam* bp = ch->base;
    sceVu0CopyVector(pos, ch->pos);
    setbl = spcSeTbl[bp->id];
    if (setbl && setbl[param].code >= 0) {
        if (param == 0) {
            ccSeOnPCStep(ch);
        }
        else if (setbl[param].note) {
            ccSeOn3DNote(setbl[param].code, pos, setbl[param].note);
        }
        else {
            ccSeOn3D(setbl[param].code, pos);
        }
    }
}
#else
INCLUDE_ASM("asm/main/nonmatchings/source/sndlib", ccSeSetParamSPC__FUiP6ccChar);
#endif

#ifdef NON_MATCHING
void ccSeSetParamPC(unsigned int param, ccChar* ch, int ccstype)
{
    char note;
    int code;
    int hitAttr;
    sceVu0FVECTOR pos;
    ccCharBaseParam* bp = ch->base;
    if (param == 0) {
        hitAttr = ch->hitAttribute;
        sceVu0CopyVector(pos, ch->pos);
        code = seHitAttr(hitAttr);
        if (code == 202) {
            ccSeOn3DNote(code, pos, 67);
            return;
        }
        switch (ccstype) {
        case 0:
            note = 60;
            break;
        case 1:
            note = 65;
            break;
        case 2:
            note = 58;
            break;
        default:
            note = 61;
            break;
        }
        ccSeOn3DNote(code, pos, note);
    }
}
#else
INCLUDE_ASM("asm/main/nonmatchings/source/sndlib", ccSeSetParamPC__FUiP6ccChari);
#endif

#ifdef NON_MATCHING
void ccSeSetParamEnemy(unsigned int param, ccChar* ch, int category)
{
    sceVu0FVECTOR pos;
    SE_NT* setbl;
    ccCharBaseParam* bp = ch->base;
    sceVu0CopyVector(pos, ch->pos);
    setbl = enemySeTbl[category];
    if (setbl && setbl[param].code >= 0) {
        if (setbl[param].note) {
            ccSeOn3DNote(setbl[param].code, pos, setbl[param].note);
        }
        else {
            ccSeOn3D(setbl[param].code, pos);
        }
    }
}
#else
INCLUDE_ASM("asm/main/nonmatchings/source/sndlib", ccSeSetParamEnemy__FUiP6ccChari);
#endif

#ifdef NON_MATCHING
void ccSeSetParamInu(unsigned int param, ccChar* ch)
{
    sceVu0FVECTOR pos;
    SE_NT* setbl;
    ccCharBaseParam* bp = ch->base;
    sceVu0CopyVector(pos, ch->pos);
    setbl = inuSeData;
    if (setbl[param].code >= 0) {
        if (param < 2) {
            ccSeSetParamPC(0, ch, 0);
        }
        else if (setbl[param].note) {
            ccSeOn3DNote(setbl[param].code, pos, setbl[param].note);
        }
        else {
            ccSeOn3D(setbl[param].code, pos);
        }
    }
}
#else
INCLUDE_ASM("asm/main/nonmatchings/source/sndlib", ccSeSetParamInu__FUiP6ccChar);
#endif

#ifdef NON_MATCHING
void ccPortVolSet(int port, unsigned short vol)
{
    int volume;
    int portParam;
    switch (port) {
    case 0:
        vol = ccSnd->seVol;
        break;
    case 3:
    case 2:
    case 1:
        vol = (vol * ccSnd->bgmVol) >> 8;
        break;
    }
    hdSynPortVol[port] = vol;
    volume = vol;
    portParam = port + 0xB0;
    ccSndCmd(portParam, volume);
}
#else
INCLUDE_ASM("asm/main/nonmatchings/source/sndlib", ccPortVolSet__FiUs);
#endif

void ccAllSoundOff()
{
    if (ccSnd->stageParam != 2) {
        ccSnd->fade[0].fadeSw = 0;
        ccSnd->fade[1].fadeSw = 0;
        ccSnd->soundOffFlag = 1;
        ccEvVoiceStop();
    }
}

#ifdef NON_MATCHING
void ccSoundFadeOut()
{
    ccSqFade(0, 0, 8, 3);
    ccSqFade(1, 0, 8, 3);
    ccSqFade(2, 0, 8, 3);
}
#else
INCLUDE_ASM("asm/main/nonmatchings/source/sndlib", ccSoundFadeOut__Fv);
#endif

#ifdef NON_MATCHING
void ccSndBgmCtrl()
{
    switch (ccSnd->sqLoadParam) {
    case 2:
        switch (worldman->GetTownType()) {
        case 4:
            break;
        case 0:
            ccSnd->stageParam = 1;
            ccSnd->waterFlag = 0;
            if (saveData->crisis == 1) {
                ccSqPlay(2);
            }
            break;
        case 2:
            if (saveData->crisis == 1) {
                ccSqPlay(2);
            }
            break;
        case 3:
        case 1:
            ccSqPlay(2);
            break;
        }
        ccSqPlay(0);
    case 6:
    case 7:
        ccSnd->sqReadyFlag = 1;
        break;
    case 4:
        if (!game->CheckSceneReplace()) {
            break;
        }
    case 3:
    case 5:
        if (ccSnd->staffRollFlag == 1) {
            ccSnd->staffRollFlag = 0;
        }
        else {
            switch (ccSnd->playtype) {
            case 3:
                break;
            case 0:
                ccSqPlay(0);
                break;
            case 1:
                ccSqPlay(0);
                ccSqPlay(2);
                break;
            case 2:
                ccSqPlay(2);
                break;
            }
        }
        ccSnd->sqReadyFlag = 1;
        break;
    case 1:
        if (ccSnd->staffRollFlag == 1) {
            ccSnd->staffRollFlag = 0;
        }
        else {
            if (saveData->dtBgm != 27 && saveData->dtBgm != 7) {
                ccSqPlay(0);
            }
            else {
                ccSqPlay(1);
            }
        }
        ccSnd->sqReadyFlag = 1;
        break;
    default:
        ccSqPlay(0);
        ccSnd->sqReadyFlag = 1;
        break;
    }
}
#else
INCLUDE_ASM("asm/main/nonmatchings/source/sndlib", ccSndBgmCtrl__Fv);
#endif

#ifdef NON_MATCHING
void waterTest()
{
    ROOTTOWN01* rt;
    int areaFlag = 0;
    float xpos;
    float decay;
    float per;
    int id;
    int i;
    unsigned short vol;
    int velocity;
    float dist;
    sceVu0FVECTOR pos2;
    sceVu0FVECTOR pos1;
    SETBL* se;
    sceMSInHsMsg hsMsg;
    rt = (ROOTTOWN01*)worldman->roottown;
    if (rt && worldman->GetTownType() == 0 && (int)activeCamPtr > 0) {
        pos1[0] = 0.0f;
        pos1[1] = 0.0f;
        pos1[2] = 0.0f;
        pos1[2] = 1.0f;
        sceVu0CopyVector(pos2, activeCamPtr->pos);
        xpos = pos2[0];
        pos2[0] = 0.0f;
        pos2[2] = 0.0f;
        se = &seData[42];
        decay = 3000.0f * se->decay / 256.0f;
        dist = ccGetDist(pos1, pos2);
        if (dist < 1700.0f) {
            dist = 0.0f;
            areaFlag = 1;
        }
        else {
            dist -= 1700.0f;
        }
        per = decay - dist;
        if (per < 0.0f) {
            per = 0.0f;
        }
        velocity = se->velocity * (per / 10.0f) / 100.0f;
        if (velocity <= 0) {
            velocity = 0;
        }
        if (velocity >= 128) {
            velocity = 127;
        }
        if (xpos < -3000.0f && areaFlag == 0 && velocity < 48) {
            velocity = 48;
        }
        if (pos2[1] < -6300.0f && xpos < 0.0f && areaFlag == 0) {
            velocity = 48;
        }
        if (velocity > se->velocity) {
            velocity = se->velocity;
        }
        if (!ccSnd->waterFlag) {
            for (i = 0; i < 8; i++) {
                if (ccSnd->loopID[i] == -1) {
                    ccSnd->loopID[i] = i;
                    id = i;
                    break;
                }
                if (i == 7) {
                    return;
                }
            }
            sceMSIn_PutMsg(msinCtxPtr, se->port, ((se->ch | 0xC0) & 0xFF) | ((se->progNo & 0x7F) << 8));
            hsMsg.d[0] = 0xFD;
            hsMsg.d[1] = 0x10;
            hsMsg.d[2] = se->ch;
            hsMsg.d[3] = se->note;
            hsMsg.d[4] = id;
            hsMsg.d[5] = 127;
            hsMsg.d[6] = 0;
            sceMSIn_PutHsMsg(msinCtxPtr, se->port, &hsMsg);
            hsMsg.d[0] = 0xFD;
            hsMsg.d[1] = 0;
            hsMsg.d[2] = se->ch;
            hsMsg.d[3] = se->note;
            hsMsg.d[4] = id;
            hsMsg.d[5] = 0;
            hsMsg.d[6] = 0;
            sceMSIn_PutHsMsg(msinCtxPtr, se->port, &hsMsg);
            ccSnd->waterFlag = 1;
            looptest = id;
        }
        else {
            se = &seData[42];
            hsMsg.d[0] = 0xFD;
            hsMsg.d[1] = 1;
            hsMsg.d[2] = se->ch;
            hsMsg.d[3] = se->note;
            hsMsg.d[4] = looptest;
            hsMsg.d[5] = 60;
            hsMsg.d[6] = 0;
            sceMSIn_PutHsMsg(msinCtxPtr, se->port, &hsMsg);
            vol = velocity;
            hsMsg.d[0] = 0xFD;
            hsMsg.d[1] = 0;
            hsMsg.d[2] = se->ch;
            hsMsg.d[3] = se->note;
            hsMsg.d[4] = looptest;
            hsMsg.d[5] = vol;
            hsMsg.d[6] = 0;
            sceMSIn_PutHsMsg(msinCtxPtr, se->port, &hsMsg);
        }
    }
}
#else
INCLUDE_ASM("asm/main/nonmatchings/source/sndlib", waterTest__Fv);
#endif

#ifdef NON_MATCHING
void tobjSeLoopStart(float*)
{
    int id;
    int i;
    SETBL* se;
    sceMSInHsMsg hsMsg;
    if (!ccSnd->tobjFlag) {
        se = &seData[44];
        for (i = 0; i < 8; i++) {
            if (ccSnd->loopID[i] == -1) {
                ccSnd->loopID[i] = i;
                id = i;
                break;
            }
            if (i == 7) {
                return;
            }
        }
        sceMSIn_PutMsg(msinCtxPtr, se->port, ((se->ch | 0xC0) & 0xFF) | ((se->progNo & 0x7F) << 8));
        hsMsg.d[0] = 0xFD;
        hsMsg.d[1] = 0x10;
        hsMsg.d[2] = se->ch;
        hsMsg.d[3] = se->note;
        hsMsg.d[4] = id;
        hsMsg.d[5] = 127;
        hsMsg.d[6] = 0;
        sceMSIn_PutHsMsg(msinCtxPtr, se->port, &hsMsg);
        hsMsg.d[0] = 0xFD;
        hsMsg.d[1] = 0;
        hsMsg.d[2] = se->ch;
        hsMsg.d[3] = se->note;
        hsMsg.d[4] = id;
        hsMsg.d[5] = 0;
        hsMsg.d[6] = 0;
        sceMSIn_PutHsMsg(msinCtxPtr, se->port, &hsMsg);
        looptest = id;
        if (id >= 0) {
            ccSnd->tobjFlag = 1;
        }
    }
}
#else
INCLUDE_ASM("asm/main/nonmatchings/source/sndlib", tobjSeLoopStart__FPf);
#endif

#ifdef NON_MATCHING
void tobjSeLoop(float* pos, float alpha)
{
    unsigned short cdeg;
    int panpot;
    SETBL* se;
    float decay;
    float per;
    int velocity;
    float z;
    float y;
    float x;
    float dist;
    sceVu0FVECTOR cpos;
    sceMSInHsMsg hsMsg;
    if (ccSnd->tobjFlag) {
        if (looptest >= 0) {
            ccSnd->tobjFlag = 1;
        }
        se = &seData[44];
        sceVu0CopyVector(cpos, activeCamPtr->pos);
        x = pos[0] - cpos[0];
        y = pos[1] - cpos[1];
        z = pos[2] - cpos[2];
        dist = sqrtf(x * x + y * y + z * z);
        decay = 15000.0f * se->decay / 256.0f - dist;
        if (decay < 0.0f) {
            decay = 0.0f;
        }
        per = decay / 10.0f;
        velocity = se->velocity * per / 100.0f;
        if (velocity <= 0) {
            velocity = 0;
        }
        if (velocity >= 128) {
            velocity = 127;
        }
        velocity = velocity * alpha;
        panpot = calcPan(pos);
        cdeg = panpot;
        hsMsg.d[0] = 0xFD;
        hsMsg.d[1] = 1;
        hsMsg.d[2] = se->ch;
        hsMsg.d[3] = se->note;
        hsMsg.d[4] = looptest;
        hsMsg.d[5] = panpot >> 16;
        hsMsg.d[6] = 0;
        sceMSIn_PutHsMsg(msinCtxPtr, se->port, &hsMsg);
        if (cdeg > 0x4000 && cdeg < 0xC000) {
            hsMsg.d[0] = 0xFD;
            hsMsg.d[1] = 2;
            hsMsg.d[2] = se->ch;
            hsMsg.d[3] = se->note;
            hsMsg.d[4] = looptest;
            hsMsg.d[5] = 120;
            hsMsg.d[6] = 63;
            sceMSIn_PutHsMsg(msinCtxPtr, se->port, &hsMsg);
        }
        hsMsg.d[0] = 0xFD;
        hsMsg.d[1] = 0;
        hsMsg.d[2] = se->ch;
        hsMsg.d[3] = se->note;
        hsMsg.d[4] = looptest;
        hsMsg.d[5] = velocity;
        hsMsg.d[6] = 0;
        sceMSIn_PutHsMsg(msinCtxPtr, se->port, &hsMsg);
    }
}
#else
INCLUDE_ASM("asm/main/nonmatchings/source/sndlib", tobjSeLoop__FPff);
#endif

#ifdef NON_MATCHING
void bgmChurch()
{
    int volume;
    int block;
    float xpos;
    float per;
    unsigned short vol;
    float dist;
    sceVu0FVECTOR pos2;
    sceVu0FVECTOR pos1;
    block = game->block;
    if (ccSnd->free[0] == 0) {
        ccSqPlayVol(0, 0);
        ccSnd->free[0] = 1;
        ccSnd->free[1] = block;
        ccSndCmd3(0x300, 0);
    }
    if (ccSnd->free[1] != block) {
        if (block == 1) {
            hdSynPortVol[2] = 256;
            volume = (hdSynPortVol[2] * ccSnd->bgmVol) >> 8;
            hdSynPortVol[2] = volume;
            ccSndCmd(0xB2, volume);
            ccSndCmd3(0x130, 0);
            sqStatus[1] = 1;
            ccSqFade(0, 0, 30, 3);
        }
        else {
            ccSndCmd3(0x130, 0);
            sqStatus[0] = 1;
            ccSqFade(1, 0, 30, 3);
        }
    }
    if (block != 1) {
        pos1[0] = 0.0f;
        pos1[1] = 3500.0f;
        pos1[2] = 0.0f;
        sceVu0CopyVector(pos2, activeCamPtr->pos);
        pos2[0] = 0.0f;
        pos2[2] = 0.0f;
        dist = 3500.0f - ccGetDist(pos1, pos2);
        if (dist < 0.0f) {
            dist = 0.0f;
        }
        per = dist / 35.0f;
        vol = (unsigned int)(2.56f * per);
        volume = (vol * ccSnd->bgmVol) >> 8;
        if (hdSynPortVol[1] != volume) {
            hdSynPortVol[1] = volume;
            ccSndCmd(0xB1, volume);
        }
    }
    ccSnd->free[1] = block;
}
#else
INCLUDE_ASM("asm/main/nonmatchings/source/sndlib", bgmChurch__Fv);
#endif

#ifdef NON_MATCHING
void bgmBreed()
{
    ccDummyPosRotChunk* dmy;
    float dist;
    sceVu0FVECTOR ppos;
    if (ccSnd->free[3] == 0) {
        dmy = (ccDummyPosRotChunk*)worldman->roottown->ccs->GetChunkAdrsF("DMY_merchant6", 0);
        sceVu0CopyVector(ccSnd->freeVec, dmy->pos);
        ccSnd->free[3] = 1;
    }
    sceVu0CopyVector(ppos, plw.pw->pos);
    dist = ccGetDist(ccSnd->freeVec, ppos);
    if (ccSnd->free[0] == 0) {
        if (dist < 1000.0f) {
            ccSqFade(0, 0, 30, 3);
            ccSqPlayVol(1, 0);
            ccSqFade(1, 256, 30, 1);
            ccSnd->free[0] = 1;
        }
    }
    else if (!(dist <= 1200.0f)) {
        ccSqFade(1, 0, 30, 3);
        ccSqPlayVol(0, 0);
        ccSqFade(0, 256, 30, 1);
        ccSnd->free[0] = 0;
    }
}
#else
INCLUDE_ASM("asm/main/nonmatchings/source/sndlib", bgmBreed__Fv);
#endif

void ccSndStreamSE(ccAnmNote* note)
{
    if (!ccSnd->moviePlayerFlag) {
        switch (note->event) {
        case 1:
        case 2:
        case 3:
            break;
        case 4:
            if (ccSnd->strsndtbl.strbgm) {
                ccSndStreamBGM(note->param);
            }
            break;
        }
    }
}

#ifdef NON_MATCHING
void ccSndStreamBGM(int)
{
    CCSND_STR_BGM* bgm = ccSnd->strsndtbl.strbgm;
    if (bgm->bgm1 < 0) {
        if (bgm->param != 5) {
            ccSnd->strsndtbl.strbgm++;
        }
        return;
    }
    switch (bgm->param) {
    case 0:
        ccSqPlay(bgm->bgm1);
        break;
    case 1:
        ccSqStop(bgm->bgm1);
        if (bgm->vol1 != -1) {
            ccPortVolSet(bgm->bgm1 + 1, bgm->vol1);
        }
        if (bgm->bgm2 != -1) {
            ccSqStop(bgm->bgm2);
        }
        break;
    case 2:
        if (bgm->bgm1 < 3) {
            ccSqPlayVol(bgm->bgm1, 0);
            ccSqFade(bgm->bgm1, bgm->vol1, bgm->fadeTime, 1);
        }
        break;
    case 3:
        ccSqFade(bgm->bgm1, bgm->vol1, bgm->fadeTime, 3);
        break;
    case 4:
        ccSqFade(bgm->bgm1, 0, bgm->fadeTime, 3);
        if (bgm->bgm2 < 3) {
            ccSqPlayVol(bgm->bgm2, 0);
            ccSqFade(bgm->bgm2, 256, bgm->fadeTime, 1);
        }
        break;
    }
    ccSnd->strsndtbl.strbgm++;
}
#else
INCLUDE_ASM("asm/main/nonmatchings/source/sndlib", ccSndStreamBGM__Fi);
#endif

#ifdef NON_MATCHING
void ccSndStreamCtrl(int code, STREAMDATA* sdata, int param)
{
    int i;
    int sflag = sdata->size;
    if (!ccSnd->moviePlayerFlag) {
        strPtr->strcode = code;
        if (param == 0) {
            if (sflag & 1) {
                switch (code) {
                case 0x3A:
                case 0x8:
                    ccSnd->stageParam = 0;
                    hdSynPortVol[2] = 256;
                    ccPortVolSet(2, hdSynPortVol[2]);
                    ccSndCmd3(0x130, 0);
                    sqStatus[1] = 1;
                    ccSqFade(0, 0, 30, 3);
                    break;
                case 0x1A:
                case 0x19:
                    ccSqFade(0, 0, 30, 1);
                    break;
                case 0x38:
                    ccSnd->battleField = 0;
                    ccSndCmd3(0x130, 0);
                    ccSqFade(0, 0, 30, 3);
                    ccSqFade(1, 256, 30, 1);
                    break;
                case 0x39:
                    ccSqFade(1, 0, 30, 3);
                    break;
                case 0x77:
                case 0x76:
                case 0x75:
                case 0x74:
                case 0x73:
                case 0x72:
                case 0x71:
                case 0x70:
                    ccSqFade(0, 128, 30, 1);
                    break;
                }
            }
        }
        else if ((sflag & 2) && game->status != 7) {
            switch (code) {
            case 0x3:
                ccSqPlayVol(0, 0);
                ccSqFade(0, 256, 30, 1);
                break;
            case 0x8:
                ccSqStop(0);
                ccSqStop(1);
                break;
            case 0xC:
                ccSqPlay(1);
                break;
            case 0xD:
                ccSnd->stageParam = 0;
                for (i = 0; i < 8; i++) {
                    if (ccSnd->loopID[i] != -1) {
                        ccSeOffLoop(42, ccSnd->loopID[i]);
                        return;
                    }
                }
                break;
            case 0x1A:
            case 0x19:
                ccSqPlayVol(0, 0);
                ccSqFade(0, 256, 30, 1);
                break;
            case 0x6B:
                if (game->field == 16) {
                    ccSqPlay(0);
                    ccSqPlay(2);
                }
                break;
            case 0x77:
            case 0x76:
            case 0x75:
            case 0x74:
            case 0x73:
            case 0x72:
            case 0x71:
            case 0x70:
                ccSqFade(0, 256, 30, 1);
                break;
            }
        }
    }
}
#else
INCLUDE_ASM("asm/main/nonmatchings/source/sndlib", ccSndStreamCtrl__FiP10STREAMDATAi);
#endif

#ifdef NON_MATCHING
void ccSndEvRequest(int cmd, int param1, int param2, int param3)
{
    switch (cmd) {
    case 0:
        ccSqPlay(param1);
        break;
    case 2:
        ccSqFade(param1, param2, param3, 3);
        break;
    case 4:
        if (param2 == -1) {
            ccSeOn(param1);
        }
        else {
            ccSeOnNote(param1, param2);
        }
        break;
    case 7:
        ccEvVoiceStop();
        break;
    case 8:
        ccPortVolSet(param1, param2);
        break;
    case 10:
        ccSnd->staffRollFlag = 1;
        break;
    }
}
#else
INCLUDE_ASM("asm/main/nonmatchings/source/sndlib", ccSndEvRequest__Fiiii);
#endif

INCLUDE_RODATA("asm/main/nonmatchings/source/sndlib", lit2802);
INCLUDE_RODATA("asm/main/nonmatchings/source/sndlib", lit2803);
INCLUDE_RODATA("asm/main/nonmatchings/source/sndlib", lit2804);
INCLUDE_RODATA("asm/main/nonmatchings/source/sndlib", lit2805);
INCLUDE_RODATA("asm/main/nonmatchings/source/sndlib", lit2806);
INCLUDE_RODATA("asm/main/nonmatchings/source/sndlib", lit2807);
INCLUDE_RODATA("asm/main/nonmatchings/source/sndlib", lit2808);
INCLUDE_RODATA("asm/main/nonmatchings/source/sndlib", lit2809);
INCLUDE_RODATA("asm/main/nonmatchings/source/sndlib", lit2810);
INCLUDE_RODATA("asm/main/nonmatchings/source/sndlib", lit2811_34D4D0);
INCLUDE_RODATA("asm/main/nonmatchings/source/sndlib", lit2812);
INCLUDE_RODATA("asm/main/nonmatchings/source/sndlib", lit2813);
INCLUDE_RODATA("asm/main/nonmatchings/source/sndlib", lit2814);
INCLUDE_RODATA("asm/main/nonmatchings/source/sndlib", lit2815);
INCLUDE_RODATA("asm/main/nonmatchings/source/sndlib", lit2816);
INCLUDE_RODATA("asm/main/nonmatchings/source/sndlib", lit2817);
INCLUDE_RODATA("asm/main/nonmatchings/source/sndlib", lit2818);
INCLUDE_RODATA("asm/main/nonmatchings/source/sndlib", lit2819);
INCLUDE_RODATA("asm/main/nonmatchings/source/sndlib", lit2820);
INCLUDE_RODATA("asm/main/nonmatchings/source/sndlib", lit2821);
INCLUDE_RODATA("asm/main/nonmatchings/source/sndlib", lit2822);
INCLUDE_RODATA("asm/main/nonmatchings/source/sndlib", lit2823);
INCLUDE_RODATA("asm/main/nonmatchings/source/sndlib", lit2824);
INCLUDE_RODATA("asm/main/nonmatchings/source/sndlib", lit2825);
INCLUDE_RODATA("asm/main/nonmatchings/source/sndlib", lit2826);
INCLUDE_RODATA("asm/main/nonmatchings/source/sndlib", lit2827);
INCLUDE_RODATA("asm/main/nonmatchings/source/sndlib", lit2828);
INCLUDE_RODATA("asm/main/nonmatchings/source/sndlib", lit2829);
INCLUDE_RODATA("asm/main/nonmatchings/source/sndlib", lit2830);
INCLUDE_RODATA("asm/main/nonmatchings/source/sndlib", lit2831);
INCLUDE_RODATA("asm/main/nonmatchings/source/sndlib", lit2832);
INCLUDE_RODATA("asm/main/nonmatchings/source/sndlib", lit2833);
INCLUDE_RODATA("asm/main/nonmatchings/source/sndlib", lit2834);
INCLUDE_RODATA("asm/main/nonmatchings/source/sndlib", lit2835);
INCLUDE_RODATA("asm/main/nonmatchings/source/sndlib", lit2836);
INCLUDE_RODATA("asm/main/nonmatchings/source/sndlib", lit2837);

#ifdef NON_MATCHING
int ccWordsPlay(int code, ccChar* cp)
{
    ccCharBaseParam* bp;
    if (eventMng->puppetShow) {
        return -1;
    }
    bp = cp->base;
    if (!(bp->type & 5)) {
        return -1;
    }
    if (code >= 304) {
        return -1;
    }
    ccSnd->selWordsBuf[ccSnd->skillVoiceNum].charType = bp->id;
    ccSnd->selWordsBuf[ccSnd->skillVoiceNum].skillID = code;
    ccSnd->skillVoiceNum++;
    if (ccSnd->skillVoiceNum >= 4) {
        ccSnd->skillVoiceNum = 3;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/main/nonmatchings/source/sndlib", ccWordsPlay__FiP6ccChar);
#endif

#ifdef NON_MATCHING
void skillVoicePlay()
{
    unsigned char skillType;
    int skillNum;
    VOICE_DATA* vdata;
    int selNum;
    char* openfile;
    int i;
    int playFlag = 0;
    short charType;
    short skillID;
    if (ccSnd->skillVoiceNum) {
        for (i = 0; i < 4; i++) {
            if (ccSnd->selWordsBuf[i].charType != -1) {
                playFlag = 1;
                selNum = i;
                break;
            }
        }
        if (playFlag) {
            charType = ccSnd->selWordsBuf[selNum].charType;
            skillID = ccSnd->selWordsBuf[selNum].skillID;
            if (saveData->voice == 0) {
                openfile = spcVoiceData[charType];
            }
            else {
                openfile = spcVoiceDataE[charType];
            }
            if (openfile) {
                strcpy(vBank.fName, openfile);
                if (saveData->voice == 0) {
                    vdata = voiceData[charType];
                }
                else {
                    vdata = voiceDataE[charType];
                }
                skillType = !(ccGetSkillParam(skillID)->type & 1);
                switch (charType) {
                case 0:
                case 7:
                case 11:
                    if (skillType == 0) {
                        skillNum = skillID - 6;
                    }
                    else {
                        skillNum = skillID - 123;
                    }
                    break;
                case 1:
                case 2:
                case 3:
                case 6:
                case 12:
                    if (skillType == 0) {
                        skillNum = skillID - 33;
                    }
                    else {
                        skillNum = skillID - 123;
                    }
                    break;
                case 5:
                case 13:
                    if (skillType == 0) {
                        skillNum = skillID - 123;
                    }
                    else {
                        skillNum = skillID - 123;
                    }
                    break;
                case 8:
                case 14:
                    if (skillType == 0) {
                        skillNum = skillID - 96;
                    }
                    else {
                        skillNum = skillID - 123;
                    }
                    break;
                case 4:
                case 15:
                    if (skillType == 0) {
                        skillNum = skillID - 60;
                    }
                    else {
                        skillNum = skillID - 114;
                    }
                    break;
                case 9:
                case 10:
                case 16:
                case 17:
                    if (skillType == 0) {
                        skillNum = 0;
                    }
                    else {
                        skillNum = skillID - 150;
                    }
                    break;
                default:
                    skillNum = skillID - 6;
                    break;
                }
                vdata = &vdata[skillNum];
                if (vdata->ofs != -1) {
                    vBank.ofs = vdata->ofs;
                    vBank.siz = vdata->siz;
                    vBank.vol = 0x6FFF6FFF;
                    sewordCmd(0x80E0, (int)&vBank);
                    for (i = 0; i < 4; i++) {
                        ccSnd->selWordsBuf[i].charType = -1;
                        ccSnd->selWordsBuf[i].skillID = -1;
                    }
                    ccSnd->skillVoiceNum = 0;
                }
            }
        }
    }
}
#else
INCLUDE_ASM("asm/main/nonmatchings/source/sndlib", skillVoicePlay__Fv);
#endif

void ccBgmPlay(int code)
{
    if (ccSnd->bgmWavFlag != 1) {
        ccSnd->wavCode = code;
        ccSnd->bgmWavFlag = 1;
        bgmWavCmd = 0x8020;
    }
}

void ccBgmStop()
{
    if (ccSnd->bgmWavFlag != 1) {
        ccSnd->bgmWavFlag = 1;
        bgmWavCmd = 0x120;
    }
}

#ifdef NON_MATCHING
void wavPlay()
{
    switch (bgmWavCmd) {
    case 0x8020:
        vBank.ofs = bgmWavTbl[ccSnd->wavCode].ofs;
        vBank.siz = bgmWavTbl[ccSnd->wavCode].siz;
        vBank.mode = bgmParam[ccSnd->wavCode][0];
        vBank.vol = ((((bgmParam[ccSnd->wavCode][1] >> 16) * ccSnd->bgmVol) >> 8) << 16) + (((bgmParam[ccSnd->wavCode][1] & 0x7FFF) * ccSnd->bgmVol) >> 8);
        strcpy(vBank.fName, "cdrom0:\\VOICE\\");
        strcat(vBank.fName, "BGM.BIN");
        sewordCmd(0x80F0, (int)&vBank);
        break;
    case 0x120:
        sewordCmd(0x120, 0);
        break;
    }
    ccSnd->bgmWavFlag = 0;
}
#else
INCLUDE_ASM("asm/main/nonmatchings/source/sndlib", wavPlay__Fv);
#endif

INCLUDE_RODATA("asm/main/nonmatchings/source/sndlib", lit3099);
INCLUDE_RODATA("asm/main/nonmatchings/source/sndlib", lit3100);
INCLUDE_RODATA("asm/main/nonmatchings/source/sndlib", lit3101);
INCLUDE_RODATA("asm/main/nonmatchings/source/sndlib", lit3102);
INCLUDE_RODATA("asm/main/nonmatchings/source/sndlib", lit3103);
INCLUDE_RODATA("asm/main/nonmatchings/source/sndlib", lit3104);
INCLUDE_RODATA("asm/main/nonmatchings/source/sndlib", lit3105);
INCLUDE_RODATA("asm/main/nonmatchings/source/sndlib", lit3106);
INCLUDE_RODATA("asm/main/nonmatchings/source/sndlib", lit3107);
INCLUDE_RODATA("asm/main/nonmatchings/source/sndlib", lit3108);
INCLUDE_RODATA("asm/main/nonmatchings/source/sndlib", lit3109);
INCLUDE_RODATA("asm/main/nonmatchings/source/sndlib", lit3110);
INCLUDE_RODATA("asm/main/nonmatchings/source/sndlib", lit3111);
INCLUDE_RODATA("asm/main/nonmatchings/source/sndlib", lit3112);
INCLUDE_RODATA("asm/main/nonmatchings/source/sndlib", lit3113);
INCLUDE_RODATA("asm/main/nonmatchings/source/sndlib", lit3114);
INCLUDE_RODATA("asm/main/nonmatchings/source/sndlib", lit3115);
INCLUDE_RODATA("asm/main/nonmatchings/source/sndlib", lit3116);
INCLUDE_RODATA("asm/main/nonmatchings/source/sndlib", lit3117);
INCLUDE_RODATA("asm/main/nonmatchings/source/sndlib", lit3118);
INCLUDE_RODATA("asm/main/nonmatchings/source/sndlib", lit3119);
INCLUDE_RODATA("asm/main/nonmatchings/source/sndlib", lit3120);
INCLUDE_RODATA("asm/main/nonmatchings/source/sndlib", lit3121);
INCLUDE_RODATA("asm/main/nonmatchings/source/sndlib", lit3122);
INCLUDE_RODATA("asm/main/nonmatchings/source/sndlib", lit3123_34DB90);
INCLUDE_RODATA("asm/main/nonmatchings/source/sndlib", lit3124);
INCLUDE_RODATA("asm/main/nonmatchings/source/sndlib", lit3125);
INCLUDE_RODATA("asm/main/nonmatchings/source/sndlib", lit3126);
INCLUDE_RODATA("asm/main/nonmatchings/source/sndlib", lit3127);
INCLUDE_RODATA("asm/main/nonmatchings/source/sndlib", lit3128);
INCLUDE_RODATA("asm/main/nonmatchings/source/sndlib", lit3129);
INCLUDE_RODATA("asm/main/nonmatchings/source/sndlib", lit3130);
INCLUDE_RODATA("asm/main/nonmatchings/source/sndlib", lit3131);
INCLUDE_RODATA("asm/main/nonmatchings/source/sndlib", lit3132);
INCLUDE_RODATA("asm/main/nonmatchings/source/sndlib", lit3133);
INCLUDE_RODATA("asm/main/nonmatchings/source/sndlib", lit3134);
INCLUDE_RODATA("asm/main/nonmatchings/source/sndlib", lit3135);
INCLUDE_RODATA("asm/main/nonmatchings/source/sndlib", lit3136);
INCLUDE_RODATA("asm/main/nonmatchings/source/sndlib", lit3137);
INCLUDE_RODATA("asm/main/nonmatchings/source/sndlib", lit3138);

#ifdef NON_MATCHING
void ccEvVoiceRequest(int evNum, int mesNum)
{
    int volNum;
    if (evNum < -1) {
        ccVoiceRequest(evNum, mesNum);
        return;
    }
    volNum = evNum / 100 + 1;
    switch (volNum) {
    case 1:
        if (evNum < 50) {
            if (saveData->parodyFlag == 0) {
                if (saveData->voice == 0) {
                    vdRequest = evVoiceDataVol1M[evNum];
                }
                else {
                    vdRequest = evVoiceDataVol1ME[evNum];
                }
                voiceFile = 6;
            }
            else {
                return;
            }
        }
        else {
            if (saveData->voice == 0) {
                vdRequest = evVoiceDataVol1S[evNum - 50];
            }
            else {
                vdRequest = evVoiceDataVol1SE[evNum - 50];
            }
            voiceFile = 7;
        }
        break;
    case 2:
        if (evNum < 150) {
            if (saveData->parodyFlag == 0) {
                vdRequest = evVoiceDataVol2M[evNum - 100];
                voiceFile = 9;
            }
            else {
                vdRequest = evVoiceDataVol2P[evNum - 100];
                voiceFile = 11;
            }
        }
        else {
            vdRequest = evVoiceDataVol2S[evNum - 150];
            voiceFile = 10;
        }
        break;
    case 3:
        if (evNum < 250) {
            if (saveData->parodyFlag == 0) {
                vdRequest = evVoiceDataVol3M[evNum - 200];
                voiceFile = 12;
            }
            else {
                vdRequest = evVoiceDataVol3P[evNum - 200];
                voiceFile = 14;
            }
        }
        else {
            vdRequest = evVoiceDataVol3S[evNum - 250];
            voiceFile = 13;
        }
        break;
    case 4:
        if (evNum < 350) {
            if (saveData->parodyFlag == 0) {
                vdRequest = evVoiceDataVol4M[evNum - 300];
                voiceFile = 15;
            }
            else {
                vdRequest = evVoiceDataVol4P[evNum - 300];
                voiceFile = 17;
            }
        }
        else {
            vdRequest = evVoiceDataVol4S[evNum - 350];
            voiceFile = 16;
        }
        break;
    default:
        return;
    }
    if (vdRequest) {
        vdRequest = &vdRequest[mesNum];
        if (vdRequest->ofs != -1) {
            ccMesVoicePlay();
        }
    }
}
#else
INCLUDE_ASM("asm/main/nonmatchings/source/sndlib", ccEvVoiceRequest__Fii);
#endif

#ifdef NON_MATCHING
void ccMesVoicePlay()
{
    int i;
    ccSnd->evVoiceFlag = 1;
    for (i = 0; i < 2; i++) {
        if (ccSnd->voiceCmdBuf[i] == -1) {
            ccSnd->voiceCmdBuf[i] = 0x80E0;
            return;
        }
    }
}
#else
INCLUDE_ASM("asm/main/nonmatchings/source/sndlib", ccMesVoicePlay__Fv);
#endif

#ifdef NON_MATCHING
void evVoicePlay()
{
    int i;
    if (ccSnd->evVoiceFlag) {
        for (i = 0; i < 2; i++) {
            switch (ccSnd->voiceCmdBuf[i]) {
            case -1:
                break;
            case 0x80E0:
                vBank.ofs = vdRequest->ofs;
                vBank.siz = vdRequest->siz;
                vBank.mode = 0;
                vBank.vol = 0x6FFF6FFF;
                if (saveData->voice == 0) {
                    strcpy(vBank.fName, evVoiceFile[voiceFile]);
                }
                else {
                    strcpy(vBank.fName, evVoiceFileE[voiceFile]);
                }
                sewordCmd(0x80E0, (int)&vBank);
                ccSnd->evVoiceFlag = 0;
                ccSnd->voiceCmdBuf[i] = -1;
                break;
            case 0x120:
                sewordCmd(0x120, 0);
                ccSnd->evVoiceFlag = 0;
                ccSnd->voiceCmdBuf[i] = -1;
                break;
            }
        }
    }
}
#else
INCLUDE_ASM("asm/main/nonmatchings/source/sndlib", evVoicePlay__Fv);
#endif

#ifdef NON_MATCHING
void ccEvVoiceStop()
{
    int i;
    ccSnd->evVoiceFlag = 1;
    for (i = 0; i < 2; i++) {
        if (ccSnd->voiceCmdBuf[i] == -1) {
            ccSnd->voiceCmdBuf[i] = 0x120;
            return;
        }
    }
}
#else
INCLUDE_ASM("asm/main/nonmatchings/source/sndlib", ccEvVoiceStop__Fv);
#endif

#ifdef NON_MATCHING
void ccVoiceRequest(int id, int mesNum)
{
    switch (id) {
    case -2:
        if (saveData->voice == 0) {
            vdRequest = &chibigusoTbl[mesNum];
        }
        else {
            vdRequest = &chibigusoTblE[mesNum];
        }
        if (vdRequest && vdRequest->ofs != -1) {
            voiceFile = 0;
            ccMesVoicePlay();
        }
        break;
    case -3:
        if (saveData->voice == 0) {
            vdRequest = &gusoponTbl[mesNum];
        }
        else {
            vdRequest = &gusoponTblE[mesNum];
        }
        if (vdRequest && vdRequest->ofs != -1) {
            voiceFile = 0;
            ccMesVoicePlay();
        }
        break;
    case -4:
        if (saveData->voice == 0) {
            vdRequest = &kizokuTbl[mesNum];
        }
        else {
            vdRequest = &kizokuTblE[mesNum];
        }
        if (vdRequest && vdRequest->ofs != -1) {
            voiceFile = 0;
            ccMesVoicePlay();
        }
        break;
    case -5:
        if (saveData->voice == 0) {
            vdRequest = &ironTbl[mesNum];
        }
        else {
            vdRequest = &ironTblE[mesNum];
        }
        if (vdRequest && vdRequest->ofs != -1) {
            voiceFile = 0;
            ccMesVoicePlay();
        }
        break;
    case -6:
        if (saveData->voice == 0) {
            vdRequest = &poisonTbl[mesNum];
        }
        else {
            vdRequest = &poisonTblE[mesNum];
        }
        if (vdRequest && vdRequest->ofs != -1) {
            voiceFile = 0;
            ccMesVoicePlay();
        }
        break;
    case -7:
        if (saveData->voice == 0) {
            vdRequest = &boneTbl[mesNum];
        }
        else {
            vdRequest = &boneTblE[mesNum];
        }
        if (vdRequest && vdRequest->ofs != -1) {
            voiceFile = 0;
            ccMesVoicePlay();
        }
        break;
    case -8:
        if (saveData->voice == 0) {
            vdRequest = &suneTbl[mesNum];
        }
        else {
            vdRequest = &suneTblE[mesNum];
        }
        if (vdRequest && vdRequest->ofs != -1) {
            voiceFile = 0;
            ccMesVoicePlay();
        }
        break;
    case -9:
        if (saveData->voice == 0) {
            vdRequest = &aquaTbl[mesNum];
        }
        else {
            vdRequest = &aquaTblE[mesNum];
        }
        if (vdRequest && vdRequest->ofs != -1) {
            voiceFile = 0;
            ccMesVoicePlay();
        }
        break;
    case -10:
        if (saveData->voice == 0) {
            vdRequest = &milkTbl[mesNum];
        }
        else {
            vdRequest = &milkTblE[mesNum];
        }
        if (vdRequest && vdRequest->ofs != -1) {
            voiceFile = 0;
            ccMesVoicePlay();
        }
        break;
    case -11:
        if (saveData->voice == 0) {
            vdRequest = &rockerTbl[mesNum];
        }
        else {
            vdRequest = &rockerTblE[mesNum];
        }
        if (vdRequest && vdRequest->ofs != -1) {
            voiceFile = 0;
            ccMesVoicePlay();
        }
        break;
    case -12:
        if (saveData->voice == 0) {
            vdRequest = &woodTbl[mesNum];
        }
        else {
            vdRequest = &woodTblE[mesNum];
        }
        if (vdRequest && vdRequest->ofs != -1) {
            voiceFile = 0;
            ccMesVoicePlay();
        }
        break;
    case -13:
        if (saveData->voice == 0) {
            vdRequest = &inu0VoiceTbl[mesNum];
        }
        else {
            vdRequest = &inu0VoiceTblE[mesNum];
        }
        if (vdRequest && vdRequest->ofs != -1) {
            voiceFile = 5;
            ccMesVoicePlay();
        }
        break;
    case -14:
        if (saveData->voice == 0) {
            vdRequest = &inu1VoiceTbl[mesNum];
        }
        else {
            vdRequest = &inu1VoiceTblE[mesNum];
        }
        if (vdRequest && vdRequest->ofs != -1) {
            voiceFile = 5;
            ccMesVoicePlay();
        }
        break;
    case -15:
        if (saveData->voice == 0) {
            vdRequest = &inu2VoiceTbl[mesNum];
        }
        else {
            vdRequest = &inu2VoiceTblE[mesNum];
        }
        if (vdRequest && vdRequest->ofs != -1) {
            voiceFile = 5;
            ccMesVoicePlay();
        }
        break;
    case -16:
        if (saveData->voice == 0) {
            vdRequest = &inu3VoiceTbl[mesNum];
        }
        else {
            vdRequest = &inu3VoiceTblE[mesNum];
        }
        if (vdRequest && vdRequest->ofs != -1) {
            voiceFile = 5;
            ccMesVoicePlay();
        }
        break;
    case -20:
        if (saveData->voice == 0) {
            vdRequest = &fountainVoiceTbl[mesNum];
        }
        else {
            vdRequest = &fountainVoiceTblE[mesNum];
        }
        if (vdRequest && vdRequest->ofs != -1) {
            voiceFile = 1;
            ccMesVoicePlay();
        }
        break;
    case -30:
        if (saveData->voice == 0) {
            vdRequest = &partyInOutVoiceTbl[mesNum];
        }
        else {
            vdRequest = &partyInOutVoiceTblE[mesNum];
        }
        if (vdRequest && vdRequest->ofs != -1) {
            voiceFile = 2;
            ccMesVoicePlay();
        }
        break;
    case -31:
        if (saveData->voice == 0) {
            vdRequest = &spcTalkVoiceTbl[mesNum];
        }
        else {
            vdRequest = &spcTalkVoiceTblE[mesNum];
        }
        if (vdRequest && vdRequest->ofs != -1) {
            voiceFile = 3;
            ccMesVoicePlay();
        }
        break;
    case -32:
        if (saveData->voice == 0) {
            vdRequest = &presentVoiceTbl[mesNum];
        }
        else {
            vdRequest = &presentVoiceTblE[mesNum];
        }
        if (vdRequest && vdRequest->ofs != -1) {
            voiceFile = 4;
            ccMesVoicePlay();
        }
        break;
    case -40:
        if (saveData->voice == 0) {
            vdRequest = &fidhellVoiceTbl[mesNum];
        }
        else {
            vdRequest = &fidhellVoiceTblE[mesNum];
        }
        if (vdRequest && vdRequest->ofs != -1) {
            voiceFile = 0x13;
            ccMesVoicePlay();
        }
        break;
    }
}
#else
INCLUDE_ASM("asm/main/nonmatchings/source/sndlib", ccVoiceRequest__Fii);
#endif

#ifdef NON_MATCHING
int ccCheckVoiceGrp(int grp)
{
    switch (grp) {
    case 0x9A:
    case 0x9B:
        return -2;
    case 0x9C:
    case 0x9D:
        return -3;
    case 0x91:
        return -4;
    case 0x92:
        return -5;
    case 0x93:
        return -6;
    case 0x94:
        return -7;
    case 0x95:
        return -8;
    case 0x96:
        return -9;
    case 0x97:
        return -0xA;
    case 0x98:
        return -0xB;
    case 0x99:
        return -0xC;
    case 0x8D:
        return -0xD;
    case 0x8E:
        return -0xE;
    case 0x8F:
        return -0xF;
    case 0x90:
        return -0x10;
    default:
        return -1;
    }
}
#else
INCLUDE_ASM("asm/main/nonmatchings/source/sndlib", ccCheckVoiceGrp__Fi);
#endif

#ifdef NON_MATCHING
void ccVoicePgFood(int id)
{
    if (game->inBattle == 0) {
        if (saveData->voice == 0) {
            vdRequest = &voiceFoodTbl[id];
        }
        else {
            vdRequest = &voiceFoodTblE[id];
        }
        if (vdRequest && vdRequest->ofs != -1) {
            voiceFile = 18;
            ccMesVoicePlay();
        }
    }
}
#else
INCLUDE_ASM("asm/main/nonmatchings/source/sndlib", ccVoicePgFood__Fi);
#endif

#ifdef NON_MATCHING
void ccPgBgmInit()
{
    ccEvVoiceStop();
    ccSqFade(0, 0, 8, 3);
    ccSqFade(1, 0, 8, 3);
}
#else
INCLUDE_ASM("asm/main/nonmatchings/source/sndlib", ccPgBgmInit__Fv);
#endif

#ifdef NON_MATCHING
void ccPgBgmEnd(int f)
{
    ccBgmStop();
    if (f == 0) {
        if (ccSnd->playtype != 3 && ccSnd->playtype != 2) {
            switch (ccSnd->playtype) {
            case 0:
                ccSqPlayVol(0, 0);
                ccSqFade(0, 256, 10, 1);
                break;
            case 1:
                ccSqPlayVol(0, 0);
                ccSqFade(0, 256, 10, 1);
                break;
            }
        }
    }
    ccSnd->bgmChangeFlag = 0;
}
#else
INCLUDE_ASM("asm/main/nonmatchings/source/sndlib", ccPgBgmEnd__Fi);
#endif

#ifdef NON_MATCHING
void ccSndGameOver()
{
    ccSnd->gameInterrupt();
    ccSqFade(0, 0, 20, 3);
    ccSqFade(1, 0, 20, 3);
    ccSqFade(2, 0, 20, 3);
}
#else
INCLUDE_ASM("asm/main/nonmatchings/source/sndlib", ccSndGameOver__Fv);
#endif

#ifdef NON_MATCHING
void ccSndGateHack(int f)
{
    switch (f) {
    case 0:
        ccSnd->gateHackFlag = 1;
        ccSqFade(0, 0, 20, 3);
        ccSqFade(2, 0, 20, 3);
        break;
    case 1:
        ccSnd->gateHackFlag = 2;
        break;
    case 2:
        ccSnd->gateHackFlag = 0;
        break;
    }
}
#else
INCLUDE_ASM("asm/main/nonmatchings/source/sndlib", ccSndGateHack__Fi);
#endif

#ifdef NON_MATCHING
void ccSndGateHackCtrl()
{
    switch (ccSnd->gateHackFlag) {
    case 1:
        ccSnd->ccSceneFade();
        break;
    case 2:
        ccSqPlayVol(0, 0);
        ccSqFade(0, 256, 20, 1);
        ccSqPlayVol(2, 0);
        ccSqFade(2, 256, 20, 1);
        ccSnd->gateHackFlag++;
        break;
    case 3:
        ccSnd->ccSceneFade();
        break;
    case 0:
        break;
    }
}
#else
INCLUDE_ASM("asm/main/nonmatchings/source/sndlib", ccSndGateHackCtrl__Fv);
#endif

#ifdef NON_MATCHING
void ccSndMoviePlayer(int sw, int bgm)
{
    if (sw == 0) {
        if (bgm != 27 && bgm != 7) {
            ccSqStop(0);
        }
        else {
            ccSqStop(1);
        }
        ccSnd->moviePlayerFlag = 1;
        return;
    }
    if (bgm != 27 && bgm != 7) {
        ccSqPlay(0);
    }
    else {
        ccSqPlay(1);
    }
    ccSnd->moviePlayerFlag = 0;
}
#else
INCLUDE_ASM("asm/main/nonmatchings/source/sndlib", ccSndMoviePlayer__Fii);
#endif
