#include "source/testhook.h"
#include <iterator>
#include "source/constants.h"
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
#include "imoq/text.h"

static constexpr int kUnifiedSaveDirIndex = imoq::kUnifiedSaveDirIndex; // Unified Super-ROM save directory (/BASLUS-20564DOTHACK)

static const char* mcDirName[4] = {
    "/BASLUS-20267DOTHACK",
    "/BASLUS-20562DOTHACK",
    "/BASLUS-20563DOTHACK",
    "/BASLUS-20564DOTHACK",
};

// Test runs that write saves use their own directory, so they never touch the player's saves
static constexpr char kTestSaveDir[] = "/BASLUS-20564IMOQTEST";

static const char* SaveDir(int index)
{
    return index == kUnifiedSaveDirIndex && ccTestSaveDirActive() ? kTestSaveDir : mcDirName[index];
}

// ".hack IMOQ" in full-width Shift-JIS for the unified save directory
static const char* const kUnifiedTitleName = "\x81\x44\x82\x88\x82\x81\x82\x83\x82\x8B\x81\x40\x82\x68\x82\x6C\x82\x6E\x82\x70";

// ".hack INFECTION" etc. in full-width Shift-JIS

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

static const char* mcFname[14] = {
    "BISLPS-00000HUCKER", "dhdata01", "dhdata02", "dhdata03", "dhdata04", "dhdata05", "dhdata06",
    "dhdata07",           "dhdata08", "dhdata09", "dhdata10", "dhdata11", "dhdata12", "dhdata13",
};

sceMcTblGetDir dirTbl[24];

