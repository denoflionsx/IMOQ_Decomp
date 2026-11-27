#include <iterator>
#include "source/skilltbl.h"

#include "source/skilltbl_text.inc"

int ccGetSkillCount()
{
    return static_cast<int>(std::size(skillTbl));
}
