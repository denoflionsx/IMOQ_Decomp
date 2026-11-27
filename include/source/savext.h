#ifndef SAVEXT_H
#define SAVEXT_H

#include "imoq/vector.h"
#include "types.h"
#include "source/constants.h"
#include "source/inventory.h"

#include <span>

class ccSaveData;

// Save data that does not fit the retail ccSaveData layout. It lives in a separate memory card
// file per slot (dhextNN), so retail-layout saves load with an empty extension and older builds
// simply ignore the file.
class ccSaveExtension {
public:
    // Bit n is keyword ID imoq::kKeywordCount + n.
    imoq::Vector<unsigned int> keywordBits;

    // Event flag bits past the retail 64-bit word, per event: bit n of `bits` is flag 64 + n.
    struct EventSteps {
        int grp;
        unsigned int bits[2];
    };
    imoq::Vector<EventSteps> eventSteps;

    // Shared item storage past the retail ccSaveData::plItemList slots.
    imoq::Vector<ccItemList> storage;

    // Enemies past the retail ccSaveData::enemyKillCount entries: entry n is enemy ID
    // kRetailEnemies + n.
    struct EnemyRecord {
        int kills;
        short area[4]; // server and area words where it was last defeated
    };
    imoq::Vector<EnemyRecord> enemies;

    // Whole flag words for event IDs past the retail ccSaveData::eventFlag table.
    struct EventWord {
        int grp;
        slong word;
    };
    imoq::Vector<EventWord> eventWords;

    // Event status values past the retail ccSaveData::eventStatus table: entry n is status
    // kRetailEventStatus + n.
    imoq::Vector<signed char> eventStatus;

    void Clear();
    // Serialized form, appended to the save as a separate file. Returns the byte count written,
    // or -1 when `capacity` is too small.
    int Write(unsigned char* out, int capacity) const;
    // Returns false (and clears) when the data is missing or malformed.
    bool Read(const unsigned char* in, int size);
};

// Largest serialized extension the memory card code reads back.
inline constexpr int kSaveExtensionMaxBytes = 0x4000;

extern ccSaveExtension saveExt;

// Keyword (Chaos Gate word) flags for any ID; IDs past the retail bits use the extension.
bool ccKeywordKnown(int id);
void ccLearnKeyword(int id);

// Event flags by bit index. Bits 0-63 are the retail flag word (62 and 63 are the
// complete/locked status bits); bits from 64 up are stored in the extension.
bool ccCheckEventBit(int grp, int bit);
void ccSetEventBit(int grp, int bit, bool on);

// The flag word for any event ID (bits 0-63, including the complete/locked status bits).
// ccEventWord creates an extension entry on demand; ccEventWordValue only reads.
slong& ccEventWord(int grp);
slong ccEventWordValue(int grp);

// Event status counters for any ID.
int ccEventStatus(int id);
void ccSetEventStatus(int id, int value);

// Flag bit for an event step: steps skip the two status bits once past the retail 62.
constexpr int ccEventStepBit(int step)
{
    return step < imoq::kEventStepMax ? step : step + 2;
}

// Enemy kill records for any enemy ID; IDs past the retail table use the extension.
int ccEnemyKills(int id);
void ccAddEnemyKill(int id);
short* ccEnemyKillArea(int id);

// Shared item storage: the retail slots followed by the extension slots, kept contiguous at
// runtime. Call ccSyncStorageFromSave after the save data is loaded or rebuilt, and
// ccSyncStorageToSave before it is written or copied.
std::span<ccItemList> ccSharedStorage();
void ccSyncStorageFromSave();
void ccSyncStorageToSave();

#endif
