#include <iterator>
#include "source/bbsmsg.h"

#include "source/bbsmsg_text.inc"

extern int ccGetBbsThreadCountP();

int ccGetBbsThreadCount(bool parody)
{
    return parody ? ccGetBbsThreadCountP() : static_cast<int>(std::size(bbsThreadTbl));
}
