#line 2 "D:\\usr\\RpgUS\\prog\\source\\world_man.cpp"
#include "source/world_man.h"
#include "system/fade.h"

#include "source/eventarea.h"
#include "source/area01.h"
#include "source/area02.h"
#include "source/area03.h"
#include "source/area04.h"
#include "source/area05.h"
#include "source/area06.h"
#include "source/area07.h"
#include "source/areab0.h"
#include "source/areabk0.h"
#include "source/ccSaveData.h"
#include "source/event.h"
#include "source/filelib.h"
#include "source/mother.h"
#include "source/roottown.h"
#include "source/town01.h"
#include "source/town02.h"
#include "source/town03.h"
#include "source/town04.h"
#include "source/town05.h"
#include "source/town06.h"
#include "source/vector.h"

#include "system/libcc3d.h"
#include "system/libccs.h"
#include "system/shadow.h"
#include "system/syslayer.h"
#include "system/system.h"
#include "system/thread.h"
#include "system/thread_cleanup.h"

#include "cchalt.h"
#include "string.h"

struct EVENTAREACCS {
    int code;
    char* ccsname;
};
struct FIELD_INFO {
    char* ccsname;
    char* backname;
    char bgmax;
};
extern EVENTAREACCS eventAreaCCS[21];
extern FIELD_INFO FIELDINFO[11], FIELDINFO2[11];

#include "source/world_man_text.inc"

WORLD_MAN* worldman = new WORLD_MAN;

// Indexed by dungeon size
DUNGEON_INFO dungeonData[] = {
    { 2, 5 }, { 2, 5 }, { 2, 7 }, { 3, 7 }, { 3, 9 }, { 4, 7 }, { 4, 9 }, { 4, 11 }, { 5, 7 }, { 5, 9 }, { 5, 11 },
};

EVENTAREACCS eventAreaCCS[] = {
    { 0, 0 },
    { 1, "se1_5.ccs" },
    { 2, "se2_3.ccs" },
    { 3, "se2_4.ccs" },
    { 4, "se3_2.ccs" },
    { 5, "se3_4.ccs" },
    { 6, "se4_3.ccs" },
    { 7, "se4_5.ccs" },
    { 8, "se4_7.ccs" },
    { 9, "se1_6.ccs" },
    { 10, "se1_6.ccs" },
    { 11, "se1_6.ccs" },
    { 12, "se1_6.ccs" },
    { 15, "se1_2.ccs" },
    { 16, "se1_7_1.ccs" },
    { 43, "se2_1.ccs" },
    { 66, "se2_6.ccs" },
    { 13, "se1_1.ccs" },
    { 67, "se2_6.ccs" },
    { 91, "se3_5_1.ccs" },
    { 126, "se1_6.ccs" },
};

FIELD_INFO FIELDINFO[] = {
    { "FIELD_A.CCS", "BG_A?.CCS", 4 }, { "FIELD_B.CCS", "BG_B?.CCS", 4 }, { "FIELD_C.CCS", "BG_C?.CCS", 4 }, { "FIELD_D.CCS", "BG_D?.CCS", 4 },
    { "FIELD_P.CCS", "BG_P?.CCS", 8 }, { "FIELD_G.CCS", "BG_G?.CCS", 6 }, { "FIELD_H.CCS", "BG_H?.CCS", 6 }, { "FIELD_I.CCS", "BG_I?.CCS", 8 },
    { "FIELD_K.CCS", "BG_K?.CCS", 8 }, { "FIELD_M.CCS", "BG_M?.CCS", 8 }, { "FIELD_P.CCS", "BG_P?.CCS", 8 },
};

FIELD_INFO FIELDINFO2[] = {
    { "FIELD_A1.CCS", "BG_A1_?", 4 }, { "FIELD_B1.CCS", "BG_B1_?", 4 }, { "FIELD_C1.CCS", "BG_C1_?", 4 }, { "FIELD_D1.CCS", "BG_D1_?", 4 },
    { "FIELD_P1.CCS", "BG_P1_?", 8 }, { "FIELD_G1.CCS", "BG_G1_?", 6 }, { "FIELD_H1.CCS", "BG_H1_?", 6 }, { "FIELD_I1.CCS", "BG_I1_?", 8 },
    { "FIELD_K1.CCS", "BG_K1_?", 8 }, { "FIELD_M1.CCS", "BG_M1_?", 8 }, { "FIELD_P1.CCS", "BG_P1_?", 8 },
};

char* DungeonName[] = {
    "sd1.ccs", "sd1", "sd2.ccs", "sd2", "sd3.ccs", "sd3", "sd5.ccs", "sd5", "sd6.ccs", "sd6",
    "sd7.ccs", "sd7", "sd8.ccs", "sd8", "sda.ccs", "sda", "sd4.ccs", "sd4", "sd9.ccs", "sd9",
};

char* DungeonName2[] = {
    "sd1a.ccs", "sd1a", "sd2a.ccs", "sd2a", "sd3a.ccs", "sd3a", "sd5a.ccs", "sd5a", "sd6a.ccs", "sd6a",
    "sd7a.ccs", "sd7a", "sd8a.ccs", "sd8a", "sdaa.ccs", "sdaa", "sd4a.ccs", "sd4a", "sd4a.ccs", "sd4a",
};

char* TownCCS[] = {
    "town01.ccs", "town02.ccs", "town03.ccs", "town04.ccs", "town05.ccs", "town06.ccs",
};

char* TownDCCS[] = {
    "town01d.ccs", "town02d.ccs", "town03d.ccs", "town04d.ccs", "town05.ccs", "town06.ccs",
};

char* tobjName[] = {
    "t1.ccs", "t2.ccs", "se3_5wh1", "t4.ccs", "t5.ccs",
};

unsigned int seed = 13;
int randcnt;

// Drives all field and dungeon generation
unsigned int fieldrand(unsigned int range)
{
    randcnt++;
    seed = (seed * 109 + 1021) % 0xFFFFFFFE;
    return seed % range;
}

void MoveTexture(MOVETEX* tex, ccStream* ccs)
{
    ccMaterial* mat;

    tex->u += tex->u_step;
    tex->v += tex->v_step;

    if (tex->u > 1.0f) {
        tex->u = 0.0f;
    }
    if (tex->v > 1.0f) {
        tex->v = 0.0f;
    }

    char* name = tex->matname;
    mat = (ccMaterial*)ccs->GetSubstAdrsF(name, 0);

    mat->u = Ftoi12(tex->u) - mat->chunk->cropU;
    mat->v = Ftoi12(tex->v) - mat->chunk->cropV;
}

WORLD_MAN::WORLD_MAN()
{
    int i;

    flag = 0;
    roottown = 0;
    world = 0;
    eventmap = 0;

    for (i = 0; i < 4; entryFlag[i++] = 0) {
    }
    for (i = 0; i < 3; dungeon[i++] = 0) {
    }

    bgnum = 0;
    GateNum = 0;
    fieldtype = 0;

    shadow = 0;
    shadow2 = 0;

    dof = new ccBufferSampling;

    dof->SetShade(0, 896, 0, 8, 7, 3000.0f, 0x48808080);

    dof2 = new ccBufferSampling;

    dof2->SetShade(0, 896, 0, 7, 6, 6000.0f, 0x48808080);

    dungeonType[0] = 0;
    dungeonType[1] = 0;
    dungeonType[2] = 0;

    wordparam = new WORDPARAM;

    memset(wordparam, 0, sizeof(WORDPARAM));

    transMode = 0;
}

void WORLD_MAN::Quit()
{
    int i;

    for (i = 0; i < 10; i++) {
        delete bgLayer[i];
        bgLayer[i] = 0;
    }

    delete objLayer;
    objLayer = 0;
    delete obj2Layer;
    obj2Layer = 0;
    delete floorLayer;
    floorLayer = 0;
    delete effLayer;
    effLayer = 0;
    delete charLayer;
    charLayer = 0;
    delete refLayer;
    refLayer = 0;
    delete refLayer2;
    refLayer2 = 0;

    if (shadow) {
        delete shadow;
        shadow = 0;
    }
    if (shadow2) {
        delete shadow2;
        shadow2 = 0;
    }

    switch (game->GetArea()) {
    case 0:

        if (roottown) {
            switch (roottown->townCode) {
            case 0:
                delete (ROOTTOWN01*)roottown;
                break;
            case 1:
                delete (ROOTTOWN02*)roottown;
                break;
            case 2:
                delete (ROOTTOWN03*)roottown;
                break;
            case 3:
                delete (ROOTTOWN04*)roottown;
                break;
            case 4:
                delete (ROOTTOWN05*)roottown;
                break;
            case 5:
                delete (ROOTTOWN06*)roottown;
                break;
            }
        }

        roottown = 0;
        delete world;
        world = 0;
        DeleteEvent();
        eventmap = 0;
        for (i = 0; i < 3; i++) {
            delete dungeon[i];
            dungeon[i] = 0;
        }
        break;
    case 1:
        if (roottown) {
            switch (roottown->townCode) {
            case 0:
                delete (ROOTTOWN01*)roottown;
                break;
            case 1:
                delete (ROOTTOWN02*)roottown;
                break;
            case 2:
                delete (ROOTTOWN03*)roottown;
                break;
            case 3:
                delete (ROOTTOWN04*)roottown;
                break;
            case 4:
                delete (ROOTTOWN05*)roottown;
                break;
            case 5:
                delete (ROOTTOWN06*)roottown;
                break;
            }
        }

        roottown = 0;
        if (eventAreaNumber != 15) {
            DeleteEvent();
            eventmap = 0;
        }
        for (i = 0; i < 3; i++) {
            delete dungeon[i];
            dungeon[i] = 0;
        }
        break;
    case 2:
        if (world) {
            delete world;
        }
        world = 0;
        DeleteEvent();
        eventmap = 0;

        if (roottown) {
            switch (roottown->townCode) {
            case 0:
                delete (ROOTTOWN01*)roottown;
                break;
            case 1:
                delete (ROOTTOWN02*)roottown;
                break;
            case 2:
                delete (ROOTTOWN03*)roottown;
                break;
            case 3:
                delete (ROOTTOWN04*)roottown;
                break;
            case 4:
                delete (ROOTTOWN05*)roottown;
                break;
            case 5:
                delete (ROOTTOWN06*)roottown;
                break;
            }
        }
        roottown = 0;

        if (!game->CompDungeon()) {
            delete dungeon[game->GetDungeonPrev()];
            dungeon[game->GetDungeonPrev()] = 0;
        }

        break;
    default:
        if (roottown) {
            switch (roottown->townCode) {
            case 0:
                delete (ROOTTOWN01*)roottown;
                break;
            case 1:
                delete (ROOTTOWN02*)roottown;
                break;
            case 2:
                delete (ROOTTOWN03*)roottown;
                break;
            case 3:
                delete (ROOTTOWN04*)roottown;
                break;
            case 4:
                delete (ROOTTOWN05*)roottown;
                break;
            case 5:
                delete (ROOTTOWN06*)roottown;
                break;
            }
        }
        roottown = 0;
        delete world;
        world = 0;
        DeleteEvent();
        eventmap = 0;
        for (i = 0; i < 3; i++) {
            delete dungeon[i];
            dungeon[i] = 0;
        }
        break;
    }
}

