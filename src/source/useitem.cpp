#include "include_asm.h"
#include "string.h"
#include "source/boss.h"
#include "source/calc.h"
#include "source/ccSaveData.h"
#include "source/common.h"
#include "source/effect.h"
#include "source/enemy.h"
#include "source/entctrl.h"
#include "source/gamectrl.h"
#include "source/menu.h"
#include "source/message.h"
#include "source/party.h"
#include "source/player.h"
#include "source/skill.h"
#include "source/skillparam.h"
#include "source/sndlib.h"
#include "source/spcchar.h"
#include "source/uprollstr.h"
#include "source/world_man.h"
#include "system/font.h"
#include "system/sprite.h"
#include "system/system.h"
#include "system/thread.h"

extern char* statusUpStr;
extern char* trapDischargeStr;
extern char* showMapInfo;
extern char* installWarnStr;
extern char* epitaphStr00[2];
extern char* epitaphStr00p[2];
extern char* epitaphStr01[1];
extern char* epitaphStr01p[1];
extern char* epitaphStr02[3];
extern char* epitaphStr02p[3];
extern char* epitaphStr03[2];
extern char* epitaphStr03p[2];
extern char* epitaphStr04[3];
extern char* epitaphStr04p[3];
extern char* epitaphStr10[3];
extern char* epitaphStr10p[3];
extern char* epitaphStr11[4];
extern char* epitaphStr11p[4];
extern char* epitaphStrM0[3];
extern char* epitaphStrM1[3];
extern char* epitaphStrM2[3];
extern char* epitaphStrM3[2];
extern char* epitaphStr0X[];
extern ccChar* cmndSortRoot;
extern int compulsionGameOver;
extern ccSprite* menuWin;

ccSkillParam* ccGetSkillParam(int id);
ccItemParam* ccGetItemParam(int i);
ccEffect* effHeal(ccChar* target, int level);
void ccItemSkillRequestParam(ccChar* cp, ccChar* tp, int id, int param, int anm);
void ccSeOnNote(int code, char note);
void ccChangeCmndTarget(ccChar* cmnd);
void ccDisableThEvent();
int ccAISysMsgSend(int name, short sender, unsigned short receiver, unsigned short priority, unsigned short delayTime, unsigned short time);
void ccClearConditionAllEnemy();
void ccPuccigusoStart(int num);
void ccThBook(void* p);
static void ccEpitaphMsg(char** estr0, int mn);

INCLUDE_RODATA("asm/gcmn/nonmatchings/source/useitem", lit981_6E1540);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/useitem", lit982_6E15B0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/useitem", lit983_6E1620);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/useitem", lit984_6E1670);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/useitem", lit985_6E16C0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/useitem", lit986_6E16F0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/useitem", lit987_6E1730);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/useitem", lit988_6E1780);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/useitem", lit989_6E17C0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/useitem", lit990_6E1830);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/useitem", lit991_6E1880);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/useitem", lit992_6E18E0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/useitem", lit993_6E1940);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/useitem", lit994_6E1980);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/useitem", lit995_6E19F0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/useitem", lit996_6E1A20);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/useitem", lit997_6E1A60);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/useitem", lit998_6E1AA0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/useitem", lit999_6E1AC0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/useitem", lit1000_6E1AE0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/useitem", lit1001_6E1B20);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/useitem", lit1002_6E1B60);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/useitem", lit1003_6E1BA0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/useitem", lit1004_6E1BD0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/useitem", lit1005_6E1C10);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/useitem", lit1006_6E1C50);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/useitem", lit1007_6E1C90);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/useitem", lit1008_6E1CB0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/useitem", lit1009_6E1D10);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/useitem", lit1010_6E1D50);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/useitem", lit1011_6E1D70);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/useitem", lit1012_6E1DC0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/useitem", lit1013_6E1E00);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/useitem", lit1014_6E1E20);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/useitem", lit1015_6E1E70);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/useitem", lit1016_6E1EC0);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/useitem", lit1017_6E1F20);
INCLUDE_RODATA("asm/gcmn/nonmatchings/source/useitem", lit1018_6E1F60);

