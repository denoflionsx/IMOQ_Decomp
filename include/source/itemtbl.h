#ifndef ITEMTBL_H
#define ITEMTBL_H

#include "source/registry.h"

class ccItemParam;

extern ccItemParam itemTblR[];
extern ccItemParam itemTblD[];
extern ccItemParam itemTblU[];
extern ccItemParam itemTblX[];
extern ccItemParam itemTblT[];
extern ccItemParam itemTblE[];

imoq::Span<ccItemParam> ccGetItemTable(int category);
int ccGetItemCount(int category);

#endif