// 0 in the areas where pgrider may not be used
int WORLD_MAN::CanUsePgRider()
{
    switch (eventAreaNumber) {
    case 28:
    case 39:
    case 40:
    case 41:
    case 42:
    case 53:
    case 54:
    case 55:
    case 56:
    case 57:
    case 78:
    case 79:
    case 80:
    case 81:
    case 82:
    case 109:
    case 110:
    case 111:
    case 112:
    case 113:
        return 0;
    }
    return 1;
}

void WORLD_MAN::Init()
{
    int err;

    mirageFlag = 0;

    warpFlag = 0;

    hackFlag = 2;

    prevFlag = 0;

    eventAreaNumber = 0;

    townMapMode = 0;
    fieldMapMode = 0;
    dungeonMapMode = 0;

    position[0] = 0.0f;
    position[1] = 0.0f;
    position[2] = 0.0f;
    position[3] = 0.0f;

    seed = ccSys->count;
    for (;;) {
        SimGenerateCode(
            word_a1[fieldrand(sizeof(word_a1) / sizeof(WORDPARAM))].ID,
            word_b1[fieldrand(sizeof(word_b1) / sizeof(WORDPARAM))].ID,
            word_c1[fieldrand(sizeof(word_c1) / sizeof(WORDPARAM))].ID
        );
        err = ccCheckEventAreaNum(A, B, C);
        if (err) {
            seed++;
            continue;
        }
        if (fieldtype != 4) {
            break;
        }
    }
    if (game->GetField()) {
        eventAreaNumber = game->GetField();
        SetABC();
    }
    randcnt = 0;

    SetDungeonTypeFromField();
}

static inline EVENTAREA_INFO* FindEventAreaInfo(int field)
{
    if (field == 71 && (saveData->eventFlag[217] & 0x4000000000000000L)) {
        return &eventAreaInfoAlt71;
    }
    if (field == 47 && volumeNum >= 3) {
        return &eventAreaInfoAlt47;
    }
    for (unsigned int i = 0; i < sizeof(eventAreaInfo) / sizeof(EVENTAREA_INFO); i++) {
        if (field == eventAreaInfo[i].code) {
            return &eventAreaInfo[i];
        }
    }

    return 0;
}

int WORLD_MAN::IsProtectArea()
{
    EVENTAREA_INFO* info;

    info = FindEventAreaInfo(eventAreaNumber);

    if (eventAreaNumber == 0) {
        return 0;
    }
    if (!info) {
        return 0;
    }
    if (info->protect[1] == 0) {
        return 0;
    }

    return 1;
}

void WORLD_MAN::SetDungeonTypeFromField()
{
    EVENTAREA_INFO* info;

    info = FindEventAreaInfo(eventAreaNumber);

    // Event flag 314.62 gives event areas their unhacked dungeons
    if (eventAreaNumber == 0 || (saveData->eventFlag[314] & 0x4000000000000000L)) {
        if (eventAreaNumber == 21 || eventAreaNumber == 18 || eventAreaNumber == 16 || eventAreaNumber == 66 || eventAreaNumber == 91 || eventAreaNumber == 120) {
            switch (eventAreaNumber) {
            case 21:
                dungeonType[0] = 2;
                break;
            case 18:
                dungeonType[0] = 0;
                break;
            case 16:
            case 91:
                dungeonType[0] = 3;
                break;
            case 66:
                dungeonType[0] = 1;
                break;
            case 120:
                dungeonType[0] = 3;
                break;
            }
        }
        else {
            switch (fieldtype) {
            case 0:
                dungeonType[0] = 2;
                break;
            case 1:
                dungeonType[0] = 1;
                break;
            case 2:
            case 3:
                dungeonType[0] = 3;
                break;
            case 4:
                dungeonType[0] = 8;
                dungeonType[1] = 2;
                break;
            case 5:
            case 6:
                dungeonType[0] = 1;
                break;
            case 7:
                dungeonType[0] = 0;
                break;
            case 8:
                dungeonType[0] = 3;
                break;
            case 9:
                dungeonType[0] = 2;
                break;
            case 10:
                dungeonType[0] = 0;
                break;
            default:
                dungeonType[0] = 0;
                break;
            }
        }
    }
    else {
        switch (eventAreaNumber) {
        case -1:
            break;
        case 21:
            dungeonType[0] = 6;
            break;
        case 18:
            dungeonType[0] = 4;
            break;
        case 16:
        case 91:
            dungeonType[0] = 7;
            break;
        case 66:
            dungeonType[0] = 5;
            break;
        case 120:
            dungeonType[0] = 3;
            break;
        default:
            switch (fieldtype) {
            case 0:
                if (info->flag == 3) {
                    dungeonType[0] = 6;
                }
                else {
                    dungeonType[0] = 2;
                }
                break;
            case 1:
                if (info->flag == 3) {
                    dungeonType[0] = 5;
                }
                else {
                    dungeonType[0] = 1;
                }
                break;
            case 9:
                if (info->flag == 3) {
                    dungeonType[0] = 6;
                }
                else {
                    dungeonType[0] = 2;
                }
                break;
            case 2:
            case 3:
            case 8:
                if (info->flag == 3) {
                    dungeonType[0] = 7;
                }
                else {
                    dungeonType[0] = 3;
                }
                break;
            case 4:
                if (info->flag == 3) {
                    dungeonType[0] = 9;
                }
                else {
                    dungeonType[0] = 8;
                }
                if (info->flag == 3) {
                    dungeonType[1] = 6;
                }
                else {
                    dungeonType[1] = 2;
                }
                break;
            case 5:
            case 6:
                if (info->flag == 3) {
                    dungeonType[0] = 5;
                }
                else {
                    dungeonType[0] = 1;
                }
                break;
            case 7:
            case 10:
                if (info->flag == 3) {
                    dungeonType[0] = 4;
                }
                else {
                    dungeonType[0] = 0;
                }
                break;
            default:
                dungeonType[0] = 4;
                break;
            }
            break;
        }
    }
}

EVENTAREA_INFO* WORLD_MAN::GetEventAreaInfo()
{
    return FindEventAreaInfo(eventAreaNumber);
}

EVENTAREA_INFO* WORLD_MAN::GetEventAreaInfo(int n)
{
    return FindEventAreaInfo(n);
}

static inline EVENTAREACCS* FindEventAreaCCS(int code)
{
    for (unsigned int i = 0; i < sizeof(eventAreaCCS) / sizeof(EVENTAREACCS); i++) {
        if (code == eventAreaCCS[i].code) {
            return &eventAreaCCS[i];
        }
    }

    return 0;
}

void WORLD_MAN::RequestCCS(int f)
{
    EVENTAREA_INFO* info;
    EVENTAREACCS* evarea;

    ccAddFileListName(0, "xallow0.ccs");

    switch (f) {
    case 0:

        if (saveData->crisis) {
            ccAddFileListName(15, TownDCCS[game->GetTown()]);
        }
        else {
            ccAddFileListName(15, TownCCS[game->GetTown()]);
        }

        switch (game->GetTown()) {
        case 0:
            ccAddFileListName(15, "WAT1.CCS");
            break;
        case 1:
        case 4:
            ccAddFileListName(15, "town_z.CCS");
            break;
        case 3:
            ccAddFileListName(15, "town_z.CCS");
            break;
        }

        break;
    case 1:
        eventAreaNumber = game->GetField();
        info = FindEventAreaInfo(eventAreaNumber);

        if (game->GetField()) {
            if (info->model == 0) {
                if (info->flag == 3 && !(saveData->eventFlag[314] & 0x4000000000000000L)) {
                    FIELDINFO2[fieldtype].backname[6] = bgnum + '1';

                    ccAddFileListName(16, FIELDINFO2[fieldtype].ccsname);
                    ccAddFileListName(16, FIELDINFO2[fieldtype].backname);
                }
                else {
                    ccAddFileListName(16, FIELDINFO[fieldtype].ccsname);

                    // The crisis keeps the normal field under the hacked sky
                    if (saveData->crisis) {
                        FIELDINFO2[fieldtype].backname[6] = bgnum + '1';
                        ccAddFileListName(16, FIELDINFO2[fieldtype].backname);
                    }
                    else {
                        FIELDINFO[fieldtype].backname[4] = bgnum + '1';
                        ccAddFileListName(16, FIELDINFO[fieldtype].backname);
                    }
                }

                if (game->GetServer() == 0 || game->GetServer() == 1 || game->GetServer() == 2 || game->GetServer() == 3 || game->GetServer() == 4) {
                    ccAddFileListName(16, tobjName[game->GetServer()]);
                }
                ccAddFileListName(16, "field_eff.CCS");

                if (fieldtype == 0 || fieldtype == 1 || fieldtype == 2 || fieldtype == 3) {
                    ccAddFileListName(16, "sfzair1.CCS");
                }
            }
            else {
                evarea = FindEventAreaCCS(eventAreaNumber);
                ccAddFileListName(18, evarea->ccsname);

                if (eventAreaNumber == 8) {
                    ccAddFileListName(18, "se4_8.CCS");
                }
                if (eventAreaNumber == 12) {
                    ccAddFileListName(18, "se4_9.CCS");
                }
                ccAddFileListName(15, "town_z.CCS");
            }
        }
        else {
            if (worldman->hackFlag != 3) {
                ccAddFileListName(16, FIELDINFO[fieldtype].ccsname);
                FIELDINFO[fieldtype].backname[4] = bgnum + '1';
                FIELDINFO2[fieldtype].backname[6] = bgnum + '1';
                if (saveData->crisis) {
                    ccAddFileListName(16, FIELDINFO2[fieldtype].backname);
                }
                else {
                    ccAddFileListName(16, FIELDINFO[fieldtype].backname);
                }
            }
            else {
                FIELDINFO2[fieldtype].backname[6] = bgnum + '1';
                ccAddFileListName(16, FIELDINFO2[fieldtype].ccsname);
                ccAddFileListName(16, FIELDINFO2[fieldtype].backname);
            }
            if (game->GetServer() == 0 || game->GetServer() == 1 || game->GetServer() == 2 || game->GetServer() == 3 || game->GetServer() == 4) {
                ccAddFileListName(16, tobjName[game->GetServer()]);
            }
            ccAddFileListName(16, "field_eff.CCS");

            if (fieldtype == 0 || fieldtype == 1 || fieldtype == 2 || fieldtype == 3) {
                ccAddFileListName(16, "sfzair1.CCS");
            }
        }
        break;
    case 2:

        SetDungeonTexClut();

        if (texType == 1) {
            ccAddFileListName(17, DungeonName2[dungeonType[game->GetDungeon()] * 2]);
        }
        else {
            ccAddFileListName(17, DungeonName[dungeonType[game->GetDungeon()] * 2]);
        }
        if (dungeonType[game->GetDungeon()] == 8 || dungeonType[game->GetDungeon()] == 9) {
            ccAddFileListName(16, "field_eff.CCS");
        }

        switch (eventAreaNumber) {
        case 16:
            ccAddFileListName(18, "se1_7_2.ccs");
            break;
        case 91:
            ccAddFileListName(18, "se3_5_2.ccs");
            break;
        case 23:
            ccAddFileListName(18, "se1_3.ccs");
            break;
        case 25:
            ccAddFileListName(18, "se1_4.ccs");
            break;
        case 71:
            ccAddFileListName(18, "se3_1.ccs");
            break;
        case 77:
            ccAddFileListName(18, "se3_3.ccs");
            break;
        case 101:
            ccAddFileListName(18, "se4_2.ccs");
            break;
        case 48:

            if (game->GetDungeon() == 1) {
                ccAddFileListName(18, "se2_2.ccs");
            }
            break;
        }
        break;
    }
}

