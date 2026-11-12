#include "libgraph_c.h"

int sceGsSwapDBuff(sceGsDBuff* db, int id)
{
    int ret;

    id &= 1;
    sceGsPutDispEnv(&db->disp[id]);
    if (id) {
        ret = sceGsPutDrawEnv(&db->giftag1);
    }
    else {
        ret = sceGsPutDrawEnv(&db->giftag0);
    }

    return ret;
}
