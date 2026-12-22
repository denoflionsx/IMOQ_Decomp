#line 2 "D:\\usr\\RpgUS\\prog\\source\\gamectrl.cpp"
#include "source/gamectrl.h"
#include "math.h"
#include "string.h"
#include "source/camera.h"
#include "source/common.h"
#include "source/loaddisp.h"
#include "source/mother.h"
#include "source/party.h"
#include "source/player.h"
#include "source/spcchar.h"
#ifndef VERSION_JP
#include "source/uprollstr.h"
#endif
#include "source/ccSaveData.h"
#include "source/event.h"
#include "source/gameover.h"
#include "source/menu.h"
#include "source/message.h"
#include "source/personal.h"
#include "source/skill.h"
#include "source/world_man.h"
#include "source/entctrl.h"
#include "source/sndlib.h"
#ifndef VERSION_US
#include "system/fade.h"
#endif
#include "system/system.h"
#include "system/font.h"
#include "system/sprite.h"
#include "system/syslayer.h"
#include "system/thread.h"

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

ccChar* cmndPcRoot;
ccChar* cmndPcLast;
ccChar* cmndEneRoot;
ccChar* cmndEneLast;
ccChar* cmndObjRoot;
ccChar* cmndObjLast;
ccChar* cmndSortRoot;
ccChar* cmndTarget;
ccChar* cmndTargetPrev;
int cmndTargetFix;
int cmndTargetPriNum;
int compulsionGameOver;
#ifndef VERSION_JP
int menuClrWait;
#endif

static int ccCheckTargetRange(ccChar* cmnd);
static int Int2StrFF(char* str, int r, int k);

static void ccSortCmnd(ccChar* cmnd);
static ccChar* ccSelectTarget(int f);
static int ccCheckInAreaCmnd(ccChar* ch, int type, int dcon, float lim);

#ifdef VERSION_US
#pragma stale_helper_args(a0, a1)
#endif

inline void ResetInBattle(ccGame* g)
{
    g->inBattle = 0;
    g->inBattleCnt = 0;
}

inline void OpenMenu(ccMenuCtrl* m, int n, int mode)
{
    m->openReqNum = n;
    m->mode = mode;
    m->firstTime = 1;
}

#ifdef VERSION_JP
enum { TargetMenuOffset = 0 };
#else
enum { TargetMenuOffset = 2 };
#endif

static inline void OpenTargetMenu(ccPlayer* player, int& command, int menu, int mode)
{
    OpenMenu(ccMenu, menu + TargetMenuOffset, mode);
    player->pauseSW = 1;
    command = 5;
}

#ifndef VERSION_JP
inline void SetSaveMapMode(ccSaveData* s, int n, char v)
{
    s->mapMode[n] = v;
}
#endif

static inline ccSpcChar* SpcChar(int n)
{
    return ccSpcManager.registry[n].charPtr;
}

static inline int ActDisable(ccCondition* c)
{
    return c->sleep | c->paralysis | c->confusion | c->charm;
}

