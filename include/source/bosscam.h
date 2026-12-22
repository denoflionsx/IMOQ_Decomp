#line 2 "D:\\usr\\RpgUS\\prog\\source\\bosscam.h"
#ifndef BOSSCAM_H
#define BOSSCAM_H

#include "libvu0.h"

class ccChar;

class ccBossCam {
public:
    /* 0x000 */ unsigned char lock;
#ifdef VERSION_JP
    /* 0x01 */ unsigned char QuakeFlg;
#else
    /* 0x001 */ unsigned char InitLock;
    /* 0x002 */ unsigned char QuakeFlg;
    /* 0x003 */ unsigned char RenXrotFlg;
#endif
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
#if defined(VERSION_KR) || defined(VERSION_PAL)
    // CamMain raises CamPos by this height, scaled by 1 - Renp.
    /* 0x0DC */ float MaxZRenge;
#endif
    /* 0xDC, KR/PAL 0xE0 */ float Xrot;
    /* 0xE0, KR/PAL 0xE4 */ signed short deg;
    /* 0xE2, KR/PAL 0xE6 */ signed short memDircZ;
    /* 0xE4, KR/PAL 0xE8 */ signed short RemitRotMax;
    /* 0xE6, KR/PAL 0xEA */ signed short RemitRot;
    /* 0xE8, KR/PAL 0xEC */ int count;
    /* 0xEC, KR/PAL 0xF0 */ int Pushcount;
#ifndef VERSION_JP
    /* 0x100, US 0x0F0 */ sceVu0FVECTOR RotZ;
    /* 0x110, US 0x100 */ float ZrotCont;
    /* 0x114, US 0x104 */ float BasisRot;
    /* 0x118, US 0x108 */ float LimitRot;
#endif
    /* 0x11C, US 0x10C, JP 0xF0 */ int CameraType;
    /* 0x120, US 0x110, JP 0x100 */ sceVu0FVECTOR ExVec;
    /* 0x130, US 0x120, JP 0x110 */ unsigned char ExFlg;
    /* 0x134, US 0x124, JP 0x114 */ float ExTransfer;
    /* 0x138, US 0x128, JP 0x118 */ char ExLock;
#ifndef VERSION_JP
    /* 0x139, US 0x129 */ unsigned char ZrotControlFlg;
#endif
    /* 0x13C, US 0x12C, JP 0x11C */ ccChar* tempChar;
    /* 0x140, US 0x130, JP 0x120 */ sceVu0FVECTOR* test;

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
#ifndef VERSION_JP
    float CamZRotDeg2Dad(short memDircZ, short deg);
#endif
    ~ccBossCam();

    float GetXrot()
    {
        return Xrot;
    }

#ifdef VERSION_JP
    // The kyvia constructors set the camera pitch through a setter.
    void SetXrot(float x)
#elif defined(VERSION_US)
    void SetInitLockFlag(unsigned char f)
#else
    // The kyvia constructors set the camera pitch through a setter.
    void SetXrot(float x)
    {
        Xrot = x;
    }

    void SetInitLockFlag(unsigned char f)
    {
        InitLock = f;
    }

    void SetZrotControlFlag(unsigned char f)
#endif
    {
#ifdef VERSION_JP
        Xrot = x;
#elif defined(VERSION_US)
        InitLock = f;
#else
        ZrotControlFlg = f;
#endif
    }

#ifdef VERSION_US
    void SetZrotControlFlag(unsigned char f)
#else
    // Evaluates the camera before the range.
    void SetMaxRenge(float r)
#endif
    {
#ifdef VERSION_US
        ZrotControlFlg = f;
#else
        MaxRenge = r;
#endif
    }
}; /* size 0x150, US 0x140, JP 0x130 */
#ifdef VERSION_JP
typedef char check_size_ccBossCam[sizeof(ccBossCam) == 0x130 ? 1 : -1];
#elif defined(VERSION_US)
typedef char check_size_ccBossCam[sizeof(ccBossCam) == 0x140 ? 1 : -1];
#else
typedef char check_size_ccBossCam[sizeof(ccBossCam) == 0x150 ? 1 : -1];
#endif

#endif
