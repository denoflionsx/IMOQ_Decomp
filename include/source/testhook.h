#ifndef TESTHOOK_H
#define TESTHOOK_H

// PCSX2 walkthrough protocol. The driver writes commands and observes game progress.
namespace imoq {

inline constexpr unsigned int kTestHookMagic = 0x54534554; // "TEST"

enum class TestBoot : int {
    Normal = 0,
    NewGame = 1,
    LoadSlot = 2,
};

// The PCSX2 driver reads these IDs and the 32-bit fields below directly.
enum class TestCommand : int {
    None = 0,
    Save = 1,
    EnterDungeon = 6,
    GotoRoom = 7,
    LogOut = 11, // 1 returns to the top page
    DataDrain = 15,
    GotoPortal = 16, // 0 field, 1 all, 2 scene. Flags 8 include event rooms, 16 unfinished circles.
    ReadMail = 17, // reply << 16 | message
    ReadBbs = 18, // thread << 16 | post
    TalkTo = 20, // type << 16 | code
    AddMember = 21,
    ChaosGate = 22, // three 10-bit keywords
    EventPoint = 23, // returns floor << 16 | room, or -1
    Descend = 24,
    Attack = 25,
    ChangeServer = 26,
    FinishTutorialMenu = 27,
    Ascend = 28,
    GotoMarker = 29,
    FillGateHack = 30,
    RemoveMember = 31,
    ReadNews = 33,
    GotoGlyph = 34,
    OpenGimmick = 35,
    MakeRoom = 36,
    ActionButton = 37,
};

struct TestWorldHooks {
    int (*command)(TestCommand command, int arg);
    void (*frame)();
};

struct TestHook {
    unsigned int magic;
    TestBoot boot;
    int scene;
    unsigned int frames;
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
// Overlay callbacks expire on unload.
extern const imoq::TestWorldHooks* ccTestWorld;

bool ccTestBootActive();
bool ccTestBootNewGame();
bool ccTestBootLoadSlot();
bool ccTestRunBootLoad();
bool ccTestSkipStreams();
unsigned int ccTestTakePadTap();
bool ccTestTakeGateHackFill();
bool ccTestTakeDoorEnter();
void ccTestMenuFrame();
void ccTestOnFrame();
void ccTestOnScene(int scene);
void ccTestTick();
bool ccKyvia04LitGlyph(float* pos);

#endif
