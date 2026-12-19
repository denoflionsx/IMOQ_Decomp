#line 2 "D:\\usr\\RpgUS\\prog\\source\\mcard.cpp"
#include "source/mcard.h"

#include "source/mother.h"
#include "source/sdmng.h"
#include "source/ccSaveData.h"

#include "system/cdvd.h"
#include "system/sysmem.h"
#include "system/thread.h"

#include "libcdvd.h"
#include "libmc.h"
#include "string.h"

static const char* mcDirName[4] = {
    "/BESLES-52237DOTHACK",
    "/BESLES-52467DOTHACK",
    "/BESLES-52469DOTHACK",
    "/BESLES-52468DOTHACK",
};

// ".hack//INFECTION" etc. in full-width Shift-JIS
static char* mcTitleName[4] = {
    "\x81\x44\x82\x88\x82\x81\x82\x83\x82\x8B\x81\x40\x81\x5E\x81\x5E\x82\x68\x82\x6D\x82\x65\x82\x64\x82\x62\x82\x73\x82\x68\x82\x6E\x82\x6D",
    "\x81\x44\x82\x88\x82\x81\x82\x83\x82\x8B\x81\x40\x81\x5E\x81\x5E\x82\x6C\x82\x74\x82\x73\x82\x60\x82\x73\x82\x68\x82\x6E\x82\x6D",
    "\x81\x44\x82\x88\x82\x81\x82\x83\x82\x8B\x81\x40\x81\x5E\x81\x5E\x82\x6E\x82\x74\x82\x73\x82\x61\x82\x71\x82\x64\x82\x60\x82\x6A",
    "\x81\x44\x82\x88\x82\x81\x82\x83\x82\x8B\x81\x40\x81\x5E\x81\x5E\x82\x70\x82\x74\x82\x60\x82\x71\x82\x60\x82\x6D\x82\x73\x82\x68\x82\x6D\x82\x64",
};

static int iconBinTbl[12][2] = {
    { 0x00000, 0x15C0E }, { 0x16000, 0x15C4E }, { 0x2C000, 0x15C0E }, { 0x42000, 0x1584A }, { 0x58000, 0x1588A }, { 0x6E000, 0x1584A },
    { 0x84000, 0x13B9A }, { 0x98000, 0x13BDA }, { 0xAC000, 0x13B9A }, { 0xC0000, 0x13BFA }, { 0xD4000, 0x13C3A }, { 0xE8000, 0x13BFA },
};

static const char* iconName[12] = {
    "icon10.icn", "icon11.icn", "icon12.icn", "icon20.icn", "icon21.icn", "icon22.icn",
    "icon30.icn", "icon31.icn", "icon32.icn", "icon40.icn", "icon41.icn", "icon42.icn",
};

static sceVu0IVECTOR bgcolor[4] = {
    { 0x80, 0, 0, 0 },
    { 0, 0x80, 0, 0 },
    { 0, 0, 0x80, 0 },
    { 0x80, 0x80, 0x80, 0 },
};

static sceVu0FVECTOR lightdir[3] = {
    { 0.5f, 0.5f, 0.5f, 0.0f },
    { 0.0f, -0.4f, -0.1f, 0.0f },
    { -0.5f, -0.5f, 0.5f, 0.0f },
};

static sceVu0FVECTOR lightcol[3] = {
    { 0.48f, 0.48f, 0.03f, 0.0f },
    { 0.5f, 0.33f, 0.2f, 0.0f },
    { 0.14f, 0.14f, 0.38f, 0.0f },
};

static sceVu0FVECTOR ambient = { 0.5f, 0.5f, 0.5f, 0.0f };

static char* mcFname[14] = {
    "BISLPS-00000HUCKER", "dhdata01", "dhdata02", "dhdata03", "dhdata04", "dhdata05", "dhdata06",
    "dhdata07",           "dhdata08", "dhdata09", "dhdata10", "dhdata11", "dhdata12", "dhdata13",
};
// Unused
static unsigned char rwbuff[1024];

sceMcTblGetDir dirTbl[24];

ccMcard* ccMc;
int mcDataBroken; // the last DataRead found the file corrupt

