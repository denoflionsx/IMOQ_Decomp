#ifndef SAVEXT_H
#define SAVEXT_H

#include "imoq/vector.h"
#include "types.h"
#include "source/constants.h"
#include "source/inventory.h"

#include <span>

class ccSaveData;

// Each slot can store extra data in dhextNN. A missing file means an empty extension.
class ccSaveExtension {
public:
    // Bit n is keyword ID imoq::kKeywordCount + n.
    imoq::Vector<unsigned int> keywordBits;

    // Bit n stores event flag 64 + n.
    struct EventSteps {
        int grp;
        imoq::Vector<unsigned int> bits;
    };
    imoq::Vector<EventSteps> eventSteps;

    // Storage after ccSaveData::plItemList.
    imoq::Vector<ccItemList> storage;

    // Entry n is enemy ID kRetailEnemies + n.
    struct EnemyRecord {
        int kills;
        short area[4]; // server and area words where it was last defeated
    };
    imoq::Vector<EnemyRecord> enemies;

    // Flag words for event IDs beyond ccSaveData::eventFlag.
    struct EventWord {
        int grp;
        slong word;
    };
    imoq::Vector<EventWord> eventWords;

    // Key items after ccSaveData::impItemList.
    imoq::Vector<signed char> keyItems;

    // Sparse values for IDs without a retail slot.
    struct TableValue {
        int table;
        int id;  // Table key or BBS thread
        int sub; // BBS post, otherwise 0
        int value;
    };
    imoq::Vector<TableValue> tableValues;

    // Entry n is status ID kRetailEventStatus + n.
    imoq::Vector<signed char> eventStatus;

    enum class ReadResult {
        Ok,
        Malformed,   // truncated, bad magic or bad section counts
        Unsupported, // another format version
    };

    void Clear();

    // Returns bytes written or -1 if the buffer is too small.
    int Write(unsigned char* out, int capacity) const;

    // A failed read clears the extension.
    ReadResult Read(const unsigned char* in, int size);
};

// Memory card read limit per extension.
inline constexpr int kSaveExtensionMaxBytes = 0x4000;

extern ccSaveExtension saveExt;

bool ccKeywordKnown(int id);
void ccLearnKeyword(int id);

// Bits 62 and 63 mark completion and locking. Higher bits use the extension.
bool ccCheckEventBit(int grp, int bit);
void ccSetEventBit(int grp, int bit, bool on);

// Only the mutable accessor creates missing flag words.
slong& ccEventWord(int grp);
slong ccEventWordValue(int grp);

// Serialized table IDs for entries without a retail slot.
enum class SaveTable : int {
    Wallpaper = 1, // desktop wallpaper unlock bits (ccSaveData::dtWallpaperList)
    Bgm = 2,       // desktop music unlock bits (dtBgmList)
    Movie = 3,     // movie unlock bits (dtStrList)
    Mail = 4,      // mail status (mailList)
    WebNews = 5,   // web news status (webnewsList)
    Bbs = 6,       // BBS post read state (bbsList[thread][post])
    Trade = 7,     // Trade count plus one
    MailOrder = 8, // Mail ID plus one
};

// Unset entries read as zero. Callers handle retail IDs.
int ccSaveTableValue(SaveTable table, int id, int sub = 0);
void ccSetSaveTableValue(SaveTable table, int id, int value, int sub = 0);

int ccEventStatus(int id);
void ccSetEventStatus(int id, int value);

// Skip the two status bits.
constexpr int ccEventStepBit(int step)
{
    return step < imoq::kEventStepMax ? step : step + 2;
}

int ccEnemyKills(int id);
void ccAddEnemyKill(int id);
short* ccEnemyKillArea(int id);

// Runtime storage and key items append extension entries to the retail tables.
std::span<ccItemList> ccSharedStorage();
std::span<char> ccKeyItems();
// GCMN supplies the full key item count after loading its catalog.
void ccSetKeyItemCatalogSize(int count);
void ccSyncExtensionFromSave(); // After loading or rebuilding a save
void ccSyncExtensionToSave();   // Before writing or copying it

#endif
