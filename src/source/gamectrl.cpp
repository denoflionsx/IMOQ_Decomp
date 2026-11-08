#include "include_asm.h"
#include "math.h"
#include "string.h"
#include "source/camera.h"
#include "source/common.h"
#include "source/gamectrl.h"
#include "source/mother.h"
#include "source/party.h"
#include "source/player.h"
#include "source/spcchar.h"
#include "source/uprollstr.h"
#include "system/system.h"
#include "system/font.h"
#include "system/sprite.h"
#include "system/syslayer.h"
#include "system/sysview.h"

class ccRecoveryReq {
public:
    /* 0x00 */ ccChar* cmnd;
    /* 0x04 */ int recovery;
    /* 0x08 */ int cnt;
}; /* size 0xc */

class ccFlyFont {
public:
    /* 0x00 */ int color;
    /* 0x04 */ int cnt;
    /* 0x08 */ int num;
    /* 0x10 */ sceVu0FVECTOR pos;
    /* 0x20 */ char str[16];
    /* 0x30 */ int xofs;
    /* 0x34 */ float sx;
    /* 0x38 */ float sy;
}; /* size 0x40 */

extern ccChar* cmndPcRoot;
extern ccChar* cmndPcLast;
extern ccChar* cmndEneRoot;
extern ccChar* cmndEneLast;
extern ccChar* cmndObjRoot;
extern ccChar* cmndObjLast;
extern ccChar* cmndSortRoot;
extern ccChar* cmndTarget;
extern ccChar* cmndTargetPrev;
extern int cmndTargetPriNum;
extern ccRecoveryReq recoveryReq[16];
extern ccFlyFont flyFontCtrl[16];
extern char ffMissStr[5];

static int ccCheckTargetRange(ccChar* cmnd);
static int Int2StrFF(char* str, int r, int k);
int ccCalcTagPos(float (&pos)[4], int (&hv)[4], float* ofs);
ccChar* ccCheckTargetTypeId(int type, int id);

INCLUDE_ASM("asm/gcmn/nonmatchings/source/gamectrl", ccThGameCtrl__FP6ccTscb);
#ifdef NON_MATCHING
// Matches the compiler-only object; the linked build branches past the loop-alignment NOP
// while ccThGameCtrl is still an assembly placeholder.
// Records a character's distance and direction from the leader. The name is ours.
inline void SetCmndDist(ccChar* c, float dist, float dirc)
{
    c->cmndDist = dist;
    c->cmndDirc = dirc;
}