void ccMcardInit()
{
    int ret;

    ret = sceMcInit();
    switch (ret) {
    case 0:
        ccMc = new ccMcard;
        break;
    case -0x65:
    case -0x78:
    case -0x79:
        break;
    }
}

ccMcard::ccMcard()
{
    port[0].slot = 0;
    port[1].slot = 0;
    port[0].type = port[0].free = port[0].format = port[0].result = 0;
    port[1].type = port[1].free = port[1].format = port[1].result = 0;

    strcpy(dirName, mcDirName[volumeNum - 1]);
}

int ccMcard::getInfo(int portNum, int slot)
{
    int ret;
    MC_INFO* info;
    MC_INFO info2;
    info = &port[portNum];
    for (;;) {
        ret = sceMcGetInfo(portNum, slot, &info->type, &info->free, &info->format);

        if (ret == 0) {
            while (sceMcSync(1, 0, &info->result) == 0) {
                ccBreathThread(1);
            }
        }
        else {
            while (sceMcSync(1, 0, &info->result) == 0) {
                ccBreathThread(1);
            }
            continue;
        }
        ret = sceMcGetInfo(portNum, slot, &info2.type, &info2.free, &info2.format);

        if (ret == 0) {
            while (sceMcSync(1, 0, &info2.result) == 0) {
                ccBreathThread(1);
            }
        }
        else {
            while (sceMcSync(1, 0, &info->result) == 0) {
                ccBreathThread(1);
            }
            continue;
        }
        if (info->type == info2.type && info->free == info2.free && info->format == info2.format && info->result == info2.result) {
            break;
        }
    }

    return info->result;
}

int ccMcard::Format(int portNum, int slot)
{
    int result;
    int i;
    int errCode;
    i = 0;
    errCode = 0;
    sceMcFormat(portNum, slot);
    while (sceMcSync(1, 0, &result) == 0) {
        ccBreathThread(1);
    }

    if (result < 0) {
        return 8;
    }
    return -0x309;
}

