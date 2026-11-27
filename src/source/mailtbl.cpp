#include "source/mailtbl.h"

#include <iterator>

#include "source/mailtbl_text.inc"

int ccGetMailCount(bool parody)
{
    return parody ? ccGetParodyMailCount() : static_cast<int>(std::size(MailTbl));
}
