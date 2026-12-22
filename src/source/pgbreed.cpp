#line 2 "D:\\usr\\RpgUS\\prog\\source\\pgbreed.cpp"
#include "math.h"
#include "stdlib.h"
#include "source/calc.h"
#include "source/camera.h"
#include "source/effect.h"
#include "source/entctrl.h"
#include "source/filelib.h"
#ifndef VERSION_US
#include "source/gamectrl.h"
#endif
#include "source/hit.h"
#include "source/message.h"
#include "source/mother.h"
#include "source/pgbreed.h"
#include "source/player.h"
#include "source/roottown.h"
#include "source/sndlib.h"
#if defined(VERSION_KR) || defined(VERSION_PAL)
#include "source/pgrace.h"
#endif
#include "source/world_man.h"
#include "system/libcc3d.h"
#include "system/libccs.h"
#include "system/libccs2.h"
#include "system/font.h"
#include "system/syshelper.h"
#include "source/vector.h"

static void ccDestPGuso(ccEntryObj* obj);
static void dogAction(ccChar* p);
static void dogAction2(ccChar* p);
static void inuCheckNote(ccAnmNote* note);
static void dogActionAdult(ccChar* p);

typedef void (*ccNoteFunc)(ccAnmNote*);

#ifndef VERSION_US
inline void SetNoteFunc(ccNoteFunc f, ccAnm* a)
{
    a->funcNoteProcess = f;
}
#endif

inline ccNoteFunc& NoteFunc(ccAnm* a)
{
    return a->funcNoteProcess;
}

static inline void OpenChat(ccChar* c, char* msg)
{
    ccChat->OpenChat(c, msg);
}

static inline void SetPlayerPos(float* p)
{
    sceVu0CopyVector(plw.pw->pos, p);
}

// Adults raised per pig
static inline void AddInuCount(int id)
{
    ccSaveData* sd;

    sd = saveData;
    sd->inuCount[id]++;
    if (sd->inuCount[id] > 10000) {
        sd->inuCount[id] = 10000;
    }
}

static inline GROWTH_PARAM* GrowthOf(int townNum)
{
    return &SaveOf()->growth[townNum];
}

inline ccDummyPosChunk* GetMarker(char* name)
{
    return (ccDummyPosChunk*)worldman->roottown->ccs->GetChunkAdrsF(name, 0);
}

#ifdef VERSION_JP
static char* pgAnmTblA[5] = {
    "ANM_cdganut0",
    "ANM_cdganut1",
    "ANM_cdgaeat0",
    "ANM_cdgawal0",
    "ANM_cdgaevo0",
};
static char* pgAnmTblB[5] = {
    "ANM_cdgbnut0",
    "ANM_cdgbnut1",
    "ANM_cdgbeat0",
    "ANM_cdgbwal0",
    "ANM_cdgbevo0",
};
static char* pgAnmTbl0[4] = {
    "ANM_cdg0nut0",
    "ANM_cdg0nut1",
    "ANM_cdg0run0",
    "ANM_cdg0wal0",
};
static char* pgAnmTbl2[4] = {
    "ANM_cdg2nut0",
    "ANM_cdg2nut1",
    "ANM_cdg2run0",
    "ANM_cdg2wal0",
};
static char* pgAnmTbl3[4] = {
    "ANM_cdg3nut0",
    "ANM_cdg3nut1",
    "ANM_cdg3run0",
    "ANM_cdg3wal0",
};
static char* pgAnmTbl4[4] = {
    "ANM_cdg4nut0",
    "ANM_cdg4nut1",
    "ANM_cdg4run0",
    "ANM_cdg4wal0",
};
static char* pgAnmTbl5[4] = {
    "ANM_cdg5nut0",
    "ANM_cdg5nut1",
    "ANM_cdg5run0",
    "ANM_cdg5wal0",
};
static char* pgAnmTbl6[4] = {
    "ANM_cdg6nut0",
    "ANM_cdg6nut1",
    "ANM_cdg6run0",
    "ANM_cdg6wal0",
};
static char* pgAnmTbl7[4] = {
    "ANM_cdg7nut0",
    "ANM_cdg7nut1",
    "ANM_cdg7run0",
    "ANM_cdg7wal0",
};
static char* pgAnmTbl8[4] = {
    "ANM_cdg8nut0",
    "ANM_cdg8nut1",
    "ANM_cdg8run0",
    "ANM_cdg8wal0",
};
static char* pgAnmTbl9[4] = {
    "ANM_cdg9nut0",
    "ANM_cdg9nut1",
    "ANM_cdg9run0",
    "ANM_cdg9wal0",
};
static char** pgAnmPtr[4] = {
    pgAnmTblA,
    pgAnmTblA,
    pgAnmTblB,
    pgAnmTblB,
};
static char** pgAnmPtrAdult[9] = {
    pgAnmTbl0,
    pgAnmTbl2,
    pgAnmTbl3,
    pgAnmTbl4,
    pgAnmTbl5,
    pgAnmTbl6,
    pgAnmTbl7,
    pgAnmTbl8,
    pgAnmTbl9,
};
static char* ccsTblPG[9] = {
    "cdogbod0",
    "cdogbod2",
    "cdogbod3",
    "cdogbod4",
    "cdogbod5",
    "cdogbod6",
    "cdogbod7",
    "cdogbod8",
    "cdogbod9",
};
static char* markerTbl1[4] = {
    "DMY_marker34",
    "DMY_marker35",
    "DMY_marker36",
    0,
};
static char* markerTbl2[4] = {
    "DMY_marker27",
    "DMY_marker26",
    "DMY_marker30",
    0,
};
static char* markerTbl3[4] = {
    "DMY_marker118",
    "DMY_marker119",
    "DMY_marker120",
    0,
};
static char* markerTbl4[4] = {
    "DMY_marker01",
    "DMY_marker02",
    "DMY_marker03",
    0,
};
static char* markerTblAdult[4] = {
    "DMY_cdog0",
    "DMY_cdog1",
    "DMY_cdog2",
    0,
};
static char** markPosTbl[8] = {
    markerTbl1,
    markerTblAdult,
    markerTbl2,
    markerTblAdult,
    markerTbl3,
    markerTblAdult,
    markerTbl4,
    markerTblAdult,
};
#else
static char* pgAnmTblA[5] = { "ANM_cdganut0", "ANM_cdganut1", "ANM_cdgaeat0", "ANM_cdgawal0", "ANM_cdgaevo0" };
static char* pgAnmTblB[5] = { "ANM_cdgbnut0", "ANM_cdgbnut1", "ANM_cdgbeat0", "ANM_cdgbwal0", "ANM_cdgbevo0" };
static char* pgAnmTbl0[4] = { "ANM_cdg0nut0", "ANM_cdg0nut1", "ANM_cdg0run0", "ANM_cdg0wal0" };
static char* pgAnmTbl2[4] = { "ANM_cdg2nut0", "ANM_cdg2nut1", "ANM_cdg2run0", "ANM_cdg2wal0" };
static char* pgAnmTbl3[4] = { "ANM_cdg3nut0", "ANM_cdg3nut1", "ANM_cdg3run0", "ANM_cdg3wal0" };
static char* pgAnmTbl4[4] = { "ANM_cdg4nut0", "ANM_cdg4nut1", "ANM_cdg4run0", "ANM_cdg4wal0" };
static char* pgAnmTbl5[4] = { "ANM_cdg5nut0", "ANM_cdg5nut1", "ANM_cdg5run0", "ANM_cdg5wal0" };
static char* pgAnmTbl6[4] = { "ANM_cdg6nut0", "ANM_cdg6nut1", "ANM_cdg6run0", "ANM_cdg6wal0" };
static char* pgAnmTbl7[4] = { "ANM_cdg7nut0", "ANM_cdg7nut1", "ANM_cdg7run0", "ANM_cdg7wal0" };
static char* pgAnmTbl8[4] = { "ANM_cdg8nut0", "ANM_cdg8nut1", "ANM_cdg8run0", "ANM_cdg8wal0" };
static char* pgAnmTbl9[4] = { "ANM_cdg9nut0", "ANM_cdg9nut1", "ANM_cdg9run0", "ANM_cdg9wal0" };
static char** pgAnmPtr[4] = { pgAnmTblA, pgAnmTblA, pgAnmTblB, pgAnmTblB };
static char** pgAnmPtrAdult[9] = { pgAnmTbl0, pgAnmTbl2, pgAnmTbl3, pgAnmTbl4, pgAnmTbl5, pgAnmTbl6, pgAnmTbl7, pgAnmTbl8, pgAnmTbl9 };
static char* ccsTblPG[9] = { "cdogbod0", "cdogbod2", "cdogbod3", "cdogbod4", "cdogbod5", "cdogbod6", "cdogbod7", "cdogbod8", "cdogbod9" };
static char* markerTbl1[4] = { "DMY_marker34", "DMY_marker35", "DMY_marker36", 0 };
static char* markerTbl2[4] = { "DMY_marker27", "DMY_marker26", "DMY_marker30", 0 };
static char* markerTbl3[4] = { "DMY_marker118", "DMY_marker119", "DMY_marker120", 0 };
static char* markerTbl4[4] = { "DMY_marker01", "DMY_marker02", "DMY_marker03", 0 };
static char* markerTblAdult[4] = { "DMY_cdog0", "DMY_cdog1", "DMY_cdog2", 0 };
static char** markPosTbl[8] = { markerTbl1, markerTblAdult, markerTbl2, markerTblAdult, markerTbl3, markerTblAdult, markerTbl4, markerTblAdult };
#endif
static GROWTH_PARAM adultGusoParam[4] = {
    { 0, 30, 10, 5, 20, 15, 5, { 0, 0, 0 }, 0 },
    { 0, 40, 20, 10, 15, 15, 5, { 0, 0, 0 }, 0 },
    { 0, 40, 15, 15, 5, 20, 10, { 0, 0, 0 }, 0 },
    { 0, 40, 10, 15, 5, 15, 20, { 0, 0, 0 }, 0 },
};
static char pgSizeParam[4][4] = {
    { 5, 10, 20, 30 },
    { 7, 15, 25, 40 },
    { 7, 15, 25, 40 },
    { 7, 15, 25, 40 },
};
FOOD_PARAM foodTbl[] = {
    { 2, 0, 0, 0, 0, 0 },   { 1, 0, 4, -4, -2, -1 }, { 1, 4, 3, -3, 0, 1 },  { 1, 1, 5, -2, -1, 2 },   { 1, 3, 1, -1, 1, 0 },  { 1, 2, 2, 0, 2, 4 },
    { 1, -1, 0, 1, 3, 5 },  { 1, -2, -1, 2, 0, 3 },  { 1, -3, -2, 3, 5, 0 }, { 1, -4, -3, 0, -3, -3 }, { 1, 5, 0, 4, -4, -4 }, { 1, 0, -4, 5, 4, -2 },
    { 2, -3, -1, 3, 2, 1 }, { 2, -1, -3, 1, 2, 3 },  { 2, 3, 1, 0, -1, -3 }, { 2, 1, 3, 0, -3, -1 },
};
static char needFoodTbl1[5][4] = {
    { 2, 4, 10, 14 }, { 1, 2, 3, 15 }, { 8, 10, 11, 12 }, { 6, 8, 11, 5 }, { 5, 6, 7, 13 },
};
static char needFoodTbl2[5][4] = {
    { 7, 8, 9, 12 }, { 8, 9, 11, 13 }, { 1, 2, 3, 1 }, { 1, 9, 10, 15 }, { 9, 10, 11, 14 },
};
static sceVu0FVECTOR camPosDef[4] = {
    { -2006.958f, -5058.859f, 152.4267f, 1.0f },
    { -2981.531f, -3324.147f, 179.4688f, 1.0f },
#ifdef VERSION_JP
    { 49.33687f, -7326.973f, -181.5196f, 1.0f },
#else
    { 97.25f, -7202.98f, -154.41f, 1.0f },
#endif
    { 1095.294f, -3130.975f, 156.6264f, 1.0f },
};
static sceVu0FVECTOR camViewDef[4] = {
    { -2110.715f, -5543.461f, 86.13396f, 1.0f },
    { -3466.502f, -3421.387f, 106.3407f, 1.0f },
#ifdef VERSION_JP
    { 52.37683f, -7807.298f, -320.3649f, 1.0f },
#else
    { 47.26f, -7683.18f, -284.44f, 1.0f },
#endif
    { 846.3719f, -2705.281f, 74.02788f, 1.0f },
};
static sceVu0FVECTOR inuPos[4] = {
    { -2021.7f, -5459.25f, 0.0f, 1.0f },
    { -3536.7f, -3600.25f, 2.0f, 1.0f },
    { 93.3f, -7669.33f, -337.99f, 1.0f },
    { 848.56f, -2826.16f, 20.0f, 1.0f },
};
static sceVu0FVECTOR playerPos[4] = {
    { -2088.34f, -5257.87f, 0.0f, 1.0f },
    { -3486.2f, -3325.04f, 2.0f, 1.0f },
#ifdef VERSION_JP
    { 1.32f, -7530.79f, -337.99f, 1.0f },
#else
    { -10.38f, -7470.14f, -337.99f, 1.0f },
#endif
    { 1008.81f, -2881.62f, 0.0f, 1.0f },
};
static char* pgChatTbl[16] = {
#ifdef VERSION_JP
    "ヘビグソミントが食べたいブヒー！",
    "オニオンナイツが食べたいブヒー！",
    "サボヘビテンが食べたいブヒー！",
    "モウダメロンが食べたいブヒー！",
    "トーチューカソーが食べたいブヒー！",
    "ホワイトチェリーが食べたいブヒー！",
    "カブカブが食べたいブヒー！",
    "ラ・パンプキンが食べたいブヒー！",
    "マジックキノコが食べたいブヒー！",
    "マンドラゴルァが食べたいブヒー！",
    "ナップルアップルが食べたいブヒー！",
    "未完の卵が食べたいブヒー！",
    "熊猫の卵が食べたいブヒー！",
    "未だ見ぬ卵が食べたいブヒー！",
    "血染めの卵が食べたいブヒー！",
    "金の卵が食べたいブヒー！",
#elif defined(VERSION_KR)
    "헤비쿠소민트가 먹고 싶어 쁘히!", "어니언 나이츠가 먹고 싶어 쁘히!",
    "사보헤비텐이 먹고 싶어 쁘히!", "모우다 메론이 먹고 싶어 쁘히!",
    "동충하초가 먹고 싶어 쁘히!", "화이트 체리가 먹고 싶어 쁘히!",
    "가브가브가 먹고 싶어 쁘히!", "라·펌프킨이 먹고 싶어 쁘히!",
    "매직 버섯이 먹고 싶어 쁘히!", "만드라고라가 먹고 싶어 쁘히!",
    "내플애플이 먹고 싶어 쁘히!", "미완의 알이 먹고 싶어 쁘히!",
    "곰고양이 알이 먹고 싶어 쁘히!", "아직못본 알이 먹고 싶어 쁘히!",
    "피로물든 알이 먹고 싶어 쁘히!", "황금 알이 먹고 싶어 쁘히!",
#elif defined(VERSION_PAL)
    LOCALIZED("I wanna eat some Grunt Mints oink!",
              "Je veux manger des Dragées grunt.",
              "Ich will ein paar Gruntbonbons,",
              "Voglio delle mentine per Grunty.",
              "¡Quiero comer mentolados, oink!"), LOCALIZED("I wanna eat Twilight Onions oink!",
                                                    "Je veux manger des Oignons déclin.",
                                                    "Ich will Nachtzwiebeln, oink!",
                                                    "Voglio Cipolle del tramonto, oink!",
                                                    "¡Quiero Cebollas del Ocaso!"), LOCALIZED("I wanna eat Snakey Cactus oink!",
                                                                                         "J'veux du cactus perfide, grouik !",
                                                                                         "Ich will Schlangenkaktus, oink!",
                                                                                         "Dammi un Cactus serpente, oink!",
                                                                                         "¡Quiero Cactus Serpenteante, oink!"),   LOCALIZED("I wanna eat Oh No Melon oink!",
                                                                                                                              "Je veux du melon oh non.",
                                                                                                                              "Ich will Oh No Melone, oink!",
                                                                                                                              "Voglio dei Meloni Oh no!, oink!",
                                                                                                                              "¡Quiero comer Melón Oh No, oink!"),
    LOCALIZED("I wanna eat Cordyceps oink!",
              "Je veux des Cordyceps.",
              "Ich will Cordyceps, oink!",
              "Voglio Funghi Cordyceps, oink!",
              "¡Quiero comer Cordyceps, oink!"),        LOCALIZED("I wanna eat White Cherries oink!",
                                                    "Je veux des Cerises blanches !",
                                                    "Ich will Weiße Kirschen, oink!",
                                                    "Voglio Ciliege albine, oink!",
                                                    "¡Quiero Cerezas Blancas, oink!"),  LOCALIZED("I wanna eat Root Vegetables oink!",
                                                                                         "Je veux des Légumineuses.",
                                                                                         "Ich will Wurzelgemüse, oink!",
                                                                                         "Voglio Radici vegetali, oink!",
                                                                                         "¡Quiero comer Tubérculos, oink!"), LOCALIZED("I wanna eat La Pumpkins oink!",
                                                                                                                              "Je veux de La Citrouille.",
                                                                                                                              "Ich will La Kürbisse, oink!",
                                                                                                                              "Voglio delle Zucche, oink!",
                                                                                                                              "¡Quiero comer Calabazas La, oink!"),
    LOCALIZED("I wanna eat Mushrooms oink!",
              "Je veux des Champignons, grouik !",
              "Ich will Pilze, oink!",
              "Voglio dei Funghi, oink!",
              "¡Quiero comer champiñones, oink!"),        LOCALIZED("I wanna eat Mandragoras oink!",
                                                    "Je veux de la Mandragore !",
                                                    "Ich will Mandragoras, oink!",
                                                    "Voglio delle Mandragole, oink!",
                                                    "¡Quiero comer Mandrágoras, oink!"),     LOCALIZED("I wanna eat Piney Apples oink!",
                                                                                         "Je veux des Pommes de Pin !",
                                                                                         "Ich will Ananas, oink!",
                                                                                         "Voglio delle Mele sporche, oink!",
                                                                                         "¡Quiero comer Piñas de Pino, oink!"),    LOCALIZED("I wanna eat Immature Eggs oink!",
                                                                                                                              "Je veux des œufs verts.",
                                                                                                                              "Ich will Junge Eier, oink!",
                                                                                                                              "Voglio Uova non mature, oink!",
                                                                                                                              "¡Quiero comer Huevos Inmaduros!"),
    LOCALIZED("I wanna eat Bear Cat Eggs oink!",
              "Je veux des œufs ours-chat.",
              "Ich will Bärkatzeneier, oink!",
              "Voglio Uova di orso-gatto, oink!",
              "¡Quiero Huevos de Binturong, oink!"),    LOCALIZED("I wanna eat Invisible Eggs oink!",
                                                    "Je veux des œufs invisibles.",
                                                    "Ich will Unsichtbare Eier, oink!",
                                                    "Voglio Uova invisibili, oink!",
                                                    "¡Quiero Huevos Invisibles, oink!"),  LOCALIZED("I wanna eat Bloody Eggs oink!",
                                                                                         "Je veux des œufs sang, grouik !",
                                                                                         "Ich will Blutige Eier, oink!",
                                                                                         "Voglio Uova insanguinate, oink!",
                                                                                         "¡Quiero Huevos Sangrientos, oink!"),     LOCALIZED("I wanna eat Golden Eggs oink!",
                                                                                                                              "Je veux des œufs or, grouik !",
                                                                                                                              "Ich will Goldene Eier, oink!",
                                                                                                                              "Voglio delle Uova d'oro, oink!",
                                                                                                                              "¡Quiero Huevos Dorados, oink!"),
#else
    "I wanna eat some Grunt Mints oink!", "I wanna eat Twilight Onions oink!", "I wanna eat Snaky Cactus oink!",    "I wanna eat Oh No Melon oink!",
    "I wanna eat Cordyceps oink!",        "I wanna eat White Cherries oink!",  "I wanna eat Root Vegetables oink!", "I wanna eat La Pumpkins oink!",
    "I wanna eat Mushrooms oink!",        "I wanna eat Mandragoras oink!",     "I wanna eat Piney Apples oink!",    "I wanna eat Immature Eggs oink!",
    "I wanna eat Bear Cat Eggs oink!",    "I wanna eat Invisible Eggs oink!",  "I wanna eat Bloody Eggs oink!",     "I wanna eat Golden Eggs oink!",
#endif
};

