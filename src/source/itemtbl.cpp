#include <iterator>
#include "source/itemtbl.h"
#include "source/common.h"

#include "source/itemtbl_text.inc"

imoq::Span<ccItemParam> ccGetItemTable(int category)
{
    switch (category) {
    case 10:
        return { itemTblR, std::size(itemTblR) };
    case 11:
        return { itemTblD, std::size(itemTblD) };
    case 12:
        return { itemTblU, std::size(itemTblU) };
    case 13:
        return { itemTblX, std::size(itemTblX) };
    case 14:
        return { itemTblT, std::size(itemTblT) };
    case 15:
        return { itemTblE, std::size(itemTblE) };
    default:
        return {};
    }
}

int ccGetItemCount(int category)
{
    return static_cast<int>(ccGetItemTable(category).size());
}
