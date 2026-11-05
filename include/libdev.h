/* Device resets from the PS2 SDK's libdev.h (only what the game uses). */
#ifndef LIBDEV_H
#define LIBDEV_H

#ifdef __cplusplus
extern "C" {
#endif
void sceDevVif0Reset(void);
void sceDevVu0Reset(void);
#ifdef __cplusplus
}
#endif

#endif
