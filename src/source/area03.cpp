// D:\usr\RpgUS\prog\source\area03.cpp
// Event area 3: one room, entered with a camera move and a line from Kite.

#include "eetypes.h"
#include "source/area.h"
#include "source/ccSaveData.h"
#include "source/event.h"
#include "source/message.h"
#include "source/mother.h"
#include "source/sobj.h"
#include "source/world_man.h"
#include "system/libcc3d.h"
#include "system/libcc3d_blt.h"
#include "system/libccs.h"
#include "system/libccs2.h"
#include "system/syslayer.h"
#include "system/system.h"

class EVENTAREA03 : public EVENTAREA {  // size 0x1cc
public:
    /* 0x1C4 */ int cnt;
    /* 0x1C8 */ int flag;

    EVENTAREA03();
    ~EVENTAREA03();
    void DrawBG();
    void DrawObj();
    void DrawObj2();
    void DrawFloor();
    void Draw();
};
typedef char check_size_EVENTAREA03[sizeof(EVENTAREA03) == 0x1cc ? 1 : -1];

class LIGHT_INFO {  // size 0x8
public:
    /* 0x00 */ int type;
    /* 0x04 */ char* lightName;
};
typedef char check_size_LIGHT_INFO[sizeof(LIGHT_INFO) == 0x8 ? 1 : -1];

extern signed short camID;
extern ccEvMsgData kiteSelfTalk[];

void changeCamera(int id);
void cameraSetView(float* view, int id);
void cameraSetPos(float* pos, int id);
void cameraGetRot(float* rot, int id);
void cameraSetRot(float* rot, int id);

// Inline helpers: the game evaluates their arguments before the pointer
// they act on. The names are ours.
inline int GetGateMark(ccSaveData* sd, int server)
{
    return sd->gateListMark[server][1];
}

inline void* GetSubst(ccAnm* anm, char* name)
{
    return anm->GetSubstAdrsF(name, 0);
}

inline void SetBgColor(ccSystem* sys, unsigned int color)
{
    sys->bgColor = color;
    *(unsigned long*)&sys->db.clear0.rgbaq = *(unsigned long*)&sys->db.clear1.rgbaq =
        (unsigned long)(sys->bgColor | 0x80000000) | ((unsigned long)0x3F800000 << 32);
}

STATIC_MODEL_INFO EA_MODELTABLE03[2] = {
    { 0, "MDL_se2_1fl1", 0, 0, 100000.0f },
    { 0, "MDL_se2_1ba1", 0, 0, 100000.0f },
};

LIGHT_INFO eventarea03Light[1] = {
    { 0, "LGT_se2_1lig1" },
};

// A stand-in for a function the original compiled before the constructor and
// the link then dropped (the game's code and debug info start at the
// constructor). Its code generation leaves the memory that SetFog's float
// constants are later parsed into in the state the game's order needs
// (compiler decomp, answers round 4, 1a). Not linked: the link only takes the
// game's functions. The name is ours.
int zzDummy(int* p, int n)
{
    int i;
    int s = 0;

    for (i = 0; i < n; i++) {
        if (p[i] > 3) {
            s += p[i];
        } else {
            s -= p[i] * 2;
        }
    }
    return s;
}

