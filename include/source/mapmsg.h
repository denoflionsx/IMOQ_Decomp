#line 2 "D:\\usr\\RpgUS\\prog\\source\\mapmsg.h"
#ifndef MAPMSG_H
#define MAPMSG_H

#ifdef VERSION_JP
// "Overall Map" and "Standard Map"
static char* mapmsg[2] = { "全体マップ", "標準マップ" };
#elif defined(VERSION_KR)
static char* mapmsg[2] = {
    "전체지도", "표준지도",
};
static char* levelstr[15] = {
    "~지하１층~", "~지하２층~", "~지하３층~", "~지하４층~",
    "~지하５층~", "~지하６층~", "~지하７층~", "~지하８층~",
    "~지하９층~", "~지하１０층~", "~지하１１층~", "~지하１２층~",
    "~지하１３층~", "~지하１４층~", "~지하１５층~",
};
#elif defined(VERSION_PAL)
static char* mapmsg[2] = {
    LOCALIZED("Overall Map", "Carte globale", "Gesamtkarte", "Mappa globale", "Mapa general"),
    LOCALIZED("Default Map", "Carte défaut", "Standardkarte", "Mappa predefinita", "Mapa normal"),
};

#define FLOOR LOCALIZED("B ", "S ", "B ", "S", "S ")
static char* levelstr[15] = {
    FLOOR "1", FLOOR "2", FLOOR "3", FLOOR "4", FLOOR "5", FLOOR "6", FLOOR "7", FLOOR "8", FLOOR "9", FLOOR "10", FLOOR "11", FLOOR "12", FLOOR "13", FLOOR "14", FLOOR "15",
};
#undef FLOOR
#else
static char* mapmsg[2] = { "Overall Map", "Default Map" };
static char* levelstr[15] = {
    "B 1", "B 2", "B 3", "B 4", "B 5", "B 6", "B 7", "B 8", "B 9", "B 10", "B 11", "B 12", "B 13", "B 14", "B 15",
};
#endif

#endif
