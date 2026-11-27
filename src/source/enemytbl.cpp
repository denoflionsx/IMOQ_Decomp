#include <iterator>
#include "source/enemy_entry.h"
#include "source/enetable.h"

#include "source/enemytbl_text.inc"

int ccGetEnemyCount()
{
    return static_cast<int>(std::size(enemyTbl));
}

int ccGetEnemyRaceCount()
{
    return static_cast<int>(std::size(ccEntryRaceTbl));
}