EVENTAREA03::EVENTAREA03()
{
    int i;
    int r;
    int g;
    int b;
    float amb[4];
    ccDistantLight* dist;
    ccOmniLight* omni;
    float pos[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    float rot[4] = { 0.0f, 0.0f, 0.0f, 1.0f };

    cnt = 0;
    flag = GetGateMark(saveData, game->server) & 0x800;
    ccs = ccStream::GetCCSAdrs("se2_1");
    r = 30;
    g = 30;
    b = 30;
    unsigned int fogcolor = r | (g << 8) | (b << 16);
    // The unused declarations give no code or debug info; they move the
    // constants' parser nodes so the game's argument order comes out.
    typedef int zzT; struct zzS { int a; }; cc3d->SetFog(150.0f, 4000.0f, 0.0f, 80.0f, fogcolor);
    SetBgColor(ccSys, fogcolor);
    for (i = 0; i < 50; i++) {
        modelArray[i] = 0;
    }
    for (i = 0; i < 25; i++) {
        anmArray[i] = 0;
    }
    for (i = 0; i < 5; i++) {
        bg[i] = 0;
    }
    modelNum = 2;
    anmNum = 0;
    for (i = 0; i < modelNum; i++) {
        modelArray[i] = new STATICMODEL(ccs, &EA_MODELTABLE03[i]);
    }
    lgtAnm = new ccAnm;
    lgtAnm->SetLightEnv((ccAnmOption)1);
    lgtAnm->SetAnm((ccAnmChunk*)ccs->GetChunkAdrsF("ANM_se2_1_1a", 0), 0);
    GetSubst(lgtAnm, eventarea03Light[0].lightName);
    lgtAnm->AnimateForward();
    lightNum = 0;
    lgtAnm->GetAmbient(amb);
    cc3d->SetAmbient(amb);
    for (i = 0; i < sizeof(eventarea03Light) / sizeof(LIGHT_INFO); i++) {
        switch (eventarea03Light[i].type) {
        case 0:
            dist = (ccDistantLight*)GetSubst(lgtAnm, eventarea03Light[i].lightName);
            cc3d->lightGrp.AddGrp(dist);
            worldman->SetLightDirection(dist);
            lightList[lightNum] = dist;
            lightNum++;
            break;
        case 1:
            omni = (ccOmniLight*)GetSubst(lgtAnm, eventarea03Light[i].lightName);
            cc3d->lightGrp.AddGrp(omni);
            lightList[lightNum] = omni;
            lightNum++;
            break;
        }
    }
    bgTexGrp = (ccBltGrpChunk*)ccs->GetChunkAdrsF("BLT_bg", 0);
    objTexGrp = 0;
    floorTexGrp = (ccBltGrpChunk*)ccs->GetChunkAdrsF("BLT_floor", 0);
    float tpos[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    worldman->SetStartPos(tpos);
}

EVENTAREA03::~EVENTAREA03()
{
}

void EVENTAREA03::DrawBG()
{
    float pos[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    float rot[4] = { 0.0f, 0.0f, 0.0f, 1.0f };

    pos[0] = 0.0f;
    pos[1] = 0.0f;
    pos[2] = 0.0f;
    ccLayer::active = worldman->bgLayer[0];
    bg[0]->SetMatrix_PosRotZYX(pos, rot);
    bg[0]->Draw();
}

void EVENTAREA03::DrawObj()
{
}

void EVENTAREA03::DrawObj2()
{
}

void EVENTAREA03::DrawFloor()
{
    int i;

    floorTexGrp->LockBlt();
    for (i = 0; i < modelNum; i++) {
        if (modelArray[i]->type == 1) {
            modelArray[i]->Draw();
        }
    }
    floorTexGrp->UnlockBlt();
    floorTexGrp->MakePacketLoadData(ccLayer::active);
}

void EVENTAREA03::Draw()
{
    int i;
    float dirc[4];
    float area03CamViewStart[4] = { 1322.0f, -1128.0f, 1014.0f, 0.0f };
    float area03CamPosStart[4] = { 1678.0f, -1433.0f, 1188.0f, 0.0f };
    float area03CamViewEnd[4] = { -210.0f, 167.0f, 36.0f, 0.0f };
    float area03CamPosEnd[4] = { 162.0f, -133.0f, 178.0f, 0.0f };
    float view[4];
    float pos[4];
    float time;

    if (!flag) {
        if (cnt == 0) {
            changeCamera(3);
            cameraSetView(area03CamViewStart, camID);
            cameraSetPos(area03CamPosStart, camID);
            cameraGetRot(dirc, camID);
            cameraSetRot(dirc, camID);
            eventMng->MenuBan();
        }
        if (cnt < 140) {
            time = cnt / 120.0f;
            if (time > 1.0f) {
                time = 1.0f;
            }
            view[0] = area03CamViewStart[0] + time * (area03CamViewEnd[0] - area03CamViewStart[0]);
            view[1] = area03CamViewStart[1] + time * (area03CamViewEnd[1] - area03CamViewStart[1]);
            view[2] = area03CamViewStart[2] + time * (area03CamViewEnd[2] - area03CamViewStart[2]);
            pos[0] = area03CamPosStart[0] + time * (area03CamPosEnd[0] - area03CamPosStart[0]);
            pos[1] = area03CamPosStart[1] + time * (area03CamPosEnd[1] - area03CamPosStart[1]);
            pos[2] = area03CamPosStart[2] + time * (area03CamPosEnd[2] - area03CamPosStart[2]);
            cameraSetView(view, camID);
            cameraSetPos(pos, camID);
            cameraGetRot(dirc, camID);
            cameraSetRot(dirc, camID);
            cnt++;
        }
        if (cnt == 140) {
            ccMsg->Open(kiteSelfTalk, 0, -1, -1);
            cnt++;
        }
        if (cnt == 141) {
            if (ccMsg->Check(0)) {
                eventMng->MenuClr();
                changeCamera(1);
                game->ChangeArea(0, 1);
            }
        }
    }
    worldman->SetActiveLayer(1);
    DrawFloor();
    for (i = 0; i < modelNum; i++) {
        if (modelArray[i]->type == 0) {
            modelArray[i]->Draw();
        }
    }
}
