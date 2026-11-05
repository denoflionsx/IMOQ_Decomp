// The game camera (source/camera.cpp). Only what other files use so far.
#ifndef CAMERA_H
#define CAMERA_H

#include "libvu0.h"

class ccCam;

class CAMERA {  // size 0x70
public:
    /* 0x00 */ sceVu0FVECTOR pos;
    /* 0x10 */ sceVu0FVECTOR view;
    /* 0x20 */ sceVu0FVECTOR rot;
    /* 0x30 */ sceVu0FVECTOR rot2;
    /* 0x40 */ sceVu0FVECTOR rot3;
    /* 0x50 */ ccCam* cptr;
    /* 0x54 */ float dist;
    /* 0x58 */ signed short deg[2];
    /* 0x5C */ int type;
    /* 0x60 */ int resetFlag;
    /* 0x64 */ float resetDirc;
};
typedef char check_size_CAMERA[sizeof(CAMERA) == 0x70 ? 1 : -1];

extern CAMERA* activeCamPtr;

int checkCameraID();
int checkCameraType();
int checkCameraCtrlType();
float checkCameraDistModValue();
void changeCamera(int id);
void cameraGetPos(float* pos, int id);
void cameraGetView(float* view, int id);
void cameraGetRot(float* rot, int id);
void cameraGetRot2(float* rot, int id);
void cameraSetPos(float* pos, int id);
void cameraSetView(float* view, int id);
void cameraSet();
void cameraSetManual(float* pos);
void cameraSetEyeLevel(float* pos, float* rot);

extern short camTypeLock;
extern short camID;

#endif
