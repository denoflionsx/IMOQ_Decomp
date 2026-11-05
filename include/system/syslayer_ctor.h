// Inline constructors for layers, kept apart from syslayer.h: inline bodies in
// a widely included header change other files' float constant order (a
// compiler quirk; see the compiler decomp's round-2 answers).
#ifndef SYSLAYER_CTOR_H
#define SYSLAYER_CTOR_H

#include "system/syslayer.h"

inline ccDLSort::ccDLSort()
{
    root = 0;
}

// The system layers are built empty and set up later with Init.
inline ccLayer::ccLayer()
{
}

// The game constructs layers with new and then Init.
inline ccLayer::ccLayer(short pri, ccView* v)
{
    Init(pri, v);
}

#endif