void WORLD_MAN::RoomSelect(int floor, int block)
{
    unsigned int bgcol;

    bgcol = 0;
    ccSys->SetClearColor(bgcol);
    dungeon[game->GetDungeon()]->ClearRoom();
    dungeon[game->GetDungeon()]->SetRoom(floor, block);
    dungeon[game->GetDungeon()]->RoomSelect(position, floor, block);
    game->ChangeScene(-2, -2, -2, -2, floor, block);
}

static inline void ChangeSceneDown(ccGame* g, DUNGEON* d)
{
    g->ChangeScene(2, -2, -2, -2, d->GetLevel(), d->GetDownRoom());
}

static inline void ChangeSceneUp(ccGame* g, DUNGEON* d)
{
    g->ChangeScene(2, -2, -2, -2, d->GetLevel(), 0);
}

void WORLD_MAN::Enter(float* pos)
{
    EVENTAREA_INFO* info;
    int n;
    warpFlag = 0;

    switch (flag) {
    case 0:
        break;
    case 1:

        eventAreaNumber = game->GetField();
        info = FindEventAreaInfo(eventAreaNumber);

        if (game->GetField()) {
            if (info->model == 1) {
                switch (eventAreaNumber) {
                case 15:
                    if (game->GetBlock() == 0 || game->GetBlock() == -1) {
                        ((EVENTAREA02*)eventmap)->ChangeBlock(1);
                        game->ChangeScene(-2, -2, -2, -2, -2, 1);
                    }
                    else {
                        ((EVENTAREA02*)eventmap)->ChangeBlock(0);
                        game->ChangeScene(-2, -2, -2, -2, -2, 0);
                    }
                    break;
                case 16:
                case 91:
                    if (game->GetBlock() == 0 || game->GetBlock() == -1) {
                        game->ChangeArea(2, 0);
                    }
                    else {
                        ((EVENTAREA07*)eventmap)->ChangeBlock(0);
                        game->ChangeScene(-2, -2, -2, -2, -2, 0);
                    }
                    break;
                case 66:
                    game->ChangeArea(2, 0);
                    break;
                case 67:
                    break;
                }
            }
            else {
                position[0] = 0.0f;
                position[1] = 0.0f;
                position[2] = 0.0f;
                position[3] = 0.0f;
                game->ChangeArea(2, 0);
            }
        }
        else {
            position[0] = 0.0f;
            position[1] = 0.0f;
            position[2] = 0.0f;
            position[3] = 0.0f;
            game->ChangeArea(2, 0);
        }
        break;
    case 2:

        n = dungeon[game->GetDungeon()]->GotoNextRoom(position, pos);

        if (n == -100) {
            break;
        }
        if (n != 15 && n != -1 && n != -255) {
            game->ChangeScene(-2, -2, -2, -2, -2, n);
        }
        else {
            if (n == 15) {
                if (game->GetFloor() == 0) {
                    if (fieldtype != 4) {
                        if (eventAreaNumber) {
                            game->ChangeArea(1, eventAreaNumber);
                        }
                        else {
                            game->ChangeArea(1, 0);
                        }
                    }
                    else {
                        entryFlag[game->GetDungeon() + 1] = 0;
                        game->ChangeScene(2, -2, -2, 0, 0, GetLastRoom());
                    }
                }
                else {
                    dungeon[game->GetDungeon()]->level--;
                    ChangeSceneDown(game, dungeon[game->GetDungeon()]);
                }
            }
            else if (n == -1) {
                if (fieldtype != 4) {
                    dungeon[game->GetDungeon()]->level++;
                    ChangeSceneUp(game, dungeon[game->GetDungeon()]);
                }
                else {
                    switch (game->GetDungeon()) {
                    case 0:

                        entryFlag[game->GetDungeon() + 1] = 0;
                        lastRoom = game->GetBlock();
                        game->ChangeScene(2, -2, -2, 1, 0, 0);
                        break;
                    case 1:
                        dungeon[game->GetDungeon()]->level++;
                        ChangeSceneUp(game, dungeon[game->GetDungeon()]);
                        break;
                    }
                }
            }
            else if (n == -255) {
                switch (eventAreaNumber) {
                case 27:
                    game->ChangeArea(1, 1);
                    // Fall through
                case 46:
                    game->ChangeArea(1, 2);
                    break;
                case 73:
                    game->ChangeArea(1, 4);
                    break;
                case 47:

                    if (volumeNum == 2) {
                        game->ChangeArea(1, 9);
                    }
                    else {
                        game->ChangeArea(1, 10);
                    }
                    break;
                case 108:
                    game->ChangeArea(1, 12);
                    break;
                case 66:
                    game->ChangeArea(1, 67);
                    break;
                }
            }
        }
        break;
    }
}

void WORLD_MAN::GoField()
{
    switch (flag) {
    case 2:
        if (fieldtype == 4) {
            if (game->GetDungeon() == 1) {
                entryFlag[game->GetDungeon() + 1] = 0;
                game->ChangeScene(2, -2, -2, 0, 0, GetLastRoom());
            }
        }
        else {
            if (eventAreaNumber) {
                game->ChangeArea(1, eventAreaNumber);
            }
            else {
                game->ChangeArea(1, 0);
            }
        }
        break;
    }
}

void WORLD_MAN::GetCenter(float* c)
{
    sceVu0CopyVector(c, centerPos);
}

// 0xFF (dungeonSize: 0) means unset
static void CopyWordParam(WORDPARAM* wp, WORDPARAM* wp2)
{
    if (wp2->fieldType != 0xFF) {
        wp->fieldType = wp2->fieldType;
    }

    if (wp2->dungeonSize) {
        wp->dungeonSize = wp2->dungeonSize;
    }

    if (wp2->weather != 0xFF) {
        wp->weather = wp2->weather;
    }

    if (wp2->ground != 0xFF) {
        wp->ground = wp2->ground;
    }

    if (wp2->object != 0xFF) {
        wp->object = wp2->object;
    }

    if (wp2->areaLevel != 0xFF) {
        wp->areaLevel = wp2->areaLevel;
    }

    if (wp2->enemyOfs != 0xFF) {
        wp->enemyOfs = wp2->enemyOfs;
    }

    if (wp2->itemOfs != 0xFF) {
        wp->itemOfs = wp2->itemOfs;
    }

    if (wp2->circleOfs != 0xFF) {
        wp->circleOfs = wp2->circleOfs;
    }
}

static inline int CheckWeather(int fieldType, int weather)
{
    switch (fieldType) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
        if (weather > 3) {
            weather = 0;
        }
        break;
    case 7:
    case 8:
    case 9:
    case 10:
        if (weather > 7) {
            weather = 0;
        }
        break;
    case 5:
    case 6:
        if (weather == 8) {
            return 4;
        }
        else if (weather == 9) {
            return 5;
        }
        else if (weather > 3) {
            return 0;
        }
        break;
    }

    return weather;
}

// Keywords seed the rolls; keyword parameters, then event areas override

void WORLD_MAN::SimGenerateCode(int w0, int w1, int w2)
{
    int i;
    int j;
    int root;
    WORDPARAM* paramsort[3];
    WORDPARAM* words[3];
    WORDPARAM* tmp;
    WORDPARAM tmpparam[3];
    EVENTAREA_INFO* areaInfo;
    A = w0;
    B = w1;
    C = w2;

    words[0] = GetWordParamPtr(0, 0, w0);
    words[1] = GetWordParamPtr(0, 1, w1);
    words[2] = GetWordParamPtr(0, 2, w2);

    seed = root = w0 * 1000000 + w1 * 1000 + w2;

    fieldSeed = fieldrand(0xFFFFFFFE);
    dungeonSeed[0] = fieldrand(0xFFFFFFFE);
    dungeonSeed[1] = fieldrand(0xFFFFFFFE);
    dungeonSeed[2] = fieldrand(0xFFFFFFFE);

    paramsort[0] = words[0];
    paramsort[1] = words[1];
    paramsort[2] = words[2];

    for (i = 1; i < 3; i++) {
        for (j = i - 1; j >= 0; j--) {
            if (paramsort[j]->pri > paramsort[j + 1]->pri) {
                tmp = paramsort[j];
                paramsort[j] = paramsort[j + 1];
                paramsort[j + 1] = tmp;
            }
            else {
                break;
            }
        }
    }

    wordparam->fieldType = fieldrand(11);
    wordparam->weather = CheckWeather(wordparam->fieldType, fieldrand(10));
    wordparam->dungeonSize = fieldrand(10) + 1;
    wordparam->ground = fieldrand(3);
    wordparam->object = fieldrand(3);
    wordparam->areaLevel = fieldrand(5) + 1;
    wordparam->enemyOfs = fieldrand(20) - 9;
    wordparam->itemOfs = fieldrand(20) - 9;
    wordparam->circleOfs = fieldrand(3);

    for (i = 0; i < 3; i++) {
        memcpy(&tmpparam[i], paramsort[i], sizeof(WORDPARAM));
    }

    CopyWordParam(&tmpparam[0], &tmpparam[1]);
    CopyWordParam(&tmpparam[0], &tmpparam[2]);

    CopyWordParam(wordparam, &tmpparam[0]);

    eventAreaNumber = ccCheckEventAreaNum(w0, w1, w2);

    if (eventAreaNumber) {
        areaInfo = ccGetEventAreaInfo(eventAreaNumber);
        if (areaInfo->circle != 0xFF) {
            wordparam->circleOfs = areaInfo->circle;
        }
        if (areaInfo->enemy != 0xFF) {
            wordparam->enemyOfs = areaInfo->enemy;
        }
        if (areaInfo->item != 0xFF) {
            wordparam->itemOfs = areaInfo->item;
        }

        if (areaInfo->type != 0xFF) {
            wordparam->fieldType = areaInfo->type;
        }
        if (areaInfo->bgnum != 0xFF) {
            wordparam->weather = areaInfo->bgnum;
        }
    }

    wordparam->weather = CheckWeather(wordparam->fieldType, wordparam->weather);
    fieldtype = wordparam->fieldType;
    bgnum = wordparam->weather;
    dungeonType[0] = 0;

    SetDungeonTypeFromField();

    wordparam->ID = root;

    if (A == 131) {
        timeSym = 1;
    }
    else {
        timeSym = 0;
    }

    if (wordparam->dungeonSize > 10) {
        wordparam->dungeonSize = 1;
    }
    dungeonLevelNum = dungeonData[wordparam->dungeonSize].levelMax;
    dungeonRoomNum = dungeonData[wordparam->dungeonSize].roomMax;
}

