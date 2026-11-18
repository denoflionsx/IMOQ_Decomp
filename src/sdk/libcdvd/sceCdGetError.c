#include "types.h"
#include "eekernel.h"
#include "libcdvd.h"
#include "sifrpc.h"

extern int _sceCd_scmdrdata[];
extern sceSifClientData _sceCd_cd_scmd;
extern volatile int _sceCd_scmd_semid;
extern int _sceCd_scmd_prechk(int command);

int sceCdGetError(void)
{
    int result;

    if (!_sceCd_scmd_prechk(3)) {
        return -1;
    }

    if (sceSifCallRpc(&_sceCd_cd_scmd, 4, 0, 0, 0, _sceCd_scmdrdata, 4, 0, 0) < 0) {
        SignalSema(_sceCd_scmd_semid);
        return -1;
    }

    result = *(int*)((upointer)_sceCd_scmdrdata | 0x20000000);
    SignalSema(_sceCd_scmd_semid);
    return result;
}
