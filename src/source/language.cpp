#include "imoq/language.h"
#include "source/NameCodeTbl.h"
#include "source/ccSaveData.h"
#include "source/dtmenu.h"
#include "source/menumsg.h"
#include "source/message.h"
#include "system/cdvd.h"
#include "system/font.h"
#include "system/libccs.h"
#include "system/sysblt.h"
#include "system/sysmem.h"
#include <iterator>
#include <string.h>

namespace imoq {

struct Language {
    int id;
    const char* name;
    const char* keys;
    int pages;
};

struct LocalFile {
    const char* name;
    int language;
    unsigned int sector;
    unsigned int size;
};

struct Artwork {
    const char* name;
    int sectors;
    struct {
        unsigned int sector;
        int height;
    } version[8];
};

#include "languages.inc"

static Glyph* sKeyboard;
static struct {
    int slot;
    Glyph glyph;
} sNameGlyphs[24];
static int sNameCount;
static int sLanguage;
static sceCdlFILE sFile;

int TextLanguage()
{
    return sLanguages[sLanguage].id;
}

bool IsCJK()
{
    return TextLanguage() == kJapanese || TextLanguage() == kKorean;
}

int MenuColumns()
{
    return IsCJK() ? 18 : 16;
}

int KeyboardPages()
{
    if (IsCJK() && !sKeyboard) {
        return 1;
    }
    return sLanguages[sLanguage].pages;
}

void KeyboardBlock(char* keys, int page, int block)
{
    const char* source = page ? sLanguages[sLanguage].keys + ((page - 1) * 18 + block) * 10 : EigoBlock[block];
    memcpy(keys, source, 10);
    keys[10] = 0;
}

int MessageLines(const char* text, int original)
{
    auto offset = reinterpret_cast<upointer>(text) - reinterpret_cast<upointer>(gText);
    return offset > 0 && offset < kTextBytes ? static_cast<u8>(text[-1]) : original;
}

static const Artwork* FindArtwork(const char* name)
{
    for (const auto& art : sArtwork) {
        if (art.name && strcmp(art.name, name) == 0) {
            return &art;
        }
    }
    return nullptr;
}

int ArticleHeight(const char* name, int original)
{
    const auto* art = FindArtwork(name);
    return art ? art->version[sLanguage].height : original;
}

static bool OpenBank()
{
    return (sFile.size || sceCdSearchFile(&sFile, "\\DATA\\LANG.BIN;1")) && sFile.size == kLanguageBytes;
}

bool LocalizeFile(const char* name, unsigned int& sector, unsigned int& size)
{
    for (const auto& file : sFiles) {
        if (file.language == sLanguage && file.name && strcmp(name, file.name) == 0 && OpenBank()) {
            sector = sFile.lsn + file.sector;
            size = file.size;
            return true;
        }
    }
    return false;
}

static bool ReadSectors(unsigned int offset, int sectors, void* buffer)
{
    if (!OpenBank() || !sceCdRead(sFile.lsn + offset, sectors, buffer, &ccCd->cdMode)) {
        return false;
    }
    sceCdSync(0);
    return !sceCdGetError();
}

const Glyph& GetGlyph(unsigned int index, Glyph& decoded)
{
    if (index < 256) {
        return gGlyphs[index];
    }
    unsigned int slot = index - 256;
    if (slot < kGlyphCount) {
        if (sKeyboard) {
            return sKeyboard[slot];
        }
        const auto* slots = reinterpret_cast<const u32*>(gText + kTextBytes);
        if (slots[slot]) {
            constexpr int bytes = sizeof(Glyph) - sizeof(Glyph::trim);
            const auto* mask = reinterpret_cast<const u8*>(slots) + slots[slot];
            const u8* source = mask + (bytes + 7) / 8;
            auto* pixels = reinterpret_cast<u8*>(&decoded) + sizeof(Glyph::trim);
            decoded.trim[0] = 2;
            decoded.trim[1] = 4;
            for (int byte = 0; byte < bytes; byte++) {
                pixels[byte] = (mask[byte / 8] & (1 << (byte % 8))) ? *source++ : 0;
            }
            return decoded;
        }
        for (int key = 0; key < sNameCount; key++) {
            if (sNameGlyphs[key].slot == static_cast<int>(slot)) {
                return sNameGlyphs[key].glyph;
            }
        }
    }
    return gGlyphs['?' - ' '];
}

void OpenKeyboard()
{
    if (IsCJK()) {
        sKeyboard = static_cast<Glyph*>(ccTryMemalign(64, kKeyboardSectors * 2048));
        if (sKeyboard && !ReadSectors(kKeyboardSector, kKeyboardSectors, sKeyboard)) {
            ccFree(sKeyboard);
            sKeyboard = nullptr;
        }
    }
}

// A user name can contain characters absent from the next language's script.
static void RememberNames()
{
    sNameCount = 0;
    for (const char* name : {saveData->plName, saveData->plRealName}) {
        while (*name && sNameCount < std::ssize(sNameGlyphs)) {
            int high = static_cast<u8>(*name++);
            if (high < 0x84 || high > 0x9F || static_cast<u8>(*name) < 0x28) {
                continue;
            }
            int slot = (high - 0x84) * 216 + static_cast<u8>(*name++) - 0x28;
            if (slot >= kGlyphCount) {
                continue;
            }
            auto& entry = sNameGlyphs[sNameCount];
            entry.slot = slot;
            if (sKeyboard) {
                entry.glyph = sKeyboard[slot];
            }
            else {
                unsigned int offset = slot * sizeof(Glyph);
                int sectors = (offset % 2048 + sizeof(Glyph) + 2047) / 2048;
                auto* buffer = static_cast<u8*>(ccTryMemalign(64, 4096));
                bool loaded = buffer && ReadSectors(kKeyboardSector + offset / 2048, sectors, buffer);
                if (loaded) {
                    memcpy(&entry.glyph, buffer + offset % 2048, sizeof(Glyph));
                }
                ccFree(buffer);
                if (!loaded) {
                    return;
                }
            }
            if (entry.glyph.trim[0]) {
                sNameCount++;
            }
        }
    }
}

void CloseKeyboard()
{
    RememberNames();
    ccFree(sKeyboard);
    sKeyboard = nullptr;
}

static void ReplaceChunk(const ccChunkIndex& entry, const u32* data, unsigned int size)
{
    if (!entry.chunk) {
        return;
    }
    if (entry.ccstag == 0x800 && size == 44) {
        auto* model = static_cast<ccModelChunk*>(entry.chunk);
        if (model->mmatNum == 1 && model->mmat->vertexNum == 4 && model->mmat->vertexData && model->mmat->stData) {
            memcpy(model->mmat->vertexData, data + 1, 24);
            memcpy(model->mmat->stData, data + 7, 16);
        }
        return;
    }

    // Particle labels live only in VRAM after the initial upload.
    ccBltData upload;
    upload.dupFlag = 0;
    ccBltData* pixels;
    if (entry.ccstag == 0x300) {
        auto* texture = static_cast<ccTexChunk*>(entry.chunk);
        pixels = texture->bltData;
        if (!pixels) {
            upload.Init(0, texture->psm, texture->w, texture->h);
            upload.SetBuffAdrs(texture->tex0.TBP0);
        }
    }
    else if (entry.ccstag == 0x400) {
        auto* palette = static_cast<ccClutChunk*>(entry.chunk);
        pixels = palette->bltData;
        if (!pixels) {
            upload.Init(1, palette->cpsm, palette->w, palette->h);
            upload.SetBuffAdrs(palette->tex0.CBP);
        }
    }
    else {
        return;
    }
    ccBltData& target = pixels ? *pixels : upload;
    if (target.dataAdrs && size == target.dataSize * 16) {
        memcpy(target.dataAdrs, data, size);
        if (!pixels) {
            upload.LoadData();
        }
    }
}

static bool LoadArtwork(ccStream* stream, const Artwork& art, int index)
{
    auto* buffer = static_cast<u32*>(ccTryMemalign(64, art.sectors * 2048));
    if (!buffer) {
        return false;
    }
    bool loaded = ReadSectors(art.version[index].sector, art.sectors, buffer);
    if (loaded) {
        const u32* end = buffer + art.sectors * 512;
        for (const u32* data = buffer; data + 2 <= end && data[0];) {
            unsigned int slot = *data++;
            unsigned int size = *data++;
            if (slot >= stream->chunkIndexNum || size % 4 || size / 4 > static_cast<unsigned int>(end - data)) {
                loaded = false;
                break;
            }
            ReplaceChunk(stream->chunkIndex[slot], data, size);
            data += size / 4;
        }
    }
    ccFree(buffer);
    return loaded;
}

void LocalizeArtwork(ccStream* stream)
{
    if (sLanguage) {
        const auto* art = FindArtwork(stream->ccsName);
        if (art && art->version[sLanguage].sector != art->version[0].sector) {
            LoadArtwork(stream, *art, sLanguage);
        }
    }
}

static bool RefreshArtwork(int previous, int next)
{
    for (const auto& art : sArtwork) {
        if (art.name && art.version[previous].sector != art.version[next].sector) {
            auto* stream = ccStream::GetCCSAdrsNE(art.name);
            if (stream && !LoadArtwork(stream, art, next)) {
                return false;
            }
        }
    }
    return true;
}

static bool LoadLanguage(int index)
{
    if (index == sLanguage) {
        return true;
    }

    constexpr int sectors = kBankSize / 2048;
    void* buffer = ccTryMemalign(64, kBankSize);
    if (!buffer) {
        return false;
    }
    bool loaded = ReadSectors(index * sectors, sectors, buffer);
    if (loaded && !RefreshArtwork(sLanguage, index)) {
        RefreshArtwork(index, sLanguage);
        loaded = false;
    }
    if (loaded) {
        memcpy(gText, buffer, kBankSize);
        sLanguage = index;
    }
    ccFree(buffer);
    return loaded;
}

void SaveLanguage(char* reserved)
{
    memcpy(reserved, "LANG", 4);
    reserved[4] = TextLanguage();
}

void RestoreLanguage(const char* reserved)
{
    if (memcmp(reserved, "LANG", 4) == 0) {
        RememberNames();
        for (int index = 0; index < std::ssize(sLanguages); index++) {
            if (sLanguages[index].id == reserved[4]) {
                LoadLanguage(index);
                break;
            }
        }
    }
}

enum LanguagePage {
    kLanguage = 1,
    kText,
    kVoice,
};

static const char* SetPage(ccMenuList& list, ccKanji* font, int page)
{
    list.x = 9;
    list.y = 2;
    if (page == kVoice) {
        list.select = saveData->voice ? 0 : 1;
        font->Extract(dialogVoice);
        return voiceMenuInfo[list.select];
    }

    char labels[16 * 8 + 1] = {};
    if (page == kText) {
        list.y = std::ssize(sLanguages);
        list.select = sLanguage;
        for (const auto& language : sLanguages) {
            ccKanjiStrcat(labels, language.name, 16);
        }
    }
    else {
        ccKanjiStrcat(labels, languageMenu[0], 16);
        ccKanjiStrcat(labels, languageMenu[1], 16);
    }
    font->Extract(labels);
    return page == kText ? languageMenu[2] : optionMenuHelp[5];
}

void OpenLanguageMenu(ccMenuList& list, ccKanji* font, short& page)
{
#ifdef VERSION_JP
    page = kText;
#else
    page = std::size(sLanguages) == 1 ? kVoice : kLanguage;
#endif
    list.select = 0;
    ccMsg->OpenInfo(SetPage(list, font, page), nullptr, nullptr, nullptr, -1, -1);
}

bool ChooseLanguage(ccMenuList& list, ccKanji* font, short& page, bool cancel)
{
    bool loaded = true;
    if (cancel) {
        if (page == kLanguage || std::size(sLanguages) == 1) {
            ccMsg->Close();
            return false;
        }
        list.select = page == kVoice;
        page = kLanguage;
    }
    else if (page == kLanguage) {
        page = list.select ? kVoice : kText;
    }
    else if (page == kText) {
        loaded = LoadLanguage(list.select);
    }
    else {
        saveData->voice = !list.select;
    }
    const char* info = SetPage(list, font, page);
    ccMsg->ChangeInfo(loaded ? info : languageMenu[3], nullptr, nullptr, nullptr, -1, -1);
    return true;
}

void DrawLanguageMenu(const ccMenuList& list, ccKanji* font, ccMenuWindow* window, int page, int alpha, int text_alpha, bool title)
{
    const int active = page == kText ? sLanguage : page == kVoice ? !saveData->voice : -1;
    const int x = title && list.y > 6 ? 240 : 176;
    window->SetPos(x, 248);
    window->DispSquare(list.x, list.y, 0);
    font->SetClm(16, 0, 0, 1);
    for (int index = 0; index < list.y; index++) {
        int y = 264 + 20 * index;
        if (!title && list.select == index) {
            window->DispSelectCursol(x, y, list.x, index, alpha, 3);
        }
        font->SetColor(title && list.select == index ? 20 : index == active ? 6 : 7);
        font->SetAlpha(text_alpha);
        font->SetPos(x + 14, y);
        font->MakePacket(index, 1);
    }
}

} // namespace imoq