void WORLD_MAN::SetGenerateCode(int w0, int w1, int w2)
{
    SimGenerateCode(w0, w1, w2);

    if (wordparam->fieldType != 4) {
        game->ChangeArea(1, eventAreaNumber);
    }
    else {
        if (eventAreaNumber == 0) {
            game->ChangeArea(2, 0);
        }
        else {
            game->ChangeScene(2, -2, eventAreaNumber, 0, 0, 0);
        }
    }
}

int WORLD_MAN::GetTime()
{
    if (fieldtype == 4 || fieldtype == 7 || fieldtype == 8 || fieldtype == 9 || fieldtype == 10) {
        switch (bgnum) {
        case 0:
        case 3:
        case 4:
        case 6:
            return 0;

        case 1:
            return 1;

        default:
            return 2;
        }
    }

    else if (fieldtype == 5 || fieldtype == 6) {
        switch (bgnum) {
        case 0:
        case 3:
        case 4:
            return 0;

        case 1:
            return 1;

        default:
            return 2;
        }
    }
    else {
        switch (bgnum) {
        case 0:
        case 3:
            return 0;

        case 1:
            return 1;

        default:
            return 2;
        }
    }
}

int WORLD_MAN::GetBG()
{
    return bgnum;
}

int WORLD_MAN::GetFieldType()
{
    return fieldtype;
}

int WORLD_MAN::CheckLensFlare()
{
    if (hackFlag == 3) {
        return 0;
    }
    if (saveData->crisis == 1) {
        return 0;
    }

    if (GetWeather() == 0 || GetWeather() == 1 || GetWeather() == 4) {
        if (GetTime() == 0 || GetTime() == 1) {
            return 1;
        }
    }

    return 0;
}

// Field types by background count (FIELDINFO): 4, 8 and 6 backgrounds
static inline int WeatherOf4BG(int bgnum)
{
    switch (bgnum) {
    case 0:
    case 1:
    case 2:
        return 0;
    case 3:
        return 1;
    default:
        return 0;
    }
}

static inline int WeatherOf8BG(int bgnum)
{
    switch (bgnum) {
    case 0:
    case 1:
    case 2:
        return 0;
    case 3:
        return 1;
    case 4:
    case 5:
        return 2;
    case 6:
    case 7:
        return 3;
    default:
        return 0;
    }
}

static inline int WeatherOf6BG(int bgnum)
{
    switch (bgnum) {
    case 0:
    case 1:
    case 2:
    case 3:
        return 4;
    default:
        return 5;
    }
}

int WORLD_MAN::GetWeather()
{
    switch (fieldtype) {
    case 0:
    case 1:
    case 2:
    case 3:
        return WeatherOf4BG(bgnum);

    case 4:
    case 7:
    case 8:
    case 9:
    case 10:
        return WeatherOf8BG(bgnum);

    default:
        return WeatherOf6BG(bgnum);
    }
}

void WORLD_MAN::DeleteEvent()
{
    switch (eventAreaNumber) {
    case 0:
        break;
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
        delete (EVENTAREAB0*)eventmap;
        break;
    case 9:
    case 10:
    case 11:
    case 12:
        delete (EVENTAREAB8*)eventmap;
        break;
    case 13:
        delete (EVENTAREA01*)eventmap;
        break;
    case 15:
        delete (EVENTAREA02*)eventmap;
        break;
    case 16:
        delete (EVENTAREA07*)eventmap;
        break;
    case 66:
        delete (EVENTAREA04*)eventmap;
        break;
    case 91:
        delete (EVENTAREA06*)eventmap;
        break;
    case 67:
        delete (EVENTAREA05*)eventmap;
        break;
    case 43:
        delete (EVENTAREA03*)eventmap;
        break;
    case 126:
        delete (EVENTAREA03B*)eventmap;
        break;
    }
}

void WORLD_MAN::SetDungeonTexClut()
{
    int flag;
    EVENTAREA_INFO* info;

    flag = 2;

    texType = 0;
    clutType = flag;

    if (eventAreaNumber == 120) {
        return;
    }

    if (eventAreaNumber) {
        info = FindEventAreaInfo(eventAreaNumber);
        flag = info->flag;
    }
    else {
        flag = 0;
    }
    switch (game->GetServer()) {
    case 0:
        switch (fieldtype) {
        case 0:
            texType = 1;
            break;
        case 1:
            texType = 1;
            break;
        case 2:
            break;
        case 3:
            break;
        case 4:
            break;
        case 5:
            break;
        case 6:
            break;
        case 7:
            break;
        case 8:
            texType = 1;
            break;
        case 9:
            break;
        case 10:
            texType = 1;
            break;
        }
        break;
    case 1:
        switch (fieldtype) {
        case 0:
            texType = 1;
            break;
        case 1:
            texType = 1;
            clutType = 3;
            break;
        case 2:
            clutType = 3;
            break;
        case 3:
            clutType = 3;
            break;
        case 4:
            clutType = 3;
            break;

        case 7:
            clutType = 3;
            break;
        case 8:
            texType = 1;
            break;
        case 9:
            clutType = 3;
            break;
        case 10:
            texType = 1;
            break;
        }
        break;
    case 2:
        switch (fieldtype) {
        case 0:
            texType = 1;
            clutType = 3;
            break;
        case 1:
            texType = 1;
            clutType = 3;
            break;
        case 2:
            clutType = 3;
            break;
        case 3:
            clutType = 3;
            break;
        case 4:
            clutType = 3;
            break;
        case 5:
            clutType = 3;
            break;
        case 6:
            clutType = 3;
            break;
        case 7:
            clutType = 3;
            break;
        case 8:
            texType = 1;
            clutType = 3;
            break;
        case 9:
            clutType = 3;
            break;
        case 10:
            texType = 1;
            clutType = 3;
            break;
        }
        break;
    case 3:
        switch (fieldtype) {
        case 0:
            texType = 1;
            clutType = 3;
            break;
        case 1:
            texType = 1;
            clutType = 4;
            break;
        case 2:
            clutType = 4;
            break;
        case 3:
            clutType = 4;
            break;
        case 4:
            clutType = 4;
            break;
        case 5:
            clutType = 3;
            break;
        case 6:
            clutType = 3;
            break;
        case 7:
            clutType = 3;
            break;
        case 8:
            texType = 1;
            clutType = 3;
            break;
        case 9:
            clutType = 4;
            break;
        case 10:
            texType = 1;
            clutType = 3;
            break;
        }
        break;
    case 4:
        switch (fieldtype) {
        case 0:
            texType = 1;
            clutType = 4;
            break;
        case 1:
            texType = 1;
            clutType = 4;
            break;
        case 2:
            clutType = 4;
            break;
        case 3:
            clutType = 4;
            break;
        case 4:
            clutType = 4;
            break;
        case 5:
            clutType = 4;
            break;
        case 6:
            clutType = 4;
            break;
        case 7:
            clutType = 4;
            break;
        case 8:
            texType = 1;
            clutType = 4;
            break;
        case 9:
            clutType = 4;
            break;
        case 10:
            texType = 1;
            clutType = 4;
            break;
        }
        break;
    }
}

