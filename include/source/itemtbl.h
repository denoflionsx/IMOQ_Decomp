#line 2 "D:\\usr\\RpgUS\\prog\\source\\itemtbl.h"
#ifndef ITEMTBL_H
#define ITEMTBL_H

class ccItemParam;

#ifdef VERSION_JP
enum ItemCategoryLimit {
    RecoveryItemCount = 23,
    SpellItemCount = 72,
    UpgradeItemCount = 30,
    ToolItemCount = 3,
    TreasureItemCount = 22,
    EventItemCount = 287,
};
#else
enum ItemCategoryLimit {
    RecoveryItemCount = 24,
    SpellItemCount = 72,
    UpgradeItemCount = 34,
    ToolItemCount = 3,
    TreasureItemCount = 22,
    EventItemCount = 291,
};
#endif

extern ccItemParam itemTblR[];
extern ccItemParam itemTblD[];
extern ccItemParam itemTblU[];
extern ccItemParam itemTblX[];
extern ccItemParam itemTblT[];
extern ccItemParam itemTblE[];

#endif
