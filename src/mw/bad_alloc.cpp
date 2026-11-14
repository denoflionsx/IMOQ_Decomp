#include "msl_exception.h"

namespace std {
class bad_alloc : public exception {
public:
    bad_alloc()
    {
    }
    virtual ~bad_alloc()
    {
    }
    virtual const char* what() const
    {
        return "bad_alloc";
    }
};
}

// FAKEMATCH: stands in for the code of a runtime unit that the link dropped; it leaves std::exception's shared members
static void DroppedBadAlloc()
{
    std::bad_alloc e;
}