void WORLD_MAN::GO(int f)
{
    static int fogflag = 0;
    int i;
    EVENTAREA_INFO* info;
    int dseed;

    mapAlpha = 1.0f;
    dof->ox = 0.0f;
    dof2->ox = 0.0f;
    bgLayer[0] = new ccLayer(-100, sysLayer.view);
    bgLayer[0]->SetFrame(0, 0, 512, 384);
    bgLayer[1] = new ccLayer(-90, sysLayer.view);
    bgLayer[1]->SetFrame(0, 0, 512, 384);
    bgLayer[2] = new ccLayer(-80, sysLayer.view);
    bgLayer[2]->SetFrame(0, 0, 512, 384);
    bgLayer[3] = new ccLayer(-70, sysLayer.view);
    bgLayer[3]->SetFrame(0, 0, 512, 384);
    bgLayer[4] = new ccLayer(-60, sysLayer.view);
    bgLayer[4]->SetFrame(0, 0, 512, 384);
    bgLayer[5] = new ccLayer(-50, sysLayer.view);
    bgLayer[5]->SetFrame(0, 0, 512, 384);
    bgLayer[6] = new ccLayer(-45, sysLayer.view);
    bgLayer[6]->SetFrame(0, 0, 512, 384);
    bgLayer[7] = new ccLayer(-40, sysLayer.view);
    bgLayer[7]->SetFrame(0, 0, 512, 384);
    bgLayer[8] = new ccLayer(-35, sysLayer.view);
    bgLayer[8]->SetFrame(0, 0, 512, 384);
    bgLayer[9] = new ccLayer(-30, sysLayer.view);
    bgLayer[9]->SetFrame(0, 0, 512, 384);
    objLayer = new ccLayer(0, sysLayer.view);
    objLayer->SetFrame(0, 0, SCREEN_W, SCREEN_H);
    obj2Layer = new ccLayer(-10, sysLayer.view);
    obj2Layer->SetFrame(0, 0, SCREEN_W, SCREEN_H);
    floorLayer = new ccLayer(-20, sysLayer.view);
    floorLayer->SetFrame(0, 0, SCREEN_W, SCREEN_H);
    charLayer = new ccLayer(10, sysLayer.view);
    charLayer->SetFrame(0, 0, SCREEN_W, SCREEN_H);
    effLayer = new ccLayer(20, sysLayer.view);
    effLayer->SetFrame(0, 0, SCREEN_W, SCREEN_H);
    refLayer = new ccLayer(30, sysLayer.view);
    refLayer->SetFrame(0, 0, SCREEN_W, SCREEN_H);
    refLayer2 = new ccLayer(5, sysLayer.view);
    refLayer2->SetFrame(0, 0, SCREEN_W, SCREEN_H);
    if (shadow) {
        delete shadow;
        shadow = 0;
    }

    if (shadow2) {
        delete shadow2;
        shadow2 = 0;
    }

    centerPos[0] = 0.0f;
    centerPos[1] = 0.0f;
    hackFlag = 2;

    flag = f;
    if (f != 2) {
        switch (f) {
        case 0:
            for (i = 0; i < 4; i++) {
                entryFlag[i] = 0;
            }

            position[0] = 0.0f;
            position[1] = 0.0f;
            position[2] = 0.0f;
            position[3] = 0.0f;
            minx = -24000.0f;
            miny = -24000.0f;
            maxx = 24000.0f;
            maxy = 24000.0f;
            if (roottown == 0) {
                switch (game->GetTown()) {
                case 0:
                    roottown = new ROOTTOWN01();
                    break;
                case 1:
                    roottown = new ROOTTOWN02();
                    break;
                case 2:
                    roottown = new ROOTTOWN03();
                    break;
                case 3:
                    roottown = new ROOTTOWN04();
                    break;
                case 4:
                    roottown = new ROOTTOWN05();
                    break;
                case 5:
                    roottown = new ROOTTOWN06();
                    break;
                }
            }

            GateNum = 0;
            break;
        case 1:
            for (i = 1; i < 4; i++) {
                entryFlag[i] = 0;
            }

            eventAreaNumber = game->GetField();
            info = FindEventAreaInfo(eventAreaNumber);
            switch (fieldtype) {
            case 0:
                defSE = 0x20F0;
                break;
            case 1:
                defSE = 0x20F0;
                break;
            case 2:
                defSE = 0x90B0C0;
                break;
            case 3:
                defSE = 0x90B0C0;
                break;
            case 5:
                defSE = 0xE0E0E0;
                break;
            case 6:
                defSE = 0xD0D0D0;
                break;
            case 7:
                defSE = 0x405060;
                break;
            case 8:
                defSE = 0x6040;
                break;
            case 9:
                defSE = 0x6040;
                break;
            case 10:
                defSE = 0xC000;
                break;
            default:
                defSE = 0xC000;
                break;
            }

            if (game->GetField() == 0) {
                seed = fieldSeed;
                randcnt = 0;
                eventAreaFlag = 0;
                position[0] = 0.0f;
                position[1] = 0.0f;
                position[2] = 0.0f;
                position[3] = 0.0f;
                minx = 0.0f;
                miny = 0.0f;
                maxx = 48000.0f;
                maxy = 48000.0f;
                if (world == 0) {
                    world = new WORLD();
                    world->SetHackFlag(hackFlag);
                    if (saveData->eventFlag[314] & 0x4000000000000000L) {
                        world->SetHackFlag(2);
                        worldman->hackFlag = 2;
                    }

                    world->Init();
                    world->Generate();
                }
            }
            else if (info->model == 0) {
                seed = fieldSeed;
                randcnt = 0;
                eventAreaFlag = 0;
                position[0] = 0.0f;
                position[1] = 0.0f;
                position[2] = 0.0f;
                position[3] = 0.0f;
                minx = 0.0f;
                miny = 0.0f;
                maxx = 48000.0f;
                maxy = 48000.0f;
                if (world == 0) {
                    world = new WORLD();
                    world->SetHackFlag(info->flag);
                    worldman->hackFlag = info->flag;
                    if (saveData->eventFlag[314] & 0x4000000000000000L) {
                        world->SetHackFlag(2);
                        worldman->hackFlag = 2;
                    }

                    world->Init();
                    world->Generate();
                }
            }
            else {
                eventAreaFlag = 1;
                position[0] = 0.0f;
                position[1] = 0.0f;
                position[2] = 0.0f;
                position[3] = 0.0f;
                minx = -48000.0f;
                miny = -48000.0f;
                maxx = 48000.0f;
                maxy = 48000.0f;
                if (eventmap == 0) {
                    switch (eventAreaNumber) {
                    case 1:
                    case 2:
                    case 3:
                    case 4:
                    case 5:
                    case 6:
                    case 7:
                    case 8:
                        eventmap = new EVENTAREAB0();
                        break;
                    case 9:
                    case 10:
                    case 11:
                    case 12:
                        eventmap = new EVENTAREAB8();
                        break;
                    case 0xD:
                        eventmap = new EVENTAREA01();
                        break;
                    case 0xF:
                        eventmap = new EVENTAREA02();
                        break;
                    case 0x10:
                        eventmap = new EVENTAREA07();
                        break;
                    case 0x42:
                        eventmap = new EVENTAREA04();
                        break;
                    case 0x5B:
                        eventmap = new EVENTAREA06();
                        break;
                    case 0x43:
                        eventmap = new EVENTAREA05();
                        break;
                    case 0x2B:
                        eventmap = new EVENTAREA03();
                        break;
                    case 0x7E:
                        eventmap = new EVENTAREA03B();
                        break;
                    default:
                        ccHalt();
                        break;
                    }
                }
            }
            break;
        }
    }
    else {
        minx = 0.0f;
        miny = 0.0f;
        maxx = 60000.0f;
        maxy = 60000.0f;
        dungeonback = 0;
        info = FindEventAreaInfo(eventAreaNumber);
        if ((eventAreaNumber != 0) && (info != 0)) {
            worldman->hackFlag = info->flag;
            if (saveData->eventFlag[314] & 0x4000000000000000L) {
                worldman->hackFlag = 2;
            }
        }

        if (dungeon[game->GetDungeon()] == 0) {
            seed = dungeonSeed[game->GetDungeon()];
            randcnt = 0;
            dungeon[game->GetDungeon()] = new DUNGEON(game->GetDungeon());
            dungeon[game->GetDungeon()]->Generate();
            dungeon[game->GetDungeon()]->GetStartPosition(position);
        }
        else if (worldman->prevFlag != 0) {
            dungeon[game->GetDungeon()]->ClearRoom();
            dungeon[game->GetDungeon()]->SetRoom(worldman->prevFloor, worldman->prevBlock);
            worldman->prevFlag = 0;
        }

        if ((worldman->fieldtype == 4) && (game->GetDungeonPrev() == 1) && (lastRoom == game->GetBlock()) && (game->GetDungeon() == 0)) {
            dseed = seed;
            sceVu0CopyVector(position, dungeon[0]->startpos[0][1]);
            dungeon[game->GetDungeon()]->ClearRoom();
            dungeon[game->GetDungeon()]->SetRoom(0, lastRoom);
            seed = dseed;
            randcnt = 0;
            dungeonback = 1;
        }
    }

    shadow = new ccShadowPacket(objLayer->priority + 2, sysLayer.view);
    shadow->SetBuffer(896, 0, 256, 256);
    shadow->SetZBuffer(48, 960, 0);
    shadow->SetShift(14);
    shadow->SetAlpha(48);
    shadow2 = new ccShadowPacket(objLayer->priority + 2, sysLayer.view);
    shadow2->SetBuffer(896, 0, 128, 128);
    shadow2->SetZBuffer(48, 960, 0);
    shadow2->SetMulti(2);
    shadow2->SetShift(14);
    shadow2->SetAlpha(32);
    ccDrawEnv::active->SetShadowPacket(shadow);
    sceVu0CopyVector(ccDrawEnv::active->shadowVector, lightDirc);
}

void WORLD_MAN::Draw()
{
    switch (flag) {
    case 0:
        roottown->Draw();
        break;
    case 1:
        if (game->field == 0) {
            world->Draw();
        }
        else if (eventAreaFlag == 1) {
            eventmap->Draw();
        }
        else {
            world->Draw();
        }
        break;
    case 2:
        dungeon[game->dungeon]->Draw();
        break;
    }
}

void WORLD_MAN::SetCenter(float x, float y)
{
    centerPos[0] = x;
    centerPos[1] = y;

    switch (flag) {
    case 0:
        roottown->SetCenter(x, y);
        break;
    case 1:
        if (game->field == 0) {
            world->SetCenter(x, y);
        }

        else if (eventAreaFlag == 1) {
            eventmap->SetCenter(x, y);
        }
        else {
            world->SetCenter(x, y);
        }
        break;
    case 2:
        dungeon[game->dungeon]->SetCenter(x, y);
        break;
    }
}

void WORLD_MAN::AddCenter(float x, float y)
{
    centerPos[0] += x;
    centerPos[1] += y;

    switch (flag) {
    case 0:
        roottown->AddCenter(x, y);
        break;
    case 1:
        if (game->field == 0) {
            world->AddCenter(x, y);
        }

        else if (eventAreaFlag == 1) {
            eventmap->AddCenter(x, y);
        }
        else {
            world->AddCenter(x, y);
        }
        break;
    case 2:
        dungeon[game->dungeon]->AddCenter(x, y);
        break;
    }
}

float WORLD_MAN::GetHeight(float x, float y)
{
    switch (flag) {
    case 0:
        return roottown->GetHeight(x, y);

    case 1:
        if (game->field == 0) {
            return world->GetHeight(x, y);
        }

        else if (eventAreaFlag == 0) {
            return world->GetHeight(x, y);
        }
        break;

    case 2:
        return dungeon[game->dungeon]->GetHeight(x, y);
    }

    return 0.0f;
}

