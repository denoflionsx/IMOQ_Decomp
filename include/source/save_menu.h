#line 2 "include/source/save_menu.h"
#ifndef SOURCE_SAVE_MENU_H
#define SOURCE_SAVE_MENU_H

#include "source/mother.h"
#include "source/sndlib.h"
#include "system/system.h"

static inline int PadConnected(ccPad* pad)
{
    int ret = pad->status == 0 ? 0 : 1;
    return ret;
}

// Play the confirmation once per result.
static inline void ConfirmSave(int result, short previous, short& wait_count)
{
    if (result != previous) {
#ifdef VERSION_JP
        ccSeOn(0x49);
#else
        ccSeOn(0x4A);
#endif
        wait_count = 10;
#if defined(VERSION_KR) || defined(VERSION_PAL)
        if (!game->pauseFlag && !PadConnected(&ccSys->pad[0])) {
            wait_count = 0;
        }
#endif
    }
}

#endif
