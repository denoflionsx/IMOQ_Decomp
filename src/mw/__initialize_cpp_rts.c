#include "mwUtils_PS2.h"

void __initialize_cpp_rts(void (**si_start)(void), void (**si_end)(void), ExceptionTableIndex* et_start, ExceptionTableIndex* et_end)
{
    void (**current)(void) = si_start;

    while (current < si_end) {
        (*current)();
        current++;
    }
}
