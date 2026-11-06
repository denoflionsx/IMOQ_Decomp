#ifndef LIBSDR_H
#define LIBSDR_H

#ifdef __cplusplus
extern "C" {
#endif
int sceSdRemote(int arg, int func, ...);
int sceSdRemoteInit(void);
#ifdef __cplusplus
}
#endif

#endif