void ccThGameCtrl(ccTscb* tsm)
{
    int cmndNum;
    ccChar* cmnd;
    ccPlayer* pl;
    int startCnt;
    int pow;
    int powOld;
    cmndNum = 0;

    startCnt = 0;
    pow = 0;

    tsm->name = "GAME CTRL";

    ccInitFlyFont();

    ccInitRecoveryReq();

#ifndef VERSION_JP
    worldman->townMapMode = saveData->GetMapMode(0);
    worldman->fieldMapMode = saveData->GetMapMode(1);
    worldman->dungeonMapMode = saveData->GetMapMode(2);
#endif

    cmndPcRoot = 0;
    cmndPcLast = 0;
    cmndEneRoot = 0;
    cmndEneLast = 0;
    cmndObjRoot = 0;
    cmndObjLast = 0;

    cmndTarget = 0;
    cmndTargetPrev = 0;
    cmndTargetFix = 0;
    cmndTargetPriNum = 0;

    cmndSortRoot = 0;

    compulsionGameOver = 0;
    do {
        tsm->Breath(1);
    } while (!(cmnd = ccPartyManager.GetMemberChar(0)));
    pl = (ccPlayer*)cmnd;
    for (;;) {
        tsm->Breath(1);

        if (checkPartyAnnihilation() || compulsionGameOver) {
            compulsionGameOver = 1;

#ifndef VERSION_JP
            SetPauseFlag(1, game);
#endif

            ccMenu->SetMenuForbid(1);
            SetPanelStatus(3, ccMenu);
            SetMapStatus(3, ccMenu);

#ifndef VERSION_JP
            ccMenu->CloseMenu();
            ccMsg->Close();
#endif
            {
                int i;
                ccSpcChar* ch;
#ifndef VERSION_JP
                int df;
#endif
                for (i = 0; i < 5; i++) {
                    ch = SpcChar(i);
                    if (ch) {
#ifdef VERSION_JP
                        ch->ManualModeAI(1);
                        ch->ai->SetRemoteCmd(0);
#else
                        df = ch->condition.dead;

                        if (df == 0 || df == 5) {
                            ch->ManualModeAI(1);
                            ch->ai->SetRemoteCmd(0);
                        }
#endif

                        ccDeleteCmnd(ch);
                    }
                }
            }

#ifndef VERSION_JP
            ccClearConditionAllEnemy();
#endif

            tsm->Breath(1);
            ccChat->CloseChat();
            ccChangeCmndTarget(0);

            ccSndGameOver();
            {
                ccTscb* tscbG;
#ifdef VERSION_US
                int i;
                ccSpcChar* ch;
                int df;
#elif defined(VERSION_KR) || defined(VERSION_PAL)
                int wcnt;
                int i;
                ccSpcChar* ch;
                int df;
#endif
                tscbG = ccStartThread(ccThGameOver, 0x21, 0x800);
                tscbG->param[0] = 0;

                SetStatus(6, game);

#if defined(VERSION_KR) || defined(VERSION_PAL)
                wcnt = 0;
#endif

                while (tscbG->param[0] <= 0) {
#ifndef VERSION_JP
#ifndef VERSION_US
                    if (wcnt++ == 20) {
                        compulsionGameOver = 2;
                    }
#endif
                    for (i = 0; i < 5; i++) {
                        ch = SpcChar(i);
                        if (ch && ccCheckTarget(ch)) {
                            df = ch->condition.dead;

                            if (df == 0 || df == 5) {
                                ch->ManualModeAI(1);
                                ch->ai->SetRemoteCmd(0);
                            }

                            ccDeleteCmnd(ch);
                        }
                    }

                    ccMenu->SetMenuForbid(1);
                    SetPanelStatus(3, ccMenu);
                    SetMapStatus(3, ccMenu);
#endif

                    tsm->Breath(1);
                }

#if defined(VERSION_KR) || defined(VERSION_PAL)
                compulsionGameOver = 2;
#endif

                game->InitScene();
                tsm->mask |= 1;
                ccDeleteAllThread();
                tsm->mask &= ~1;

                ccSys->SetClearColor(0);
                tsm->Breath(2);

                ccAddRequestFileListGameOver();

                tscbG->param[0] = 2;

                ccDeleteThread(tsm);
                for (;;) {
                    tsm->Breath(1);
                }
            }
        }

        ccCtrlRecoveryReq();

        cmndSortRoot = 0;

        ccSortCmnd(cmndPcRoot);
        ccSortCmnd(cmndEneRoot);
        ccSortCmnd(cmndObjRoot);

#ifdef VERSION_JP
        if (ccMenu->menu != 0x40) {
            ccCharBaseParam* b;
            int ib;
            int i;
            b = cmnd->base;
            if (ccCheckTargetTypeId(b->type, b->id)) {
                ib = 0;

                   for (i = 0; i < 3; i++) {
                       if (ccPartyManager.memberChar[i]) {
                           if (ccCheckInAreaCmnd(ccPartyManager.memberChar[i], 0xE0, 6, game->GetInBattleDist())) {
                               ib = 1;
                               break;
                           }
                       }
                   }
                game->SetInBattle(ib);
            }
            else {
                ResetInBattle(game);
            }
        }
#else
        if (ccMenu->menu != 0x42) {
            ccCharBaseParam* b;
            int ib;
            int i;
            b = cmnd->base;
            if (ccCheckTargetTypeId(b->type, b->id)) {
                ib = 0;

                if (game->inBattleDist < 0.0f && game->field > 0 && game->field <= 12) {
                    ib = 1;
                }
                else if (game->inBattleDist == -2.0f) {
                    ib = 1;
                }
                else {
                    for (i = 0; i < 3; i++) {
                        if (ccPartyManager.memberChar[i]) {
                            if (ccCheckInAreaCmnd(ccPartyManager.memberChar[i], 0xE0, 6, game->GetInBattleDist())) {
                                ib = 1;
                                break;
                            }
                        }
                    }
                }
                game->SetInBattle(ib);
            }
            else {
                ResetInBattle(game);
            }
        }
#endif

        if (ccCheckGtHackAnm()) {
            continue;
        }

#ifndef VERSION_JP
        if (menuClrWait > 0) {
            menuClrWait--;
            continue;
        }
#endif
        int an;

        if (ccSys->pad[0].push & saveData->assignPADmap) {
            if (eventMng->CheckOperate(13, 0)) {
                worldman->ChangeMapMode();

#ifndef VERSION_JP
                an = game->GetArea();
                switch (an) {
                case 0:
                    SetSaveMapMode(saveData, 0, worldman->townMapMode);
                    break;
                case 1:
                    SetSaveMapMode(saveData, 1, worldman->fieldMapMode);
                    break;
                case 2:
                    SetSaveMapMode(saveData, 2, worldman->dungeonMapMode);
                    break;
                }
#endif
            }
        }

        if (!ccPlayerMenuCheck()) {
            continue;
        }

        if (ccLoadDispCheck()) {
            continue;
        }

        if (startCnt < 5) {
            startCnt++;
            continue;
        }

        switch (cmndNum) {
        case 0:
            if (ccMenu->CheckMenuType() != -1) {
                break;
            }

            if ((ccMenu->openReqNum & 0xFFF) != 0x48 + TargetMenuOffset) {
                int f;
                ccCondition* con;
                int i;
                int fn;
                powOld = pow;
                pow = ccSys->pad[0].powL;
                if (!cmndTargetFix) {
                    if (ccCheckTarget(plw.pw) && ccSkillCheck(cmnd) < 2) {
                        f = 0;
                        if (!cmndTarget) {
                            cmndTargetPriNum = 0;
                        }
                        else if (pow >= 0x40 && powOld < 0x40) {
                            f = 2;
                        }
                        else {
                            f = 1;
                        }
                        ccChangeCmndTarget(ccSelectTarget(f));
                    }
                }
                else if (cmndTarget) {
                    cmndTargetPriNum = 0;
                    if (!ccCheckTarget(cmndTarget)) {
                        ccChangeCmndTarget(0);
                    }
                }

                if (!((ccSpcChar*)plw.pw)->CheckControlMode()) {
                    if (ccMenu->forbid) {
                        if (ccMenu->forbidChatExcept) {
                            if (ccSys->pad[0].push & saveData->assignPADchat) {
                                if (eventMng->CheckOperate(10, 0)) {
                                    cmndNum = 2;
                                    OpenMenu(ccMenu, 3, 0);
                                }
                            }
                        }
                        break;
                    }

#ifdef VERSION_JP
                    if (checkCameraType() == 1) {
                        break;
                    }

#endif
                    if (ccSys->pad[0].push & saveData->assignPADchat) {
                        if (eventMng->CheckOperate(10, 0)) {
                            cmndNum = 2;
                            OpenMenu(ccMenu, 3, 0);
                            break;
                        }
                    }

                    if (ccSys->pad[0].push & saveData->assignPADoption) {
                        if (eventMng->CheckOperate(12, 0)) {
                            cmndNum = 3;
                            OpenMenu(ccMenu, 0xC, 0);
                            break;
                        }
                    }

                    con = cmnd->GetCondition();
                    if (ActDisable(con)) {
#ifndef VERSION_JP
                        if (ccMenu->plAttack) {
                            ccMenu->plAttack = 0;
                            cmndTargetFix = 0;
                        }
#endif
                        break;
                    }

                    if (ccSys->pad[0].push & saveData->assignPADpersonal) {
                        if (eventMng->CheckOperate(11, 0)) {
                            cmndNum = 1;

                            switch (game->area) {
                            case 0:
                                i = 0;
                                break;
                            case 1:
                                an = game->GetField();
#ifdef VERSION_JP
                                if (an > 0 && an <= 12) {
#else
                                if ((an > 0 && an <= 12) || an == 0x43 || (an == 13 && !eventMng->CheckOperate(14, 0))) {
#endif
                                    i = 2;
                                }
                                else {
                                    i = 1;
                                }
                                break;
                            case 2:
                                if (worldman->GetDungeonType() == 8 || worldman->GetDungeonType() == 9) {
                                    i = 1;
                                }
                                else {
                                    i = 2;
                                }
                                break;
                            }
                            OpenMenu(ccMenu, i, 0);
                            break;
                        }
                    }

                    if (con->dead) {
#ifndef VERSION_JP
                        if (ccMenu->plAttack) {
                            ccMenu->plAttack = 0;
                            cmndTargetFix = 0;
                        }
#endif
                        break;
                    }

                    if (ccSys->pad[0].push & saveData->assignPADaction) {
                        if (eventMng->CheckOperate(9, 0)) {
                            if (!cmndTarget) {
                                cmndNum = 0;
                                pl->pauseSW = 0;
                                break;
                            }
                            fn = cmndTarget->base->type;

                            if (fn & 0x6) {
                                if (game->area == 0) {
                                    OpenMenu(ccMenu, 0x13 + TargetMenuOffset, 1);
                                }
                                else {
                                    OpenMenu(ccMenu, 0x13 + TargetMenuOffset, 0);
                                }
                                pl->pauseSW = 1;
                                cmndNum = 5;
                            }
                            else if (fn & 0x8) {
                                OpenTargetMenu(pl, cmndNum, 0x14, 1);
                            }
                            else if (fn & 0x10) {
                                OpenTargetMenu(pl, cmndNum, 0x15, 1);
                            }
                            else if (fn & 0xD00) {
                                OpenTargetMenu(pl, cmndNum, 0x16, 1);
                            }
                            else if (fn & 0x200) {
                                OpenTargetMenu(pl, cmndNum, 0x18, 1);
                            }
                            else if (fn & 0x1000) {
                                OpenTargetMenu(pl, cmndNum, 0x17, 1);
                            }
                            else if (fn & 0x8000000) {
                                OpenTargetMenu(pl, cmndNum, 0x19, 1);
                            }
                            else if (fn & 0x2000) {
                                OpenTargetMenu(pl, cmndNum, 0x1A, 1);
                            }
                            else if (fn & 0x4000) {
                                OpenTargetMenu(pl, cmndNum, 0x101E, 1);
                            }
                            else if (fn & 0x8000) {
                                OpenTargetMenu(pl, cmndNum, 0x101F, 1);
                            }
                            else if (fn & 0x10000) {
                                OpenTargetMenu(pl, cmndNum, 0x1020, 1);
                            }
                            else if (fn & 0x20000) {
                                OpenTargetMenu(pl, cmndNum, 0x1021, 1);
                            }
                            else if (fn & 0x40000) {
                                OpenTargetMenu(pl, cmndNum, 0x1022, 1);
                            }
                            else if (fn & 0x80000) {
                                OpenTargetMenu(pl, cmndNum, 0x1023, 1);
                            }
                            else if (fn & 0x100000) {
                                OpenTargetMenu(pl, cmndNum, 0x1024, 1);
                            }
                            else if (fn & 0x200000) {
                                OpenTargetMenu(pl, cmndNum, 0x1025, 1);
                            }
                            else if (fn & 0x400000) {
                                OpenTargetMenu(pl, cmndNum, 0x26, 0);
                            }
                            else if (fn & 0x800000) {
                                OpenTargetMenu(pl, cmndNum, 0x1029, 1);
                            }
                            else if (fn & 0x4000000) {
                                OpenTargetMenu(pl, cmndNum, 0x2A, 1);
                            }
                            else if (fn & 0x2000000) {
                                OpenTargetMenu(pl, cmndNum, 0x2B, 1);
                            }
                            else if (fn & 0x1000000) {
                                OpenTargetMenu(pl, cmndNum, 0x2C, 1);
                            }

#if defined(VERSION_KR) || defined(VERSION_PAL)
                            else if (fn & 0x10000000) {
                                OpenTargetMenu(pl, cmndNum, 0x58, 1);
                            }
#endif

                            else if (fn & 0xE0) {
                                if (!ccSkillCheck(cmnd)) {
                                    ccSkillRequest(cmnd, cmndTarget, 1);
                                    SetPlAttack(1, ccMenu);
                                    cmndTargetFix = 1;
                                }
                                cmndNum = 0;
                            }
                        }
                    }

                    if (ccMenu->plAttack) {
                        if (ccSkillCheck(cmnd) != 1) {
                            ccMenu->plAttack = 0;
                            cmndTargetFix = 0;
                        }
                    }
                }
            }
            break;
        case 1:
        case 2:
        case 3:

        case 4:

            cmndNum = 5;

        case 5: {
            int ct;
            switch (ct = ccMenu->CheckMenuType()) {
            case -1:
                cmndNum = 0;
                pl->pauseSW = 0;
                break;
            }
            break;
        }
        }
    }
}

inline void SetCmndDist(ccChar* c, float dist, float dirc)
{
    c->cmndDist = dist;
    c->cmndDirc = dirc;
}

// Sorted by distance from the leader; in range only
static void ccSortCmnd(ccChar* cmnd)
{
    class S {
    public:
        float dist;
        float dirc;
        sceVu0FVECTOR pos;
        sceVu0FVECTOR posPl;
    };
    ccPlayer* pl;
    S* s;
    ccChar* cmnds;
    ccChar* cmndn;
    if ((pl = (ccPlayer*)ccPartyManager.GetMemberChar(0)) != 0) {
        s = (S*)ccSpadAlloc(sizeof(S));

        sceVu0CopyVector(s->posPl, pl->posP);
        while (cmnd) {
            if (cmnd != pl) {
                sceVu0CopyVector(s->pos, cmnd->posP);
                s->pos[0] -= s->posPl[0];
                s->pos[1] -= s->posPl[1];
                s->pos[2] = 0.0f;
                s->pos[3] = 1.0f;
                s->dist = sqrtf(sceVu0InnerProduct(s->pos, s->pos));
                s->dirc = atan2f(s->pos[1], s->pos[0]);
                SetCmndDist(cmnd, s->dist, s->dirc);

                if (s->dist <= 3000.0f) {
                    cmnds = cmndSortRoot;
                    if (!cmnds) {
                        cmndSortRoot = cmnd;
                        cmnd->cmndSort = 0;
                    }
                    else if (cmnds->cmndDist > s->dist) {
                        cmnd->cmndSort = cmnds;
                        cmndSortRoot = cmnd;
                    }
                    else {
                        while (1) {
                            cmndn = cmnds->GetCmndSort();
                            if (!cmndn) {
                                cmnds->cmndSort = cmnd;
                                cmnd->cmndSort = 0;
                                break;
                            }
                            else if (cmndn->cmndDist > s->dist) {
                                cmnds->cmndSort = cmnd;
                                cmnd->cmndSort = cmndn;
                                break;
                            }
                            cmnds = cmndn;
                        }
                    }
                }
            }
            cmnd = cmnd->cmndLink;
        }

        ccSys->spadAdrs = (upointer)s;
    }
}

inline ccSpcChar* SpcCharOf(ccChar* c)
{
    return (ccSpcChar*)c;
}

// Enemies, objects, then party; f widens the arc; 2 cycles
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
#ifndef VERSION_JP
    ccSpcChar* spc;
#endif
    int cia;
    int cn;
    if (ccCheckTarget(plw.pw)) {
        con = plw.pw->GetCondition();
        if (!con->dead && !con->sleep && !con->confusion && !con->charm && !con->paralysis) {
            for (i = 0; i < 8; i++) {
                ct1[i] = 0;
                ct2[i] = 0;
            }
            cmnd = cmndSortRoot;
            ci1 = 0;
            ci2 = 0;
            while (cmnd) {
                if (!cmnd->condition.dead) {
                    tr = ccCheckTargetRange(cmnd);
                    if (tr) {
                        cset = 1;
#if defined(VERSION_KR) || defined(VERSION_PAL)
                        if (cmnd->base->type & 0x700000F) {
                            if (InBattle(game) != 0) {
                                cset = 0;
                            }

                            if (game->field > 0 && game->field < 13) {
                                cset = 0;
                            }

                            if (cmnd->condition.confusion || cmnd->condition.charm || cmnd->condition.sleep || cmnd->condition.paralysis) {
                                cset = 0;
                            }

                            if (cmnd->base->type & 4) {
                                spc = SpcCharOf(cmnd);

                                if (spc->actNum == 12 || spc->actNum == 13 || spc->actNum == 14) {
                                    cset = 0;
                                }
                            }
                        }
                        else if (cmnd->base->type & 0xE0) {
                            // FAKEMATCH
                            cset = 1;
                        }
                        else if (cmnd->base->type) {
                            if (!game->inBattle || f < 2) {
                                cset = 1;
                            }
                        }
#else
                        if ((fn = TypeOf(cmnd)) & 0x700000F) {
                            if (game->inBattle) {
                                cset = 0;
                            }

                            cn = game->field;
                            if (cn > 0 && cn < 13) {
                                cset = 0;
                            }

                            if (cmnd->condition.confusion || cmnd->condition.charm || cmnd->condition.sleep || cmnd->condition.paralysis) {
                                cset = 0;
                            }

#ifdef VERSION_US
                            if (fn & 4) {
                                spc = SpcCharOf(cmnd);

                                if (spc->actNum == 12 || spc->actNum == 13 || spc->actNum == 14) {
                                    cset = 0;
                                }
                            }
#endif
                        }
                        else if (fn & 0xE0) {
                            // FAKEMATCH
                            cset = 1;
                        }
                        else if (fn) {
                            if (!InBattle(game) || f < 2) {
                                cset = 1;
                            }
                        }
#endif
                        if (cset) {
                            if (tr == 1) {
                                ct1[ci1] = cmnd;
                                ci1++;
                            }
                            else if (tr == 2) {
                                ct2[ci2] = cmnd;
                                ci2++;
                            }
                        }
                    }
                }
                cmnd = cmnd->cmndSort;
            }

#if defined(VERSION_KR) || defined(VERSION_PAL)
            {
                cn = ci1 + ci2;
                if (f == 2 && cn) {
                    cmndTargetPriNum++;
                    if (cmndTargetPriNum >= cn) {
                        cmndTargetPriNum = 0;
                    }
                }
            }
#else
            cn = ci1 + ci2;
            if (f == 2 && cn) {
                cmndTargetPriNum++;
                if (cmndTargetPriNum >= cn) {
                    cmndTargetPriNum = 0;
                }
            }
#endif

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
                    if (ct1[i] && !(TypeOf(ct1[i]) & 0x70000EF)) {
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
                        if (ct2[i] && !(TypeOf(ct2[i]) & 0x70000EF)) {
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
                    if (ct1[i] && (TypeOf(ct1[i]) & 0x700000F)) {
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
                        if (ct2[i] && (TypeOf(ct2[i]) & 0x700000F)) {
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

// Returns 1 in range and arc, 2 in the wider battle arc
#if defined(VERSION_US) || defined(VERSION_JP)
#pragma opt_lifetimes on
#endif
static int ccCheckTargetRange(ccChar* cmnd)
{
    int ret;
    ccPlayer* pl;
    ccCharBaseParam* plbase;
    ccCharBaseParam* base;
    ret = 0;

    if (plw.pw && cmnd) {
        pl = plw.pw;
        plbase = pl->GetBaseParam();
        base = cmnd->GetBaseParam();

#ifdef VERSION_JP
        float ds;
        sceVu0FVECTOR dircPl;
        float dirc;
        float rd;
        ds = 250.0f;
        if (game->inBattle) {
            if (!(cmnd->base->type & 0x78400EF)) {
                ds = 60.0f;
            }
            else {
                ds = 150.0f;
            }
        }

        if ((rd = cmnd->GetCmndDist()) <= 60.0f + plbase->width + base->width) {
            ret = 1;
        }
        else if (rd <= base->width + (ds + plbase->width)) {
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
            else if (game->inBattle) {
                ds = 2.0f;
                if (dirc <= ds && dirc >= -ds) {
                    ret = 2;
                }
            }
        }
#else
        if (checkCameraType() != 1) {
            float ds;
            sceVu0FVECTOR dircPl;
            float dirc;
            float rd;
            ds = 300.0f;
            if (game->inBattle) {
                if (cmnd->base->type & 0x8000) {
                    return 0;
                }
                if (!(cmnd->base->type & 0x78400EF)) {
                    ds = 60.0f;
                }
                else {
                    ds = 150.0f;
                }
            }

#ifdef VERSION_US
            if ((rd = cmnd->GetCmndDist()) <= 60.0f + plbase->width + base->width) {
                ret = 1;
            }
            else if (rd <= base->width + (ds + plbase->width)) {
#else
            if (cmnd->cmndDist <= 60.0f + plbase->width + base->width) {
                ret = 1;
            }
            else if (cmnd->cmndDist <= base->width + (ds + plbase->width)) {
#endif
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
                else if (game->inBattle) {
                    ds = 2.0f;
                    if (dirc <= ds && dirc >= -ds) {
                        ret = 2;
                    }
                }
            }
        }
        else {
            float ds;
            sceVu0FVECTOR dircPl;
            float dirc;
            float rd;
            ds = 500.0f;
            if (game->inBattle) {
                if (cmnd->base->type & 0x8000) {
                    return 0;
                }
                if (!(cmnd->base->type & 0x78400EF)) {
                    ds = 60.0f;
                }
                else {
                    ds = 400.0f;
                }
            }

#ifdef VERSION_US
            else if (cmnd->base->type & 0x8001F00) {
                ds = 300.0f;
            }
#else
            else if (cmnd->base->type & 0x18001F00) {
                ds = 300.0f;
            }
#endif

            if ((rd = cmnd->GetCmndDist()) <= base->width + (ds + plbase->width)) {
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
#endif
    }

    return ret;
}

#if defined(VERSION_US) || defined(VERSION_JP)
#pragma opt_lifetimes reset
#endif

void ccEntryCmnd(ccChar* cmnd)
{
    int ct;
    if (!ccCheckTarget(cmnd)) {
        ct = cmnd->GetType();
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

inline void SetCmndLink(ccChar* c, ccChar* link)
{
    c->cmndLink = link;
}

void ccDeleteCmnd(ccChar* cmnd)
{
    ccChar* cmndt;
    int ct;

    if (ccCheckTarget(cmnd)) {
        ct = cmnd->GetType();
        if (ct & 7) {
            if ((cmndt = cmndPcRoot) == cmnd) {
                if (!(cmndPcRoot = cmnd->cmndLink)) {
                    cmndPcRoot = 0;
                    cmndPcLast = 0;
                }
            }
            else {
                while (cmndt) {
                    if (cmndt->cmndLink == cmnd) {
                        SetCmndLink(cmndt, cmnd->cmndLink);
                        if (!cmndt->GetCmndLink()) {
                            cmndPcLast = cmndt;
                        }
                        break;
                    }
                    cmndt = cmndt->cmndLink;
                }
            }
        }
        else if (ct & 0xE0) {
            if ((cmndt = cmndEneRoot) == cmnd) {
                if (!(cmndEneRoot = cmnd->cmndLink)) {
                    cmndEneRoot = 0;
                    cmndEneLast = 0;
                }
            }
            else {
                while (cmndt) {
                    if (cmndt->cmndLink == cmnd) {
                        SetCmndLink(cmndt, cmnd->cmndLink);
                        if (!cmndt->GetCmndLink()) {
                            cmndEneLast = cmndt;
                        }
                        break;
                    }
                    cmndt = cmndt->cmndLink;
                }
            }
        }
        else {
            if ((cmndt = cmndObjRoot) == cmnd) {
                if (!(cmndObjRoot = cmnd->cmndLink)) {
                    cmndObjRoot = 0;
                    cmndObjLast = 0;
                }
            }
            else {
                while (cmndt) {
                    if (cmndt->cmndLink == cmnd) {
                        SetCmndLink(cmndt, cmnd->cmndLink);
                        if (!cmndt->GetCmndLink()) {
                            cmndObjLast = cmndt;
                        }
                        break;
                    }
                    cmndt = cmndt->cmndLink;
                }
            }
        }
        if (cmnd == cmndTarget) {
            ccChangeCmndTarget(0);
        }
    }
}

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

// Whether cmnd is in a command list
unsigned char ccCheckTarget(ccChar* cmnd)
{
    ccChar* cmndt;

    if (!cmnd) {
        return 0;
    }

    cmndt = cmndPcRoot;
    while (cmndt) {
        if (cmndt == cmnd) {
            return 1;
        }
        cmndt = cmndt->cmndLink;
    }

    cmndt = cmndEneRoot;
    while (cmndt) {
        if (cmndt == cmnd) {
            return 1;
        }
        cmndt = cmndt->cmndLink;
    }

    cmndt = cmndObjRoot;
    while (cmndt) {
        if (cmndt == cmnd) {
            return 1;
        }
        cmndt = cmndt->cmndLink;
    }

    return 0;
}

ccChar* ccCheckTargetTypeId(int type, int id)
{
    ccChar* cmnd;

    if (type & 7) {
        cmnd = cmndPcRoot;
        while (cmnd) {
            ccCharBaseParam* base;
            if (type & (base = cmnd->GetBaseParam())->type) {
                if (base->id == id) {
                    return cmnd;
                }
            }
            cmnd = cmnd->cmndLink;
        }
    }

    if (type & 0xE0) {
        cmnd = cmndEneRoot;
        while (cmnd) {
            ccCharBaseParam* base;
            if (type & (base = cmnd->GetBaseParam())->type) {
                if (base->id == id) {
                    return cmnd;
                }
            }
            cmnd = cmnd->cmndLink;
        }
    }

    if (type & ~0xE7) {
        cmnd = cmndObjRoot;
        while (cmnd) {
            ccCharBaseParam* base;
            if (type & (base = cmnd->GetBaseParam())->type) {
                if (base->id == id) {
                    return cmnd;
                }
            }
            cmnd = cmnd->cmndLink;
        }
    }

    return 0;
}

// Nearest of type within lim; dcon is the required death state
ccChar* ccSearchNearPerson(ccChar* ch, int type, int dcon, float lim)
{
    class S {
    public:
        float dist;
        float distm;
        sceVu0FVECTOR pos0;
        sceVu0FVECTOR pos1;
    };
    S* s;
    ccChar* cmnd;
    ccChar* ret;
    ccPlayer* pl;
    ccCharBaseParam* b;
    ccCondition* con;
    s = (S*)ccSpadAlloc(sizeof(S));

    ret = 0;

    sceVu0CopyVector(s->pos0, ch->posP);

    s->distm = -1.0f;

    if (type & 1) {
        if ((pl = (ccPlayer*)ccPartyManager.GetMemberChar(0)) != 0) {
            b = pl->base;
            if (ccCheckTargetTypeId(b->type, b->id)) {
                if (dcon == 6 || (dcon == 0 && pl->condition.dead == 0) || (dcon == 2 && pl->condition.dead == 2)) {
                    sceVu0CopyVector(s->pos1, pl->posP);
                    sceVu0SubVector(s->pos1, s->pos1, s->pos0);
                    s->pos1[2] = 0.0f;
                    s->pos1[3] = 1.0f;
                    s->dist = sqrtf(sceVu0InnerProduct(s->pos1, s->pos1));
                    if (s->dist < lim && (s->distm >= s->dist || s->distm < 0.0f)) {
                        ret = pl;
                        s->distm = s->dist;
                    }
                }
            }
        }
    }

    if (type & 6) {
        if (cmndPcRoot) {
            cmnd = cmndPcRoot;

            while (cmnd) {
                if ((type & (b = cmnd->base)->type) && cmnd != ch) {
                    if (dcon == 6 || (dcon == 0 && cmnd->condition.dead == 0) || (dcon == 2 && cmnd->condition.dead == 2)) {
                        sceVu0CopyVector(s->pos1, cmnd->posP);
                        sceVu0SubVector(s->pos1, s->pos1, s->pos0);
                        s->pos1[2] = 0.0f;
                        s->pos1[3] = 1.0f;
                        s->dist = sqrtf(sceVu0InnerProduct(s->pos1, s->pos1));
                        if (s->dist < lim && (s->distm >= s->dist || s->distm < 0.0f)) {
                            ret = cmnd;
                            s->distm = s->dist;
                        }
                    }
                }
                cmnd = cmnd->cmndLink;
            }
        }
    }

    if (type & 0xE0) {
        cmnd = cmndEneRoot;
        while (cmnd) {
            if ((type & (b = cmnd->base)->type) && cmnd != ch) {
                if (dcon == 6 || (dcon == 0 && cmnd->condition.dead == 0) || (dcon == 2 && cmnd->condition.dead == 2)) {
                    sceVu0CopyVector(s->pos1, cmnd->posP);
                    sceVu0SubVector(s->pos1, s->pos1, s->pos0);
                    s->pos1[2] = 0.0f;
                    s->pos1[3] = 1.0f;
                    s->dist = sqrtf(sceVu0InnerProduct(s->pos1, s->pos1));
                    if (s->dist < lim && (s->distm >= s->dist || s->distm < 0.0f)) {
                        ret = cmnd;
                        s->distm = s->dist;
                    }
                }
            }
            cmnd = cmnd->cmndLink;
        }
    }

    if (type & ~0xE7) {
        cmnd = cmndObjRoot;
        while (cmnd) {
            if ((type & (b = cmnd->base)->type) && cmnd != ch) {
                if (dcon == 6 || (dcon == 0 && cmnd->condition.dead == 0) || (dcon == 2 && cmnd->condition.dead == 2)) {
                    sceVu0CopyVector(s->pos1, cmnd->posP);
                    sceVu0SubVector(s->pos1, s->pos1, s->pos0);
                    s->pos1[2] = 0.0f;
                    s->pos1[3] = 1.0f;
                    s->dist = sqrtf(sceVu0InnerProduct(s->pos1, s->pos1));
                    if (s->dist < lim && (s->distm >= s->dist || s->distm < 0.0f)) {
                        ret = cmnd;
                        s->distm = s->dist;
                    }
                }
            }
            cmnd = cmnd->cmndLink;
        }
    }

    if (!ret) {
        con = ch->GetCondition();
        if (con->charm || con->confusion) {
            ret = ch;
        }
    }

    ccSys->spadAdrs = (upointer)s;

    return ret;
}

// lim < 0 accepts any distance
static int ccCheckInAreaCmnd(ccChar* ch, int type, int dcon, float lim)
{
    class S {
    public:
        float dist;
        sceVu0FVECTOR pos0;
        sceVu0FVECTOR pos1;
    };
    S* s;
    ccChar* cmnd;
    ccCharBaseParam* b;
    s = (S*)ccSpadAlloc(sizeof(S));

    sceVu0CopyVector(s->pos0, ch->posP);

    if (type & 1) {
        if ((cmnd = ccPartyManager.GetMemberChar(0)) != 0) {
            b = cmnd->base;
            if (ccCheckTargetTypeId(b->type, b->id)) {
                if (dcon == 6 || (dcon == 0 && cmnd->condition.dead == 0) || (dcon == 2 && cmnd->condition.dead == 2)) {
                    sceVu0CopyVector(s->pos1, cmnd->posP);
                    s->pos1[0] -= s->pos0[0];
                    s->pos1[1] -= s->pos0[1];
                    s->pos1[2] = 0.0f;
                    s->pos1[3] = 1.0f;
                    s->dist = sqrtf(sceVu0InnerProduct(s->pos1, s->pos1));
                    if (lim < 0.0f || s->dist < lim) {
                        ccSys->spadAdrs = (upointer)s;
                        return 1;
                    }
                }
            }
        }
    }

    if (type & 6) {
        if (cmndPcRoot) {
            cmnd = cmndPcRoot->cmndLink;
            while (cmnd) {
                if ((type & (b = cmnd->base)->type) && cmnd != ch) {
                    if (dcon == 6 || (dcon == 0 && cmnd->condition.dead == 0) || (dcon == 2 && cmnd->condition.dead == 2)) {
                        sceVu0CopyVector(s->pos1, cmnd->posP);
                        s->pos1[0] -= s->pos0[0];
                        s->pos1[1] -= s->pos0[1];
                        s->pos1[2] = 0.0f;
                        s->pos1[3] = 1.0f;
                        s->dist = sqrtf(sceVu0InnerProduct(s->pos1, s->pos1));
                        if (lim < 0.0f || s->dist < lim) {
                            ccSys->spadAdrs = (upointer)s;
                            return 1;
                        }
                    }
                }
                cmnd = cmnd->cmndLink;
            }
        }
    }

    if (type & 0xE0) {
        cmnd = cmndEneRoot;
        while (cmnd) {
            if ((type & (b = cmnd->base)->type) && cmnd != ch) {
                if (dcon == 6 || (dcon == 0 && cmnd->condition.dead == 0) || (dcon == 2 && cmnd->condition.dead == 2)) {
                    sceVu0CopyVector(s->pos1, cmnd->posP);
                    s->pos1[0] -= s->pos0[0];
                    s->pos1[1] -= s->pos0[1];
                    s->pos1[2] = 0.0f;
                    s->pos1[3] = 1.0f;
                    s->dist = sqrtf(sceVu0InnerProduct(s->pos1, s->pos1));
                    if (lim < 0.0f || s->dist < lim) {
                        ccSys->spadAdrs = (upointer)s;
                        return 1;
                    }
                }
            }
            cmnd = cmnd->cmndLink;
        }
    }

    if (type & ~0xE7) {
        cmnd = cmndObjRoot;
        while (cmnd) {
            if ((type & (b = cmnd->base)->type) && cmnd != ch) {
                if (dcon == 6 || (dcon == 0 && cmnd->condition.dead == 0) || (dcon == 2 && cmnd->condition.dead == 2)) {
                    sceVu0CopyVector(s->pos1, cmnd->posP);
                    s->pos1[0] -= s->pos0[0];
                    s->pos1[1] -= s->pos0[1];
                    s->pos1[2] = 0.0f;
                    s->pos1[3] = 1.0f;
                    s->dist = sqrtf(sceVu0InnerProduct(s->pos1, s->pos1));
                    if (lim < 0.0f || s->dist < lim) {
                        ccSys->spadAdrs = (upointer)s;
                        return 1;
                    }
                }
            }
            cmnd = cmnd->cmndLink;
        }
    }

    ccSys->spadAdrs = (upointer)s;
    return 0;
}

// Returns 1 on screen; with fl, 2 outside the inner margin
int ccCalcTagPosChar(ccChar* cmnd, sceVu0IVECTOR& hv, float* ofs, int fl)
{
    class S {
    public:
        sceVu0FVECTOR pos;
        sceVu0IVECTOR hv;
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

    ccSys->spadAdrs = (upointer)s;
    return ret;
}

// Tag screen position; returns 0 behind the camera
int ccCalcTagPos(sceVu0FVECTOR& pos, sceVu0IVECTOR& hv, float* ofs)
{
    int ret;
    ret = 0;

    sceVu0AddVector(pos, pos, ofs);
    pos[3] = 1.0f;
    sceVu0RotTransPers(hv, sysLayer.view->world_screen, pos, 0);

    if ((unsigned int)hv[2] < 0xFFFFFFF && hv[2] > 0) {
#ifdef VERSION_US
        hv[0] = hv[0] - 28672.0f;
#else
        hv[0] -= (2048.0f - LAYER_W / 2.0f) * 16.0f;
#endif
        hv[0] /= 16;
        hv[1] -= 0x8000;
        hv[1] += 0xE00;
        hv[1] /= 16;
        ret = 1;
    }
    return ret;
}

static ccRecoveryReq recoveryReq[16];

void ccInitRecoveryReq()
{
    ccRecoveryReq* rr;
    int i;

    rr = recoveryReq;
    for (i = 0; i < 16; i++, rr++) {
        rr->cmnd = 0;
    }
}

void ccEntryRecoveryReq(ccChar* c, int r)
{
    ccRecoveryReq* rr;
    int i;

    rr = recoveryReq;
    for (i = 0; i < 16; i++, rr++) {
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
    rr = recoveryReq;
    for (i = 0; i < 16; i++, rr++) {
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

static ccFlyFont flyFontCtrl[16];

void ccInitFlyFont()
{
    ccFlyFont* ff;
    int i;

    ff = flyFontCtrl;
    for (i = 0; i < 16; i++, ff++) {
        ff->cnt = 0;
    }
}

#ifdef VERSION_JP
void ccEntryFlyFont(int col, char* str, float* pos, float x, float y, int xofs)
{
    ccFlyFont* ff;
    int i;
    ff = flyFontCtrl;
    for (i = 0; i < 16; i++, ff++) {
        if (!ff->cnt) {
            ff->cnt = 40;
            ff->color = col;
            strcpy(ff->str, str);
            sceVu0CopyVector(ff->pos, pos);
            ff->pos[2] += 140.0f;
            ff->sx = x;
            ff->sy = y;

            ff->xofs = xofs;
            break;
        }
    }
}
#endif

static char ffMissStr[5] = "MISS";

void ccEntryFlyFontNum(int col, int num, float* pos, float x, float y, int xofs)
{
    ccFlyFont* ff;
    int i;
    ff = flyFontCtrl;
    for (i = 0; i < 16; i++, ff++) {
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

inline void ScaleOf(ccSprite* sp, float x, float y)
{
    sp->sx *= x;
    sp->sy *= y;
    sp->cx *= x;
    sp->cy *= y;
}

// Floating damage numbers; t pauses their countdown
void ccCtrlFlyFont(int t)
{
    class S {
    public:
        sceVu0IVECTOR hv;
    };
    S* s;
    ccFlyFont* ff;
    int i;
    int sn;
    s = (S*)ccSpadAlloc(sizeof(S));
    ff = flyFontCtrl;
    for (i = 0; i < 16; i++, ff++) {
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
    ccSys->spadAdrs = (upointer)s;
}

#ifndef VERSION_JP
// Fly-font digit glyphs, k wide; returns the length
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

// Fly-font glyph indices. Only PAL MISS and EXP have terminators.
#pragma align(8)
static const char ffstrLEVELDOWN[10] = { '1', '.', '2', '.', '1', ' ', '3', '4', '5', '6' };
#ifdef VERSION_PAL
static const char ffstrMISS[] = "!";
static char ffstrEXP[] = "./0";
#else
static const char ffstrMISS[4] = { '+', ',', '-', '-' };
static const char ffstrEXP[3] = { '.', '/', '0' };
#endif
#pragma align

ccDamUprStr* ccEntryFlyFontNewExp(int col, int exp, float*, ccChar* ch)
{
    char str[16];
    int i;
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
        sx = 1.6f;
        sy = 1.6f;
    }
    else if (num >= 100) {
        sx = 1.3f;
        sy = 1.3f;
    }
    else {
        sx = 1.0f;
        sy = 1.0f;
    }
    return ccDamUprStr::AddStr(str, col, 3, ch, sx, sy);
}

#include "source/uprollstr.cpp"
#endif
