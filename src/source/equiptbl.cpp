#include <iterator>
#include "source/equiptbl.h"
#include "source/common.h"

#include "source/equiptbl_text.inc"

imoq::Span<ccEquipmentParam> ccGetEquipTable(int category)
{
    switch (category) {
    case 0:
        return { equipmentWeapon1Tbl, std::size(equipmentWeapon1Tbl) };
    case 1:
        return { equipmentWeapon2Tbl, std::size(equipmentWeapon2Tbl) };
    case 2:
        return { equipmentWeapon3Tbl, std::size(equipmentWeapon3Tbl) };
    case 3:
        return { equipmentWeapon4Tbl, std::size(equipmentWeapon4Tbl) };
    case 4:
        return { equipmentWeapon5Tbl, std::size(equipmentWeapon5Tbl) };
    case 5:
        return { equipmentWeapon6Tbl, std::size(equipmentWeapon6Tbl) };
    case 6:
        return { equipmentHeadTbl, std::size(equipmentHeadTbl) };
    case 7:
        return { equipmentBodyTbl, std::size(equipmentBodyTbl) };
    case 8:
        return { equipmentArmTbl, std::size(equipmentArmTbl) };
    case 9:
        return { equipmentLegTbl, std::size(equipmentLegTbl) };
    default:
        return {};
    }
}

int ccGetEquipCount(int category)
{
    return static_cast<int>(ccGetEquipTable(category).size());
}
