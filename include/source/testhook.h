#ifndef TESTHOOK_H
#define TESTHOOK_H

// Control block for automated testing in an emulator: an external driver (tools/pcsx2_test.py,
// over PCSX2's PINE interface) finds `ccTestHook` by symbol, writes `magic` to arm it, and then
// reads progress and issues commands. Normal play never arms it, so none of this runs.
namespace imoq {

inline constexpr unsigned int kTestHookMagic = 0x54534554; // "TEST"

enum class TestBoot : int {
    Normal = 0,
    NewGame = 1,  // skip the logo, title menu and name entry; start a new game
    LoadSlot = 2, // skip the logo and title menu; load bootSlot from bootVolume's save directory
};

enum class TestCommand : int {
    None = 0,
    Save = 1,         // writes the test slot (an earlier test save or an empty slot; never a player's)
    Load = 2,         // arg: slot on memory card port 0
    SaveExtCheck = 3, // round-trips extension data through the test slot
    Warp = 4,         // arg: Chaos Gate word IDs w0 | w1 << 10 | w2 << 20; from inside The World
    EnterWorld = 5,   // from the desktop: log in to The World at the last town, as the top page does
    EnterDungeon = 6, // from a field: enter its dungeon, as its door does
    GotoRoom = 7,     // in a dungeon: load room arg on this floor and move to its centre
    CheckFloor = 8,   // result 1 when there is ground under the player, 0 over the void
    GiveItem = 9,     // arg: category << 16 | item ID; adds one to the in-memory save
    OpenMenu = 10,    // arg: MenuId to open, as the game control's buttons request it
    LogOut = 11,      // from The World: return to the desktop
    SaveFormatCheck = 12,   // save extension encoding checks, without card access
    AllocCensus = 14,       // arg: first | last << 16 tracking cycles; reports their live allocations
    DataDrain = 15,         // Data Drain on the nearest enemy whose protect is broken; result 0 when there is none
    GotoPortal = 16,        // in a field: move the player beside the nearest magic portal; result 0 when none is left
};

inline constexpr int kAllocCensusRows = 8;

struct TestHook {
    unsigned int magic;
    TestBoot boot;
    int bootSlot;   // slot 0-11 for TestBoot::LoadSlot
    int bootVolume; // 1-3: that volume's retail save directory; 4: the unified IMOQ directory
    int scene;           // game: last scene request (2 demo, 3 desktop, 4 top page, 5 log in, 6 The World)
    unsigned int frames; // game: scheduler frames since boot, to tell a running game from a halted one
    int desktopIdle;     // game: 1 while the desktop waits for input with no app, event or opening running
    int playerReady;     // game: 1 while the player can act in The World (no menu lock, event or transition)
    int sceneSerial;     // game: counts scene requests, so a driver can tell a new area from the last one
    int desktopLaunch;   // driver: desktop app + 1 to launch when the desktop is idle; the game clears it
    int toppageMode;     // game: top page mode + 1 (1 intro, 2 menu, 3 leaving, 4 BBS) while it runs
    int toppageCursor;   // game: top page menu cursor (0 log in, 1 BBS, 2 back)
    int bbsReady;        // game: 1 once the BBS has loaded its threads
    int padOk;           // game: the save's confirm button mask
    int menuId;          // game: menu thread's current MenuId (-1 none)
    int menuSelect;      // game: that menu's cursor row
    int menuPage;        // game: that menu's page (tab)
    int bookOpen;        // game: 1 while a book page is up
    unsigned int heapUsed; // game: bytes allocated from ccHeap, updated every frame
    int overlayReleases;   // game: times an overlay freed its globals' memory before being replaced
    int overlayFreed;      // game: bytes that release returned to ccHeap
    int testSaveDir;       // driver: 1 to send the game's card saves to a test-only directory
    int playStreams;       // driver: 1 to let cutscene streams play instead of skipping them
    int bootVoice;         // driver: voice language + 1 for the test boot (1 Japanese, 2 English); 0 keeps the save's
    int cardPort;          // driver: memory card port for test card I/O and the boot load (0 slot 1, 1 slot 2)
    int trackAllocs;       // driver: 1 to record live allocations and their callers
    int allocCycle;        // driver: tracking cycle new allocations are tagged with
    int allocOverflow;     // game: 1 if the allocation table filled up
    unsigned int censusCaller[kAllocCensusRows]; // game: AllocCensus callers, most bytes first
    int censusCount[kAllocCensusRows];
    int censusBytes[kAllocCensusRows];
    TestCommand command; // driver writes a command, then arg; the game clears it when done
    int arg;
    int result;          // game: command result, written before `command` is cleared
    int seq;             // game: count of completed commands
};

} // namespace imoq

extern volatile imoq::TestHook ccTestHook;

bool ccTestArmed();
// True for any armed test boot (cutscenes skip and dialogue advances)
bool ccTestBootActive();
// Test boots skip cutscene streams unless the driver asked to watch them
bool ccTestSkipStreams();
// Applies the driver's boot options (voice language) once the boot's save data is in place
void ccTestApplyBootOptions();
bool ccTestBootNewGame();
// True once the save requested by TestBoot::LoadSlot has loaded (false while pending or on failure).
bool ccTestBootLoadSlot();
// Called by the save system's thread: performs a pending TestBoot::LoadSlot load.
bool ccTestRunBootLoad();
// Called from the scene loop every frame (runs pending commands) and on every scene request.
void ccTestOnFrame();
void ccTestOnScene(int scene);
// Called by the thread scheduler once per frame.
void ccTestTick();
// True while the driver has moved card saves to the test-only save directory.
bool ccTestSaveDirActive();

#endif
