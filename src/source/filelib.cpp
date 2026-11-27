#include <iterator>
#include "cchalt.h"
#include "libcdvd.h"
#include "msl_vector.h"
#include "sifdev.h"
#include "string.h"
#include "source/datatbl.h"
#include "source/filelib.h"
#include "source/loaddisp.h"
#include "source/sndlib.h"
#include "system/cdvd.h"
#include "system/font.h"
#include "system/libccs.h"
#include "system/ringbuff.h"
#include "system/sprite.h"
#include "system/sysmem.h"
#include "system/thread.h"
#include "system/ungzip.h"

namespace {

constexpr int kDirectCategory = 19;

struct FileListEntry {
    int category = -1;
    char name[32] = "NULL";
    signed short deleteCnt = 0;
    signed short addFlag = -1;
};

constexpr const char* kCategoryPathTbl[] = {
    "cdrom0:\\DATA\\cmn.bin",  "cdrom0:\\DATA\\gcmn.bin",   "cdrom0:\\DATA\\demo.bin",    "cdrom0:\\DATA\\desktop.bin", "cdrom0:\\DATA\\toppage.bin",
    "cdrom0:\\DATA\\menu.bin", "cdrom0:\\DATA\\effect.bin", "cdrom0:\\DATA\\equip.bin",   "cdrom0:\\DATA\\skill.bin",   "cdrom0:\\DATA\\spc.bin",
    "cdrom0:\\DATA\\pc.bin",   "cdrom0:\\DATA\\npc.bin",    "cdrom0:\\DATA\\gimmick.bin", "cdrom0:\\DATA\\enemy.bin",   "cdrom0:\\DATA\\boss.bin",
    "cdrom0:\\DATA\\town.bin", "cdrom0:\\DATA\\field.bin",  "cdrom0:\\DATA\\dungeon.bin", "cdrom0:\\DATA\\event.bin",   "cdrom0:\\DATA\\",
};

FILEDATA* const kCategoryFdTbl[] = {
    cmnCCSTbl, gcmnCCSTbl, demoCCSTbl,    desktopCCSTbl, toppageCCSTbl, menuCCSTbl, effectCCSTbl, equipCCSTbl,   skillCCSTbl, spcCCSTbl,
    pcCCSTbl,  npcCCSTbl,  gimmickCCSTbl, enemyCCSTbl,   bossCCSTbl,    townCCSTbl, fieldCCSTbl,  dungeonCCSTbl, eventCCSTbl, nullptr,
};

const ulong kCateCdOfsTbl[] = {
#include "source/datatbl_offsets.inc"
};

static_assert(std::size(kCategoryPathTbl) == std::size(kCategoryFdTbl));
static_assert(std::size(kCategoryPathTbl) == std::size(kCateCdOfsTbl));

// Dynamic scene/resident CCS file lists (no fixed 128-file or 16-direct-file limits).
std::vector<FileListEntry> g_sceneList;
std::vector<FileListEntry> g_loadedList;
std::vector<ccStream*> g_loadedStreams;
std::vector<FILEDATA> g_directCcsTbl;

int g_existCheckFlag = 0;

void NormalizeCcsName(char* dst, const char* src)
{
    strcpy(dst, src);
    if (!strchr(dst, '.')) {
        strcat(dst, ".ccs");
    }
    strupr(dst);
}

bool HasConflictAndRefCount(int category, const char* normalizedName)
{
    for (auto& entry : g_sceneList) {
        if (strcmp(normalizedName, entry.name) == 0) {
            if (category != 0) {
                entry.deleteCnt++;
            }
            return true;
        }
    }
    return false;
}

void RegisterDirectFile(const char* rawName, bool uppercase)
{
    FILEDATA entry {};
    strcpy(entry.fn, rawName);
    if (uppercase) {
        strupr(entry.fn);
    }
    entry.ofs = 0;
    entry.size = -1;
    entry.flag = 0;
    g_directCcsTbl.push_back(entry);
}

void AddSingleFileEntry(int category, const char* name, bool uppercaseDirect)
{
    if (category < 0 || !name) {
        return;
    }

    char normalized[64];
    NormalizeCcsName(normalized, name);
    if (HasConflictAndRefCount(category, normalized)) {
        return;
    }

    FileListEntry entry {};
    entry.category = category;
    strcpy(entry.name, normalized);
    entry.deleteCnt = 1;
    entry.addFlag = -1;
    g_sceneList.push_back(entry);

    if (category == kDirectCategory) {
        RegisterDirectFile(name, uppercaseDirect);
    }
}

void CopyStemUpper(char* dst, const char* src)
{
    int i = 0;
    for (; src[i] && src[i] != '.'; ++i) {
        dst[i] = src[i];
    }
    dst[i] = '\0';
    strupr(dst);
}

FILEDATA* SearchFileData(const FileListEntry& entry)
{
    if (entry.category != kDirectCategory) {
        if (entry.category >= 0 && static_cast<std::size_t>(entry.category) < std::size(kCategoryFdTbl)) {
            FILEDATA* fdata = kCategoryFdTbl[entry.category];
            while (fdata && strcmp(fdata->fn, "NULL") != 0) {
                if (strcmp(entry.name, fdata->fn) == 0) {
                    return fdata;
                }
                ++fdata;
            }
        }
    }
    else {
        char targetStem[32];
        char candStem[32];
        CopyStemUpper(targetStem, entry.name);
        for (auto& fdata : g_directCcsTbl) {
            CopyStemUpper(candStem, fdata.fn);
            if (strcmp(targetStem, candStem) == 0) {
                return &fdata;
            }
        }
    }

    for (;;) {
        ccBreathThread(1);
        font->SetType(0);
        font->SetColor(7);
        font->SetLocate(8.0f, 12.0f);
        font->MakePacketStr(const_cast<char*>("FILE NONE"), 0);
    }
}

bool HasUnloadedFiles()
{
    for (const auto& req : g_sceneList) {
        bool found = false;
        for (const auto& loaded : g_loadedList) {
            if (loaded.category == req.category && strcmp(loaded.name, req.name) == 0) {
                found = true;
                break;
            }
        }
        if (!found) {
            return true;
        }
    }
    return false;
}

ccTscb* StartIdleThread(void (*func)(void*), int pri, int size)
{
    ccTscb* t = ccStartThread(func, pri, size);
    t->param[0] = 0;
    t->param[1] = 0;
    return t;
}

} // namespace

