#line 2 "D:\\usr\\RpgUS\\prog\\source\\itemlist.h"
#ifndef ITEMLIST_H
#define ITEMLIST_H

#ifdef VERSION_JP
extern int* areaItemList[];
#else
extern int* ItemBoxList[];
#endif
extern int* idolItemList[];
#ifndef VERSION_JP
extern int* idolSubItemList[];
#endif

#endif
