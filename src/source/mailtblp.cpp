#include "source/mailtbl.h"

#include <iterator>

#include "source/mailtblp_text.inc"

int ccGetParodyMailCount()
{
    return static_cast<int>(std::size(MailTblp));
}