static void ccFileListLoad(void* data);
static void ccLoadFLStart();

void ccInitFileList()
{
    g_sceneList.clear();
    g_directCcsTbl.clear();
    g_existCheckFlag = 0;
}

int ccFileListDeleteOne(ccFileList* fl)
{
    if (!fl || fl->category == -1 || !fl->name) {
        return 0;
    }

    char name[64];
    NormalizeCcsName(name, fl->name);

    for (unsigned int i = 0; i < g_loadedList.size(); ++i) {
        if (fl->category != g_loadedList[i].category || strcmp(name, g_loadedList[i].name) != 0) {
            continue;
        }

        g_loadedList[i].deleteCnt--;
        if (g_loadedList[i].deleteCnt != 0) {
            continue;
        }

        delete g_loadedStreams[i];
        g_loadedStreams[i] = nullptr;

        if (fl->category == kDirectCategory && !g_directCcsTbl.empty()) {
            char targetStem[32];
            char candStem[32];
            CopyStemUpper(targetStem, name);
            for (unsigned int d = 0; d < g_directCcsTbl.size(); ++d) {
                CopyStemUpper(candStem, g_directCcsTbl[d].fn);
                if (strcmp(targetStem, candStem) == 0) {
                    g_directCcsTbl.erase(g_directCcsTbl.begin() + d);
                    break;
                }
            }
        }

        for (unsigned int j = 0; j < g_sceneList.size(); ++j) {
            if (fl->category == g_sceneList[j].category && strcmp(name, g_sceneList[j].name) == 0) {
                g_sceneList.erase(g_sceneList.begin() + j);
                break;
            }
        }

        g_loadedList.erase(g_loadedList.begin() + i);
        g_loadedStreams.erase(g_loadedStreams.begin() + i);
        return 1;
    }
    return 0;
}

void ccAddFileList(ccFileList* fl)
{
    if (!fl) {
        return;
    }
    while (fl->category >= 0 && fl->name != nullptr) {
        AddSingleFileEntry(fl->category, fl->name, false);
        ++fl;
    }
}

void ccAddFileListOne(ccFileList* fl)
{
    if (!fl) {
        return;
    }
    AddSingleFileEntry(fl->category, fl->name, false);
}

void ccAddFileListName(int c, char* n)
{
    AddSingleFileEntry(c, n, true);
}

