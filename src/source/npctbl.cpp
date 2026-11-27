#include <iterator>
#include "source/npcmsg.h"
#include "source/enetable.h"

#include "source/npctbl_text.inc"

int ccGetNpcCount()
{
    return static_cast<int>(std::size(npcTbl));
}
