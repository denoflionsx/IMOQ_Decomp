#line 2 "D:\\usr\\RpgUS\\prog\\source\\town05.cpp"
#include "libvu0.h"
#include "math.h"
#if defined(VERSION_KR) || defined(VERSION_PAL)
#include "stdio.h"
#include "string.h"
#endif
#include "source/camera.h"
#include "source/ccSaveData.h"
#include "source/player.h"
#include "source/sobj.h"
#if defined(VERSION_KR) || defined(VERSION_PAL)
#include "source/pgrace.h"
#endif
#include "source/world_man.h"
#include "system/font.h"
#include "system/libcc3d.h"
#include "system/libccs.h"
#include "system/libccs2.h"
#include "system/sprite.h"
#include "system/syshelper.h"
#include "system/syslayer.h"
#include "system/sysview.h"
#if defined(VERSION_KR) || defined(VERSION_PAL)
#include "system/fade.h"
#endif
#include "system/system.h"

#include "source/town05.h"

STATIC_MODEL_INFO RT_MODELTABLE05[7] = {
    { 1, "MDL_sr5flo1", 1, "DMY_sr5flo1pos", 100000.0f }, { 2, "MDL_sr5obj1", 1, "DMY_sr5obj1pos", 100000.0f }, { 2, "MDL_sr5obj2", 1, "DMY_sr5obj2pos", 100000.0f },
    { 2, "MDL_sr5obj3", 1, "DMY_sr5obj3pos", 100000.0f }, { 3, "MDL_sr5oba1", 1, "DMY_sr5oba1pos", 100000.0f }, { 3, "MDL_sr5oba2", 1, "DMY_sr5oba2pos", 100000.0f },
    { 3, "MDL_sr5oba3", 1, "DMY_sr5oba3pos", 100000.0f },
};

LIGHT_INFO town05Light[20] = {
    { 0, "LGT_fdirect01" }, { 1, "LGT_omni01" }, { 1, "LGT_omni02" }, { 1, "LGT_omni03" }, { 1, "LGT_omni04" }, { 1, "LGT_omni05" }, { 1, "LGT_omni06" },
    { 1, "LGT_omni07" },    { 1, "LGT_omni08" }, { 1, "LGT_omni09" }, { 1, "LGT_omni10" }, { 1, "LGT_omni11" }, { 1, "LGT_omni12" }, { 1, "LGT_omni13" },
    { 1, "LGT_omni14" },    { 1, "LGT_omni15" }, { 1, "LGT_omni16" }, { 1, "LGT_omni17" }, { 1, "LGT_omni18" }, { 1, "LGT_omni19" },
};

// Town map window origin on screen
static const float mapX = 340.0f;
#ifdef VERSION_JP
static const float mapY = 48.0f;
#elif defined(VERSION_US)
static const float mapY = 36.0f;

#pragma stale_helper_args(a0, a1)
#else
static const float mapY = 36.0f;

// A world coordinate in map steps
static inline int MapStep(float v, float step)
{
    int t = v / 100.0f;
    return t * step;
}

// Mirrors a facility icon left of the map center, except during a
// Grunty race
static inline void FlipIcon(ccMask*& icon)
{
    if (!ccPgRaceStartCheck()) {
        icon->ctrl |= 0x20;
    }
}
#endif

// Player marker x, in screen pixels
#ifndef VERSION_JP
static inline void IconX(int& px, float x)
{
    px = (int)(87.0f + (mapX + x));
}
#endif

inline void SetMapFrame(ccLayer* l)
{
#ifdef VERSION_JP
    l->view->SetFrame(340.0f, 48.0f, 160.0f, 160.0f, 80.0f, 80.0f, 1.0f, 1.0f);
#elif defined(VERSION_US)
#pragma stale_hascall(0, 0, 0, 0, 0, 0, 0, 1)
    l->view->SetFrame(340.0f, 36.0f, 160.0f, 160.0f, 80.0f, 80.0f, 1.0f, 1.0f);
#else
    l->view->SetFrame(340.0f, 36.0f, 160.0f, 160.0f, 80.0f, 80.0f, 1.0f, 1.0f);
#endif
}