int ccMcard::MakeDir(int portNum, int slot)
{
    int fd;
    int ret;
    int result;
    char fname[64];
    char iconsysname[64];
    int i;
    char openFile[64];
    char writeFile[64];
    int size;
    int dummyBuf;
    int errCode;
    ccSaveDataInfo* info;
    unsigned int lsn;
    sceCdlFILE fp[3];
    int* buf;
    int dataOfs;
    int dataSiz;
    ccSaveData* dummyData;

    dummyBuf = 0;
    errCode = 0;
    info = 0;
    strcpy(dirName, mcDirName[volumeNum - 1]);
    strcpy(fname, dirName);
    ret = sceMcMkdir(portNum, 0, fname);
    while (sceMcSync(1, 0, &result) == 0) {
        ccBreathThread(1);
    }

    if (result != 0 && result != -4) {
        return 9;
    }

    strcpy(iconsysname, fname);
    strcat(iconsysname, "/icon.sys");
    fd = sceMcOpen(portNum, 0, iconsysname, 0x203);
    while (sceMcSync(1, 0, &fd) == 0) {
        ccBreathThread(1);
    }

    if (fd < 0) {
        return 9;
    }

    memset(&ccMc->icon, 0, sizeof(sceMcIconSys));
    strcpy((char*)ccMc->icon.Head, "PS2D");
    strcpy((char*)ccMc->icon.TitleName, mcTitleName[volumeNum - 1]);
    ccMc->icon.OffsLF = 10;
    ccMc->icon.TransRate = 0x60;
    memcpy(ccMc->icon.BgColor, bgcolor, sizeof(bgcolor));
    memcpy(ccMc->icon.LightDir, lightdir, sizeof(lightdir));
    memcpy(ccMc->icon.LightColor, lightcol, sizeof(lightcol));
    memcpy(ccMc->icon.Ambient, ambient, sizeof(ambient));
    strcpy((char*)ccMc->icon.FnameView, iconName[(volumeNum - 1) * 3]);
    strcpy((char*)ccMc->icon.FnameCopy, iconName[(volumeNum - 1) * 3 + 1]);
    strcpy((char*)ccMc->icon.FnameDel, iconName[(volumeNum - 1) * 3 + 2]);
    ret = sceMcWrite(fd, &ccMc->icon, sizeof(sceMcIconSys));
    while (sceMcSync(1, 0, &ret) == 0) {
        ccBreathThread(1);
    }

    if (ret <= 0) {
        return 9;
    }

    sceMcClose(fd);
    while (sceMcSync(1, 0, &ret) == 0) {
        ccBreathThread(1);
    }

    if (ret != 0) {
        return 9;
    }

    strcpy(openFile, "\\DATA\\ICON.BIN;1");
    while (sceCdSearchFile(fp, openFile) == 0) {
    }

    for (i = 0; i < 3; i++) {
        dataOfs = iconBinTbl[i + (volumeNum - 1) * 3][0];
        dataSiz = iconBinTbl[i + (volumeNum - 1) * 3][1];
        lsn = fp[0].lsn + (dataOfs + 0x7FF) / 0x800;
        size = (dataSiz + 0x7FF) / 0x800;
        buf = (int*)ccMallocB((dataSiz + 0x7FF) & ~0x7FF);
        ccCd->Read2(lsn, size, buf);
        strcpy(dirName, mcDirName[volumeNum - 1]);
        strcpy(writeFile, dirName);
        strcat(writeFile, "/");
        strcat(writeFile, iconName[i + (volumeNum - 1) * 3]);
        ret = sceMcOpen(portNum, 0, writeFile, 0x203);
        if (ret == 0) {
            while (sceMcSync(1, 0, &fd) == 0) {
                ccBreathThread(1);
            }

            if (fd >= 0) {
                sceMcWrite(fd, buf, dataSiz);
                sceMcFlush(fd);
                while (sceMcSync(1, 0, &result) == 0) {
                    ccBreathThread(1);
                }

                if (result < 0) {
                    errorCheck(1, result);
                    ccFree(buf);
                    return 9;
                }

                ret = sceMcClose(fd);
                if (ret == 0) {
                    while (sceMcSync(1, 0, &result) == 0) {
                        ccBreathThread(1);
                    }

                    if (result < 0) {
                        errorCheck(5, result);
                        ccFree(buf);
                        return 9;
                    }
                }
                else {
                    errorCheck(4, ret);
                    ccFree(buf);
                    return 9;
                }
            }
            else {
                errorCheck(2, fd);
                ccFree(buf);
                return 9;
            }
        }
        else {
            errorCheck(2, ret);
            ccFree(buf);
            return 9;
        }

        ccFree(buf);
    }

    dummyData = (ccSaveData*)ccMalloc(SAVE_SLOT_BYTES);
    for (i = 0; i < 12; i++) {
        ret = DataWrite(portNum, slot, i, dummyData, SAVE_SLOT_BYTES);
        if (ret == 6) {
            ccFree(dummyData);
            return ret;
        }
    }

    ccFree(dummyData);
    saveSys->InitInfo();
    ret = SaveSys(portNum, slot, saveSys->info, sizeof(saveSys->info));
    if (ret == 6) {
        return ret;
    }

    return 0;
}

int ccMcard::DataWrite(int portNum, int slot, int fileNum, void* buf, int size)
{
    int ret;
    int fd;
    int result;
    int errCode;
    char openFile[64];
    errCode = 0;

    if (fileNum > 12) {
        return -1;
    }

    strcpy(dirName, mcDirName[volumeNum - 1]);
    strcpy(openFile, dirName);
    strcat(openFile, "/");

    strcat(openFile, mcFname[fileNum + 1]);
    ret = sceMcOpen(portNum, slot, openFile, 0x203);
    if (ret == 0) {
        while (sceMcSync(1, 0, &fd) == 0) {
            ccBreathThread(1);
        }
        if (fd >= 0) {
            sceMcWrite(fd, buf, size);
            sceMcFlush(fd);

            while (sceMcSync(1, 0, &result) == 0) {
                ccBreathThread(1);
            }
            if (result < 0) {
                errorCheck(1, result);
                errCode = -1;
            }
            else {
                ret = sceMcClose(fd);
                if (ret == 0) {
                    while (sceMcSync(1, 0, &result) == 0) {
                        ccBreathThread(1);
                    }
                    if (result < 0) {
                        errorCheck(5, result);
                        errCode = -1;
                    }
                }
                else {
                    errorCheck(4, ret);
                    errCode = -1;
                }
            }
        }
        else {
            errorCheck(2, fd);
            errCode = -1;
        }
    }
    else {
        while (sceMcSync(1, 0, &result) == 0) {
            ccBreathThread(1);
        }

        errorCheck(2, ret);
        errCode = -1;
    }

    if (errCode == -1) {
        return 6;
    }
    return -0x309;
}

