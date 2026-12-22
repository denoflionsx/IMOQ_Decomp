#line 2 "include/source/condition_icon.h"
#ifndef CONDITION_ICON_H
#define CONDITION_ICON_H

#include "source/common.h"

enum { CONDITION_ICON_COUNT = 21 };

// MWCC emits different code for the inline call and the expanded switch.
static inline int IconNo(int i, const ccCondition* const& con, const ccBattleAbility* bta, const ccAttribute* atr)
{
    int n0 = -1;

    switch (i) {
#include "source/condition_icon.inc"
    }
    return n0;
}

#endif
