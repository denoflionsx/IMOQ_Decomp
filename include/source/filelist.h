// A list of files to load, ended by category -1 (used by the desktop's
// tables: htmltbl.cpp, walltbl.cpp). Layout from the game's DWARF info.
// The original header name is not in the debug info.
#ifndef FILELIST_H
#define FILELIST_H

class ccFileList {  // size 0x8
public:
    /* 0x0 */ int category;   // -1 ends a list
    /* 0x4 */ char* name;
};

#endif
