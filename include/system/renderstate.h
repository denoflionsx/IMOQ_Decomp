#ifndef RENDERSTATE_H
#define RENDERSTATE_H

// Render-state switches. Retail stores this enum in one byte.
#pragma enumsalwaysint off
enum CC_RENDER_STATE_TYPE {
    S_ZENABLE,
    S_ZWRITEENABLE,
};
#pragma enumsalwaysint reset

#endif
