#line 2 "D:\\usr\\RpgUS\\prog\\system\\cdvd.cpp"
#include "libcdvd.h"
#include "sifrpc.h"
#include "string.h"
#include "system/cdvd.h"
#include "system/thread.h"

static upointer iop_buf;
ccCdvd* ccCd;
// Unused
static int err;
static int cdsync;

#ifdef VERSION_KR
char* streamFileName[] = {
    "\\STREAM\\STRCMN.BIN;1", "\\STREAM\\STR1JP.BIN;1", "\\STREAM\\STR2USJP.BIN;1",
    "\\STREAM\\STR3US.BIN;1", "\\STREAM\\STR4US.BIN;1", "\\STREAM\\STRSUB.BIN;1",
    "\\STREAM\\STRKR.BIN;1",
};
#elif defined(VERSION_PAL)
char* streamFileName[] = {
    "\\STREAM\\STRCMN.BIN;1", "\\STREAM\\STR1US.BIN;1", "\\STREAM\\STR2USJP.BIN;1", "\\STREAM\\STR3US.BIN;1", "\\STREAM\\STR4USJP.BIN;1", "\\STREAM\\STRSUB.BIN;1", "\\STREAM\\STRPAL.BIN;1",
};
#endif

void ccCdInit()
{
    sceSifInitRpc(0);

    sceCdInit(SCECdINIT);

    sceCdMmode(SCECdDVD);
#ifdef VERSION_PAL
    while (!sceSifRebootIop("cdrom0:\\IOPRP255.IMG;1")) {
    }
#else
    while (!sceSifRebootIop("cdrom0:\\IOPRP243.IMG;1")) {
    }
#endif
    while (!sceSifSyncIop()) {
    }

    sceSifInitRpc(0);
    sceCdInit(SCECdINIT);

    sceCdMmode(SCECdDVD);

    sceFsReset();

    ccCd = new ccCdvd;

    ccCd->cdMode.trycount = 0;
#if defined(VERSION_KR) || defined(VERSION_PAL)
    ccCd->SetSpindle(SCECdSpinMax);
#else
    ccCd->SetSpindle(SCECdSpinNom);
#endif
    ccCd->cdMode.datapattern = SCECdSecS2048;
    while (!sceCdSearchFile(&ccCd->fpSound, "\\DATA\\SNDDATA.BIN;1")) {
    }
    while (!sceCdSearchFile(&ccCd->fpData, "\\DATA\\DATA.BIN;1")) {
    }

#ifdef VERSION_JP
    while (!sceCdSearchFile(&ccCd->fpStream[0], "\\STREAM\\STRCMN.BIN;1")) {
    }
    ccCd->fpStreamP[0] = ccCd->fpStream[0];

    while (!sceCdSearchFile(&ccCd->fpStream[1], "\\STREAM\\STR1.BIN;1")) {
    }

    while (!sceCdSearchFile(&ccCd->fpStream[2], "\\STREAM\\STR2.BIN;1")) {
    }

    while (!sceCdSearchFile(&ccCd->fpStream[5], "\\STREAM\\STRSUB.BIN;1")) {
    }
    ccCd->fpStreamP[5] = ccCd->fpStream[5];

    while (!sceCdSearchFile(&ccCd->fpStreamP[2], "\\STREAM\\STR2P.BIN;1")) {
    }
#elif defined(VERSION_US)
    while (!sceCdSearchFile(&ccCd->fpStream[0], "\\STREAM\\STRCMN.BIN;1")) {
    }

    while (!sceCdSearchFile(&ccCd->fpStreamP[0], "\\STREAM\\STRCMNE.BIN;1")) {
    }

    while (!sceCdSearchFile(&ccCd->fpStream[1], "\\STREAM\\STR1.BIN;1")) {
    }

    while (!sceCdSearchFile(&ccCd->fpStreamP[1], "\\STREAM\\STR1E.BIN;1")) {
    }

    while (!sceCdSearchFile(&ccCd->fpStream[2], "\\STREAM\\STR2.BIN;1")) {
    }

    while (!sceCdSearchFile(&ccCd->fpStream[5], "\\STREAM\\STRSUB.BIN;1")) {
    }

    while (!sceCdSearchFile(&ccCd->fpStreamP[2], "\\STREAM\\STR2E.BIN;1")) {
    }

    while (!sceCdSearchFile(&ccCd->fpStreamP[5], "\\STREAM\\STRSUBE.BIN;1")) {
    }
#else
    while (!sceCdSearchFile(&ccCd->fpStream[0], streamFileName[0])) {
    }

    while (!sceCdSearchFile(&ccCd->fpStream[1], streamFileName[1])) {
    }

    while (!sceCdSearchFile(&ccCd->fpStream[2], streamFileName[2])) {
    }

    while (!sceCdSearchFile(&ccCd->fpStream[5], streamFileName[5])) {
    }

    while (!sceCdSearchFile(&ccCd->fpStream[6], streamFileName[6])) {
    }
#endif

    sceSifInitRpc(0);
    sceSifInitIopHeap();
    iop_buf = (upointer)sceSifAllocIopHeap(0x20000);

    sceSifInitRpc(0);
    ccLoadModule("sio2man.irx", 0, 0);
    ccLoadModule("padman.irx", 0, 0);
    ccLoadModule("mcman.irx", 0, 0);
    ccLoadModule("mcserv.irx", 0, 0);
    ccLoadModule("libsd.irx", 0, 0);
    ccLoadModule("sdrdrv.irx", 0, 0);
}