#if defined(VERSION_KR) || defined(VERSION_PAL)
// The enlarged map covers the whole screen.
inline void SetFullMapFrame(ccLayer* l)
{
    l->view->SetFrame(0.0f, 0.0f, LAYER_W, LAYER_H);
}
#endif

ROOTTOWN05::ROOTTOWN05()
{
    int i;
    int r;
    int g;
    int b;
    sceVu0FVECTOR amb;
    ccDistantLight* dist;
    ccOmniLight* omni;
    sceVu0FVECTOR pos = { 0.0f, 4200.0f, 0.0f, 1.0f };
    sceVu0FVECTOR rot = { 0.0f, 0.0f, 0.0f, 1.0f };
    unsigned int fogcolor;
#if defined(VERSION_KR) || defined(VERSION_PAL)
    char effPosName[32];
#endif
    townCode = 4;

    cloudFlag = 0;

    worldman->mapLayer = new ccLayer(50, 0);
    SetMapFrame(worldman->mapLayer);
#if defined(VERSION_KR) || defined(VERSION_PAL)
    mapLayer2 = new ccLayer(40, 0);
    SetMapFrame(mapLayer2);
    flagLayer = new ccLayer(45, 0);
    SetFullMapFrame(flagLayer);
#endif

    mapw = 140;
    maph = 256;
#ifdef VERSION_JP
    stepw = 1.28f;
    steph = 1.296f;
#else
    stepw = 2.0f;
    steph = 2.0f;
#endif

    if (saveData->crisis) {
        ccs = ccStream::GetCCSAdrs("town05");
    }
    else {
        ccs = ccStream::GetCCSAdrs("town05");
    }

    r = 0x80;
    g = 0xC0;
    b = 0xF0;
#ifdef VERSION_US
#pragma stale_hascall(0, 0, 0, 1, 1, 1)
#endif

    fogcolor = r | (g << 8) | (b << 16);
    cc3d->SetFog(1500.0f, 10000.0f, 0.0f, 75.0f, fogcolor);
    ccSys->SetClearColor(fogcolor);

    for (i = 0; i < 50; i++) {
        modelArray[i] = 0;
    }
    for (i = 0; i < 15; i++) {
        anmArray[i] = 0;
    }

    for (i = 0; i < sizeof(RT_MODELTABLE05) / sizeof(STATIC_MODEL_INFO); i++) {
        modelArray[i] = new STATICMODEL(ccs, &RT_MODELTABLE05[i]);
    }

    bg = 0;
    cbg[0] = 0;
    cbg[1] = 0;
    cbg[2] = 0;

#if defined(VERSION_KR) || defined(VERSION_PAL)
    bg2[0] = new ccClump((ccClumpChunk*)GetChunk(ccs, "CMP_sr5bac1"));
#else
    bg2[0] = new ccClump((ccClumpChunk*)ccs->GetChunkAdrsF("CMP_sr5bac1", 0));
#endif
    bg2[0]->SetFogSw(0);
    bg2[1] = 0;
    bg2[2] = 0;
    bg2[3] = 0;

    map[0] = 0;
    map[1] = 0;
    map[2] = 0;

#ifndef VERSION_JP
#ifndef VERSION_US
    map[3] = 0;
#endif

    map[0] = new ccMask(0x80, 0x20);
#ifdef VERSION_US
    map[0]->layer = worldman->mapLayer;
#else
    map[0]->layer = mapLayer2;
#endif
    map[0]->SetTex("town05", "TEX_sr5map1", 1);
    map[1] = new ccMask(0x80, 0x20);
    map[1]->layer = fontLayer;
    map[1]->SetTex("town05", "TEX_sr5map1", 1);
    map[2] = new ccMask(6, 6);
    map[2]->layer = worldman->mapLayer;
    map[2]->SetTex("xallow0", "TEX_xallow0", 1);
#ifndef VERSION_US
    map[3] = new ccMask(6, 6);
    map[3]->layer = flagLayer;
    map[3]->SetTex("town05", "TEX_sr5map1", 1);
#endif
#endif

    lgtAnm = new ccAnm;
    lgtAnm->SetLightEnv(LIGHT_ENV_GLOBAL);

    lgtAnm->SetAnm((ccAnmChunk*)ccs->GetChunkAdrsF("ANM_sr5bac1a", 0), 0);
    GetSubst(lgtAnm, town05Light[0].lightName);
    lgtAnm->AnimateForward();

    lightNum = 0;

    lgtAnm->GetAmbient(amb);
    cc3d->SetAmbient(amb);

    for (i = 0; i < sizeof(town05Light) / sizeof(LIGHT_INFO); i++) {
        switch (town05Light[i].type) {
        case 0:
            dist = (ccDistantLight*)GetSubst(lgtAnm, town05Light[i].lightName);
            cc3d->lightGrp.AddGrp(dist);
            worldman->SetLightDirection(dist);
            lightList[lightNum] = dist;
            lightNum++;
            break;
        case 1:
            omni = (ccOmniLight*)GetSubst(lgtAnm, town05Light[i].lightName);
            cc3d->lightGrp.AddGrp(omni);
            lightList[lightNum] = omni;
            lightNum++;
            break;
        }
    }

    bgTexGrp = (ccBltGrpChunk*)ccs->GetChunkAdrsF("BLT_bg", 0);
    objTexGrp = (ccBltGrpChunk*)ccs->GetChunkAdrsF("BLT_obj", 0);
    objTexGrp2 = (ccBltGrpChunk*)ccs->GetChunkAdrsF("BLT_obj2", 0);
    floorTexGrp = (ccBltGrpChunk*)ccs->GetChunkAdrsF("BLT_floor", 0);

    effccs = ccStream::GetCCSAdrs("town_z");

    LensFlare[0] = new ccEff((ccEffChunk*)effccs->GetChunkAdrsF("EFF_sflenz_2", 0), 1);
    LensFlare[1] = new ccEff((ccEffChunk*)effccs->GetChunkAdrsF("EFF_sflenz_3", 0), 1);
    LensFlare[2] = new ccEff((ccEffChunk*)effccs->GetChunkAdrsF("EFF_sflenz_4", 0), 1);
    LensFlare[3] = new ccEff((ccEffChunk*)effccs->GetChunkAdrsF("EFF_sflenz_5", 0), 1);
    LensFlare[4] = new ccEff((ccEffChunk*)effccs->GetChunkAdrsF("EFF_sflenz_6", 0), 1);
    LensFlare[5] = new ccEff((ccEffChunk*)effccs->GetChunkAdrsF("EFF_sflenz_1", 0), 1);

#if defined(VERSION_KR) || defined(VERSION_PAL)
    // Each omni light point flickers on its own timer.
    for (i = 0; i < 19; i++) {
        eff[i] = new ccEff((ccEffChunk*)ccs->GetChunkAdrsF("EFF_se1_1ef1", 0), 1);
        eff[i]->prim = eff[i]->GetPrim() & ~(ulong)0x20;
        effCnt[i] = fieldrand(eff[i]->patNum);
        effLife[i] = fieldrand(100) + 30;
        effLife2[i] = fieldrand(15) + 1;
    }
    for (i = 0; i < 19; i++) {
        memset(effPosName, 0, sizeof(effPosName));
        sprintf(effPosName, "DMY_omnpoint%.2d", i + 1);
        sceVu0CopyVector(effPos[i], ((ccDummyPosChunk*)ccs->GetChunkAdrsF(effPosName, 0))->pos);
    }
#endif
}