int ccCheckItemUseful(int ca, int id)
{
    int ret;

    ret = 0;
    switch (ca) {
    case 10:
        ret = 1;
        break;
    case 11:
        ret = 1;
        break;
    case 12:
        ret = 2;
        break;
    case 13:
        switch (id) {
        case 0:
            ret = 1;
            break;
        default:
            ret = 2;
            break;
        }
        break;
    case 14:
        break;
    case 15:
        switch (id) {
        case 0x2A:
        case 0x2B:
        case 0x2C:
        case 0x2D:
        case 0x2E:
        case 0x2F:
        case 0x30:
        case 0x44:
        case 0x31:
        case 0x3C:
        case 0x3D:
        case 0x45:
        case 0x11F:
        case 0x120:
        case 0x121:
        case 0x122:
            ret = 2;
            break;
        case 0x111:
        case 0x112:
        case 0x113:
        case 0x114:
        case 0x115:
        case 0x116:
        case 0x117:
        case 0x118:
            ret = 2;
            break;
        }
        break;
    }
    return ret;
}

int ccCheckSkillUseful(int sid)
{
    int ret;
    ccSkillParam* sk;
    ccChar* cmnd;
    int i;
    float pos[4];
    float dist;
    int type;

    ret = 0;
    if (sid > 0) {
        sk = ccGetSkillParam(sid);
        if (sk->targetType & 3) {
            for (i = 0; i < 3; i++) {
                cmnd = ccPartyManager.memberChar[i];
                if (cmnd) {
                    if (sid != 0xB4 || (cmnd->condition.dead != 0 && cmnd->condition.dead != 5)) {
                        ret = 1;
                        break;
                    }
                }
            }
        }
        else {
            cmnd = cmndSortRoot;
            while (cmnd) {
                type = cmnd->base->type;
                if (sk->targetType & type) {
                    dist = cmnd->cmndDist;
                    if (dist <= sk->triggerRange + cmnd->base->width) {
                        if (cmnd->condition.dead == 0) {
                            sceVu0CopyVector(pos, cmnd->pos);
                            if (ccCheckCameraDeg(pos, 0x1400)) {
                                if (sid == 2 || sid == 3 || sid == 4 || sid == 5) {
                                    if (cmnd->base->type & 0x60) {
                                        ccBossParam* ep = (ccBossParam*)cmnd->personality;

                                        if (ep->PPcount == 0) {
                                            cmnd = cmnd->cmndSort;
                                            continue;
                                        }
                                    }
                                    else if (cmnd->base->type & 0x80) {
                                        ccEnemyParam* ep = (ccEnemyParam*)cmnd->personality;

                                        if (ep->PPcount == 0) {
                                            cmnd = cmnd->cmndSort;
                                            continue;
                                        }
                                    }
                                }
                                ret = 1;
                                break;
                            }
                        }
                    }
                }
                cmnd = cmnd->cmndSort;
            }
        }
    }
    return ret;
}

// Accessors in the style of gmbox's AffectPersonOf; the names are ours.
inline int MaxHPOf(ccChar* c)
{
    return c->maxHP;
}

inline int MaxSPOf(ccChar* c)
{
    return c->maxSP;
}

// Opens the info window with up to three lines. The name is ours.
inline void OpenInfoMsg(char* m0, char* m1, char* m2)
{
    ccMsg->OpenInfo(m0, m1, m2, 0, -1, -1);
}

inline void SetPanelStatus(ccMenuCtrl* m, short st)
{
    m->panelStatus = st;
}

// The name is ours, after SetPanelStatus.
inline void SetBgStatus(ccMenuCtrl* m, short st)
{
    m->bgStatus = st;
}

