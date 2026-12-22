#line 2 "D:\\usr\\RpgUS\\prog\\source\\charitem.h"
#ifndef CHARITEM_H
#define CHARITEM_H

#include "source/ccSaveData.h"

extern ccItemList playerDefaultItemList[24];
extern ccItemList playerDefaultImportantItemList[24];
#if defined(VERSION_KR) || defined(VERSION_PAL)
extern ccItemList spcDefaultItemList[21][10];
#else
extern ccItemList spcDefaultItemList[18][10];
#endif

#endif
