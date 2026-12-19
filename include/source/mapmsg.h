#line 2 "D:\\usr\\RpgUS\\prog\\source\\mapmsg.h"
#ifndef MAPMSG_H
#define MAPMSG_H

static char* mapmsg[2] = {
    LOCALIZED("Overall Map", "Carte globale", "Gesamtkarte", "Mappa globale", "Mapa general"),
    LOCALIZED("Default Map", "Carte défaut", "Standardkarte", "Mappa predefinita", "Mapa normal"),
};

#define FLOOR LOCALIZED("B ", "S ", "B ", "S", "S ")
static char* levelstr[15] = {
    FLOOR "1", FLOOR "2", FLOOR "3", FLOOR "4", FLOOR "5", FLOOR "6", FLOOR "7", FLOOR "8", FLOOR "9", FLOOR "10", FLOOR "11", FLOOR "12", FLOOR "13", FLOOR "14", FLOOR "15",
};
#undef FLOOR

#endif