ROOTTOWN05::~ROOTTOWN05()
{
    int i;

    delete bg2[0];
    delete bg2[1];
    delete bg2[2];
    delete bg2[3];

    for (i = 0; i < 6; i++) {
        delete LensFlare[i];
    }

#if defined(VERSION_KR) || defined(VERSION_PAL)
    delete mapLayer2;
    delete flagLayer;
    for (i = 0; i < 19; i++) {
        delete eff[i];
    }
#endif
}

void ROOTTOWN05::DrawBG()
{
    static float v[2] = { 0.0f, 0.0f };
    sceVu0FVECTOR pos = { 0.0f, 0.0f, 0.0f, 1.0f };
    sceVu0FVECTOR rot = { 0.0f, 0.0f, 0.0f, 1.0f };

    static float v2 = 0.0f;

    v[0] += 0.01f;
    v[1] += 0.02f;
    v2 += 0.001f;

    if (v[0] > 1.0f) {
        v[0] = 0.0f;
    }
    if (v[1] > 1.0f) {
        v[1] = 0.0f;
    }
    if (v2 > 1.0f) {
        v2 = 0.0f;
    }

    pos[0] = cx;
    pos[1] = cy;
    pos[2] = 0.0f;

    pos[0] = 0.0f;
    pos[1] = 0.0f;
    pos[2] = 0.0f;

    ccLayer::active = worldman->bgLayer[0];
    bg2[0]->SetMatrix_PosRotZYX(pos, rot);

    bg2[0]->Draw();
    ccLayer::active = worldman->bgLayer[1];
}

