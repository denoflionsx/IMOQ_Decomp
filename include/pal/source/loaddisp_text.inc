#line 2 "include/source/loaddisp_text.inc"
// Loading screen town titles, names and server letters

// Three names for each town; Mutation adds a sixth entry that repeats Lia Fail
static char* townNameTbl[18] = {
    LOCALIZED("Aqua Capital", "Capitale Aqua", "Aqua Capital", "Capitale sull'acqua", "Capital de Aqua"), "Mac Anu", "\x83\xA2",
    LOCALIZED("Highland City", "Highland City", "Highland City", "Città sulle alture", "Ciudad de las Tierras Altas"), "Dun Loireag", "\x83\xA6",
    LOCALIZED("Cultural City", "Cultural City", "Cultural City", "Città culturale", "Ciudad cultural"), LOCALIZED("Carmina Gadelica", "Carmina Gadelica", "Carmina Gadelica", "Carmina Gaelica", "Carmina Gadelica"), "\x83\xA9",
    LOCALIZED("Aerial City", "Aerial City", "Aerial City", "Città aerea", "Ciudad aerea"), "Fort Ouph", "\x83\xB0",
    LOCALIZED("Relic City", "Relic City", "Relic City", "Città di rovine", "Ciudad de las reliquias"), "Lia Fail", "\x83\xB6",
    LOCALIZED("Relic City", "Relic City", "Relic City", "Città di rovine", "Ciudad de las reliquias"), "Lia Fail", "\x83\xB6",
};

static char* serverNameTbl[6] = {
    "\x83\xA2",
    "\x83\xA6",
    "\x83\xA9",
    "\x83\xB0",
    "\x83\xB6",
    "\x83\xB6",
};