ccCdvd::ccCdvd()
{
    sectNum = 0;
}

int ccCdvd::Read2(unsigned int lsn, unsigned int sectSize, void* buf)
{
    int err;

    do {
        while (sceCdDiskReady(1) != 2) {
            ccBreathThread(1);
        }

        while (!sceCdRead(lsn, sectSize, buf, &ccCd->cdMode)) {
            ccBreathThread(1);
        }

        while (sceCdSync(1)) {
        }

        err = sceCdGetError();
    } while (err);

    return 1;
}

void ccLoadModule(char* name, int args, char* argp)
{
    char module[64];
    char tmp[64];

    strcpy(module, "cdrom0:\\MODULES\\");
    strcpy(tmp, name);

    strcat(tmp, ";1");
    strupr(tmp);

    strcat(module, tmp);
    while (sceSifLoadModule(module, args, argp) < 0) {
    }
}

int ccCdStRead(unsigned int sectSize, void* buf, unsigned int breath, unsigned int& readlsn, sceCdRMode& cdMode)
{
    unsigned int err;
    int ret;
    int status;

    for (;;) {
        status = sceCdStatus();

        if (status != SCECdStatShellOpen) {
            break;
        }
        if (breath) {
            ccBreathThread(breath);
        }
    }

    for (;;) {
        ret = sceCdStRead(sectSize, (unsigned int*)buf, STMBLK, &err);

        if (ret == sectSize) {
            switch (err) {
            case -1:
            case SCECdErCUD:
            case SCECdErNORDY:
            case SCECdErREAD:
                break;

            case SCECdErABRT:
            case SCECdErEOM:
            case SCECdErNO:
            default:

                readlsn += sectSize;
                return 1;
            }
        }

        while (!sceCdStStop()) {
            if (breath) {
                ccBreathThread(breath);
            }
        }

        while (!sceCdStStart(readlsn, &cdMode)) {
            if (breath) {
                ccBreathThread(breath);
            }
        }
    }
}

int ccCdvd::ReadSt(unsigned int sectSize, void* buf)
{
    ccCdStRead(sectSize, buf, 1, readlsn, cdMode);
    return 1;
}

void ccCdvd::StStart(unsigned int lsn)
{
    int ret;
    int errCnt;
    errCnt = 0;
    for (;;) {
        ret = sceCdStStart(lsn, &cdMode);
        if (ret == 1) {
            break;
        }
        ccBreathThread(1);

        errCnt++;
        if (errCnt > 300) {
            errCnt = 0;
        }
    }

    readlsn = lsn;
}

void ccCdvd::StInit()
{
    sceCdDiskReady(0);

    sceCdStInit(0x40, 4, iop_buf);
}