ICONPOS RT05ICONPOS[6] = {
#ifdef VERSION_JP
    { 65, 58, 231, 120, -1, -1, -1, -1, 128 },
    { 110, 84, 231, 96, -1, -1, -1, -1, 128 },
    { 116, 159, 231, 48, -1, -1, -1, -1, 128 },
    { 86, 147, 231, 24, -1, -1, -1, -1, 128 },
    { 16, 120, 231, 72, -1, -1, -1, -1, 128 },
    { 46, 108, 231, 0, -1, -1, -1, -1, 128 },
#else
    { 92, 215, 231, 120, -1, -1, -1, -1, 128 }, { 62, 82, 231, 96, -1, -1, -1, -1, 128 }, { 14, 66, 231, 48, -1, -1, -1, -1, 128 },
    { 76, 130, 231, 24, -1, -1, -1, -1, 128 },  { 48, 23, 231, 72, -1, -1, -1, -1, 128 }, { 111, 67, 231, 0, -1, -1, -1, -1, 128 },
#endif
};

void ROOTTOWN05::DrawObj()
{
    int i;

    objTexGrp->LockBlt();

    for (i = 0; i < sizeof(RT_MODELTABLE05) / sizeof(STATIC_MODEL_INFO); i++) {
        if (modelArray[i]->type == 2) {
            modelArray[i]->Draw();
        }
    }

    objTexGrp->UnlockBlt();
    objTexGrp->MakePacketLoadData(ccLayer::active);
}

void ROOTTOWN05::DrawObj2()
{
    int i;

    objTexGrp2->LockBlt();

    for (i = 0; i < sizeof(RT_MODELTABLE05) / sizeof(STATIC_MODEL_INFO); i++) {
        if (modelArray[i]->type == 3) {
            modelArray[i]->Draw();
        }
    }

    objTexGrp2->UnlockBlt();
    objTexGrp2->MakePacketLoadData(ccLayer::active);
}

void ROOTTOWN05::DrawFloor()
{
    int i;

    floorTexGrp->LockBlt();
    for (i = 0; i < sizeof(RT_MODELTABLE05) / sizeof(STATIC_MODEL_INFO); i++) {
        if (modelArray[i]->type == 1) {
            modelArray[i]->Draw();
        }
    }

    floorTexGrp->UnlockBlt();
    floorTexGrp->MakePacketLoadData(ccLayer::active);
}