void ccUseItemRequest(ccChar* cp, ccChar* tp, int itemID, int pn)
{
    int category;
    int id;
    char str[52];
    char strNum[34];
    float pos[4];

    if (itemID >= 0) {
        if (cp == plw.pw) {
            plw.pw->pauseSW = 1;
        }
        category = itemID >> 16;
        id = itemID & 0xFFFF;
        sceVu0CopyVector(pos, tp->pos);
        switch (category) {
        case 10:
            if (ccCheckTarget(tp)) {
                switch (id) {
                case 21:
                case 22: {
                    int i;

                    effHeal(tp, 1);
                    tp->EntryAffect(cp, 7, MaxHPOf(tp), 0, 0);
                    ccMenu->CloseMenuDisp();
                    for (i = 0; i < 10; i++) {
                        ccMenu->Disp();
                        ccBreathThread(1);
                    }
                    tp->EntryAffect(cp, 8, MaxSPOf(tp), 0, 0);
                    break;
                }
                case 20:
                    tp->EntryAffect(cp, 8, MaxSPOf(tp), 0, 0);
                    effHeal(tp, 1);
                    break;
                case 19:
                    tp->EntryAffect(cp, 8, 250, 0, 0);
                    effHeal(tp, 1);
                    break;
                case 18:
                    tp->EntryAffect(cp, 8, 100, 0, 0);
                    effHeal(tp, 1);
                    break;
                case 23:
                    ccItemSkillRequestParam(cp, tp, ccGetItemParam(itemID)->skillID, 800, 0);
                    break;
                default:
                    ccItemSkillRequest(cp, tp, ccGetItemParam(itemID)->skillID, 0);
                    break;
                }
            }
            break;
        case 11:
            ccItemSkillRequest(cp, tp, ccGetItemParam(itemID)->skillID, 1);
            break;
        case 12: {
            int i;
            ccSpcParam* spc;
            ccBattleAbility* bta;
            ccAttribute* atr;
            int sn;
            int un;

            if (cp == plw.pw && tp == plw.pw) {
                ccSeOn(0x5C);
                for (i = 0; i < 8; i++) {
                    ccMenu->Disp();
                    ccBreathThread(1);
                }
            }
            spc = (ccSpcParam*)tp->personality;
            bta = &spc->elm.battleAbility;
            atr = &spc->elm.attribute;
            sn = 0;
            un = 0;
            switch (id) {
            case 0:
                bta->pAtk += 10;
                if (bta->pAtk > 999) {
                    bta->pAtk = 999;
                }
                sn = 2;
                un = 1;
                break;
            case 1:
                bta->pDef += 10;
                if (bta->pDef > 999) {
                    bta->pDef = 999;
                }
                sn = 3;
                un = 1;
                break;
            case 2:
                bta->mAtk += 10;
                if (bta->mAtk > 999) {
                    bta->mAtk = 999;
                }
                sn = 6;
                un = 1;
                break;
            case 3:
                bta->mDef += 10;
                if (bta->mDef > 999) {
                    bta->mDef = 999;
                }
                sn = 7;
                un = 1;
                break;
            case 4:
                bta->pHit += 10;
                if (bta->pHit > 999) {
                    bta->pHit = 999;
                }
                sn = 4;
                un = 1;
                break;
            case 5:
                bta->pEva += 10;
                if (bta->pEva > 999) {
                    bta->pEva = 999;
                }
                sn = 5;
                un = 1;
                break;
            case 6:
                atr->soil += 10;
                if (atr->soil > 999) {
                    atr->soil = 999;
                }
                sn = 10;
                un = 1;
                break;
            case 7:
                atr->water += 10;
                if (atr->water > 999) {
                    atr->water = 999;
                }
                sn = 11;
                un = 1;
                break;
            case 8:
                atr->fire += 10;
                if (atr->fire > 999) {
                    atr->fire = 999;
                }
                sn = 12;
                un = 1;
                break;
            case 9:
                atr->wind += 10;
                if (atr->wind > 999) {
                    atr->wind = 999;
                }
                sn = 13;
                un = 1;
                break;
            case 10:
                atr->thunder += 10;
                if (atr->thunder > 999) {
                    atr->thunder = 999;
                }
                sn = 14;
                un = 1;
                break;
            case 11:
                atr->dark += 10;
                if (atr->dark > 999) {
                    atr->dark = 999;
                }
                sn = 15;
                un = 1;
                break;
            case 12:
                bta->pAtk += 20;
                if (bta->pAtk > 999) {
                    bta->pAtk = 999;
                }
                sn = 2;
                un = 2;
                break;
            case 13:
                bta->pDef += 20;
                if (bta->pDef > 999) {
                    bta->pDef = 999;
                }
                sn = 3;
                un = 2;
                break;
            case 14:
                bta->mAtk += 20;
                if (bta->mAtk > 999) {
                    bta->mAtk = 999;
                }
                sn = 6;
                un = 2;
                break;
            case 15:
                bta->mDef += 20;
                if (bta->mDef > 999) {
                    bta->mDef = 999;
                }
                sn = 7;
                un = 2;
                break;
            case 16:
                bta->pHit += 20;
                if (bta->pHit > 999) {
                    bta->pHit = 999;
                }
                sn = 4;
                un = 2;
                break;
            case 17:
                bta->pEva += 20;
                if (bta->pEva > 999) {
                    bta->pEva = 999;
                }
                sn = 5;
                un = 2;
                break;
            case 18:
                atr->soil += 20;
                if (atr->soil > 999) {
                    atr->soil = 999;
                }
                sn = 10;
                un = 2;
                break;
            case 19:
                atr->water += 20;
                if (atr->water > 999) {
                    atr->water = 999;
                }
                sn = 11;
                un = 2;
                break;
            case 20:
                atr->fire += 20;
                if (atr->fire > 999) {
                    atr->fire = 999;
                }
                sn = 12;
                un = 2;
                break;
            case 21:
                atr->wind += 20;
                if (atr->wind > 999) {
                    atr->wind = 999;
                }
                sn = 13;
                un = 2;
                break;
            case 22:
                atr->thunder += 20;
                if (atr->thunder > 999) {
                    atr->thunder = 999;
                }
                sn = 14;
                un = 2;
                break;
            case 23:
                atr->dark += 20;
                if (atr->dark > 999) {
                    atr->dark = 999;
                }
                sn = 15;
                un = 2;
                break;
            case 24:
                bta->mAtk -= 10;
                if (bta->mAtk < 0) {
                    bta->mAtk = 0;
                }
                sn = 6;
                un = -1;
                break;
            case 25:
                atr->water += 30;
                if (atr->water > 999) {
                    atr->water = 999;
                }
                sn = 11;
                un = 3;
                break;
            case 26:
                bta->mHit += 10;
                if (bta->mHit > 999) {
                    bta->mHit = 999;
                }
                sn = 8;
                un = 1;
                break;
            case 27:
                bta->mEva += 10;
                if (bta->mEva > 999) {
                    bta->mEva = 999;
                }
                sn = 9;
                un = 1;
                break;
            case 28:
                bta->mHit += 20;
                if (bta->mHit > 999) {
                    bta->mHit = 999;
                }
                sn = 8;
                un = 2;
                break;
            case 29:
                bta->mEva += 20;
                if (bta->mEva > 999) {
                    bta->mEva = 999;
                }
                sn = 9;
                un = 2;
                break;
            case 30:
                spc->maxHP += 30;
                sn = tp->HP;
                sn += 30;
                if (sn > 9999) {
                    sn = 9999;
                }
                tp->HP = sn;
                sn = 16;
                un = 30;
                break;
            case 31:
                spc->maxSP += 15;
                sn = tp->SP;
                sn += 15;
                if (sn > 999) {
                    sn = 999;
                }
                tp->SP = sn;
                sn = 17;
                un = 15;
                break;
            case 32:
                spc->maxHP += 10;
                sn = tp->HP;
                sn += 10;
                if (sn > 9999) {
                    sn = 9999;
                }
                tp->HP = sn;
                sn = 16;
                un = 10;
                break;
            case 33:
                spc->maxSP += 5;
                sn = tp->SP;
                sn += 5;
                if (sn > 999) {
                    sn = 999;
                }
                tp->SP = sn;
                sn = 17;
                un = 5;
                break;
            }
            if (cp == plw.pw && tp == plw.pw) {
                strcpy(str, ccKanjiStrSeparate(statusUpStr, sn));
                if (un < 0) {
                    un = -un;
                    dec2sjis(un, strNum, 16, 0);
                    strcat(str, ccKanjiStrSeparate(statusUpStr, 1));
                    strcat(str, strNum);
                    strcat(str, ".");
                }
                else {
                    dec2sjis(un, strNum, 16, 0);
                    strcat(str, ccKanjiStrSeparate(statusUpStr, 0));
                    strcat(str, strNum);
                    strcat(str, ".");
                }
                OpenInfoMsg(str, 0, 0);
                SetPanelStatus(ccMenu, 3);
                SetBgStatus(ccMenu, 1);
                while (!ccMsg->Check(0)) {
                    ccMenu->Disp();
                    ccBreathThread(1);
                }
                ccMsg->Close();
            }
            break;
        }
        case 13:
            switch (id) {
            case 0: {
                int boxent;
                int i;

                ccChangeCmndTarget(0);
                ccSeOn(0xE4);
                effRemoveTrap(pos, -1, -1);
                ccMenu->CloseMenuDisp();
                boxent = ((ccEntryObj*)tp)->entParam.entRoot;
                ((ccEntryObj*)tp)->entParam.entRoot = -1;
                for (i = 0; i < 20; i++) {
                    ccMenu->Disp();
                    ccBreathThread(1);
                }
                OpenInfoMsg(trapDischargeStr, 0, 0);
                SetPanelStatus(ccMenu, 3);
                SetBgStatus(ccMenu, 1);
                ccSleepAllThread();
                ccMenu->StillOn();
                while (!ccMsg->Check(0)) {
                    ccMenu->Disp();
                    ccBreathThread(1);
                }
                ccMsg->Close();
                ((ccEntryObj*)tp)->entParam.entRoot = boxent;
                tp->EntryAffect(cp, 12, 0, 0, 0);
                break;
            }
            case 1: {
                int i;
                ccSpcChar* ch;

                ccSeOn(0x60);
                dneFlag = 1;
                ccDisableThEvent();
                if (cp == plw.pw && plw.pw->CheckControlMode() == 0) {
                    plw.pw->ManualModeAI(1);
                    ccAISysMsgSend(6, -1, plw.pw->CheckSysMsgID(), 0xFFFF, 0, 1);
                    ccAISysMsgSend(7, -1, plw.pw->CheckSysMsgID(), 0xFFFF, 0, 50);
                }
                for (i = 0; i < 3; i++) {
                    ch = (ccSpcChar*)ccPartyManager.memberChar[i];
                    if (ch) {
                        ch->noDeathFlag = 1;
                    }
                }
                ccMenu->ChangeMenu(0x56);
                break;
            }
            case 2: {
                int i;
                int cnt;

                ccSeOn(0x61);
                for (i = 0; i < 7; i++) {
                    ccMenu->Disp();
                    ccBreathThread(1);
                }
                OpenInfoMsg(showMapInfo, 0, 0);
                for (i = 0; i < 7; i++) {
                    ccMenu->Disp();
                    ccBreathThread(1);
                }
                cnt = 0;
                while (!worldman->ShowMap()) {
                    cnt++;
                    ccMenu->Disp();
                    ccBreathThread(1);
                }
                while (cnt++ < 20) {
                    ccMenu->Disp();
                    ccBreathThread(1);
                }
                ccMsg->Close();
                break;
            }
            }
            break;
        case 14:
            break;
        case 15:
            switch (id) {
            case 0x31: {
                int ndf;
                int i;

                ndf = plw.pw->noDeathFlag;
                plw.pw->noDeathFlag = 1;
                ccMenu->CloseMenuDisp();
                SetPanelStatus(ccMenu, 3);
                ccWakeAllThread();
                ccMenu->Disp();
                ccBreathThread(1);
                ccMenu->StillOff();
                for (i = 0; i < 8; i++) {
                    ccMenu->Disp();
                    ccBreathThread(1);
                }
                ccMsg->CloseInstant();
                while (checkPartyAnnihilation() || compulsionGameOver) {
                    ccDamUprStr::CtrlAll();
                    ccChat->Disp(0);
                    ccMenu->menuIcon->Trans();
                    menuWin->Trans();
                    ccBreathThread(1);
                }
                ccSeOn(0x51);
                ccClearConditionAllEnemy();
                if (pn < 0 || pn > 8) {
                    pn = 0;
                }
                ccPuccigusoStart(pn);
                plw.pauseSW = 0;
                while (pgRideFlag) {
                    ccDamUprStr::CtrlAll();
                    ccChat->Disp(0);
                    ccMenu->menuIcon->Trans();
                    menuWin->Trans();
                    ccBreathThread(1);
                }
                plw.pw->noDeathFlag = ndf != 0;
                break;
            }
            case 0x2A:
                if (saveData->parodyFlag) {
                    ccEpitaphMsg(epitaphStr00p, 2);
                }
                else {
                    ccEpitaphMsg(epitaphStr00, 2);
                }
                ccMsg->Close();
                break;
            case 0x2B:
                if (saveData->parodyFlag) {
                    ccEpitaphMsg(epitaphStr01p, 1);
                }
                else {
                    ccEpitaphMsg(epitaphStr01, 1);
                }
                ccMsg->Close();
                break;
            case 0x2C:
                if (saveData->parodyFlag) {
                    ccEpitaphMsg(epitaphStr02p, 3);
                }
                else {
                    ccEpitaphMsg(epitaphStr02, 3);
                }
                ccMsg->Close();
                break;
            case 0x2D:
                if (saveData->parodyFlag) {
                    ccEpitaphMsg(epitaphStr03p, 2);
                }
                else {
                    ccEpitaphMsg(epitaphStr03, 2);
                }
                ccMsg->Close();
                break;
            case 0x2E:
                if (saveData->parodyFlag) {
                    ccEpitaphMsg(epitaphStr04p, 3);
                }
                else {
                    ccEpitaphMsg(epitaphStr04, 3);
                }
                ccMsg->Close();
                break;
            case 0x2F: {
                int i;

                OpenInfoMsg(ccKanjiStrSeparate(epitaphStr0X[0], 0), 0, 0);
                for (i = 0; i < 8; i++) {
                    ccMenu->Disp();
                    ccBreathThread(1);
                }
                while (!ccMsg->Check(0)) {
                    ccMenu->Disp();
                    ccBreathThread(1);
                }
                ccMsg->Close();
                break;
            }
            case 0x30:
                if (saveData->parodyFlag) {
                    ccEpitaphMsg(epitaphStr10p, 3);
                }
                else {
                    ccEpitaphMsg(epitaphStr10, 3);
                }
                ccMsg->Close();
                break;
            case 0x44:
                if (saveData->parodyFlag) {
                    ccEpitaphMsg(epitaphStr11p, 4);
                }
                else {
                    ccEpitaphMsg(epitaphStr11, 4);
                }
                ccMsg->Close();
                break;
            case 0x3C:
            case 0x3D:
            case 0x45: {
                int i;

                OpenInfoMsg(ccKanjiStrSeparate(installWarnStr, 0), ccKanjiStrSeparate(installWarnStr, 1), ccKanjiStrSeparate(installWarnStr, 2));
                for (i = 0; i < 8; i++) {
                    ccMenu->Disp();
                    ccBreathThread(1);
                }
                ccSeOnNote(0xC4, 0x34);
                for (i = 0; i < 8; i++) {
                    ccMenu->Disp();
                    ccBreathThread(1);
                }
                while (!ccMsg->Check(0)) {
                    ccMenu->Disp();
                    ccBreathThread(1);
                }
                ccMsg->Close();
                break;
            }
            case 0x111:
            case 0x112:
            case 0x113:
            case 0x114:
            case 0x115:
            case 0x116:
            case 0x117:
            case 0x118: {
                ccTscb* booktsm;

                booktsm = ccStartThread(ccThBook, 0x23, 0x1000);
                booktsm->param[0] = id - 0x111;
                booktsm->param[1] = 1;
                ccChat->CloseChat();
                SetBgStatus(ccMenu, 3);
                ccMenu->Disp();
                ccBreathThread(1);
                while (booktsm->param[1]) {
                    if (booktsm->param[1] == 1) {
                        ccMenu->Disp();
                    }
                    ccBreathThread(1);
                }
                ccDeleteThread(booktsm);
                break;
            }
            case 0x11F:
                if (saveData->parodyFlag) {
                    ccEpitaphMsg(epitaphStrM0, 3);
                }
                else {
                    ccEpitaphMsg(epitaphStrM0, 3);
                }
                ccMsg->Close();
                break;
            case 0x120:
                if (saveData->parodyFlag) {
                    ccEpitaphMsg(epitaphStrM1, 3);
                }
                else {
                    ccEpitaphMsg(epitaphStrM1, 3);
                }
                ccMsg->Close();
                break;
            case 0x121:
                if (saveData->parodyFlag) {
                    ccEpitaphMsg(epitaphStrM2, 3);
                }
                else {
                    ccEpitaphMsg(epitaphStrM2, 3);
                }
                ccMsg->Close();
                break;
            case 0x122:
                if (saveData->parodyFlag) {
                    ccEpitaphMsg(epitaphStrM3, 2);
                }
                else {
                    ccEpitaphMsg(epitaphStrM3, 2);
                }
                ccMsg->Close();
                break;
            }
            break;
        default:
            ccItemSkillRequest(cp, tp, ccGetItemParam(itemID)->skillID, 0);
            break;
        }
        if (cp == plw.pw) {
            plw.pw->pauseSW = 0;
        }
    }
}

