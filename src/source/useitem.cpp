#include "include_asm.h"
#include "source/boss.h"
#include "source/calc.h"
#include "source/ccSaveData.h"
#include "source/common.h"
#include "source/enemy.h"
#include "source/menu.h"
#include "source/message.h"
#include "source/party.h"
#include "source/skillparam.h"
#include "system/font.h"
#include "system/system.h"
#include "system/thread.h"

extern ccChar* cmndSortRoot;

ccSkillParam* ccGetSkillParam(int id);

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

INCLUDE_ASM("asm/gcmn/nonmatchings/source/useitem", ccUseItemRequest__FP6ccCharP6ccCharii);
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