void ROOTTOWN05::DrawMap()
{
#ifdef VERSION_US
    int bx1;
    int bx2;
    int by1;
    int by2;
    int px;
    int py;
    int alpha2;
#elif defined(VERSION_KR) || defined(VERSION_PAL)
    int px;
    int py;
    int bx1;
    int bx2;
    int by1;
    int by2;
    int alpha2;
#endif
    sceVu0FVECTOR direc;
    sceVu0FVECTOR pos;
#if defined(VERSION_KR) || defined(VERSION_PAL)
    sceVu0FVECTOR flagPos;
#endif
    int i;
    int addy;
    int cy;
    float x;
    float y;
    int alpha;
    int coveralpha;
#if defined(VERSION_KR) || defined(VERSION_PAL)
    int pgX;
    int pgY;
    float fz;
    int opacity;
#endif
    addy = 0;
    cy = (maph - 160) / 2;

    static float r = 0.0f;

    if (worldman->townMapMode == 1) {
        return;
    }

    ccRotate(r, 0.31415927f);
    alpha = (int)(64.0f * cosf(r)) + 80;
    if (alpha > 128) {
        alpha = 128;
    }

    if (cy < 0) {
        cy = 0;
    }

    map[0]->transp = worldman->GetMapAlpha();
    map[1]->transp = worldman->GetMapAlpha();
#ifdef VERSION_US
    map[2]->transp = worldman->GetMapAlpha();
#elif defined(VERSION_KR) || defined(VERSION_PAL)
    map[2]->transp = worldman->GetMapAlpha();
    map[3]->transp = worldman->GetMapAlpha();
#endif

    sceVu0CopyVector(direc, plw.pw->dirc);
    sceVu0CopyVector(pos, plw.pw->pos);

    x = pos[0] / 100.0f;
    x *= stepw;

    y = -1.0f * pos[1];
    y /= 100.0f;
    y *= steph;

    if (cy) {
        addy = (int)y;
        if (addy > cy) {
            addy = cy;
            y -= cy;
        }
        else if (addy < -cy) {
            addy = -cy;
            y += cy;
        }
        else {
            y = 0.0f;
        }
    }

    map[0]->SetDrawSize(140.0f, 160.0f);
    map[0]->SetTexelSize(140, 160);
    map[0]->SetTexPos(0, cy + addy, 1);
    map[0]->SetPos(0.0f, 0.0f);
    map[0]->SetCenter(0.0f, 0.0f);
    map[0]->SetAlpha(128);
    map[0]->MakePacket(0, 1);

#ifdef VERSION_JP
    map[0]->SetTexPos(140, 140, 1);
    map[0]->SetDrawSize(12.0f, 12.0f);
    map[0]->SetTexelSize(12, 12);
    map[0]->SetPos(70.0f + x, 80.0f + y - 14.0f);
    map[0]->rot = direc[2];
    map[0]->SetCenter(-6.0f, -6.0f);
    map[0]->SetAlpha(alpha);
    map[0]->MakePacketS(0, 1);
#else
    map[2]->SetTexPos(0, 0, 1);
    map[2]->SetDrawSize(16.0f, 16.0f);
    map[2]->SetTexelSize(16, 16);
    map[2]->SetPos(87.0f + x, 92.0f + y - 14.0f);
    map[2]->rot = direc[2];
    map[2]->SetCenter(-8.0f, -10.0f);
    map[2]->SetAlpha(alpha);
    map[2]->MakePacketS(0, 1);

    IconX(px, x);
    py = (int)(128.0f + y - 14.0f);

    // Race flags fade at the top and bottom edges of the map.
#endif

    map[1]->SetCenter(0.0f, 0.0f);
#if defined(VERSION_KR) || defined(VERSION_PAL)
    if (ccPgRaceStartCheck()) {
        for (i = 0; i < 3; i++) {
            if (pgflag[i]) {
                sceVu0CopyVector(flagPos, pgflag[i]->pos);
                pgX = (int)((int)(flagPos[0] / 100.0f) * stepw);
                pgY = MapStep((int)(-1.0f * flagPos[1]), steph);
                if (24.0f + (80.0f + (mapY + pgY) - cy - addy) > mapY) {
                    fz = 24.0f + (80.0f + (mapY + pgY) - cy - addy);
                    if (fz < 196.0f) {
                        map[3]->SetTexPos(0xE8, i * 24 + 0x90, 1);
                        map[3]->SetDrawSize(24.0f, 24.0f);
                        map[3]->SetTexelSize(24, 24);
                        map[3]->SetPos(24.0f + (mapX + 80.0f + pgX - 24.0f), fz);
                        map[3]->SetAlpha((int)(128.0f * pgflag[i]->getTransrate()));

                        opacity = (int)(fz - mapY);
                        if (opacity < 11) {
                            map[3]->SetAlpha((int)((opacity * 12) * pgflag[i]->getTransrate()));
                        }
                        opacity = (int)(172.0f - fz);
                        if (opacity < 0) {
                            opacity = 0;
                        }
                        if (opacity < 11) {
                            map[3]->SetAlpha((int)((opacity * 12) * pgflag[i]->getTransrate()));
                        }
                        map[3]->MakePacket(0, 1);
                        map[3]->ctrl &= ~0x20;
                    }
                }
            }
        }
    }

    // The race hides the facility icons, keeping only their fades.
    map[1]->SetCenter(0.0f, 0.0f);
#endif
    for (i = 0; i < sizeof(RT05ICONPOS) / sizeof(ICONPOS); i++) {
        if (cy + addy < RT05ICONPOS[i].y && RT05ICONPOS[i].y < cy + addy + 160) {
#if defined(VERSION_KR) || defined(VERSION_PAL)
            if (!ccPgRaceStartCheck()) {
                map[1]->SetTexPos(0xA4, 0, 1);
                map[1]->SetTexelSize(54, 59);
                map[0]->SetCenter(-27.0f, -29.0f);
                map[1]->SetDrawSize(54.0f, 59.0f);
            }
#else
            map[1]->SetTexPos(0xA4, 0, 1);
            map[1]->SetTexelSize(54, 59);
            map[0]->SetCenter(-27.0f, -29.0f);
            map[1]->SetDrawSize(54.0f, 59.0f);
#endif
            if (RT05ICONPOS[i].x > mapw / 2) {
                map[1]->SetPos(mapX + RT05ICONPOS[i].x, mapY + RT05ICONPOS[i].y - cy - addy - 59.0f);
                RT05ICONPOS[i].tmpx = (int)(mapX + RT05ICONPOS[i].x);
                RT05ICONPOS[i].tmpy = (int)(mapY + RT05ICONPOS[i].y - cy - addy - 59.0f);
            }
            else {
                map[1]->SetPos(6.0f + (mapX + RT05ICONPOS[i].x) - 54.0f, mapY + RT05ICONPOS[i].y - cy - addy - 59.0f);
                RT05ICONPOS[i].tmpx = (int)(6.0f + (mapX + RT05ICONPOS[i].x) - 54.0f);
                RT05ICONPOS[i].tmpy = (int)(mapY + RT05ICONPOS[i].y - cy - addy - 59.0f);
#if defined(VERSION_KR) || defined(VERSION_PAL)
                FlipIcon(map[1]);
#else
                map[1]->ctrl |= 0x20;
#endif
            }

#ifdef VERSION_JP
            map[1]->SetAlpha(RT05ICONPOS[i].alpha);

            map[1]->MakePacket(0, 1);
            map[1]->ctrl &= ~0x20;

            map[1]->SetTexPos(RT05ICONPOS[i].u, RT05ICONPOS[i].v, 1);
            map[1]->SetDrawSize(25.0f, 24.0f);
            map[1]->SetTexelSize(25, 24);
#else
            bx1 = RT05ICONPOS[i].tmpx;
            by1 = RT05ICONPOS[i].tmpy + 10;
            bx2 = bx1 + 46;
            by2 = by1 + 35;

            if (bx1 + 8 <= px && bx2 >= px && by1 <= py && by2 >= py) {
                alpha2 = 64;
            }
            else {
                alpha2 = 128;
            }

#ifdef VERSION_US
            if (alpha2 == 128) {
                map[1]->SetAlpha(RT05ICONPOS[i].alpha);
            }
            else {
                map[1]->SetAlpha(alpha2);
            }

            map[1]->MakePacket(0, 1);
            map[1]->ctrl &= ~0x20;

            map[1]->SetTexPos(RT05ICONPOS[i].u, RT05ICONPOS[i].v, 1);
            map[1]->SetDrawSize(25.0f, 24.0f);
            map[1]->SetTexelSize(25, 24);
#else
            if (!ccPgRaceStartCheck()) {
                if (alpha2 == 128) {
                    map[1]->SetAlpha(RT05ICONPOS[i].alpha);
                }
                else {
                    map[1]->SetAlpha(alpha2);
                }

                map[1]->MakePacket(0, 1);
                map[1]->ctrl &= ~0x20;

                map[1]->SetTexPos(RT05ICONPOS[i].u, RT05ICONPOS[i].v, 1);
                map[1]->SetDrawSize(25.0f, 24.0f);
                map[1]->SetTexelSize(25, 24);
            }
#endif
#endif
            if (RT05ICONPOS[i].x > mapw / 2) {
                map[1]->SetPos(15.0f + (mapX + RT05ICONPOS[i].x), 14.0f + (mapY + RT05ICONPOS[i].y - cy - addy - 59.0f));
                RT05ICONPOS[i].tmpx2 = (int)(15.0f + (mapX + RT05ICONPOS[i].x));
                RT05ICONPOS[i].tmpy2 = (int)(14.0f + (mapY + RT05ICONPOS[i].y - cy - addy - 59.0f));
            }
            else {
                map[1]->SetPos(6.0f + (15.0f + (mapX + RT05ICONPOS[i].x) - 54.0f), 14.0f + (mapY + RT05ICONPOS[i].y - cy - addy - 59.0f));
                RT05ICONPOS[i].tmpx2 = (int)(6.0f + (15.0f + (mapX + RT05ICONPOS[i].x) - 54.0f));
                RT05ICONPOS[i].tmpy2 = (int)(14.0f + (mapY + RT05ICONPOS[i].y - cy - addy - 59.0f));
            }

#ifdef VERSION_JP
            map[1]->SetAlpha(RT05ICONPOS[i].alpha);

            map[1]->MakePacket(0, 1);
#else
            if (bx1 + 8 <= px && bx2 >= px && by1 <= py && by2 >= py) {
                alpha2 = 64;
            }
            else {
                alpha2 = 128;
            }

#ifdef VERSION_US
            if (alpha2 == 128) {
                map[1]->SetAlpha(RT05ICONPOS[i].alpha);
            }
            else {
                map[1]->SetAlpha(alpha2);
            }

            map[1]->MakePacket(0, 1);
#else
            if (!ccPgRaceStartCheck()) {
                if (alpha2 == 128) {
                    map[1]->SetAlpha(RT05ICONPOS[i].alpha);
                }
                else {
                    map[1]->SetAlpha(alpha2);
                }

                map[1]->MakePacket(0, 1);
            }
#endif
#endif

            if (RT05ICONPOS[i].alpha != 128) {
                RT05ICONPOS[i].alpha += 4;
                if (RT05ICONPOS[i].alpha > 128) {
                    RT05ICONPOS[i].alpha = 128;
                }
            }
        }
        else {
            if (RT05ICONPOS[i].alpha != 0 && RT05ICONPOS[i].tmpx != -1) {
#if defined(VERSION_KR) || defined(VERSION_PAL)
                if (!ccPgRaceStartCheck()) {
                    map[1]->SetTexPos(0xA4, 0, 1);
                    map[1]->SetTexelSize(54, 59);
                    map[1]->SetDrawSize(54.0f, 59.0f);
                    map[1]->SetDrawPos(RT05ICONPOS[i].tmpx, RT05ICONPOS[i].tmpy);
                    map[1]->SetAlpha(RT05ICONPOS[i].alpha);
                    if (RT05ICONPOS[i].x > mapw / 2) {
                        map[1]->ctrl &= ~0x20;
                    }
                    else {
                        map[1]->ctrl |= 0x20;
                    }
                    map[1]->MakePacket(0, 1);
                    map[1]->ctrl &= ~0x20;

                    map[1]->SetTexPos(RT05ICONPOS[i].u, RT05ICONPOS[i].v, 1);
                    map[1]->SetDrawSize(25.0f, 24.0f);
                    map[1]->SetTexelSize(25, 24);
                    map[1]->SetDrawPos(RT05ICONPOS[i].tmpx2, RT05ICONPOS[i].tmpy2);
                    map[1]->SetAlpha(RT05ICONPOS[i].alpha);
                    map[1]->MakePacket(0, 1);
                }
#else
                map[1]->SetTexPos(0xA4, 0, 1);
                map[1]->SetTexelSize(54, 59);
                map[1]->SetDrawSize(54.0f, 59.0f);
                map[1]->SetDrawPos(RT05ICONPOS[i].tmpx, RT05ICONPOS[i].tmpy);
                map[1]->SetAlpha(RT05ICONPOS[i].alpha);
                if (RT05ICONPOS[i].x > mapw / 2) {
                    map[1]->ctrl &= ~0x20;
                }
                else {
                    map[1]->ctrl |= 0x20;
                }
                map[1]->MakePacket(0, 1);
                map[1]->ctrl &= ~0x20;

                map[1]->SetTexPos(RT05ICONPOS[i].u, RT05ICONPOS[i].v, 1);
                map[1]->SetDrawSize(25.0f, 24.0f);
                map[1]->SetTexelSize(25, 24);
                map[1]->SetDrawPos(RT05ICONPOS[i].tmpx2, RT05ICONPOS[i].tmpy2);
                map[1]->SetAlpha(RT05ICONPOS[i].alpha);
                map[1]->MakePacket(0, 1);
#endif

                RT05ICONPOS[i].alpha -= 4;
                if (RT05ICONPOS[i].alpha < 0) {
                    RT05ICONPOS[i].alpha = 0;
                }
            }
            else {
                RT05ICONPOS[i].alpha = 0;
            }
        }
    }

    coveralpha = 128;
    map[0]->SetTexPos(0x8C, 0, 1);
    map[0]->SetDrawSize(24.0f, 140.0f);
    map[0]->SetTexelSize(24, 140);
    map[0]->SetPos(71.0f, 12.0f);
    map[0]->SetRotate(-1.5707964f);
    map[0]->SetCenter(-12.0f, -70.0f);

    if (cy + addy <= 9) {
        coveralpha = ((cy + addy) << 7) / 10;
    }
    map[0]->SetAlpha(coveralpha);
    map[0]->MakePacketS(0, 1);

    map[0]->SetTexPos(0x8C, 0, 1);
    map[0]->SetDrawSize(24.0f, 140.0f);
    map[0]->SetTexelSize(24, 140);
    map[0]->SetPos(71.0f, 148.0f);
    map[0]->SetRotate(1.5707964f);
    map[0]->SetCenter(-12.0f, -70.0f);
    coveralpha = 128;
    if (addy > 38) {
        coveralpha = ((cy - addy) << 7) / 10;
    }
    map[0]->SetAlpha(coveralpha);
    map[0]->MakePacketS(0, 1);

#ifdef VERSION_US
    map[2]->SendPacketS();
#elif defined(VERSION_KR) || defined(VERSION_PAL)
    map[2]->SendPacketS();
    map[3]->SendPacketS();
#endif
    map[0]->SendPacketS();
    map[1]->SendPacketS();
}

void ROOTTOWN05::Draw()
{
    int i;

    DrawBG();
    worldman->SetActiveLayer(1);

    DrawObj2();
    DrawObj();
    DrawFloor();

#ifndef VERSION_JP
    DrawMap();
#endif

    for (i = 0; i < sizeof(RT_MODELTABLE05) / sizeof(STATIC_MODEL_INFO); i++) {
        if (modelArray[i]->type == 0) {
            modelArray[i]->Draw();
        }
    }

#if defined(VERSION_KR) || defined(VERSION_PAL)
    worldman->SetActiveLayer(3);
    for (i = 0; i < 19; i++) {
        if (effLife[i] == 0) {
            eff[i]->Draw(effPos[i], fieldrand(eff[i]->patNum));
            effLife2[i]--;
            if (effLife2[i] == 0) {
                effLife[i] = fieldrand(100) + 30;
                effLife2[i] = fieldrand(15) + 1;
            }
        }
        else {
            effLife[i]--;
            eff[i]->Draw(effPos[i], effCnt[i]);
            effCnt[i]++;
            if (effCnt[i] == eff[i]->patNum) {
                effCnt[i] = 0;
            }
        }
    }
#endif

    worldman->SetActiveLayer(0);
}
