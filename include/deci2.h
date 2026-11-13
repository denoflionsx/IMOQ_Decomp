#line 2 "include/deci2.h"
/*
 * PS2DEV Open Source Project.
 * Licenced under Academic Free License version 2.0.
 * See licenses/AFL-2.0.txt.
 */
#ifndef DECI2_H
#define DECI2_H

#ifdef __cplusplus
extern "C" {
#endif
int sceDeci2Open(unsigned short protocol, void* opt, void (*handler)(int event, int param, void* opt));
int sceDeci2Close(int s);
int sceDeci2ReqSend(int s, char dest);
void sceDeci2Poll(int s);
int sceDeci2ExRecv(int s, void* buf, unsigned short len);
int sceDeci2ExSend(int s, void* buf, unsigned short len);
int sceDeci2ExReqSend(int s, char dest);
int sceDeci2ExLock(int s);
int sceDeci2ExUnLock(int s);
int kputs(char* s);
#ifdef __cplusplus
}
#endif

#endif
