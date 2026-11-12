#include "libcdvd.h"
#include "sifrpc.h"
#include "eekernel.h"

typedef struct {
    /* 0x00 */ unsigned int lbn;
    /* 0x04 */ unsigned int sectors;
    /* 0x08 */ void* buf;
    /* 0x0C */ unsigned int command;
    /* 0x10 */ sceCdRMode mode;
} CdStreamRequest; /* size 0x14 */

extern int stm_status;
extern sceCdRMode dum_mode;
extern int SCE_CD_debug;
extern unsigned char _sceCd_ncmdsdata[0x1000];
extern int _sceCd_ncmdrdata[];
extern sceSifClientData _sceCd_cd_ncmd;
extern int _sceCd_ncmd_semid;

int _sceCd_ncmd_prechk(int command);
void scePrintf(const char* format, ...);
void sceSifWriteBackDCache(void* ptr, int size);
void sceCdDelayThread(unsigned short delay);
int sceCdStream(unsigned int lbn, unsigned int sectors, void* buf, unsigned int command, sceCdRMode* mode);

int sceCdStInit(unsigned int bufmax, unsigned int bankmax, unsigned int iop_bufaddr)
{
    stm_status = 0;
    return sceCdStream(bufmax, bankmax, (void*)iop_bufaddr, 5, &dum_mode);
}

int sceCdStStart(unsigned int lbn, sceCdRMode* mode)
{
    stm_status = 1;
    return sceCdStream(lbn, 0, 0, 1, mode);
}

int sceCdStSeekF(unsigned int lbn)
{
    return sceCdStream(lbn, 0, 0, 9, &dum_mode);
}

int sceCdStSeek(unsigned int lbn)
{
    return sceCdStream(lbn, 0, 0, 4, &dum_mode);
}

int sceCdStStop(void)
{
    stm_status = 0;
    return sceCdStream(0, 0, 0, 3, &dum_mode);
}

int sceCdStRead(unsigned int sectors, unsigned int* buf, unsigned int mode, unsigned int* err)
{
    int done;
    int read_size;
    // FAKEMATCH: keep error in s0 and saved_error in s7 until their original lifetimes are recovered.
    register unsigned int error __asm__("$16");
    int status;
    register unsigned int saved_error __asm__("$23");

    if (SCE_CD_debug > 0) {
        scePrintf("sceCdStRead call read size= %d mode= %d\n", sectors, mode);
    }
    // An inactive stream leaves the caller's error word untouched.
    if (!stm_status) {
        return 0;
    }
    saved_error = 0;
    done = 0;
    sceSifWriteBackDCache(buf, sectors << 11);
    if (mode) {
        // Blocking reads issue one request even when sectors is zero.
        do {
            status = sceCdStream(0, sectors - done, (unsigned char*)buf + (done << 11), 2, &dum_mode);
            read_size = status & 0xFFFF;
            error = (unsigned int)status >> 16;
            done += read_size;
            if (error) {
                saved_error = error;
                if (SCE_CD_debug > 0) {
                    scePrintf("sceCdStRead BLK Read cur_size= %d read_size= %d req_size= %d err 0x%x\n", done, read_size, sectors, error);
                }
            }
            else if (!read_size) {
                sceCdDelayThread(8);
            }
        } while (done != sectors && (!error || read_size));
        if (SCE_CD_debug > 0) {
            scePrintf("sceCdStRead BLK Read Ended\n");
        }
        *err = saved_error;
    }
    else {
        status = sceCdStream(0, sectors, buf, 2, &dum_mode);
        done = status & 0xFFFF;
        error = (unsigned int)status >> 16;
        *err = error;
    }
    return done;
}

int sceCdStPause(void)
{
    stm_status = 0;
    if (SCE_CD_debug > 0) {
        scePrintf("sceCdStPause call\n");
    }
    return sceCdStream(0, 0, 0, 7, &dum_mode);
}

int sceCdStResume(void)
{
    stm_status = 1;
    if (SCE_CD_debug > 0) {
        scePrintf("sceCdStResume call\n");
    }
    return sceCdStream(0, 0, 0, 8, &dum_mode);
}

int sceCdStStat(void)
{
    if (SCE_CD_debug > 0) {
        scePrintf("sceCdStStat call\n");
    }
    return sceCdStream(0, 0, 0, 6, &dum_mode);
}

int sceCdStream(unsigned int lbn, unsigned int sectors, void* buf, unsigned int command, sceCdRMode* mode)
{
    CdStreamRequest* request = (CdStreamRequest*)_sceCd_ncmdsdata;
    int result;

    if (!_sceCd_ncmd_prechk(15)) {
        return 0;
    }
    if (SCE_CD_debug > 0) {
        scePrintf("call cdreadstm call\n");
    }
    request->lbn = lbn;
    request->sectors = sectors;
    request->buf = buf;
    request->command = command;
    if (mode) {
        request->mode.trycount = mode->trycount;
        request->mode.spindlctrl = mode->spindlctrl;
        request->mode.datapattern = mode->datapattern;
    }
    if (SCE_CD_debug > 0) {
        scePrintf("call cdreadstm cmd\n");
    }
    sceSifWriteBackDCache(request, sizeof(*request));
    if (sceSifCallRpc(&_sceCd_cd_ncmd, 9, 0, request, sizeof(*request), _sceCd_ncmdrdata, 4, 0, 0) < 0) {
        SignalSema(_sceCd_ncmd_semid);
        return 0;
    }
    if (SCE_CD_debug > 0) {
        scePrintf("cdread end\n");
    }
    // Read the IOP reply through the uncached alias before releasing the command lock.
    result = *(int*)((unsigned int)_sceCd_ncmdrdata | 0x20000000);
    SignalSema(_sceCd_ncmd_semid);
    return result;
}
