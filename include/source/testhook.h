#ifndef TESTHOOK_H
#define TESTHOOK_H

// PCSX2 walkthrough protocol. The driver writes commands and observes game progress.
namespace imoq {

inline constexpr unsigned int kTestHookMagic = 0x54534554; // "TEST"

enum class TestBoot : int {
    Normal = 0,
    NewGame = 1, // skip the logo, title menu and name entry; start a new game
    LoadSlot = 2, // resume the test card
};

enum class TestCommand : int {
    None = 0,
    Save = 1, // writes the test slot (never a player's); 1 saved, -24 not where a player can save (field, dungeon)
    EnterDungeon = 6, // in a field: touch its door (its dungeon, or a block field's other block)
    GotoRoom = 7, // in a dungeon: walk one room toward room arg through the doors (2), or 1 once there
    LogOut = 11, // from The World: return to the desktop; arg 1: Gate Out to the top page instead
    DataDrain = 15, // Data Drain on the enemy Attack has held on for 3 swings, if its protect is broken (a Data Bug or a boss: the debug build kills others at once); 0 otherwise
    // Beside the nearest unopened magic portal. In a dungeon, this floor's in the order the rooms
    // connect, rooms that start an event last; result 2 when it walked one room toward the next
    // portal; 3 while a message or menu is up. Arg 0: the area's own portals, 1: any, 2: only those a
    // scene brought; | 8: also into rooms that start an event; | 16: every magic circle not yet
    // finished, its room loaded or not (both for a quest that needs every portal). 0: none left.
    GotoPortal = 16,
    // Story actions for a scenario runner. Each does what the game's own menu does for the player
    // (mail viewer, BBS, top page, Member Address, Chaos Gate), with the same preconditions.
    ReadMail = 17, // desktop: reply (0, 1, 2) << 16 | mail number
    ReadBbs = 18, // top page: read BBS post (thread << 16 | post); result 0 when it is not posted
    TalkTo = 20, // action button on target (type << 16 | code); result 1 when an event takes it, 2 when not
    AddMember = 21, // Member Address: invite character arg into the party; 3 while the last invite is still loading, 1 if already along, 0 if not possible
    ChaosGate = 22, // in a town: enter words w0 | w1 << 10 | w2 << 20; 1 transferring, 2 gate hack menu opened (a protected area), 0 refused
    EventPoint = 23, // in an event dungeon: result floor << 16 | room of event point arg, or -1
    Descend = 24, // in a dungeon: take the stairs from this floor's down-stair room to the next floor
    Attack = 25, // normal attack on the nearest living enemy (the debug build reaches it from anywhere); 2 still attacking, 0 none
    ChangeServer = 26, // Chaos Gate "Other Servers": go to town arg's server; result 0 if not unlocked
    // Story scenes open tutorial menus (party, Chaos Gate, skill, target, chat, item box) that take free cursor
    // input; this finishes the open one as the player would: Orca joins (party tutorial) and the
    // menu closes, and the scene's script carries on. Result 0 when no tutorial menu is open.
    FinishTutorialMenu = 27,
    Ascend = 28, // in a dungeon below B1: take the up stairs to the floor above
    GotoMarker = 29, // in The World: move the player onto event marker arg (as walking there); 0 if there is none
    FillGateHack = 30, // gate hack menu: fill the core slots as the D-pad does (the player confirms with OK); 0 if not possible
    RemoveMember = 31, // party menu: dismiss member arg; 0 if not in the party
    OpenChest = 32, // action button on the nearest unopened treasure box here (item box menu); 2 walked up to it, 0 none, 3 not free
    ReadNews = 33, // desktop: open delivered news item arg in the News app; result 0 when it is not delivered
    GotoGlyph = 34, // Cubia's last form: stand on the lit floor glyph that calls its next core; 0 when none is lit
    OpenGimmick = 35, // as OpenChest for the nearest gimmick of type arg (0x4000 item box, 0x10000 item object, 0x40000 symbol, 0x100000 item idol, 0x200000 time idol)
    MakeRoom = 36, // throw bag items a shop sells away (the cheapest first) until arg slots are empty, as the item menu does; result: the empty slots
    ActionButton = 37,
};

struct TestWorldHooks {
    int (*command)(TestCommand command, int arg); // runs an in-world command; results as TestCommand documents
    void (*frame)(); // every frame from the scene loop
};

struct TestHook {
    unsigned int magic;
    TestBoot boot;
    int scene;
    unsigned int frames; // game: scheduler frames since boot, to tell a running game from a halted one
    int desktopIdle;
    int playerReady;
    int sceneSerial;
    int desktopLaunch;
    int toppageMode;
    int toppageCursor;
    int bbsReady; // zero outside BBS, otherwise draw state + 1
    int padOk;
    int padCancel;
    int menuId;
    int menuSelect;
    int menuPage;
    int playStreams;
    int padTap;
    TestCommand command; // driver writes arg, then command; the game clears it when done
    int arg;
    int result;
    int seq;
    int dtMenuId;
    int volume;
    int erosion;
};

} // namespace imoq

extern volatile imoq::TestHook ccTestHook;
extern int (*ccTestReadMail)(int message, int reply);
// Registered by the GCMN overlay's static constructors while it is loaded; ccLoadOverlay clears it
// before replacing the overlay. Main code reaches the in-world commands only through it.
extern const imoq::TestWorldHooks* ccTestWorld;

bool ccTestArmed();
// True for any armed test boot (cutscenes skip and dialogue advances)
bool ccTestBootActive();
// Called by the menu thread (GCMN) each frame: finishes a tutorial menu the driver asked to (in the thread
// that owns the menu state)
void ccTestMenuFrame();
// Buttons the driver asked to tap this frame (cleared once read, so the next frame releases them)
unsigned int ccTestTakePadTap();
// The gate hack menu's loop: whether the driver asked it to fill the core slots (FillGateHack)
bool ccTestTakeGateHackFill();
// The player's collision check (GCMN): whether the driver stood the player on a door to touch it
bool ccTestTakeDoorEnter();
// Test boots skip cutscene streams unless the driver asked to watch them
bool ccTestSkipStreams();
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
bool ccKyvia04LitGlyph(float* pos);

#endif