static inline bool McDelete(int portNum, int slot, const char* name)
{
    int result = -1;

    if (sceMcDelete(portNum, slot, name) == 0) {
        while (sceMcSync(1, 0, &result) == 0) {
            ccBreathThread(1);
        }
    }
    if (result >= 0) {
        return true;
    }
    return false;
}

static inline bool McRename(int portNum, int slot, const char* name, const char* newName)
{
    int result = -1;

    if (sceMcRename(portNum, slot, name, newName) == 0) {
        while (sceMcSync(1, 0, &result) == 0) {
            ccBreathThread(1);
        }
    }
    if (result >= 0) {
        return true;
    }
    return false;
}

#pragma dont_inline on
static int McFileExist(int portNum, int slot, const char* name)
{
    int fd = -1;
    int result = -1;

    if (sceMcOpen(portNum, slot, name, 1) == 0) {
        while (sceMcSync(1, 0, &fd) == 0) {
            ccBreathThread(1);
        }
    }
    if (fd < 0) {
        return 0;
    }

    if (sceMcClose(fd) == 0) {
        while (sceMcSync(1, 0, &result) == 0) {
            ccBreathThread(1);
        }
    }
    if (result >= 0) {
        return 1;
    }
    return 0;
}
#pragma dont_inline reset

// The system file is written as "tempsys" and takes the old one's place only when it is whole;
// the old one stays as "oldsys" until then
int ccMcard::SaveSys(int portNum, int slot, void* buf, int size)
{
    int ret;
    int fd;
    int result;
    int errCode;
    char tempFile[64];
    char sysFile[64];
    char oldFile[64];
    errCode = 0;

    strcpy(tempFile, mcDirName[volumeNum - 1]);
    strcat(tempFile, "/tempsys");
    strcpy(sysFile, mcDirName[volumeNum - 1]);
    strcat(sysFile, mcDirName[volumeNum - 1]);
    strcpy(oldFile, mcDirName[volumeNum - 1]);
    strcat(oldFile, "/oldsys");

    ret = sceMcOpen(portNum, slot, tempFile, 0x203);
    if (ret == 0) {
        while (sceMcSync(1, 0, &fd) == 0) {
            ccBreathThread(1);
        }
        if (fd < -10) {
            ret = sceMcDelete(portNum, slot, tempFile);
            if (ret == 0) {
                while (sceMcSync(1, 0, &result) == 0) {
                    ccBreathThread(1);
                }
            }
            ret = sceMcOpen(portNum, slot, tempFile, 0x203);
            if (ret == 0) {
                while (sceMcSync(1, 0, &fd) == 0) {
                    ccBreathThread(1);
                }
            }
        }
        if (fd >= 0) {
            sceMcWrite(fd, buf, size);
            sceMcFlush(fd);

            while (sceMcSync(1, 0, &result) == 0) {
                ccBreathThread(1);
            }
            if (result < 0) {
                errorCheck(1, result);
                errCode = -1;
            }
            else {
                ret = sceMcClose(fd);
                if (ret == 0) {
                    while (sceMcSync(1, 0, &result) == 0) {
                        ccBreathThread(1);
                    }
                    if (result < 0) {
                        errorCheck(5, result);
                        errCode = -1;
                    }
                }
                else {
                    errorCheck(4, ret);
                    errCode = -1;
                }
            }
        }
        else {
            errorCheck(3, fd);
            errCode = -1;
        }
    }
    else {
        while (sceMcSync(1, 0, &result) == 0) {
            ccBreathThread(1);
        }

        errorCheck(2, ret);
        errCode = -1;
    }

    if (errCode == 0) {
        McDelete(portNum, slot, oldFile);
        McRename(portNum, slot, sysFile, "oldsys");
        McDelete(portNum, slot, sysFile);

        char newName[64];
        strcpy(newName, mcDirName[volumeNum - 1] + 1);
        McRename(portNum, slot, tempFile, newName);
        McDelete(portNum, slot, oldFile);
    }
    else {
        McDelete(portNum, slot, tempFile);
    }

    if (errCode == -1) {
        return 6;
    }
    return -0x309;
}