static ccPGuso* pgPtr;

static ccFileList chibiFileList[4] = {
    { 11, "cdogboda.ccs" },
    { 11, "cdogbodb.ccs" },
    { 11, "cdogbod0.ccs" },
    { -1, 0 },
};

#if defined(VERSION_KR) || defined(VERSION_PAL)
// The guso race's flag, text and cup
static ccFileList pgRaceFileList[4] = {
    { 15, "xp_flag.ccs" },
    { 15, "xp_text.ccs" },
    { 15, "xp_cup.ccs" },
    { -1, 0 },
};

// Race targets for adultMain: by course (from 1), then by runner (from 1)
static sceVu0FVECTOR pgKizokuNextPos[5] = {
    { 0.0f, 0.0f, 0.0f, 0.0f },        { 1525.75f, -5432.49f, 400.0f, 1.0f }, { 2244.13f, -4440.83f, 447.08f, 1.0f },
    { 0.0f, -3214.27f, 329.0f, 1.0f }, { 216.64f, -3231.09f, 313.72f, 1.0f },
};
static sceVu0FVECTOR pgAdultNextPos[9] = {
    { 0.0f, 0.0f, 0.0f, 0.0f },           { 3034.0f, 1636.14f, 400.0f, 1.0f },    { -2965.56f, -3460.84f, 183.36f, 1.0f },
    { -1000.0f, 5064.22f, 400.0f, 1.0f }, { -2595.72f, -4231.71f, 400.0f, 1.0f }, { 5430.0f, 238.16f, 20.4f, 1.0f },
    { -4586.52f, 7792.39f, 5.61f, 1.0f }, { -1148.31f, 622.57f, 172.48f, 1.0f },  { -1266.63f, -3182.56f, 408.67f, 1.0f },
};
#endif

void ccAddRequestFileListInu()
{
    switch (game->town) {
    case 0:
        break;
    case 1:

        ccAddFileList(chibiFileList);
        ccAddFileListName(11, "cdogbod2.ccs");
        ccAddFileListName(11, "cdogbod3.ccs");
#if defined(VERSION_KR) || defined(VERSION_PAL)
        ccAddFileList(pgRaceFileList);
#endif
        break;
    case 2:
        ccAddFileList(chibiFileList);
        ccAddFileListName(11, "cdogbod4.ccs");
        ccAddFileListName(11, "cdogbod5.ccs");
#if defined(VERSION_KR) || defined(VERSION_PAL)
        ccAddFileList(pgRaceFileList);
#endif
        break;
    case 3:
        ccAddFileList(chibiFileList);
        ccAddFileListName(11, "cdogbod6.ccs");
        ccAddFileListName(11, "cdogbod7.ccs");
#if defined(VERSION_KR) || defined(VERSION_PAL)
        ccAddFileList(pgRaceFileList);
#endif
        break;
    case 4:
        ccAddFileList(chibiFileList);
        ccAddFileListName(11, "cdogbod8.ccs");
        ccAddFileListName(11, "cdogbod9.ccs");
#if defined(VERSION_KR) || defined(VERSION_PAL)
        ccAddFileList(pgRaceFileList);
#endif
        break;
    }
}

