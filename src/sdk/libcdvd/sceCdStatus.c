#include "libcdvd.h"
#include "sifrpc.h"
#include "eekernel.h"

extern int _sceCd_scmdrdata[];
extern sceSifClientData _sceCd_cd_scmd;
extern int _sceCd_scmd_semid;
extern int _sceCd_scmd_prechk(int command);
extern int SCE_CD_debug;
extern int scePrintf(const char* fmt, ...);

int sceCdStatus(void)
{
    int result;

    if (!_sceCd_scmd_prechk(2)) {
        return -1;
    }

    if (sceSifCallRpc(&_sceCd_cd_scmd, 12, 0, 0, 0, _sceCd_scmdrdata, 4, 0, 0) < 0) {
        SignalSema(_sceCd_scmd_semid);
        return -1;
    }

    result = *(int*)((unsigned int)_sceCd_scmdrdata | 0x20000000);
    SignalSema(_sceCd_scmd_semid);
    if (SCE_CD_debug >= 2) {
        scePrintf("status called\n");
    }

    return result;
}
