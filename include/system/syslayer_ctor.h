// Kept separate because inline bodies in syslayer.h change MWCC literal ordering.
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
