#line 2 "include/source/loaddisp_text.inc"
// Loading screen: each town's title, name, and server letter, and the server letters.
// tools/assets/assets.py regenerates this file.

// Three names for each of the five towns
static char* townNameTbl[15] = {
    "Aqua Capital", "Mac Anu", "\x83\xA2",
    "Highland City", "Dun Loireag", "\x83\xA6",
    "Cultural City", "Carmina Gadelica", "\x83\xA9",
    "Aerial City", "Fort Ouph", "\x83\xB0",
    "Relic City", "Lia Fail", "\x83\xB6",
};

static char* serverNameTbl[5] = {
    "\x83\xA2",
    "\x83\xA6",
    "\x83\xA9",
    "\x83\xB0",
    "\x83\xB6",
};