void ccFileExistCheck(int loadtype)
{
    if (g_existCheckFlag && !loadtype) {
        return;
    }

    for (unsigned int i = 0; i < g_loadedList.size(); ++i) {
        bool keep = false;
        if (g_loadedList[i].category == 0) {
            keep = true;
        }
        else {
            for (const auto& req : g_sceneList) {
                if (g_loadedList[i].addFlag == 1 && !loadtype) {
                    keep = false;
                    break;
                }
                if (g_loadedList[i].category == req.category && strcmp(g_loadedList[i].name, req.name) == 0) {
                    keep = true;
                    break;
                }
            }
        }

        // Release only a stream whose file name still matches the old entry.
        if (!keep && g_loadedStreams[i]) {
            char name[32];
            strcpy(name, g_loadedStreams[i]->ccsName);
            strcat(name, ".CCS");
            strupr(name);
            if (strcmp(g_loadedList[i].name, name) == 0) {
                delete g_loadedStreams[i];
                g_loadedStreams[i] = nullptr;
                g_loadedList[i].category = -1;
                strcpy(g_loadedList[i].name, "NULL");
            }
        }
    }

    g_existCheckFlag = 1;
}

void ccLoadResourceFL()
{
    if (g_sceneList.empty()) {
        return;
    }

    if (ccSnd) {
        ccEvVoiceStop();
    }

    ccFileExistCheck(0);
    ccTscb* tsm = ccStartThread(ccFileListLoad, 16, 0x1000);
    tsm->param[0] = 1;
    tsm->param[1] = 0;
    tsm->param[2] = 0;

    while (tsm->param[0]) {
        ccBreathThread(1);
    }
    ccDeleteThread(tsm);
}

void FileReadTh(ccTscb* tsm)
{
    tsm->mask |= 6;
    tsm->name = const_cast<char*>("File Read");

    for (;;) {
        while (tsm->param[1] == 0) {
            tsm->Breath(1);
        }
        unsigned int rest = static_cast<unsigned int>(tsm->param[1]);
        ccRingBufferTh* rp = reinterpret_cast<ccRingBufferTh*>(tsm->param[2]);
        ccCdvd* cd = reinterpret_cast<ccCdvd*>(tsm->param[3]);
        const unsigned int blocksize = rp->GetBlockSize();

        while (rest) {
            char* radrs = nullptr;
            unsigned int rsize = rp->CheckWriteBlock(&radrs);
            if (rsize) {
                if (blocksize != rsize) {
                    ccHalt();
                }

                if (rsize > rest) {
                    rsize = rest;
                }

                const unsigned int sect = (rsize + 0x7FF) >> 11;
                cd->ReadSt(sect, radrs);
                rp->SetWriteBlock(rsize);
                rest -= rsize;
            }
        }
        rp->EndWriteBlock();
        tsm->param[1] = 0;
    }
}

void UngzipTh(ccTscb* tsm)
{
    tsm->name = const_cast<char*>("File Ungzip");
    tsm->mask |= 6;

    for (;;) {
        while (tsm->param[1] == 0) {
            tsm->Breath(1);
        }
        ccUngzip* ungzip = reinterpret_cast<ccUngzip*>(tsm->param[2]);
        if (ungzip) {
            ungzip->Decode(0);
        }
        tsm->param[1] = 0;
    }
}

