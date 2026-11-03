// CCS streams (system/libccs.cpp). Signatures from the game's DWARF info
// (docs/dwarf/system/libccs.h).
#ifndef LIBCCS_H
#define LIBCCS_H

// size 0x190. Its members (33 classes deep) aren't declared yet: use it
// through pointers only.
class ccStream {
public:
    static ccStream* GetCCSAdrs(const char* name);
};

#endif