void WORLD_MAN::SetCharPosition(float* p, float* f0, float* f1, float* f2)
{
    sceVu0FVECTOR pos;
    sceVu0FVECTOR temp = { 0.0f, 0.0f, 0.0f, 1.0f };
    sceVu0FVECTOR rot = { 0.0f, 0.0f, 0.0f, 1.0f };
    sceVu0FMATRIX m;

    switch (flag) {
    case 0:
        switch (game->GetTown()) {
        case 0:
            p[1] = 0.0f;
            p[2] = 5600.0f;
            p[3] = 600.0f;
            p[4] = 0.0f;
            break;
        case 1:
            p[1] = 0.0f;
            p[2] = 3500.0f;
            p[3] = 0.0f;
            p[4] = 0.0f;
            break;
        case 2:
            p[1] = 0.0f;
            p[2] = 600.0f;
            p[3] = 0.0f;
            p[4] = 0.0f;
            break;
        case 3:
            p[1] = 0.0f;
            p[2] = 6000.0f;
            p[3] = 0.0f;
            p[4] = 0.0f;
            break;
        case 4:
            p[1] = 600.0f;
            p[2] = -3900.0f;
            p[3] = 0.0f;
            p[4] = 3.1415927f;
            break;
        }

        if (f0[0] != -1.0f) {
            f0[1] = 200.0f + p[1];
            f0[2] = 100.0f + p[2];
            f0[3] = p[3];
            f0[4] = p[4];
        }

        if (f1[0] != -1.0f) {
            f1[1] = p[1] - 200.0f;
            f1[2] = 100.0f + p[2];
            f1[3] = p[3];
            f1[4] = p[4];
        }

        if (f2[0] != -1.0f) {
            f2[1] = p[1];
            f2[2] = 300.0f + p[2];
            f2[3] = p[3];
            f2[4] = p[4];
        }
        break;
    case 1:
        if (game->GetField() != 0) {
            if (eventAreaFlag == 1) {
                p[1] = eventStartPos[0];
                p[2] = eventStartPos[1];
                p[3] = eventStartPos[2];
                p[4] = eventStartPos[3];
                switch (game->GetField()) {
                case 0x10:
                case 0x42:
                    if (f0[0] != -1.0f) {
                        f0[1] = 200.0f + p[1];
                        f0[2] = p[2] - 150.0f;
                        f0[3] = p[3];
                        f0[4] = p[4];
                    }

                    if (f1[0] != -1.0f) {
                        f1[1] = p[1] - 200.0f;
                        f1[2] = p[2] - 150.0f;
                        f1[3] = p[3];
                        f1[4] = p[4];
                    }

                    if (f2[0] != -1.0f) {
                        f2[1] = p[1];
                        f2[2] = 300.0f + p[2];
                        f2[3] = p[3];
                        f2[4] = p[4];
                        return;
                    }
                    break;
                case 0xC:
                    p[1] = 82.0f;
                    p[2] = -11122.0f;
                    p[3] = 910.0f;
                    p[4] = 3.1415927f;
                    if (f0[0] != -1.0f) {
                        f0[1] = -54.0f;
                        f0[2] = -11525.0f;
                        f0[3] = 910.0f;
                        f0[4] = p[4];
                    }

                    if (f1[0] != -1.0f) {
                        f1[1] = 256.0f;
                        f1[2] = -11519.0f;
                        f1[3] = 910.0f;
                        f1[4] = p[4];
                    }

                    if (f2[0] != -1.0f) {
                        f2[1] = p[1];
                        f2[2] = 300.0f + p[2];
                        f2[3] = p[3];
                        f2[4] = p[4];
                        return;
                    }
                    break;
                default:
                    if (f0[0] != -1.0f) {
                        f0[1] = 300.0f + p[1];
                        f0[2] = 150.0f + p[2];
                        f0[3] = p[3];
                        f0[4] = p[4];
                    }

                    if (f1[0] != -1.0f) {
                        f1[1] = p[1] - 300.0f;
                        f1[2] = 150.0f + p[2];
                        f1[3] = p[3];
                        f1[4] = p[4];
                    }

                    if (f2[0] != -1.0f) {
                        f2[1] = p[1];
                        f2[2] = 300.0f + p[2];
                        f2[3] = p[3];
                        f2[4] = p[4];
                        return;
                    }
                    break;
                }
            }
            else {
                if (game->areaPrev == 2) {
                    switch (fieldtype) {
                    case 10:
                        position[0] = 900.0f + dungeonPos[0][0];
                        position[1] = dungeonPos[0][1];
                        position[2] = 500.0f + dungeonPos[0][2];
                        position[3] = 1.57f;
                        break;
                    case 6:
                        position[0] = dungeonPos[0][0];
                        position[1] = 900.0f + dungeonPos[0][1];
                        position[2] = 500.0f + dungeonPos[0][2];
                        position[3] = 3.1415927f;
                        break;
                    default:
                        position[0] = dungeonPos[0][0];
                        position[1] = dungeonPos[0][1] - 900.0f;
                        position[2] = 500.0f + dungeonPos[0][2];
                        position[3] = 0.0f;
                        break;
                    }
                }
                else {
                    position[0] = fieldStartPos[0];
                    position[1] = fieldStartPos[1];
                    position[2] = fieldStartPos[2];
                    position[3] = 0.0f;
                }

                p[1] = position[0];
                p[2] = position[1];
                p[3] = position[2];
                p[4] = position[3];
                if (f0[0] != -1.0f) {
                    f0[1] = 200.0f + p[1];
                    f0[2] = 100.0f + p[2];
                    f0[3] = p[3];
                    f0[4] = p[4];
                }

                if (f1[0] != -1.0f) {
                    f1[1] = p[1] - 200.0f;
                    f1[2] = 100.0f + p[2];
                    f1[3] = p[3];
                    f1[4] = p[4];
                }

                if (f2[0] != -1.0f) {
                    f2[1] = p[1];
                    f2[2] = 300.0f + p[2];
                    f2[3] = p[3];
                    f2[4] = p[4];
                    return;
                }
            }
        }
        else {
            if (game->areaPrev == 2) {
                switch (fieldtype) {
                case 10:
                    position[0] = 900.0f + dungeonPos[0][0];
                    position[1] = dungeonPos[0][1];
                    position[2] = 500.0f + dungeonPos[0][2];
                    position[3] = 1.57f;
                    break;
                case 6:
                    position[0] = dungeonPos[0][0];
                    position[1] = 900.0f + dungeonPos[0][1];
                    position[2] = 500.0f + dungeonPos[0][2];
                    position[3] = 3.1415927f;
                    break;
                default:
                    position[0] = dungeonPos[0][0];
                    position[1] = dungeonPos[0][1] - 900.0f;
                    position[2] = 500.0f + dungeonPos[0][2];
                    position[3] = 0.0f;
                    break;
                }
            }
            else {
                position[0] = fieldStartPos[0];
                position[1] = fieldStartPos[1];
                position[2] = fieldStartPos[2];
                position[3] = 0.0f;
            }

            p[1] = position[0];
            p[2] = position[1];
            p[3] = position[2];
            p[4] = position[3];
            if (f0[0] != -1.0f) {
                f0[1] = 200.0f + p[1];
                f0[2] = 100.0f + p[2];
                f0[3] = p[3];
                f0[4] = p[4];
            }

            if (f1[0] != -1.0f) {
                f1[1] = p[1] - 200.0f;
                f1[2] = 100.0f + p[2];
                f1[3] = p[3];
                f1[4] = p[4];
            }

            if (f2[0] != -1.0f) {
                f2[1] = p[1];
                f2[2] = 300.0f + p[2];
                f2[3] = p[3];
                f2[4] = p[4];
                return;
            }
        }
        break;
    case 2:
        p[1] = position[0];
        p[2] = position[1];
        p[3] = position[2];
        rot[2] = p[4] = position[3];
        if (f0[0] != -1.0f) {
            temp[0] = 300.0f;
            temp[1] = -150.0f;
            temp[2] = 0.0f;
            sceVu0UnitMatrix(m);
            sceVu0RotMatrix(m, m, rot);
            sceVu0ApplyMatrix(pos, m, temp);
            pos[0] += p[1];
            pos[1] += p[2];
            pos[2] += p[3];
            f0[1] = pos[0];
            f0[2] = pos[1];
            f0[3] = pos[2];
            f0[4] = p[4];
        }

        if (f1[0] != -1.0f) {
            temp[0] = -300.0f;
            temp[1] = -150.0f;
            temp[2] = 0.0f;
            sceVu0UnitMatrix(m);
            sceVu0RotMatrix(m, m, rot);
            sceVu0ApplyMatrix(pos, m, temp);
            pos[0] += p[1];
            pos[1] += p[2];
            pos[2] += p[3];
            f1[1] = pos[0];
            f1[2] = pos[1];
            f1[3] = pos[2];
            f1[4] = p[4];
        }

        if (f2[0] != -1.0f) {
            temp[0] = 0.0f;
            temp[1] = -300.0f;
            temp[2] = 0.0f;
            sceVu0UnitMatrix(m);
            sceVu0RotMatrix(m, m, rot);
            sceVu0ApplyMatrix(pos, m, temp);
            pos[0] += p[1];
            pos[1] += p[2];
            pos[2] += p[3];
            f2[1] = pos[0];
            f2[2] = pos[1];
            f2[3] = pos[2];
            f2[4] = p[4];
        }
        break;
    }
}

void WORLD_MAN::SetStartPos(float* pos)
{
    switch (flag) {
    case 1:
        if (game->field != 0) {
            if (eventAreaFlag == 1) {
                sceVu0CopyVector(eventStartPos, pos);
            }
            else {
                sceVu0CopyVector(fieldStartPos, pos);
            }
        }
        else {
            sceVu0CopyVector(fieldStartPos, pos);
        }
        break;
    }
}

void WORLD_MAN::EntryGimmick()
{
    switch (flag) {
    case 1:
        if (game->GetField() == 0) {
            if (entryFlag[0] == 0) {
                world->SetFood();
                world->SetMagicCircle();
                world->SetSpecialObj();
            }
        }
        else {
            if (eventAreaFlag == 0) {
                if (entryFlag[0] == 0) {
                    world->SetFood();
                    world->SetMagicCircle();
                    world->SetSpecialObj();
                }
            }
        }

        break;

    case 2:
        if (entryFlag[game->GetDungeon() + 1] == 0) {
            dungeon[game->GetDungeon()]->SetItemBox();

            if (volumeNum != 2 || game->GetField() != 27) {
                dungeon[game->GetDungeon()]->SetMagicCircle();
            }
            dungeon[game->GetDungeon()]->SetIDOL();
            entryFlag[game->GetDungeon() + 1] = 1;
        }

        dungeon[game->GetDungeon()]->EntryBreakObject();
        break;
    }
}

void WORLD_MAN::SetActiveLayer(int layer)
{
    switch (layer) {
    case 0:
        ccLayer::active = &sysLayer;
        break;
    case 1:
        ccLayer::active = objLayer;
        break;
    case 2:
        ccLayer::active = obj2Layer;
        break;
    case 4:
        ccLayer::active = floorLayer;
        break;
    case 3:
        ccLayer::active = effLayer;
        break;
    case 6:
        ccLayer::active = refLayer;
        break;
    case 7:
        ccLayer::active = refLayer2;
        break;
    case 5:
        ccLayer::active = charLayer;
        break;
    }
    return;
}

int WORLD_MAN::GetTownType()
{
    return game->town;
}

int WORLD_MAN::GetDungeonType()
{
    return dungeonType[game->dungeon];
}

int WORLD_MAN::CheckEventArea()
{
    return eventAreaFlag;
}

int WORLD_MAN::GetEventAreaNumber()
{
    return eventAreaNumber;
}

void WORLD_MAN::SetLightDirection(ccDistantLight* light)
{
    mainLight = light;
    light->GetDirc(lightDirc);
}

// Mutation
void WORLD_MAN::SetLightDirc(float* dirc)
{
    sceVu0CopyVector(lightDirc, dirc);
}

void WORLD_MAN::SleepDistantLight()
{
    mainLight->SetIntensity(0.3f);
}

void WORLD_MAN::AwakeDistantLight()
{
    mainLight->SetIntensity(1.0f);
}

// A dungeon map cell spans 300 world units, with its center 150 units from each edge.
void WORLD_MAN::Get2DPos(float* pos3d, float* pos2d)
{
    switch (flag) {
    case 2:
        pos2d[0] = pos3d[0] / 300.0f;
        pos2d[1] = pos3d[1] / 300.0f;
        break;
    }
}

void WORLD_MAN::Get3DPos(float* pos3d, float* pos2d)
{
    switch (flag) {
    case 2:
        pos3d[0] = pos2d[0] * 300.0f + 150.0f;
        pos3d[1] = pos2d[1] * 300.0f + 150.0f;
        pos3d[2] = 0.0f;
        pos3d[3] = 1.0f;
        break;
    }
    return;
}

unsigned char* WORLD_MAN::Get2DMapPtr()
{
    return dungeon[game->dungeon]->smallmap[dungeon[game->dungeon]->level][0];
}

void WORLD_MAN::Get2DMapInfo(int* data)
{
    // The minimap uses the corner and side length of the current room in map cells.
    switch (flag) {
    case 2:
        dungeon[game->dungeon]->GetRoom2DPos(data);
        break;
    }
    return;
}

