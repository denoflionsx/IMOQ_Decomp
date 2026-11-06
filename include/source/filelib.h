#ifndef FILELIB_H
#define FILELIB_H

class ccFileList {
public:
    /* 0x0 */ int category; // -1 ends a list
    /* 0x4 */ char* name;
}; /* size 0x8 */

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
