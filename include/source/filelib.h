// File lists for the loader (source/filelib.cpp). Layout and signatures from
// the game's DWARF info (docs/dwarf/source/filelib.h).
#ifndef FILELIB_H
#define FILELIB_H

class ccFileList {  // size 0x8
public:
    /* 0x0 */ int category;   // -1 ends a list
    /* 0x4 */ char* name;
};

void ccAddFileList(ccFileList* fl);
void ccAddFileListOne(ccFileList* fl);
void ccLoadFLAdd(ccFileList* fl);
void ccLoadFLAddOne(ccFileList* fl);
int ccFileListDeleteOne(ccFileList* fl);
void ccInitFileList();
void ccAddFileListName(int c, char* n);
void ccFileExistCheck(int loadtype);
void ccLoadResourceFL();

#endif