// NPC data for this town's pigs
void ccRegisterInu()
{
    GROWTH_PARAM* gp;
    int i;

    gp = GrowthOf(game->GetTown());

    switch (game->town) {
    case 0:
        break;
    case 1:

        ccRegisterNpc(0x8D);
        ccRegisterNpc(0x8E);
        ccRegisterNpc(0x8F);
        ccRegisterNpc(0x90);

        for (i = 0; i < 3; i++) {
            if (gp->type[i]) {
                switch (i) {
                case 0:
                    ccRegisterNpc(0x91);
                    break;
                case 1:
                    ccRegisterNpc(0x92);
                    break;
                case 2:
                    ccRegisterNpc(0x93);
                    break;
                }
            }
        }
        if (gp->level == 4) {
            ccRegisterNpc(0x9A);
        }

        switch (gp->level) {
        case 0:
            ccRegisterNpc(0x9A);
            break;
        case 1:
            ccRegisterNpc(0x9B);
            break;
        case 2:
            ccRegisterNpc(0x9C);
            break;
        case 3:
            ccRegisterNpc(0x9D);
            break;
        }

        ccRegisterNpc(0xA);
        break;
    case 2:

        for (i = 0; i < 3; i++) {
            if (gp->type[i]) {
                switch (i) {
                case 0:
                    ccRegisterNpc(0x91);
                    break;
                case 1:
                    ccRegisterNpc(0x94);
                    break;
                case 2:
                    ccRegisterNpc(0x95);
                    break;
                }
            }
        }
        if (gp->level == 4) {
            ccRegisterNpc(0x9A);
        }

        switch (gp->level) {
        case 0:
            ccRegisterNpc(0x9A);
            break;
        case 1:
            ccRegisterNpc(0x9B);
            break;
        case 2:
            ccRegisterNpc(0x9C);
            break;
        case 3:
            ccRegisterNpc(0x9D);
            break;
        }

        ccRegisterNpc(0x10);
        break;
    case 3:

        for (i = 0; i < 3; i++) {
            if (gp->type[i]) {
                switch (i) {
                case 0:
                    ccRegisterNpc(0x91);
                    break;
                case 1:
                    ccRegisterNpc(0x96);
                    break;
                case 2:
                    ccRegisterNpc(0x97);
                    break;
                }
            }
        }
        if (gp->level == 4) {
            ccRegisterNpc(0x9A);
        }

        switch (gp->level) {
        case 0:
            ccRegisterNpc(0x9A);
            break;
        case 1:
            ccRegisterNpc(0x9B);
            break;
        case 2:
            ccRegisterNpc(0x9C);
            break;
        case 3:
            ccRegisterNpc(0x9D);
            break;
        }

        ccRegisterNpc(0x16);
        break;
    case 4:

        for (i = 0; i < 3; i++) {
            if (gp->type[i]) {
                switch (i) {
                case 0:
                    ccRegisterNpc(0x91);
                    break;
                case 1:
                    ccRegisterNpc(0x98);
                    break;
                case 2:
                    ccRegisterNpc(0x99);
                    break;
                }
            }
        }
        if (gp->level == 4) {
            ccRegisterNpc(0x9A);
        }

        switch (gp->level) {
        case 0:
            ccRegisterNpc(0x9A);
            break;
        case 1:
            ccRegisterNpc(0x9B);
            break;
        case 2:
            ccRegisterNpc(0x9C);
            break;
        case 3:
            ccRegisterNpc(0x9D);
            break;
        }

        ccRegisterNpc(0x1C);
        break;
    }

#if defined(VERSION_KR) || defined(VERSION_PAL)
    ccPgRaceInit();
    if (gp->type[0] && gp->type[1] && gp->type[2]) {
        switch (game->town) {
        case 0:
            break;
        default:
            ccRegisterGimmick(0x2D);
            break;
        }
    }
#endif
}

ccChar* ccEntryChibiGuso(ccEntry* ent)
{
    ccPGuso* inu;

    inu = new ccPGuso(ent);
    return inu;
}

// Adults (0x91-0x99) start idle; chicks wander between markers
#if defined(VERSION_JP) || defined(VERSION_KR)
extern "C" const char pgTrallClumpName[] = "CMP_trall";
#endif
ccPGuso::ccPGuso(ccEntry* ent)
{
    ccEntryParam* lep;
#if defined(VERSION_US) || defined(VERSION_JP)
    ccDummyPosChunk* dmy;
#endif

    lep = ent->ep;
    ccEntryParamCopy(&entParam, lep);

    sceVu0CopyVector(pos, lep->pos);
    sceVu0CopyVector(dirc, lep->dirc);

    inuID = lep->id;

    if (inuID > 0x99) {
        affectFunc = dogAction;
    }
    else {
        affectFunc = dogAction2;
    }

    SetBaseParam(ccGetNpcParam(inuID));

    sceVu0CopyVector(bodyHit.pos, pos);
    bodyHit.radius = 65.0f;
    bodyHit.height = 60.0f;
#if defined(VERSION_KR) || defined(VERSION_PAL)
    bodyHit.type = 0x10;
#else
    bodyHit.type = 2;
#endif

    bodyHit.HitEnable();

    gSaveParam = GrowthOf(game->town);
    grow = *gSaveParam;

    if (inuID > 0x99) {
        anmTbl = pgAnmPtr[grow.level];
    }
    else {
        anmTbl = pgAnmPtrAdult[(unsigned int)(inuID - 0x91)];
    }

    ccsc = ent->ccsc;
#ifdef VERSION_US
    clump = new ccClump((ccClumpChunk*)ccsc->GetChunkAdrsF("CMP_trall", 0));

    ccscB = ccStream::GetCCSAdrs("cdogbodb");
    clumpB = new ccClump((ccClumpChunk*)ccscB->GetChunkAdrsF("CMP_trall", 0));
#else
    clump = new ccClump((ccClumpChunk*)GetChunk(ccsc, "CMP_trall"));

    ccscB = ccStream::GetCCSAdrs("cdogbodb");
    clumpB = new ccClump((ccClumpChunk*)GetChunk(ccscB, "CMP_trall"));
#endif

    anmNum = 0;

    anm = new ccAnm;
    anmB = new ccAnm;

    anm->SetAnm((ccAnmChunk*)ccsc->GetChunkAdrsF(anmTbl[anmNum], 0), 0);
#ifdef VERSION_US
    NoteFunc(anm) = inuCheckNote;
    anmB->SetAnm((ccAnmChunk*)ccscB->GetChunkAdrsF(pgAnmTblB[anmNum], 0), 0);
    NoteFunc(anmB) = inuCheckNote;
#else
    SetNoteFunc(inuCheckNote, anm);
    anmB->SetAnm((ccAnmChunk*)ccscB->GetChunkAdrsF(pgAnmTblB[anmNum], 0), 0);
    SetNoteFunc(inuCheckNote, anmB);
#endif

    actChange = -1;
    actProcess = 0;
    bodyHitFlag = 0;
    bodyHitCnt = 0;
    actCnt = 0;

    if (inuID > 0x99) {
        markPos = markPosTbl[(game->town - 1) * 2];
        markPosRes = markPos;
        markPos++;

#if defined(VERSION_KR) || defined(VERSION_PAL)
        ccDummyPosChunk* dmy = GetMarker(*markPos);
#else
        dmy = GetMarker(*markPos);
#endif
        sceVu0CopyVector(nextPos, dmy->pos);
        dirc[2] = ccGetDirc(pos, nextPos);
        actNum = actNumOld = 3;
        switch (grow.level) {
        case 0:
            pgScale = 1.0f;
            break;
        case 1:
            pgScale = 1.5f;
            break;
        case 2:
            pgScale = 1.0f;
            break;
        case 3:
            pgScale = 1.2f;
            break;
        }
    }
    else {
#if defined(VERSION_KR) || defined(VERSION_PAL)
        // Town gusos start at a marker of the adult course
        markPos = markPosTbl[(game->town - 1) * 2 + 1];
        if (inuID > 0x91) {
            int inuID2 = inuID - 0x92;
            if (inuID2 % 2 == 0) {
                markPos += 1;
            }
            else {
                markPos += 2;
            }
        }

        ccDummyPosRotChunk* dmy = (ccDummyPosRotChunk*)GetMarker(*markPos);
        sceVu0CopyVector(pos, dmy->pos);
        sceVu0CopyVector(dirc, dmy->rot);
#endif
        actNum = actNumOld = 9;
        pgScale = 1.0f;
    }
    camFlag = 0;
    delFlag = 0;

    scale[0] = pgScale;
    scale[1] = pgScale;
    scale[2] = pgScale;
    scale[3] = 1.0f;

    growthNum = 0;
    msgNum = 0;
    adultType = -1;
    dmylevel = grow.level;
    evoflag = 0;
    exist = 0;
    chatcnt = 0;
    chatFlag = 0;
    foodMode = 0;
#if defined(VERSION_KR) || defined(VERSION_PAL)
    spdeg = 0;
#endif
    switch (game->town) {
    case 1:
        discNum = 0;
        break;
    case 2:
        discNum = 1;
        break;
    case 3:
        discNum = 2;
        break;
    case 4:
        discNum = 3;
        break;
    }

    selFood = 0;
    testScale = 1.0f;
    pgPtr = this;
    gpSub[0] = adultGusoParam[0].smell - grow.smell;
    gpSub[1] = adultGusoParam[0].crooked - grow.crooked;
    gpSub[2] = adultGusoParam[0].cruel - grow.cruel;
    gpSub[3] = adultGusoParam[0].iq - grow.iq;
    gpSub[4] = adultGusoParam[0].pure - grow.pure;
    destFunc = ccDestPGuso;
}

static void ccDestPGuso(ccEntryObj* obj)
{
    ccPGuso* pg;

    pg = (ccPGuso*)obj;

    delete pg->anmB;
    delete pg->clumpB;
    if (pg->delFlag) {
        delete pg->anmC;
        delete pg->clumpC;
    }
}