// Inserts each character within range into the distance-sorted list from the leader.
static void ccSortCmnd(ccChar* cmnd)
{
    class S {
    public:
        float dist;
        float dirc;
        sceVu0FVECTOR vec;
        sceVu0FVECTOR plpos;
    };
    S* s;
    ccPlayer* pl;
    ccChar* cmnds;
    ccChar* cmndn;

    pl = (ccPlayer*)ccPartyManager.memberChar[0];
    if (pl) {
        s = (S*)ccSys->spadAdrs;
        ccSys->spadAdrs += sizeof(S);
        sceVu0CopyVector(s->plpos, pl->posP);
        for (; cmnd; cmnd = cmnd->cmndLink) {
            if (cmnd == pl) {
                continue;
            }
            sceVu0CopyVector(s->vec, cmnd->posP);
            s->vec[0] -= s->plpos[0];
            s->vec[1] -= s->plpos[1];
            s->vec[2] = 0.0f;
            s->vec[3] = 1.0f;
            s->dist = sqrtf(sceVu0InnerProduct(s->vec, s->vec));
            s->dirc = atan2f(s->vec[1], s->vec[0]);
            SetCmndDist(cmnd, s->dist, s->dirc);
            if (s->dist <= 3000.0f) {
                if (!cmndSortRoot) {
                    cmndSortRoot = cmnd;
                    cmnd->cmndSort = 0;
                }
                else if (cmndSortRoot->cmndDist > s->dist) {
                    cmnd->cmndSort = cmndSortRoot;
                    cmndSortRoot = cmnd;
                }
                else {
                    cmnds = cmndSortRoot;
                    while (1) {
                        cmndn = cmnds->cmndSort;
                        if (!cmndn) {
                            cmnds->cmndSort = cmnd;
                            cmnd->cmndSort = 0;
                            break;
                        }
                        if (cmndn->cmndDist > s->dist) {
                            cmnds->cmndSort = cmnd;
                            cmnd->cmndSort = cmndn;
                            break;
                        }
                        cmnds = cmndn;
                    }
                }
            }
        }
        ccSys->spadAdrs = (unsigned int)s;
    }
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/gamectrl", ccSortCmnd__FP6ccChar);
#endif

#ifdef NON_MATCHING
// Control flow matches; retail allocates f to $s3 and the counters to $s0/$s1.
// Picks the next target in priority order: enemies, then objects, then party members.
// f selects whether the wider arc counts; f == 2 cycles to the next candidate.
static ccChar* ccSelectTarget(int f)
{
    ccCondition* con;
    ccChar* ct1[8];
    ccChar* ct2[8];
    int i;
    ccChar* cmnd;
    int ci1;
    int ci2;
    int tr;
    int cset;
    int fn;
    ccSpcChar* spc;
    int cia;
    int cn;

    if (ccCheckTarget(plw.pw)) {
        con = &plw.pw->condition;
        if (!con->dead && !con->sleep && !con->confusion && !con->charm && !con->paralysis) {
            for (i = 0; i < 8; i++) {
                ct1[i] = 0;
                ct2[i] = 0;
            }
            for (cmnd = cmndSortRoot, ci1 = 0, ci2 = 0; cmnd; cmnd = cmnd->cmndSort) {
                if (!cmnd->condition.dead) {
                    tr = ccCheckTargetRange(cmnd);
                    if (tr) {
                        cset = 1;
                        fn = cmnd->base->type;
                        if (fn & 0x700000F) {
                            if (game->inBattle) {
                                cset = 0;
                            }
                            if (game->field > 0 && game->field < 13) {
                                cset = 0;
                            }
                            if (cmnd->condition.confusion || cmnd->condition.charm || cmnd->condition.sleep || cmnd->condition.paralysis) {
                                cset = 0;
                            }
                            if (fn & 4) {
                                spc = (ccSpcChar*)cmnd;
                                if (spc->actNum == 12 || spc->actNum == 13 || spc->actNum == 14) {
                                    cset = 0;
                                }
                            }
                        }
                        else if (fn & 0xE0) {
                        }
                        else if (fn && (!game->inBattle || f < 2)) {
                            cset = 1;
                        }
                        if (cset) {
                            if (tr == 1) {
                                ct1[ci1++] = cmnd;
                            }
                            else if (tr == 2) {
                                ct2[ci2++] = cmnd;
                            }
                        }
                    }
                }
            }
            cn = ci1 + ci2;
            if (f == 2 && cn) {
                cmndTargetPriNum++;
                if (cmndTargetPriNum >= cn) {
                    cmndTargetPriNum = 0;
                }
            }
            cia = 0;
            {
                int i;

                for (i = 0; i < ci1; i++) {
                    if (ct1[i] && (ct1[i]->base->type & 0xE0)) {
                        if (cia >= cmndTargetPriNum) {
                            return ct1[i];
                        }
                        cia++;
                    }
                }
            }
            {
                int i;

                if (f) {
                    for (i = 0; i < ci2; i++) {
                        if (ct2[i] && (ct2[i]->base->type & 0xE0)) {
                            if (cia >= cmndTargetPriNum) {
                                return ct2[i];
                            }
                            cia++;
                        }
                    }
                }
            }
            {
                int i;

                for (i = 0; i < ci1; i++) {
                    if (ct1[i] && !(ct1[i]->base->type & 0x70000EF)) {
                        if (cia >= cmndTargetPriNum) {
                            return ct1[i];
                        }
                        cia++;
                    }
                }
            }
            {
                int i;

                if (f) {
                    for (i = 0; i < ci2; i++) {
                        if (ct2[i] && !(ct2[i]->base->type & 0x70000EF)) {
                            if (cia >= cmndTargetPriNum) {
                                return ct2[i];
                            }
                            cia++;
                        }
                    }
                }
            }
            {
                int i;

                for (i = 0; i < ci1; i++) {
                    if (ct1[i] && (ct1[i]->base->type & 0x700000F)) {
                        if (cia >= cmndTargetPriNum) {
                            return ct1[i];
                        }
                        cia++;
                    }
                }
            }
            {
                int i;

                if (f) {
                    for (i = 0; i < ci2; i++) {
                        if (ct2[i] && (ct2[i]->base->type & 0x700000F)) {
                            if (cia >= cmndTargetPriNum) {
                                return ct2[i];
                            }
                            cia++;
                        }
                    }
                }
            }
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/gamectrl", ccSelectTarget__Fi);
#endif

#ifdef NON_MATCHING
// The distance is loaded late and the 2.0 limit before the inBattle test.
// Returns 1 when cmnd is within the leader's targeting range and arc, 2 for the wider battle arc.
static int ccCheckTargetRange(ccChar* cmnd)
{
    int ret;
    ccCharBaseParam* plbase;
    ccCharBaseParam* base;
    ccPlayer* pl;

    ret = 0;
    pl = plw.pw;
    if (pl && cmnd) {
        plbase = pl->base;
        base = cmnd->base;
        if (checkCameraType() != 1) {
            float ds;
            float dircPl[4];
            float dirc;
            float rd;

            rd = 300.0f;
            if (game->inBattle) {
                if (cmnd->base->type & 0x8000) {
                    return 0;
                }
                if (!(cmnd->base->type & 0x78400EF)) {
                    rd = 60.0f;
                }
                else {
                    rd = 150.0f;
                }
            }
            if (cmnd->cmndDist <= 60.0f + plbase->width + base->width) {
                ret = 1;
            }
            else if (cmnd->cmndDist <= base->width + (rd + plbase->width)) {
                sceVu0CopyVector(dircPl, pl->dirc);
                dirc = 1.5707964f + (cmnd->cmndDirc - dircPl[2]);
                if (dirc > 3.1415927f) {
                    dirc -= 6.2831855f;
                }
                else if (dirc < -3.1415927f) {
                    dirc += 6.2831855f;
                }
                ds = 1.2f;
                if (dirc <= ds && dirc >= -ds) {
                    ret = 1;
                }
                else {
                    ds = 2.0f;
                    if (game->inBattle && dirc <= ds && dirc >= -ds) {
                        ret = 2;
                    }
                }
            }
        }
        else {
            float ds;
            float dircPl[4];
            float dirc;
            float rd;

            rd = 500.0f;
            if (game->inBattle) {
                if (cmnd->base->type & 0x8000) {
                    return 0;
                }
                if (!(cmnd->base->type & 0x78400EF)) {
                    rd = 60.0f;
                }
                else {
                    rd = 400.0f;
                }
            }
            else if (cmnd->base->type & 0x8001F00) {
                rd = 300.0f;
            }
            if (cmnd->cmndDist <= base->width + (rd + plbase->width)) {
                sceVu0CopyVector(dircPl, pl->dirc);
                dirc = 1.5707964f + (cmnd->cmndDirc - dircPl[2]);
                if (dirc > 3.1415927f) {
                    dirc -= 6.2831855f;
                }
                else if (dirc < -3.1415927f) {
                    dirc += 6.2831855f;
                }
                ds = 0.49f;
                if (dirc <= ds && dirc >= -ds) {
                    ret = 1;
                }
            }
        }
    }
    return ret;
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/gamectrl", ccCheckTargetRange__FP6ccChar);
#endif

// Appends cmnd to the command list for its character type.
void ccEntryCmnd(ccChar* cmnd)
{
    int ct;

    if (!ccCheckTarget(cmnd)) {
        ct = cmnd->base->type;
        if (ct & 7) {
            if (!cmndPcLast) {
                cmndPcRoot = cmnd;
            }
            else {
                cmndPcLast->cmndLink = cmnd;
            }
            cmndPcLast = cmnd;
        }
        else if (ct & 0xE0) {
            if (!cmndEneLast) {
                cmndEneRoot = cmnd;
            }
            else {
                cmndEneLast->cmndLink = cmnd;
            }
            cmndEneLast = cmnd;
        }
        else {
            if (!cmndObjLast) {
                cmndObjRoot = cmnd;
            }
            else {
                cmndObjLast->cmndLink = cmnd;
            }
            cmndObjLast = cmnd;
        }
        cmnd->cmndLink = 0;
    }
}

#ifdef NON_MATCHING
// Retail keeps the list cursor in $v1 and the loaded link in $a0; these are swapped here.
void ccDeleteCmnd(ccChar* cmnd)
{
    int ct;
    ccChar* cmndt;

    if (ccCheckTarget(cmnd)) {
        ct = cmnd->base->type;
        if (ct & 7) {
            cmndt = cmndPcRoot;
            if (cmndt == cmnd) {
                if (!(cmndPcRoot = cmnd->cmndLink)) {
                    cmndPcRoot = 0;
                    cmndPcLast = 0;
                }
            }
            else {
                for (; cmndt; cmndt = cmndt->cmndLink) {
                    if (cmndt->cmndLink == cmnd) {
                        cmndt->cmndLink = cmnd->cmndLink;
                        if (!cmndt->cmndLink) {
                            cmndPcLast = cmndt;
                        }
                        break;
                    }
                }
            }
        }
        else if (ct & 0xE0) {
            cmndt = cmndEneRoot;
            if (cmndt == cmnd) {
                if (!(cmndEneRoot = cmnd->cmndLink)) {
                    cmndEneRoot = 0;
                    cmndEneLast = 0;
                }
            }
            else {
                for (; cmndt; cmndt = cmndt->cmndLink) {
                    if (cmndt->cmndLink == cmnd) {
                        cmndt->cmndLink = cmnd->cmndLink;
                        if (!cmndt->cmndLink) {
                            cmndEneLast = cmndt;
                        }
                        break;
                    }
                }
            }
        }
        else {
            cmndt = cmndObjRoot;
            if (cmndt == cmnd) {
                if (!(cmndObjRoot = cmnd->cmndLink)) {
                    cmndObjRoot = 0;
                    cmndObjLast = 0;
                }
            }
            else {
                for (; cmndt; cmndt = cmndt->cmndLink) {
                    if (cmndt->cmndLink == cmnd) {
                        cmndt->cmndLink = cmnd->cmndLink;
                        if (!cmndt->cmndLink) {
                            cmndObjLast = cmndt;
                        }
                        break;
                    }
                }
            }
        }
        if (cmnd == cmndTarget) {
            ccChangeCmndTarget(0);
        }
    }
}
#else
INCLUDE_ASM("asm/gcmn/nonmatchings/source/gamectrl", ccDeleteCmnd__FP6ccChar);
#endif

void ccChangeCmndTarget(ccChar* cmnd)
{
    if (cmnd != cmndTarget) {
        cmndTargetPrev = cmndTarget;
        if (ccCheckTarget(cmnd)) {
            cmndTarget = cmnd;
        }
        else {
            cmndTarget = 0;
        }
    }
}

// Returns whether cmnd is in one of the command lists.
unsigned char ccCheckTarget(ccChar* cmnd)
{
    ccChar* cmndt;

    if (!cmnd) {
        return 0;
    }
    for (cmndt = cmndPcRoot; cmndt; cmndt = cmndt->cmndLink) {
        if (cmndt == cmnd) {
            return 1;
        }
    }
    for (cmndt = cmndEneRoot; cmndt; cmndt = cmndt->cmndLink) {
        if (cmndt == cmnd) {
            return 1;
        }
    }
    for (cmndt = cmndObjRoot; cmndt; cmndt = cmndt->cmndLink) {
        if (cmndt == cmnd) {
            return 1;
        }
    }
    return 0;
}

// Finds a listed character matching the type mask and id.
ccChar* ccCheckTargetTypeId(int type, int id)
{
    ccChar* cmnd;

    if (type & 7) {
        for (cmnd = cmndPcRoot; cmnd; cmnd = cmnd->cmndLink) {
            ccCharBaseParam* base = cmnd->base;

            if ((type & base->type) && base->id == id) {
                return cmnd;
            }
        }
    }
    if (type & 0xE0) {
        for (cmnd = cmndEneRoot; cmnd; cmnd = cmnd->cmndLink) {
            ccCharBaseParam* base = cmnd->base;

            if ((type & base->type) && base->id == id) {
                return cmnd;
            }
        }
    }
    if (type & ~0xE7) {
        for (cmnd = cmndObjRoot; cmnd; cmnd = cmnd->cmndLink) {
            ccCharBaseParam* base = cmnd->base;

            if ((type & base->type) && base->id == id) {
                return cmnd;
            }
        }
    }
    return 0;
}

// Returns the nearest character of the given types within lim whose death state matches dcon.
ccChar* ccSearchNearPerson(ccChar* ch, int type, int dcon, float lim)
{
    class S {
    public:
        float dist;
        float min;
        sceVu0FVECTOR pos;
        sceVu0FVECTOR vec;
    };
    ccChar* ret;
    S* s;
    ccChar* cmnd;
    ccPlayer* pl;
    ccCharBaseParam* b;
    ccCondition* con;

    s = (S*)ccSys->spadAdrs;
    ccSys->spadAdrs += sizeof(S);
    ret = 0;
    sceVu0CopyVector(s->pos, ch->posP);
    s->min = -1.0f;
    if (type & 1) {
        pl = (ccPlayer*)ccPartyManager.memberChar[0];
        if (pl) {
            b = pl->base;
            if (ccCheckTargetTypeId(b->type, b->id) && (dcon == 6 || (dcon == 0 && pl->condition.dead == 0) || (dcon == 2 && pl->condition.dead == 2))) {
                sceVu0CopyVector(s->vec, pl->posP);
                sceVu0SubVector(s->vec, s->vec, s->pos);
                s->vec[2] = 0.0f;
                s->vec[3] = 1.0f;
                s->dist = sqrtf(sceVu0InnerProduct(s->vec, s->vec));
                if (s->dist < lim && (s->min >= s->dist || s->min < 0.0f)) {
                    ret = pl;
                    s->min = s->dist;
                }
            }
        }
    }
    if (type & 6) {
        cmnd = cmndPcRoot;
        if (cmnd) {
            for (; cmnd; cmnd = cmnd->cmndLink) {
                b = cmnd->base;
                if ((type & b->type) && cmnd != ch && (dcon == 6 || (dcon == 0 && cmnd->condition.dead == 0) || (dcon == 2 && cmnd->condition.dead == 2))) {
                    sceVu0CopyVector(s->vec, cmnd->posP);
                    sceVu0SubVector(s->vec, s->vec, s->pos);
                    s->vec[2] = 0.0f;
                    s->vec[3] = 1.0f;
                    s->dist = sqrtf(sceVu0InnerProduct(s->vec, s->vec));
                    if (s->dist < lim && (s->min >= s->dist || s->min < 0.0f)) {
                        ret = cmnd;
                        s->min = s->dist;
                    }
                }
            }
        }
    }
    if (type & 0xE0) {
        for (cmnd = cmndEneRoot; cmnd; cmnd = cmnd->cmndLink) {
            b = cmnd->base;
            if ((type & b->type) && cmnd != ch && (dcon == 6 || (dcon == 0 && cmnd->condition.dead == 0) || (dcon == 2 && cmnd->condition.dead == 2))) {
                sceVu0CopyVector(s->vec, cmnd->posP);
                sceVu0SubVector(s->vec, s->vec, s->pos);
                s->vec[2] = 0.0f;
                s->vec[3] = 1.0f;
                s->dist = sqrtf(sceVu0InnerProduct(s->vec, s->vec));
                if (s->dist < lim && (s->min >= s->dist || s->min < 0.0f)) {
                    ret = cmnd;
                    s->min = s->dist;
                }
            }
        }
    }
    if (type & ~0xE7) {
        for (cmnd = cmndObjRoot; cmnd; cmnd = cmnd->cmndLink) {
            b = cmnd->base;
            if ((type & b->type) && cmnd != ch && (dcon == 6 || (dcon == 0 && cmnd->condition.dead == 0) || (dcon == 2 && cmnd->condition.dead == 2))) {
                sceVu0CopyVector(s->vec, cmnd->posP);
                sceVu0SubVector(s->vec, s->vec, s->pos);
                s->vec[2] = 0.0f;
                s->vec[3] = 1.0f;
                s->dist = sqrtf(sceVu0InnerProduct(s->vec, s->vec));
                if (s->dist < lim && (s->min >= s->dist || s->min < 0.0f)) {
                    ret = cmnd;
                    s->min = s->dist;
                }
            }
        }
    }
    if (!ret) {
        con = &ch->condition;
        if (con->charm || con->confusion) {
            ret = ch;
        }
    }
    ccSys->spadAdrs = (unsigned int)s;
    return ret;
}

// Returns whether any character of the given types with a matching death state is within lim; lim < 0 accepts any distance.
static int ccCheckInAreaCmnd(ccChar* ch, int type, int dcon, float lim)
{
    class S {
    public:
        float dist;
        sceVu0FVECTOR pos;
        sceVu0FVECTOR vec;
    };
    S* s;
    ccChar* cmnd;
    ccCharBaseParam* b;

    s = (S*)ccSys->spadAdrs;
    ccSys->spadAdrs += sizeof(S);
    sceVu0CopyVector(s->pos, ch->posP);
    if (type & 1) {
        cmnd = ccPartyManager.memberChar[0];
        if (cmnd) {
            b = cmnd->base;
            if (ccCheckTargetTypeId(b->type, b->id) && (dcon == 6 || (dcon == 0 && cmnd->condition.dead == 0) || (dcon == 2 && cmnd->condition.dead == 2))) {
                sceVu0CopyVector(s->vec, cmnd->posP);
                s->vec[0] -= s->pos[0];
                s->vec[1] -= s->pos[1];
                s->vec[2] = 0.0f;
                s->vec[3] = 1.0f;
                s->dist = sqrtf(sceVu0InnerProduct(s->vec, s->vec));
                if (lim < 0.0f || s->dist < lim) {
                    ccSys->spadAdrs = (unsigned int)s;
                    return 1;
                }
            }
        }
    }
    if ((type & 6) && cmndPcRoot) {
        for (cmnd = cmndPcRoot->cmndLink; cmnd; cmnd = cmnd->cmndLink) {
            b = cmnd->base;
            if ((type & b->type) && cmnd != ch && (dcon == 6 || (dcon == 0 && cmnd->condition.dead == 0) || (dcon == 2 && cmnd->condition.dead == 2))) {
                sceVu0CopyVector(s->vec, cmnd->posP);
                s->vec[0] -= s->pos[0];
                s->vec[1] -= s->pos[1];
                s->vec[2] = 0.0f;
                s->vec[3] = 1.0f;
                s->dist = sqrtf(sceVu0InnerProduct(s->vec, s->vec));
                if (lim < 0.0f || s->dist < lim) {
                    ccSys->spadAdrs = (unsigned int)s;
                    return 1;
                }
            }
        }
    }
    if (type & 0xE0) {
        for (cmnd = cmndEneRoot; cmnd; cmnd = cmnd->cmndLink) {
            b = cmnd->base;
            if ((type & b->type) && cmnd != ch && (dcon == 6 || (dcon == 0 && cmnd->condition.dead == 0) || (dcon == 2 && cmnd->condition.dead == 2))) {
                sceVu0CopyVector(s->vec, cmnd->posP);
                s->vec[0] -= s->pos[0];
                s->vec[1] -= s->pos[1];
                s->vec[2] = 0.0f;
                s->vec[3] = 1.0f;
                s->dist = sqrtf(sceVu0InnerProduct(s->vec, s->vec));
                if (lim < 0.0f || s->dist < lim) {
                    ccSys->spadAdrs = (unsigned int)s;
                    return 1;
                }
            }
        }
    }
    if (type & ~0xE7) {
        for (cmnd = cmndObjRoot; cmnd; cmnd = cmnd->cmndLink) {
            b = cmnd->base;
            if ((type & b->type) && cmnd != ch && (dcon == 6 || (dcon == 0 && cmnd->condition.dead == 0) || (dcon == 2 && cmnd->condition.dead == 2))) {
                sceVu0CopyVector(s->vec, cmnd->posP);
                s->vec[0] -= s->pos[0];
                s->vec[1] -= s->pos[1];
                s->vec[2] = 0.0f;
                s->vec[3] = 1.0f;
                s->dist = sqrtf(sceVu0InnerProduct(s->vec, s->vec));
                if (lim < 0.0f || s->dist < lim) {
                    ccSys->spadAdrs = (unsigned int)s;
                    return 1;
                }
            }
        }
    }
    ccSys->spadAdrs = (unsigned int)s;
    return 0;
}

// Returns 1 when the tag is on screen; with fl set, 2 when it is outside the inner margin.
int ccCalcTagPosChar(ccChar* cmnd, int (&hv)[4], float* ofs, int fl)
{
    class S {
    public:
        float pos[4];
        int hv[4];
    };
    S* s;
    int ret;

    s = (S*)ccSpadAlloc(sizeof(S));
    ret = 0;
    sceVu0CopyVector(s->pos, cmnd->pos);
    if (ccCalcTagPos(s->pos, s->hv, ofs)) {
        hv[0] = s->hv[0];
        hv[1] = s->hv[1];
        if (!fl) {
            if (s->hv[0] > -128 && s->hv[0] < 640 && s->hv[1] > -32 && s->hv[1] < 480) {
                ret = 1;
            }
        }
        else if (s->hv[0] > -20 && s->hv[0] < 532 && s->hv[1] > -16 && s->hv[1] < 464) {
            ret = 1;
        }
        else {
            ret = 2;
        }
    }
    ccSys->spadAdrs = (unsigned int)s;
    return ret;
}

// Projects pos + ofs to screen coordinates for a name tag; returns whether it is in front of the camera.
int ccCalcTagPos(float (&pos)[4], int (&hv)[4], float* ofs)
{
    int ret;

    ret = 0;
    sceVu0AddVector(pos, pos, ofs);
    pos[3] = 1.0f;
    sceVu0RotTransPers(hv, sysLayer.view->world_screen, pos, 0);
    if ((unsigned int)hv[2] < 0xFFFFFFF && hv[2] > 0) {
        hv[0] = hv[0] - 28672.0f;
        hv[0] /= 16;
        hv[1] -= 0x8000;
        hv[1] += 0xE00;
        hv[1] /= 16;
        ret = 1;
    }
    return ret;
}

void ccInitRecoveryReq()
{
    ccRecoveryReq* rr;
    int i;

    for (rr = recoveryReq, i = 0; i < 16; i++, rr++) {
        rr->cmnd = 0;
    }
}

void ccEntryRecoveryReq(ccChar* c, int r)
{
    ccRecoveryReq* rr;
    int i;

    for (rr = recoveryReq, i = 0; i < 16; i++, rr++) {
        if (!rr->cmnd) {
            rr->cmnd = c;
            rr->recovery = r;
            rr->cnt = 10;
            break;
        }
    }
}

void ccCtrlRecoveryReq()
{
    ccRecoveryReq* rr;
    int i;

    for (rr = recoveryReq, i = 0; i < 16; i++, rr++) {
        if (rr->cmnd) {
            if (ccCheckTarget(rr->cmnd) && !rr->cmnd->condition.dead) {
                rr->cnt--;
                if (rr->cnt <= 0) {
                    rr->cmnd->EntryAffect(rr->cmnd, 7, rr->recovery, 0, 0);
                    rr->cmnd = 0;
                }
            }
            else {
                rr->cmnd = 0;
            }
        }
    }
}

void ccInitFlyFont()
{
    ccFlyFont* ff;
    int i;

    for (ff = flyFontCtrl, i = 0; i < 16; i++, ff++) {
        ff->cnt = 0;
    }
}

void ccEntryFlyFontNum(int col, int num, float* pos, float x, float y, int xofs)
{
    ccFlyFont* ff;
    int i;

    for (ff = flyFontCtrl, i = 0; i < 16; i++, ff++) {
        if (!ff->cnt) {
            ff->cnt = 40;
            ff->color = col;
            if (num == -1) {
                strcpy(ff->str, ffMissStr);
            }
            else {
                ff->num = num;
                ff->str[0] = 0;
            }
            sceVu0CopyVector(ff->pos, pos);
            ff->pos[2] += 140.0f;
            ff->sx = x;
            ff->sy = y;
            ff->xofs = xofs;
            break;
        }
    }
}

// Scales a sprite and its center separately in x and y. The name is ours.
inline void ScaleOf(ccSprite* sp, float x, float y)
{
    sp->sx *= x;
    sp->sy *= y;
    sp->cx *= x;
    sp->cy *= y;
}

// Draws the floating damage numbers; t pauses their countdown.
void ccCtrlFlyFont(int t)
{
    class S {
    public:
        int hv[4];
    };
    S* s;
    ccFlyFont* ff;
    int i;
    int sn;

    s = (S*)ccSpadAlloc(sizeof(S));
    for (ff = flyFontCtrl, i = 0; i < 16; i++, ff++) {
        if (!ff->cnt) {
            continue;
        }
        if (!t) {
            ff->cnt--;
        }
        if (!ccCalcTagPos(ff->pos, s->hv, FZeroVector)) {
            continue;
        }
        s->hv[0] += ff->xofs;
        s->hv[1] += -(40 - ff->cnt) * 3 / 2;
        if (s->hv[0] > -64 && s->hv[0] < 576) {
            font->SetType(2);
            ScaleOf(font, ff->sx, ff->sy);
            font->SetColor(ff->color);
            font->SetPos(s->hv[0], s->hv[1]);
            if (ff->cnt < 20) {
                font->SetAlpha(ff->cnt * 128 / 20);
            }
            else {
                font->SetAlpha(0x80);
            }
            font->ctrl |= 0x10;
            if (!ff->str[0]) {
                sn = 4;
                if (ff->num < 10) {
                    sn = 1;
                }
                else if (ff->num < 100) {
                    sn = 2;
                }
                else if (ff->num < 1000) {
                    sn = 3;
                }
                font->MakeSignedNum(sn, ff->num);
            }
            else {
                font->MakePacketStr((char*)ff->str, 0);
            }
        }
    }
    ccSys->spadAdrs = (unsigned int)s;
}

// Writes r as fly-font digit glyphs, k digits wide; returns the length.
static int Int2StrFF(char* str, int r, int k)
{
    int i = 0;
    int f = 0;
    int digTbl[9] = { 0, 1, 10, 100, 1000, 10000, 100000, 1000000, 10000000 };
    int kk;
    int rr;

    if (r < 0) {
        r = -r;
        str[i++] = 0x37;
    }
    while (k) {
        kk = digTbl[k];
        rr = r / kk;
        if (f || rr || k == 1) {
            str[i++] = rr + 0x21;
            f = 1;
        }
        r -= rr * kk;
        k--;
    }
    str[i] = 0;
    return i;
}

// Glyph indices in the fly-font sheet; the strings have no terminator.
// Retail tables have eight-byte alignment.
#pragma align(8)
static const char ffstrLEVELDOWN[10] = { '1', '.', '2', '.', '1', ' ', '3', '4', '5', '6' };
static const char ffstrMISS[4] = { '+', ',', '-', '-' };
static const char ffstrEXP[3] = { '.', '/', '0' };
#pragma align

ccDamUprStr* ccEntryFlyFontNewExp(int col, int exp, float*, ccChar* ch)
{
    int i;
    char str[16];

    i = Int2StrFF(str, exp, 5);
    strcat(&str[i], ffstrEXP);
    return ccDamUprStr::AddStr(str, col, 3, ch, 1.0f, 1.0f);
}

ccDamUprStr* ccEntryFlyFontNewLevelDown(int col, float*, ccChar* ch)
{
    return ccDamUprStr::AddStr(ffstrLEVELDOWN, col, 3, ch, 1.0f, 1.0f);
}

ccDamUprStr* ccEntryFlyFontNewMiss(float*, ccChar* ch)
{
    return ccDamUprStr::AddStr(ffstrMISS, 0, 3, ch, 1.0f, 1.0f);
}

ccDamUprStr* ccEntryFlyFontNew(int col, int num, float*, ccChar* ch, float sx, float sy)
{
    char str[16];

    if (num == -1) {
        return ccDamUprStr::AddStr(ffstrMISS, 0, 3, ch, 1.0f, 1.0f);
    }
    Int2StrFF(str, num, 5);
    if (num >= 1000) {
        sy = sx = 1.6f;
    }
    else if (num >= 100) {
        sy = sx = 1.3f;
    }
    else {
        sy = sx = 1.0f;
    }
    return ccDamUprStr::AddStr(str, col, 3, ch, sx, sy);
}

