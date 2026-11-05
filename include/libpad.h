// Sony's controller library (libpad), only what the game calls.
#ifndef LIBPAD_H
#define LIBPAD_H

#ifdef __cplusplus
extern "C" {
#endif

int scePadInit(int mode);
int scePadEnd(void);
int scePadPortOpen(int port, int slot, void* addr);
int scePadPortClose(int port, int slot);
int scePadRead(int port, int slot, unsigned char* rdata);
int scePadGetState(int port, int slot);
int scePadGetReqState(int port, int slot);
int scePadInfoMode(int port, int slot, int term, int offs);
int scePadSetMainMode(int port, int slot, int offs, int lock);
int scePadInfoAct(int port, int slot, int actno, int term);
int scePadSetActAlign(int port, int slot, const unsigned char* data);
int scePadSetActDirect(int port, int slot, const unsigned char* data);
int scePadInfoPressMode(int port, int slot);
int scePadEnterPressMode(int port, int slot);
void scePadSetWarningLevel(int level);

#ifdef __cplusplus
}
#endif

#endif