ccMcard* ccMc;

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

    imoq::CopyText(dirName, SaveDir(kUnifiedSaveDirIndex));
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
    unsigned int lsn;
    sceCdlFILE fp[3];
    int* buf;
    int dataOfs;
    int dataSiz;
    ccSaveData* dummyData;

    imoq::CopyText(dirName, SaveDir(kUnifiedSaveDirIndex));
    imoq::CopyText(fname, dirName);
    ret = sceMcMkdir(portNum, 0, fname);
    while (sceMcSync(1, 0, &result) == 0) {
        ccBreathThread(1);
    }

    if (result != 0 && result != -4) {
        return 9;
    }

    imoq::CopyText(iconsysname, fname);
    imoq::AppendText(iconsysname, "/icon.sys");
    fd = sceMcOpen(portNum, 0, iconsysname, 0x203);
    while (sceMcSync(1, 0, &fd) == 0) {
        ccBreathThread(1);
    }

    if (fd < 0) {
        return 9;
    }

    memset(&ccMc->icon, 0, sizeof(sceMcIconSys));
    strcpy((char*)ccMc->icon.Head, "PS2D");
    strcpy((char*)ccMc->icon.TitleName, kUnifiedTitleName);
    ccMc->icon.OffsLF = 10;
    ccMc->icon.TransRate = 0x60;
    memcpy(ccMc->icon.BgColor, bgcolor, sizeof(bgcolor));
    memcpy(ccMc->icon.LightDir, lightdir, sizeof(lightdir));
    memcpy(ccMc->icon.LightColor, lightcol, sizeof(lightcol));
    memcpy(ccMc->icon.Ambient, ambient, sizeof(ambient));
    strcpy((char*)ccMc->icon.FnameView, iconName[kUnifiedSaveDirIndex * 3]);
    strcpy((char*)ccMc->icon.FnameCopy, iconName[kUnifiedSaveDirIndex * 3 + 1]);
    strcpy((char*)ccMc->icon.FnameDel, iconName[kUnifiedSaveDirIndex * 3 + 2]);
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

    imoq::CopyText(openFile, "\\DATA\\ICON.BIN;1");
    while (sceCdSearchFile(fp, openFile) == 0) {
    }

    for (i = 0; i < 3; i++) {
        dataOfs = iconBinTbl[i + kUnifiedSaveDirIndex * 3][0];
        dataSiz = iconBinTbl[i + kUnifiedSaveDirIndex * 3][1];
        lsn = fp[0].lsn + (dataOfs + 0x7FF) / 0x800;
        size = (dataSiz + 0x7FF) / 0x800;
        buf = (int*)ccMallocB((dataSiz + 0x7FF) & ~0x7FF);
        ccCd->Read2(lsn, size, buf);
        imoq::CopyText(dirName, SaveDir(kUnifiedSaveDirIndex));
        imoq::CopyText(writeFile, dirName);
        imoq::AppendText(writeFile, "/");
        imoq::AppendText(writeFile, iconName[i + kUnifiedSaveDirIndex * 3]);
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
    for (i = 0; i < imoq::kSaveSlotCount; i++) {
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
    if (ccTestFailWrite(imoq::TestWriteFault::Data)) {
        return 6; // write error injected by the test hook (save recovery check)
    }
    errCode = 0;

    if (fileNum > 12) {
        return -1;
    }

    imoq::CopyText(dirName, SaveDir(kUnifiedSaveDirIndex));
    imoq::CopyText(openFile, dirName);
    imoq::AppendText(openFile, "/");

    imoq::AppendText(openFile, mcFname[fileNum + 1]);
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

// Each slot keeps two extension files, dhextNN and dhextNNb, written alternately, and a commit
// record, dhextNNc, naming the copy that belongs to the slot's base save.
static void ExtFileName(char (&path)[64], int fileNum, int file)
{
    static constexpr const char* kSuffix[] = { "", "b", "c" };
    imoq::FormatText(path, "%s/dhext%02d%s", SaveDir(kUnifiedSaveDirIndex), fileNum + 1, kSuffix[file]);
}

static constexpr int kMcNoEntry = -4; // sceMcOpen result for a missing file

// Waits for the command just submitted. sceMcSync returns 1 when it completes, 0 while it runs,
// and -1 when nothing is pending (a rejected submission), which is reported as failure.
static bool McWaitResult(int& result)
{
    for (;;) {
        const int state = sceMcSync(1, 0, &result);
        if (state == 1) {
            return true;
        }
        if (state < 0) {
            return false;
        }
        ccBreathThread(1);
    }
}

static bool McClose(int fd)
{
    int result;
    return sceMcClose(fd) == 0 && McWaitResult(result) && result == 0;
}

int ccMcard::ExtRead(int portNum, int fileNum, int copy, void* buf, int size)
{
    char path[64];
    ExtFileName(path, fileNum, copy);
    int fd;
    if (sceMcOpen(portNum, 0, path, 1) != 0 || !McWaitResult(fd)) {
        return kExtError;
    }
    if (fd < 0) {
        return fd == kMcNoEntry ? kExtMissing : kExtError;
    }
    int bytes;
    const bool read = sceMcRead(fd, buf, size) == 0 && McWaitResult(bytes) && bytes >= 0;
    const bool closed = McClose(fd);
    return read && closed ? bytes : kExtError;
}

int ccMcard::ExtWrite(int portNum, int fileNum, int copy, const void* buf, int size)
{
    char path[64];
    ExtFileName(path, fileNum, copy);
    const imoq::TestWriteFault fault = copy == kExtCommit ? imoq::TestWriteFault::Commit : imoq::TestWriteFault::Extension;
    if (ccTestFailWrite(fault)) {
        size /= 2; // injected by the test hook: a short write that then fails
        if (sceMcOpen(portNum, 0, path, 0x603) == 0) {
            int fd;
            if (McWaitResult(fd) && fd >= 0) {
                int written;
                if (sceMcWrite(fd, const_cast<void*>(buf), size) == 0) {
                    McWaitResult(written);
                }
                McClose(fd);
            }
        }
        return -1;
    }
    int fd;
    if (sceMcOpen(portNum, 0, path, 0x603) != 0 || !McWaitResult(fd) || fd < 0) { // create | truncate | read-write
        return -1;
    }
    int written;
    const bool wrote = sceMcWrite(fd, const_cast<void*>(buf), size) == 0 && McWaitResult(written) && written == size;
    const bool closed = McClose(fd);
    return wrote && closed ? 0 : -1;
}

int ccMcard::ExtDelete(int portNum, int fileNum, int copy)
{
    char path[64];
    ExtFileName(path, fileNum, copy);
    int result;
    if (sceMcDelete(portNum, 0, path) != 0 || !McWaitResult(result)) {
        return -1;
    }
    return result == 0 || result == kMcNoEntry ? 0 : -1;
}

int ccMcard::SaveSys(int portNum, int slot, void* buf, int size)
{
    if (ccTestFailWrite(imoq::TestWriteFault::SlotTable)) {
        return 6; // write error injected by the test hook
    }
    int ret;
    int fd;
    int result;
    int errCode;
    char openFile[64];
    errCode = 0;

    imoq::CopyText(openFile, SaveDir(kUnifiedSaveDirIndex));
    imoq::AppendText(openFile, SaveDir(kUnifiedSaveDirIndex));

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

    if (fileNum > 12) {
        return -1;
    }

    imoq::CopyText(openFile, SaveDir(vol - 1));
    imoq::AppendText(openFile, "/");

    imoq::AppendText(openFile, mcFname[fileNum + 1]);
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
        while (sceMcSync(1, 0, &result) == 0) {
            ccBreathThread(1);
        }

        errorCheck(2, ret);
        errCode = -1;
    }

    if (errCode == -1) {
        return 5;
    }
    return kDataReadOk;
}

int ccMcard::ReadSys(int portNum, int slot, void* buf, int size, int vol)
{
    int ret;
    int fd;
    int result;
    int errCode;
    char openFile[64];
    errCode = 0;

    imoq::CopyText(openFile, SaveDir(vol - 1));
    imoq::AppendText(openFile, SaveDir(vol - 1));

    ret = sceMcOpen(portNum, slot, openFile, 1);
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

    if (errCode == -1) {
        return 5;
    }
    return -0x309;
}

static inline int McGetDirSync(int portNum, int slot, const char* name, unsigned int mode, int maxent, sceMcTblGetDir* table)
{
    int r;

    for (;;) {
        if (sceMcGetDir(portNum, slot, name, mode, maxent, table) == 0) {
            while (sceMcSync(1, 0, &r) == 0) {
                ccBreathThread(1);
            }
            break;
        }

        while (sceMcSync(1, 0, &r) == 0) {
            ccBreathThread(1);
        }
    }

    return r;
}

int ccMcard::CheckPort(int portNum, int slot)
{
    MC_INFO* info;
    int dirNum;
    int i;
    char* entryName;
    int result;
    char openname[128];
    int ret;
    int total;
    int totalA;
    int totalB;
    int totalC;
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

    dirNum = McGetDirSync(portNum, slot, "/BASLUS-?????DOTHACK", 0, 8, dirTbl);

    if (dirNum > 0) {
        entryName = (char*)SaveDir(kUnifiedSaveDirIndex);

        for (i = 0; i < dirNum; i++) {
            sceMcTblGetDir* d = &dirTbl[i];
            if (strcmp((char*)d->EntryName, entryName + 1) == 0) {
                totalA = 0;

                imoq::CopyText(openname, SaveDir(kUnifiedSaveDirIndex));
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
                        if (total == imoq::kSaveRequiredKb) {
                            return -1;
                        }

                        if (info->free < imoq::kSaveRequiredKb - total) {
                            return 3;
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

        if (info->free < imoq::kSaveRequiredKb) {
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
    if (info->free < imoq::kSaveRequiredKb) {
        return 3;
    }

    return 4;
}

void ccMcard::errorCheck(int, int)
{
}
