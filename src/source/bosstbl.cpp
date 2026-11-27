#include <iterator>
#include "source/bosstbl.h"

#include "source/bosstbl_text.inc"

int ccGetBossCount()
{
    return static_cast<int>(std::size(bossTbl));
}
