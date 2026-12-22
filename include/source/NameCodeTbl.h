#line 2 "D:\\usr\\RpgUS\\prog\\source\\NameCodeTbl.h"
// Five space-separated characters per grid row outside KR.
#ifndef NAMECODETBL_H
#define NAMECODETBL_H

typedef char NameBlock[14];
typedef char NameBlockL[38];

#ifdef VERSION_KR
extern NameBlock HangulBlock[];
#endif

extern NameBlock HiraBlock[];
extern NameBlock KanaBlock[];
extern NameBlock KigouBlock[];
extern NameBlock KanjiBlock[];
extern NameBlockL KanjiCodeBlock[];
extern NameBlock KanjiList[];
extern NameBlock EigoBlock[];
#ifdef VERSION_PAL
extern NameBlock LatinBlock[];
#endif

#endif