unsigned char ccPGuso::main()
{
    ccAnm* anmNow;

    ccTransPosW2P(posP, pos);
    ccTransPosP2W(pos, posP);

    switch (actNum) {
    case 0:
        switch (actProcess) {
        case 0:
            changeAnmPG(0, grow.level);
            actProcess++;
            break;
        }

        ccSetDirc(&dirc[2], plDirc, 0x40);
        break;
    case 2:
        switch (actProcess) {
        case 0:
            if (anmNum) {
                changeAnmPG(0, grow.level);
            }
            actProcess++;
            break;
        }

        ccSetDirc(&dirc[2], plDirc, 0x40);

        break;
    case 3:
        move();
        if (actNum == 3) {
            switch (actProcess) {
            case 0:
                changeAnmPG(3, grow.level);
                actProcess++;
                actNumOld = actNum;
                break;
            }
            testDisp();
        }
        break;
    case 1:
        switch (actProcess) {
        case 0:
            if (actNum != actNumOld) {
                changeAnmPG(0, grow.level);
            }
            actProcess++;
            actNumOld = actNum;
            break;
        }
        if (actCnt > 150) {
            actNum = 3;
            actProcess = 0;
            actCnt = 0;
        }
        else {
            actCnt++;
        }
        break;
    case 4:

        testDisp();
        break;
    case 6:
        switch (actProcess) {
        case 0:
            changeAnmPG(2, dmylevel);
            actProcess++;
            actNumOld = actNum;
            break;
        case 1:
            moveCam();
            if (grow.level < 2) {
                anmNow = anm;
            }
            else {
                anmNow = anmB;
            }
            if (anmNow->frameNow == 110 || anmNow->frameNow == 115 || anmNow->frameNow == 120) {
                burpEff();
            }
            if (anmNow->frameNow >= 130) {
                actProcess = 3;
                paramCalc();
            }
            break;
        case 2:
            evoAct();
            break;
        case 3:
            growthNum = 0;
            ccSetDist(&camView[0], camViewDef[discNum][0], 0.1f);
            ccSetDist(&camView[1], camViewDef[discNum][1], 0.1f);
            ccSetDist(&camView[2], camViewDef[discNum][2], 0.1f);
            cameraSetView(camView, camID);
            chatFlag = 1;
            break;
        case 4:
            break;
        }

        testDisp();
        break;
    case 7:
        evoActAdult();
        break;
    case 9:
        adultMain();
        return 0;
    }

#if defined(VERSION_KR) || defined(VERSION_PAL)
    if (actNum != 3 && actNum != 7) {
        sceVu0FVECTOR tp;

        ccTransPosW2M(tp, pos);
        pos[2] = ccLandHitCheck(tp, 0x20000002);
        hitAttribute = checkHitResultAttlibute();
    }
#endif

    sceVu0CopyVector(bodyHit.pos, pos);
    if (bodyHit.CollisionDetection()) {
        sceVu0AddVector(pos, pos, bodyHit.offset);
        sceVu0AddVector(posP, posP, bodyHit.offset);
        sceVu0CopyVector(bodyHit.pos, pos);
        bodyHitFlag = 1;
        bodyHitCnt++;
    }
    else {
        bodyHitFlag = 0;
        bodyHitCnt = 0;
    }

    if (!evoflag) {
        worldman->SetActiveLayer(5);
        switch (dmylevel) {
        case 0:
        case 1:
            anm->AnimateForward();
            anm->SetMatrix_PosRotZYXScale(pos, dirc, scale);
            anm->NoteProcess();
            Draw();
            break;
        case 2:
        case 3:
            anmB->AnimateForward();
            anmB->SetMatrix_PosRotZYXScale(pos, dirc, scale);
            anmB->NoteProcess();
            if (hitAttribute & 0x40000) {
                sceVu0FVECTOR amb;
                sceVu0FVECTOR ambs;
                ccDrawEnv::active->GetAmbient(amb);
                ambs[0] = amb[0];
                ambs[1] = amb[1];
                ambs[2] = amb[2];
                ccDrawEnv::active->SetAmbient(ambs);
                worldman->SleepDistantLight();
                anmB->Draw();
                worldman->AwakeDistantLight();
                ccDrawEnv::active->SetAmbient(amb);
            }
            else {
                anmB->Draw();
            }
            if (foodMode) {
                if (chatFlag) {
                    if (!chatcnt) {
                        if (msgNum >= 3) {
                            OpenChat(this, pgChatTbl[(msgNum - 3) / 2]);
                        }
                    }

                    chatcnt++;
                    if (chatcnt > 210) {
                        chatcnt = 0;
                    }
                }
            }
            break;
        case 4:
            anmC->NoteProcess();
            anmC->AnimateForward();
            anmC->SetMatrix_PosRotZYXScale(pos, dirc, scale);
            if (hitAttribute & 0x40000) {
                sceVu0FVECTOR amb;
                sceVu0FVECTOR ambs;
                ccDrawEnv::active->GetAmbient(amb);
                ambs[0] = amb[0];
                ambs[1] = amb[1];
                ambs[2] = amb[2];
                ccDrawEnv::active->SetAmbient(ambs);
                worldman->SleepDistantLight();
                anmC->Draw();
                worldman->AwakeDistantLight();
                ccDrawEnv::active->SetAmbient(amb);
            }
            else {
                anmC->Draw();
            }
            break;
        }
        worldman->SetActiveLayer(0);
    }

    if (evonum == 7 && grow.level == 4) {
        return 0;
    }
    return 0;
}

void ccPGuso::adultMain()
{
#if defined(VERSION_KR) || defined(VERSION_PAL)
    ccDummyPosRotChunk* dmy;
    float ds;
    float deg;
    float ndeg;
    float edeg;
    float degree;
    unsigned short deg0;
    unsigned short deg1;
    sceVu0FVECTOR cpos;

    // The course's host Grunty walks to the start while the race sets up
    if (ccPgRaceStartCheck()) {
        if (pgRace->pgNum == inuID - 0x91) {
            switch (pgRace->adultSw) {
            case 0:
                break;
            case 1:
                sceVu0CopyVector(cpos, pos);
                cpos[2] += 100.0f;
                cameraSetView(cpos, camID);
                break;
            case 2:
                bodyHit.HitDisable();
                ccDeleteCmnd(this);
                pgRace->adultSw++;
                actCnt = 0;
                localID = pgRace->pgNum;
                break;
            case 3:
                if (actCnt++ > 5) {
                    anm->SetAnm((ccAnmChunk*)ccsc->GetChunkAdrsF(anmTbl[1], 0), 0);
                    pgRace->adultSw++;
                    actCnt = 0;
                }
                break;
            case 4:
                if (actCnt++ > 90) {
                    anm->SetAnm((ccAnmChunk*)ccsc->GetChunkAdrsF(anmTbl[2], 0), 0);
                    pgRace->adultSw++;
                    actCnt = 0;
                    if (localID) {
                        sceVu0CopyVector(nextPos, pgAdultNextPos[localID]);
                    }
                    else {
                        sceVu0CopyVector(nextPos, pgKizokuNextPos[pgRace->townNum]);
                    }
                }
                break;
            case 5:
                spdeg = 0;
                ds = ccGetDist3D(pos, nextPos);
                deg = ccGetDirc(pos, nextPos);
                deg0 = RAD2DEG(dirc[2]);
                deg1 = RAD2DEG(deg);
                deg0 += (unsigned short)ccGetDircChg(deg0, deg1, 0x100);
                dirc[2] = DEG2RAD(deg0);
#ifdef VERSION_KR
                pos[0] += 12.0f * sinf(deg);
                pos[1] -= 12.0f * cosf(deg);
#else
                pos[0] += 1.2f * (12.0f * sinf(deg));
                pos[1] -= 1.2f * (12.0f * cosf(deg));
#endif
                sceVu0CopyVector(cpos, pos);
                cpos[2] += 100.0f;
                cameraSetView(cpos, camID);
                break;
            case 6:
                return;
            case 7:
                bodyHit.HitEnable();
                ccEntryCmnd(this);
                dmy = (ccDummyPosRotChunk*)GetMarker(*markPos);
                sceVu0CopyVector(pos, dmy->pos);
                sceVu0CopyVector(dirc, dmy->rot);
                anm->SetAnm((ccAnmChunk*)ccsc->GetChunkAdrsF(anmTbl[0], 0), 0);
                break;
            }
        }
    }
    else {
        switch (actProcess) {
        case 1:
            ccSetDirc(&dirc[2], plDirc, 0x40);
            break;
        case 2:
            // Turn back to the marker's facing
            dmy = (ccDummyPosRotChunk*)GetMarker(*markPos);
            edeg = RAD2DEG(dmy->rot[2]);
            ndeg = RAD2DEG(dirc[2]);
            degree = ccGetDircChg(ndeg, edeg, 0x80);
            dirc[2] = DEG2RAD(ndeg + degree);
            if (degree == 0.0f) {
                actProcess = 0;
            }
            break;
        }
    }
#endif
    sceVu0CopyVector(bodyHit.pos, pos);
    if (bodyHit.CollisionDetection()) {
#if defined(VERSION_US) || defined(VERSION_JP)
        sceVu0AddVector(pos, pos, bodyHit.offset);
        sceVu0AddVector(posP, posP, bodyHit.offset);
        sceVu0CopyVector(bodyHit.pos, pos);
#endif
        bodyHitFlag = 1;
        bodyHitCnt++;
    }
    else {
        bodyHitFlag = 0;
        bodyHitCnt = 0;
    }

    anm->NoteProcess();
    anm->AnimateForward();
    anm->SetMatrix_PosRotZYX(pos, dirc);
    Draw();

    worldman->SetActiveLayer(0);
}

// At a marker: rest, or skip ahead 1-3
void ccPGuso::move()
{
    ccDummyPosChunk* dmy;
    int randpos, i;
    float ds, deg;
    unsigned short deg0, deg1;
    sceVu0FVECTOR tp;
    ds = ccGetDist3D(pos, nextPos);
    deg = ccGetDirc(pos, nextPos);

    deg0 = RAD2DEG(dirc[2]);
    deg1 = RAD2DEG(deg);

    deg0 += (unsigned short)ccGetDircChg(deg0, deg1, 0x100);
    dirc[2] = DEG2RAD(deg0);
    if ((unsigned short)(deg1 - deg0 + 0x1000) < 0x2000) {
        if (ds > 80.0f && posCnt < 121) {
            if (bodyHitFlag) {
                if (bodyHitCnt < 40) {
                    deg -= 0.5f;
                }
                else if (bodyHitCnt < 100 && bodyHitCnt >= 60) {
                    deg += 0.5f;
                }
                else if (bodyHitCnt >= 120) {
                    bodyHitCnt = 0;
                }
            }
            if (actNum == 3) {
#ifdef VERSION_PAL
                pos[0] += 1.2f * (1.5f * sinf(deg));
                pos[1] -= 1.2f * (1.5f * cosf(deg));
#else
                pos[0] += 1.5f * sinf(deg);
                pos[1] -= 1.5f * cosf(deg);
#endif
            }
            else {
#ifdef VERSION_PAL
                pos[0] += 1.2f * (12.0f * sinf(deg));
                pos[1] -= 1.2f * (12.0f * cosf(deg));
#else
                pos[0] += 12.0f * sinf(deg);
                pos[1] -= 12.0f * cosf(deg);
#endif
            }
        }
        else {
            randpos = rand() & 3;
            if (randpos == 0 || randpos == 3) {
                actNum = 1;
                actProcess = 0;
                actCnt = 0;
            }
            else {
                for (i = 0; i < randpos; i++) {
                    markPos++;
                    if (*markPos == 0) {
                        markPos = markPosRes;
                    }
                }
            }

            dmy = GetMarker(*markPos);
            sceVu0CopyVector(nextPos, dmy->pos);
            posCnt = 0;
        }
    }

    ccTransPosW2M(tp, pos);
    pos[2] = ccLandHitCheck(tp, 0x20000002);
    hitAttribute = checkHitResultAttlibute();

    if (posCnt == 120) {
        ds = pos[0] - oldPos[0];
        if (ds > 50.0f || ds < -50.0f) {
            posCnt = 0;
        }
        ds = pos[1] - oldPos[1];
        if (ds > 50.0f || ds < -50.0f) {
            posCnt = 0;
        }
        ds = pos[2] - oldPos[2];
        if (ds > 50.0f || ds < -50.0f) {
            posCnt = 0;
        }
    }
    if (posCnt == 0) {
        sceVu0CopyVector(oldPos, pos);
    }
    posCnt++;
}

static inline void JudgeGrowthTrait(short difference, short& result)
{
    if (difference >= -7 && difference < 8) {
        result = 1;
    }
    else {
        result = 0;
    }
}

