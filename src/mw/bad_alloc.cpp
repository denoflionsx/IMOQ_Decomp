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

// FAKEMATCH: stands in for dropped runtime code
static void DroppedBadAlloc()
{
    std::bad_alloc e;
}