int ccMcard::DataRead(int portNum, int slot, int fileNum, void* buf, int size, int vol)
{
    int ret;
    int fd;
    int result;
    int errCode;
    char openFile[64];
    errCode = 0;
    mcDataBroken = 0;

    if (fileNum > 12) {
        return -1;
    }

    strcpy(openFile, mcDirName[vol - 1]);
    strcat(openFile, "/");

    strcat(openFile, mcFname[fileNum + 1]);
    ret = sceMcOpen(portNum, slot, openFile, 3);
    if (ret == 0) {
        while (sceMcSync(1, 0, &fd) == 0) {
            ccBreathThread(1);
        }
        if (fd >= 0) {
            sceMcRead(fd, buf, size);

            while (sceMcSync(1, 0, &result) == 0) {
                ccBreathThread(1);
            }
            if (result < 0) {
                if (result == -12) {
                    mcDataBroken = 1;
                }
                errorCheck(0, result);
                errCode = -1;
            }
            else {
                ret = sceMcClose(fd);
                if (ret == 0) {
                    while (sceMcSync(1, 0, &result) == 0) {
                        ccBreathThread(1);
                    }
                    if (result < 0) {
                        errorCheck(5, result);
                        errCode = -1;
                    }
                }
                else {
                    errorCheck(4, ret);
                    errCode = -1;
                }
            }
        }
        else {
            if (fd == -12) {
                mcDataBroken = 1;
            }
            errorCheck(3, fd);
            errCode = -1;
        }
    }
    else {
        while (sceMcSync(1, 0, &result) == 0) {
            ccBreathThread(1);
        }

        errorCheck(2, ret);
        errCode = -1;
    }

    if (errCode == -1) {
        return 5;
    }
    return -0x309;
}

int ccMcard::ReadSys(int portNum, int slot, void* buf, int size, int vol)
{
    int ret;
    int fd;
    int result;
    int errCode;
    char sysFile[64];
    char tempFile[64];
    char oldFile[64];
    errCode = 0;

    strcpy(sysFile, mcDirName[vol - 1]);
    strcat(sysFile, mcDirName[vol - 1]);
    strcpy(tempFile, mcDirName[vol - 1]);
    strcat(tempFile, "/tempsys");
    strcpy(oldFile, mcDirName[vol - 1]);
    strcat(oldFile, "/oldsys");

    // A save was cut short: bring the newest whole file back
    unsigned char exist = McFileExist(portNum, slot, sysFile);
    if (!exist) {
        char newName[64];
        strcpy(newName, mcDirName[vol - 1] + 1);
        if (McFileExist(portNum, slot, tempFile)) {
            McRename(portNum, slot, tempFile, newName);
        }
        else if (McFileExist(portNum, slot, oldFile)) {
            McRename(portNum, slot, oldFile, newName);
        }
    }

    ret = sceMcOpen(portNum, slot, sysFile, 1);
    if (ret == 0) {
        while (sceMcSync(1, 0, &fd) == 0) {
            ccBreathThread(1);
        }
        if (fd >= 0) {
            sceMcRead(fd, buf, size);

            while (sceMcSync(1, 0, &result) == 0) {
                ccBreathThread(1);
            }
            if (result < size) {
                errorCheck(0, result);
                errCode = -1;
            }
            else {
                ret = sceMcClose(fd);
                if (ret == 0) {
                    while (sceMcSync(1, 0, &result) == 0) {
                        ccBreathThread(1);
                    }
                    if (result < 0) {
                        errorCheck(5, result);
                        errCode = -1;
                    }
                }
                else {
                    errorCheck(4, ret);
                    errCode = -1;
                }
            }
        }
        else {
            errorCheck(3, fd);
            errCode = -1;
        }
    }
    else {
        errorCheck(2, ret);
        errCode = -1;
    }

    if (errCode == 0) {
        McDelete(portNum, slot, tempFile);
        McDelete(portNum, slot, oldFile);
    }

    if (errCode == -1) {
        return 5;
    }
    return -0x309;
}