void ccPGuso::JudgeGrowth(GROWTH_PARAM* gp, short (&judge)[6])
{
#if defined(VERSION_KR) || defined(VERSION_PAL)
    short smell;
    short crooked;
    short cruel;
    short iq;
#endif
    short pure;
#if defined(VERSION_US) || defined(VERSION_JP)
    short iq;
    short cruel;
    short crooked;
    short smell;
#endif

    smell = gp->smell - grow.smell;
    crooked = gp->crooked - grow.crooked;
    cruel = gp->cruel - grow.cruel;
    iq = gp->iq - grow.iq;
    pure = gp->pure - grow.pure;

    JudgeGrowthTrait(smell, judge[0]);

    JudgeGrowthTrait(crooked, judge[1]);

    JudgeGrowthTrait(cruel, judge[2]);

    JudgeGrowthTrait(iq, judge[3]);

    JudgeGrowthTrait(pure, judge[4]);
}

// Apply the meal and select the next growth stage or food.
void ccPGuso::paramCalc()
{
    FOOD_PARAM* fp;
    GROWTH_PARAM* gp;
    short food[6];
    short tmp;
    short tmp2;
    int i;
    int needFood;
    short judge[6];
    int typeSel;
    char pgSize[4];

    typeSel = 0;
    fp = &foodTbl[foodKind];
    grow.size += fp->size * foodNum;
    grow.smell += fp->smell * foodNum;
    grow.crooked += fp->crooked * foodNum;
    grow.cruel += fp->cruel * foodNum;
    grow.iq += fp->iq * foodNum;
    grow.pure += fp->pure * foodNum;
    switch (game->town) {
    case 0:
        break;
    case 1:
        gp = &adultGusoParam[0];
        for (i = 0; i < 4; i++) {
            pgSize[i] = pgSizeParam[0][i];
        }
        break;
    case 2:
        gp = &adultGusoParam[1];
        for (i = 0; i < 4; i++) {
            pgSize[i] = pgSizeParam[1][i];
        }
        break;
    case 3:
        gp = &adultGusoParam[2];
        for (i = 0; i < 4; i++) {
            pgSize[i] = pgSizeParam[2][i];
        }
        break;
    case 4:
        gp = &adultGusoParam[3];
        for (i = 0; i < 4; i++) {
            pgSize[i] = pgSizeParam[3][i];
        }
        break;
    }

    gpSub[0] = gp->smell - grow.smell;
    gpSub[1] = gp->crooked - grow.crooked;
    gpSub[2] = gp->cruel - grow.cruel;
    gpSub[3] = gp->iq - grow.iq;
    gpSub[4] = gp->pure - grow.pure;
    changeAnmPG(0, dmylevel);
    if (grow.size >= pgSize[0] && grow.size < pgSize[1]) {
        if (grow.level <= 0) {
            evolevel = 1;
            evonum = 0;
            evocnt = 0;
            actProcess = 2;
        }
    }
    else if (grow.size >= pgSize[1] && grow.size < pgSize[2]) {
        if (grow.level < 2) {
            evolevel = 2;
            evonum = 0;
            evocnt = 0;
            actProcess = 2;
        }
    }
    else if (grow.size >= pgSize[2] && grow.size < pgSize[3]) {
        if (grow.level < 3) {
            evolevel = 3;
            evonum = 0;
            evocnt = 0;
            actProcess = 2;
        }
    }
    else if (grow.size >= pgSize[3]) {
        JudgeGrowth(gp, judge);
        judge[5] = 0;
        for (i = 0; i < 5; i++) {
            judge[5] += judge[i];
        }

        if (judge[5] == 5) {
            adultType = 1;
            adultSetup();
        }
        else {
            for (i = 0; i < 5; i++) {
                if (gpSub[i] < -10 || gpSub[i] > 10) {
                    typeSel++;
                    break;
                }
            }

            if (typeSel) {
                adultType = 0;
            }
            else {
                adultType = 2;
            }

            adultSetup();
        }

        actProcess = 0;
        actNum = 7;
        evonum = 0;
    }

    food[0] = gp->smell - grow.smell;
    food[1] = gp->crooked - grow.crooked;
    food[2] = gp->cruel - grow.cruel;
    food[3] = gp->iq - grow.iq;
    food[4] = gp->pure - grow.pure;
    if (food[0] < 0) {
        tmp = -food[0];
    }
    else {
        tmp = food[0];
    }

    needFood = 0;
    for (i = 0; i < 4; i++) {
        if (food[i + 1] < 0) {
            tmp2 = -food[i + 1];
        }
        else {
            tmp2 = food[i + 1];
        }

        if (tmp < tmp2) {
            tmp = tmp2;
            needFood = i + 1;
        }
    }

    if (tmp < 7) {
        msgNum = 0x21;
    }
    else {
        msgNum = 3;
        if (food[needFood] < 0) {
            msgNum += (needFoodTbl2[needFood][rand() & 3] - 1) * 2;
        }
        else {
            msgNum += (needFoodTbl1[needFood][rand() & 3] - 1) * 2;
        }
    }

    grow.foodNum = msgNum;
    *gSaveParam = grow;
}

void ccPGuso::evoAct()
{
    switch (evolevel) {
    case 1:
        evoActChibi2();
        break;
    case 2:
        evoActPon1();
        break;
    case 3:
        evoActPon2();
        break;
    }
}

// Chick to young pig
void ccPGuso::evoActChibi2()
{
    switch (evonum) {
    case 0:
        dmylevel = 1;
        SetBaseParam(ccGetNpcParam(0x9B));
        inuID = 0x9B;
        changeAnmPG(4, pgPtr->dmylevel);
        evonum++;

        ccVoiceRequest(-2, 0x25);
        break;
    case 1:
        if (anm->frameNow >= 60) {
            grow.level = dmylevel;
            changeAnmPG(0, dmylevel);
            pgScale = 1.5f;
            scale[0] = 1.5f;
            scale[1] = pgScale;
            scale[2] = pgScale;
            *gSaveParam = grow;
            evonum++;
            evocnt = 0;
        }
        else {
            if (anm->frameNow < 30) {
                scale[1] += 0.01f;
                scale[2] += 0.04f;
            }
            else {
                scale[1] += 0.01f;
                scale[2] -= 0.02f;
            }

            if (anm->frameNow == 30) {
                effEvolvePG(this);
            }
        }
        break;
    case 2:
        if (evocnt++ > 90) {
            actProcess = 3;
            evonum++;
        }
        break;
    }
}

// Chick to middle form; camera circles, bodies cross-fade
void ccPGuso::evoActPon1()
{
    sceVu0FVECTOR pos1;
    short deg;
    sceVu0FVECTOR amb;
    sceVu0FVECTOR ambs;
    switch (evonum) {
    case 0:

        SetBaseParam(ccGetNpcParam(0x9C));
        inuID = 0x9C;
        anmTbl = pgAnmPtr[0];
        changeAnmPG(4, 0);
        evonum++;

        transrate[0] = transparency;
        transrate[1] = 0.0f;
        changeAnmPG(4, 2);
        evocnt = 11;
        evoflag = 1;

        ccVoiceRequest(-3, 0x25);
        break;
    case 1:
        if (anm->frameNow >= 60) {
            evonum = 3;

            grow.level = dmylevel = 2;
            changeAnmPG(0, dmylevel);
            pgScale = 1.0f;
            scale[0] = pgScale;
            scale[1] = pgScale;
            scale[2] = pgScale;
            *gSaveParam = grow;
            evocnt = 0;

            transrate[0] = 0.0f;
            transrate[1] = 1.0f;
        }
        else {
            if (anm->frameNow < 30) {
                scale[1] += 0.01f;
                scale[2] += 0.02f;
            }
            else {
                scale[1] += 0.01f;
                scale[2] -= 0.01f;
            }

            if (anm->frameNow > 35 && anm->frameNow % 3 == 0) {
                evoEff();
            }

            if (anm->frameNow == 30) {
                effEvolvePG(this);
            }
        }
        break;
    case 2:

        if (camdist > 220.0f) {
            camdist -= 2.0f;
        }

        deg = RAD2DEG(camdeg);
        deg -= 0x200;
        camdeg = DEG2RAD(deg);
        pos1[0] = pos[0] + camdist * sin(camdeg);
        pos1[1] = pos[1] - camdist * cos(camdeg);
        pos1[2] = camPos[2];
        pos1[3] = 1.0f;
        cameraSetPos(pos1, camID);
        if (camView[2] < 140.0f) {
            camView[2] += 0.5f;
        }
        cameraSetView(camView, camID);
        sceVu0CopyVector(camPos, pos1);
        font->SetType(0);
        font->SetColor(7);
        font->SetLocate(4.0f, 13.0f);
        font->MakePacketStr((char*)"DEG  :", 0);
        font->MakeNum(4, 4, deg);
        evocnt++;
        if (evocnt > 128) {
            evonum++;
            grow.level = dmylevel = 2;
            changeAnmPG(0, dmylevel);
            pgScale = 1.0f;
            scale[0] = 1.0f;
            scale[1] = pgScale;
            scale[2] = pgScale;
            *gSaveParam = grow;
            evocnt = 0;
        }

        break;
    case 3:
        if (evocnt++ > 90) {
            evonum++;
        }
        break;
    case 4:
        ccSetDist(&camView[0], camViewDef[discNum][0], 0.1f);
        ccSetDist(&camView[1], camViewDef[discNum][1], 0.1f);
        ccSetDist(&camView[2], camViewDef[discNum][2], 0.1f);
        cameraSetView(camView, camID);
        ccSetDist(&camPos[0], camPosDef[discNum][0], 0.1f);
        ccSetDist(&camPos[1], camPosDef[discNum][1], 0.1f);
        ccSetDist(&camPos[2], camPosDef[discNum][2], 0.1f);
        cameraSetPos(camPos, camID);

        evoflag = 0;
        growthNum = 0;
        actProcess = 3;
        chatFlag = 1;
        break;
    }

    worldman->SetActiveLayer(5);

    anm->AnimateForward();
    anm->SetMatrix_PosRotZYXScale(pos, dirc, scale);
    anm->NoteProcess();
    anmB->AnimateForward();
    anmB->SetMatrix_PosRotZYX(pos, dirc);
    anmB->NoteProcess();
    switch (evonum) {
    case 0:
        Draw();
        break;
    case 1:
        if (hitAttribute & 0x40000) {
            ccDrawEnv::active->GetAmbient(amb);
            ambs[0] = amb[0];
            ambs[1] = amb[1];
            ambs[2] = amb[2];
            ccDrawEnv::active->SetAmbient(ambs);
            worldman->SleepDistantLight();
            anm->localtp = transrate[0];
            anm->Draw();
            if (evocnt % 5 == 0) {
                (ccDrawEnv::active)->SetShadowAlpha(transrate[1]);
                anmB->localtp = transrate[1];
                anmB->Draw();
            }
            worldman->AwakeDistantLight();
            ccDrawEnv::active->SetAmbient(amb);
        }
        else {
            anm->localtp = transrate[0];
            anm->Draw();
            if (evocnt % 5 == 0) {
                (ccDrawEnv::active)->SetShadowAlpha(transrate[1]);
                anmB->localtp = transrate[1];
                anmB->Draw();
            }
        }

        evocnt++;
        evocnt = (unsigned char)evocnt;
        break;
    case 2:
    case 3:
    case 4:
        anmB->localtp = transrate[1];
        anmB->Draw();
        break;
    }
    worldman->SetActiveLayer(0);
}