WORDPARAM* WORLD_MAN::GetWordParamPtr(int, int part, int id)
{
    WORDPARAM* res;
    WORDPARAM* top;
    int i;
    int num;

    switch (part) {
    case 0:
        top = word_a1;
        num = sizeof(word_a1) / sizeof(WORDPARAM);
        break;
    case 1:
        top = word_b1;
        num = sizeof(word_b1) / sizeof(WORDPARAM);
        break;
    case 2:
        top = word_c1;
        num = sizeof(word_c1) / sizeof(WORDPARAM);
        break;
    }
    for (i = 0; i < num; i++) {
        if (id == top[i].ID) {
            res = &top[i];
            return res;
        }
    }

    switch (part) {
    case 0:
        top = word_a2;
        num = sizeof(word_a2) / sizeof(WORDPARAM);
        break;
    case 1:
        top = word_b2;
        num = sizeof(word_b2) / sizeof(WORDPARAM);
        break;
    case 2:
        top = word_c2;
        num = sizeof(word_c2) / sizeof(WORDPARAM);
        break;
    }
    for (i = 0; i < num; i++) {
        if (id == top[i].ID) {
            res = &top[i];
            return res;
        }
    }

    switch (part) {
    case 0:
        top = word_a3;
        num = sizeof(word_a3) / sizeof(WORDPARAM);
        break;
    case 1:
        top = word_b3;
        num = sizeof(word_b3) / sizeof(WORDPARAM);
        break;
    case 2:
        top = word_c3;
        num = sizeof(word_c3) / sizeof(WORDPARAM);
        break;
    }
    for (i = 0; i < num; i++) {
        if (id == top[i].ID) {
            res = &top[i];
            return res;
        }
    }

    switch (part) {
    case 0:
        top = word_a4;
        num = sizeof(word_a4) / sizeof(WORDPARAM);
        break;
    case 1:
        top = word_b4;
        num = sizeof(word_b4) / sizeof(WORDPARAM);
        break;
    case 2:
        top = word_c4;
        num = sizeof(word_c4) / sizeof(WORDPARAM);
        break;
    }
    for (i = 0; i < num; i++) {
        if (id == top[i].ID) {
            res = &top[i];
            return res;
        }
    }

    return 0;
}

WORDPARAM* WORLD_MAN::GetWordParamPtr(int id)
{
    WORDPARAM* res;
    WORDPARAM* top;
    int i;
    int num;

    top = word_a1;
    num = sizeof(word_a1) / sizeof(WORDPARAM);
    for (i = 0; i < num; i++) {
        if (id == top[i].ID) {
            res = &top[i];
            return res;
        }
    }
    top = word_b1;
    num = sizeof(word_b1) / sizeof(WORDPARAM);
    for (i = 0; i < num; i++) {
        if (id == top[i].ID) {
            res = &top[i];
            return res;
        }
    }
    top = word_c1;
    num = sizeof(word_c1) / sizeof(WORDPARAM);
    for (i = 0; i < num; i++) {
        if (id == top[i].ID) {
            res = &top[i];
            return res;
        }
    }

    top = word_a2;
    num = sizeof(word_a2) / sizeof(WORDPARAM);
    for (i = 0; i < num; i++) {
        if (id == top[i].ID) {
            res = &top[i];
            return res;
        }
    }
    top = word_b2;
    num = sizeof(word_b2) / sizeof(WORDPARAM);
    for (i = 0; i < num; i++) {
        if (id == top[i].ID) {
            res = &top[i];
            return res;
        }
    }
    top = word_c2;
    num = sizeof(word_c2) / sizeof(WORDPARAM);
    for (i = 0; i < num; i++) {
        if (id == top[i].ID) {
            res = &top[i];
            return res;
        }
    }

    top = word_a3;
    num = sizeof(word_a3) / sizeof(WORDPARAM);
    for (i = 0; i < num; i++) {
        if (id == top[i].ID) {
            res = &top[i];
            return res;
        }
    }
    top = word_b3;
    num = sizeof(word_b3) / sizeof(WORDPARAM);
    for (i = 0; i < num; i++) {
        if (id == top[i].ID) {
            res = &top[i];
            return res;
        }
    }
    top = word_c3;
    num = sizeof(word_c3) / sizeof(WORDPARAM);
    for (i = 0; i < num; i++) {
        if (id == top[i].ID) {
            res = &top[i];
            return res;
        }
    }

    top = word_a4;
    num = sizeof(word_a4) / sizeof(WORDPARAM);
    for (i = 0; i < num; i++) {
        if (id == top[i].ID) {
            res = &top[i];
            return res;
        }
    }
    top = word_b4;
    num = sizeof(word_b4) / sizeof(WORDPARAM);
    for (i = 0; i < num; i++) {
        if (id == top[i].ID) {
            res = &top[i];
            return res;
        }
    }
    top = word_c4;
    num = sizeof(word_c4) / sizeof(WORDPARAM);
    for (i = 0; i < num; i++) {
        if (id == top[i].ID) {
            res = &top[i];
            return res;
        }
    }

    return 0;
}

WORDPARAM* WORLD_MAN::GetWordParamFromEvCode(int evcode, int part)
{
    WORDPARAM* res;
    WORDPARAM* top;
    int i;
    int num;
    EVENTAREA_INFO* info;
    info = FindEventAreaInfo(evcode);

    switch (part) {
    case 0:
        top = word_a1;
        num = sizeof(word_a1) / sizeof(WORDPARAM);
        for (i = 0; i < num; i++) {
            if (strcmp(top[i].word, info->wordA) == 0) {
                res = &top[i];
                return res;
            }
        }
        break;
    case 1:
        top = word_b1;
        num = sizeof(word_b1) / sizeof(WORDPARAM);
        for (i = 0; i < num; i++) {
            if (strcmp(top[i].word, info->wordB) == 0) {
                res = &top[i];
                return res;
            }
        }
        break;
    case 2:
        top = word_c1;
        num = sizeof(word_c1) / sizeof(WORDPARAM);
        for (i = 0; i < num; i++) {
            if (strcmp(top[i].word, info->wordC) == 0) {
                res = &top[i];
                return res;
            }
        }
        break;
    }

    switch (part) {
    case 0:
        top = word_a2;
        num = sizeof(word_a2) / sizeof(WORDPARAM);
        for (i = 0; i < num; i++) {
            if (strcmp(top[i].word, info->wordA) == 0) {
                res = &top[i];
                return res;
            }
        }
        break;
    case 1:
        top = word_b2;
        num = sizeof(word_b2) / sizeof(WORDPARAM);
        for (i = 0; i < num; i++) {
            if (strcmp(top[i].word, info->wordB) == 0) {
                res = &top[i];
                return res;
            }
        }
        break;
    case 2:
        top = word_c2;
        num = sizeof(word_c2) / sizeof(WORDPARAM);
        for (i = 0; i < num; i++) {
            if (strcmp(top[i].word, info->wordC) == 0) {
                res = &top[i];
                return res;
            }
        }
        break;
    }

    switch (part) {
    case 0:
        top = word_a3;
        num = sizeof(word_a3) / sizeof(WORDPARAM);
        for (i = 0; i < num; i++) {
            if (strcmp(top[i].word, info->wordA) == 0) {
                res = &top[i];
                return res;
            }
        }
        break;
    case 1:
        top = word_b3;
        num = sizeof(word_b3) / sizeof(WORDPARAM);
        for (i = 0; i < num; i++) {
            if (strcmp(top[i].word, info->wordB) == 0) {
                res = &top[i];
                return res;
            }
        }
        break;
    case 2:
        top = word_c3;
        num = sizeof(word_c3) / sizeof(WORDPARAM);
        for (i = 0; i < num; i++) {
            if (strcmp(top[i].word, info->wordC) == 0) {
                res = &top[i];
                return res;
            }
        }
        break;
    }

    switch (part) {
    case 0:
        top = word_a4;
        num = sizeof(word_a4) / sizeof(WORDPARAM);
        for (i = 0; i < num; i++) {
            if (strcmp(top[i].word, info->wordA) == 0) {
                return &top[i];
            }
        }
        break;
    case 1:
        top = word_b4;
        num = sizeof(word_b4) / sizeof(WORDPARAM);
        for (i = 0; i < num; i++) {
            if (strcmp(top[i].word, info->wordB) == 0) {
                return &top[i];
            }
        }
        break;
    case 2:
        top = word_c4;
        num = sizeof(word_c4) / sizeof(WORDPARAM);
        for (i = 0; i < num; i++) {
            if (strcmp(top[i].word, info->wordC) == 0) {
                return &top[i];
            }
        }
        break;
    }

    return 0;
}

int WORLD_MAN::GetWordParamPart(int id)
{
    WORDPARAM* res; // Unused
    WORDPARAM* top;
    int i;
    int num;

    top = word_a1;
    num = sizeof(word_a1) / sizeof(WORDPARAM);
    for (i = 0; i < num; i++) {
        if (id == top[i].ID) {
            res = &top[i];
            return 0;
        }
    }
    top = word_b1;
    num = sizeof(word_b1) / sizeof(WORDPARAM);
    for (i = 0; i < num; i++) {
        if (id == top[i].ID) {
            res = &top[i];
            return 1;
        }
    }
    top = word_c1;
    num = sizeof(word_c1) / sizeof(WORDPARAM);
    for (i = 0; i < num; i++) {
        if (id == top[i].ID) {
            res = &top[i];
            return 2;
        }
    }

    top = word_a2;
    num = sizeof(word_a2) / sizeof(WORDPARAM);
    for (i = 0; i < num; i++) {
        if (id == top[i].ID) {
            res = &top[i];
            return 0;
        }
    }
    top = word_b2;
    num = sizeof(word_b2) / sizeof(WORDPARAM);
    for (i = 0; i < num; i++) {
        if (id == top[i].ID) {
            res = &top[i];
            return 1;
        }
    }
    top = word_c2;
    num = sizeof(word_c2) / sizeof(WORDPARAM);
    for (i = 0; i < num; i++) {
        if (id == top[i].ID) {
            res = &top[i];
            return 2;
        }
    }

    top = word_a3;
    num = sizeof(word_a3) / sizeof(WORDPARAM);
    for (i = 0; i < num; i++) {
        if (id == top[i].ID) {
            res = &top[i];
            return 0;
        }
    }
    top = word_b3;
    num = sizeof(word_b3) / sizeof(WORDPARAM);
    for (i = 0; i < num; i++) {
        if (id == top[i].ID) {
            res = &top[i];
            return 1;
        }
    }
    top = word_c3;
    num = sizeof(word_c3) / sizeof(WORDPARAM);
    for (i = 0; i < num; i++) {
        if (id == top[i].ID) {
            res = &top[i];
            return 2;
        }
    }

    top = word_a4;
    num = sizeof(word_a4) / sizeof(WORDPARAM);
    for (i = 0; i < num; i++) {
        if (id == top[i].ID) {
            res = &top[i];
            return 0;
        }
    }
    top = word_b4;
    num = sizeof(word_b4) / sizeof(WORDPARAM);
    for (i = 0; i < num; i++) {
        if (id == top[i].ID) {
            res = &top[i];
            return 1;
        }
    }
    top = word_c4;
    num = sizeof(word_c4) / sizeof(WORDPARAM);
    for (i = 0; i < num; i++) {
        if (id == top[i].ID) {
            res = &top[i];
            return 2;
        }
    }

    return -1;
}

