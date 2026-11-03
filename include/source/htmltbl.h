// News pages (source/htmltbl.cpp). Layouts from the game's DWARF info
// (docs/dwarf/source/htmltbl.h).
#ifndef HTMLTBL_H
#define HTMLTBL_H

class ccFileList {  // size 0x8
public:
    /* 0x0 */ int category;   // -1 ends a list
    /* 0x4 */ char* name;
};

class HtmlData {  // size 0x1c
public:
    /* 0x00 */ int No;
    /* 0x04 */ int flg;
    /* 0x08 */ char* title;
    /* 0x0C */ char* ccsName;
    /* 0x10 */ char* chunk;
    /* 0x14 */ ccFileList* html;
    /* 0x18 */ int hight;
};

extern HtmlData HtmlTbl[70];

#endif
