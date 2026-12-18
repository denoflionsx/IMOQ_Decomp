// GCMN registers these commands only while The World is loaded.
#include "source/testhook.h"
#include <algorithm>
#include <span>

#include "math.h"
#include "source/ccSaveData.h"
#include "source/boss.h"
#include "source/dungeon.h"
#include "source/enemy.h"
#include "source/entctrl.h"
#include "source/gimmick.h"
#include "source/event.h"
#include "source/party.h"
#include "source/skill.h"
#include "source/spcchar.h"
#include "system/thread.h"
#include "source/gamectrl.h"
#include "system/libhit.h"
#include "source/menu.h"
#include "source/player.h"
#include "source/mother.h"
#include "source/world_man.h"
#include "source/shoplist.h"
#include "source/sdmng.h"

namespace {

constexpr int kResultOk = 1;

bool ProtectBroken(ccChar* c)
{
    if (c->base->type & 0x60) {
        return static_cast<ccEnemyParam*>(c->personality)->PPcount != 0;
    }
    if (c->base->type & 0x80) {
        return static_cast<ccBossParam*>(c->personality)->PPcount != 0;
    }
    return false;
}

// Target of a DataDrain command, held until the drain menu has frozen the world
ccChar* pendingDrainTarget = 0;

// The player could act through the menus: no menu open or requested (a Data Drain included), none
// banned. Moves and attacks wait for this, so they never cut into a drain or a scene.
bool PlayerFree()
{
    return plw.pw && ccMenu && !ccMenu->forbid && ccMenu->openReqNum < 0 && (ccMenu->menu < 0 || ccMenu->menu == kMenuIdle);
}

bool InactiveEntry(const ccChar* c)
{
    const auto inactiveIn = [c](ccEntryObj* obj, int num) {
        for (int i = 0; i < num && obj; i++, obj = obj->next) {
            if (static_cast<const ccChar*>(obj) == c) {
                return !obj->objFlag;
            }
        }
        return false;
    };
    return inactiveIn(g_entCtrl->enHead, g_entCtrl->enNum) || inactiveIn(g_entCtrl->mcHead, g_entCtrl->mcNum);
}

bool InPlayersRoom(ccChar* c);

// Debug attacks kill ordinary enemies before the third swing.
ccChar* swingTarget = 0;
int swingCount = 0;
constexpr int kDrainAfterSwings = 3;

// Wait until the drain menu freezes the target before applying affect 13.
int StartDataDrain()
{
    constexpr int kBasicDrainSkill = 2;
    if (!PlayerFree()) {
        return 0;
    }
    ccChar* best = 0;
    for (ccChar* c = cmndEneRoot; c; c = c->cmndLink) {
        if (c == swingTarget && swingCount >= kDrainAfterSwings && !c->condition.dead && ProtectBroken(c) && !InactiveEntry(c)
            && InPlayersRoom(c)) {
            best = c;
        }
    }
    if (!best) {
        return 0;
    }
    cmndTarget = best;
    cmndTargetFix = 1;
    pendingDrainTarget = best;
    ccMenu->itemNum = kBasicDrainSkill;
    // Mode 0: opening the menu puts the world to sleep
    ccMenu->openReqNum = kMenuOpenNoWindow | kMenuDataDrain;
    ccMenu->mode = 0;
    ccMenu->firstTime = 1;
    return kResultOk;
}

int RoomAt(DUNGEON* dungeon, const float* pos)
{
    const auto& map = dungeon->realmap[dungeon->level];
    const int x = static_cast<int>(pos[0] / DUNGEON::kCellUnits);
    const int y = static_cast<int>(pos[1] / DUNGEON::kCellUnits);
    if (!map.Contains(x, y) || map[x][y].here >= dungeon->NoRoom()) {
        return -1;
    }
    return map[x][y].here;
}

int RoomUnderPlayer(DUNGEON* dungeon)
{
    return RoomAt(dungeon, plw.pw->pos);
}

// Attacking across rooms can pull Kite into an unloaded room.
bool InPlayersRoom(ccChar* c)
{
    if (game->GetArea() != 2) {
        return true;
    }
    DUNGEON* dungeon = worldman->dungeon[game->GetDungeon()];
    const int here = dungeon ? RoomUnderPlayer(dungeon) : -1;
    const int there = dungeon ? RoomAt(dungeon, c->pos) : -1;
    return here < 0 || there < 0 || here == there;
}

// The room loaded on the current floor. game->block does not always name it: the stairs leave it 0
// although the floor's up-stair room is what loads. -1 when none is loaded.
int LoadedRoom(DUNGEON* dungeon)
{
    for (int i = 0; i < dungeon->room.Height(); i++) {
        if (dungeon->room[dungeon->level][i]) {
            return i;
        }
    }
    return -1;
}

int Current_Room(DUNGEON* dungeon)
{
    const int room = RoomUnderPlayer(dungeon);
    return room >= 0 ? room : LoadedRoom(dungeon);
}

bool RoomExists(DUNGEON* dungeon, int floor, int room)
{
    if (floor < 0 || floor >= std::ssize(dungeon->realmap) || room < 0 || room >= dungeon->NoRoom()) {
        return false;
    }
    const auto& map = dungeon->realmap[floor];
    for (int x = 0; x < map.Width(); x++) {
        for (int y = 0; y < map.Height(); y++) {
            if (map[x][y].here == room) {
                return true;
            }
        }
    }
    return false;
}

// Where to put the player in a room just loaded with SetRoom: just inside its nearest door. A
// room's position is the centre of its bounding square, which a corridor-shaped room may not cover.
void RoomArrival(DUNGEON* dungeon, int floor, int room, float* out)
{
    constexpr float kInsideDoor = 300.0f;
    sceVu0CopyVector(out, dungeon->pos[floor][room]);
    sceVu0FVECTOR centre;
    sceVu0FVECTOR door;
    sceVu0CopyVector(centre, out);
    if (!dungeon->GetNearDoorPosition(door, centre, floor, room)) {
        return;
    }
    const float dx = centre[0] - door[0];
    const float dy = centre[1] - door[1];
    const float dist = sqrtf(dx * dx + dy * dy);
    const float step = dist > kInsideDoor ? kInsideDoor / dist : 1.0f;
    out[0] = door[0] + dx * step;
    out[1] = door[1] + dy * step;
    out[2] = centre[2];
}

// Moves the player to target within the loaded area as walking does (ccPlayer::MapLoopAdjustPos):
// the world centre moves with the player, since terrain streaming and the freezing of distant
// objects follow it. The offset is taken in player space, so a wrapping field takes the short way.
void MovePlayer(float* target)
{
    sceVu0FVECTOR offset;
    ccTransPosW2P(offset, target);
    worldman->AddCenter(offset[0], offset[1]);
    plw.pw->pos[0] += offset[0];
    plw.pw->pos[1] += offset[1];
    plw.pw->W2MPos(plw.pw->pos, plw.pw->pos);
    // posP is the player's position in player space, which is centred on the player: always zero
    // for the player itself (the player's update moves pos by it each frame)
    ZERO_VECTOR(plw.pw->posP);
}

// Squared distance from the player in player space (the short way round a wrapping field)
float DistanceSq(float* pos)
{
    sceVu0FVECTOR offset;
    ccTransPosW2P(offset, pos);
    return offset[0] * offset[0] + offset[1] * offset[1];
}

// Unloaded portals have objFlag clear. Check the gimmick state instead.
bool IsClosedPortal(const ccEntryObj* obj)
{
    constexpr int kPortalGimmick = 15;
    if (obj->entParam.type == 1 && obj->entParam.id == kPortalGimmick) {
        return static_cast<const ccGimmick*>(obj)->actNum == 0;
    }
    return obj->entParam.type == 0 && obj->objFlag && !obj->condition.dead;
}

// Swaps the loaded dungeon room for another on this floor, as GotoNextRoom does (every room loaded
// on the floor is unloaded first)
void UnloadFloorRooms(DUNGEON* dungeon)
{
    for (int i = 0; i < dungeon->room.Height(); i++) {
        if (dungeon->room[dungeon->level][i]) {
            dungeon->room[dungeon->level][i]->HitDisable();
            dungeon->DeleteRoom(dungeon->level, i);
        }
    }
}

// A pending door expires if collision detection never consumes it.
bool doorEnterPending = false;
int doorEnterAge = 0;
constexpr int kDoorEnterFrames = 120;

// WORLD_MAN::Enter may end the calling thread. Trigger it from player collision.
// Some warp doors only exist in the room data.
void EnterThroughDoor(DUNGEON* dungeon, int here, int next)
{
    const auto& map = dungeon->realmap[dungeon->level];
    for (int x = 0; x < map.Width(); x++) {
        for (int y = 0; y < map.Height(); y++) {
            const MAP_INFO& cell = map[x][y];
            if (cell.here == here && cell.next == next && cell.d) {
                sceVu0FVECTOR door;
                sceVu0CopyVector(door, plw.pw->pos);
                door[0] = (x + 0.5f) * DUNGEON::kCellUnits;
                door[1] = (y + 0.5f) * DUNGEON::kCellUnits;
                MovePlayer(door);
                doorEnterPending = true;
                doorEnterAge = 0;
                return;
            }
        }
    }
    UnloadFloorRooms(dungeon);
    dungeon->SetRoom(dungeon->level, next);
    sceVu0FVECTOR arrive;
    RoomArrival(dungeon, dungeon->level, next, arrive);
    sceVu0CopyVector(worldman->position, arrive);
    game->ChangeScene(-2, -2, -2, -2, -2, next);
}

constexpr int kFieldPortals = 0;
constexpr int kScenePortals = 2;
constexpr int kThroughEventRooms = 8;
constexpr int kEveryCircle = 16;
constexpr int kPortalBusy = 3;
constexpr int kRoomStep = 2;

template <typename F> void For_Each_Portal(int which, F visit)
{
    const bool every_circle = which & kEveryCircle;
    const int kind = which & ~(kEveryCircle | kThroughEventRooms);
    const auto scan = [&](ccEntryObj* entry, int count) {
        for (int index = 0; index < count && entry; index++, entry = entry->next) {
            const bool scene = entry->entParam.entRoot == 0;
            if (scene ? kind == kFieldPortals : kind == kScenePortals) {
                continue;
            }
            if (every_circle ? !entry->condition.dead : IsClosedPortal(entry)) {
                visit(entry);
            }
        }
    };
    scan(g_entCtrl->mcHead, g_entCtrl->mcNum);
    if (!every_circle) {
        scan(g_entCtrl->gimHead, g_entCtrl->gimNum);
    }
}

// Rooms on the current floor joined by a door: the map's door cells, and each room's exits in the
// floor's room data (a story dungeon's doors may warp to a room elsewhere on the floor)
imoq::Vector<imoq::Vector<int> > FloorDoors(DUNGEON* dungeon)
{
    const int rooms = dungeon->NoRoom();
    imoq::Vector<imoq::Vector<int> > doors(rooms);
    const auto join = [&](int a, int b) {
        if (a >= 0 && b >= 0 && a < rooms && b < rooms && a != b && std::find(doors[a].begin(), doors[a].end(), b) == doors[a].end()) {
            doors[a].push_back(b);
            doors[b].push_back(a);
        }
    };
    const auto& map = dungeon->realmap[dungeon->level];
    for (int x = 0; x < map.Width(); x++) {
        for (int y = 0; y < map.Height(); y++) {
            join(map[x][y].here, map[x][y].next);
        }
    }
    for (const ROOMDATA& room : dungeon->roomdata) {
        if (room.floor != dungeon->level) {
            continue;
        }
        const int exits[] = { room.next0, room.next1, room.next2, room.next3 };
        for (int d = 0; d < std::ssize(exits); d++) {
            if (room.dirc & (1 << d)) {
                join(room.index, exits[d]);
            }
        }
    }
    return doors;
}

// Rooms on the current floor holding an event point: entering one starts its scene
imoq::Vector<bool> EventRooms(DUNGEON* dungeon)
{
    imoq::Vector<bool> event(dungeon->NoRoom(), false);
    for (int i = 0; i < std::ssize(eventMng->evPoint); i++) {
        const ccEvPoint* p = eventMng->GetEvPoint(i);
        if (p->evnum > 0 && p->floor == dungeon->level && p->block >= 0 && p->block < std::ssize(event)) {
            event[p->block] = true;
        }
    }
    return event;
}

// Breadth-first search returns the first door on the shortest allowed path.
int Next_Room(const imoq::Vector<imoq::Vector<int>>& doors, int here, const imoq::Vector<bool>& blocked, auto goal)
{
    imoq::Vector<int> first(doors.size(), -1);
    imoq::Vector<int> queue;
    first[here] = here;
    queue.push_back(here);
    for (int index = 0; index < std::ssize(queue); index++) {
        const int room = queue[index];
        for (const int next : doors[room]) {
            if (first[next] >= 0 || (!blocked.empty() && blocked[next])) {
                continue;
            }
            first[next] = room == here ? next : first[room];
            if (goal(next)) {
                return first[next];
            }
            queue.push_back(next);
        }
    }
    return -1;
}

int StepTowardRoom(DUNGEON* dungeon, int target)
{
    const int here = Current_Room(dungeon);
    if (here < 0 || here >= dungeon->NoRoom()) {
        return 0;
    }
    if (here == target) {
        return kResultOk;
    }

    // Avoid unrelated event rooms unless they are the only path.
    const auto doors = FloorDoors(dungeon);
    auto blocked = EventRooms(dungeon);
    blocked[target] = false;
    const auto reached = [target](int room) {
        return room == target;
    };
    int next = Next_Room(doors, here, blocked, reached);
    if (next < 0) {
        next = Next_Room(doors, here, {}, reached);
    }
    if (next < 0) {
        return 0;
    }
    EnterThroughDoor(dungeon, here, next);
    return kRoomStep;
}

bool GroundAt(float* pos)
{
    sceVu0FVECTOR top;
    sceVu0FVECTOR bottom;
    sceVu0CopyVector(top, pos);
    sceVu0CopyVector(bottom, pos);
    top[2] += 1500.0f;
    bottom[2] -= 500.0f;
    return ccHitCheckLM(top, bottom, 0xFFFFFFFF) != -1.0f;
}

// Stands the player beside target, close enough for a portal to open or a gimmick to be targeted,
// on whichever side has ground (one step along an axis can land past a wall, in the void)
void MoveBeside(float* target)
{
    constexpr float kBeside = 150.0f;
    constexpr float kSides[][2] = { { kBeside, 0.0f }, { -kBeside, 0.0f }, { 0.0f, kBeside }, { 0.0f, -kBeside } };
    sceVu0FVECTOR beside;
    for (const auto& side : kSides) {
        sceVu0CopyVector(beside, target);
        beside[0] += side[0];
        beside[1] += side[1];
        if (GroundAt(beside)) {
            MovePlayer(beside);
            return;
        }
    }
    sceVu0CopyVector(beside, target); // no side has ground: the target's own spot
    MovePlayer(beside);
}

// Scene portals may carry the block that was loaded when they spawned.
int PortalRoom(DUNGEON* dungeon, ccEntryObj* obj)
{
    const int room = RoomAt(dungeon, obj->pos);
    return room >= 0 ? room : obj->entParam.block;
}

int GotoDungeonPortal(DUNGEON* dungeon, int which)
{
    const int here = Current_Room(dungeon);
    if (here < 0 || here >= dungeon->NoRoom()) {
        return 0;
    }
    imoq::Vector<ccEntryObj*> portals(dungeon->NoRoom(), nullptr);
    For_Each_Portal(which, [&](ccEntryObj* entry) {
        // Scattered circles have no assigned floor.
        if (entry->entParam.floor >= 0 && entry->entParam.floor != dungeon->level) {
            return;
        }
        const int room = PortalRoom(dungeon, entry);
        if (room >= 0 && room < std::ssize(portals) && !portals[room]) {
            portals[room] = entry;
        }
    });
    if (portals[here]) {
        MoveBeside(portals[here]->pos);
        return kResultOk;
    }

    imoq::Vector<bool> blocked;
    if (!(which & kThroughEventRooms)) {
        blocked = EventRooms(dungeon);
    }
    const int next = Next_Room(FloorDoors(dungeon), here, blocked, [&](int room) {
        return portals[room] != nullptr;
    });
    if (next < 0) {
        return 0;
    }
    EnterThroughDoor(dungeon, here, next);
    return kRoomStep;
}

int GotoPortal(int which)
{
    if (!g_entCtrl) {
        return 0;
    }
    if (!PlayerFree()) {
        return kPortalBusy; // a message or menu is up: try again
    }
    if (game->GetArea() == 2) {
        return GotoDungeonPortal(worldman->dungeon[game->GetDungeon()], which);
    }
    ccEntryObj* best = 0;
    float bestDist = 0.0f;
    For_Each_Portal(which, [&](ccEntryObj* obj) {
        const float dist = DistanceSq(obj->pos);
        if (!best || dist < bestDist) {
            best = obj;
            bestDist = dist;
        }
    });
    if (!best) {
        return 0;
    }
    MoveBeside(best->pos);
    return kResultOk;
}

// Story actions (see TestCommand); each mirrors the game's menu for the same choice

int TalkTo(int type, int code)
{
    // The action button on the targeted character: an event that registered the target takes it
    ccChar* target = ccCheckTargetTypeId(1 << type, code);
    if (!target || !plw.pw) {
        return 0;
    }
    cmndTarget = target;
    return eventMng->CheckOperate(9, 0) ? 2 : kResultOk;
}

void ThreadPartyAdd(ccTscb* tscb)
{
    // As the party menu's join thread: loading the member needs a thread of its own
    tscb->mask |= 0x12;
    tscb->name = "TEST PARTY ADD";
    ccPartyManager.AddMember(tscb->param[1]);
    tscb->param[0] = 0;
    for (;;) {
        tscb->Breath(1);
    }
}

// The join thread of the last Member Address invite. The party menu loads one member at a time;
// two joins loading at once deadlock the file loader, so another waits until this one is done.
ccTscb* memberJoin = 0;

int AddMember(int id)
{
    // Member Address: an address the player holds, a free party slot, someone not already along
    if (memberJoin) {
        if (memberJoin->param[0]) {
            return kPortalBusy; // the previous invite is still loading its member
        }
        ccDeleteThread(memberJoin);
        memberJoin = 0;
    }
    if (id > 0 && id < 32 && ccPartyManager.CheckMemberID(id) != -1) {
        return kResultOk; // already along (a party stays together through a story's return to town)
    }
    if (id <= 0 || id >= 32 || !(saveData->partyMemberCall & (1 << id)) || ccPartyManager.GetNum() >= imoq::kActivePartyMax) {
        return 0;
    }
    memberJoin = ccStartThread(reinterpret_cast<void (*)(void*)>(ThreadPartyAdd), 0x22, 0x1000);
    memberJoin->SetParam(0, 1);
    memberJoin->SetParam(1, id);
    return kResultOk;
}

constexpr int kChestApproach = 2;

// The menu the action button opens on a gimmick of each type (gamectrl.cpp's action button)
int GimmickMenu(int type)
{
    switch (type) {
    case 0x4000:
        return kMenuItemBox;
    case 0x10000:
        return kMenuItemObj;
    case 0x40000:
        return kMenuSymbol;
    case 0x100000:
        return kMenuItemIdol;
    case 0x200000:
        return kMenuTimeIdol;
    default:
        return -1;
    }
}

// The action button on `target`: it becomes the held target first, so events see it; when an
// event takes the action, the previous target comes back. Returns whether the action was free
bool PressActionOn(ccChar* target)
{
    ccChar* const previous = cmndTarget;
    const int previousFix = cmndTargetFix;
    cmndTarget = target;
    cmndTargetFix = 1;
    if (eventMng->CheckOperate(9, 0)) {
        return true;
    }
    cmndTarget = previous;
    cmndTargetFix = previousFix;
    return false;
}

int OpenGimmick(int type)
{
    // The action button on the nearest unused gimmick of this type (an item box, a dungeon's statue)
    const int menu = GimmickMenu(type);
    if (game->GetStatus() != 5 || !g_entCtrl || menu < 0) {
        return 0;
    }
    if (!PlayerFree()) {
        return kPortalBusy;
    }
    ccEntryObj* best = 0;
    float bestDist = 0.0f;
    ccEntryObj* obj = g_entCtrl->gimHead;
    for (int i = 0; i < g_entCtrl->gimNum && obj; i++, obj = obj->next) {
        if (!obj->objFlag || !(obj->base->type & type) || static_cast<const ccGimmick*>(obj)->actNum >= 2) {
            continue;
        }
        const float dist = DistanceSq(obj->pos);
        if (!best || dist < bestDist) {
            best = obj;
            bestDist = dist;
        }
    }
    if (!best) {
        return 0;
    }
    if (!ccCheckTarget(best)) {
        // A gimmick becomes a target once the player has been near it: walk up first (result 2)
        MoveBeside(best->pos);
        return kChestApproach;
    }
    // Target it (held, or the nearest target, a party member beside Kite, replaces it) before the
    // action button goes to the events: they see the gimmick, not whoever was targeted
    if (!PressActionOn(best)) {
        return 0;
    }
    ccMenu->openReqNum = kMenuOpenNoWindow | menu;
    ccMenu->mode = 1;
    ccMenu->firstTime = 1;
    return kResultOk;
}

// The action button on a character target (type << 16 | code, as TalkTo): when no event takes it,
// the menu the player's action button opens (gamectrl.cpp): a party member's (Talk, Trade, Present)
// or a shop's (Talk, Buy, Sell)
int ActionButton(int type, int code)
{
    if (game->GetStatus() != 5 || !plw.pw || !ccMenu) {
        return 0;
    }
    if (!PlayerFree()) {
        return kPortalBusy;
    }
    ccChar* target = ccCheckTargetTypeId(1 << type, code);
    if (!target) {
        return 0;
    }
    const int kind = target->GetBaseParam()->type;
    int menu;
    int mode = 1;
    if (kind & 0x6) {
        menu = kMenuSpc;
        mode = game->area == 0 ? 1 : 0;
    }
    else if (kind & 0x8) {
        menu = kMenuPc;
    }
    else if (kind & 0x10) {
        menu = kMenuNpc;
    }
    else if (kind & 0xD00) {
        menu = kMenuVender;
    }
    else {
        return 0;
    }
    if (!PressActionOn(target)) {
        return 0;
    }
    ccMenu->openReqNum = menu;
    ccMenu->mode = mode;
    ccMenu->firstTime = 1;
    return kResultOk;
}

// Whether some town's shop sells this item (category << 16 | id): one the player can buy back
bool SoldInAShop(int code)
{
    for (int shop : { 0x400, 0x100, 0x800 }) {
        for (int server = 0; server < imoq::kServerCount; server++) {
            const int* stock = ccGetShopStock(volumeNum, server, shop);
            for (int i = 0; i < ShopStockSlots && stock[i] >= 0; i++) {
                if (stock[i] == code) {
                    return true;
                }
            }
        }
    }
    return false;
}

int MakeRoom(int slots, bool anyEquipment)
{
    const std::span<ccItemList> bag(saveData->GetItemList(0), imoq::kSpcInventoryMax);
    const auto empty = [&] {
        return static_cast<int>(std::count_if(bag.begin(), bag.end(), [](const ccItemList& it) { return it.id < 0 && it.category < 0; }));
    };
    // Leave space for new drops in nearly full stacks.
    for (ccItemList& it : bag) {
        if (it.id >= 0 && it.category >= 0 && it.category != 15 && it.num >= 90) {
            saveData->DelItem(0, it.category, it.id, it.num - 50);
        }
    }
    while (empty() < slots) {
        ccItemList* cheapest = nullptr;
        for (ccItemList& it : bag) {
            if (it.id >= 0 && SoldInAShop(it.category << 16 | it.id)
                && (!cheapest || ccGetItemPrice(it.category, it.id) < ccGetItemPrice(cheapest->category, cheapest->id))) {
                cheapest = &it;
            }
        }
        if (!cheapest && anyEquipment) {
            // Discard cheap equipment only when requested. Keep story items.
            for (ccItemList& it : bag) {
                if (it.id >= 0 && it.category >= 0 && it.category < 10
                    && (!cheapest || ccGetItemPrice(it.category, it.id) < ccGetItemPrice(cheapest->category, cheapest->id))) {
                    cheapest = &it;
                }
            }
        }
        if (!cheapest) {
            break;
        }
        saveData->DelItem(0, cheapest->category, cheapest->id, cheapest->num);
    }
    return empty();
}

// Whether the open pickup window (GetItemMenu) will leave its find: Kite already holds 99 of it
// (step 10 on), or the bag has no slot for a new kind (step 20 on: the exchange question)
int ItemWindowRefuses()
{
    if (!ccMenu || !saveData) {
        return 0;
    }
    const int t = ccMenu->CheckMenuType();
    if (t == kMenuReplaceItem) {
        return 1;
    }
    if (t != kMenuGetItem) {
        return 0;
    }
    if (ccMenu->proccess >= 10) {
        return 1;
    }
    const int ca = ccMenu->itemNum >> 16, id = ccMenu->itemNum & 0xFFFF;
    if (ca == 15) {
        return saveData->GetImpItemList()[id] >= 99 ? 1 : 0;
    }
    const int num = saveData->GetItemNum(0, ca, id);
    return num >= 99 || (num <= 0 && saveData->GetItemSlot(0) < 0) ? 1 : 0;
}

// The party menu's dismiss: member id leaves the party
int RemoveMember(int id)
{
    if (game->GetStatus() != 5 || !PlayerFree() || id <= 0) {
        return 0;
    }
    const int slot = ccPartyManager.CheckMemberID(id);
    if (slot <= 0) {
        return 0;
    }
    ccPartyManager.DelMember(slot);
    return kResultOk;
}

constexpr int kGateHackMenu = 2;
bool gateHackFill = false; // TestCommand::FillGateHack, for the gate hack menu's loop (ccTestTakeGateHackFill)

int ChaosGate(int w0, int w1, int w2)
{
    // The Chaos Gate menu's word entry: events see the words and may refuse; an unhacked protected
    // area opens the gate hack menu (result 2: the player confirms it there); otherwise the party
    // transfers
    if (game->GetArea() != 0) {
        return 0;
    }
    worldman->SimGenerateCode(w0, w1, w2);
    if (!eventMng->CheckAreaCode(w0, w1, w2)) {
        return 0;
    }
    if (worldman->GetEventAreaNumber()) {
        EVENTAREA_INFO* info = worldman->GetEventAreaInfo();
        const bool broken = saveData->protectArea[info->code / 32] & (1 << (info->code % 32));
        if (!broken && info->server == game->GetServer() && (info->protect[1] || info->protect[3] || info->protect[5] || info->protect[7])) {
            // As the gate menu's ChangeMenu(kMenuGtHack): the hack menu transfers with temp's words
            ccMenu->temp[0] = w0;
            ccMenu->temp[1] = w1;
            ccMenu->temp[2] = w2;
            ccMenu->openReqNum = kMenuGtHack;
            ccMenu->mode = 0;
            ccMenu->firstTime = 1;
            return kGateHackMenu;
        }
    }
    ccSpcManager.DeleteNoPartyMember();
    if (!worldman->GetEventAreaNumber()) {
        saveData->SetGateRecord(game->GetServer(), w0 * 1000000 + w1 * 1000 + w2);
    }
    saveData->areaCount = std::min(saveData->areaCount + 1, 10000);
    worldman->SetGenerateCode(w0, w1, w2);
    return kResultOk;
}

// WORLD_MAN::GetFieldType of an area built as a dungeon: dungeon 0 stands in for the field
constexpr int kDungeonField = 4;

// As the stairs do (DUNGEON::GotoNextRoom): hide the minimap through the floor change, and have its
// next draw repaint the whole texture for the new floor (BlitMiniMap(true)). Without it the old
// floor's pixels stay, and each floor's map is drawn over the last.
void ResetMiniMap(DUNGEON* dungeon)
{
    dungeon->mapHideFlag = 1;
    if (ccMenu) {
        SetMapStatus(3, ccMenu);
    }
}

int Descend()
{
    if (!PlayerFree()) {
        return 0;
    }
    // As DUNGEON::GotoNextRoom from the down-stair room, then the world manager's floor change
    DUNGEON* dungeon = worldman->dungeon[game->GetDungeon()];
    if (!dungeon || game->GetArea() != 2 || LoadedRoom(dungeon) < 0) {
        return 0;
    }
    if (worldman->GetFieldType() == kDungeonField && game->GetDungeon() == 0) {
        // An area built as a dungeon (Dying Madness Haunted Land): its down stairs lead into
        // dungeon 1, as WORLD_MAN::Enter does for them
        UnloadFloorRooms(dungeon);
        worldman->entryFlag[1] = 0;
        worldman->lastRoom = game->GetBlock();
        game->ChangeScene(2, -2, -2, 1, 0, 0);
        return kResultOk;
    }
    // The bottom floor has no down-stair room; refuse before unloading anything (maxFloor alone can
    // count a floor the area's layout does not have)
    if (dungeon->level + 1 >= dungeon->maxFloor || dungeon->DownRoom[dungeon->level] == dungeon->NoRoom()) {
        return 0;
    }
    const int level = dungeon->level;
    UnloadFloorRooms(dungeon); // every room loaded on this floor, not just one
    sceVu0CopyVector(worldman->position, dungeon->startpos[level + 1][0]);
    dungeon->SetRoom(level + 1, dungeon->UpRoom[level + 1]);
    dungeon->level++;
    ResetMiniMap(dungeon);
    game->ChangeScene(2, -2, -2, -2, dungeon->level, 0);
    return kResultOk;
}

// Stands the player on event marker num, where the "near marker" condition looks
int GotoMarker(int num)
{
    if (!PlayerFree()) {
        return 0;
    }
    sceVu0FVECTOR pos;
    if (game->GetStatus() != 5 || !plw.pw || !ccEventMarkerPos(num, pos)) {
        return 0;
    }
    MovePlayer(pos);
    return kResultOk;
}

int Ascend()
{
    if (!PlayerFree()) {
        return 0;
    }
    // As DUNGEON::GotoNextRoom from the up-stair room, then the world manager's floor change
    DUNGEON* dungeon = worldman->dungeon[game->GetDungeon()];
    if (!dungeon || game->GetArea() != 2 || dungeon->level == 0 || LoadedRoom(dungeon) < 0) {
        return 0;
    }
    const int level = dungeon->level;
    UnloadFloorRooms(dungeon); // every room loaded on this floor, not just one
    sceVu0CopyVector(worldman->position, dungeon->startpos[level - 1][1]);
    dungeon->SetRoom(level - 1, dungeon->DownRoom[level - 1]);
    dungeon->level--;
    ResetMiniMap(dungeon);
    game->ChangeScene(2, -2, -2, -2, dungeon->level, dungeon->GetDownRoom());
    return kResultOk;
}

constexpr int kAttackBusy = 2;

int Attack()
{
    if (!PlayerFree()) {
        return kAttackBusy; // a message or menu is up: try again
    }
    // The action button on an enemy: a normal attack (skill 1) held on that target
    ccChar* best = 0;
    float bestDist = 0.0f;
    for (ccChar* c = cmndEneRoot; c; c = c->cmndLink) {
        if (c->condition.dead || !(c->base->type & 0xE0) || InactiveEntry(c) || !InPlayersRoom(c)) {
            continue;
        }
        const float dx = c->pos[0] - plw.pw->pos[0];
        const float dy = c->pos[1] - plw.pw->pos[1];
        if (!best || dx * dx + dy * dy < bestDist) {
            best = c;
            bestDist = dx * dx + dy * dy;
        }
    }
    if (!best) {
        return 0;
    }
    if (ccSkillCheck(plw.pw)) {
        return kAttackBusy; // an enemy is there, but the player is still in the last attack
    }
    cmndTarget = best;
    cmndTargetFix = 1;
    ccSkillRequest(plw.pw, best, 1);
    ccMenu->plAttack = 1;
    swingCount = best == swingTarget ? swingCount + 1 : 1;
    swingTarget = best;
    return kResultOk;
}

// FinishTutorialMenu, carried out by the menu thread (ccTestMenuFrame)
enum class TutorialFinish {
    Idle,
    Requested,
    Joining, // Orca is being added (the party tutorial's join thread)
};
TutorialFinish tutorialFinish = TutorialFinish::Idle;
ccTscb* tutorialJoin = 0;
constexpr int kTutorialPartner = 2; // Orca: the party tutorial invites him (PartyInMenuT faceNum)

bool PartyTutorialMenu(int menu)
{
    return menu == kMenuPersonalT || menu == kMenuPartyT || menu == kMenuPartyInT;
}

bool TutorialMenu(int menu)
{
    switch (menu) {
    case kMenuGateT:
    case kMenuGtNewT:
    case kMenuPersonalTS:
    case kMenuSkillT:
    case kMenuTargetT:
    case kMenuChatT:
    case kMenuItemBoxT:
    case kMenuItemBoxT2:
        return true;
    default:
        return PartyTutorialMenu(menu);
    }
}

int FinishTutorialMenu()
{
    if (!ccMenu || !TutorialMenu(ccMenu->menu) || tutorialFinish != TutorialFinish::Idle) {
        return 0;
    }
    tutorialFinish = TutorialFinish::Requested;
    return kResultOk;
}

constexpr int kLiaFail = 4;
constexpr int kLiaFailOverrun = 5;

int ChangeServer(int town)
{
    // Chaos Gate "Other Servers" (operation 16): an unlocked town other than this one
    if (game->GetArea() != 0 || town < 0 || town >= 16 || town == game->town || !(saveData->townMoveFlag & (1 << town)) || !eventMng->CheckOperate(16, 0)) {
        return 0;
    }
    ccSpcManager.DeleteNoPartyMember();
    // As the server menu: while Vol. 4's opening holds event status 51, Lia Fail is its overrun
    // copy (town 5)
    if (town == kLiaFail && saveData->eventStatus[51]) {
        town = kLiaFailOverrun;
    }
    game->ChangeArea(0, town);
    return kResultOk;
}

// Every frame from the scene loop: once the drain menu is up the world is frozen, and a DataDrain
// target may hold still
void ApplyPendingDrain()
{
    if (doorEnterPending && ++doorEnterAge > kDoorEnterFrames) {
        doorEnterPending = false;
    }
    if (pendingDrainTarget && ccMenu && ccMenu->menu == kMenuDataDrain) {
        pendingDrainTarget->EntryAffect(plw.pw, 13, 0, 0, 0);
        pendingDrainTarget = 0;
    }
}

int RunWorldCommand(imoq::TestCommand command, int arg)
{
    switch (command) {
    case imoq::TestCommand::EnterDungeon:
        // Touching the field's door: its dungeon, or in a field built from blocks (Hidden Forbidden
        // Holy Ground) the other block
        if (game->GetArea() != 1 || !plw.pw) {
            return 0;
        }
        worldman->Enter(plw.pw->pos);
        return kResultOk;
    case imoq::TestCommand::GotoRoom: {
        // Walks room by room through the doors: 2 after each step, 1 once in room arg
        if (!PlayerFree()) {
            return 0;
        }
        DUNGEON* dungeon = worldman->dungeon[game->GetDungeon()];
        if (!dungeon || game->GetArea() != 2 || !RoomExists(dungeon, dungeon->level, arg)) {
            return 0;
        }
        return StepTowardRoom(dungeon, arg);
    }
    case imoq::TestCommand::TalkTo:
        return TalkTo(arg >> 16, arg & 0xFFFF);
    case imoq::TestCommand::ActionButton:
        return ActionButton(arg >> 16, arg & 0xFFFF);
    case imoq::TestCommand::MakeRoom:
        if (arg & 0x20000) {
            return ItemWindowRefuses();
        }
        return MakeRoom(arg & 0xFFFF, arg & 0x10000);
    case imoq::TestCommand::AddMember:
        return AddMember(arg);
    case imoq::TestCommand::ChaosGate:
        return ChaosGate(arg & 0x3FF, (arg >> 10) & 0x3FF, (arg >> 20) & 0x3FF);
    case imoq::TestCommand::Descend:
        return Descend();
    case imoq::TestCommand::Attack:
        return Attack();
    case imoq::TestCommand::ChangeServer:
        return ChangeServer(arg);
    case imoq::TestCommand::FinishTutorialMenu:
        return FinishTutorialMenu();
    case imoq::TestCommand::OpenGimmick:
        return OpenGimmick(arg);
    case imoq::TestCommand::RemoveMember:
        return RemoveMember(arg);
    case imoq::TestCommand::FillGateHack:
        // Carried out by the gate hack menu's own loop, which takes the request
        if (!ccMenu || ccMenu->menu != kMenuGtHack) {
            return 0;
        }
        gateHackFill = true;
        return kResultOk;
    case imoq::TestCommand::GotoMarker:
        return GotoMarker(arg);
    case imoq::TestCommand::GotoGlyph: {
        sceVu0FVECTOR pos;
        if (!PlayerFree() || !plw.pw || !ccKyvia04LitGlyph(pos)) {
            return 0;
        }
        MovePlayer(pos);
        return kResultOk;
    }
    case imoq::TestCommand::Ascend:
        return Ascend();
    case imoq::TestCommand::GotoPortal:
        return GotoPortal(arg);
    case imoq::TestCommand::DataDrain:
        return StartDataDrain();
    default:
        return 0;
    }
}

constexpr imoq::TestWorldHooks worldHooks = { RunWorldCommand, ApplyPendingDrain };

[[maybe_unused]] const bool worldHooksRegistered = (ccTestWorld = &worldHooks, true);

} // namespace