static void ccFileListLoad(void* data)
{
    ccTscb* tsm = static_cast<ccTscb*>(data);
    tsm->name = const_cast<char*>("FILE_LOAD");
    tsm->mask |= 0x16;

    // Sort requested files by (category, DATA.BIN offset) for sequential optical reads.
    const unsigned int count = g_sceneList.size();
    std::vector<FileListEntry> sorted;
    sorted.reserve(count);
    for (int cat = 0; cat < static_cast<int>(std::size(kCategoryPathTbl)); ++cat) {
        const unsigned int catStart = sorted.size();
        for (const auto& entry : g_sceneList) {
            if (entry.category == cat) {
                sorted.push_back(entry);
            }
        }
        // Stable insertion sort within each category by archive offset.
        for (unsigned int i = catStart + 1; i < sorted.size(); ++i) {
            FileListEntry key = sorted[i];
            const ulong keyOfs = SearchFileData(key)->ofs;
            unsigned int j = i;
            while (j > catStart && SearchFileData(sorted[j - 1])->ofs > keyOfs) {
                sorted[j] = sorted[j - 1];
                --j;
            }
            sorted[j] = key;
        }
    }
    g_sceneList = std::move(sorted);

    if (HasUnloadedFiles()) {
        if (tsm->param[1] == 0 && !ccLoadDispCheck()) {
            ccLoadDispInit();
        }
        if (ccSnd) {
            ccSnd->wordsOffFlag = 1;
        }
    }

    ccStreamReader* rb0 = new ccStreamReader;
    ccStreamReader* rb1 = new ccStreamReader;
    char* buff0 = static_cast<char*>(ccMemalign(0x80, 0x20000));
    char* buff1 = static_cast<char*>(ccMemalign(0x80, 0x20000));
    rb0->OpenBuffer(buff0, 0x8000, 4);
    rb1->OpenBuffer(buff1, 0x8000, 4);
    ccUngzip* ungzip = new ccUngzip;
    ungzip->SetBuffer(rb1, rb0);
    ccTscb* tsm0 = StartIdleThread(reinterpret_cast<void (*)(void*)>(FileReadTh), 14, 0x800);
    ccTscb* tsm1 = StartIdleThread(reinterpret_cast<void (*)(void*)>(UngzipTh), 15, 0x10000);

    std::vector<ccStream*> nextStreams(g_sceneList.size(), nullptr);
    int fd = -1;
    signed short openNum = 0;

    for (unsigned int i = 0; i < g_sceneList.size(); ++i) {
        auto& req = g_sceneList[i];
        bool alreadyLoaded = false;

        for (unsigned int j = 0; j < g_loadedList.size(); ++j) {
            if (g_loadedList[j].category == req.category && strcmp(g_loadedList[j].name, req.name) == 0 && g_loadedStreams[j]) {
                alreadyLoaded = true;
                nextStreams[i] = g_loadedStreams[j];
                if (openNum && fd >= 0) {
                    const bool isLast = (i + 1 == g_sceneList.size());
                    if (isLast || req.category == kDirectCategory || req.category != g_sceneList[i + 1].category || tsm->param[1]) {
                        sceClose(fd);
                        fd = -1;
                        openNum--;
                    }
                }
                break;
            }
        }

        if (alreadyLoaded) {
            continue;
        }

        FILEDATA* fdata = nullptr;
        unsigned int ofsSect = 0;
        if (req.category == kDirectCategory) {
            char openDirectFile[64];
            strcpy(openDirectFile, kCategoryPathTbl[req.category]);
            strcat(openDirectFile, req.name);
            fd = sceOpen(openDirectFile, 1);
            if (fd < 0) {
                return;
            }
            openNum++;
            fdata = SearchFileData(req);
            if (fdata->size == -1) {
                fdata->size = sceLseek(fd, 0, 2);
            }
            sceLseek(fd, fdata->ofs, 0);
        }
        else {
            fdata = SearchFileData(req);
            ofsSect = ccCd->fpData.lsn + (kCateCdOfsTbl[req.category] >> 11) + (fdata->ofs + 0x7FF) / 0x800;
            ccCd->StInit();
            ccCd->StStart(ofsSect);
        }

        if (fdata->flag) {
            tsm0->SetParam(2, reinterpret_cast<spointer>(rb1));
            tsm1->SetParam(2, reinterpret_cast<spointer>(ungzip));
        }
        else {
            tsm0->SetParam(2, reinterpret_cast<spointer>(rb0));
            tsm1->SetParam(2, 0);
        }

        tsm0->SetParam(3, reinterpret_cast<spointer>(ccCd));
        tsm0->SetParam(1, fdata->size);
        tsm1->SetParam(1, fdata->size);
        ccBreathThread(1);

        nextStreams[i] = new ccStream(rb0);
        nextStreams[i]->DecodeSetup();
        rb0->CancelReadBlock();
        rb0->EndReadBlock();

        while (tsm0->param[1] || tsm1->param[1]) {
            ccBreathThread(1);
        }

        req.addFlag = tsm->param[1] ? 1 : 0;
        sceCdStStop();
    }

    ccDeleteThread(tsm1);
    ccDeleteThread(tsm0);
    ccFree(buff1);
    ccFree(buff0);
    delete ungzip;
    delete rb1;
    delete rb0;

    g_loadedList = g_sceneList;
    g_loadedStreams = std::move(nextStreams);

    if (openNum) {
        tsm->param[2] = 1;
    }
    else {
        if (ccSnd) {
            ccSnd->wordsOffFlag = 0;
        }
        tsm->param[0] = 0;
    }

    for (;;) {
        tsm->Breath(1);
    }
}

void ccLoadFLAdd(ccFileList* fl)
{
    ccAddFileList(fl);
    if (!g_sceneList.empty()) {
        ccLoadFLStart();
    }
}

void ccLoadFLAddOne(ccFileList* fl)
{
    ccAddFileListOne(fl);
    if (!g_sceneList.empty()) {
        ccLoadFLStart();
    }
}

static void ccLoadFLStart()
{
    if (ccSnd) {
        ccEvVoiceStop();
    }

    ccFileExistCheck(1);
    ccTscb* tsm = ccStartThread(ccFileListLoad, 16, 0x1000);
    tsm->param[0] = 1;
    tsm->param[1] = 1;
    while (tsm->param[0]) {
        ccBreathThread(1);
    }
    ccDeleteThread(tsm);
}
