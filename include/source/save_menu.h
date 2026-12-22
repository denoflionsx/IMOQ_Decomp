#line 2 "include/source/save_menu.h"
#ifndef SOURCE_SAVE_MENU_H
#define SOURCE_SAVE_MENU_H

#include "source/mother.h"
#include "source/sndlib.h"
#include "system/system.h"

// PAL also checks for a pressure-sensitive DualShock 2.
static inline int PadConnected(ccPad* pad)
{
#ifdef VERSION_PAL
    if (pad->status == 0) {
        return 0;
    }
    if (pad->id == 7 && pad->press == 1) {
        return 1;
    }
    return 0;
#else
    int ret = pad->status == 0 ? 0 : 1;
    return ret;
#endif
}

// Play the confirmation once per result.
static inline void ConfirmSave(int result, short previous, short& wait_count)
{
    if (result != previous) {
        ccSeOn(0x4A);
        wait_count = 10;
#ifndef VERSION_JP
        if (!game->pauseFlag && !PadConnected(&ccSys->pad[0])) {
            wait_count = 0;
        }
#endif
    }
}

#endif
