#line 2 "include/source/enemy_cleanup.h"
#ifndef ENEMY_CLEANUP_H
#define ENEMY_CLEANUP_H

#include "source/enemy.h"

// The helper name and this shared header placement are inferred.
template <class T>
static inline void ccDeleteEnemyResource(T* p)
{
    if (p) {
        delete p;
    }
}

#endif