void ccTestMenuFrame()
{
    switch (tutorialFinish) {
    case TutorialFinish::Idle:
        break;
    case TutorialFinish::Requested:
        if (!TutorialMenu(ccMenu->menu)) {
            tutorialFinish = TutorialFinish::Idle;
        }
        else if (PartyTutorialMenu(ccMenu->menu) && ccPartyManager.CheckMemberID(kTutorialPartner) == -1) {
            // As PartyInMenuT: the join thread adds Orca, then the menu shows his face and closes
            tutorialJoin = ccStartThread(reinterpret_cast<void (*)(void*)>(ThreadPartyAdd), 0x22, 0x1000);
            tutorialJoin->SetParam(0, 1);
            tutorialJoin->SetParam(1, kTutorialPartner);
            tutorialFinish = TutorialFinish::Joining;
        }
        else {
            ccMenu->CloseMenu();
            tutorialFinish = TutorialFinish::Idle;
        }
        break;
    case TutorialFinish::Joining:
        if (!tutorialJoin->param[0]) {
            ccDeleteThread(tutorialJoin);
            tutorialJoin = 0;
            ccMenu->SetMenuFace(kTutorialPartner);
            ccMenu->CloseMenu();
            tutorialFinish = TutorialFinish::Idle;
        }
        break;
    }
}

bool ccTestTakeGateHackFill()
{
    const bool requested = gateHackFill;
    gateHackFill = false;
    return requested;
}

bool ccTestTakeDoorEnter()
{
    const bool pending = doorEnterPending;
    doorEnterPending = false;
    return pending;
}
