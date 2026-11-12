#include "stdlib.h"
#include "newlib_reent.h"

void srand(unsigned int seed)
{
    _impure_ptr->_new._reent._rand_next = seed;
}

int rand(void)
{
    _impure_ptr->_new._reent._rand_next = _impure_ptr->_new._reent._rand_next * 6364136223846793005ULL + 1;
    return (int)((_impure_ptr->_new._reent._rand_next >> 32) & RAND_MAX);
}
