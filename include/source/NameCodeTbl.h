#ifndef NAMECODETBL_H
#define NAMECODETBL_H

// Five keys, two color tags and a terminator.
typedef char NameBlock[15];
typedef char NameBlockL[38];

extern NameBlock HiraBlock[];
extern NameBlock KanaBlock[];
extern NameBlock KigouBlock[];
extern NameBlock KanjiBlock[];
extern NameBlockL KanjiCodeBlock[];
extern NameBlock KanjiList[];
extern NameBlock EigoBlock[];

#endif