// Young pig to full size; chicks skip here and cross-fade
void ccPGuso::evoActPon2()
{
    ccAnm* anmNow;
    sceVu0FVECTOR amb;
    sceVu0FVECTOR ambs;

    switch (evonum) {
    case 0:
        SetBaseParam(ccGetNpcParam(0x9D));
        inuID = 0x9D;
        if (grow.level < 2) {
            anmTbl = pgAnmPtr[0];
            changeAnmPG(4, 0);
            evoflag = 1;
            evonum = 10;
        }
        else {
            anmTbl = pgAnmPtr[2];
            changeAnmPG(4, 2);
            evonum++;
        }

        transrate[0] = transparency;
        transrate[1] = 0.0f;
        changeAnmPG(4, 2);
        evocnt = 11;
        ccVoiceRequest(-3, 0x25);
        break;
    case 1:
        if (grow.level < 2) {
            anmNow = anm;
        }
        else {
            anmNow = anmB;
        }

        if (anmNow->frameNow >= 60) {
            grow.level = dmylevel = 3;
            changeAnmPG(0, dmylevel);
            pgScale = 1.2f;
            scale[0] = pgScale;
            scale[1] = pgScale;
            scale[2] = pgScale;
            *gSaveParam = grow;
            evonum++;
            evocnt = 0;
        }
        else {
            if (anmNow->frameNow < 30) {
                scale[1] += 0.01f;
                scale[2] += 0.04f;
            }
            else {
                scale[1] += 0.01f;
                scale[2] -= 0.02f;
            }

            if (anmNow->frameNow > 30 && (anmNow->frameNow & 1)) {
                evoEff();
            }

            if (anmNow->frameNow == 30) {
                effEvolvePG(this);
            }
        }
        break;
    case 2:
        if (evocnt++ > 90) {
            actProcess = 3;
            evonum++;
        }
        break;
    case 10:
        anmNow = anm;
        if (anmNow->frameNow >= 60) {
            evonum = 20;
            grow.level = dmylevel = 3;
            changeAnmPG(0, dmylevel);
            pgScale = 1.2f;
            scale[0] = 1.2f;
            scale[1] = pgScale;
            scale[2] = pgScale;
            *gSaveParam = grow;
            evoflag = 0;
            transrate[0] = 0.0f;
            anmB->SetLocalTp(transrate[1] = 1.0f);
        }
        else {
            if (anmNow->frameNow < 30) {
                scale[1] += 0.02f;
                scale[2] += 0.05f;
            }
            else {
                scale[1] += 0.01f;
                scale[2] -= 0.02f;
            }

            if (anmNow->frameNow > 30 && (anmNow->frameNow & 1)) {
                evoEff();
            }

            if (anmNow->frameNow == 30) {
                effEvolvePG(this);
            }
        }
        break;
    case 20:
        evoflag = 0;
        growthNum = 0;
        actProcess = 3;
        chatFlag = 1;
        return;
    }

    if (evoflag) {
        worldman->SetActiveLayer(5);
        anm->AnimateForward();
        anm->SetMatrix_PosRotZYXScale(pos, dirc, scale);
        anm->NoteProcess();
        anmB->AnimateForward();
        anmB->SetMatrix_PosRotZYX(pos, dirc);
        anmB->NoteProcess();
        switch (evonum) {
        case 0:
            Draw();
            break;
        case 10:
            if (hitAttribute & 0x40000) {
                ccDrawEnv::active->GetAmbient(amb);
                ambs[0] = amb[0];
                ambs[1] = amb[1];
                ambs[2] = amb[2];
                ccDrawEnv::active->SetAmbient(ambs);
                worldman->SleepDistantLight();
                anm->localtp = transrate[0];
                anm->Draw();
                if (evocnt % 5 == 0) {
                    (ccDrawEnv::active)->SetShadowAlpha(transrate[1]);
                    anmB->localtp = transrate[1];
                    anmB->Draw();
                }

                worldman->AwakeDistantLight();
                ccDrawEnv::active->SetAmbient(amb);
            }
            else {
                anm->localtp = transrate[0];
                anm->Draw();
                if (evocnt % 5 == 0) {
                    (ccDrawEnv::active)->SetShadowAlpha(transrate[1]);
                    anmB->localtp = transrate[1];
                    anmB->Draw();
                }
            }

            evocnt++;
            evocnt = (unsigned char)evocnt;
            break;
        case 2:
        case 3:
            anmB->localtp = transrate[1];
            anmB->Draw();
            break;
        }

        worldman->SetActiveLayer(0);
    }
}

// Adult reveal; then stays, or runs off and vanishes
void ccPGuso::evoActAdult()
{
    ccAnm* anmNow;
#ifdef VERSION_JP
    int pgItemMsg[9] = { 14, 11, 13, 11, 12, 17, 15, 15, 20 };
#else
    int pgItemMsg[9] = { 14, 11, 13, 11, 12, 13, 11, 11, 16 };
#endif
    float deg;
    unsigned short deg0;
    unsigned short deg1;
    unsigned short deg2;

    switch (evonum) {
    case 0:
        if (grow.level < 2) {
            changeAnmPG(0, 0);
            evonum++;
        }
        else {
            changeAnmPG(0, 2);
            evonum++;
        }

        evocnt = 0;
        break;
    case 1:
        if (evocnt == 30) {
            growthNum = 2;
        }

        if (evocnt > 120) {
            if (grow.level < 2) {
                changeAnmPG(4, 0);
                evonum++;
            }
            else {
                changeAnmPG(4, 2);
                evonum++;
            }

            switch (localID) {
            case 0:
                ccVoiceRequest(ccCheckVoiceGrp(0x91), 0x17);
                break;
            case 1:
                ccVoiceRequest(ccCheckVoiceGrp(0x92), 0x14);
                break;
            case 2:
                ccVoiceRequest(ccCheckVoiceGrp(0x93), 0x17);
                break;
            case 3:
                ccVoiceRequest(ccCheckVoiceGrp(0x94), 0x15);
                break;
            case 4:
#ifdef VERSION_JP
                ccVoiceRequest(ccCheckVoiceGrp(0x95), 0x1A);
#else
                ccVoiceRequest(ccCheckVoiceGrp(0x95), 0x19);
                break;
            case 5:
                ccVoiceRequest(ccCheckVoiceGrp(0x96), 0x17);
                break;
            case 6:
                ccVoiceRequest(ccCheckVoiceGrp(0x97), 0x15);
                break;
            case 7:
                ccVoiceRequest(ccCheckVoiceGrp(0x98), 0x15);
                break;
            case 8:
                ccVoiceRequest(ccCheckVoiceGrp(0x99), 0x1A);
#endif
                break;
            }
        }

        if (evocnt == 20) {
            effGrowPG(this);
        }

        evocnt++;
        break;
    case 2:
        if (grow.level < 2) {
            anmNow = anm;
        }
        else {
            anmNow = anmB;
        }

        if (anmNow->frameNow >= 60) {
            grow.level = dmylevel = 4;
            changeAnmPG(0, dmylevel);
            pgScale = 1.0f;
            scale[0] = pgScale;
            scale[1] = pgScale;
            scale[2] = pgScale;
            evonum++;
            if (exist) {
                msgNum = 5;
            }
            else if (saveData->GetItemNum(0, 15, 0x31) > 0) {
                msgNum = pgItemMsg[localID];
            }
            else {
                msgNum = 1;
            }

            ccEvVoiceStop();
            growthNum = 3;
            evocnt = 0;
            *gSaveParam = grow;
        }
        else {
            if (anmNow->frameNow < 30) {
                scale[1] += 0.01f;
                scale[2] += 0.04f;
            }
            else {
                scale[1] += 0.01f;
                scale[2] -= 0.02f;
            }

            if (anmNow->frameNow == 50) {
                effEvolvePG(this);
            }

#if defined(VERSION_KR) || defined(VERSION_PAL)
            // FAKEMATCH: prevent MWCC 3.0b38 from jump-threading bne past the case 2 break
            {
                int x = evonum ? 1 : 2;
                (void)x;
            }
#endif
        }
        break;
    case 3:
        if (evocnt++ > 15) {
            evonum++;
        }
        break;
    case 4:
        if (growthNum == 4) {
            msgNum = 0;
            if (exist) {
                evonum++;
#ifdef VERSION_JP
                nextPos[0] = -1036.42f;
                nextPos[1] = -8516.26f;
                nextPos[2] = 1198.51f;
#else
                switch (game->town) {
                case 0:
                case 1:
                case 2:
                case 4:
                    nextPos[0] = -1036.42f;
                    nextPos[1] = -8516.26f;
                    nextPos[2] = 1198.51f;
                    break;
                case 3:
                    nextPos[0] = 3389.29f;
                    nextPos[1] = -8353.67f;
                    nextPos[2] = 1198.51f;
                    break;
                }
#endif

                evocnt = 0;
                changeAnmPG(3, grow.level);
            }
            else {
                actNum = 3;
                affectFunc = dogActionAdult;
            }
        }
        break;
    case 5:
        deg = ccGetDirc(pos, nextPos);
        deg0 = RAD2DEG(dirc[2]);
        deg1 = RAD2DEG(deg);
        deg0 += (unsigned short)ccGetDircChg(deg0, deg1, 0x100);
        dirc[2] = DEG2RAD(deg0);
        evocnt++;
        if (evocnt == 60) {
            changeAnmPG(1, grow.level);
            switch (localID) {
            case 0:
                ccVoiceRequest(ccCheckVoiceGrp(0x91), 0x14);
                break;
            case 1:
                ccVoiceRequest(ccCheckVoiceGrp(0x92), 0x11);
                break;
            case 2:
                ccVoiceRequest(ccCheckVoiceGrp(0x93), 0x13);
                break;
            case 3:
                ccVoiceRequest(ccCheckVoiceGrp(0x94), 0x11);
                break;
            case 4:
#ifdef VERSION_JP
                ccVoiceRequest(ccCheckVoiceGrp(0x95), 0x13);
#else
                ccVoiceRequest(ccCheckVoiceGrp(0x95), 0x12);
                break;
            case 5:
                ccVoiceRequest(ccCheckVoiceGrp(0x96), 0x13);
                break;
            case 6:
                ccVoiceRequest(ccCheckVoiceGrp(0x97), 0x11);
                break;
            case 7:
                ccVoiceRequest(ccCheckVoiceGrp(0x98), 0x11);
                break;
            case 8:
                ccVoiceRequest(ccCheckVoiceGrp(0x99), 0x16);
#endif
                break;
            }
        }

        if (evocnt > 150) {
            evonum++;
            changeAnmPG(2, grow.level);
            evocnt = 0;
            spdeg = 0;
        }
        break;
    case 6:
        runAway();
        ccSetDist(&camView[0], pos[0], 0.1f);
        ccSetDist(&camView[1], pos[1], 0.1f);
        ccSetDist(&camView[2], pos[2], 0.1f);
        cameraSetView(camView, camID);
        if (evocnt > 80) {
            scale[1] -= 0.1f;
            if (scale[1] < 0.0f) {
                scale[1] = 0.0f;
                if (evocnt % 4 == 0) {
                    pgDead();
                }
            }
        }

        if (evocnt == 50) {
            switch (localID) {
            case 0:
                ccVoiceRequest(ccCheckVoiceGrp(0x91), 0x1A);
                break;
            case 1:
                ccVoiceRequest(ccCheckVoiceGrp(0x92), 0x17);
                break;
            case 2:
                ccVoiceRequest(ccCheckVoiceGrp(0x93), 0x19);
                break;
            case 3:
                ccVoiceRequest(ccCheckVoiceGrp(0x94), 0x17);
                break;
            case 4:
#ifdef VERSION_JP
                ccVoiceRequest(ccCheckVoiceGrp(0x95), 0x1C);
#else
                ccVoiceRequest(ccCheckVoiceGrp(0x95), 0x1B);
                break;
            case 5:
                ccVoiceRequest(ccCheckVoiceGrp(0x96), 0x19);
                break;
            case 6:
                ccVoiceRequest(ccCheckVoiceGrp(0x97), 0x17);
                break;
            case 7:
                ccVoiceRequest(ccCheckVoiceGrp(0x98), 0x17);
                break;
            case 8:
                ccVoiceRequest(ccCheckVoiceGrp(0x99), 0x1C);
#endif
                break;
            }
        }

        if (evocnt++ > 120) {
            evonum++;
            growthNum = 5;
            evocnt = 0;
        }
        break;
    case 10:
        break;
    }
}

