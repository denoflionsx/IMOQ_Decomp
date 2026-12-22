#ifndef CONDITION_ICON_H
#define CONDITION_ICON_H

#include "source/common.h"

enum { CONDITION_ICON_COUNT = 21, ABILITY_UP_ICON_OFFSET = 16 };
inline constexpr float CONDITION_NORMAL_SPEED = 1.0f;

static inline int IconNo(int i, const ccCondition* const& con, const ccBattleAbility* bta, const ccAttribute* atr)
{
    int n0 = -1;

    switch (i) {
#include "source/condition_icon.inc"
    }
    return n0;
}

#endif
