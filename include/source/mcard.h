#ifndef MCARD_H
#define MCARD_H

#include "libmc.h"

class MC_INFO {
public:
    /* 0x00 */ int slot;
    /* 0x04 */ int type;
    /* 0x08 */ int free;
    /* 0x0C */ int format;
    /* 0x10 */ int result;
}; /* size 0x14 */
static_assert(sizeof(MC_INFO) == 0x14);

class ccMcard {
public:
    static constexpr int kDataReadOk = -0x309; // DataRead result on success (5: card error, -1: bad slot)
    /* 0x000 */ char dirName[64];
    /* 0x040 */ sceMcIconSys icon;
    /* 0x404 */ MC_INFO port[2];

    ccMcard();
    int getInfo(int portNum, int slot);
    int Format(int portNum, int slot);
    int MakeDir(int portNum, int slot);
    int DataWrite(int portNum, int slot, int fileNum, void* buf, int size);
    int SaveSys(int portNum, int slot, void* buf, int size);
    int DataRead(int portNum, int slot, int fileNum, void* buf, int size, int vol);
    int ReadSys(int portNum, int slot, void* buf, int size, int vol);
    int CheckPort(int portNum, int slot);
    // Optional per-slot extension file next to dhdataNN (dhextNN). Read returns the bytes read,
    // or -1 when the file is missing or unreadable; Write returns 0 on success.
    // Save extension files of a slot: copies 0 and 1, and the commit record (kExtCommit). ExtRead
    // returns the byte count, kExtMissing when the file does not exist, or kExtError; ExtWrite and
    // ExtDelete return 0 on success.
    static constexpr int kExtMissing = -2;
    static constexpr int kExtError = -1;
    static constexpr int kExtCommit = 2;
    int ExtDelete(int portNum, int fileNum, int copy);
    int ExtRead(int portNum, int fileNum, int copy, void* buf, int size);
    int ExtWrite(int portNum, int fileNum, int copy, const void* buf, int size);
    void errorCheck(int, int);
}; /* size 0x42c */
static_assert(sizeof(ccMcard) == 0x42c);

extern ccMcard* ccMc;

void ccMcardInit();

#endif