void ccPGuso::runAway()
{
    float ds;
    float deg;
    float deg3;
    unsigned short deg0;
    unsigned short deg1;
    ds = ccGetDist3D(pos, nextPos);
    deg = ccGetDirc(pos, nextPos);

    deg0 = RAD2DEG(dirc[2]);
    deg1 = RAD2DEG(deg);
    deg0 += (unsigned short)ccGetDircChg(deg0, deg1, 0x100);
    dirc[2] = DEG2RAD(deg0);

#ifdef VERSION_PAL
    pos[0] += 1.2f * (12.0f * sinf(deg));
    pos[1] -= 1.2f * (12.0f * cosf(deg));

    deg3 = DEG2RAD(spdeg);
    pos[2] += 1.2f * (20.0f * sinf(deg3));
#else
    pos[0] += 12.0f * sinf(deg);
    pos[1] -= 12.0f * cosf(deg);

    deg3 = DEG2RAD(spdeg);
    pos[2] += 20.0f * sinf(deg3);
#endif
    spdeg += 0x40;
    if (spdeg > 0x8000) {
        spdeg = 0x8000;
    }

    hitAttribute = checkHitResultAttlibute();
}

void ccPGuso::pgDead()
{
    sceVu0FVECTOR p;
    sceVu0FVECTOR s;
    sceVu0FMATRIX m;
    sceVu0UnitMatrix(m);
    sceVu0RotMatrixZ(m, m, dirc[2]);
    sceVu0CopyVector(p, pos);
    p[2] += 40.0f;
    p[3] = 1.0f;
    ZERO_VECTOR(s);
    s[1] = 0.1f * (0.075f * (-1.0f * speed) * (10 - rand() % 5));
    sceVu0ApplyMatrix(s, m, s);
    effSmoke(p, s, 10.0f, 30, 1, 0x200, 0x20);
}

// Loads the adult body; records it in the save
void ccPGuso::adultSetup()
{
    char* ccsname;

    switch (adultType) {
    case 0:
        localID = 0;
        SetBaseParam(ccGetNpcParam(0x91));
        grow.type[0] = 1;

        if (gSaveParam->type[0] == 1) {
            exist = 1;
        }
        break;
    case 1:
        localID = game->town * 2 - 1;
        SetBaseParam(ccGetNpcParam(localID + 0x91));
        grow.type[1] = 1;

        if (gSaveParam->type[1] == 1) {
            exist = 1;
        }
        break;
    case 2:
        localID = game->town * 2;
        SetBaseParam(ccGetNpcParam(localID + 0x91));
        grow.type[2] = 1;

        if (gSaveParam->type[2] == 1) {
            exist = 1;
        }
        break;
    }
    ccsname = ccsTblPG[localID];
    ccscC = ccStream::GetCCSAdrs(ccsname);
#ifdef VERSION_US
    clumpC = new ccClump((ccClumpChunk*)ccscC->GetChunkAdrsF("CMP_trall", 0));
#else
    clumpC = new ccClump((ccClumpChunk*)GetChunk(ccscC, "CMP_trall"));
#endif
    anmC = new ccAnm;
    anmTbl = pgAnmPtrAdult[localID];
    anmC->SetAnm((ccAnmChunk*)ccscC->GetChunkAdrsF(anmTbl[0], 0), 0);
#ifdef VERSION_US
    NoteFunc(anmC) = inuCheckNote;
#else
    SetNoteFunc(inuCheckNote, anmC);
#endif

    delFlag = 1;

    *gSaveParam = grow;

    AddInuCount(localID);
}

// Level 0-1 chick, 2-3 young pig, 4 adult
void ccPGuso::changeAnmPG(int anmNo, int level)
{
    switch (level) {
    case 0:
    case 1:
        anmTbl = pgAnmPtr[level];
        anm->SetAnm((ccAnmChunk*)ccsc->GetChunkAdrsF(anmTbl[anmNo], 0), 0);
        break;
    case 2:
    case 3:
        anmTbl = pgAnmPtr[level];
        anmB->SetAnm((ccAnmChunk*)ccscB->GetChunkAdrsF(anmTbl[anmNo], 0), 0);
        break;
    case 4:
        anmTbl = pgAnmPtrAdult[localID];
        anmC->SetAnm((ccAnmChunk*)ccscC->GetChunkAdrsF(anmTbl[anmNo], 0), 0);
        break;
    }

    anmNum = anmNo;
}

static void setDog(int id)
{
    ccEntryParam ep;
    ccDummyPosRotChunk* dmy;
    char** markPos;
    GROWTH_PARAM* gp;
    int townNum;

    sceVu0FVECTOR deg = { 0.0f, 0.0f, 0.0f, 1.0f };
    int inuID;
    ccEntryParamClear(&ep);

    ep.type = 2;
    ep.id = id;
    ep.area = 0;
    ep.areaNum = game->town;
    ep.floor = game->floor;
    ep.block = game->block;
    ep.entRoot = -1;

    ep.param[0] = 0;

    townNum = game->town;

    // Unused
    gp = saveData->GetGrowth(townNum);

    if (id > 0x99) {
#ifdef VERSION_US
        markPos = markPosTbl[(townNum - 1) * 2];
#else
        int idx = townNum - 1;
        markPos = markPosTbl[idx * 2];
#endif
        dmy = (ccDummyPosRotChunk*)GetMarker(markPos[0]);
#ifndef VERSION_JP
        sceVu0CopyVector(ep.pos, dmy->pos);

        sceVu0CopyVector(ep.dirc, deg);
#endif
    }
    else {
#ifdef VERSION_US
        markPos = markPosTbl[(townNum - 1) * 2 + 1];
#else
        int idx = townNum - 1;
        markPos = markPosTbl[idx * 2 + 1];
#endif
        if (id > 0x91) {
            inuID = id - 0x92;
            if (inuID % 2 == 0) {
                markPos += 1;
            }
            else {
                markPos += 2;
            }
        }
        dmy = (ccDummyPosRotChunk*)GetMarker(*markPos);
#ifndef VERSION_JP
        sceVu0CopyVector(ep.pos, dmy->pos);
        sceVu0CopyVector(ep.dirc, dmy->rot);
#endif
    }

#ifdef VERSION_JP
    sceVu0CopyVector(ep.pos, dmy->pos);
    sceVu0CopyVector(ep.dirc, deg);
#endif

    g_entCtrl->entryObject(&ep);
}

// Young pigs, plus the adult unless it went missing
void ccSetChibiGuso()
{
    GROWTH_PARAM* gp;
    int i;

#ifdef VERSION_US
    if (game->area) {
        return;
    }
#else
    int area = game->GetArea();

    if (area) {
        return;
    }
#endif

    gp = GrowthOf(game->GetTown());

    if (game->town <= 0) {
        return;
    }

    for (i = 0; i < 3; i++) {
        if (gp->type[i]) {
            switch (i) {
            case 0:
                setDog(0x91);
                break;
            case 1:
                switch (game->town) {
                case 1:
                    setDog(0x92);
                    break;
                case 2:
                    setDog(0x94);
                    break;
                case 3:
                    setDog(0x96);
                    break;
                case 4:
                    setDog(0x98);
                    break;
                }
                break;
            case 2:
                switch (game->town) {
                case 1:
                    setDog(0x93);
                    break;
                case 2:
                    setDog(0x95);
                    break;
                case 3:
                    setDog(0x97);
                    break;
                case 4:
                    setDog(0x99);
                    break;
                }
                break;
            }
        }
    }

    if (gp->level == 4) {
        if (gp->type[0] && gp->type[1] && gp->type[2]) {
#if defined(VERSION_KR) || defined(VERSION_PAL)
            for (i = 0; i < 3; i++) {
                ccSetPgFlag(i);
            }
#endif
            return;
        }
        gp->level = 0;
        gp->size = 0;
        gp->smell = 0;
        gp->crooked = 0;
        gp->cruel = 0;
        gp->iq = 0;
        gp->pure = 0;
    }

    switch (gp->level) {
    case 0:
        setDog(0x9A);
        break;
    case 1:
        setDog(0x9B);
        break;
    case 2:
        setDog(0x9C);
        break;
    case 3:
        setDog(0x9D);
        break;
    }
}

// Ignore commands during evolution (action 8).
static inline void SetDiscPos(ccPGuso* inu)
{
    float deg;
    float d[4];

    sceVu0CopyVector(inu->pos, inuPos[inu->discNum]);
    sceVu0CopyVector(inu->bodyHit.pos, inu->pos);
    SetPlayerPos(playerPos[inu->discNum]);
    deg = ccGetDirc0(playerPos[inu->discNum], inuPos[inu->discNum]);
    sceVu0CopyVector(d, plw.pw->dirc);
    d[2] = deg;
    sceVu0CopyVector(plw.pw->dirc, d);
    deg = ccGetDirc0(inuPos[inu->discNum], playerPos[inu->discNum]);
    sceVu0CopyVector(d, inu->dirc);
    d[2] = deg;
    sceVu0CopyVector(inu->dirc, d);
}

static void dogAction(ccChar* p)
{
    ccPGuso* inu;

    inu = (ccPGuso*)p;

    switch (inu->affectType) {
    case 15:
        if (inu->actNum != 8) {
            inu->actNum = 2;
            inu->actProcess = 0;

            if (inu->grow.level == 4) {
                inu->msgNum = 7;
            }

            else if (inu->grow.size == 0) {
                inu->msgNum = 2;
            }
            else {
                inu->msgNum = inu->grow.foodNum;
            }

            inu->chatFlag = 0;
            ccChat->CloseChat();
        }
        break;
    case 14:

        if (inu->actNum != 8) {
            inu->actNum = 0;

            inu->actProcess = 0;
            inu->selFood = 0;

            if (inu->grow.level == 4) {
                inu->msgNum = 0;
            }

            inu->chatFlag = 0;
        }
        break;
    case 0:
        if (inu->actNum != 8) {
            inu->actNum = 3;
            inu->actProcess = 0;

            ccChat->CloseChat();
            inu->msgNum = 0;
        }
        break;
    case 11:

        if (!inu->camFlag) {
            sceVu0CopyVector(inu->camPos, camPosDef[inu->discNum]);
            sceVu0CopyVector(inu->camView, camViewDef[inu->discNum]);
            changeCamera(3);
            cameraSetPos(inu->camPos, camID);
            cameraSetView(inu->camView, camID);
            inu->camFlag = 1;
            inu->actNum = 4;

            SetDiscPos(inu);
        }
        else {
            changeCamera(1);
            inu->camFlag = 0;

            if (inu->evonum == 7 && inu->grow.level == 4) {
                inu->deleteCmnd(1);
            }
        }

        break;
    case 19:
        if (inu->actNum != 8) {
            inu->actNum = 6;
            inu->actProcess = 0;
            inu->foodKind = inu->affectParam[0];
            inu->foodNum = inu->affectParam[1];
            inu->growthNum = 1;
            inu->chatFlag = 0;
            ccChat->CloseChat();
            inu->chatcnt = 0;
        }
    }
}