// Is there a formatted card without any room?
int ccMcard::CheckFull(int portNum, int slot)
{
    MC_INFO* info;

    if (getInfo(portNum, slot) < -10) {
        return 0;
    }
    info = &port[portNum];

    switch (info->type) {
    case 0:
        return 0;
    default:
        return 0;
    case 2:
        break;
    }
    switch (info->format) {
    case 0:
        return 0;
    case 1:
        break;
    }

    return info->free == 0;
}

int ccMcard::CheckPort(int portNum, int slot)
{
    MC_INFO* info;
    int dirNum;
    int i;
    char* entryName;
    int result;
    int dirResult;
    char openname[128];
    ccSaveDataInfo sysInfo[12];
    int ret;
    int total;
    int totalA;
    int totalB;
    int totalC;
    int retry;

    retry = 0;
start:
    result = getInfo(portNum, slot);

    if (result < -10) {
        return 0;
    }
    info = &port[portNum];

    switch (info->type) {
    case 0:
        return 0;
    default:

        return 1;
    case 2:
        break;
    }
    switch (info->format) {
    case 0:
        return 2;
    case 1:
        break;
    }

    for (;;) {
        ret = sceMcGetDir(portNum, slot, mcDirName[volumeNum - 1], 0, 8, dirTbl);
        if (ret == 0) {
            while (sceMcSync(1, 0, &dirResult) == 0) {
                ccBreathThread(1);
            }
            break;
        }

        while (sceMcSync(1, 0, &dirResult) == 0) {
            ccBreathThread(1);
        }
    }
    dirNum = dirResult;

    if (dirNum > 0) {
        entryName = (char*)mcDirName[volumeNum - 1];

        for (i = 0; i < dirNum; i++) {
            // FAKEMATCH: the integer sum sets the order of the two arguments
            if (strcmp((char*)dirTbl[i].EntryName, (char*)((int)entryName + 1)) == 0) {
                totalA = 0;

                strcpy(openname, mcDirName[volumeNum - 1]);
            chdir:
                ret = sceMcChdir(portNum, slot, openname, 0);
                if (ret == 0) {
                    while (sceMcSync(1, 0, &result) == 0) {
                        ccBreathThread(1);
                    }
                    if (result < 0) {
                        switch (result) {
                        case -2:
                            return 2;
                        }
                        if (result < -10) {
                            return 0;
                        }
                    }
                files:
                    ret = sceMcGetDir(portNum, slot, "*", 0, 24, dirTbl);
                    if (ret == 0) {
                        while (sceMcSync(1, 0, &result) == 0) {
                            ccBreathThread(1);
                        }
                        totalC = result;
                        if (totalC < 0) {
                            switch (totalC) {
                            case -2:
                                return 2;
                            }
                            if (totalC < -10) {
                                return 0;
                            }
                        }

                        for (i = 0; i < totalC; i++) {
                            totalA += (dirTbl[i].FileSizeByte + 0x3FF) >> 10;
                        }
                        totalB = (totalC - 1) / 2;

                        total = totalA + totalB + 2;
                        if (total == 0x2C2) {
                            return -1;
                        }

                        if (info->free < 0x2C2 - total) {
                            // An interrupted save may have left a file behind; ReadSys clears it away
                            if (retry == 0) {
                                ReadSys(portNum, slot, sysInfo, sizeof(sysInfo), volumeNum);
                                retry = 1;
                                goto start;
                            }
                            return -1;
                        }
                        return -1;
                    }
                    else {
                        while (sceMcSync(1, 0, &result) == 0) {
                            ccBreathThread(1);
                        }

                        goto files;
                    }
                }
                else {
                    while (sceMcSync(1, 0, &result) == 0) {
                        ccBreathThread(1);
                    }

                    goto chdir;
                }
            }
        }

        if (info->free < 0x2C2) {
            return 3;
        }

        return 4;
    }

    if (dirNum < -10) {
        return 0;
    }
    if (dirNum == -2) {
        return 2;
    }
    if (info->free < 0x2C2) {
        return 3;
    }

    return 4;
}

void ccMcard::errorCheck(int, int)
{
}