// Returns the n-th separated string, or null when it is empty. The name is ours.
inline char* ccStrSeparateOrNull(char* str, int n)
{
    char* s;

    s = ccKanjiStrSeparate(str, n);
    if (!*s) {
        s = 0;
    }
    return s;
}

// Replaces the info window text and resets its fade. The name is ours.
inline void ccMessage::ChangeEpitaph(char* m0, char* m1, char* m2)
{
    ChangeInfo(m0, m1, m2, 0, -1, -1);
    windowStatus = 0;
    windowAlpha = 0;
}

// Shows one epitaph page in the info window. The name is ours.
inline void ccEpitaphPage(char** str)
{
    char* m0;
    char* m1;
    char* m2;

    m0 = ccStrSeparateOrNull(*str, 0);
    m1 = ccStrSeparateOrNull(*str, 1);
    m2 = ccStrSeparateOrNull(*str, 2);
    ccMsg->ChangeEpitaph(m0, m1, m2);
}

// Shows each epitaph page and waits for the confirm button.
static void ccEpitaphMsg(char** estr0, int mn)
{
    int i;
    int j;

    for (i = 0; i < 8; i++) {
        ccMenu->Disp();
        ccBreathThread(1);
    }
    for (i = 0; i < mn; i++) {
        ccEpitaphPage(estr0 + i);
        for (j = 0; j < 5; j++) {
            ccMenu->Disp();
            ccBreathThread(1);
        }
        do {
            ccMenu->Disp();
            ccBreathThread(1);
        } while (!(ccSys->pad[0].push & saveData->assignPADok));
    }
    ccMsg->Close();
    for (i = 0; i < 8; i++) {
        ccMenu->Disp();
        ccBreathThread(1);
    }
}
