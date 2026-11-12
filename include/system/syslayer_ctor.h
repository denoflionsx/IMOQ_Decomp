// Separate from syslayer.h to keep MWCC literal order
#ifndef SYSLAYER_CTOR_H
#define SYSLAYER_CTOR_H

#include "system/syslayer.h"

inline ccDLSort::ccDLSort()
{
    root = 0;
}

inline ccLayer::ccLayer()
{
}

inline ccLayer::ccLayer(short pri, ccView* v)
{
    Init(pri, v);
}

#endif