// Adult answers its owner with a random line
static void dogAction2(ccChar* p)
{
    ccPGuso* inu;

    inu = (ccPGuso*)p;

    switch (inu->affectType) {
    case 15:
        switch (inu->inuID) {
        case 0x91: {
            int randMsg0[4] = { 7, 9, 10, 12 };
            inu->msgNum = randMsg0[ccRand() & 3];
            break;
        }
        case 0x92: {
            int randMsg2[4] = { 7, 8, 9, 10 };
            inu->msgNum = randMsg2[ccRand() & 3];
            break;
        }
        case 0x93: {
            int randMsg3[4] = { 7, 8, 10, 12 };
            inu->msgNum = randMsg3[ccRand() & 3];
            break;
        }
        case 0x94: {
            int randMsg4[4] = { 7, 8, 9, 10 };
            inu->msgNum = randMsg4[ccRand() & 3];
            break;
        }
        case 0x95: {
            int randMsg5[4] = { 7, 8, 9, 10 };
            inu->msgNum = randMsg5[ccRand() & 3];
            break;
        }

#ifndef VERSION_JP
        case 0x96: {
            int randMsg6[4] = { 7, 8, 9, 10 };
            inu->msgNum = randMsg6[ccRand() & 3];
            break;
        }
        case 0x97: {
            int randMsg7[4] = { 7, 8, 9, 10 };
            inu->msgNum = randMsg7[ccRand() & 3];
            break;
        }
        case 0x98: {
            int randMsg8[4] = { 7, 8, 9, 10 };
            inu->msgNum = randMsg8[ccRand() & 3];
            break;
        }
        case 0x99: {
            int randMsg9[4] = { 7, 8, 10, 14 };
            inu->msgNum = randMsg9[ccRand() & 3];
            break;
        }
#endif
        default:
            inu->msgNum = 7;
            break;
        }
        break;
    case 14:

        inu->msgNum = 7;
#if defined(VERSION_KR) || defined(VERSION_PAL)
        inu->actProcess = 1;
#endif
        break;
    case 0:
#if defined(VERSION_KR) || defined(VERSION_PAL)
        inu->actProcess = 2;
#endif
        break;
    case 11:
        break;
    case 19:
        break;
    }
}

static void dogActionAdult(ccChar* p)
{
    ccPGuso* inu;

    inu = (ccPGuso*)p;

    switch (inu->affectType) {
    case 15:
        if (inu->actNum != 8) {
            inu->actNum = 2;
            inu->actProcess = 0;

            switch (inu->localID) {
            case 0: {
                int randMsg0[4] = { 7, 9, 10, 12 };
                inu->msgNum = randMsg0[ccRand() & 3];
                break;
            }
            case 1: {
                int randMsg2[4] = { 7, 8, 9, 10 };
                inu->msgNum = randMsg2[ccRand() & 3];
                break;
            }
            case 2: {
                int randMsg3[4] = { 7, 8, 10, 12 };
                inu->msgNum = randMsg3[ccRand() & 3];
                break;
            }
            case 3: {
                int randMsg4[4] = { 7, 8, 9, 10 };
                inu->msgNum = randMsg4[ccRand() & 3];
                break;
            }
            case 4: {
                int randMsg5[4] = { 7, 8, 9, 10 };
                inu->msgNum = randMsg5[ccRand() & 3];
                break;
            }

#ifndef VERSION_JP
            case 5: {
                int randMsg6[4] = { 7, 8, 9, 10 };
                inu->msgNum = randMsg6[ccRand() & 3];
                break;
            }
            case 6: {
                int randMsg7[4] = { 7, 8, 9, 10 };
                inu->msgNum = randMsg7[ccRand() & 3];
                break;
            }
            case 7: {
                int randMsg8[4] = { 7, 8, 9, 10 };
                inu->msgNum = randMsg8[ccRand() & 3];
                break;
            }
            case 8: {
                int randMsg9[4] = { 7, 8, 10, 14 };
                inu->msgNum = randMsg9[ccRand() & 3];
                break;
            }
#endif
            default:
                inu->msgNum = 7;
                break;
            }
        }
        break;
    case 14:
        if (inu->actNum != 8) {
            inu->actNum = 0;
            inu->actProcess = 0;
            inu->selFood = 0;

            inu->msgNum = 7;
        }

        break;
    case 0:
        if (inu->actNum != 8) {
            inu->actNum = 3;
            inu->actProcess = 0;
        }
        break;
    case 11:
        if (!inu->camFlag) {
            sceVu0CopyVector(inu->camPos, camPosDef[inu->discNum]);
            sceVu0CopyVector(inu->camView, camViewDef[inu->discNum]);
            changeCamera(3);
            cameraSetPos(inu->camPos, camID);
            cameraSetView(inu->camView, camID);
            inu->camFlag = 1;
            inu->actNum = 4;

            SetDiscPos(inu);
        }
        else {
            changeCamera(1);
            inu->camFlag = 0;

            if (inu->evonum == 7 && inu->grow.level == 4) {
                inu->deleteCmnd(1);
            }
        }
        break;
    }
}

static void inuCheckNote(ccAnmNote* note)
{
    switch (note->event) {
    case 1:
    case 2:
        if (note->param < 2) {
            pgPtr->effect();
        }
        else {
            ccSeSetParamInu(note->param, pgPtr);
        }

        break;
    }
}

void ccPGuso::burpEff()
{
    sceVu0FVECTOR p, s;
    sceVu0FVECTOR offset;
    sceVu0FMATRIX m;
    float burpSize;
    sceVu0UnitMatrix(m);
    sceVu0RotMatrixZ(m, m, dirc[2]);
    ZERO_VECTOR(offset);
    switch (grow.level) {
    case 0:
        offset[1] = -50.0f;
        offset[2] = 45.0f;
        burpSize = 1.0f;
        break;
    case 1:
        offset[1] = -80.0f;
        offset[2] = 55.0f;
        burpSize = 1.2f;
        break;
    case 2:
        offset[1] = -80.0f;
        offset[2] = 65.0f;
        burpSize = 2.0f;
        break;
    case 3:
        offset[1] = -100.0f;
        offset[2] = 85.0f;
        burpSize = 2.5f;
        break;
    }
    sceVu0CopyVector(p, pos);
    sceVu0ApplyMatrix(offset, m, offset);
    p[0] += offset[0];
    p[1] += offset[1];
    p[2] += offset[2];
    p[3] = 1.0f;
    ZERO_VECTOR(s);
    s[1] = -2.0f;
    s[2] = 0.5f;
    sceVu0ApplyMatrix(s, m, s);
#ifdef VERSION_JP
    effSmoke(p, s, burpSize, 5, 0x6A, 0x200, 0x20);
#else
    effSmoke(p, s, burpSize, 5, 0x72, 0x200, 0x20);
#endif
}

void ccPGuso::evoEff()
{
    sceVu0FVECTOR p;
    sceVu0FVECTOR s;
    sceVu0FVECTOR offset;
    sceVu0FMATRIX m;
    sceVu0UnitMatrix(m);
    sceVu0RotMatrixZ(m, m, dirc[2]);
    ZERO_VECTOR(offset);

    switch (grow.level) {
    case 0:
        offset[1] = -100.0f;
        offset[2] = 25.0f;
        break;
    case 1:
        offset[1] = -100.0f;
        offset[2] = 50.0f;
        break;
    case 2:
        offset[1] = -120.0f;
        offset[2] = 70.0f;
        break;
    case 3:
        offset[1] = -170.0f;
        offset[2] = 70.0f;
        break;
    }

    offset[0] = ccRandF(63.0f, 31.0f) - 32.0f;

    sceVu0CopyVector(p, pos);
    sceVu0ApplyMatrix(offset, m, offset);
    p[0] += offset[0];
    p[1] += offset[1];
    p[2] += offset[2];
    p[3] = 1.0f;
    ZERO_VECTOR(s);
    s[1] = 0.5f;
    s[2] = 3.0f;
    sceVu0ApplyMatrix(s, m, s);
#ifdef VERSION_JP
    effSmoke(p, s, 4.0f, 10, 0x65, 0x200, 0x20);
#else
    effSmoke(p, s, 4.0f, 10, 0x6D, 0x200, 0x20);
#endif
}

// Dust behind the running adult
void ccPGuso::effect()
{
    ccObj* op;
    sceVu0FVECTOR p;
    sceVu0FVECTOR s;
    sceVu0FVECTOR offset;
    sceVu0FMATRIX m;
#ifdef VERSION_JP
    if (transparency <= 0.05f) {
        return;
    }
#else
    if (!(transparency > 0.05f)) {
        return;
    }
#endif
    if (grow.level < 4) {
        return;
    }
    if (evonum == 6) {
        speed = 10.0f;

        sceVu0UnitMatrix(m);
        sceVu0RotMatrixZ(m, m, dirc[2]);
        ZERO_VECTOR(offset);
        offset[0] = 0.0f;
        offset[1] = 200.0f;
        offset[2] = 50.0f;
        sceVu0ApplyMatrix(offset, m, offset);
        op = (ccObj*)clump->GetObjAdrsF("OBJ_t0 fl leg2", 0, 0);

        sceVu0CopyVector(p, pos);
        p[0] += offset[0];
        p[1] += offset[1];
        p[2] += offset[2];
        p[3] = 1.0f;
        ZERO_VECTOR(s);
        s[1] = 0.1f * (0.075f * (-1.0f * speed) * (10 - rand() % 5));
        sceVu0ApplyMatrix(s, m, s);
        effSmoke(p, s, 3.0f, 10, 1, 0x200, 0x20);

#ifndef VERSION_JP
        ccSeOn3D(0x35, pos);
#endif
    }
}

#ifdef VERSION_US
#pragma stale_hascall(0, 0, 1)
#endif
void ccPGuso::moveCam()
{
    switch (grow.level) {
    case 0:
        ccSetDist(camView, pos[0], 0.1f);
        ccSetDist(&camView[1], pos[1], 0.1f);
        ccSetDist(&camView[2], 50.0f + pos[2], 0.1f);
    case 1:
        ccSetDist(camView, pos[0] - 10.0f, 0.1f);
        ccSetDist(&camView[1], pos[1], 0.1f);
        ccSetDist(&camView[2], 50.0f + pos[2], 0.1f);
        break;
    case 2:
    case 3:
        ccSetDist(camView, pos[0] - 20.0f, 0.1f);
        ccSetDist(&camView[1], pos[1], 0.1f);
        ccSetDist(&camView[2], 80.0f + pos[2], 0.1f);
        break;
    }
    cameraSetView(camView, camID);
}

// Which pig (0-2) the town's adult came from, or negative
int ccPgAdultCheck(int townNum, int pgType)
{
    GROWTH_PARAM* gp;
    int result;
    result = -1;

    if (townNum == 0) {
        return result;
    }
    if (pgType > 2) {
        return result;
    }

    gp = SaveOf()->GetGrowth(townNum);

    switch (townNum) {
    case 1:
        if (gp->type[pgType]) {
            switch (pgType) {
            case 0:
                result = 0x91;
                break;
            case 1:
                result = 0x92;
                break;
            case 2:
                result = 0x93;
                break;
            }
        }
        else {
            return result;
        }
        break;
    case 2:
        if (gp->type[pgType]) {
            switch (pgType) {
            case 0:
                result = 0x91;
                break;
            case 1:
                result = 0x94;
                break;
            case 2:
                result = 0x95;
                break;
            }
        }
        else {
            return result;
        }
        break;
    case 3:
        if (gp->type[pgType]) {
            switch (pgType) {
            case 0:
                result = 0x91;
                break;
            case 1:
                result = 0x96;
                break;
            case 2:
                result = 0x97;
                break;
            }
        }
        else {
            return result;
        }
        break;
    case 4:
        if (gp->type[pgType]) {
            switch (pgType) {
            case 0:
                result = 0x91;
                break;
            case 1:
                result = 0x98;
                break;
            case 2:
                result = 0x99;
                break;
            }
        }
        else {
            return result;
        }
        break;
    }

    return result - 0x91;
}

void ccPGuso::testDisp()
{
}

// Unused
static char* foodNameTbl[16];
