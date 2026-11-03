// Sound system (source/sndSYS.cpp): commands to the IOP sound driver.
// Signatures from the game's DWARF info (docs/dwarf/source/sndSYS.h).
#ifndef SNDSYS_H
#define SNDSYS_H

extern unsigned char rpc3called;

int sewordCmd(int command, int data);
int sewordCmd2(int command, void* dataAdrs, int dataSize);
int sewordCmd2a(int command, int data);

#endif
