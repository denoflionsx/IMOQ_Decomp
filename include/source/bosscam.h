#line 2 "D:\\usr\\RpgUS\\prog\\source\\bosscam.h"
#ifndef BOSSCAM_H
#define BOSSCAM_H

#include "libvu0.h"

class ccChar;

class ccBossCam {
public:
    /* 0x000 */ unsigned char lock;
    /* 0x001 */ unsigned char InitLock;
    /* 0x002 */ unsigned char QuakeFlg;
    /* 0x003 */ unsigned char RenXrotFlg;
    /* 0x004 */ int ResetFlg;
    /* 0x010 */ sceVu0FVECTOR CamView;
    /* 0x020 */ sceVu0FVECTOR CamPos;
    /* 0x030 */ sceVu0FVECTOR CamRot;
    /* 0x040 */ sceVu0FVECTOR TempCamView;
    /* 0x050 */ sceVu0FVECTOR TempCamPos;
    /* 0x060 */ sceVu0FVECTOR TempCamRot;
    /* 0x070 */ sceVu0FVECTOR NewPos;
    /* 0x080 */ sceVu0FVECTOR OldPos;
    /* 0x090 */ sceVu0FVECTOR* PView;
    /* 0x094 */ sceVu0FVECTOR* PPos;
    /* 0x098 */ sceVu0FVECTOR* TempPPos;
    /* 0x0A0 */ sceVu0FVECTOR transfer;
    /* 0x0B0 */ sceVu0FVECTOR MoveTransfer;
    /* 0x0C0 */ sceVu0FVECTOR Quakevector;
    /* 0x0D0 */ int Range;
    /* 0x0D4 */ int HiRange;
    /* 0x0D8 */ float MaxRenge;
#ifndef VERSION_JP
    // CamMain raises CamPos by this height, scaled by 1 - Renp.
    /* 0x0DC */ float MaxZRenge;
#endif
    /* 0xE0, JP 0xDC */ float Xrot;
    /* 0xE4, JP 0xE0 */ signed short deg;
    /* 0xE6, JP 0xE2 */ signed short memDircZ;
    /* 0xE8, JP 0xE4 */ signed short RemitRotMax;
    /* 0xEA, JP 0xE6 */ signed short RemitRot;
    /* 0xEC, JP 0xE8 */ int count;
    /* 0xF0, JP 0xEC */ int Pushcount;
    /* 0x100, JP 0xF0 */ sceVu0FVECTOR RotZ;
    /* 0x110, JP 0x100 */ float ZrotCont;
#ifndef VERSION_JP
    /* 0x114 */ float BasisRot;
    /* 0x118 */ float LimitRot;
#endif
    /* 0x11C, JP 0x104 */ int CameraType;
    /* 0x120, JP 0x110 */ sceVu0FVECTOR ExVec;
    /* 0x130, JP 0x120 */ unsigned char ExFlg;
    /* 0x134, JP 0x124 */ float ExTransfer;
    /* 0x138, JP 0x128 */ char ExLock;
    /* 0x139, JP 0x129 */ unsigned char ZrotControlFlg;
    /* 0x13C, JP 0x12C */ ccChar* tempChar;
    /* 0x140, JP 0x130 */ sceVu0FVECTOR* test;

    void CamMain();
    void QuakeCam(float* vec);
#ifndef VERSION_JP
    void SetRotXLimit(float rot);
#endif
    void GetPosViewDirc(float* SetRot);
    void SetMode(int mode, float SetRenge, float* SetHi, ccChar* tmpchar);
    void SetFreeCamPosView(float* pos, float* view);
    void Pad_Control();
    void SetTransfer();
    int CheckMoveCamera();
    ccBossCam(float* pos, float (*view)[4]);
    float CamZRotDeg2Dad(short memDircZ, short deg);
    ~ccBossCam();

    float GetXrot()
#ifndef VERSION_US
    {
        return Xrot;
    }

    // The kyvia constructors set the camera pitch through a setter.
    void SetXrot(float x)
#endif
    {
#ifdef VERSION_US
        return Xrot;
#else
        Xrot = x;
#endif
    }

    void SetInitLockFlag(unsigned char f)
    {
        InitLock = f;
    }

    void SetZrotControlFlag(unsigned char f)
    {
        ZrotControlFlg = f;
    }

    // Evaluates the camera before the range.
    void SetMaxRenge(float r)
    {
        MaxRenge = r;
    }
}; /* size 0x150, JP 0x140 */
#ifdef VERSION_JP
typedef char check_size_ccBossCam[sizeof(ccBossCam) == 0x140 ? 1 : -1];
#else
typedef char check_size_ccBossCam[sizeof(ccBossCam) == 0x150 ? 1 : -1];
#endif

#endif