int WORLD_MAN::GetWordParamID(char* str)
{
    WORDPARAM* res;
    WORDPARAM* top;
    int i;
    int num;
    top = word_a1;
    num = sizeof(word_a1) / sizeof(WORDPARAM);
    for (i = 0; i < num; i++) {
        res = &top[i];
        if (strcmp(res->word, str) == 0) {
            return top[i].ID;
        }
    }
    top = word_b1;
    num = sizeof(word_b1) / sizeof(WORDPARAM);
    for (i = 0; i < num; i++) {
        res = &top[i];
        if (strcmp(res->word, str) == 0) {
            return top[i].ID;
        }
    }
    top = word_c1;
    num = sizeof(word_c1) / sizeof(WORDPARAM);
    for (i = 0; i < num; i++) {
        res = &top[i];
        if (strcmp(res->word, str) == 0) {
            return top[i].ID;
        }
    }

    top = word_a2;
    num = sizeof(word_a2) / sizeof(WORDPARAM);
    for (i = 0; i < num; i++) {
        res = &top[i];
        if (strcmp(res->word, str) == 0) {
            return top[i].ID;
        }
    }
    top = word_b2;
    num = sizeof(word_b2) / sizeof(WORDPARAM);
    for (i = 0; i < num; i++) {
        res = &top[i];
        if (strcmp(res->word, str) == 0) {
            return top[i].ID;
        }
    }
    top = word_c2;
    num = sizeof(word_c2) / sizeof(WORDPARAM);
    for (i = 0; i < num; i++) {
        res = &top[i];
        if (strcmp(res->word, str) == 0) {
            return top[i].ID;
        }
    }

    top = word_a3;
    num = sizeof(word_a3) / sizeof(WORDPARAM);
    for (i = 0; i < num; i++) {
        res = &top[i];
        if (strcmp(res->word, str) == 0) {
            return top[i].ID;
        }
    }
    top = word_b3;
    num = sizeof(word_b3) / sizeof(WORDPARAM);
    for (i = 0; i < num; i++) {
        res = &top[i];
        if (strcmp(res->word, str) == 0) {
            return top[i].ID;
        }
    }
    top = word_c3;
    num = sizeof(word_c3) / sizeof(WORDPARAM);
    for (i = 0; i < num; i++) {
        res = &top[i];
        if (strcmp(res->word, str) == 0) {
            return top[i].ID;
        }
    }

    top = word_a4;
    num = sizeof(word_a4) / sizeof(WORDPARAM);
    for (i = 0; i < num; i++) {
        res = &top[i];
        if (strcmp(res->word, str) == 0) {
            return top[i].ID;
        }
    }
    top = word_b4;
    num = sizeof(word_b4) / sizeof(WORDPARAM);
    for (i = 0; i < num; i++) {
        res = &top[i];
        if (strcmp(res->word, str) == 0) {
            return top[i].ID;
        }
    }
    top = word_c4;
    num = sizeof(word_c4) / sizeof(WORDPARAM);
    for (i = 0; i < num; i++) {
        res = &top[i];
        if (strcmp(res->word, str) == 0) {
            return top[i].ID;
        }
    }

    return -1;
}
int WORLD_MAN::GetFieldAttrb()
{
    switch (wordparam->fieldType) {
    case 0:
    case 1:
    case 2:
    case 3:
        return 2;
    case 4:
        if (wordparam->weather > 5) {
            return 4;
        }
        else {
            return 3;
        }
    case 5:
    case 6:
        return 1;
    case 7:
        return 0;
    case 8:
        if (wordparam->weather > 5) {
            return 4;
        }
        else {
            return 5;
        }
    case 9:
        if (wordparam->weather < 4) {
            return 3;
        }
        return wordparam->weather < 6 ? 1 : 4;

    case 10:
        if (wordparam->weather < 4) {
            return 3;
        }
        return wordparam->weather < 6 ? 5 : 4;
    default:

        return 2;
    }
}

int WORLD_MAN::GetFood()
{
    switch (flag) {
    case 1:
        switch (fieldtype) {
        case 0:
            return 0x17;

        case 1:
            return 0x18;

        case 2:
            return 0x19;

        case 3:
            return 0x1A;

        case 5:
            return 0x1B;

        case 6:
            return 0x1C;

        case 7:
            return 0x1D;

        case 8:
            return 0x1E;

        case 9:
            return 0x1F;

        case 10:
            return 0x20;

        case 4:
            return 0x21;
        }
        break;

    case 2:
        switch (GetDungeonType()) {
        case 0:
        case 4:
            return 0x22;

        case 1:
        case 5:
            return 0x23;

        case 2:
        case 6:
            return 0x24;

        case 3:
        case 7:
            return 0x25;

        case 8:
        case 9:
            return 0x21;
        }
        break;
    }

    return 0x17;
}

void WORLD_MAN::SetTransMode(int m)
{
    transMode = m;
}

int WORLD_MAN::GetTransMode()
{
    return transMode;
}

void WORLD_MAN::SetTransCenter(float* p)
{
    sceVu0CopyVector(transCenter, p);
}

void WORLD_MAN::GetTransCenter(float* p)
{
    sceVu0CopyVector(p, transCenter);
}

void WORLD_MAN::SetTransDiff(float* p)
{
    sceVu0CopyVector(transDiff, p);
}

void WORLD_MAN::SetMapAlpha(float a)
{
    mapAlpha = a;
}

float WORLD_MAN::GetMapAlpha()
{
    return mapAlpha;
}

void WORLD_MAN::SetABC()
{
    EVENTAREA_INFO* code;

    if (eventAreaNumber > 12 && eventAreaNumber != 126) {
        code = ccGetEventAreaInfo(eventAreaNumber);
        if (code) {
            A = GetWordParamID(code->wordA);
            B = GetWordParamID(code->wordB);
            C = GetWordParamID(code->wordC);
            SimGenerateCode(A, B, C);
        }
    }
}

void WORLD_MAN::SetEventData()
{
    EDITDUNGEON* now;
    ROOMDATA* roomdata;
    sceVu0FVECTOR dmy;
    float dirc;
    int i;

    now = GetEditDungeonPtr(eventAreaNumber);

    if (now) {
        if (game->GetArea() == 2 && now) {
            roomdata = now->roomname;
            for (i = 0; i < now->roomnum; i++) {
                if (roomdata[i].eventFlag) {
                    eventMng->SetEventPoint(roomdata[i].floor, roomdata[i].index, roomdata[i].eventFlag);
                }
            }

            for (i = 0; i < now->gimnum; i++) {
                switch (now->gimname[i].type) {
                case 2:
                    dmy[0] = now->gimname[i].x;
                    dmy[1] = now->gimname[i].y;
                    dmy[2] = 0.0f;
                    switch (now->gimname[i].direc) {
                    case 0:
                        dirc = 0.0f;
                        break;
                    case 1:
                        dirc = 3.14159265358979323846f;
                        break;
                    case 2:
                        dirc = 1.57079632679489661923f;
                        break;
                    case 3:
                        dirc = -1.57079632679489661923f;
                        break;
                    }
                    eventMng->SetEventPos(now->gimname[i].floor, now->gimname[i].index, now->gimname[i].kind, dirc, dmy);
                    break;
                case 3:
                    if (now->gimname[i].kind >= 7 && now->gimname[i].kind < 27) {
                        dmy[0] = now->gimname[i].x;
                        dmy[1] = now->gimname[i].y;
                        dmy[2] = 0.0f;
                        sceVu0CopyVector(warpPoint[now->gimname[i].kind - 7].pos, dmy);
                        warpPoint[now->gimname[i].kind - 7].block = now->gimname[i].index;
                    }
                    break;
                }
            }
        }
    }
}

int WORLD_MAN::ShowMap()
{
    EVENTAREA_INFO* info;

    switch (flag) {
    case 1:
        if (eventAreaNumber) {
            info = FindEventAreaInfo(eventAreaNumber);
            if (info->model == 1) {
                return 1;
            }
        }
        world->ShowMap();
        return 1;
    case 2:

        return dungeon[game->GetDungeon()]->ShowMap();
    default:
        return 1;
    }
}

void WORLD_MAN::ChangeMapMode()
{
    switch (flag) {
    case 0:
        townMapMode++;
        if (townMapMode == 2) {
            townMapMode = 0;
        }
        break;
    case 1:
        fieldMapMode++;
        if (fieldMapMode == 3) {
            fieldMapMode = 0;
        }
        break;
    case 2:
        dungeonMapMode++;
        if (dungeonMapMode == 2) {
            dungeonMapMode = 0;
        }
        break;
    }
}

void WORLD_MAN::SetPrevRoom(float* pos)
{
    prevBlock = game->block;
    prevFloor = game->floor;
    sceVu0CopyVector(prevPos, pos);
}

void WORLD_MAN::GoPrevRoom()
{
    prevFlag = 1;
    eventAreaNumber = ccCheckEventAreaNum(A, B, C);

    sceVu0CopyVector(position, prevPos);

    game->ChangeScene(2, game->GetTown(), game->GetField(), game->GetDungeon(), prevFloor, prevBlock);
}

void WORLD_MAN::SetDungeonMarkerPoint(float* in0, float* in1)
{
    sceVu0CopyVector(inPoint[0], in0);
    sceVu0CopyVector(inPoint[1], in1);
}

void WORLD_MAN::GetDungeonMarkerPoint(float* in0, float* in1)
{
    sceVu0CopyVector(in0, inPoint[0]);
    sceVu0CopyVector(in1, inPoint[1]);
}

void WORLD_MAN::SetLastStage()
{
    switch (flag) {
    case 1:
        if (eventAreaNumber <= 8) {
            ((EVENTAREAB0*)eventmap)->NextStage();
        }
        break;
    }
}

static int eventAreaInfoNum = sizeof(eventAreaInfo) / sizeof(EVENTAREA_INFO);

EVENTAREA_INFO* ccGetEventAreaInfo(int num)
{
    EVENTAREA_INFO* ret;
    int i;

    ret = 0;
    if (num == 71 && (saveData->eventFlag[217] & 0x4000000000000000L)) {
        return &eventAreaInfoAlt71;
    }
    if (num == 47 && volumeNum >= 3) {
        return &eventAreaInfoAlt47;
    }
    for (i = 0; i < eventAreaInfoNum; i++) {
        if (num == eventAreaInfo[i].code) {
            ret = &eventAreaInfo[i];
            break;
        }
    }
    return ret;
}

int ccCheckEventAreaNum(int A, int B, int C)
{
    WORDPARAM* wA;
    WORDPARAM* wB;
    WORDPARAM* wC;
    int ret;
    int i;
    wA = worldman->GetWordParamPtr(A);
    wB = worldman->GetWordParamPtr(B);
    wC = worldman->GetWordParamPtr(C);

    for (i = 0; i < eventAreaInfoNum; i++) {
        if (eventAreaInfo[i].wordA) {
            if (eventAreaInfo[i].server == game->GetServer() && strcmp(eventAreaInfo[i].wordA, wA->word) == 0 && strcmp(eventAreaInfo[i].wordB, wB->word) == 0
                && strcmp(eventAreaInfo[i].wordC, wC->word) == 0) {
                ret = eventAreaInfo[i].code;
                return ret;
            }
        }
    }
    return 0;
}

void ccThFieldDispDelete(void*)
{
    worldman->Quit();
}

void ccThFieldDisp(void* data)
{
    ccTscb* tsm;
    tsm = (ccTscb*)data;
    tsm->name = "WORLD";

    SetDeleteFunc(tsm, ccThFieldDispDelete, 0);

    tsm->Breath(1);
    while (1) {
        tsm->Breath(1);
        worldman->Draw();
    }
}

void fieldSel()
{
}

void dungeonSel()
{
}
