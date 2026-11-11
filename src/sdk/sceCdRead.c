#include "libcdvd.h"
#include "sifrpc.h"
#include "eekernel.h"

// These reads are ordered with the shared callback state.
#define CD_SHARED(value) (*(volatile int*)&(value))

typedef struct {
    /* 0x00 */ unsigned int lbn;
    /* 0x04 */ unsigned int sectors;
    /* 0x08 */ void* buf;
    /* 0x0C */ sceCdRMode mode;
    /* 0x10 */ void* intr_data;
    /* 0x14 */ unsigned int* cur_pos;
} CdReadRequest; /* size 0x18 */

extern unsigned char _sceCd_ncmdsdata[0x1000];
extern unsigned char _sceCd_rd_intr_data[0x90];
extern unsigned int _sceCd_Read_cur_pos;
extern int _sceCd_ee_read_mode;
extern int SCE_CD_debug;
extern volatile int sceCdCbfunc_num;
extern volatile int _sceCd_c_cb_sem;
extern int _sceCd_ncmd_semid;
extern sceSifClientData _sceCd_cd_ncmd;

int sceCdNcmdDiskReady(void);
int _sceCd_ncmd_prechk(int command);
void _sceCd_cd_read_intr(void* data);
void sceSifWriteBackDCache(void* ptr, int size);
void scePrintf(const char* fmt, ...);

int sceCdRead(unsigned int lbn, unsigned int sectors, void* buf, sceCdRMode* mode)
{
    CdReadRequest* request = (CdReadRequest*)_sceCd_ncmdsdata;
    int size;

    if (!(CD_SHARED(_sceCd_ee_read_mode) & 1)) {
        if (sceCdNcmdDiskReady() == 6) {
            return 0;
        }
    }
    if (!_sceCd_ncmd_prechk(4)) {
        return 0;
    }
    request->lbn = lbn;
    request->sectors = sectors;
    request->buf = buf;
    request->mode.trycount = mode->trycount;
    request->mode.spindlctrl = mode->spindlctrl;
    request->mode.datapattern = mode->datapattern;
    request->intr_data = _sceCd_rd_intr_data;
    request->cur_pos = &_sceCd_Read_cur_pos;
    switch (mode->datapattern) {
    case 1:
        size = sectors * 2328;
        break;
    case 2:
        size = sectors * 2340;
        break;
    case 0:
    default:
        size = sectors * 2048;
        break;
    }
    _sceCd_Read_cur_pos = 0;
    if (!(CD_SHARED(_sceCd_ee_read_mode) & 2)) {
        sceSifWriteBackDCache(buf, size);
    }
    sceSifWriteBackDCache(_sceCd_rd_intr_data, 0x90);
    sceSifWriteBackDCache(request, 0x18);
    sceSifWriteBackDCache(&_sceCd_Read_cur_pos, 4);
    if (SCE_CD_debug > 0) {
        scePrintf("call cdread cmd\n");
    }
    sceCdCbfunc_num = 1;
    _sceCd_c_cb_sem = 1;
    if (sceSifCallRpc(&_sceCd_cd_ncmd, 1, 1, request, 0x18, 0, 0, _sceCd_cd_read_intr, _sceCd_rd_intr_data) < 0) {
        sceCdCbfunc_num = 0;
        _sceCd_c_cb_sem = 0;
        SignalSema(CD_SHARED(_sceCd_ncmd_semid));
        return 0;
    }
    if (SCE_CD_debug > 0) {
        scePrintf("cdread end\n");
    }
    return 1;
}
