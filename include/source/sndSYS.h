// Sound system (source/sndSYS.cpp): commands to the IOP sound driver.
// Signatures from the game's DWARF info (docs/dwarf/source/sndSYS.h).
#ifndef SNDSYS_H
#define SNDSYS_H

extern unsigned char rpc3called;
extern unsigned char rpc4called;

int sewordCmd(int command, int data);
int sewordCmd2(int command, void* dataAdrs, int dataSize);
int sewordCmd2a(int command, int data);
void ccLoad_SndModules();
void ccSoundMain(void* data);
int ccSndCmd(int command, int data);
int ccSndCmd3(int command, int data);
void ccSndInit();
int ccSndCommSeLoad();
int ccSndSQLoad(int param);
void ccSndSysWait();
void ccSndGetStatus();

#endif
