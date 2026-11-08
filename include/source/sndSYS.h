#ifndef SNDSYS_H
#define SNDSYS_H

// A sound bank load: the bank's offset in DATA/SNDDATA.BIN and the sizes of its header, three sequence slots, and
// body. An empty slot is 0 and takes no space.
class SQ_LOAD {
public:
    /* 0x00 */ int ofs;
    /* 0x04 */ int hdSize;
    /* 0x08 */ int sqSize1;
    /* 0x0C */ int sqSize2;
    /* 0x10 */ int sqSize3;
    /* 0x14 */ int bdSize;
}; /* size 0x18 */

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
