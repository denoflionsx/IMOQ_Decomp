#include <iterator>
#include "source/bbsmsg.h"

#include "source/bbsmsgP_text.inc"

int ccGetBbsThreadCountP()
{
    return static_cast<int>(std::size(bbsThreadTblP));
}
