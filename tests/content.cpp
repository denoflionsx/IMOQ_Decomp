#include <cassert>
#include <cstdint>
#include <utility>
#include "source/inventory.h"
#include "system/animation_bindings.h"
#include "system/search_result.h"

struct alignas(64) Tracked {
    static inline int alive = 0;
    int value;
    explicit Tracked(int n) : value(n) { ++alive; }
    Tracked(const Tracked& other) : Tracked(other.value) {}
    Tracked(Tracked&& other) noexcept : Tracked(std::exchange(other.value, -1)) {}
    Tracked& operator=(const Tracked&) = default;
    ~Tracked() { --alive; }
};

static void CheckVector()
{
    imoq::Vector<Tracked> list;
    list.emplace_back(17);
    list.push_back(list[0]);
    list.resize(12, list[0]);
    list.insert(list.begin() + 1, 20, list.back());
    assert(reinterpret_cast<std::uintptr_t>(list.data()) % alignof(Tracked) == 0);
    assert(Tracked::alive == 32);
    for (const auto& entry : list) {
        assert(entry.value == 17);
    }
    list.erase(list.begin(), list.begin() + 29);
    auto copy = list;
    list = std::move(copy);
    assert(list.size() == 3 && copy.empty() && Tracked::alive == 3);
}

static void CheckInventory()
{
    ccItemList bag[] = { { 73, 11, 2 }, { -1, -1, 0 }, { 5, 0, 99 }, { -1, -1, 0 } };
    ccAddInventoryItem(bag, 10, 25, 70);
    assert(bag[0].category == 10 && bag[0].id == 25);
    assert(bag[1].category == 11 && bag[1].id == 73);
    assert(bag[2].category == 0 && bag[3].id == -1);
    ccAddInventoryItem(bag, 10, 25, 75);
    assert(bag[0].num == 99);
    ccAddInventoryItem(bag, 10, 1, 1);
    ccAddInventoryItem(bag, 0, 2, 1);
    assert(bag[0].id == 1 && bag[1].id == 25 && bag[3].id == 5);
    ccAddInventoryItem(bag, 11, 73, 3);
    assert(bag[2].num == 5);
}

static void CheckSceneBindings()
{
    constexpr unsigned int count = 40000;
    AnimationSlots slots(count + 1);
    for (unsigned int i = 0; i < count; ++i) {
        assert(slots.Get(count - i) == i);
    }
    assert(slots.Get(1) == count - 1 && slots.Find(count) == 0);
    assert(slots.Find(0) == -1 && slots.entries.size() == count);

    ccAnmModifyMat material { "test", {} };
    ccSubstSearchResult result;
    imoq::Vector<unsigned int> objects(count);
    for (auto& object : objects) {
        result.SetTbl(&object, 7);
    }
    for (unsigned int i = 0; i < 65; ++i) {
        auto* substitute = reinterpret_cast<ccMaterial*>(&objects[i]);
        material.Bind(substitute);
        material.Bind(substitute);
    }
    result.SetTbl(&objects.back(), 8);
    assert(result.entries.size() == count && result.entries.back().ccstag == 7);
    assert(material.substitutes.size() == 65);
}

int main()
{
    CheckVector();
    assert(Tracked::alive == 0);
    CheckInventory();
    CheckSceneBindings();
}
