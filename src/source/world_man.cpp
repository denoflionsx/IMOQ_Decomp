#line 2 "D:\\usr\\RpgUS\\prog\\source\\world_man.cpp"
#include "source/world_man.h"
#include "system/fade.h"

#include "source/eventarea.h"
#include "source/area01.h"
#include "source/area02.h"
#include "source/area03.h"
#include "source/area04.h"
#include "source/area05.h"
#include "source/area06.h"
#include "source/area07.h"
#include "source/areab0.h"
#include "source/areabk0.h"
#include "source/ccSaveData.h"
#include "source/event.h"
#include "source/filelib.h"
#include "source/mother.h"
#include "source/roottown.h"
#include "source/town01.h"
#include "source/town02.h"
#include "source/town03.h"
#include "source/town04.h"
#include "source/town05.h"
#ifndef VERSION_JP
#include "source/town06.h"
#endif
#include "source/vector.h"

#include "system/libcc3d.h"
#include "system/libccs.h"
#include "system/shadow.h"
#include "system/syslayer.h"
#include "system/system.h"
#include "system/thread.h"
#include "system/thread_cleanup.h"

#include "cchalt.h"
#include "string.h"

struct EVENTAREACCS {
    int code;
    char* ccsname;
};
struct FIELD_INFO {
    char* ccsname;
    char* backname;
    char bgmax;
};
#ifdef VERSION_JP
extern EVENTAREACCS eventAreaCCS[20];
#else
extern EVENTAREACCS eventAreaCCS[21];
#endif
extern FIELD_INFO FIELDINFO[11], FIELDINFO2[11];

#ifdef VERSION_JP
// 0xFF keeps the rolled value; dungeonSize uses 0
WORDPARAM word_a1[] = {
    { "萌え立つ", 0, 900, 0xFF, 0, 0xFF, 0xFF, 1, 1, 0xFF, 0xFF, 0xFF }, // Bursting
    { "隠されし", 1, 900, 0xFF, 0, 0xFF, 0xFF, 0, 1, 0xFF, 0xFF, 0xFF }, // Hidden
    { "茫漠たる", 2, 900, 0xFF, 0, 0xFF, 0xFF, 1, 2, 0xFF, 0xFF, 0xFF }, // Expansive
    { "果てなき", 3, 900, 0xFF, 0, 0xFF, 0xFF, 2, 2, 0xFF, 0xFF, 0xFF }, // Boundless
    { "閉ざされし", 4, 900, 0xFF, 0, 0xFF, 0xFF, 1, 3, 0xFF, 0xFF, 0xFF }, // Closed
    { "静穏なる", 5, 900, 0xFF, 0, 0xFF, 0xFF, 0, 3, 0xFF, 0xFF, 0xFF }, // Quiet
    { "豊穣なる", 6, 900, 0xFF, 0, 0xFF, 0xFF, 2, 3, 0xFF, 0xFF, 0xFF }, // Plenteous
    { "瓦解せる", 7, 900, 0xFF, 0, 0xFF, 0xFF, 1, 4, 0xFF, 0xFF, 0xFF }, // Collapsed
    { "呪われし", 8, 900, 0xFF, 0, 0xFF, 0xFF, 0, 4, 0xFF, 0xFF, 0xFF }, // Cursed
    { "埋もれし", 9, 900, 0xFF, 0, 0xFF, 0xFF, 2, 4, 0xFF, 0xFF, 0xFF }, // Buried
    { "孤立せる", 10, 900, 0xFF, 0, 0xFF, 0xFF, 0, 5, 0xFF, 0xFF, 0xFF }, // Lonely
    { "大いなる", 11, 900, 0xFF, 0, 0xFF, 0xFF, 1, 5, 0xFF, 0xFF, 0xFF }, // Great
    { "選ばれし", 12, 900, 0xFF, 0, 0xFF, 0xFF, 2, 5, 0xFF, 0xFF, 0xFF }, // Chosen
    { "露見せる", 116, 300, 0xFF, 0, 0, 2, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Discovered
    { "心なき", 117, 300, 0xFF, 0, 1, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Indiscreet
    { "鼻曲がる", 118, 300, 0xFF, 0, 2, 1, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Putrid
    { "忌まわしき", 119, 300, 0xFF, 0, 3, 2, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Hideous
    { "柔らかき", 120, 300, 0xFF, 0, 4, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Soft
    { "美しき", 121, 300, 0xFF, 0, 5, 1, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Beautiful
    { "激怒する", 122, 300, 0xFF, 0, 6, 2, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Raging
    { "ざわめく", 123, 300, 0xFF, 0, 7, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Noisy
    { "犬踊る", 124, 300, 0xFF, 0, 4, 1, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Dog Dancing
    { "拒絶する", 125, 300, 0xFF, 0, 5, 2, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Rejecting
    { "午睡する", 126, 300, 0xFF, 0, 0, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Sleepy
    { "沈みゆく", 127, 300, 0xFF, 0, 1, 1, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Sinking
    { "欲深き", 128, 300, 0xFF, 0, 2, 2, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Greedy
    { "悩ましき", 129, 300, 0xFF, 0, 3, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Voluptuous
    { "疎ましき", 130, 300, 0xFF, 0, 4, 1, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Detestable
    { "時きざむ", 131, 999, 0xFF, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Chronicling
};

WORDPARAM word_b1[] = {
    { "過越しの", 13, 850, 0xFF, 0, 0xFF, 0xFF, 0xFF, 0xFF, -10, -10, 0xFF }, // Passed Over
    { "禁断の", 14, 850, 0xFF, 0, 0xFF, 0xFF, 0xFF, 0xFF, -8, -8, 0xFF }, // Forbidden
    { "騒霊の", 15, 850, 0xFF, 0, 0xFF, 0xFF, 0xFF, 0xFF, -6, -6, 0xFF }, // Haunted
    { "大罪の", 16, 850, 0xFF, 0, 0xFF, 0xFF, 0xFF, 0xFF, -4, -4, 0xFF }, // Corrupted
    { "忘却の", 17, 850, 0xFF, 0, 0xFF, 0xFF, 0xFF, 0xFF, -2, -2, 0xFF }, // Oblivious
    { "久遠の", 18, 850, 0xFF, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Eternal
    { "微笑の", 19, 850, 0xFF, 0, 0xFF, 0xFF, 0xFF, 0xFF, 2, 2, 0xFF }, // Smiling
    { "刹那の", 20, 850, 0xFF, 0, 0xFF, 0xFF, 0xFF, 0xFF, 4, 4, 0xFF }, // Momentary
    { "失意の", 21, 850, 0xFF, 0, 0xFF, 0xFF, 0xFF, 0xFF, 6, 6, 0xFF }, // Despaired
    { "異教の", 22, 850, 0xFF, 0, 0xFF, 0xFF, 0xFF, 0xFF, 7, 7, 0xFF }, // Pagan
    { "沈黙の", 23, 850, 0xFF, 0, 0xFF, 0xFF, 0xFF, 0xFF, 8, 8, 0xFF }, // Silent
    { "最果ての", 24, 850, 0xFF, 0, 0xFF, 0xFF, 0xFF, 0xFF, 9, 9, 0xFF }, // Distant
    { "絶望の", 25, 850, 0xFF, 0, 0xFF, 0xFF, 0xFF, 0xFF, 10, 10, 0xFF }, // Hopeless
    { "原初の", 132, 250, 0, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 1 }, // Primitive
    { "過食の", 133, 250, 1, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 2 }, // Gluttonous
    { "沸血の", 134, 250, 2, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0 }, // Hot-blooded
    { "破壊者の", 135, 250, 3, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 1 }, // Destroyer's
    { "孤高の", 136, 250, 4, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 2 }, // Solitary
    { "誰がための", 137, 250, 5, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0 }, // Someone's
    { "彼女の", 138, 250, 6, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 1 }, // Her
    { "掟の", 139, 250, 7, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 2 }, // Law's
    { "魔除けの", 140, 250, 8, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0 }, // Talisman
    { "橙色の", 141, 250, 9, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 1 }, // Orange
    { "臓器売りの", 142, 250, 10, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 2 }, // Organ Market
    { "苦悶の", 143, 250, 0, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0 }, // Agonizing
    { "地熱の", 144, 250, 1, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 1 }, // Geothermal
    { "金色の", 145, 250, 2, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 2 }, // Golden
    { "情熱の", 296, 250, 3, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0 }, // Passionate
};

WORDPARAM word_c1[] = {
    { "碧野", 26, 800, 10, 0, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Aqua Field
    { "聖域", 27, 800, 5, 0, 3, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Holy Ground
    { "沙海", 28, 800, 3, 0, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Sea of Sand
    { "累壁", 29, 800, 7, 0, 3, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Fort Walls
    { "双丘", 30, 800, 10, 0, 6, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Twin Hills
    { "白魔", 31, 800, 6, 0, 2, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // White Devil
    { "菌糸", 32, 800, 9, 0, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Hypha
    { "螺旋", 33, 800, 7, 0, 4, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Spiral
    { "楽園", 34, 800, 8, 0, 3, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Paradise
    { "熱砂", 35, 800, 2, 0, 1, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Fiery Sands
    { "大蓋", 36, 800, 0, 0, 2, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Great Seal
    { "沃土", 37, 800, 8, 0, 4, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Fertile Land
    { "虚無", 38, 800, 7, 0, 3, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Nothingness
    { "旋律", 146, 200, 0xFF, 6, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Melody
    { "残留思念", 147, 200, 0xFF, 7, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Remnant
    { "進軍", 148, 200, 0xFF, 8, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // March
    { "巨人", 149, 200, 0xFF, 9, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Giant
    { "試金石", 150, 200, 0xFF, 10, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Touchstone
    { "陽鬼", 151, 200, 0xFF, 1, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Sunny Demon
    { "使い魔", 152, 200, 0xFF, 2, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Messenger
    { "香り", 153, 200, 0xFF, 3, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Scent
    { "新事実", 154, 200, 0xFF, 4, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // New Truth
    { "門", 155, 200, 0xFF, 5, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Gate
    { "巡礼", 156, 200, 0xFF, 6, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Pilgrimage
    { "処刑場", 157, 200, 0xFF, 7, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Scaffold
    { "遠雷", 158, 200, 0xFF, 8, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Far Thunder
    { "三色すみれ", 159, 200, 0xFF, 9, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Tri Pansy
    { "宝珠", 160, 200, 0xFF, 10, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Treasure Gem
};

WORDPARAM word_a2[] = {
    { "空疎なる", 39, 750, 0xFF, 1, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, -10, 0xFF }, // Soaring Sky
    { "哀切なる", 40, 750, 0xFF, 3, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, -4, 0xFF }, // Dolorous
    { "名もなき", 41, 750, 0xFF, 4, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, -3, 0xFF }, // Nameless
    { "蘇生する", 42, 750, 0xFF, 4, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, -2, 0xFF }, // Resurrecting
    { "容赦なき", 43, 750, 0xFF, 5, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, -1, 0xFF }, // Merciless
    { "滅びゆく", 44, 750, 0xFF, 5, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Dying
    { "まばゆき", 45, 750, 0xFF, 6, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 2, 0xFF }, // Dazzling
    { "花開く", 46, 750, 0xFF, 7, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 4, 0xFF }, // Blooming
    { "散逸する", 47, 750, 0xFF, 8, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 6, 0xFF }, // Scattering
    { "脈動する", 48, 750, 0xFF, 9, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 8, 0xFF }, // Pulsating
    { "にじり寄る", 161, 300, 0xFF, 6, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Stalking
    { "ほろ苦き", 162, 300, 0xFF, 7, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Bitter
    { "吠え猛る", 163, 300, 0xFF, 8, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Barking
    { "無謀なる", 164, 300, 0xFF, 9, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Reckless
    { "大悟せる", 165, 300, 0xFF, 10, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Perceived
    { "心広き", 166, 300, 0xFF, 1, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Generous
    { "従順なる", 167, 300, 0xFF, 2, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Obedient
    { "ほとばしる", 168, 300, 0xFF, 3, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Outpouring
    { "移り気な", 169, 300, 0xFF, 4, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Capricious
    { "捕食する", 170, 300, 0xFF, 5, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Predatory
    { "からみつく", 171, 300, 0xFF, 6, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Entwined
    { "舌を出す", 172, 300, 0xFF, 7, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Abrasive
    { "光なき", 173, 300, 0xFF, 8, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Lightless
    { "姿なき", 174, 300, 0xFF, 9, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Shapeless
    { "底知れぬ", 175, 300, 0xFF, 10, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Bottomless
};

WORDPARAM word_b2[] = {
    { "因縁の", 49, 700, 0xFF, 0, 3, 0xFF, 0xFF, 0xFF, -10, 0xFF, 0xFF }, // Bounded
    { "邪眼の", 50, 700, 0xFF, 0, 2, 0xFF, 0xFF, 0xFF, -8, 0xFF, 0xFF }, // Evil-eyed
    { "希求者の", 51, 700, 0xFF, 0, 1, 0xFF, 0xFF, 0xFF, -6, 0xFF, 0xFF }, // Seeker's
    { "惑乱の", 52, 700, 0xFF, 0, 3, 0xFF, 0xFF, 0xFF, -4, 0xFF, 0xFF }, // Confused
    { "嘆きの", 53, 700, 0xFF, 0, 0, 0xFF, 0xFF, 0xFF, -2, 0xFF, 0xFF }, // Grieving
    { "狂乱の", 54, 700, 0xFF, 0, 4, 0xFF, 0xFF, 0xFF, 2, 0xFF, 0xFF }, // Madness
    { "賢者の", 55, 700, 0xFF, 0, 4, 0xFF, 0xFF, 0xFF, 4, 0xFF, 0xFF }, // Sage's
    { "約束の", 56, 700, 0xFF, 0, 7, 0xFF, 0xFF, 0xFF, 6, 0xFF, 0xFF }, // Promised
    { "化石の", 57, 700, 0xFF, 0, 2, 0xFF, 0xFF, 0xFF, 8, 0xFF, 0xFF }, // Fossil's
    { "最悪の", 58, 700, 0xFF, 0, 3, 0xFF, 0xFF, 0xFF, 10, 0xFF, 0xFF }, // Worst
    { "大笑いの", 176, 250, 0xFF, 0, 0, 2, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Guffawing
    { "誘蛾灯の", 177, 250, 0xFF, 0, 1, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Light Trap
    { "魂の", 178, 250, 0xFF, 0, 2, 1, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Soul
    { "宵色の", 179, 250, 0xFF, 0, 3, 2, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Dusk
    { "困惑の", 180, 250, 0xFF, 0, 4, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Bemused
    { "乱視の", 181, 250, 0xFF, 0, 5, 1, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Astigmatic
    { "命取りの", 182, 250, 0xFF, 0, 6, 2, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Fatal
    { "堂々巡りの", 183, 250, 0xFF, 0, 7, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Unending
    { "生存者の", 184, 250, 0xFF, 0, 4, 1, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Survivor's
    { "不可侵の", 185, 250, 0xFF, 0, 5, 2, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Sacred
    { "起死回生の", 186, 250, 0xFF, 0, 0, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Miracle
    { "彼の", 187, 250, 0xFF, 0, 1, 1, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // His
    { "妖気の", 188, 250, 0xFF, 0, 2, 2, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Ghostly
    { "逆襲の", 189, 250, 0xFF, 0, 3, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Vengeful
    { "夢幻の", 190, 250, 0xFF, 0, 4, 1, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Fantasy
};

WORDPARAM word_c2[] = {
    { "深淵", 297, 650, 0xFF, 0, 0xFF, 0xFF, 0xFF, 1, 0xFF, 0xFF, 0xFF }, // Abyss
    { "未亡人", 59, 650, 5, 0, 0xFF, 0xFF, 0xFF, 1, 0xFF, 0xFF, 0xFF }, // Widow
    { "風野", 60, 650, 10, 0, 0xFF, 0xFF, 0xFF, 2, 0xFF, 0xFF, 0xFF }, // Prairie
    { "裁き", 61, 650, 2, 0, 0xFF, 0xFF, 0xFF, 2, 0xFF, 0xFF, 0xFF }, // Judgment
    { "竃", 62, 650, 0, 0, 0xFF, 0xFF, 0xFF, 2, 0xFF, 0xFF, 0xFF }, // Furnace
    { "魔境", 63, 650, 4, 0, 0xFF, 0xFF, 0xFF, 3, 0xFF, 0xFF, 0xFF }, // Haunted Land
    { "極北", 64, 650, 5, 0, 0xFF, 0xFF, 0xFF, 3, 0xFF, 0xFF, 0xFF }, // Arctic
    { "散歩道", 65, 650, 10, 0, 0xFF, 0xFF, 0xFF, 4, 0xFF, 0xFF, 0xFF }, // Walkway
    { "道標", 66, 650, 3, 0, 0xFF, 0xFF, 0xFF, 4, 0xFF, 0xFF, 0xFF }, // Milestone
    { "中心核", 67, 650, 1, 0, 0xFF, 0xFF, 0xFF, 5, 0xFF, 0xFF, 0xFF }, // Core
    { "死地", 191, 200, 0, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 1 }, // Dead Lands
    { "限界", 192, 200, 1, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 2 }, // Limit
    { "万華鏡", 193, 200, 2, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0 }, // Kaleidoscope
    { "衝動", 194, 200, 3, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 1 }, // Impulse
    { "感じ", 195, 200, 4, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 2 }, // Feeling
    { "回廊", 196, 200, 5, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0 }, // Corridor
    { "吹き溜まり", 197, 200, 6, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 1 }, // Drift
    { "猫市場", 198, 200, 7, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 2 }, // Cat Market
    { "奥の院", 199, 200, 8, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0 }, // Sanctum
    { "足音", 200, 200, 9, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 1 }, // Footstep
    { "遺跡群", 201, 200, 4, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 2 }, // Remains
    { "水芭蕉", 202, 200, 0, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0 }, // Cabbage
    { "砂地獄", 203, 200, 1, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 1 }, // Sand Trap
    { "造岩物質", 204, 200, 2, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 2 }, // Raw Ore
    { "鏡像世界", 205, 200, 3, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0 }, // Mirror World
    { "呪紋使い", 299, 910, 2, 0, 0xFF, 0xFF, 0xFF, 5, 0xFF, 0xFF, 0xFF }, // Wavemaster
};

WORDPARAM word_a3[] = {
    { "談笑する", 68, 600, 0xFF, 0, 3, 0xFF, 0xFF, 1, 0xFF, 6, 0xFF }, // Chatting
    { "試されし", 69, 600, 0xFF, 0, 0, 0xFF, 0xFF, 2, 0xFF, 0xFF, 0xFF }, // Tested
    { "逆巻ける", 70, 600, 0xFF, 0, 4, 0xFF, 0xFF, 2, 0xFF, 6, 0xFF }, // Turbulent
    { "満ち溢る", 71, 600, 0xFF, 0, 1, 0xFF, 0xFF, 3, 0xFF, 0xFF, 0xFF }, // Rising
    { "涙する", 72, 600, 0xFF, 0, 0, 0xFF, 0xFF, 3, 0xFF, 6, 0xFF }, // Sorrowful
    { "定めなき", 73, 600, 0xFF, 0, 7, 0xFF, 0xFF, 4, 0xFF, 2, 0xFF }, // Fleeting
    { "共鳴する", 74, 600, 0xFF, 0, 1, 0xFF, 0xFF, 5, 0xFF, 4, 0xFF }, // Resonating
    { "惹かれあう", 206, 300, 0, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 1 }, // Attracting
    { "紡がれし", 207, 300, 1, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 2 }, // Spun
    { "抜け落ちる", 208, 300, 2, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0 }, // Lost
    { "飽くなき", 209, 300, 3, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 1 }, // Incessant
    { "播種する", 210, 300, 4, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 2 }, // Seeding
    { "清浄なる", 211, 300, 5, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0 }, // Clean
    { "厳かなる", 212, 300, 6, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 1 }, // Solemn
    { "非凡なる", 213, 300, 7, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 2 }, // Unusual
    { "したたりし", 214, 300, 8, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0 }, // Dripping
    { "年経た", 215, 300, 9, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 1 }, // Ancient
    { "波打つ", 216, 300, 10, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 2 }, // Billowing
    { "嫉妬する", 217, 300, 0, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0 }, // Jealous
    { "擬態せし", 218, 300, 1, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 1 }, // Mimic
    { "蝕まれし", 219, 300, 2, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 2 }, // Corroded
    { "ひび割れた", 220, 300, 3, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0 }, // Cracked
};

WORDPARAM word_b3[] = {
    { "謀略の", 75, 550, 0xFF, 0, 0xFF, 0xFF, 0xFF, 5, 1, 0xFF, 1 }, // Snaring
    { "光速の", 76, 550, 0xFF, 0, 0xFF, 0xFF, 0xFF, 5, 2, 0xFF, 0 }, // Quicksilver
    { "不信の", 77, 550, 0xFF, 0, 0xFF, 0xFF, 0xFF, 5, 3, 0xFF, 1 }, // Distrusting
    { "不倶戴天の", 78, 550, 0xFF, 0, 0xFF, 0xFF, 0xFF, 5, 4, 0xFF, 2 }, // Implacable
    { "焦熱の", 79, 550, 0xFF, 0, 0xFF, 0xFF, 0xFF, 5, 5, 0xFF, 1 }, // Sweltering
    { "朽葉色の", 80, 550, 0xFF, 0, 0xFF, 0xFF, 0xFF, 5, 6, 0xFF, 0 }, // Fallow
    { "偽りの", 81, 550, 0xFF, 0, 0xFF, 0xFF, 0xFF, 5, 7, 0xFF, 2 }, // False
    { "運命の", 221, 250, 0xFF, 6, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Fated
    { "雲海の", 222, 250, 0xFF, 7, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Sea of Cloud
    { "夢産みの", 223, 250, 0xFF, 8, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Morphean
    { "魚卵の", 224, 250, 0xFF, 9, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Hard Roe
    { "偏愛の", 225, 250, 0xFF, 10, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Prejudiced
    { "ゆるゆるの", 226, 250, 0xFF, 1, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Loose
    { "死灰の", 227, 250, 0xFF, 2, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Lifeless
    { "陽色の", 228, 250, 0xFF, 3, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Sun-colored
    { "あなたの", 229, 250, 0xFF, 4, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Your
    { "相対論の", 230, 250, 0xFF, 5, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Relativistic
    { "生煮えの", 231, 250, 0xFF, 6, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Half-boiled
    { "祝祭の", 232, 250, 0xFF, 7, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Festive
    { "勝負師の", 233, 250, 0xFF, 8, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Gambler's
    { "鮮血の", 234, 250, 0xFF, 9, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Bloody
    { "風車の", 235, 250, 0xFF, 10, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Windmill's
    { "真実の", 298, 550, 0xFF, 0, 0xFF, 0xFF, 0xFF, 5, 8, 0xFF, 1 }, // Truth's
    { "裏切りの", 300, 920, 5, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Betrayed
};

WORDPARAM word_c3[] = {
    { "双子", 82, 500, 7, 8, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Twins
    { "戦乙女", 83, 500, 4, 5, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Valkyrie
    { "氷壁", 84, 500, 6, 8, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Ice Wall
    { "すすり虫", 85, 500, 8, 5, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Sipping Bug
    { "闘技場", 86, 500, 0, 8, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Arena
    { "混沌", 87, 500, 9, 6, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Chaos
    { "休耕地", 88, 500, 10, 7, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Grasslands
    { "いななき", 236, 200, 0xFF, 0, 0, 2, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Neigh
    { "五百羅漢", 237, 200, 0xFF, 0, 1, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // 500 Lohan
    { "弾道", 238, 200, 0xFF, 0, 2, 1, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Trajectory
    { "突起", 239, 200, 0xFF, 0, 3, 2, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Projection
    { "練金術", 240, 200, 0xFF, 0, 4, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Alchemy
    { "別れ道", 241, 200, 0xFF, 0, 5, 1, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Crossroad
    { "耳鳴り", 242, 200, 0xFF, 0, 6, 2, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Ringing Ears
    { "豚走り", 243, 200, 0xFF, 0, 7, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Hog's Run
    { "満ち引き", 244, 200, 0xFF, 0, 4, 1, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Ebb and Flow
    { "悲劇", 245, 200, 0xFF, 0, 5, 2, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Tragedy
    { "稜線", 246, 200, 0xFF, 0, 0, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Ridgeline
    { "鎖骨", 247, 200, 0xFF, 0, 1, 1, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Clavicle
    { "羅針盤", 248, 200, 0xFF, 0, 2, 2, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Compass
    { "古戦場", 249, 200, 0xFF, 0, 3, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Battlefield
    { "勇魚", 250, 200, 0xFF, 0, 4, 1, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Whale
    { "聖女", 302, 500, 10, 0, 6, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Virgin
};

WORDPARAM word_a4[] = {
    { "頑迷なる", 89, 450, 0xFF, 5, 0xFF, 2, 0xFF, 1, 0xFF, 0xFF, 1 }, // Bigoted
    { "絶叫する", 90, 450, 0xFF, 5, 0xFF, 0, 0xFF, 2, 0xFF, 0xFF, 0 }, // Screaming
    { "過酷なる", 91, 450, 0xFF, 6, 0xFF, 1, 0xFF, 2, 0xFF, 0xFF, 1 }, // Cruel
    { "華麗なる", 92, 450, 0xFF, 7, 0xFF, 1, 0xFF, 3, 0xFF, 0xFF, 2 }, // Splendid
    { "夢喰らう", 93, 450, 0xFF, 7, 0xFF, 0, 0xFF, 3, 0xFF, 0xFF, 1 }, // Dreaming
    { "物言わぬ", 94, 450, 0xFF, 7, 0xFF, 2, 0xFF, 3, 0xFF, 0xFF, 0 }, // Muted
    { "腐敗せる", 95, 450, 0xFF, 7, 0xFF, 1, 0xFF, 3, 0xFF, 0xFF, 0xFF }, // Rotting
    { "たおやかな", 96, 450, 0xFF, 8, 0xFF, 2, 0xFF, 4, 0xFF, 0xFF, 1 }, // Graceful
    { "輪廻する", 97, 450, 0xFF, 10, 0xFF, 0, 0xFF, 5, 0xFF, 0xFF, 2 }, // Reincarnated
    { "威嚇する", 251, 300, 0xFF, 6, 0, 2, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Intimidating
    { "病める", 252, 300, 0xFF, 7, 1, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Sickened
    { "略奪する", 253, 300, 0xFF, 8, 2, 1, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Plundered
    { "過剰なる", 254, 300, 0xFF, 9, 3, 2, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Excessive
    { "迷走せし", 0xFF, 300, 0xFF, 10, 4, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Strayed
    { "おぼろなる", 256, 300, 0xFF, 1, 5, 1, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Vaguely
    { "秘めやかな", 257, 300, 0xFF, 2, 6, 2, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Secretive
    { "眠れぬ", 258, 300, 0xFF, 3, 7, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Sleepless
    { "謎めく", 259, 300, 0xFF, 4, 4, 1, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Mysterious
    { "のたうつ", 260, 300, 0xFF, 5, 5, 2, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Writhing
    { "えも言えぬ", 261, 300, 0xFF, 6, 0, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Unspeakable
    { "風変わりな", 262, 300, 0xFF, 7, 1, 1, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Strange
    { "耐えがたき", 263, 300, 0xFF, 8, 2, 2, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Unenduring
    { "風遊ぶ", 264, 300, 0xFF, 9, 3, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Breezing
    { "比類なき", 265, 300, 0xFF, 10, 4, 1, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Unmatched
};

WORDPARAM word_b4[] = {
    { "六花の", 98, 400, 6, 0, 4, 0xFF, 1, 0xFF, 5, 0xFF, 0xFF }, // Snowflake's
    { "風紋の", 99, 400, 2, 0, 3, 0xFF, 2, 0xFF, 6, 0xFF, 0xFF }, // Wind Sand's
    { "復讐の", 100, 400, 0, 0, 0, 0xFF, 1, 0xFF, 7, 0xFF, 0xFF }, // Vengeful
    { "翠緑の", 101, 400, 4, 0, 2, 0xFF, 2, 0xFF, 8, 0xFF, 0xFF }, // Emerald
    { "月下の", 102, 400, 7, 0, 2, 0xFF, 0, 0xFF, 8, 0xFF, 0xFF }, // Moonlit
    { "空腹の", 103, 400, 3, 0, 0, 0xFF, 2, 0xFF, 8, 0xFF, 0xFF }, // Starving
    { "億千万の", 104, 400, 8, 0, 3, 0xFF, 2, 0xFF, 8, 0xFF, 0xFF }, // Countless
    { "誘惑の", 105, 400, 9, 0, 2, 0xFF, 2, 0xFF, 9, 0xFF, 0xFF }, // Tempting
    { "煉獄の", 106, 400, 1, 0, 0, 0xFF, 1, 0xFF, 10, 0xFF, 0xFF }, // Purgatorial
    { "囚われの", 266, 250, 0xFF, 6, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Imprisoned
    { "汚辱の", 267, 250, 0xFF, 7, 1, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Disgraced
    { "葉色の", 268, 250, 0xFF, 8, 2, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Forest Green
    { "奈落の", 269, 250, 0xFF, 9, 3, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Abyss'
    { "捨て身の", 270, 250, 0xFF, 10, 4, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Desperate
    { "はなむけの", 271, 250, 0xFF, 1, 5, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Farewell
    { "神話の", 272, 250, 0xFF, 2, 6, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Mythical
    { "会心の", 273, 250, 0xFF, 3, 7, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Satisfying
    { "わたしの", 274, 250, 0xFF, 4, 4, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // My
    { "幻影の", 275, 250, 0xFF, 5, 5, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Illusionary
    { "鳥語文法の", 276, 250, 0xFF, 6, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Bird Grammar
    { "再誕の", 277, 250, 0xFF, 7, 1, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Reborn
    { "神出鬼没の", 278, 250, 0xFF, 8, 2, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Elusive
    { "旅人の", 279, 250, 0xFF, 9, 3, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Traveler's
    { "見せかけの", 280, 250, 0xFF, 10, 4, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Pseudo
    { "合わせ鏡の", 303, 250, 0xFF, 10, 6, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Facing Mirrors
    { "始まりの", 304, 400, 0xFF, 10, 4, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Darkside
};

WORDPARAM word_c4[] = {
    { "被膜", 107, 350, 0xFF, 9, 7, 0xFF, 0xFF, 1, 0xFF, 5, 0xFF }, // Capsule
    { "宿命城", 108, 350, 0xFF, 8, 7, 0xFF, 0xFF, 1, 0xFF, 6, 0xFF }, // Fate Castle
    { "傷痕", 109, 350, 0xFF, 7, 7, 0xFF, 0xFF, 1, 0xFF, 7, 0xFF }, // Scars
    { "貴公子", 110, 350, 0xFF, 6, 7, 0xFF, 0xFF, 1, 0xFF, 8, 0xFF }, // Nobleman
    { "墓標", 111, 350, 0xFF, 5, 7, 0xFF, 0xFF, 1, 0xFF, 8, 0xFF }, // Gravestone
    { "干海", 112, 350, 0xFF, 4, 7, 0xFF, 0xFF, 1, 0xFF, 8, 0xFF }, // Dry Sea
    { "生贄", 113, 350, 0xFF, 3, 7, 0xFF, 0xFF, 1, 0xFF, 8, 0xFF }, // Sacrifice
    { "堕天使", 114, 350, 0xFF, 2, 7, 0xFF, 0xFF, 1, 0xFF, 9, 0xFF }, // Fallen Angel
    { "祭壇", 115, 350, 0xFF, 1, 7, 0xFF, 0xFF, 1, 0xFF, 10, 0xFF }, // Altar
    { "砦", 281, 250, 0xFF, 0, 0xFF, 2, 0xFF, 0xFF, 0xFF, 0xFF, 1 }, // Fort
    { "野良牛", 282, 250, 0xFF, 0, 0xFF, 0, 0xFF, 0xFF, 0xFF, 0xFF, 2 }, // Stray Bull
    { "発掘", 283, 250, 0xFF, 0, 0xFF, 1, 0xFF, 0xFF, 0xFF, 0xFF, 0 }, // Excavation
    { "果たし合い", 284, 250, 0xFF, 0, 0xFF, 2, 0xFF, 0xFF, 0xFF, 0xFF, 1 }, // Duel
    { "秘塔", 285, 250, 0xFF, 0, 0xFF, 0, 0xFF, 0xFF, 0xFF, 0xFF, 2 }, // Secret Tower
    { "絶対防御", 286, 250, 0xFF, 0, 0xFF, 1, 0xFF, 0xFF, 0xFF, 0xFF, 0 }, // Pure Defense
    { "うぶ毛", 287, 250, 0xFF, 0, 0xFF, 2, 0xFF, 0xFF, 0xFF, 0xFF, 1 }, // Downy Growth
    { "安息地", 288, 250, 0xFF, 0, 0xFF, 0, 0xFF, 0xFF, 0xFF, 0xFF, 2 }, // Safe Haven
    { "叙情詩人", 289, 250, 0xFF, 0, 0xFF, 1, 0xFF, 0xFF, 0xFF, 0xFF, 0 }, // Lyric Poet
    { "暗号", 290, 250, 0xFF, 0, 0xFF, 2, 0xFF, 0xFF, 0xFF, 0xFF, 1 }, // Code
    { "宝物庫", 291, 250, 0xFF, 0, 0xFF, 0, 0xFF, 0xFF, 0xFF, 0xFF, 2 }, // Treasury
    { "夜泣き草", 292, 250, 0xFF, 0, 0xFF, 1, 0xFF, 0xFF, 0xFF, 0xFF, 0 }, // Night Grass
    { "亀裂", 293, 250, 0xFF, 0, 0xFF, 2, 0xFF, 0xFF, 0xFF, 0xFF, 1 }, // Crack
    { "最前線", 294, 250, 0xFF, 0, 0xFF, 0, 0xFF, 0xFF, 0xFF, 0xFF, 2 }, // Frontline
    { "巣穴", 295, 250, 0xFF, 0, 0xFF, 1, 0xFF, 0xFF, 0xFF, 0xFF, 0 }, // Den
    { "騎士団", 301, 930, 1, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Knights
};
#elif defined(VERSION_KR)
// 0xFF keeps the rolled value; dungeonSize uses 0
WORDPARAM word_a1[] = {
    { "싹이트는", 0, 900, 0xFF, 0, 0xFF, 0xFF, 1, 1, 0xFF, 0xFF, 0xFF },
    { "숨겨진", 1, 900, 0xFF, 0, 0xFF, 0xFF, 0, 1, 0xFF, 0xFF, 0xFF },
    { "망막한", 2, 900, 0xFF, 0, 0xFF, 0xFF, 1, 2, 0xFF, 0xFF, 0xFF },
    { "끝없는", 3, 900, 0xFF, 0, 0xFF, 0xFF, 2, 2, 0xFF, 0xFF, 0xFF },
    { "갇힌", 4, 900, 0xFF, 0, 0xFF, 0xFF, 1, 3, 0xFF, 0xFF, 0xFF },
    { "정온한", 5, 900, 0xFF, 0, 0xFF, 0xFF, 0, 3, 0xFF, 0xFF, 0xFF },
    { "풍부한", 6, 900, 0xFF, 0, 0xFF, 0xFF, 2, 3, 0xFF, 0xFF, 0xFF },
    { "와해되는", 7, 900, 0xFF, 0, 0xFF, 0xFF, 1, 4, 0xFF, 0xFF, 0xFF },
    { "저주받은", 8, 900, 0xFF, 0, 0xFF, 0xFF, 0, 4, 0xFF, 0xFF, 0xFF },
    { "매장한", 9, 900, 0xFF, 0, 0xFF, 0xFF, 2, 4, 0xFF, 0xFF, 0xFF },
    { "독립시킨", 10, 900, 0xFF, 0, 0xFF, 0xFF, 0, 5, 0xFF, 0xFF, 0xFF },
    { "위대한", 11, 900, 0xFF, 0, 0xFF, 0xFF, 1, 5, 0xFF, 0xFF, 0xFF },
    { "선택된", 12, 900, 0xFF, 0, 0xFF, 0xFF, 2, 5, 0xFF, 0xFF, 0xFF },
    { "폭로된", 116, 300, 0xFF, 0, 0, 2, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "마음없는", 117, 300, 0xFF, 0, 1, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "코가틀어진", 118, 300, 0xFF, 0, 2, 1, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "불길한", 119, 300, 0xFF, 0, 3, 2, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "부드러운", 120, 300, 0xFF, 0, 4, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "아름다운", 121, 300, 0xFF, 0, 5, 1, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "격노하는", 122, 300, 0xFF, 0, 6, 2, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "술렁거리는", 123, 300, 0xFF, 0, 7, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "개춤추는", 124, 300, 0xFF, 0, 4, 1, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "거절하는", 125, 300, 0xFF, 0, 5, 2, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "낮잠자는", 126, 300, 0xFF, 0, 0, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "빠져들어가는", 127, 300, 0xFF, 0, 1, 1, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "욕심많은", 128, 300, 0xFF, 0, 2, 2, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "고통스러운", 129, 300, 0xFF, 0, 3, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "지겨운", 130, 300, 0xFF, 0, 4, 1, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "시간을 새긴", 131, 999, 0xFF, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
};

WORDPARAM word_b1[] = {
    { "지나간", 13, 850, 0xFF, 0, 0xFF, 0xFF, 0xFF, 0xFF, -10, -10, 0xFF }, { "금단의", 14, 850, 0xFF, 0, 0xFF, 0xFF, 0xFF, 0xFF, -8, -8, 0xFF },
    { "영령의", 15, 850, 0xFF, 0, 0xFF, 0xFF, 0xFF, 0xFF, -6, -6, 0xFF },       { "대죄의", 16, 850, 0xFF, 0, 0xFF, 0xFF, 0xFF, 0xFF, -4, -4, 0xFF },
    { "망각의", 17, 850, 0xFF, 0, 0xFF, 0xFF, 0xFF, 0xFF, -2, -2, 0xFF },     { "영원의", 18, 850, 0xFF, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "미소의", 19, 850, 0xFF, 0, 0xFF, 0xFF, 0xFF, 0xFF, 2, 2, 0xFF },         { "찰나의", 20, 850, 0xFF, 0, 0xFF, 0xFF, 0xFF, 0xFF, 4, 4, 0xFF },
    { "실의의", 21, 850, 0xFF, 0, 0xFF, 0xFF, 0xFF, 0xFF, 6, 6, 0xFF },       { "이교의", 22, 850, 0xFF, 0, 0xFF, 0xFF, 0xFF, 0xFF, 7, 7, 0xFF },
    { "침묵의", 23, 850, 0xFF, 0, 0xFF, 0xFF, 0xFF, 0xFF, 8, 8, 0xFF },          { "땅끝의", 24, 850, 0xFF, 0, 0xFF, 0xFF, 0xFF, 0xFF, 9, 9, 0xFF },
    { "절망의", 25, 850, 0xFF, 0, 0xFF, 0xFF, 0xFF, 0xFF, 10, 10, 0xFF },      { "원초의", 132, 250, 0, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 1 },
    { "과식의", 133, 250, 1, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 2 },     { "용혈의", 134, 250, 2, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0 },
    { "파괴자의", 135, 250, 3, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 1 },    { "고독의", 136, 250, 4, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 2 },
    { "누군가를 위한", 137, 250, 5, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0 },      { "그녀의", 138, 250, 6, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 1 },
    { "율법의", 139, 250, 7, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 2 },          { "얼빠진", 140, 250, 8, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0 },
    { "주홍색의", 141, 250, 9, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 1 },         { "장기팔이의", 142, 250, 10, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 2 },
    { "고심의", 143, 250, 0, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0 },      { "지열의", 144, 250, 1, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 1 },
    { "금색의", 145, 250, 2, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 2 },         { "정열의", 296, 250, 3, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0 },
};

WORDPARAM word_c1[] = {
    { "푸른들판", 26, 800, 10, 0, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "성역", 27, 800, 5, 0, 3, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "사해", 28, 800, 3, 0, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "성벽", 29, 800, 7, 0, 3, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "쌍둥이언덕", 30, 800, 10, 0, 6, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "백마", 31, 800, 6, 0, 2, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "균계", 32, 800, 9, 0, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "나선", 33, 800, 7, 0, 4, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "낙원", 34, 800, 8, 0, 3, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "열사", 35, 800, 2, 0, 1, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "큰항아리", 36, 800, 0, 0, 2, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "옥토", 37, 800, 8, 0, 4, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "허무", 38, 800, 7, 0, 3, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "선율", 146, 200, 0xFF, 6, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "잔류사념", 147, 200, 0xFF, 7, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "진군", 148, 200, 0xFF, 8, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "거인", 149, 200, 0xFF, 9, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "시금석", 150, 200, 0xFF, 10, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "양귀", 151, 200, 0xFF, 1, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "메신저", 152, 200, 0xFF, 2, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "향기", 153, 200, 0xFF, 3, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "신사실", 154, 200, 0xFF, 4, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "문", 155, 200, 0xFF, 5, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "순례", 156, 200, 0xFF, 6, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "처형장", 157, 200, 0xFF, 7, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "원뇌", 158, 200, 0xFF, 8, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "삼색제비꽃", 159, 200, 0xFF, 9, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "구슬", 160, 200, 0xFF, 10, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
};

WORDPARAM word_a2[] = {
    { "공허한", 39, 750, 0xFF, 1, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, -10, 0xFF },   { "애절한", 40, 750, 0xFF, 3, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, -4, 0xFF },
    { "이름도없는", 41, 750, 0xFF, 4, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, -3, 0xFF },       { "소생하는", 42, 750, 0xFF, 4, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, -2, 0xFF },
    { "용서없는", 43, 750, 0xFF, 5, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, -1, 0xFF },      { "망해가는", 44, 750, 0xFF, 5, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "눈부신", 45, 750, 0xFF, 6, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 2, 0xFF },        { "꽃이피는", 46, 750, 0xFF, 7, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 4, 0xFF },
    { "산란하는", 47, 750, 0xFF, 8, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 6, 0xFF },      { "맥동하는", 48, 750, 0xFF, 9, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 8, 0xFF },
    { "다가가는", 161, 300, 0xFF, 6, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },    { "씁쓸한", 162, 300, 0xFF, 7, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "으르릉대는", 163, 300, 0xFF, 8, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },     { "무모한", 164, 300, 0xFF, 9, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "크게 깨달은", 165, 300, 0xFF, 10, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },  { "관대한", 166, 300, 0xFF, 1, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "순종하는", 167, 300, 0xFF, 2, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },    { "솟구치는", 168, 300, 0xFF, 3, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "변덕스러운", 169, 300, 0xFF, 4, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },  { "포식하는", 170, 300, 0xFF, 5, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "얽힌", 171, 300, 0xFF, 6, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },    { "혀내미는", 172, 300, 0xFF, 7, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "빛없는", 173, 300, 0xFF, 8, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },   { "형태없는", 174, 300, 0xFF, 9, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "한없는", 175, 300, 0xFF, 10, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
};

WORDPARAM word_b2[] = {
    { "인연의", 49, 700, 0xFF, 0, 3, 0xFF, 0xFF, 0xFF, -10, 0xFF, 0xFF },   { "사안의", 50, 700, 0xFF, 0, 2, 0xFF, 0xFF, 0xFF, -8, 0xFF, 0xFF },
    { "구도자의", 51, 700, 0xFF, 0, 1, 0xFF, 0xFF, 0xFF, -6, 0xFF, 0xFF },   { "환란의", 52, 700, 0xFF, 0, 3, 0xFF, 0xFF, 0xFF, -4, 0xFF, 0xFF },
    { "한탄의", 53, 700, 0xFF, 0, 0, 0xFF, 0xFF, 0xFF, -2, 0xFF, 0xFF },   { "광란의", 54, 700, 0xFF, 0, 4, 0xFF, 0xFF, 0xFF, 2, 0xFF, 0xFF },
    { "현자의", 55, 700, 0xFF, 0, 4, 0xFF, 0xFF, 0xFF, 4, 0xFF, 0xFF },      { "약속의", 56, 700, 0xFF, 0, 7, 0xFF, 0xFF, 0xFF, 6, 0xFF, 0xFF },
    { "화석의", 57, 700, 0xFF, 0, 2, 0xFF, 0xFF, 0xFF, 8, 0xFF, 0xFF },    { "최악의", 58, 700, 0xFF, 0, 3, 0xFF, 0xFF, 0xFF, 10, 0xFF, 0xFF },
    { "비웃음의", 176, 250, 0xFF, 0, 0, 2, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },  { "살충등의", 177, 250, 0xFF, 0, 1, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "혼의", 178, 250, 0xFF, 0, 2, 1, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },       { "박명의", 179, 250, 0xFF, 0, 3, 2, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "곤혹의", 180, 250, 0xFF, 0, 4, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },    { "난시의", 181, 250, 0xFF, 0, 5, 1, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "살인자의", 182, 250, 0xFF, 0, 6, 2, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },      { "순회의", 183, 250, 0xFF, 0, 7, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "생존자의", 184, 250, 0xFF, 0, 4, 1, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, { "불가침의", 185, 250, 0xFF, 0, 5, 2, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "기사회생의", 186, 250, 0xFF, 0, 0, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },    { "그의", 187, 250, 0xFF, 0, 1, 1, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "요기의", 188, 250, 0xFF, 0, 2, 2, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },    { "역습의", 189, 250, 0xFF, 0, 3, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "몽환의", 190, 250, 0xFF, 0, 4, 1, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
};

WORDPARAM word_c2[] = {
    { "심연", 297, 650, 0xFF, 0, 0xFF, 0xFF, 0xFF, 1, 0xFF, 0xFF, 0xFF },     { "미망인", 59, 650, 5, 0, 0xFF, 0xFF, 0xFF, 1, 0xFF, 0xFF, 0xFF },
    { "풍야", 60, 650, 10, 0, 0xFF, 0xFF, 0xFF, 2, 0xFF, 0xFF, 0xFF },      { "재판", 61, 650, 2, 0, 0xFF, 0xFF, 0xFF, 2, 0xFF, 0xFF, 0xFF },
    { "용광로", 62, 650, 0, 0, 0xFF, 0xFF, 0xFF, 2, 0xFF, 0xFF, 0xFF },       { "마경", 63, 650, 4, 0, 0xFF, 0xFF, 0xFF, 3, 0xFF, 0xFF, 0xFF },
    { "극도", 64, 650, 5, 0, 0xFF, 0xFF, 0xFF, 3, 0xFF, 0xFF, 0xFF },        { "산책길", 65, 650, 10, 0, 0xFF, 0xFF, 0xFF, 4, 0xFF, 0xFF, 0xFF },
    { "도표", 66, 650, 3, 0, 0xFF, 0xFF, 0xFF, 4, 0xFF, 0xFF, 0xFF },     { "중심핵", 67, 650, 1, 0, 0xFF, 0xFF, 0xFF, 5, 0xFF, 0xFF, 0xFF },
    { "사지", 191, 200, 0, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 1 },   { "한계", 192, 200, 1, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 2 },
    { "만화경", 193, 200, 2, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0 }, { "충동", 194, 200, 3, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 1 },
    { "느낌", 195, 200, 4, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 2 },      { "복도", 196, 200, 5, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0 },
    { "집합소", 197, 200, 6, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 1 },        { "고양이시장", 198, 200, 7, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 2 },
    { "사랑채", 199, 200, 8, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0 },      { "발소리", 200, 200, 9, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 1 },
    { "유적군", 201, 200, 4, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 2 },      { "양배추", 202, 200, 0, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0 },
    { "모래지옥", 203, 200, 1, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 1 },    { "조암물질", 204, 200, 2, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 2 },
    { "거울세계", 205, 200, 3, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0 }, { "주문사", 299, 910, 2, 0, 0xFF, 0xFF, 0xFF, 5, 0xFF, 0xFF, 0xFF },
};

WORDPARAM word_a3[] = {
    { "담소하는", 68, 600, 0xFF, 0, 3, 0xFF, 0xFF, 1, 0xFF, 6, 0xFF },      { "시험받는", 69, 600, 0xFF, 0, 0, 0xFF, 0xFF, 2, 0xFF, 0xFF, 0xFF },
    { "사나운", 70, 600, 0xFF, 0, 4, 0xFF, 0xFF, 2, 0xFF, 6, 0xFF },     { "흘러넘치는", 71, 600, 0xFF, 0, 1, 0xFF, 0xFF, 3, 0xFF, 0xFF, 0xFF },
    { "비탄에잠긴", 72, 600, 0xFF, 0, 0, 0xFF, 0xFF, 3, 0xFF, 6, 0xFF },     { "무상한", 73, 600, 0xFF, 0, 7, 0xFF, 0xFF, 4, 0xFF, 2, 0xFF },
    { "공명하는", 74, 600, 0xFF, 0, 1, 0xFF, 0xFF, 5, 0xFF, 4, 0xFF },    { "서로끌린", 206, 300, 0, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 1 },
    { "실뽑는", 207, 300, 1, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 2 },      { "잃어버린", 208, 300, 2, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0 },
    { "질리지않는", 209, 300, 3, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 1 }, { "파종하는", 210, 300, 4, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 2 },
    { "청결한", 211, 300, 5, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0 },     { "엄숙한", 212, 300, 6, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 1 },
    { "비범한", 213, 300, 7, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 2 },   { "방울져떨어지는", 214, 300, 8, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0 },
    { "나이많은", 215, 300, 9, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 1 },   { "물결치는", 216, 300, 10, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 2 },
    { "질투하는", 217, 300, 0, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0 },   { "흉내내는", 218, 300, 1, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 1 },
    { "침식되는", 219, 300, 2, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 2 },  { "갈라진", 220, 300, 3, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0 },
};

WORDPARAM word_b3[] = {
    { "계략의", 75, 550, 0xFF, 0, 0xFF, 0xFF, 0xFF, 5, 1, 0xFF, 1 },
    { "광속의", 76, 550, 0xFF, 0, 0xFF, 0xFF, 0xFF, 5, 2, 0xFF, 0 },
    { "불신의", 77, 550, 0xFF, 0, 0xFF, 0xFF, 0xFF, 5, 3, 0xFF, 1 },
    { "무자비한", 78, 550, 0xFF, 0, 0xFF, 0xFF, 0xFF, 5, 4, 0xFF, 2 },
    { "땀투성이의", 79, 550, 0xFF, 0, 0xFF, 0xFF, 0xFF, 5, 5, 0xFF, 1 },
    { "담황갈색의", 80, 550, 0xFF, 0, 0xFF, 0xFF, 0xFF, 5, 6, 0xFF, 0 },
    { "거짓의", 81, 550, 0xFF, 0, 0xFF, 0xFF, 0xFF, 5, 7, 0xFF, 2 },
    { "운명의", 221, 250, 0xFF, 6, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "운해의", 222, 250, 0xFF, 7, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "꿈을낳는", 223, 250, 0xFF, 8, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "물고기알의", 224, 250, 0xFF, 9, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "편애의", 225, 250, 0xFF, 10, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "느긋함의", 226, 250, 0xFF, 1, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "죽음의 재의", 227, 250, 0xFF, 2, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "양색의", 228, 250, 0xFF, 3, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "당신의", 229, 250, 0xFF, 4, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "상대론의", 230, 250, 0xFF, 5, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "설익은", 231, 250, 0xFF, 6, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "축제의", 232, 250, 0xFF, 7, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "승부사의", 233, 250, 0xFF, 8, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "선혈의", 234, 250, 0xFF, 9, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "풍차의", 235, 250, 0xFF, 10, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "진실의", 298, 550, 0xFF, 0, 0xFF, 0xFF, 0xFF, 5, 8, 0xFF, 1 },
    { "배신의", 300, 920, 5, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
};

WORDPARAM word_c3[] = {
    { "쌍둥이", 82, 500, 7, 8, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },       { "전쟁의여신", 83, 500, 4, 5, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "얼음벽", 84, 500, 6, 8, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },    { "거미", 85, 500, 8, 5, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "투기장", 86, 500, 0, 8, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },       { "혼돈", 87, 500, 9, 6, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "휴식처", 88, 500, 10, 7, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, { "울음", 236, 200, 0xFF, 0, 0, 2, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "오백나한", 237, 200, 0xFF, 0, 1, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },     { "탄도", 238, 200, 0xFF, 0, 2, 1, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "돌기", 239, 200, 0xFF, 0, 3, 2, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },    { "연금술", 240, 200, 0xFF, 0, 4, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "갈림길", 241, 200, 0xFF, 0, 5, 1, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },     { "귀울림", 242, 200, 0xFF, 0, 6, 2, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "돼지달리기", 243, 200, 0xFF, 0, 7, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },     { "밀물과썰물", 244, 200, 0xFF, 0, 4, 1, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "비극", 245, 200, 0xFF, 0, 5, 2, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },       { "능선", 246, 200, 0xFF, 0, 0, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "쇄골", 247, 200, 0xFF, 0, 1, 1, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },      { "나침반", 248, 200, 0xFF, 0, 2, 2, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "옛전쟁터", 249, 200, 0xFF, 0, 3, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },   { "고래", 250, 200, 0xFF, 0, 4, 1, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "성녀", 302, 500, 10, 0, 6, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
};

WORDPARAM word_a4[] = {
    { "완미한", 89, 450, 0xFF, 5, 0xFF, 2, 0xFF, 1, 0xFF, 0xFF, 1 },       { "절규하는", 90, 450, 0xFF, 5, 0xFF, 0, 0xFF, 2, 0xFF, 0xFF, 0 },
    { "가혹한", 91, 450, 0xFF, 6, 0xFF, 1, 0xFF, 2, 0xFF, 0xFF, 1 },         { "화려한", 92, 450, 0xFF, 7, 0xFF, 1, 0xFF, 3, 0xFF, 0xFF, 2 },
    { "꿈을먹는", 93, 450, 0xFF, 7, 0xFF, 0, 0xFF, 3, 0xFF, 0xFF, 1 },      { "말없는", 94, 450, 0xFF, 7, 0xFF, 2, 0xFF, 3, 0xFF, 0xFF, 0 },
    { "부패하는", 95, 450, 0xFF, 7, 0xFF, 1, 0xFF, 3, 0xFF, 0xFF, 0xFF },    { "우아한", 96, 450, 0xFF, 8, 0xFF, 2, 0xFF, 4, 0xFF, 0xFF, 1 },
    { "윤회하는", 97, 450, 0xFF, 10, 0xFF, 0, 0xFF, 5, 0xFF, 0xFF, 2 }, { "위협하는", 251, 300, 0xFF, 6, 0, 2, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "병든", 252, 300, 0xFF, 7, 1, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },  { "약탈하는", 253, 300, 0xFF, 8, 2, 1, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "과잉하는", 254, 300, 0xFF, 9, 3, 2, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, { "길잃은", 0xFF, 300, 0xFF, 10, 4, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "기억 희미한", 256, 300, 0xFF, 1, 5, 1, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },   { "감춰진", 257, 300, 0xFF, 2, 6, 2, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "잠못자는", 258, 300, 0xFF, 3, 7, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, { "수수께끼같은", 259, 300, 0xFF, 4, 4, 1, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "몸부림치는", 260, 300, 0xFF, 5, 5, 2, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },  { "형용할수없는", 261, 300, 0xFF, 6, 0, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "기묘한", 262, 300, 0xFF, 7, 1, 1, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },   { "견디기힘든", 263, 300, 0xFF, 8, 2, 2, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "바람부는", 264, 300, 0xFF, 9, 3, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },  { "유례없는", 265, 300, 0xFF, 10, 4, 1, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
};

WORDPARAM word_b4[] = {
    { "여섯꽃의", 98, 400, 6, 0, 4, 0xFF, 1, 0xFF, 5, 0xFF, 0xFF },
    { "풍문의", 99, 400, 2, 0, 3, 0xFF, 2, 0xFF, 6, 0xFF, 0xFF },
    { "복수의", 100, 400, 0, 0, 0, 0xFF, 1, 0xFF, 7, 0xFF, 0xFF },
    { "녹색의", 101, 400, 4, 0, 2, 0xFF, 2, 0xFF, 8, 0xFF, 0xFF },
    { "월하의", 102, 400, 7, 0, 2, 0xFF, 0, 0xFF, 8, 0xFF, 0xFF },
    { "공복의", 103, 400, 3, 0, 0, 0xFF, 2, 0xFF, 8, 0xFF, 0xFF },
    { "억천만의", 104, 400, 8, 0, 3, 0xFF, 2, 0xFF, 8, 0xFF, 0xFF },
    { "유혹의", 105, 400, 9, 0, 2, 0xFF, 2, 0xFF, 9, 0xFF, 0xFF },
    { "연옥의", 106, 400, 1, 0, 0, 0xFF, 1, 0xFF, 10, 0xFF, 0xFF },
    { "포로의", 266, 250, 0xFF, 6, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "오욕의", 267, 250, 0xFF, 7, 1, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "푸른숲의", 268, 250, 0xFF, 8, 2, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "지옥의", 269, 250, 0xFF, 9, 3, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "버린몸의", 270, 250, 0xFF, 10, 4, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "노잣돈의", 271, 250, 0xFF, 1, 5, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "신화의", 272, 250, 0xFF, 2, 6, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "회심의", 273, 250, 0xFF, 3, 7, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "나의", 274, 250, 0xFF, 4, 4, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "환영의", 275, 250, 0xFF, 5, 5, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "조어문법의", 276, 250, 0xFF, 6, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "재생의", 277, 250, 0xFF, 7, 1, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "신출귀몰의", 278, 250, 0xFF, 8, 2, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "여행자의", 279, 250, 0xFF, 9, 3, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "외견만의", 280, 250, 0xFF, 10, 4, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "맞거울의", 303, 250, 0xFF, 10, 6, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "달뒤의", 304, 400, 0xFF, 10, 4, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
};

WORDPARAM word_c4[] = {
    { "껍질", 107, 350, 0xFF, 9, 7, 0xFF, 0xFF, 1, 0xFF, 5, 0xFF },         { "숙명성", 108, 350, 0xFF, 8, 7, 0xFF, 0xFF, 1, 0xFF, 6, 0xFF },
    { "상혼", 109, 350, 0xFF, 7, 7, 0xFF, 0xFF, 1, 0xFF, 7, 0xFF },           { "귀공자", 110, 350, 0xFF, 6, 7, 0xFF, 0xFF, 1, 0xFF, 8, 0xFF },
    { "묘표", 111, 350, 0xFF, 5, 7, 0xFF, 0xFF, 1, 0xFF, 8, 0xFF },      { "간해", 112, 350, 0xFF, 4, 7, 0xFF, 0xFF, 1, 0xFF, 8, 0xFF },
    { "진상물", 113, 350, 0xFF, 3, 7, 0xFF, 0xFF, 1, 0xFF, 8, 0xFF },       { "타천사", 114, 350, 0xFF, 2, 7, 0xFF, 0xFF, 1, 0xFF, 9, 0xFF },
    { "제단", 115, 350, 0xFF, 1, 7, 0xFF, 0xFF, 1, 0xFF, 10, 0xFF },          { "성채", 281, 250, 0xFF, 0, 0xFF, 2, 0xFF, 0xFF, 0xFF, 0xFF, 1 },
    { "들소", 282, 250, 0xFF, 0, 0xFF, 0, 0xFF, 0xFF, 0xFF, 0xFF, 2 },   { "발굴", 283, 250, 0xFF, 0, 0xFF, 1, 0xFF, 0xFF, 0xFF, 0xFF, 0 },
    { "결투장", 284, 250, 0xFF, 0, 0xFF, 2, 0xFF, 0xFF, 0xFF, 0xFF, 1 },         { "비탑", 285, 250, 0xFF, 0, 0xFF, 0, 0xFF, 0xFF, 0xFF, 0xFF, 2 },
    { "절대방어", 286, 250, 0xFF, 0, 0xFF, 1, 0xFF, 0xFF, 0xFF, 0xFF, 0 }, { "솜털", 287, 250, 0xFF, 0, 0xFF, 2, 0xFF, 0xFF, 0xFF, 0xFF, 1 },
    { "안식처", 288, 250, 0xFF, 0, 0xFF, 0, 0xFF, 0xFF, 0xFF, 0xFF, 2 },   { "서정시인", 289, 250, 0xFF, 0, 0xFF, 1, 0xFF, 0xFF, 0xFF, 0xFF, 0 },
    { "암호", 290, 250, 0xFF, 0, 0xFF, 2, 0xFF, 0xFF, 0xFF, 0xFF, 1 },         { "보물창고", 291, 250, 0xFF, 0, 0xFF, 0, 0xFF, 0xFF, 0xFF, 0xFF, 2 },
    { "밤에우는 풀", 292, 250, 0xFF, 0, 0xFF, 1, 0xFF, 0xFF, 0xFF, 0xFF, 0 },  { "균열", 293, 250, 0xFF, 0, 0xFF, 2, 0xFF, 0xFF, 0xFF, 0xFF, 1 },
    { "최전선", 294, 250, 0xFF, 0, 0xFF, 0, 0xFF, 0xFF, 0xFF, 0xFF, 2 },    { "소굴", 295, 250, 0xFF, 0, 0xFF, 1, 0xFF, 0xFF, 0xFF, 0xFF, 0 },
    { "기사단", 301, 930, 1, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
};
#elif defined(VERSION_PAL)
#include "source/world_man_text.inc"
#else
// 0xFF keeps the rolled value; dungeonSize uses 0
WORDPARAM word_a1[] = {
    { "Bursting", 0, 900, 0xFF, 0, 0xFF, 0xFF, 1, 1, 0xFF, 0xFF, 0xFF },
    { "Hidden", 1, 900, 0xFF, 0, 0xFF, 0xFF, 0, 1, 0xFF, 0xFF, 0xFF },
    { "Expansive", 2, 900, 0xFF, 0, 0xFF, 0xFF, 1, 2, 0xFF, 0xFF, 0xFF },
    { "Boundless", 3, 900, 0xFF, 0, 0xFF, 0xFF, 2, 2, 0xFF, 0xFF, 0xFF },
    { "Closed", 4, 900, 0xFF, 0, 0xFF, 0xFF, 1, 3, 0xFF, 0xFF, 0xFF },
    { "Quiet", 5, 900, 0xFF, 0, 0xFF, 0xFF, 0, 3, 0xFF, 0xFF, 0xFF },
    { "Plenteous", 6, 900, 0xFF, 0, 0xFF, 0xFF, 2, 3, 0xFF, 0xFF, 0xFF },
    { "Collapsed", 7, 900, 0xFF, 0, 0xFF, 0xFF, 1, 4, 0xFF, 0xFF, 0xFF },
    { "Cursed", 8, 900, 0xFF, 0, 0xFF, 0xFF, 0, 4, 0xFF, 0xFF, 0xFF },
    { "Buried", 9, 900, 0xFF, 0, 0xFF, 0xFF, 2, 4, 0xFF, 0xFF, 0xFF },
    { "Lonely", 10, 900, 0xFF, 0, 0xFF, 0xFF, 0, 5, 0xFF, 0xFF, 0xFF },
    { "Great", 11, 900, 0xFF, 0, 0xFF, 0xFF, 1, 5, 0xFF, 0xFF, 0xFF },
    { "Chosen", 12, 900, 0xFF, 0, 0xFF, 0xFF, 2, 5, 0xFF, 0xFF, 0xFF },
    { "Discovered", 116, 300, 0xFF, 0, 0, 2, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "Indiscreet", 117, 300, 0xFF, 0, 1, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "Putrid", 118, 300, 0xFF, 0, 2, 1, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "Hideous", 119, 300, 0xFF, 0, 3, 2, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "Soft", 120, 300, 0xFF, 0, 4, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "Beautiful", 121, 300, 0xFF, 0, 5, 1, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "Raging", 122, 300, 0xFF, 0, 6, 2, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "Noisy", 123, 300, 0xFF, 0, 7, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "Dog Dancing", 124, 300, 0xFF, 0, 4, 1, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "Rejecting", 125, 300, 0xFF, 0, 5, 2, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "Sleepy", 126, 300, 0xFF, 0, 0, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "Sinking", 127, 300, 0xFF, 0, 1, 1, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "Greedy", 128, 300, 0xFF, 0, 2, 2, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "Voluptuous", 129, 300, 0xFF, 0, 3, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "Detestable", 130, 300, 0xFF, 0, 4, 1, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "Chronicling", 131, 999, 0xFF, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
};

WORDPARAM word_b1[] = {
    { "Passed Over", 13, 850, 0xFF, 0, 0xFF, 0xFF, 0xFF, 0xFF, -10, -10, 0xFF }, { "Forbidden", 14, 850, 0xFF, 0, 0xFF, 0xFF, 0xFF, 0xFF, -8, -8, 0xFF },
    { "Haunted", 15, 850, 0xFF, 0, 0xFF, 0xFF, 0xFF, 0xFF, -6, -6, 0xFF },       { "Corrupted", 16, 850, 0xFF, 0, 0xFF, 0xFF, 0xFF, 0xFF, -4, -4, 0xFF },
    { "Oblivious", 17, 850, 0xFF, 0, 0xFF, 0xFF, 0xFF, 0xFF, -2, -2, 0xFF },     { "Eternal", 18, 850, 0xFF, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "Smiling", 19, 850, 0xFF, 0, 0xFF, 0xFF, 0xFF, 0xFF, 2, 2, 0xFF },         { "Momentary", 20, 850, 0xFF, 0, 0xFF, 0xFF, 0xFF, 0xFF, 4, 4, 0xFF },
    { "Despaired", 21, 850, 0xFF, 0, 0xFF, 0xFF, 0xFF, 0xFF, 6, 6, 0xFF },       { "Pagan", 22, 850, 0xFF, 0, 0xFF, 0xFF, 0xFF, 0xFF, 7, 7, 0xFF },
    { "Silent", 23, 850, 0xFF, 0, 0xFF, 0xFF, 0xFF, 0xFF, 8, 8, 0xFF },          { "Distant", 24, 850, 0xFF, 0, 0xFF, 0xFF, 0xFF, 0xFF, 9, 9, 0xFF },
    { "Hopeless", 25, 850, 0xFF, 0, 0xFF, 0xFF, 0xFF, 0xFF, 10, 10, 0xFF },      { "Primitive", 132, 250, 0, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 1 },
    { "Gluttonous", 133, 250, 1, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 2 },     { "Hot-blooded", 134, 250, 2, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0 },
    { "Destroyer's", 135, 250, 3, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 1 },    { "Solitary", 136, 250, 4, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 2 },
    { "Someone's", 137, 250, 5, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0 },      { "Her", 138, 250, 6, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 1 },
    { "Law's", 139, 250, 7, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 2 },          { "Talisman", 140, 250, 8, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0 },
    { "Orange", 141, 250, 9, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 1 },         { "Organ Market", 142, 250, 10, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 2 },
    { "Agonizing", 143, 250, 0, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0 },      { "Geothermal", 144, 250, 1, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 1 },
    { "Golden", 145, 250, 2, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 2 },         { "Passionate", 296, 250, 3, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0 },
};

WORDPARAM word_c1[] = {
    { "Aqua Field", 26, 800, 10, 0, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "Holy Ground", 27, 800, 5, 0, 3, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "Sea of Sand", 28, 800, 3, 0, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "Fort Walls", 29, 800, 7, 0, 3, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "Twin Hills", 30, 800, 10, 0, 6, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "White Devil", 31, 800, 6, 0, 2, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "Hypha", 32, 800, 9, 0, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "Spiral", 33, 800, 7, 0, 4, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "Paradise", 34, 800, 8, 0, 3, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "Fiery Sands", 35, 800, 2, 0, 1, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "Great Seal", 36, 800, 0, 0, 2, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "Fertile Land", 37, 800, 8, 0, 4, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "Nothingness", 38, 800, 7, 0, 3, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "Melody", 146, 200, 0xFF, 6, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "Remnant", 147, 200, 0xFF, 7, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "March", 148, 200, 0xFF, 8, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "Giant", 149, 200, 0xFF, 9, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "Touchstone", 150, 200, 0xFF, 10, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "Sunny Demon", 151, 200, 0xFF, 1, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "Messenger", 152, 200, 0xFF, 2, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "Scent", 153, 200, 0xFF, 3, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "New Truth", 154, 200, 0xFF, 4, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "Gate", 155, 200, 0xFF, 5, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "Pilgrimage", 156, 200, 0xFF, 6, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "Scaffold", 157, 200, 0xFF, 7, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "Far Thunder", 158, 200, 0xFF, 8, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "Tri Pansy", 159, 200, 0xFF, 9, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "Treasure Gem", 160, 200, 0xFF, 10, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
};

WORDPARAM word_a2[] = {
    { "Soaring Sky", 39, 750, 0xFF, 1, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, -10, 0xFF },   { "Dolorous", 40, 750, 0xFF, 3, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, -4, 0xFF },
    { "Nameless", 41, 750, 0xFF, 4, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, -3, 0xFF },       { "Resurrecting", 42, 750, 0xFF, 4, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, -2, 0xFF },
    { "Merciless", 43, 750, 0xFF, 5, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, -1, 0xFF },      { "Dying", 44, 750, 0xFF, 5, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "Dazzling", 45, 750, 0xFF, 6, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 2, 0xFF },        { "Blooming", 46, 750, 0xFF, 7, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 4, 0xFF },
    { "Scattering", 47, 750, 0xFF, 8, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 6, 0xFF },      { "Pulsating", 48, 750, 0xFF, 9, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 8, 0xFF },
    { "Stalking", 161, 300, 0xFF, 6, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },    { "Bitter", 162, 300, 0xFF, 7, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "Barking", 163, 300, 0xFF, 8, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },     { "Reckless", 164, 300, 0xFF, 9, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "Perceived", 165, 300, 0xFF, 10, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },  { "Generous", 166, 300, 0xFF, 1, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "Obedient", 167, 300, 0xFF, 2, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },    { "Outpouring", 168, 300, 0xFF, 3, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "Capricious", 169, 300, 0xFF, 4, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },  { "Predatory", 170, 300, 0xFF, 5, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "Entwined", 171, 300, 0xFF, 6, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },    { "Abrasive", 172, 300, 0xFF, 7, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "Lightless", 173, 300, 0xFF, 8, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },   { "Shapeless", 174, 300, 0xFF, 9, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "Bottomless", 175, 300, 0xFF, 10, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
};

WORDPARAM word_b2[] = {
    { "Bounded", 49, 700, 0xFF, 0, 3, 0xFF, 0xFF, 0xFF, -10, 0xFF, 0xFF },   { "Evil-eyed", 50, 700, 0xFF, 0, 2, 0xFF, 0xFF, 0xFF, -8, 0xFF, 0xFF },
    { "Seeker's", 51, 700, 0xFF, 0, 1, 0xFF, 0xFF, 0xFF, -6, 0xFF, 0xFF },   { "Confused", 52, 700, 0xFF, 0, 3, 0xFF, 0xFF, 0xFF, -4, 0xFF, 0xFF },
    { "Grieving", 53, 700, 0xFF, 0, 0, 0xFF, 0xFF, 0xFF, -2, 0xFF, 0xFF },   { "Madness", 54, 700, 0xFF, 0, 4, 0xFF, 0xFF, 0xFF, 2, 0xFF, 0xFF },
    { "Sage's", 55, 700, 0xFF, 0, 4, 0xFF, 0xFF, 0xFF, 4, 0xFF, 0xFF },      { "Promised", 56, 700, 0xFF, 0, 7, 0xFF, 0xFF, 0xFF, 6, 0xFF, 0xFF },
    { "Fossil's", 57, 700, 0xFF, 0, 2, 0xFF, 0xFF, 0xFF, 8, 0xFF, 0xFF },    { "Worst", 58, 700, 0xFF, 0, 3, 0xFF, 0xFF, 0xFF, 10, 0xFF, 0xFF },
    { "Guffawing", 176, 250, 0xFF, 0, 0, 2, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },  { "Light Trap", 177, 250, 0xFF, 0, 1, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "Soul", 178, 250, 0xFF, 0, 2, 1, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },       { "Dusk", 179, 250, 0xFF, 0, 3, 2, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "Bemused", 180, 250, 0xFF, 0, 4, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },    { "Astigmatic", 181, 250, 0xFF, 0, 5, 1, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "Fatal", 182, 250, 0xFF, 0, 6, 2, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },      { "Unending", 183, 250, 0xFF, 0, 7, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "Survivor's", 184, 250, 0xFF, 0, 4, 1, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, { "Sacred", 185, 250, 0xFF, 0, 5, 2, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "Miracle", 186, 250, 0xFF, 0, 0, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },    { "His", 187, 250, 0xFF, 0, 1, 1, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "Ghostly", 188, 250, 0xFF, 0, 2, 2, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },    { "Vengeful", 189, 250, 0xFF, 0, 3, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "Fantasy", 190, 250, 0xFF, 0, 4, 1, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
};

WORDPARAM word_c2[] = {
    { "Abyss", 297, 650, 0xFF, 0, 0xFF, 0xFF, 0xFF, 1, 0xFF, 0xFF, 0xFF },     { "Widow", 59, 650, 5, 0, 0xFF, 0xFF, 0xFF, 1, 0xFF, 0xFF, 0xFF },
    { "Prairie", 60, 650, 10, 0, 0xFF, 0xFF, 0xFF, 2, 0xFF, 0xFF, 0xFF },      { "Judgment", 61, 650, 2, 0, 0xFF, 0xFF, 0xFF, 2, 0xFF, 0xFF, 0xFF },
    { "Furnace", 62, 650, 0, 0, 0xFF, 0xFF, 0xFF, 2, 0xFF, 0xFF, 0xFF },       { "Haunted Land", 63, 650, 4, 0, 0xFF, 0xFF, 0xFF, 3, 0xFF, 0xFF, 0xFF },
    { "Arctic", 64, 650, 5, 0, 0xFF, 0xFF, 0xFF, 3, 0xFF, 0xFF, 0xFF },        { "Walkway", 65, 650, 10, 0, 0xFF, 0xFF, 0xFF, 4, 0xFF, 0xFF, 0xFF },
    { "Milestone", 66, 650, 3, 0, 0xFF, 0xFF, 0xFF, 4, 0xFF, 0xFF, 0xFF },     { "Core", 67, 650, 1, 0, 0xFF, 0xFF, 0xFF, 5, 0xFF, 0xFF, 0xFF },
    { "Dead Lands", 191, 200, 0, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 1 },   { "Limit", 192, 200, 1, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 2 },
    { "Kaleidoscope", 193, 200, 2, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0 }, { "Impulse", 194, 200, 3, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 1 },
    { "Feeling", 195, 200, 4, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 2 },      { "Corridor", 196, 200, 5, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0 },
    { "Drift", 197, 200, 6, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 1 },        { "Cat Market", 198, 200, 7, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 2 },
    { "Sanctum", 199, 200, 8, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0 },      { "Footstep", 200, 200, 9, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 1 },
    { "Remains", 201, 200, 4, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 2 },      { "Cabbage", 202, 200, 0, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0 },
    { "Sand Trap", 203, 200, 1, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 1 },    { "Raw Ore", 204, 200, 2, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 2 },
    { "Mirror World", 205, 200, 3, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0 }, { "Wavemaster", 299, 910, 2, 0, 0xFF, 0xFF, 0xFF, 5, 0xFF, 0xFF, 0xFF },
};

WORDPARAM word_a3[] = {
    { "Chatting", 68, 600, 0xFF, 0, 3, 0xFF, 0xFF, 1, 0xFF, 6, 0xFF },      { "Tested", 69, 600, 0xFF, 0, 0, 0xFF, 0xFF, 2, 0xFF, 0xFF, 0xFF },
    { "Turbulent", 70, 600, 0xFF, 0, 4, 0xFF, 0xFF, 2, 0xFF, 6, 0xFF },     { "Rising", 71, 600, 0xFF, 0, 1, 0xFF, 0xFF, 3, 0xFF, 0xFF, 0xFF },
    { "Sorrowful", 72, 600, 0xFF, 0, 0, 0xFF, 0xFF, 3, 0xFF, 6, 0xFF },     { "Fleeting", 73, 600, 0xFF, 0, 7, 0xFF, 0xFF, 4, 0xFF, 2, 0xFF },
    { "Resonating", 74, 600, 0xFF, 0, 1, 0xFF, 0xFF, 5, 0xFF, 4, 0xFF },    { "Attracting", 206, 300, 0, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 1 },
    { "Spun", 207, 300, 1, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 2 },      { "Lost", 208, 300, 2, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0 },
    { "Incessant", 209, 300, 3, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 1 }, { "Seeding", 210, 300, 4, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 2 },
    { "Clean", 211, 300, 5, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0 },     { "Solemn", 212, 300, 6, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 1 },
    { "Unusual", 213, 300, 7, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 2 },   { "Dripping", 214, 300, 8, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0 },
    { "Ancient", 215, 300, 9, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 1 },   { "Billowing", 216, 300, 10, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 2 },
    { "Jealous", 217, 300, 0, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0 },   { "Mimic", 218, 300, 1, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 1 },
    { "Corroded", 219, 300, 2, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 2 },  { "Cracked", 220, 300, 3, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0 },
};

WORDPARAM word_b3[] = {
    { "Snaring", 75, 550, 0xFF, 0, 0xFF, 0xFF, 0xFF, 5, 1, 0xFF, 1 },
    { "Quicksilver", 76, 550, 0xFF, 0, 0xFF, 0xFF, 0xFF, 5, 2, 0xFF, 0 },
    { "Distrusting", 77, 550, 0xFF, 0, 0xFF, 0xFF, 0xFF, 5, 3, 0xFF, 1 },
    { "Implacable", 78, 550, 0xFF, 0, 0xFF, 0xFF, 0xFF, 5, 4, 0xFF, 2 },
    { "Sweltering", 79, 550, 0xFF, 0, 0xFF, 0xFF, 0xFF, 5, 5, 0xFF, 1 },
    { "Fallow", 80, 550, 0xFF, 0, 0xFF, 0xFF, 0xFF, 5, 6, 0xFF, 0 },
    { "False", 81, 550, 0xFF, 0, 0xFF, 0xFF, 0xFF, 5, 7, 0xFF, 2 },
    { "Fated", 221, 250, 0xFF, 6, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "Sea of Cloud", 222, 250, 0xFF, 7, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "Morphean", 223, 250, 0xFF, 8, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "Hard Roe", 224, 250, 0xFF, 9, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "Prejudiced", 225, 250, 0xFF, 10, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "Loose", 226, 250, 0xFF, 1, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "Lifeless", 227, 250, 0xFF, 2, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "Sun-colored", 228, 250, 0xFF, 3, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "Your", 229, 250, 0xFF, 4, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "Relativistic", 230, 250, 0xFF, 5, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "Half-boiled", 231, 250, 0xFF, 6, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "Festive", 232, 250, 0xFF, 7, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "Gambler's", 233, 250, 0xFF, 8, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "Bloody", 234, 250, 0xFF, 9, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "Windmill's", 235, 250, 0xFF, 10, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "Truth's", 298, 550, 0xFF, 0, 0xFF, 0xFF, 0xFF, 5, 8, 0xFF, 1 },
    { "Betrayed", 300, 920, 5, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
};

WORDPARAM word_c3[] = {
    { "Twins", 82, 500, 7, 8, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },       { "Valkyrie", 83, 500, 4, 5, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "Ice Wall", 84, 500, 6, 8, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },    { "Sipping Bug", 85, 500, 8, 5, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "Arena", 86, 500, 0, 8, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },       { "Chaos", 87, 500, 9, 6, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "Grasslands", 88, 500, 10, 7, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, { "Neigh", 236, 200, 0xFF, 0, 0, 2, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "500 Lohan", 237, 200, 0xFF, 0, 1, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },     { "Trajectory", 238, 200, 0xFF, 0, 2, 1, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "Projection", 239, 200, 0xFF, 0, 3, 2, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },    { "Alchemy", 240, 200, 0xFF, 0, 4, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "Crossroad", 241, 200, 0xFF, 0, 5, 1, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },     { "Ringing Ears", 242, 200, 0xFF, 0, 6, 2, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "Hog's Run", 243, 200, 0xFF, 0, 7, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },     { "Ebb and Flow", 244, 200, 0xFF, 0, 4, 1, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "Tragedy", 245, 200, 0xFF, 0, 5, 2, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },       { "Ridgeline", 246, 200, 0xFF, 0, 0, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "Clavicle", 247, 200, 0xFF, 0, 1, 1, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },      { "Compass", 248, 200, 0xFF, 0, 2, 2, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "Battlefield", 249, 200, 0xFF, 0, 3, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },   { "Whale", 250, 200, 0xFF, 0, 4, 1, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "Virgin", 302, 500, 10, 0, 6, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
};

WORDPARAM word_a4[] = {
    { "Bigoted", 89, 450, 0xFF, 5, 0xFF, 2, 0xFF, 1, 0xFF, 0xFF, 1 },       { "Screaming", 90, 450, 0xFF, 5, 0xFF, 0, 0xFF, 2, 0xFF, 0xFF, 0 },
    { "Cruel", 91, 450, 0xFF, 6, 0xFF, 1, 0xFF, 2, 0xFF, 0xFF, 1 },         { "Splendid", 92, 450, 0xFF, 7, 0xFF, 1, 0xFF, 3, 0xFF, 0xFF, 2 },
    { "Dreaming", 93, 450, 0xFF, 7, 0xFF, 0, 0xFF, 3, 0xFF, 0xFF, 1 },      { "Muted", 94, 450, 0xFF, 7, 0xFF, 2, 0xFF, 3, 0xFF, 0xFF, 0 },
    { "Rotting", 95, 450, 0xFF, 7, 0xFF, 1, 0xFF, 3, 0xFF, 0xFF, 0xFF },    { "Graceful", 96, 450, 0xFF, 8, 0xFF, 2, 0xFF, 4, 0xFF, 0xFF, 1 },
    { "Reincarnated", 97, 450, 0xFF, 10, 0xFF, 0, 0xFF, 5, 0xFF, 0xFF, 2 }, { "Intimidating", 251, 300, 0xFF, 6, 0, 2, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "Sickened", 252, 300, 0xFF, 7, 1, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },  { "Plundered", 253, 300, 0xFF, 8, 2, 1, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "Excessive", 254, 300, 0xFF, 9, 3, 2, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, { "Strayed", 0xFF, 300, 0xFF, 10, 4, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "Vaguely", 256, 300, 0xFF, 1, 5, 1, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },   { "Secretive", 257, 300, 0xFF, 2, 6, 2, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "Sleepless", 258, 300, 0xFF, 3, 7, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, { "Mysterious", 259, 300, 0xFF, 4, 4, 1, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "Writhing", 260, 300, 0xFF, 5, 5, 2, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },  { "Unspeakable", 261, 300, 0xFF, 6, 0, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "Strange", 262, 300, 0xFF, 7, 1, 1, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },   { "Unenduring", 263, 300, 0xFF, 8, 2, 2, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "Breezing", 264, 300, 0xFF, 9, 3, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },  { "Unmatched", 265, 300, 0xFF, 10, 4, 1, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
};

WORDPARAM word_b4[] = {
    { "Snowflake's", 98, 400, 6, 0, 4, 0xFF, 1, 0xFF, 5, 0xFF, 0xFF },
    { "Wind Sand's", 99, 400, 2, 0, 3, 0xFF, 2, 0xFF, 6, 0xFF, 0xFF },
    { "Vengeful", 100, 400, 0, 0, 0, 0xFF, 1, 0xFF, 7, 0xFF, 0xFF },
    { "Emerald", 101, 400, 4, 0, 2, 0xFF, 2, 0xFF, 8, 0xFF, 0xFF },
    { "Moonlit", 102, 400, 7, 0, 2, 0xFF, 0, 0xFF, 8, 0xFF, 0xFF },
    { "Starving", 103, 400, 3, 0, 0, 0xFF, 2, 0xFF, 8, 0xFF, 0xFF },
    { "Countless", 104, 400, 8, 0, 3, 0xFF, 2, 0xFF, 8, 0xFF, 0xFF },
    { "Tempting", 105, 400, 9, 0, 2, 0xFF, 2, 0xFF, 9, 0xFF, 0xFF },
    { "Purgatorial", 106, 400, 1, 0, 0, 0xFF, 1, 0xFF, 10, 0xFF, 0xFF },
    { "Imprisoned", 266, 250, 0xFF, 6, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "Disgraced", 267, 250, 0xFF, 7, 1, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "Forest Green", 268, 250, 0xFF, 8, 2, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "Abyss'", 269, 250, 0xFF, 9, 3, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "Desperate", 270, 250, 0xFF, 10, 4, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "Farewell", 271, 250, 0xFF, 1, 5, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "Mythical", 272, 250, 0xFF, 2, 6, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "Satisfying", 273, 250, 0xFF, 3, 7, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "My", 274, 250, 0xFF, 4, 4, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "Illusionary", 275, 250, 0xFF, 5, 5, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "Bird Grammar", 276, 250, 0xFF, 6, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "Reborn", 277, 250, 0xFF, 7, 1, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "Elusive", 278, 250, 0xFF, 8, 2, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "Traveler's", 279, 250, 0xFF, 9, 3, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "Pseudo", 280, 250, 0xFF, 10, 4, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "Facing Mirrors", 303, 250, 0xFF, 10, 6, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
    { "Darkside", 304, 400, 0xFF, 10, 4, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
};

WORDPARAM word_c4[] = {
    { "Capsule", 107, 350, 0xFF, 9, 7, 0xFF, 0xFF, 1, 0xFF, 5, 0xFF },         { "Fate Castle", 108, 350, 0xFF, 8, 7, 0xFF, 0xFF, 1, 0xFF, 6, 0xFF },
    { "Scars", 109, 350, 0xFF, 7, 7, 0xFF, 0xFF, 1, 0xFF, 7, 0xFF },           { "Nobleman", 110, 350, 0xFF, 6, 7, 0xFF, 0xFF, 1, 0xFF, 8, 0xFF },
    { "Gravestone", 111, 350, 0xFF, 5, 7, 0xFF, 0xFF, 1, 0xFF, 8, 0xFF },      { "Dry Sea", 112, 350, 0xFF, 4, 7, 0xFF, 0xFF, 1, 0xFF, 8, 0xFF },
    { "Sacrifice", 113, 350, 0xFF, 3, 7, 0xFF, 0xFF, 1, 0xFF, 8, 0xFF },       { "Fallen Angel", 114, 350, 0xFF, 2, 7, 0xFF, 0xFF, 1, 0xFF, 9, 0xFF },
    { "Altar", 115, 350, 0xFF, 1, 7, 0xFF, 0xFF, 1, 0xFF, 10, 0xFF },          { "Fort", 281, 250, 0xFF, 0, 0xFF, 2, 0xFF, 0xFF, 0xFF, 0xFF, 1 },
    { "Stray Bull", 282, 250, 0xFF, 0, 0xFF, 0, 0xFF, 0xFF, 0xFF, 0xFF, 2 },   { "Excavation", 283, 250, 0xFF, 0, 0xFF, 1, 0xFF, 0xFF, 0xFF, 0xFF, 0 },
    { "Duel", 284, 250, 0xFF, 0, 0xFF, 2, 0xFF, 0xFF, 0xFF, 0xFF, 1 },         { "Secret Tower", 285, 250, 0xFF, 0, 0xFF, 0, 0xFF, 0xFF, 0xFF, 0xFF, 2 },
    { "Pure Defense", 286, 250, 0xFF, 0, 0xFF, 1, 0xFF, 0xFF, 0xFF, 0xFF, 0 }, { "Downy Growth", 287, 250, 0xFF, 0, 0xFF, 2, 0xFF, 0xFF, 0xFF, 0xFF, 1 },
    { "Safe Haven", 288, 250, 0xFF, 0, 0xFF, 0, 0xFF, 0xFF, 0xFF, 0xFF, 2 },   { "Lyric Poet", 289, 250, 0xFF, 0, 0xFF, 1, 0xFF, 0xFF, 0xFF, 0xFF, 0 },
    { "Code", 290, 250, 0xFF, 0, 0xFF, 2, 0xFF, 0xFF, 0xFF, 0xFF, 1 },         { "Treasury", 291, 250, 0xFF, 0, 0xFF, 0, 0xFF, 0xFF, 0xFF, 0xFF, 2 },
    { "Night Grass", 292, 250, 0xFF, 0, 0xFF, 1, 0xFF, 0xFF, 0xFF, 0xFF, 0 },  { "Crack", 293, 250, 0xFF, 0, 0xFF, 2, 0xFF, 0xFF, 0xFF, 0xFF, 1 },
    { "Frontline", 294, 250, 0xFF, 0, 0xFF, 0, 0xFF, 0xFF, 0xFF, 0xFF, 2 },    { "Den", 295, 250, 0xFF, 0, 0xFF, 1, 0xFF, 0xFF, 0xFF, 0xFF, 0 },
    { "Knights", 301, 930, 1, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF },
};
#endif

WORLD_MAN* worldman = new WORLD_MAN;

// Indexed by dungeon size
DUNGEON_INFO dungeonData[] = {
    { 2, 5 }, { 2, 5 }, { 2, 7 }, { 3, 7 }, { 3, 9 }, { 4, 7 }, { 4, 9 }, { 4, 11 }, { 5, 7 }, { 5, 9 }, { 5, 11 },
};

#ifdef VERSION_JP
EVENTAREA_INFO eventAreaInfo[] = {
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 1, 0, 0, 0, 0, 0, 0, 0, 1, 3, 10, 0, 0, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 2, 0, 0, 0, 0, 0, 0, 0, 1, 3, 10, 0, 0, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 3, 0, 0, 0, 0, 0, 0, 0, 1, 3, 10, 0, 0, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 4, 0, 0, 0, 0, 0, 0, 0, 1, 3, 10, 0, 0, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 5, 0, 0, 0, 0, 0, 0, 0, 1, 3, 10, 0, 0, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 6, 0, 0, 0, 0, 0, 0, 0, 1, 3, 10, 0, 0, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 7, 0, 0, 0, 0, 0, 0, 0, 1, 3, 10, 0, 0, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 8, 0, 0, 0, 0, 0, 0, 0, 1, 3, 10, 0, 0, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 9, 0, 0, 0, 0, 0, 0, 0, 1, 3, 10, 0, 0, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 10, 0, 0, 0, 0, 0, 0, 0, 1, 3, 10, 0, 0, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 11, 0, 0, 0, 0, 0, 0, 0, 1, 3, 10, 0, 0, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 12, 0, 0, 0, 0, 0, 0, 0, 1, 3, 10, 0, 0, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 14, "萌え立つ", "過越しの", "碧野", 0, 0xFF, 0, 0, 0, 2, 10, 0, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Bursting Passed Over Aqua Field
    { 15, "隠されし", "禁断の", "聖域", 0, 1, 5, 5, 1, 2, 0xFF, 0xFF, 0, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Hidden Forbidden Holy Ground
    { 17, "茫漠たる", "騒霊の", "沙海", 0, 1, 11, 11, 0, 3, 3, 0, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Expansive Haunted Sea of Sand
    { 18, "果てなき", "大罪の", "累壁", 0, 1, 43, 43, 0, 3, 7, 2, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Boundless Corrupted Fort Walls
    { 19, "閉ざされし", "忘却の", "双丘", 0, 1, 56, 56, 0, 3, 10, 2, 1, { 12, 2, 0, 0, 0, 0, 0, 0 } }, // Closed Oblivious Twin Hills
    { 20, "静穏なる", "久遠の", "白魔", 1, 1, 0, 0, 0, 3, 5, 2, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Quiet Eternal White Devil
    { 21, "豊穣なる", "微笑の", "菌糸", 0, 1, 84, 84, 0, 2, 9, 0, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Plenteous Smiling Hypha
    { 22, "瓦解せる", "刹那の", "螺旋", 1, 1, 22, 22, 0, 3, 7, 2, 1, { 13, 1, 0, 2, 0, 0, 0, 0 } }, // Collapsed Momentary Spiral
    { 23, "呪われし", "失意の", "楽園", 1, 1, 38, 38, 0, 3, 8, 3, 1, { 16, 1, 0, 3, 1, 2, 0, 0 } }, // Cursed Despaired Paradise
    { 24, "埋もれし", "異教の", "熱砂", 0, 1, 116, 116, 0, 2, 3, 1, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Buried Pagan Fiery Sands
    { 25, "孤立せる", "沈黙の", "大蓋", 0, 1, 123, 123, 0, 3, 6, 0, 1, { 14, 1, 1, 4, 2, 1, 0, 0 } }, // Lonely Silent Great Seal
    { 26, "大いなる", "最果ての", "沃土", 1, 1, 72, 72, 0, 2, 8, 3, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Great Distant Fertile Land
    { 27, "選ばれし", "絶望の", "虚無", 1, 1, 104, 104, 0, 3, 7, 2, 1, { 15, 1, 0, 1, 1, 4, 2, 1 } }, // Chosen Hopeless Nothingness
    { 16, "忌まわしき", "誰がための", "巨人", 0, 1, 105, 105, 1, 2, 0xFF, 0xFF, 1, { 19, 1, 0, 0, 0, 0, 0, 0 } }, // Hideous Someone's Giant
    { 28, "疎ましき", "金色の", "陽鬼", 0, 3, 0, 0, 0, 2, 10, 0, 0, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Detestable Golden Sunny Demon
    { 29, "露見せる", "原初の", "試金石", 0, 1, 0, 0, 0, 2, 2, 1, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Discovered Primitive Touchstone
    { 30, "心なき", "過食の", "巡礼", 0, 1, 22, 22, 0, 2, 7, 0, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Indiscreet Gluttonous Pilgrimage
    { 31, "鼻曲がる", "沸血の", "処刑場", 0, 1, 96, 96, 0, 2, 9, 0, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Putrid Hot-blooded Scaffold
    { 32, "忌まわしき", "破壊者の", "遠雷", 0, 1, 66, 66, 0, 2, 1, 3, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Hideous Destroyer's Far Thunder
    { 33, "柔らかき", "孤高の", "三色すみれ", 1, 1, 6, 6, 0, 2, 4, 0, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Soft Solitary Tri Pansy
    { 34, "美しき", "誰がための", "宝珠", 1, 1, 19, 19, 0, 2, 10, 1, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Beautiful Someone's Treasure Gem
    { 35, "激怒する", "情熱の", "旋律", 0, 1, 43, 43, 0, 2, 0, 0, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Raging Passionate Melody
    { 36, "悩ましき", "彼女の", "残留思念", 0, 1, 11, 16, 0, 2, 0, 3, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Voluptuous Her Remnant
    { 37, "忌まわしき", "臓器売りの", "処刑場", 0, 1, 84, 89, 0, 2, 9, 2, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Hideous Organ Market Scaffold
    { 38, "犬踊る", "情熱の", "三色すみれ", 1, 1, 22, 27, 0, 2, 7, 0, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Dog Dancing Passionate Tri Pansy
    { 39, "疎ましき", "金色の", "使い魔", 0, 3, 23, 0, 0, 2, 3, 0, 0, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Detestable Golden Messenger
    { 40, "疎ましき", "金色の", "香り", 0, 3, 56, 0, 0, 2, 6, 0, 0, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Detestable Golden Scent
    { 41, "疎ましき", "金色の", "新事実", 0, 3, 85, 0, 0, 2, 7, 0, 0, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Detestable Golden New Truth
    { 42, "疎ましき", "金色の", "門", 0, 3, 125, 0, 0, 2, 9, 0, 0, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Detestable Golden Gate
    { 43, "空疎なる", "因縁の", "深淵", 1, 1, 0, 0, 1, 2, 0xFF, 0xFF, 0, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Soaring Sky Bounded Abyss
    { 44, "哀切なる", "邪眼の", "未亡人", 2, 1, 0, 0, 0, 3, 5, 2, 1, { 15, 1, 0, 0, 0, 0, 0, 0 } }, // Dolorous Evil-eyed Widow
    { 45, "名もなき", "希求者の", "風野", 2, 1, 6, 6, 0, 3, 10, 0, 1, { 1, 2, 0, 0, 0, 0, 0, 0 } }, // Nameless Seeker's Prairie
    { 46, "蘇生する", "惑乱の", "裁き", 2, 1, 24, 24, 0, 3, 2, 1, 1, { 12, 2, 3, 1, 4, 1, 0, 0 } }, // Resurrecting Confused Judgment
    { 47, "容赦なき", "嘆きの", "竃", 2, 1, 42, 42, 0, 3, 0, 3, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Merciless Grieving Furnace
    { 48, "滅びゆく", "狂乱の", "魔境", 2, 1, 60, 60, 0, 3, 4, 0, 1, { 13, 1, 1, 2, 3, 1, 5, 1 } }, // Dying Madness Haunted Land
    { 49, "まばゆき", "賢者の", "極北", 2, 1, 89, 89, 0, 2, 5, 2, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Dazzling Sage's Arctic
    { 50, "花開く", "約束の", "散歩道", 2, 1, 101, 101, 0, 3, 10, 0, 1, { 3, 2, 4, 3, 5, 2, 0, 0 } }, // Blooming Promised Walkway
    { 51, "散逸する", "化石の", "道標", 2, 1, 107, 107, 0, 3, 3, 0, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Scattering Fossil's Milestone
    { 52, "脈動する", "最悪の", "中心核", 2, 1, 119, 119, 0, 3, 1, 3, 1, { 14, 1, 16, 1, 4, 3, 5, 3 } }, // Pulsating Worst Core
    { 53, "疎ましき", "逆襲の", "陽鬼", 2, 3, 0, 0, 0, 2, 0xFF, 0xFF, 0, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Detestable Vengeful Sunny Demon
    { 54, "疎ましき", "逆襲の", "使い魔", 2, 3, 20, 0, 0, 2, 0xFF, 0xFF, 0, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Detestable Vengeful Messenger
    { 55, "疎ましき", "逆襲の", "香り", 2, 3, 42, 0, 0, 2, 0xFF, 0xFF, 0, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Detestable Vengeful Scent
    { 56, "疎ましき", "逆襲の", "新事実", 2, 3, 60, 0, 0, 2, 0xFF, 0xFF, 0, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Detestable Vengeful New Truth
    { 57, "疎ましき", "逆襲の", "門", 2, 3, 89, 0, 0, 2, 0xFF, 0xFF, 0, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Detestable Vengeful Gate
    { 58, "光なき", "最果ての", "死地", 2, 1, 18, 18, 0, 2, 0xFF, 0xFF, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Lightless Distant Dead Lands
    { 59, "にじり寄る", "沈黙の", "足音", 2, 1, 48, 48, 0, 2, 0xFF, 0xFF, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Stalking Silent Footstep
    { 60, "瓦解せる", "異教の", "遺跡群", 2, 1, 12, 12, 0, 2, 7, 0xFF, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Collapsed Pagan Remains
    { 61, "姿なき", "騒霊の", "聖域", 2, 1, 54, 54, 0, 2, 8, 0, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Shapeless Haunted Holy Ground
    { 62, "静穏なる", "忘却の", "水芭蕉", 2, 1, 30, 30, 0, 2, 0xFF, 0xFF, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Quiet Oblivious Cabbage
    { 63, "ほろ苦き", "沸血の", "砂地獄", 2, 1, 72, 72, 0, 2, 0xFF, 0xFF, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Bitter Hot-blooded Sand Trap
    { 64, "底知れぬ", "絶望の", "足音", 2, 1, 66, 66, 0, 2, 0xFF, 0xFF, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Bottomless Hopeless Footstep
    { 65, "底知れぬ", "大笑いの", "造岩物質", 2, 1, 36, 36, 0, 2, 0xFF, 0xFF, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Bottomless Guffawing Raw Ore
    { 66, "ほろ苦き", "夢幻の", "鏡像世界", 1, 1, 118, 118, 1, 2, 0xFF, 0xFF, 1, { 20, 1, 0, 0, 0, 0, 0, 0 } }, // Bitter Fantasy Mirror World
    { 68, "移り気な", "堂々巡りの", "回廊", 2, 1, 57, 57, 0, 2, 0xFF, 0xFF, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Capricious Unending Corridor
    { 69, "底知れぬ", "魂の", "万華鏡", 2, 1, 95, 95, 0, 2, 0xFF, 0xFF, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Bottomless Soul Kaleidoscope
    { 70, "光なき", "不可侵の", "遺跡群", 2, 1, 113, 113, 0, 2, 0xFF, 0xFF, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Lightless Sacred Remains
    { 120, "拒絶する", "忘却の", "呪紋使い", 1, 1, 47, 119, 0, 2, 10, 0, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Rejecting Oblivious Wavemaster
    { 13, "脈動する", "真実の", "中心核", 2, 0, 0, 0, 1, 3, 10, 0, 0, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Pulsating Truth's Core
    { 67, "ほろ苦き", "夢幻の", "鏡像世界", 1, 1, 85, 85, 1, 2, 0xFF, 0xFF, 1, { 20, 1, 0, 0, 0, 0, 0, 0 } }, // Bitter Fantasy Mirror World
    { 71, "談笑する", "謀略の", "双子", 3, 1, 0, 0, 0, 3, 7, 2, 1, { 4, 2, 0, 0, 0, 0, 0, 0 } }, // Chatting Snaring Twins
    { 72, "試されし", "光速の", "戦乙女", 3, 1, 9, 15, 0, 3, 4, 0, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Tested Quicksilver Valkyrie
    { 73, "逆巻ける", "不信の", "氷壁", 3, 1, 18, 35, 0, 3, 6, 0, 1, { 14, 4, 6, 1, 7, 1, 0, 0 } }, // Turbulent Distrusting Ice Wall
    { 74, "満ち溢る", "不倶戴天の", "すすり虫", 3, 1, 33, 60, 0, 3, 8, 3, 1, { 15, 1, 7, 2, 8, 2, 0, 0 } }, // Rising Implacable Sipping Bug
    { 75, "涙する", "焦熱の", "闘技場", 3, 1, 51, 75, 0, 3, 0, 3, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Sorrowful Sweltering Arena
    { 76, "定めなき", "朽葉色の", "混沌", 3, 1, 63, 85, 0, 3, 7, 0, 1, { 6, 1, 7, 2, 8, 2, 16, 1 } }, // Fleeting Fallow Chaos
    { 77, "共鳴する", "偽りの", "休耕地", 3, 1, 57, 95, 0, 3, 10, 0, 1, { 6, 1, 7, 3, 8, 1, 17, 1 } }, // Resonating False Grasslands
    { 78, "疎ましき", "勝負師の", "陽鬼", 3, 3, 0, 0, 0, 2, 0xFF, 0xFF, 0, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Detestable Gambler's Sunny Demon
    { 79, "疎ましき", "勝負師の", "使い魔", 3, 3, 9, 0, 0, 2, 0xFF, 0xFF, 0, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Detestable Gambler's Messenger
    { 80, "疎ましき", "勝負師の", "香り", 3, 3, 18, 0, 0, 2, 6, 3, 0, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Detestable Gambler's Scent
    { 81, "疎ましき", "勝負師の", "新事実", 3, 3, 33, 0, 0, 2, 0xFF, 0xFF, 0, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Detestable Gambler's New Truth
    { 82, "疎ましき", "勝負師の", "門", 3, 3, 51, 0, 0, 2, 0xFF, 0xFF, 0, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Detestable Gambler's Gate
    { 83, "惹かれあう", "運命の", "満ち引き", 3, 1, 3, 15, 0, 2, 0xFF, 0xFF, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Attracting Fated Ebb and Flow
    { 84, "紡がれし", "鮮血の", "悲劇", 3, 1, 21, 15, 0, 2, 7, 1, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Spun Bloody Tragedy
    { 85, "茫漠たる", "大罪の", "稜線", 3, 1, 39, 25, 0, 2, 0xFF, 0xFF, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Expansive Corrupted Ridgeline
    { 86, "滅びゆく", "風車の", "いななき", 3, 1, 42, 25, 0, 2, 0xFF, 0xFF, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Dying Windmill's Neigh
    { 87, "哀切なる", "約束の", "鎖骨", 3, 1, 27, 35, 0, 2, 0xFF, 0xFF, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Dolorous Promised Clavicle
    { 88, "空疎なる", "狂乱の", "羅針盤", 3, 1, 33, 35, 0, 2, 8, 5, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Soaring Sky Madness Compass
    { 89, "滅びゆく", "嘆きの", "古戦場", 3, 1, 45, 45, 0, 2, 7, 4, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Dying Grieving Battlefield
    { 90, "ひび割れた", "最悪の", "道標", 3, 1, 15, 45, 0, 2, 0xFF, 0xFF, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Cracked Worst Milestone
    { 91, "脈動する", "雲海の", "勇魚", 2, 1, 78, 55, 1, 2, 0xFF, 0xFF, 0, { 21, 1, 0, 0, 0, 0, 0, 0 } }, // Pulsating Sea of Cloud Whale
    { 92, "ざわめく", "不可侵の", "耳鳴り", 3, 1, 71, 55, 0, 2, 0xFF, 0xFF, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Noisy Sacred Ringing Ears
    { 93, "非凡なる", "妖気の", "残留思念", 3, 1, 77, 65, 0, 2, 0xFF, 0xFF, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Unusual Ghostly Remnant
    { 94, "吠え猛る", "沸血の", "五百羅漢", 3, 1, 83, 65, 0, 2, 0xFF, 0xFF, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Barking Hot-blooded 500 Lohan
    { 95, "年経た", "破壊者の", "古戦場", 3, 1, 89, 75, 0, 2, 0xFF, 0xFF, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Ancient Destroyer's Battlefield
    { 96, "欲深き", "勝負師の", "吹き溜まり", 3, 1, 95, 75, 0, 2, 0xFF, 0xFF, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Greedy Gambler's Drift
    { 97, "試されし", "夢産みの", "練金術", 3, 1, 101, 85, 0, 2, 7, 0, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Tested Morphean Alchemy
    { 98, "からみつく", "偏愛の", "混沌", 3, 1, 107, 95, 0, 2, 0xFF, 0xFF, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Entwined Prejudiced Chaos
    { 99, "舌を出す", "偽りの", "悲劇", 3, 1, 113, 105, 0, 2, 1, 0, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Abrasive False Tragedy
    { 121, "にじり寄る", "裏切りの", "虚無", 2, 1, 81, 120, 0, 2, 5, 2, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Stalking Betrayed Nothingness
    { 123, "心広き", "困惑の", "聖女", 3, 1, 83, 65, 0, 2, 5, 0, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Generous Bemused Virgin
    { 100, "頑迷なる", "六花の", "被膜", 4, 1, 10, 15, 0, 3, 6, 0, 1, { 2, 3, 4, 3, 7, 2, 8, 2 } }, // Bigoted Snowflake's Capsule
    { 101, "絶叫する", "風紋の", "宿命城", 3, 1, 20, 35, 0, 3, 2, 1, 1, { 12, 1, 6, 3, 7, 2, 9, 2 } }, // Screaming Wind Sand's Fate Castle
    { 102, "過酷なる", "復讐の", "傷痕", 4, 1, 30, 45, 0, 3, 0, 3, 1, { 12, 1, 6, 2, 7, 2, 9, 2 } }, // Cruel Vengeful Scars
    { 103, "華麗なる", "翠緑の", "貴公子", 4, 1, 40, 55, 0, 3, 4, 0, 1, { 0, 3, 4, 3, 8, 3, 10, 3 } }, // Splendid Emerald Nobleman
    { 104, "夢喰らう", "月下の", "墓標", 4, 1, 50, 65, 0, 3, 7, 2, 1, { 1, 3, 5, 3, 9, 3, 10, 3 } }, // Dreaming Moonlit Gravestone
    { 105, "物言わぬ", "空腹の", "干海", 4, 1, 60, 75, 0, 3, 3, 0, 1, { 2, 3, 6, 3, 9, 3, 11, 3 } }, // Muted Starving Dry Sea
    { 106, "腐敗せる", "億千万の", "生贄", 4, 1, 70, 85, 0, 3, 8, 3, 1, { 3, 3, 7, 3, 9, 3, 10, 3 } }, // Rotting Countless Sacrifice
    { 107, "たおやかな", "誘惑の", "堕天使", 3, 1, 80, 95, 0, 3, 9, 0, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Graceful Tempting Fallen Angel
    { 108, "輪廻する", "煉獄の", "祭壇", 0, 1, 110, 110, 0, 3, 1, 3, 1, { 22, 1, 23, 1, 24, 1, 25, 1 } }, // Reincarnated Purgatorial Altar
    { 109, "疎ましき", "神出鬼没の", "陽鬼", 4, 3, 0, 0, 0, 2, 255, 255, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Detestable Elusive Sunny Demon
    { 110, "疎ましき", "神出鬼没の", "使い魔", 4, 3, 0, 0, 0, 2, 255, 255, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Detestable Elusive Messenger
    { 111, "疎ましき", "神出鬼没の", "香り", 4, 3, 0, 0, 0, 2, 255, 255, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Detestable Elusive Scent
    { 112, "疎ましき", "神出鬼没の", "新事実", 4, 3, 0, 0, 0, 2, 255, 255, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Detestable Elusive New Truth
    { 113, "疎ましき", "神出鬼没の", "門", 4, 3, 0, 0, 0, 2, 255, 255, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Detestable Elusive Gate
    { 114, "風遊ぶ", "賢者の", "散歩道", 3, 1, 45, 45, 0, 2, 255, 255, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Breezing Sage's Walkway
    { 115, "瓦解せる", "旅人の", "砦", 4, 1, 55, 55, 0, 2, 255, 255, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Collapsed Traveler's Fort
    { 116, "名もなき", "見せかけの", "沙海", 3, 1, 65, 65, 0, 2, 255, 255, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Nameless Pseudo Sea of Sand
    { 117, "比類なき", "最悪の", "深淵", 3, 1, 75, 75, 0, 2, 255, 255, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Unmatched Worst Abyss
    { 118, "病める", "囚われの", "堕天使", 4, 1, 100, 100, 0, 2, 255, 255, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Sickened Imprisoned Fallen Angel
    { 119, "輪廻する", "神出鬼没の", "叙情詩人", 4, 1, 110, 110, 0, 2, 255, 255, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Reincarnated Elusive Lyric Poet
    { 122, "従順なる", "誰がための", "騎士団", 4, 1, 110, 110, 0, 2, 1, 3, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Obedient Someone's Knights
    { 124, "激怒する", "合わせ鏡の", "聖女", 4, 1, 83, 65, 0, 2, 255, 255, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Raging Facing Mirrors Virgin
    { 125, "隠されし", "始まりの", "聖域", 4, 1, 117, 117, 0, 2, 255, 255, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Hidden Darkside Holy Ground
};

// Replace areas 71 and 47 once event 217 is done or from volume 3 on
// Chatting Snaring Twins
EVENTAREA_INFO eventAreaInfo2 = { 71, "談笑する", "謀略の", "双子", 3, 1, 119, 119, 0, 3, 7, 2, 1, { 4, 2, 0, 0, 0, 0, 0, 0 } };
// Merciless Grieving Furnace
EVENTAREA_INFO eventAreaInfo3 = { 47, "容赦なき", "嘆きの", "竃", 2, 1, 42, 122, 0, 3, 0, 3, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } };
#elif defined(VERSION_KR)
EVENTAREA_INFO eventAreaInfo[] = {
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 1, 0, 0, 0, 0, 0, 0, 0, 1, 3, 10, 0, 0, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 2, 0, 0, 0, 0, 0, 0, 0, 1, 3, 10, 0, 0, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 3, 0, 0, 0, 0, 0, 0, 0, 1, 3, 10, 0, 0, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 4, 0, 0, 0, 0, 0, 0, 0, 1, 3, 10, 0, 0, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 5, 0, 0, 0, 0, 0, 0, 0, 1, 3, 10, 0, 0, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 6, 0, 0, 0, 0, 0, 0, 0, 1, 3, 10, 0, 0, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 7, 0, 0, 0, 0, 0, 0, 0, 1, 3, 10, 0, 0, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 8, 0, 0, 0, 0, 0, 0, 0, 1, 3, 10, 0, 0, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 9, 0, 0, 0, 0, 0, 0, 0, 1, 3, 10, 0, 0, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 10, 0, 0, 0, 0, 0, 0, 0, 1, 3, 10, 0, 0, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 11, 0, 0, 0, 0, 0, 0, 0, 1, 3, 10, 0, 0, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 12, 0, 0, 0, 0, 0, 0, 0, 1, 3, 10, 0, 0, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 14, "싹이트는", "지나간", "푸른들판", 0, 0xFF, 0, 0, 0, 2, 10, 0, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 15, "숨겨진", "금단의", "성역", 0, 1, 5, 5, 1, 2, 0xFF, 0xFF, 0, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 17, "망막한", "영령의", "사해", 0, 1, 11, 11, 0, 3, 3, 0, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 18, "끝없는", "대죄의", "성벽", 0, 1, 43, 43, 0, 3, 7, 2, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 19, "갇힌", "망각의", "쌍둥이언덕", 0, 1, 56, 56, 0, 3, 10, 2, 1, { 12, 2, 0, 0, 0, 0, 0, 0 } },
    { 20, "정온한", "영원의", "백마", 1, 1, 0, 0, 0, 3, 5, 2, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 21, "풍부한", "미소의", "균계", 0, 1, 84, 84, 0, 2, 9, 0, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 22, "와해되는", "찰나의", "나선", 1, 1, 22, 22, 0, 3, 7, 2, 1, { 13, 1, 0, 2, 0, 0, 0, 0 } },
    { 23, "저주받은", "실의의", "낙원", 1, 1, 38, 38, 0, 3, 8, 3, 1, { 16, 1, 0, 3, 1, 2, 0, 0 } },
    { 24, "매장한", "이교의", "열사", 0, 1, 116, 116, 0, 2, 3, 1, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 25, "독립시킨", "침묵의", "큰항아리", 0, 1, 123, 123, 0, 3, 6, 0, 1, { 14, 1, 1, 4, 2, 1, 0, 0 } },
    { 26, "위대한", "땅끝의", "옥토", 1, 1, 72, 72, 0, 2, 8, 3, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 27, "선택된", "절망의", "허무", 1, 1, 104, 104, 0, 3, 7, 2, 1, { 15, 1, 0, 1, 1, 4, 2, 1 } },
    { 16, "불길한", "누군가를 위한", "거인", 0, 1, 105, 105, 1, 2, 0xFF, 0xFF, 1, { 19, 1, 0, 0, 0, 0, 0, 0 } },
    { 28, "지겨운", "금색의", "양귀", 0, 3, 0, 0, 0, 2, 10, 0, 0, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 29, "폭로된", "원초의", "시금석", 0, 1, 0, 0, 0, 2, 2, 1, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 30, "마음없는", "과식의", "순례", 0, 1, 22, 22, 0, 2, 7, 0, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 31, "코가틀어진", "용혈의", "처형장", 0, 1, 96, 96, 0, 2, 9, 0, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 32, "불길한", "파괴자의", "원뇌", 0, 1, 66, 66, 0, 2, 1, 3, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 33, "부드러운", "고독의", "삼색제비꽃", 1, 1, 6, 6, 0, 2, 4, 0, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 34, "아름다운", "누군가를 위한", "구슬", 1, 1, 19, 19, 0, 2, 10, 1, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 35, "격노하는", "정열의", "선율", 0, 1, 43, 43, 0, 2, 0, 0, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 36, "고통스러운", "그녀의", "잔류사념", 0, 1, 11, 16, 0, 2, 0, 3, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 37, "불길한", "장기팔이의", "처형장", 0, 1, 84, 89, 0, 2, 9, 2, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 38, "개춤추는", "정열의", "삼색제비꽃", 1, 1, 22, 27, 0, 2, 7, 0, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 39, "지겨운", "금색의", "메신저", 0, 3, 23, 0, 0, 2, 3, 0, 0, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 40, "지겨운", "금색의", "향기", 0, 3, 56, 0, 0, 2, 6, 0, 0, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 41, "지겨운", "금색의", "신사실", 0, 3, 85, 0, 0, 2, 7, 0, 0, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 42, "지겨운", "금색의", "문", 0, 3, 125, 0, 0, 2, 9, 0, 0, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 43, "공허한", "인연의", "심연", 1, 1, 0, 0, 1, 2, 0xFF, 0xFF, 0, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 44, "애절한", "사안의", "미망인", 2, 1, 0, 0, 0, 3, 5, 2, 1, { 15, 1, 0, 0, 0, 0, 0, 0 } },
    { 45, "이름도없는", "구도자의", "풍야", 2, 1, 6, 6, 0, 3, 10, 0, 1, { 1, 2, 0, 0, 0, 0, 0, 0 } },
    { 46, "소생하는", "환란의", "재판", 2, 1, 24, 24, 0, 3, 2, 1, 1, { 12, 2, 3, 1, 4, 1, 0, 0 } },
    { 47, "용서없는", "한탄의", "용광로", 2, 1, 42, 42, 0, 3, 0, 3, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 48, "망해가는", "광란의", "마경", 2, 1, 60, 60, 0, 3, 4, 0, 1, { 13, 1, 1, 2, 3, 1, 5, 1 } },
    { 49, "눈부신", "현자의", "극도", 2, 1, 89, 89, 0, 2, 5, 2, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 50, "꽃이피는", "약속의", "산책길", 2, 1, 101, 101, 0, 3, 10, 0, 1, { 3, 2, 4, 3, 5, 2, 0, 0 } },
    { 51, "산란하는", "화석의", "도표", 2, 1, 107, 107, 0, 3, 3, 0, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 52, "맥동하는", "최악의", "중심핵", 2, 1, 119, 119, 0, 3, 1, 3, 1, { 14, 1, 16, 1, 4, 3, 5, 3 } },
    { 53, "지겨운", "역습의", "양귀", 2, 3, 0, 0, 0, 2, 0xFF, 0xFF, 0, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 54, "지겨운", "역습의", "메신저", 2, 3, 20, 0, 0, 2, 0xFF, 0xFF, 0, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 55, "지겨운", "역습의", "향기", 2, 3, 42, 0, 0, 2, 0xFF, 0xFF, 0, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 56, "지겨운", "역습의", "신사실", 2, 3, 60, 0, 0, 2, 0xFF, 0xFF, 0, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 57, "지겨운", "역습의", "문", 2, 3, 89, 0, 0, 2, 0xFF, 0xFF, 0, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 58, "빛없는", "땅끝의", "사지", 2, 1, 18, 18, 0, 2, 0xFF, 0xFF, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 59, "다가가는", "침묵의", "발소리", 2, 1, 48, 48, 0, 2, 0xFF, 0xFF, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 60, "와해되는", "이교의", "유적군", 2, 1, 12, 12, 0, 2, 7, 0xFF, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 61, "형태없는", "영령의", "성역", 2, 1, 54, 54, 0, 2, 8, 0, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 62, "정온한", "망각의", "양배추", 2, 1, 30, 30, 0, 2, 0xFF, 0xFF, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 63, "씁쓸한", "용혈의", "모래지옥", 2, 1, 72, 72, 0, 2, 0xFF, 0xFF, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 64, "한없는", "절망의", "발소리", 2, 1, 66, 66, 0, 2, 0xFF, 0xFF, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 65, "한없는", "비웃음의", "조암물질", 2, 1, 36, 36, 0, 2, 0xFF, 0xFF, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 66, "씁쓸한", "몽환의", "거울세계", 1, 1, 118, 118, 1, 2, 0xFF, 0xFF, 1, { 20, 1, 0, 0, 0, 0, 0, 0 } },
    { 68, "변덕스러운", "순회의", "복도", 2, 1, 57, 57, 0, 2, 0xFF, 0xFF, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 69, "한없는", "혼의", "만화경", 2, 1, 95, 95, 0, 2, 0xFF, 0xFF, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 70, "빛없는", "불가침의", "유적군", 2, 1, 113, 113, 0, 2, 0xFF, 0xFF, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 120, "거절하는", "망각의", "주문사", 1, 1, 47, 119, 0, 2, 10, 0, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 13, "맥동하는", "진실의", "중심핵", 2, 0, 0, 0, 1, 3, 10, 0, 0, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 67, "씁쓸한", "몽환의", "거울세계", 1, 1, 85, 85, 1, 2, 0xFF, 0xFF, 1, { 20, 1, 0, 0, 0, 0, 0, 0 } },
    { 71, "담소하는", "계략의", "쌍둥이", 3, 1, 0, 0, 0, 3, 7, 2, 1, { 4, 2, 0, 0, 0, 0, 0, 0 } },
    { 72, "시험받는", "광속의", "전쟁의여신", 3, 1, 9, 15, 0, 3, 4, 0, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 73, "사나운", "불신의", "얼음벽", 3, 1, 18, 35, 0, 3, 6, 0, 1, { 14, 4, 6, 1, 7, 1, 0, 0 } },
    { 74, "흘러넘치는", "무자비한", "거미", 3, 1, 33, 60, 0, 3, 8, 3, 1, { 15, 1, 7, 2, 8, 2, 0, 0 } },
    { 75, "비탄에잠긴", "땀투성이의", "투기장", 3, 1, 51, 75, 0, 3, 0, 3, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 76, "무상한", "담황갈색의", "혼돈", 3, 1, 63, 85, 0, 3, 7, 0, 1, { 6, 1, 7, 2, 8, 2, 16, 1 } },
    { 77, "공명하는", "거짓의", "휴식처", 3, 1, 57, 95, 0, 3, 10, 0, 1, { 6, 1, 7, 3, 8, 1, 17, 1 } },
    { 78, "지겨운", "승부사의", "양귀", 3, 3, 0, 0, 0, 2, 0xFF, 0xFF, 0, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 79, "지겨운", "승부사의", "메신저", 3, 3, 9, 0, 0, 2, 0xFF, 0xFF, 0, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 80, "지겨운", "승부사의", "향기", 3, 3, 18, 0, 0, 2, 6, 3, 0, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 81, "지겨운", "승부사의", "신사실", 3, 3, 33, 0, 0, 2, 0xFF, 0xFF, 0, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 82, "지겨운", "승부사의", "문", 3, 3, 51, 0, 0, 2, 0xFF, 0xFF, 0, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 83, "서로끌린", "운명의", "밀물과썰물", 3, 1, 3, 15, 0, 2, 0xFF, 0xFF, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 84, "실뽑는", "선혈의", "비극", 3, 1, 21, 15, 0, 2, 7, 1, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 85, "망막한", "대죄의", "능선", 3, 1, 39, 25, 0, 2, 0xFF, 0xFF, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 86, "망해가는", "풍차의", "울음", 3, 1, 42, 25, 0, 2, 0xFF, 0xFF, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 87, "애절한", "약속의", "쇄골", 3, 1, 27, 35, 0, 2, 0xFF, 0xFF, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 88, "공허한", "광란의", "나침반", 3, 1, 33, 35, 0, 2, 8, 5, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 89, "망해가는", "한탄의", "옛전쟁터", 3, 1, 45, 45, 0, 2, 7, 4, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 90, "갈라진", "최악의", "도표", 3, 1, 15, 45, 0, 2, 0xFF, 0xFF, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 91, "맥동하는", "운해의", "고래", 2, 1, 78, 55, 1, 2, 0xFF, 0xFF, 0, { 21, 1, 0, 0, 0, 0, 0, 0 } },
    { 92, "술렁거리는", "불가침의", "귀울림", 3, 1, 71, 55, 0, 2, 0xFF, 0xFF, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 93, "비범한", "요기의", "잔류사념", 3, 1, 77, 65, 0, 2, 0xFF, 0xFF, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 94, "으르릉대는", "용혈의", "오백나한", 3, 1, 83, 65, 0, 2, 0xFF, 0xFF, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 95, "나이많은", "파괴자의", "옛전쟁터", 3, 1, 89, 75, 0, 2, 0xFF, 0xFF, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 96, "욕심많은", "승부사의", "집합소", 3, 1, 95, 75, 0, 2, 0xFF, 0xFF, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 97, "시험받는", "꿈을낳는", "연금술", 3, 1, 101, 85, 0, 2, 7, 0, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 98, "얽힌", "편애의", "혼돈", 3, 1, 107, 95, 0, 2, 0xFF, 0xFF, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 99, "혀내미는", "거짓의", "비극", 3, 1, 113, 105, 0, 2, 1, 0, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 121, "다가가는", "배신의", "허무", 2, 1, 81, 120, 0, 2, 5, 2, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 123, "관대한", "곤혹의", "성녀", 3, 1, 83, 65, 0, 2, 5, 0, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 100, "완미한", "여섯꽃의", "껍질", 4, 1, 0, 0, 0, 3, 6, 0, 1, { 0, 0, 4, 3, 7, 2, 8, 2 } },
    { 101, "절규하는", "풍문의", "숙명성", 3, 1, 130, 110, 0, 3, 2, 1, 1, { 12, 1, 6, 3, 7, 2, 9, 2 } },
    { 102, "가혹한", "복수의", "상혼", 4, 1, 16, 16, 0, 3, 0, 3, 1, { 12, 1, 6, 2, 7, 2, 9, 2 } },
    { 103, "화려한", "녹색의", "귀공자", 4, 1, 48, 48, 0, 3, 4, 0, 1, { 0, 2, 4, 3, 8, 3, 10, 3 } },
    { 104, "꿈을먹는", "월하의", "묘표", 4, 1, 64, 65, 0, 3, 7, 2, 1, { 1, 2, 5, 3, 9, 3, 10, 3 } },
    { 105, "말없는", "공복의", "간해", 4, 1, 72, 72, 0, 3, 3, 0, 1, { 2, 2, 6, 3, 9, 3, 11, 3 } },
    { 106, "부패하는", "억천만의", "진상물", 4, 1, 80, 80, 0, 3, 8, 3, 1, { 6, 3, 7, 3, 9, 3, 10, 3 } },
    { 107, "우아한", "유혹의", "타천사", 3, 1, 138, 110, 0, 3, 9, 0, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 108, "윤회하는", "연옥의", "제단", 0, 1, 130, 110, 0, 3, 1, 3, 1, { 22, 1, 23, 1, 24, 1, 25, 2 } },
    { 109, "지겨운", "신출귀몰의", "양귀", 4, 3, 0, 0, 0, 2, 8, 3, 0, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 110, "지겨운", "신출귀몰의", "메신저", 4, 3, 0, 0, 0, 2, 7, 2, 0, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 111, "지겨운", "신출귀몰의", "향기", 4, 3, 0, 0, 0, 2, 3, 0, 0, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 112, "지겨운", "신출귀몰의", "신사실", 4, 3, 0, 0, 0, 2, 6, 0, 0, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 113, "지겨운", "신출귀몰의", "문", 4, 3, 0, 0, 0, 2, 1, 3, 0, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 114, "바람부는", "현자의", "산책길", 3, 1, 146, 110, 0, 2, 9, 7, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 115, "와해되는", "여행자의", "성채", 4, 1, 56, 56, 0, 2, 10, 2, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 116, "이름도없는", "외견만의", "사해", 3, 1, 154, 110, 0, 2, 7, 0, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 117, "유례없는", "최악의", "심연", 3, 1, 162, 110, 0, 2, 5, 1, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 118, "병든", "포로의", "타천사", 4, 1, 24, 24, 0, 2, 10, 6, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 119, "윤회하는", "신출귀몰의", "서정시인", 4, 1, 96, 96, 0, 2, 9, 0, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 122, "순종하는", "누군가를 위한", "기사단", 4, 1, 40, 40, 0, 2, 1, 3, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 124, "격노하는", "맞거울의", "성녀", 4, 1, 88, 88, 0, 2, 1, 2, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 125, "숨겨진", "달뒤의", "성역", 4, 1, 120, 110, 0, 2, 8, 5, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 126, 0, 0, 0, 0, 0, 0, 0, 1, 3, 10, 0, 0, { 0, 0, 0, 0, 0, 0, 0, 0 } },
};

// Replace areas 71 and 47 once event 217 is done or from volume 3 on
EVENTAREA_INFO eventAreaInfo2 = { 71, "담소하는", "계략의", "쌍둥이", 3, 1, 119, 119, 0, 3, 7, 2, 1, { 4, 2, 0, 0, 0, 0, 0, 0 } };
EVENTAREA_INFO eventAreaInfo3 = { 47, "용서없는", "한탄의", "용광로", 2, 1, 42, 122, 0, 3, 0, 3, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } };
#elif defined(VERSION_US)
EVENTAREA_INFO eventAreaInfo[] = {
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 1, 0, 0, 0, 0, 0, 0, 0, 1, 3, 10, 0, 0, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 2, 0, 0, 0, 0, 0, 0, 0, 1, 3, 10, 0, 0, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 3, 0, 0, 0, 0, 0, 0, 0, 1, 3, 10, 0, 0, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 4, 0, 0, 0, 0, 0, 0, 0, 1, 3, 10, 0, 0, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 5, 0, 0, 0, 0, 0, 0, 0, 1, 3, 10, 0, 0, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 6, 0, 0, 0, 0, 0, 0, 0, 1, 3, 10, 0, 0, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 7, 0, 0, 0, 0, 0, 0, 0, 1, 3, 10, 0, 0, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 8, 0, 0, 0, 0, 0, 0, 0, 1, 3, 10, 0, 0, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 9, 0, 0, 0, 0, 0, 0, 0, 1, 3, 10, 0, 0, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 10, 0, 0, 0, 0, 0, 0, 0, 1, 3, 10, 0, 0, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 11, 0, 0, 0, 0, 0, 0, 0, 1, 3, 10, 0, 0, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 12, 0, 0, 0, 0, 0, 0, 0, 1, 3, 10, 0, 0, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 14, "Bursting", "Passed Over", "Aqua Field", 0, 0xFF, 0, 0, 0, 2, 10, 0, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 15, "Hidden", "Forbidden", "Holy Ground", 0, 1, 5, 5, 1, 2, 0xFF, 0xFF, 0, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 17, "Expansive", "Haunted", "Sea of Sand", 0, 1, 11, 11, 0, 3, 3, 0, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 18, "Boundless", "Corrupted", "Fort Walls", 0, 1, 43, 43, 0, 3, 7, 2, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 19, "Closed", "Oblivious", "Twin Hills", 0, 1, 56, 56, 0, 3, 10, 2, 1, { 12, 2, 0, 0, 0, 0, 0, 0 } },
    { 20, "Quiet", "Eternal", "White Devil", 1, 1, 0, 0, 0, 3, 5, 2, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 21, "Plenteous", "Smiling", "Hypha", 0, 1, 84, 84, 0, 2, 9, 0, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 22, "Collapsed", "Momentary", "Spiral", 1, 1, 22, 22, 0, 3, 7, 2, 1, { 13, 1, 0, 2, 0, 0, 0, 0 } },
    { 23, "Cursed", "Despaired", "Paradise", 1, 1, 38, 38, 0, 3, 8, 3, 1, { 16, 1, 0, 3, 1, 2, 0, 0 } },
    { 24, "Buried", "Pagan", "Fiery Sands", 0, 1, 116, 116, 0, 2, 3, 1, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 25, "Lonely", "Silent", "Great Seal", 0, 1, 123, 123, 0, 3, 6, 0, 1, { 14, 1, 1, 4, 2, 1, 0, 0 } },
    { 26, "Great", "Distant", "Fertile Land", 1, 1, 72, 72, 0, 2, 8, 3, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 27, "Chosen", "Hopeless", "Nothingness", 1, 1, 104, 104, 0, 3, 7, 2, 1, { 15, 1, 0, 1, 1, 4, 2, 1 } },
    { 16, "Hideous", "Someone's", "Giant", 0, 1, 105, 105, 1, 2, 0xFF, 0xFF, 1, { 19, 1, 0, 0, 0, 0, 0, 0 } },
    { 28, "Detestable", "Golden", "Sunny Demon", 0, 3, 0, 0, 0, 2, 10, 0, 0, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 29, "Discovered", "Primitive", "Touchstone", 0, 1, 0, 0, 0, 2, 2, 1, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 30, "Indiscreet", "Gluttonous", "Pilgrimage", 0, 1, 22, 22, 0, 2, 7, 0, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 31, "Putrid", "Hot-blooded", "Scaffold", 0, 1, 96, 96, 0, 2, 9, 0, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 32, "Hideous", "Destroyer's", "Far Thunder", 0, 1, 66, 66, 0, 2, 1, 3, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 33, "Soft", "Solitary", "Tri Pansy", 1, 1, 6, 6, 0, 2, 4, 0, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 34, "Beautiful", "Someone's", "Treasure Gem", 1, 1, 19, 19, 0, 2, 10, 1, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 35, "Raging", "Passionate", "Melody", 0, 1, 43, 43, 0, 2, 0, 0, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 36, "Voluptuous", "Her", "Remnant", 0, 1, 11, 16, 0, 2, 0, 3, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 37, "Hideous", "Organ Market", "Scaffold", 0, 1, 84, 89, 0, 2, 9, 2, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 38, "Dog Dancing", "Passionate", "Tri Pansy", 1, 1, 22, 27, 0, 2, 7, 0, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 39, "Detestable", "Golden", "Messenger", 0, 3, 23, 0, 0, 2, 3, 0, 0, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 40, "Detestable", "Golden", "Scent", 0, 3, 56, 0, 0, 2, 6, 0, 0, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 41, "Detestable", "Golden", "New Truth", 0, 3, 85, 0, 0, 2, 7, 0, 0, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 42, "Detestable", "Golden", "Gate", 0, 3, 125, 0, 0, 2, 9, 0, 0, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 43, "Soaring Sky", "Bounded", "Abyss", 1, 1, 0, 0, 1, 2, 0xFF, 0xFF, 0, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 44, "Dolorous", "Evil-eyed", "Widow", 2, 1, 0, 0, 0, 3, 5, 2, 1, { 15, 1, 0, 0, 0, 0, 0, 0 } },
    { 45, "Nameless", "Seeker's", "Prairie", 2, 1, 6, 6, 0, 3, 10, 0, 1, { 1, 2, 0, 0, 0, 0, 0, 0 } },
    { 46, "Resurrecting", "Confused", "Judgment", 2, 1, 24, 24, 0, 3, 2, 1, 1, { 12, 2, 3, 1, 4, 1, 0, 0 } },
    { 47, "Merciless", "Grieving", "Furnace", 2, 1, 42, 42, 0, 3, 0, 3, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 48, "Dying", "Madness", "Haunted Land", 2, 1, 60, 60, 0, 3, 4, 0, 1, { 13, 1, 1, 2, 3, 1, 5, 1 } },
    { 49, "Dazzling", "Sage's", "Arctic", 2, 1, 89, 89, 0, 2, 5, 2, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 50, "Blooming", "Promised", "Walkway", 2, 1, 101, 101, 0, 3, 10, 0, 1, { 3, 2, 4, 3, 5, 2, 0, 0 } },
    { 51, "Scattering", "Fossil's", "Milestone", 2, 1, 107, 107, 0, 3, 3, 0, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 52, "Pulsating", "Worst", "Core", 2, 1, 119, 119, 0, 3, 1, 3, 1, { 14, 1, 16, 1, 4, 3, 5, 3 } },
    { 53, "Detestable", "Vengeful", "Sunny Demon", 2, 3, 0, 0, 0, 2, 0xFF, 0xFF, 0, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 54, "Detestable", "Vengeful", "Messenger", 2, 3, 20, 0, 0, 2, 0xFF, 0xFF, 0, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 55, "Detestable", "Vengeful", "Scent", 2, 3, 42, 0, 0, 2, 0xFF, 0xFF, 0, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 56, "Detestable", "Vengeful", "New Truth", 2, 3, 60, 0, 0, 2, 0xFF, 0xFF, 0, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 57, "Detestable", "Vengeful", "Gate", 2, 3, 89, 0, 0, 2, 0xFF, 0xFF, 0, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 58, "Lightless", "Distant", "Dead Lands", 2, 1, 18, 18, 0, 2, 0xFF, 0xFF, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 59, "Stalking", "Silent", "Footstep", 2, 1, 48, 48, 0, 2, 0xFF, 0xFF, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 60, "Collapsed", "Pagan", "Remains", 2, 1, 12, 12, 0, 2, 7, 0xFF, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 61, "Shapeless", "Haunted", "Holy Ground", 2, 1, 54, 54, 0, 2, 8, 0, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 62, "Quiet", "Oblivious", "Cabbage", 2, 1, 30, 30, 0, 2, 0xFF, 0xFF, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 63, "Bitter", "Hot-blooded", "Sand Trap", 2, 1, 72, 72, 0, 2, 0xFF, 0xFF, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 64, "Bottomless", "Hopeless", "Footstep", 2, 1, 66, 66, 0, 2, 0xFF, 0xFF, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 65, "Bottomless", "Guffawing", "Raw Ore", 2, 1, 36, 36, 0, 2, 0xFF, 0xFF, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 66, "Bitter", "Fantasy", "Mirror World", 1, 1, 118, 118, 1, 2, 0xFF, 0xFF, 1, { 20, 1, 0, 0, 0, 0, 0, 0 } },
    { 68, "Capricious", "Unending", "Corridor", 2, 1, 57, 57, 0, 2, 0xFF, 0xFF, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 69, "Bottomless", "Soul", "Kaleidoscope", 2, 1, 95, 95, 0, 2, 0xFF, 0xFF, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 70, "Lightless", "Sacred", "Remains", 2, 1, 113, 113, 0, 2, 0xFF, 0xFF, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 120, "Rejecting", "Oblivious", "Wavemaster", 1, 1, 47, 119, 0, 2, 10, 0, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 13, "Pulsating", "Truth's", "Core", 2, 0, 0, 0, 1, 3, 10, 0, 0, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 67, "Bitter", "Fantasy", "Mirror World", 1, 1, 85, 85, 1, 2, 0xFF, 0xFF, 1, { 20, 1, 0, 0, 0, 0, 0, 0 } },
    { 71, "Chatting", "Snaring", "Twins", 3, 1, 0, 0, 0, 3, 7, 2, 1, { 4, 2, 0, 0, 0, 0, 0, 0 } },
    { 72, "Tested", "Quicksilver", "Valkyrie", 3, 1, 9, 15, 0, 3, 4, 0, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 73, "Turbulent", "Distrusting", "Ice Wall", 3, 1, 18, 35, 0, 3, 6, 0, 1, { 14, 4, 6, 1, 7, 1, 0, 0 } },
    { 74, "Rising", "Implacable", "Sipping Bug", 3, 1, 33, 60, 0, 3, 8, 3, 1, { 15, 1, 7, 2, 8, 2, 0, 0 } },
    { 75, "Sorrowful", "Sweltering", "Arena", 3, 1, 51, 75, 0, 3, 0, 3, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 76, "Fleeting", "Fallow", "Chaos", 3, 1, 63, 85, 0, 3, 7, 0, 1, { 6, 1, 7, 2, 8, 2, 16, 1 } },
    { 77, "Resonating", "False", "Grasslands", 3, 1, 57, 95, 0, 3, 10, 0, 1, { 6, 1, 7, 3, 8, 1, 17, 1 } },
    { 78, "Detestable", "Gambler's", "Sunny Demon", 3, 3, 0, 0, 0, 2, 0xFF, 0xFF, 0, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 79, "Detestable", "Gambler's", "Messenger", 3, 3, 9, 0, 0, 2, 0xFF, 0xFF, 0, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 80, "Detestable", "Gambler's", "Scent", 3, 3, 18, 0, 0, 2, 6, 3, 0, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 81, "Detestable", "Gambler's", "New Truth", 3, 3, 33, 0, 0, 2, 0xFF, 0xFF, 0, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 82, "Detestable", "Gambler's", "Gate", 3, 3, 51, 0, 0, 2, 0xFF, 0xFF, 0, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 83, "Attracting", "Fated", "Ebb and Flow", 3, 1, 3, 15, 0, 2, 0xFF, 0xFF, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 84, "Spun", "Bloody", "Tragedy", 3, 1, 21, 15, 0, 2, 7, 1, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 85, "Expansive", "Corrupted", "Ridgeline", 3, 1, 39, 25, 0, 2, 0xFF, 0xFF, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 86, "Dying", "Windmill's", "Neigh", 3, 1, 42, 25, 0, 2, 0xFF, 0xFF, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 87, "Dolorous", "Promised", "Clavicle", 3, 1, 27, 35, 0, 2, 0xFF, 0xFF, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 88, "Soaring Sky", "Madness", "Compass", 3, 1, 33, 35, 0, 2, 8, 5, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 89, "Dying", "Grieving", "Battlefield", 3, 1, 45, 45, 0, 2, 7, 4, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 90, "Cracked", "Worst", "Milestone", 3, 1, 15, 45, 0, 2, 0xFF, 0xFF, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 91, "Pulsating", "Sea of Cloud", "Whale", 2, 1, 78, 55, 1, 2, 0xFF, 0xFF, 0, { 21, 1, 0, 0, 0, 0, 0, 0 } },
    { 92, "Noisy", "Sacred", "Ringing Ears", 3, 1, 71, 55, 0, 2, 0xFF, 0xFF, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 93, "Unusual", "Ghostly", "Remnant", 3, 1, 77, 65, 0, 2, 0xFF, 0xFF, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 94, "Barking", "Hot-blooded", "500 Lohan", 3, 1, 83, 65, 0, 2, 0xFF, 0xFF, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 95, "Ancient", "Destroyer's", "Battlefield", 3, 1, 89, 75, 0, 2, 0xFF, 0xFF, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 96, "Greedy", "Gambler's", "Drift", 3, 1, 95, 75, 0, 2, 0xFF, 0xFF, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 97, "Tested", "Morphean", "Alchemy", 3, 1, 101, 85, 0, 2, 7, 0, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 98, "Entwined", "Prejudiced", "Chaos", 3, 1, 107, 95, 0, 2, 0xFF, 0xFF, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 99, "Abrasive", "False", "Tragedy", 3, 1, 113, 105, 0, 2, 1, 0, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 121, "Stalking", "Betrayed", "Nothingness", 2, 1, 81, 120, 0, 2, 5, 2, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 123, "Generous", "Bemused", "Virgin", 3, 1, 83, 65, 0, 2, 5, 0, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 100, "Bigoted", "Snowflake's", "Capsule", 4, 1, 0, 0, 0, 3, 6, 0, 1, { 0, 0, 4, 3, 7, 2, 8, 2 } },
    { 101, "Screaming", "Wind Sand's", "Fate Castle", 3, 1, 130, 110, 0, 3, 2, 1, 1, { 12, 1, 6, 3, 7, 2, 9, 2 } },
    { 102, "Cruel", "Vengeful", "Scars", 4, 1, 16, 16, 0, 3, 0, 3, 1, { 12, 1, 6, 2, 7, 2, 9, 2 } },
    { 103, "Splendid", "Emerald", "Nobleman", 4, 1, 48, 48, 0, 3, 4, 0, 1, { 0, 2, 4, 3, 8, 3, 10, 3 } },
    { 104, "Dreaming", "Moonlit", "Gravestone", 4, 1, 64, 65, 0, 3, 7, 2, 1, { 1, 2, 5, 3, 9, 3, 10, 3 } },
    { 105, "Muted", "Starving", "Dry Sea", 4, 1, 72, 72, 0, 3, 3, 0, 1, { 2, 2, 6, 3, 9, 3, 11, 3 } },
    { 106, "Rotting", "Countless", "Sacrifice", 4, 1, 80, 80, 0, 3, 8, 3, 1, { 6, 3, 7, 3, 9, 3, 10, 3 } },
    { 107, "Graceful", "Tempting", "Fallen Angel", 3, 1, 138, 110, 0, 3, 9, 0, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 108, "Reincarnated", "Purgatorial", "Altar", 0, 1, 130, 110, 0, 3, 1, 3, 1, { 22, 1, 23, 1, 24, 1, 25, 2 } },
    { 109, "Detestable", "Elusive", "Sunny Demon", 4, 3, 0, 0, 0, 2, 8, 3, 0, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 110, "Detestable", "Elusive", "Messenger", 4, 3, 0, 0, 0, 2, 7, 2, 0, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 111, "Detestable", "Elusive", "Scent", 4, 3, 0, 0, 0, 2, 3, 0, 0, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 112, "Detestable", "Elusive", "New Truth", 4, 3, 0, 0, 0, 2, 6, 0, 0, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 113, "Detestable", "Elusive", "Gate", 4, 3, 0, 0, 0, 2, 1, 3, 0, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 114, "Breezing", "Sage's", "Walkway", 3, 1, 146, 110, 0, 2, 9, 7, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 115, "Collapsed", "Traveler's", "Fort", 4, 1, 56, 56, 0, 2, 10, 2, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 116, "Nameless", "Pseudo", "Sea of Sand", 3, 1, 154, 110, 0, 2, 7, 0, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 117, "Unmatched", "Worst", "Abyss", 3, 1, 162, 110, 0, 2, 5, 1, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 118, "Sickened", "Imprisoned", "Fallen Angel", 4, 1, 24, 24, 0, 2, 10, 6, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 119, "Reincarnated", "Elusive", "Lyric Poet", 4, 1, 96, 96, 0, 2, 9, 0, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 122, "Obedient", "Someone's", "Knights", 4, 1, 40, 40, 0, 2, 1, 3, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 124, "Raging", "Facing Mirrors", "Virgin", 4, 1, 88, 88, 0, 2, 1, 2, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 125, "Hidden", "Darkside", "Holy Ground", 4, 1, 120, 110, 0, 2, 8, 5, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 126, 0, 0, 0, 0, 0, 0, 0, 1, 3, 10, 0, 0, { 0, 0, 0, 0, 0, 0, 0, 0 } },
};

// Replace areas 71 and 47 once event 217 is done or from volume 3 on
EVENTAREA_INFO eventAreaInfo2 = { 71, "Chatting", "Snaring", "Twins", 3, 1, 119, 119, 0, 3, 7, 2, 1, { 4, 2, 0, 0, 0, 0, 0, 0 } };
EVENTAREA_INFO eventAreaInfo3 = { 47, "Merciless", "Grieving", "Furnace", 2, 1, 42, 122, 0, 3, 0, 3, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } };
#endif

EVENTAREACCS eventAreaCCS[] = {
    { 0, 0 },
    { 1, "se1_5.ccs" },
    { 2, "se2_3.ccs" },
    { 3, "se2_4.ccs" },
    { 4, "se3_2.ccs" },
    { 5, "se3_4.ccs" },
    { 6, "se4_3.ccs" },
    { 7, "se4_5.ccs" },
    { 8, "se4_7.ccs" },
    { 9, "se1_6.ccs" },
    { 10, "se1_6.ccs" },
    { 11, "se1_6.ccs" },
    { 12, "se1_6.ccs" },
    { 15, "se1_2.ccs" },
    { 16, "se1_7_1.ccs" },
    { 43, "se2_1.ccs" },
    { 66, "se2_6.ccs" },
    { 13, "se1_1.ccs" },
    { 67, "se2_6.ccs" },
    { 91, "se3_5_1.ccs" },
#ifndef VERSION_JP
    { 126, "se1_6.ccs" },
#endif
};

FIELD_INFO FIELDINFO[] = {
    { "FIELD_A.CCS", "BG_A?.CCS", 4 }, { "FIELD_B.CCS", "BG_B?.CCS", 4 }, { "FIELD_C.CCS", "BG_C?.CCS", 4 }, { "FIELD_D.CCS", "BG_D?.CCS", 4 },
    { "FIELD_P.CCS", "BG_P?.CCS", 8 }, { "FIELD_G.CCS", "BG_G?.CCS", 6 }, { "FIELD_H.CCS", "BG_H?.CCS", 6 }, { "FIELD_I.CCS", "BG_I?.CCS", 8 },
    { "FIELD_K.CCS", "BG_K?.CCS", 8 }, { "FIELD_M.CCS", "BG_M?.CCS", 8 }, { "FIELD_P.CCS", "BG_P?.CCS", 8 },
};

FIELD_INFO FIELDINFO2[] = {
    { "FIELD_A1.CCS", "BG_A1_?", 4 }, { "FIELD_B1.CCS", "BG_B1_?", 4 }, { "FIELD_C1.CCS", "BG_C1_?", 4 }, { "FIELD_D1.CCS", "BG_D1_?", 4 },
    { "FIELD_P1.CCS", "BG_P1_?", 8 }, { "FIELD_G1.CCS", "BG_G1_?", 6 }, { "FIELD_H1.CCS", "BG_H1_?", 6 }, { "FIELD_I1.CCS", "BG_I1_?", 8 },
    { "FIELD_K1.CCS", "BG_K1_?", 8 }, { "FIELD_M1.CCS", "BG_M1_?", 8 }, { "FIELD_P1.CCS", "BG_P1_?", 8 },
};

char* DungeonName[] = {
    "sd1.ccs", "sd1", "sd2.ccs", "sd2", "sd3.ccs", "sd3", "sd5.ccs", "sd5", "sd6.ccs", "sd6",
    "sd7.ccs", "sd7", "sd8.ccs", "sd8", "sda.ccs", "sda", "sd4.ccs", "sd4", "sd9.ccs", "sd9",
};

char* DungeonName2[] = {
    "sd1a.ccs", "sd1a", "sd2a.ccs", "sd2a", "sd3a.ccs", "sd3a", "sd5a.ccs", "sd5a", "sd6a.ccs", "sd6a",
    "sd7a.ccs", "sd7a", "sd8a.ccs", "sd8a", "sdaa.ccs", "sdaa", "sd4a.ccs", "sd4a", "sd4a.ccs", "sd4a",
};

char* TownCCS[] = {
#ifdef VERSION_JP
    "town01.ccs", "town02.ccs", "town03.ccs", "town04.ccs", "town05.ccs",
#else
    "town01.ccs", "town02.ccs", "town03.ccs", "town04.ccs", "town05.ccs", "town06.ccs",
#endif
};

char* TownDCCS[] = {
#ifdef VERSION_JP
    "town01d.ccs", "town02d.ccs", "town03d.ccs", "town04d.ccs", "town05.ccs",
#else
    "town01d.ccs", "town02d.ccs", "town03d.ccs", "town04d.ccs", "town05.ccs", "town06.ccs",
#endif
};

char* tobjName[] = {
    "t1.ccs", "t2.ccs", "se3_5wh1", "t4.ccs", "t5.ccs",
};

unsigned int seed = 13;
int randcnt;

// Drives all field and dungeon generation
unsigned int fieldrand(unsigned int range)
{
    randcnt++;
    seed = (seed * 109 + 1021) % 0xFFFFFFFE;
    return seed % range;
}

void MoveTexture(MOVETEX* tex, ccStream* ccs)
{
    ccMaterial* mat;

    tex->u += tex->u_step;
    tex->v += tex->v_step;

    if (tex->u > 1.0f) {
        tex->u = 0.0f;
    }
    if (tex->v > 1.0f) {
        tex->v = 0.0f;
    }

    char* name = tex->matname;
    mat = (ccMaterial*)ccs->GetSubstAdrsF(name, 0);

    mat->u = Ftoi12(tex->u) - mat->chunk->cropU;
    mat->v = Ftoi12(tex->v) - mat->chunk->cropV;
}

WORLD_MAN::WORLD_MAN()
{
    int i;

    flag = 0;
    roottown = 0;
    world = 0;
    eventmap = 0;

    for (i = 0; i < 4; entryFlag[i++] = 0) {
    }
    for (i = 0; i < 3; dungeon[i++] = 0) {
    }

    bgnum = 0;
    GateNum = 0;
    fieldtype = 0;

    shadow = 0;
    shadow2 = 0;

    dof = new ccBufferSampling;

    dof->SetShade(0, 896, 0, 8, 7, 3000.0f, 0x48808080);

    dof2 = new ccBufferSampling;

    dof2->SetShade(0, 896, 0, 7, 6, 6000.0f, 0x48808080);

    dungeonType[0] = 0;
    dungeonType[1] = 0;
    dungeonType[2] = 0;

    wordparam = new WORDPARAM;

    memset(wordparam, 0, sizeof(WORDPARAM));

    transMode = 0;
}

void WORLD_MAN::Quit()
{
    int i;

    for (i = 0; i < 10; i++) {
        delete bgLayer[i];
        bgLayer[i] = 0;
    }

    delete objLayer;
    objLayer = 0;
    delete obj2Layer;
    obj2Layer = 0;
    delete floorLayer;
    floorLayer = 0;
    delete effLayer;
    effLayer = 0;
    delete charLayer;
    charLayer = 0;
    delete refLayer;
    refLayer = 0;
    delete cloudLayer;
    cloudLayer = 0;

    if (shadow) {
        delete shadow;
        shadow = 0;
    }
    if (shadow2) {
        delete shadow2;
        shadow2 = 0;
    }

    switch (game->GetArea()) {
    case 0:

        if (roottown) {
            switch (roottown->townCode) {
            case 0:
                delete (ROOTTOWN01*)roottown;
                break;
            case 1:
                delete (ROOTTOWN02*)roottown;
                break;
            case 2:
                delete (ROOTTOWN03*)roottown;
                break;
            case 3:
                delete (ROOTTOWN04*)roottown;
                break;
            case 4:
                delete (ROOTTOWN05*)roottown;
                break;
#ifndef VERSION_JP
            case 5:
                delete (ROOTTOWN06*)roottown;
                break;
#endif
            }
        }

        roottown = 0;
        delete world;
        world = 0;
        DeleteEvent();
        eventmap = 0;
        for (i = 0; i < 3; i++) {
            delete dungeon[i];
            dungeon[i] = 0;
        }
        break;
    case 1:
        if (roottown) {
            switch (roottown->townCode) {
            case 0:
                delete (ROOTTOWN01*)roottown;
                break;
            case 1:
                delete (ROOTTOWN02*)roottown;
                break;
            case 2:
                delete (ROOTTOWN03*)roottown;
                break;
            case 3:
                delete (ROOTTOWN04*)roottown;
                break;
            case 4:
                delete (ROOTTOWN05*)roottown;
                break;
#ifndef VERSION_JP
            case 5:
                delete (ROOTTOWN06*)roottown;
                break;
#endif
            }
        }

        roottown = 0;
        if (eventAreaNumber != 15) {
            DeleteEvent();
            eventmap = 0;
        }
        for (i = 0; i < 3; i++) {
            delete dungeon[i];
            dungeon[i] = 0;
        }
        break;
    case 2:
        if (world) {
            delete world;
        }
        world = 0;
        DeleteEvent();
        eventmap = 0;

        if (roottown) {
            switch (roottown->townCode) {
            case 0:
                delete (ROOTTOWN01*)roottown;
                break;
            case 1:
                delete (ROOTTOWN02*)roottown;
                break;
            case 2:
                delete (ROOTTOWN03*)roottown;
                break;
            case 3:
                delete (ROOTTOWN04*)roottown;
                break;
            case 4:
                delete (ROOTTOWN05*)roottown;
                break;
#ifndef VERSION_JP
            case 5:
                delete (ROOTTOWN06*)roottown;
                break;
#endif
            }
        }
        roottown = 0;

        if (!game->CompDungeon()) {
            delete dungeon[game->GetDungeonPrev()];
            dungeon[game->GetDungeonPrev()] = 0;
        }

        break;
    default:
        if (roottown) {
            switch (roottown->townCode) {
            case 0:
                delete (ROOTTOWN01*)roottown;
                break;
            case 1:
                delete (ROOTTOWN02*)roottown;
                break;
            case 2:
                delete (ROOTTOWN03*)roottown;
                break;
            case 3:
                delete (ROOTTOWN04*)roottown;
                break;
            case 4:
                delete (ROOTTOWN05*)roottown;
                break;
#ifndef VERSION_JP
            case 5:
                delete (ROOTTOWN06*)roottown;
                break;
#endif
            }
        }
        roottown = 0;
        delete world;
        world = 0;
        DeleteEvent();
        eventmap = 0;
        for (i = 0; i < 3; i++) {
            delete dungeon[i];
            dungeon[i] = 0;
        }
        break;
    }
}

// 0 in the areas where pgrider may not be used
int WORLD_MAN::GetDungeonNum()
{
    switch (eventAreaNumber) {
    case 28:
    case 39:
    case 40:
    case 41:
    case 42:
    case 53:
    case 54:
    case 55:
    case 56:
    case 57:
    case 78:
    case 79:
    case 80:
    case 81:
    case 82:
    case 109:
    case 110:
    case 111:
    case 112:
    case 113:
        return 0;
    }
    return 1;
}

void WORLD_MAN::Init()
{
    int err;

    mirageFlag = 0;

    warpFlag = 0;

    hackFlag = 2;

    prevFlag = 0;

    eventAreaNumber = 0;

    townMapMode = 0;
    fieldMapMode = 0;
    dungeonMapMode = 0;

    position[0] = 0.0f;
    position[1] = 0.0f;
    position[2] = 0.0f;
    position[3] = 0.0f;

    seed = ccSys->count;
    for (;;) {
        SimGenerateCode(
            word_a1[fieldrand(sizeof(word_a1) / sizeof(WORDPARAM))].ID,
            word_b1[fieldrand(sizeof(word_b1) / sizeof(WORDPARAM))].ID,
            word_c1[fieldrand(sizeof(word_c1) / sizeof(WORDPARAM))].ID
        );
        err = ccCheckEventAreaNum(A, B, C);
        if (err) {
            seed++;
            continue;
        }
        if (fieldtype != 4) {
            break;
        }
    }
    if (game->GetField()) {
        eventAreaNumber = game->GetField();
        SetABC();
    }
    randcnt = 0;

    SetDungeonTypeFromField();
}

static inline EVENTAREA_INFO* FindEventAreaInfo(int field)
{
    if (field == 71 && (saveData->eventFlag[217] & 0x4000000000000000L)) {
        return &eventAreaInfo2;
    }
    if (field == 47 && volumeNum >= 3) {
        return &eventAreaInfo3;
    }
    for (unsigned int i = 0; i < sizeof(eventAreaInfo) / sizeof(EVENTAREA_INFO); i++) {
        if (field == eventAreaInfo[i].code) {
            return &eventAreaInfo[i];
        }
    }

    return 0;
}

int WORLD_MAN::IsProtectArea()
{
    EVENTAREA_INFO* info;

    info = FindEventAreaInfo(eventAreaNumber);

    if (eventAreaNumber == 0) {
        return 0;
    }
    if (!info) {
        return 0;
    }
    if (info->protect[1] == 0) {
        return 0;
    }

    return 1;
}

void WORLD_MAN::SetDungeonTypeFromField()
{
    EVENTAREA_INFO* info;

    info = FindEventAreaInfo(eventAreaNumber);

#ifdef VERSION_JP
    if (eventAreaNumber == 0) {
        switch (fieldtype) {
        case 0:
            dungeonType[0] = 2;
            break;
        case 1:
            dungeonType[0] = 1;
            break;
        case 2:
        case 3:
            dungeonType[0] = 3;
            break;
        case 4:
            dungeonType[0] = 8;
            dungeonType[1] = 2;
            break;
        case 5:
        case 6:
            dungeonType[0] = 1;
            break;
        case 7:
            dungeonType[0] = 0;
            break;
        case 8:
            dungeonType[0] = 3;
            break;
        case 9:
            dungeonType[0] = 2;
            break;
        case 10:
            dungeonType[0] = 0;
            break;
        default:
            dungeonType[0] = 0;
            break;
        }
    }
#else
    // Event flag 314.62 gives event areas their unhacked dungeons
    if (eventAreaNumber == 0 || (saveData->eventFlag[314] & 0x4000000000000000L)) {
        if (eventAreaNumber == 21 || eventAreaNumber == 18 || eventAreaNumber == 16 || eventAreaNumber == 66 || eventAreaNumber == 91 || eventAreaNumber == 120) {
            switch (eventAreaNumber) {
            case 21:
                dungeonType[0] = 2;
                break;
            case 18:
                dungeonType[0] = 0;
                break;
            case 16:
            case 91:
                dungeonType[0] = 3;
                break;
            case 66:
                dungeonType[0] = 1;
                break;
            case 120:
                dungeonType[0] = 3;
                break;
            }
        }
        else {
            switch (fieldtype) {
            case 0:
                dungeonType[0] = 2;
                break;
            case 1:
                dungeonType[0] = 1;
                break;
            case 2:
            case 3:
                dungeonType[0] = 3;
                break;
            case 4:
                dungeonType[0] = 8;
                dungeonType[1] = 2;
                break;
            case 5:
            case 6:
                dungeonType[0] = 1;
                break;
            case 7:
                dungeonType[0] = 0;
                break;
            case 8:
                dungeonType[0] = 3;
                break;
            case 9:
                dungeonType[0] = 2;
                break;
            case 10:
                dungeonType[0] = 0;
                break;
            default:
                dungeonType[0] = 0;
                break;
            }
        }
    }
#endif
    else {
        switch (eventAreaNumber) {
        case -1:
            break;
        case 21:
            dungeonType[0] = 6;
            break;
        case 18:
            dungeonType[0] = 4;
            break;
        case 16:
        case 91:
            dungeonType[0] = 7;
            break;
        case 66:
            dungeonType[0] = 5;
            break;
        case 120:
            dungeonType[0] = 3;
            break;
        default:
            switch (fieldtype) {
            case 0:
                if (info->flag == 3) {
                    dungeonType[0] = 6;
                }
                else {
                    dungeonType[0] = 2;
                }
                break;
            case 1:
                if (info->flag == 3) {
                    dungeonType[0] = 5;
                }
                else {
                    dungeonType[0] = 1;
                }
                break;
            case 9:
                if (info->flag == 3) {
                    dungeonType[0] = 6;
                }
                else {
                    dungeonType[0] = 2;
                }
                break;
            case 2:
            case 3:
            case 8:
                if (info->flag == 3) {
                    dungeonType[0] = 7;
                }
                else {
                    dungeonType[0] = 3;
                }
                break;
            case 4:
                if (info->flag == 3) {
                    dungeonType[0] = 9;
                }
                else {
                    dungeonType[0] = 8;
                }
                if (info->flag == 3) {
                    dungeonType[1] = 6;
                }
                else {
                    dungeonType[1] = 2;
                }
                break;
            case 5:
            case 6:
                if (info->flag == 3) {
                    dungeonType[0] = 5;
                }
                else {
                    dungeonType[0] = 1;
                }
                break;
            case 7:
            case 10:
                if (info->flag == 3) {
                    dungeonType[0] = 4;
                }
                else {
                    dungeonType[0] = 0;
                }
                break;
            default:
                dungeonType[0] = 4;
                break;
            }
            break;
        }
    }
}

EVENTAREA_INFO* WORLD_MAN::GetEventAreaInfo()
{
    return FindEventAreaInfo(eventAreaNumber);
}

EVENTAREA_INFO* WORLD_MAN::GetEventAreaInfo(int n)
{
    return FindEventAreaInfo(n);
}

static inline EVENTAREACCS* FindEventAreaCCS(int code)
{
    for (unsigned int i = 0; i < sizeof(eventAreaCCS) / sizeof(EVENTAREACCS); i++) {
        if (code == eventAreaCCS[i].code) {
            return &eventAreaCCS[i];
        }
    }

    return 0;
}

void WORLD_MAN::RequestCCS(int f)
{
    EVENTAREA_INFO* info;
    EVENTAREACCS* evarea;

    ccAddFileListName(0, "xallow0.ccs");

    switch (f) {
    case 0:

        if (saveData->crisis) {
            ccAddFileListName(15, TownDCCS[game->GetTown()]);
        }
        else {
            ccAddFileListName(15, TownCCS[game->GetTown()]);
        }

        switch (game->GetTown()) {
        case 0:
            ccAddFileListName(15, "WAT1.CCS");
            break;
        case 1:
        case 4:
            ccAddFileListName(15, "town_z.CCS");
            break;
        case 3:
            ccAddFileListName(15, "town_z.CCS");
            break;
        }

        break;
    case 1:
        eventAreaNumber = game->GetField();
        info = FindEventAreaInfo(eventAreaNumber);

        if (game->GetField()) {
            if (info->model == 0) {
#ifdef VERSION_JP
                if (info->flag == 3) {
                    FIELDINFO2[fieldtype].backname[6] = bgnum + '1';

                    ccAddFileListName(16, FIELDINFO2[fieldtype].ccsname);
                    ccAddFileListName(16, FIELDINFO2[fieldtype].backname);
                }
#else
                if (info->flag == 3 && !(saveData->eventFlag[314] & 0x4000000000000000L)) {
                    FIELDINFO2[fieldtype].backname[6] = bgnum + '1';

                    ccAddFileListName(16, FIELDINFO2[fieldtype].ccsname);
                    ccAddFileListName(16, FIELDINFO2[fieldtype].backname);
                }
#endif
                else {
                    ccAddFileListName(16, FIELDINFO[fieldtype].ccsname);

                    // The crisis keeps the normal field under the hacked sky
                    if (saveData->crisis) {
                        FIELDINFO2[fieldtype].backname[6] = bgnum + '1';
                        ccAddFileListName(16, FIELDINFO2[fieldtype].backname);
                    }
                    else {
                        FIELDINFO[fieldtype].backname[4] = bgnum + '1';
                        ccAddFileListName(16, FIELDINFO[fieldtype].backname);
                    }
                }

                if (game->GetServer() == 0 || game->GetServer() == 1 || game->GetServer() == 2 || game->GetServer() == 3 || game->GetServer() == 4) {
                    ccAddFileListName(16, tobjName[game->GetServer()]);
                }
                ccAddFileListName(16, "field_eff.CCS");

                if (fieldtype == 0 || fieldtype == 1 || fieldtype == 2 || fieldtype == 3) {
                    ccAddFileListName(16, "sfzair1.CCS");
                }
            }
            else {
                evarea = FindEventAreaCCS(eventAreaNumber);
                ccAddFileListName(18, evarea->ccsname);

                if (eventAreaNumber == 8) {
                    ccAddFileListName(18, "se4_8.CCS");
                }
                if (eventAreaNumber == 12) {
                    ccAddFileListName(18, "se4_9.CCS");
                }
                ccAddFileListName(15, "town_z.CCS");
            }
        }
        else {
            if (worldman->hackFlag != 3) {
                ccAddFileListName(16, FIELDINFO[fieldtype].ccsname);
                FIELDINFO[fieldtype].backname[4] = bgnum + '1';
                FIELDINFO2[fieldtype].backname[6] = bgnum + '1';
                if (saveData->crisis) {
                    ccAddFileListName(16, FIELDINFO2[fieldtype].backname);
                }
                else {
                    ccAddFileListName(16, FIELDINFO[fieldtype].backname);
                }
            }
            else {
                FIELDINFO2[fieldtype].backname[6] = bgnum + '1';
                ccAddFileListName(16, FIELDINFO2[fieldtype].ccsname);
                ccAddFileListName(16, FIELDINFO2[fieldtype].backname);
            }
            if (game->GetServer() == 0 || game->GetServer() == 1 || game->GetServer() == 2 || game->GetServer() == 3 || game->GetServer() == 4) {
                ccAddFileListName(16, tobjName[game->GetServer()]);
            }
            ccAddFileListName(16, "field_eff.CCS");

            if (fieldtype == 0 || fieldtype == 1 || fieldtype == 2 || fieldtype == 3) {
                ccAddFileListName(16, "sfzair1.CCS");
            }
        }
        break;
    case 2:

        SetDungeonTexClut();

        if (texType == 1) {
            ccAddFileListName(17, DungeonName2[dungeonType[game->GetDungeon()] * 2]);
        }
        else {
            ccAddFileListName(17, DungeonName[dungeonType[game->GetDungeon()] * 2]);
        }
        if (dungeonType[game->GetDungeon()] == 8 || dungeonType[game->GetDungeon()] == 9) {
            ccAddFileListName(16, "field_eff.CCS");
        }

        switch (eventAreaNumber) {
        case 16:
            ccAddFileListName(18, "se1_7_2.ccs");
            break;
        case 91:
            ccAddFileListName(18, "se3_5_2.ccs");
            break;
        case 23:
            ccAddFileListName(18, "se1_3.ccs");
            break;
        case 25:
            ccAddFileListName(18, "se1_4.ccs");
            break;
        case 71:
            ccAddFileListName(18, "se3_1.ccs");
            break;
        case 77:
            ccAddFileListName(18, "se3_3.ccs");
            break;
        case 101:
            ccAddFileListName(18, "se4_2.ccs");
            break;
        case 48:

            if (game->GetDungeon() == 1) {
                ccAddFileListName(18, "se2_2.ccs");
            }
            break;
        }
        break;
    }
}

void WORLD_MAN::RoomSelect(int floor, int block)
{
    unsigned int bgcol;

    bgcol = 0;
    ccSys->SetClearColor(bgcol);
    dungeon[game->GetDungeon()]->ClearRoom();
    dungeon[game->GetDungeon()]->SetRoom(floor, block);
    dungeon[game->GetDungeon()]->RoomSelect(position, floor, block);
    game->ChangeScene(-2, -2, -2, -2, floor, block);
}

static inline void ChangeSceneDown(ccGame* g, DUNGEON* d)
{
    g->ChangeScene(2, -2, -2, -2, d->GetLevel(), d->GetDownRoom());
}

static inline void ChangeSceneUp(ccGame* g, DUNGEON* d)
{
    g->ChangeScene(2, -2, -2, -2, d->GetLevel(), 0);
}

void WORLD_MAN::Enter(float* pos)
{
    EVENTAREA_INFO* info;
    int n;
    warpFlag = 0;

    switch (flag) {
    case 0:
        break;
    case 1:

        eventAreaNumber = game->GetField();
        info = FindEventAreaInfo(eventAreaNumber);

        if (game->GetField()) {
            if (info->model == 1) {
                switch (eventAreaNumber) {
                case 15:
                    if (game->GetBlock() == 0 || game->GetBlock() == -1) {
                        ((EVENTAREA02*)eventmap)->ChangeBlock(1);
                        game->ChangeScene(-2, -2, -2, -2, -2, 1);
                    }
                    else {
                        ((EVENTAREA02*)eventmap)->ChangeBlock(0);
                        game->ChangeScene(-2, -2, -2, -2, -2, 0);
                    }
                    break;
                case 16:
                case 91:
                    if (game->GetBlock() == 0 || game->GetBlock() == -1) {
                        game->ChangeArea(2, 0);
                    }
                    else {
                        ((EVENTAREA07*)eventmap)->ChangeBlock(0);
                        game->ChangeScene(-2, -2, -2, -2, -2, 0);
                    }
                    break;
                case 66:
                    game->ChangeArea(2, 0);
                    break;
                case 67:
                    break;
                }
            }
            else {
                position[0] = 0.0f;
                position[1] = 0.0f;
                position[2] = 0.0f;
                position[3] = 0.0f;
                game->ChangeArea(2, 0);
            }
        }
        else {
            position[0] = 0.0f;
            position[1] = 0.0f;
            position[2] = 0.0f;
            position[3] = 0.0f;
            game->ChangeArea(2, 0);
        }
        break;
    case 2:

        n = dungeon[game->GetDungeon()]->GotoNextRoom(position, pos);

        if (n == -100) {
            break;
        }
        if (n != 15 && n != -1 && n != -255) {
            game->ChangeScene(-2, -2, -2, -2, -2, n);
        }
        else {
            if (n == 15) {
                if (game->GetFloor() == 0) {
                    if (fieldtype != 4) {
                        if (eventAreaNumber) {
                            game->ChangeArea(1, eventAreaNumber);
                        }
                        else {
                            game->ChangeArea(1, 0);
                        }
                    }
                    else {
                        entryFlag[game->GetDungeon() + 1] = 0;
                        game->ChangeScene(2, -2, -2, 0, 0, GetLastRoom());
                    }
                }
                else {
                    dungeon[game->GetDungeon()]->level--;
                    ChangeSceneDown(game, dungeon[game->GetDungeon()]);
                }
            }
            else if (n == -1) {
                if (fieldtype != 4) {
                    dungeon[game->GetDungeon()]->level++;
                    ChangeSceneUp(game, dungeon[game->GetDungeon()]);
                }
                else {
                    switch (game->GetDungeon()) {
                    case 0:

                        entryFlag[game->GetDungeon() + 1] = 0;
                        lastRoom = game->GetBlock();
                        game->ChangeScene(2, -2, -2, 1, 0, 0);
                        break;
                    case 1:
                        dungeon[game->GetDungeon()]->level++;
                        ChangeSceneUp(game, dungeon[game->GetDungeon()]);
                        break;
                    }
                }
            }
            else if (n == -255) {
                switch (eventAreaNumber) {
                case 27:
                    game->ChangeArea(1, 1);
                    // Fall through
                case 46:
                    game->ChangeArea(1, 2);
                    break;
                case 73:
                    game->ChangeArea(1, 4);
                    break;
                case 47:

                    if (volumeNum == 2) {
                        game->ChangeArea(1, 9);
                    }
                    else {
                        game->ChangeArea(1, 10);
                    }
                    break;
                case 108:
#ifdef VERSION_JP
                    game->ChangeArea(1, 9);
#else
                    game->ChangeArea(1, 12);
#endif
                    break;
                case 66:
                    game->ChangeArea(1, 67);
                    break;
                }
            }
        }
        break;
    }
}

void WORLD_MAN::GoField()
{
    switch (flag) {
    case 2:
        if (fieldtype == 4) {
            if (game->GetDungeon() == 1) {
                entryFlag[game->GetDungeon() + 1] = 0;
                game->ChangeScene(2, -2, -2, 0, 0, GetLastRoom());
            }
        }
        else {
            if (eventAreaNumber) {
                game->ChangeArea(1, eventAreaNumber);
            }
            else {
                game->ChangeArea(1, 0);
            }
        }
        break;
    }
}

void WORLD_MAN::GetCenter(float* c)
{
    sceVu0CopyVector(c, centerPos);
}

// 0xFF (dungeonSize: 0) means unset
static void CopyWordParam(WORDPARAM* wp, WORDPARAM* wp2)
{
    if (wp2->fieldType != 0xFF) {
        wp->fieldType = wp2->fieldType;
    }

    if (wp2->dungeonSize) {
        wp->dungeonSize = wp2->dungeonSize;
    }

    if (wp2->weather != 0xFF) {
        wp->weather = wp2->weather;
    }

    if (wp2->ground != 0xFF) {
        wp->ground = wp2->ground;
    }

    if (wp2->object != 0xFF) {
        wp->object = wp2->object;
    }

    if (wp2->areaLevel != 0xFF) {
        wp->areaLevel = wp2->areaLevel;
    }

    if (wp2->enemyOfs != 0xFF) {
        wp->enemyOfs = wp2->enemyOfs;
    }

    if (wp2->itemOfs != 0xFF) {
        wp->itemOfs = wp2->itemOfs;
    }

    if (wp2->circleOfs != 0xFF) {
        wp->circleOfs = wp2->circleOfs;
    }
}

static inline int CheckWeather(int fieldType, int weather)
{
    switch (fieldType) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
        if (weather > 3) {
            weather = 0;
        }
        break;
    case 7:
    case 8:
    case 9:
    case 10:
        if (weather > 7) {
            weather = 0;
        }
        break;
    case 5:
    case 6:
        if (weather == 8) {
            return 4;
        }
        else if (weather == 9) {
            return 5;
        }
        else if (weather > 3) {
            return 0;
        }
        break;
    }

    return weather;
}

// Keywords seed the rolls; keyword parameters, then event areas override

void WORLD_MAN::SimGenerateCode(int w0, int w1, int w2)
{
    int i;
    int j;
    int root;
    WORDPARAM* paramsort[3];
    WORDPARAM* words[3];
    WORDPARAM* tmp;
    WORDPARAM tmpparam[3];
    EVENTAREA_INFO* areaInfo;
    A = w0;
    B = w1;
    C = w2;

    words[0] = GetWordParamPtr(0, 0, w0);
    words[1] = GetWordParamPtr(0, 1, w1);
    words[2] = GetWordParamPtr(0, 2, w2);

    seed = root = w0 * 1000000 + w1 * 1000 + w2;

    fieldSeed = fieldrand(0xFFFFFFFE);
    dungeonSeed[0] = fieldrand(0xFFFFFFFE);
    dungeonSeed[1] = fieldrand(0xFFFFFFFE);
    dungeonSeed[2] = fieldrand(0xFFFFFFFE);

    paramsort[0] = words[0];
    paramsort[1] = words[1];
    paramsort[2] = words[2];

    for (i = 1; i < 3; i++) {
        for (j = i - 1; j >= 0; j--) {
            if (paramsort[j]->pri > paramsort[j + 1]->pri) {
                tmp = paramsort[j];
                paramsort[j] = paramsort[j + 1];
                paramsort[j + 1] = tmp;
            }
            else {
                break;
            }
        }
    }

    wordparam->fieldType = fieldrand(11);
    wordparam->weather = CheckWeather(wordparam->fieldType, fieldrand(10));
    wordparam->dungeonSize = fieldrand(10) + 1;
    wordparam->ground = fieldrand(3);
    wordparam->object = fieldrand(3);
    wordparam->areaLevel = fieldrand(5) + 1;
    wordparam->enemyOfs = fieldrand(20) - 9;
    wordparam->itemOfs = fieldrand(20) - 9;
    wordparam->circleOfs = fieldrand(3);

    for (i = 0; i < 3; i++) {
        memcpy(&tmpparam[i], paramsort[i], sizeof(WORDPARAM));
    }

    CopyWordParam(&tmpparam[0], &tmpparam[1]);
    CopyWordParam(&tmpparam[0], &tmpparam[2]);

    CopyWordParam(wordparam, &tmpparam[0]);

    eventAreaNumber = ccCheckEventAreaNum(w0, w1, w2);

    if (eventAreaNumber) {
        areaInfo = ccGetEventAreaInfo(eventAreaNumber);
        if (areaInfo->circle != 0xFF) {
            wordparam->circleOfs = areaInfo->circle;
        }
        if (areaInfo->enemy != 0xFF) {
            wordparam->enemyOfs = areaInfo->enemy;
        }
        if (areaInfo->item != 0xFF) {
            wordparam->itemOfs = areaInfo->item;
        }

        if (areaInfo->type != 0xFF) {
            wordparam->fieldType = areaInfo->type;
        }
        if (areaInfo->bgnum != 0xFF) {
            wordparam->weather = areaInfo->bgnum;
        }
    }

    wordparam->weather = CheckWeather(wordparam->fieldType, wordparam->weather);
    fieldtype = wordparam->fieldType;
    bgnum = wordparam->weather;
    dungeonType[0] = 0;

    SetDungeonTypeFromField();

    wordparam->ID = root;

    if (A == 131) {
        timeSym = 1;
    }
    else {
        timeSym = 0;
    }

    if (wordparam->dungeonSize > 10) {
        wordparam->dungeonSize = 1;
    }
    dungeonLevelNum = dungeonData[wordparam->dungeonSize].levelMax;
    dungeonRoomNum = dungeonData[wordparam->dungeonSize].roomMax;
}

void WORLD_MAN::SetGenerateCode(int w0, int w1, int w2)
{
    SimGenerateCode(w0, w1, w2);

    if (wordparam->fieldType != 4) {
        game->ChangeArea(1, eventAreaNumber);
    }
    else {
        if (eventAreaNumber == 0) {
            game->ChangeArea(2, 0);
        }
        else {
            game->ChangeScene(2, -2, eventAreaNumber, 0, 0, 0);
        }
    }
}

int WORLD_MAN::GetTime()
{
    if (fieldtype == 4 || fieldtype == 7 || fieldtype == 8 || fieldtype == 9 || fieldtype == 10) {
        switch (bgnum) {
        case 0:
        case 3:
        case 4:
        case 6:
            return 0;

        case 1:
            return 1;

        default:
            return 2;
        }
    }

    else if (fieldtype == 5 || fieldtype == 6) {
        switch (bgnum) {
        case 0:
        case 3:
        case 4:
            return 0;

        case 1:
            return 1;

        default:
            return 2;
        }
    }
    else {
        switch (bgnum) {
        case 0:
        case 3:
            return 0;

        case 1:
            return 1;

        default:
            return 2;
        }
    }
}

int WORLD_MAN::GetBG()
{
    return bgnum;
}

int WORLD_MAN::GetFieldType()
{
    return fieldtype;
}

int WORLD_MAN::CheckLensFlare()
{
    if (hackFlag == 3) {
        return 0;
    }
    if (saveData->crisis == 1) {
        return 0;
    }

    if (GetWeather() == 0 || GetWeather() == 1 || GetWeather() == 4) {
        if (GetTime() == 0 || GetTime() == 1) {
            return 1;
        }
    }

    return 0;
}

// Field types by background count (FIELDINFO): 4, 8 and 6 backgrounds
static inline int WeatherOf4BG(int bgnum)
{
    switch (bgnum) {
    case 0:
    case 1:
    case 2:
        return 0;
    case 3:
        return 1;
    default:
        return 0;
    }
}

static inline int WeatherOf8BG(int bgnum)
{
    switch (bgnum) {
    case 0:
    case 1:
    case 2:
        return 0;
    case 3:
        return 1;
    case 4:
    case 5:
        return 2;
    case 6:
    case 7:
        return 3;
    default:
        return 0;
    }
}

static inline int WeatherOf6BG(int bgnum)
{
    switch (bgnum) {
    case 0:
    case 1:
    case 2:
    case 3:
        return 4;
    default:
        return 5;
    }
}

int WORLD_MAN::GetWeather()
{
    switch (fieldtype) {
    case 0:
    case 1:
    case 2:
    case 3:
        return WeatherOf4BG(bgnum);

    case 4:
    case 7:
    case 8:
    case 9:
    case 10:
        return WeatherOf8BG(bgnum);

    default:
        return WeatherOf6BG(bgnum);
    }
}

void WORLD_MAN::DeleteEvent()
{
    switch (eventAreaNumber) {
    case 0:
        break;
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
        delete (EVENTAREAB0*)eventmap;
        break;
    case 9:
    case 10:
    case 11:
    case 12:
        delete (EVENTAREAB8*)eventmap;
        break;
    case 13:
        delete (EVENTAREA01*)eventmap;
        break;
    case 15:
        delete (EVENTAREA02*)eventmap;
        break;
    case 16:
        delete (EVENTAREA07*)eventmap;
        break;
    case 66:
        delete (EVENTAREA04*)eventmap;
        break;
    case 91:
        delete (EVENTAREA06*)eventmap;
        break;
    case 67:
        delete (EVENTAREA05*)eventmap;
        break;
    case 43:
        delete (EVENTAREA03*)eventmap;
        break;
#ifndef VERSION_JP
    case 126:
        delete (EVENTAREA08*)eventmap;
        break;
#endif
    }
}

void WORLD_MAN::SetDungeonTexClut()
{
    int flag;
    EVENTAREA_INFO* info;

    flag = 2;

    texType = 0;
    clutType = flag;

    if (eventAreaNumber == 120) {
        return;
    }

    if (eventAreaNumber) {
        info = FindEventAreaInfo(eventAreaNumber);
        flag = info->flag;
    }
    else {
        flag = 0;
    }
    switch (game->GetServer()) {
    case 0:
        switch (fieldtype) {
        case 0:
            texType = 1;
            break;
        case 1:
            texType = 1;
            break;
        case 2:
            break;
        case 3:
            break;
        case 4:
            break;
        case 5:
            break;
        case 6:
            break;
        case 7:
            break;
        case 8:
            texType = 1;
            break;
        case 9:
            break;
        case 10:
            texType = 1;
            break;
        }
        break;
    case 1:
        switch (fieldtype) {
        case 0:
            texType = 1;
            break;
        case 1:
            texType = 1;
            clutType = 3;
            break;
        case 2:
            clutType = 3;
            break;
        case 3:
            clutType = 3;
            break;
        case 4:
            clutType = 3;
            break;

        case 7:
            clutType = 3;
            break;
        case 8:
            texType = 1;
            break;
        case 9:
            clutType = 3;
            break;
        case 10:
            texType = 1;
            break;
        }
        break;
    case 2:
        switch (fieldtype) {
        case 0:
            texType = 1;
            clutType = 3;
            break;
        case 1:
            texType = 1;
            clutType = 3;
            break;
        case 2:
            clutType = 3;
            break;
        case 3:
            clutType = 3;
            break;
        case 4:
            clutType = 3;
            break;
        case 5:
            clutType = 3;
            break;
        case 6:
            clutType = 3;
            break;
        case 7:
            clutType = 3;
            break;
        case 8:
            texType = 1;
            clutType = 3;
            break;
        case 9:
            clutType = 3;
            break;
        case 10:
            texType = 1;
            clutType = 3;
            break;
        }
        break;
    case 3:
        switch (fieldtype) {
        case 0:
            texType = 1;
            clutType = 3;
            break;
        case 1:
            texType = 1;
            clutType = 4;
            break;
        case 2:
            clutType = 4;
            break;
        case 3:
            clutType = 4;
            break;
        case 4:
            clutType = 4;
            break;
        case 5:
            clutType = 3;
            break;
        case 6:
            clutType = 3;
            break;
        case 7:
            clutType = 3;
            break;
        case 8:
            texType = 1;
            clutType = 3;
            break;
        case 9:
            clutType = 4;
            break;
        case 10:
            texType = 1;
            clutType = 3;
            break;
        }
        break;
    case 4:
        switch (fieldtype) {
        case 0:
            texType = 1;
            clutType = 4;
            break;
        case 1:
            texType = 1;
            clutType = 4;
            break;
        case 2:
            clutType = 4;
            break;
        case 3:
            clutType = 4;
            break;
        case 4:
            clutType = 4;
            break;
        case 5:
            clutType = 4;
            break;
        case 6:
            clutType = 4;
            break;
        case 7:
            clutType = 4;
            break;
        case 8:
            texType = 1;
            clutType = 4;
            break;
        case 9:
            clutType = 4;
            break;
        case 10:
            texType = 1;
            clutType = 4;
            break;
        }
        break;
    }
}

void WORLD_MAN::GO(int f)
{
    static int fogflag = 0;
    int i;
    EVENTAREA_INFO* info;
    int dseed;

    mapAlpha = 1.0f;
    dof->ox = 0.0f;
    dof2->ox = 0.0f;
    bgLayer[0] = new ccLayer(-100, sysLayer.view);
    bgLayer[0]->SetFrame(0, 0, 512, 384);
    bgLayer[1] = new ccLayer(-90, sysLayer.view);
    bgLayer[1]->SetFrame(0, 0, 512, 384);
    bgLayer[2] = new ccLayer(-80, sysLayer.view);
    bgLayer[2]->SetFrame(0, 0, 512, 384);
    bgLayer[3] = new ccLayer(-70, sysLayer.view);
    bgLayer[3]->SetFrame(0, 0, 512, 384);
    bgLayer[4] = new ccLayer(-60, sysLayer.view);
    bgLayer[4]->SetFrame(0, 0, 512, 384);
    bgLayer[5] = new ccLayer(-50, sysLayer.view);
    bgLayer[5]->SetFrame(0, 0, 512, 384);
    bgLayer[6] = new ccLayer(-45, sysLayer.view);
    bgLayer[6]->SetFrame(0, 0, 512, 384);
    bgLayer[7] = new ccLayer(-40, sysLayer.view);
    bgLayer[7]->SetFrame(0, 0, 512, 384);
    bgLayer[8] = new ccLayer(-35, sysLayer.view);
    bgLayer[8]->SetFrame(0, 0, 512, 384);
    bgLayer[9] = new ccLayer(-30, sysLayer.view);
    bgLayer[9]->SetFrame(0, 0, 512, 384);
    objLayer = new ccLayer(0, sysLayer.view);
    objLayer->SetFrame(0, 0, LAYER_W, LAYER_H);
    obj2Layer = new ccLayer(-10, sysLayer.view);
    obj2Layer->SetFrame(0, 0, LAYER_W, LAYER_H);
    floorLayer = new ccLayer(-20, sysLayer.view);
    floorLayer->SetFrame(0, 0, LAYER_W, LAYER_H);
    charLayer = new ccLayer(10, sysLayer.view);
    charLayer->SetFrame(0, 0, LAYER_W, LAYER_H);
    effLayer = new ccLayer(20, sysLayer.view);
    effLayer->SetFrame(0, 0, LAYER_W, LAYER_H);
    refLayer = new ccLayer(30, sysLayer.view);
    refLayer->SetFrame(0, 0, LAYER_W, LAYER_H);
    cloudLayer = new ccLayer(5, sysLayer.view);
    cloudLayer->SetFrame(0, 0, LAYER_W, LAYER_H);
    if (shadow) {
        delete shadow;
        shadow = 0;
    }

    if (shadow2) {
        delete shadow2;
        shadow2 = 0;
    }

    centerPos[0] = 0.0f;
    centerPos[1] = 0.0f;
    hackFlag = 2;

    flag = f;
    if (f != 2) {
        switch (f) {
        case 0:
            for (i = 0; i < 4; i++) {
                entryFlag[i] = 0;
            }

            position[0] = 0.0f;
            position[1] = 0.0f;
            position[2] = 0.0f;
            position[3] = 0.0f;
            minx = -24000.0f;
            miny = -24000.0f;
            maxx = 24000.0f;
            maxy = 24000.0f;
            if (roottown == 0) {
                switch (game->GetTown()) {
                case 0:
                    roottown = new ROOTTOWN01();
                    break;
                case 1:
                    roottown = new ROOTTOWN02();
                    break;
                case 2:
                    roottown = new ROOTTOWN03();
                    break;
                case 3:
                    roottown = new ROOTTOWN04();
                    break;
                case 4:
                    roottown = new ROOTTOWN05();
                    break;
#ifndef VERSION_JP
                case 5:
                    roottown = new ROOTTOWN06();
                    break;
#endif
                }
            }

            GateNum = 0;
            break;
        case 1:
            for (i = 1; i < 4; i++) {
                entryFlag[i] = 0;
            }

            eventAreaNumber = game->GetField();
            info = FindEventAreaInfo(eventAreaNumber);
            switch (fieldtype) {
            case 0:
                defSE = 0x20F0;
                break;
            case 1:
                defSE = 0x20F0;
                break;
            case 2:
                defSE = 0x90B0C0;
                break;
            case 3:
                defSE = 0x90B0C0;
                break;
            case 5:
                defSE = 0xE0E0E0;
                break;
            case 6:
                defSE = 0xD0D0D0;
                break;
            case 7:
                defSE = 0x405060;
                break;
            case 8:
                defSE = 0x6040;
                break;
            case 9:
                defSE = 0x6040;
                break;
            case 10:
                defSE = 0xC000;
                break;
            default:
                defSE = 0xC000;
                break;
            }

            if (game->GetField() == 0) {
                seed = fieldSeed;
                randcnt = 0;
                eventAreaFlag = 0;
                position[0] = 0.0f;
                position[1] = 0.0f;
                position[2] = 0.0f;
                position[3] = 0.0f;
                minx = 0.0f;
                miny = 0.0f;
                maxx = 48000.0f;
                maxy = 48000.0f;
                if (world == 0) {
                    world = new WORLD();
                    world->SetHackFlag(hackFlag);
#ifndef VERSION_JP
                    if (saveData->eventFlag[314] & 0x4000000000000000L) {
                        world->SetHackFlag(2);
                        worldman->hackFlag = 2;
                    }
#endif

                    world->Init();
                    world->Generate();
                }
            }
            else if (info->model == 0) {
                seed = fieldSeed;
                randcnt = 0;
                eventAreaFlag = 0;
                position[0] = 0.0f;
                position[1] = 0.0f;
                position[2] = 0.0f;
                position[3] = 0.0f;
                minx = 0.0f;
                miny = 0.0f;
                maxx = 48000.0f;
                maxy = 48000.0f;
                if (world == 0) {
                    world = new WORLD();
                    world->SetHackFlag(info->flag);
                    worldman->hackFlag = info->flag;
#ifndef VERSION_JP
                    if (saveData->eventFlag[314] & 0x4000000000000000L) {
                        world->SetHackFlag(2);
                        worldman->hackFlag = 2;
                    }
#endif

                    world->Init();
                    world->Generate();
                }
            }
            else {
                eventAreaFlag = 1;
                position[0] = 0.0f;
                position[1] = 0.0f;
                position[2] = 0.0f;
                position[3] = 0.0f;
                minx = -48000.0f;
                miny = -48000.0f;
                maxx = 48000.0f;
                maxy = 48000.0f;
                if (eventmap == 0) {
                    switch (eventAreaNumber) {
                    case 1:
                    case 2:
                    case 3:
                    case 4:
                    case 5:
                    case 6:
                    case 7:
                    case 8:
                        eventmap = new EVENTAREAB0();
                        break;
                    case 9:
                    case 10:
                    case 11:
                    case 12:
                        eventmap = new EVENTAREAB8();
                        break;
                    case 0xD:
                        eventmap = new EVENTAREA01();
                        break;
                    case 0xF:
                        eventmap = new EVENTAREA02();
                        break;
                    case 0x10:
                        eventmap = new EVENTAREA07();
                        break;
                    case 0x42:
                        eventmap = new EVENTAREA04();
                        break;
                    case 0x5B:
                        eventmap = new EVENTAREA06();
                        break;
                    case 0x43:
                        eventmap = new EVENTAREA05();
                        break;
                    case 0x2B:
                        eventmap = new EVENTAREA03();
                        break;
#ifndef VERSION_JP
                    case 0x7E:
                        eventmap = new EVENTAREA08();
                        break;
#endif
                    default:
                        ccHalt();
                        break;
                    }
                }
            }
            break;
        }
    }
    else {
        minx = 0.0f;
        miny = 0.0f;
        maxx = 60000.0f;
        maxy = 60000.0f;
        dungeonback = 0;
        info = FindEventAreaInfo(eventAreaNumber);
        if ((eventAreaNumber != 0) && (info != 0)) {
            worldman->hackFlag = info->flag;
#ifndef VERSION_JP
            if (saveData->eventFlag[314] & 0x4000000000000000L) {
                worldman->hackFlag = 2;
            }
#endif
        }

        if (dungeon[game->GetDungeon()] == 0) {
            seed = dungeonSeed[game->GetDungeon()];
            randcnt = 0;
            dungeon[game->GetDungeon()] = new DUNGEON(game->GetDungeon());
            dungeon[game->GetDungeon()]->Generate();
            dungeon[game->GetDungeon()]->GetStartPosition(position);
        }
        else if (worldman->prevFlag != 0) {
            dungeon[game->GetDungeon()]->ClearRoom();
            dungeon[game->GetDungeon()]->SetRoom(worldman->prevFloor, worldman->prevBlock);
            worldman->prevFlag = 0;
        }

        if ((worldman->fieldtype == 4) && (game->GetDungeonPrev() == 1) && (lastRoom == game->GetBlock()) && (game->GetDungeon() == 0)) {
            dseed = seed;
#ifdef VERSION_JP
            sceVu0CopyVector(position, dungeon[0]->startpos[1][0]);
#else
            sceVu0CopyVector(position, dungeon[0]->startpos[0][1]);
#endif
            dungeon[game->GetDungeon()]->ClearRoom();
            dungeon[game->GetDungeon()]->SetRoom(0, lastRoom);
            seed = dseed;
            randcnt = 0;
            dungeonback = 1;
        }
    }

    shadow = new ccShadowPacket(objLayer->priority + 2, sysLayer.view);
    shadow->SetBuffer(896, 0, 256, 256);
    shadow->SetZBuffer(48, 960, 0);
    shadow->SetShift(14);
    shadow->SetAlpha(48);
    shadow2 = new ccShadowPacket(objLayer->priority + 2, sysLayer.view);
    shadow2->SetBuffer(896, 0, 128, 128);
    shadow2->SetZBuffer(48, 960, 0);
    shadow2->SetMulti(2);
    shadow2->SetShift(14);
    shadow2->SetAlpha(32);
    ccDrawEnv::active->SetShadowPacket(shadow);
    sceVu0CopyVector(ccDrawEnv::active->shadowVector, lightDirc);
}

void WORLD_MAN::Draw()
{
    switch (flag) {
    case 0:
        roottown->Draw();
        break;
    case 1:
        if (game->field == 0) {
            world->Draw();
        }
        else if (eventAreaFlag == 1) {
            eventmap->Draw();
        }
        else {
            world->Draw();
        }
        break;
    case 2:
        dungeon[game->dungeon]->Draw();
        break;
    }
}

void WORLD_MAN::SetCenter(float x, float y)
{
    centerPos[0] = x;
    centerPos[1] = y;

    switch (flag) {
    case 0:
        roottown->SetCenter(x, y);
        break;
    case 1:
        if (game->field == 0) {
            world->SetCenter(x, y);
        }

        else if (eventAreaFlag == 1) {
            eventmap->SetCenter(x, y);
        }
        else {
            world->SetCenter(x, y);
        }
        break;
    case 2:
        dungeon[game->dungeon]->SetCenter(x, y);
        break;
    }
}

void WORLD_MAN::AddCenter(float x, float y)
{
    centerPos[0] += x;
    centerPos[1] += y;

    switch (flag) {
    case 0:
        roottown->AddCenter(x, y);
        break;
    case 1:
        if (game->field == 0) {
            world->AddCenter(x, y);
        }

        else if (eventAreaFlag == 1) {
            eventmap->AddCenter(x, y);
        }
        else {
            world->AddCenter(x, y);
        }
        break;
    case 2:
        dungeon[game->dungeon]->AddCenter(x, y);
        break;
    }
}

float WORLD_MAN::GetHeight(float x, float y)
{
    switch (flag) {
    case 0:
        return roottown->GetHeight(x, y);

    case 1:
        if (game->field == 0) {
            return world->GetHeight(x, y);
        }

        else if (eventAreaFlag == 0) {
            return world->GetHeight(x, y);
        }
        break;

    case 2:
        return dungeon[game->dungeon]->GetHeight(x, y);
    }

    return 0.0f;
}

void WORLD_MAN::SetCharPosition(float* p, float* f0, float* f1, float* f2)
{
    sceVu0FVECTOR pos;
    sceVu0FVECTOR temp = { 0.0f, 0.0f, 0.0f, 1.0f };
    sceVu0FVECTOR rot = { 0.0f, 0.0f, 0.0f, 1.0f };
    sceVu0FMATRIX m;

    switch (flag) {
    case 0:
        switch (game->GetTown()) {
        case 0:
            p[1] = 0.0f;
            p[2] = 5600.0f;
            p[3] = 600.0f;
            p[4] = 0.0f;
            break;
        case 1:
            p[1] = 0.0f;
            p[2] = 3500.0f;
            p[3] = 0.0f;
            p[4] = 0.0f;
            break;
        case 2:
            p[1] = 0.0f;
            p[2] = 600.0f;
            p[3] = 0.0f;
            p[4] = 0.0f;
            break;
        case 3:
            p[1] = 0.0f;
            p[2] = 6000.0f;
            p[3] = 0.0f;
            p[4] = 0.0f;
            break;
        case 4:
            p[1] = 600.0f;
            p[2] = -3900.0f;
            p[3] = 0.0f;
            p[4] = 3.1415927f;
            break;
        }

        if (f0[0] != -1.0f) {
            f0[1] = 200.0f + p[1];
            f0[2] = 100.0f + p[2];
            f0[3] = p[3];
            f0[4] = p[4];
        }

        if (f1[0] != -1.0f) {
            f1[1] = p[1] - 200.0f;
            f1[2] = 100.0f + p[2];
            f1[3] = p[3];
            f1[4] = p[4];
        }

        if (f2[0] != -1.0f) {
            f2[1] = p[1];
            f2[2] = 300.0f + p[2];
            f2[3] = p[3];
            f2[4] = p[4];
        }
        break;
    case 1:
        if (game->GetField() != 0) {
            if (eventAreaFlag == 1) {
                p[1] = eventStartPos[0];
                p[2] = eventStartPos[1];
                p[3] = eventStartPos[2];
                p[4] = eventStartPos[3];
                switch (game->GetField()) {
                case 0x10:
                case 0x42:
                    if (f0[0] != -1.0f) {
                        f0[1] = 200.0f + p[1];
                        f0[2] = p[2] - 150.0f;
                        f0[3] = p[3];
                        f0[4] = p[4];
                    }

                    if (f1[0] != -1.0f) {
                        f1[1] = p[1] - 200.0f;
                        f1[2] = p[2] - 150.0f;
                        f1[3] = p[3];
                        f1[4] = p[4];
                    }

                    if (f2[0] != -1.0f) {
                        f2[1] = p[1];
                        f2[2] = 300.0f + p[2];
                        f2[3] = p[3];
                        f2[4] = p[4];
                        return;
                    }
                    break;
                case 0xC:
                    p[1] = 82.0f;
                    p[2] = -11122.0f;
                    p[3] = 910.0f;
                    p[4] = 3.1415927f;
                    if (f0[0] != -1.0f) {
                        f0[1] = -54.0f;
                        f0[2] = -11525.0f;
                        f0[3] = 910.0f;
                        f0[4] = p[4];
                    }

                    if (f1[0] != -1.0f) {
                        f1[1] = 256.0f;
                        f1[2] = -11519.0f;
                        f1[3] = 910.0f;
                        f1[4] = p[4];
                    }

                    if (f2[0] != -1.0f) {
                        f2[1] = p[1];
                        f2[2] = 300.0f + p[2];
                        f2[3] = p[3];
                        f2[4] = p[4];
                        return;
                    }
                    break;
                default:
                    if (f0[0] != -1.0f) {
                        f0[1] = 300.0f + p[1];
                        f0[2] = 150.0f + p[2];
                        f0[3] = p[3];
                        f0[4] = p[4];
                    }

                    if (f1[0] != -1.0f) {
                        f1[1] = p[1] - 300.0f;
                        f1[2] = 150.0f + p[2];
                        f1[3] = p[3];
                        f1[4] = p[4];
                    }

                    if (f2[0] != -1.0f) {
                        f2[1] = p[1];
                        f2[2] = 300.0f + p[2];
                        f2[3] = p[3];
                        f2[4] = p[4];
                        return;
                    }
                    break;
                }
            }
            else {
                if (game->areaPrev == 2) {
                    switch (fieldtype) {
                    case 10:
                        position[0] = 900.0f + dungeonPos[0][0];
                        position[1] = dungeonPos[0][1];
                        position[2] = 500.0f + dungeonPos[0][2];
                        position[3] = 1.57f;
                        break;
                    case 6:
                        position[0] = dungeonPos[0][0];
                        position[1] = 900.0f + dungeonPos[0][1];
                        position[2] = 500.0f + dungeonPos[0][2];
                        position[3] = 3.1415927f;
                        break;
                    default:
                        position[0] = dungeonPos[0][0];
                        position[1] = dungeonPos[0][1] - 900.0f;
                        position[2] = 500.0f + dungeonPos[0][2];
                        position[3] = 0.0f;
                        break;
                    }
                }
                else {
                    position[0] = fieldStartPos[0];
                    position[1] = fieldStartPos[1];
                    position[2] = fieldStartPos[2];
                    position[3] = 0.0f;
                }

                p[1] = position[0];
                p[2] = position[1];
                p[3] = position[2];
                p[4] = position[3];
                if (f0[0] != -1.0f) {
                    f0[1] = 200.0f + p[1];
                    f0[2] = 100.0f + p[2];
                    f0[3] = p[3];
                    f0[4] = p[4];
                }

                if (f1[0] != -1.0f) {
                    f1[1] = p[1] - 200.0f;
                    f1[2] = 100.0f + p[2];
                    f1[3] = p[3];
                    f1[4] = p[4];
                }

                if (f2[0] != -1.0f) {
                    f2[1] = p[1];
                    f2[2] = 300.0f + p[2];
                    f2[3] = p[3];
                    f2[4] = p[4];
                    return;
                }
            }
        }
        else {
            if (game->areaPrev == 2) {
                switch (fieldtype) {
                case 10:
                    position[0] = 900.0f + dungeonPos[0][0];
                    position[1] = dungeonPos[0][1];
                    position[2] = 500.0f + dungeonPos[0][2];
                    position[3] = 1.57f;
                    break;
                case 6:
                    position[0] = dungeonPos[0][0];
                    position[1] = 900.0f + dungeonPos[0][1];
                    position[2] = 500.0f + dungeonPos[0][2];
                    position[3] = 3.1415927f;
                    break;
                default:
                    position[0] = dungeonPos[0][0];
                    position[1] = dungeonPos[0][1] - 900.0f;
                    position[2] = 500.0f + dungeonPos[0][2];
                    position[3] = 0.0f;
                    break;
                }
            }
            else {
                position[0] = fieldStartPos[0];
                position[1] = fieldStartPos[1];
                position[2] = fieldStartPos[2];
                position[3] = 0.0f;
            }

            p[1] = position[0];
            p[2] = position[1];
            p[3] = position[2];
            p[4] = position[3];
            if (f0[0] != -1.0f) {
                f0[1] = 200.0f + p[1];
                f0[2] = 100.0f + p[2];
                f0[3] = p[3];
                f0[4] = p[4];
            }

            if (f1[0] != -1.0f) {
                f1[1] = p[1] - 200.0f;
                f1[2] = 100.0f + p[2];
                f1[3] = p[3];
                f1[4] = p[4];
            }

            if (f2[0] != -1.0f) {
                f2[1] = p[1];
                f2[2] = 300.0f + p[2];
                f2[3] = p[3];
                f2[4] = p[4];
                return;
            }
        }
        break;
    case 2:
        p[1] = position[0];
        p[2] = position[1];
        p[3] = position[2];
        rot[2] = p[4] = position[3];
        if (f0[0] != -1.0f) {
            temp[0] = 300.0f;
            temp[1] = -150.0f;
            temp[2] = 0.0f;
            sceVu0UnitMatrix(m);
            sceVu0RotMatrix(m, m, rot);
            sceVu0ApplyMatrix(pos, m, temp);
            pos[0] += p[1];
            pos[1] += p[2];
            pos[2] += p[3];
            f0[1] = pos[0];
            f0[2] = pos[1];
            f0[3] = pos[2];
            f0[4] = p[4];
        }

        if (f1[0] != -1.0f) {
            temp[0] = -300.0f;
            temp[1] = -150.0f;
            temp[2] = 0.0f;
            sceVu0UnitMatrix(m);
            sceVu0RotMatrix(m, m, rot);
            sceVu0ApplyMatrix(pos, m, temp);
            pos[0] += p[1];
            pos[1] += p[2];
            pos[2] += p[3];
            f1[1] = pos[0];
            f1[2] = pos[1];
            f1[3] = pos[2];
            f1[4] = p[4];
        }

        if (f2[0] != -1.0f) {
            temp[0] = 0.0f;
            temp[1] = -300.0f;
            temp[2] = 0.0f;
            sceVu0UnitMatrix(m);
            sceVu0RotMatrix(m, m, rot);
            sceVu0ApplyMatrix(pos, m, temp);
            pos[0] += p[1];
            pos[1] += p[2];
            pos[2] += p[3];
            f2[1] = pos[0];
            f2[2] = pos[1];
            f2[3] = pos[2];
            f2[4] = p[4];
        }
        break;
    }
}

void WORLD_MAN::SetStartPos(float* pos)
{
    switch (flag) {
    case 1:
        if (game->field != 0) {
            if (eventAreaFlag == 1) {
                sceVu0CopyVector(eventStartPos, pos);
            }
            else {
                sceVu0CopyVector(fieldStartPos, pos);
            }
        }
        else {
            sceVu0CopyVector(fieldStartPos, pos);
        }
        break;
    }
}

void WORLD_MAN::EntryGimmick()
{
    switch (flag) {
    case 1:
        if (game->GetField() == 0) {
            if (entryFlag[0] == 0) {
                world->SetFood();
                world->SetMagicCircle();
                world->SetSpecialObj();
            }
        }
        else {
            if (eventAreaFlag == 0) {
                if (entryFlag[0] == 0) {
                    world->SetFood();
                    world->SetMagicCircle();
                    world->SetSpecialObj();
                }
            }
        }

        break;

    case 2:
        if (entryFlag[game->GetDungeon() + 1] == 0) {
            dungeon[game->GetDungeon()]->SetItemBox();

            if (volumeNum != 2 || game->GetField() != 27) {
                dungeon[game->GetDungeon()]->SetMagicCircle();
            }
            dungeon[game->GetDungeon()]->SetIDOL();
            entryFlag[game->GetDungeon() + 1] = 1;
        }

        dungeon[game->GetDungeon()]->EntryBreakObject();
        break;
    }
}

void WORLD_MAN::SetActiveLayer(int layer)
{
    switch (layer) {
    case 0:
        ccLayer::active = &sysLayer;
        break;
    case 1:
        ccLayer::active = objLayer;
        break;
    case 2:
        ccLayer::active = obj2Layer;
        break;
    case 4:
        ccLayer::active = floorLayer;
        break;
    case 3:
        ccLayer::active = effLayer;
        break;
    case 6:
        ccLayer::active = refLayer;
        break;
    case 7:
        ccLayer::active = cloudLayer;
        break;
    case 5:
        ccLayer::active = charLayer;
        break;
    }
    return;
}

int WORLD_MAN::GetTownType()
{
    return game->town;
}

int WORLD_MAN::GetDungeonType()
{
    return dungeonType[game->dungeon];
}

int WORLD_MAN::CheckEventArea()
{
    return eventAreaFlag;
}

int WORLD_MAN::GetEventAreaNumber()
{
    return eventAreaNumber;
}

void WORLD_MAN::SetLightDirection(ccDistantLight* light)
{
    mainLight = light;
    light->GetDirc(lightDirc);
}

// Mutation
void WORLD_MAN::SetLightDirection(float* light)
{
    sceVu0CopyVector(lightDirc, light);
}

void WORLD_MAN::SleepDistantLight()
{
    mainLight->SetIntensity(0.3f);
}

void WORLD_MAN::AwakeDistantLight()
{
    mainLight->SetIntensity(1.0f);
}

// A dungeon map cell spans 300 world units, with its center 150 units from each edge.
void WORLD_MAN::Get2DPos(float* pos3d, float* pos2d)
{
    switch (flag) {
    case 2:
        pos2d[0] = pos3d[0] / 300.0f;
        pos2d[1] = pos3d[1] / 300.0f;
        break;
    }
}

void WORLD_MAN::Get3DPos(float* pos3d, float* pos2d)
{
    switch (flag) {
    case 2:
        pos3d[0] = pos2d[0] * 300.0f + 150.0f;
        pos3d[1] = pos2d[1] * 300.0f + 150.0f;
        pos3d[2] = 0.0f;
        pos3d[3] = 1.0f;
        break;
    }
    return;
}

unsigned char* WORLD_MAN::Get2DMapPtr()
{
    return dungeon[game->dungeon]->smallmap[dungeon[game->dungeon]->level][0];
}

void WORLD_MAN::Get2DMapInfo(int* data)
{
    // The minimap uses the corner and side length of the current room in map cells.
    switch (flag) {
    case 2:
        dungeon[game->dungeon]->GetRoom2DPos(data);
        break;
    }
    return;
}

WORDPARAM* WORLD_MAN::GetWordParamPtr(int, int part, int id)
{
    WORDPARAM* res;
    WORDPARAM* top;
    int i;
    int num;

    switch (part) {
    case 0:
        top = word_a1;
        num = sizeof(word_a1) / sizeof(WORDPARAM);
        break;
    case 1:
        top = word_b1;
        num = sizeof(word_b1) / sizeof(WORDPARAM);
        break;
    case 2:
        top = word_c1;
        num = sizeof(word_c1) / sizeof(WORDPARAM);
        break;
    }
    for (i = 0; i < num; i++) {
        if (id == top[i].ID) {
            res = &top[i];
            return res;
        }
    }

    switch (part) {
    case 0:
        top = word_a2;
        num = sizeof(word_a2) / sizeof(WORDPARAM);
        break;
    case 1:
        top = word_b2;
        num = sizeof(word_b2) / sizeof(WORDPARAM);
        break;
    case 2:
        top = word_c2;
        num = sizeof(word_c2) / sizeof(WORDPARAM);
        break;
    }
    for (i = 0; i < num; i++) {
        if (id == top[i].ID) {
            res = &top[i];
            return res;
        }
    }

    switch (part) {
    case 0:
        top = word_a3;
        num = sizeof(word_a3) / sizeof(WORDPARAM);
        break;
    case 1:
        top = word_b3;
        num = sizeof(word_b3) / sizeof(WORDPARAM);
        break;
    case 2:
        top = word_c3;
        num = sizeof(word_c3) / sizeof(WORDPARAM);
        break;
    }
    for (i = 0; i < num; i++) {
        if (id == top[i].ID) {
            res = &top[i];
            return res;
        }
    }

    switch (part) {
    case 0:
        top = word_a4;
        num = sizeof(word_a4) / sizeof(WORDPARAM);
        break;
    case 1:
        top = word_b4;
        num = sizeof(word_b4) / sizeof(WORDPARAM);
        break;
    case 2:
        top = word_c4;
        num = sizeof(word_c4) / sizeof(WORDPARAM);
        break;
    }
    for (i = 0; i < num; i++) {
        if (id == top[i].ID) {
            res = &top[i];
            return res;
        }
    }

    return 0;
}

WORDPARAM* WORLD_MAN::GetWordParamPtr(int id)
{
    WORDPARAM* res;
    WORDPARAM* top;
    int i;
    int num;

    top = word_a1;
    num = sizeof(word_a1) / sizeof(WORDPARAM);
    for (i = 0; i < num; i++) {
        if (id == top[i].ID) {
            res = &top[i];
            return res;
        }
    }
    top = word_b1;
    num = sizeof(word_b1) / sizeof(WORDPARAM);
    for (i = 0; i < num; i++) {
        if (id == top[i].ID) {
            res = &top[i];
            return res;
        }
    }
    top = word_c1;
    num = sizeof(word_c1) / sizeof(WORDPARAM);
    for (i = 0; i < num; i++) {
        if (id == top[i].ID) {
            res = &top[i];
            return res;
        }
    }

    top = word_a2;
    num = sizeof(word_a2) / sizeof(WORDPARAM);
    for (i = 0; i < num; i++) {
        if (id == top[i].ID) {
            res = &top[i];
            return res;
        }
    }
    top = word_b2;
    num = sizeof(word_b2) / sizeof(WORDPARAM);
    for (i = 0; i < num; i++) {
        if (id == top[i].ID) {
            res = &top[i];
            return res;
        }
    }
    top = word_c2;
    num = sizeof(word_c2) / sizeof(WORDPARAM);
    for (i = 0; i < num; i++) {
        if (id == top[i].ID) {
            res = &top[i];
            return res;
        }
    }

    top = word_a3;
    num = sizeof(word_a3) / sizeof(WORDPARAM);
    for (i = 0; i < num; i++) {
        if (id == top[i].ID) {
            res = &top[i];
            return res;
        }
    }
    top = word_b3;
    num = sizeof(word_b3) / sizeof(WORDPARAM);
    for (i = 0; i < num; i++) {
        if (id == top[i].ID) {
            res = &top[i];
            return res;
        }
    }
    top = word_c3;
    num = sizeof(word_c3) / sizeof(WORDPARAM);
    for (i = 0; i < num; i++) {
        if (id == top[i].ID) {
            res = &top[i];
            return res;
        }
    }

    top = word_a4;
    num = sizeof(word_a4) / sizeof(WORDPARAM);
    for (i = 0; i < num; i++) {
        if (id == top[i].ID) {
            res = &top[i];
            return res;
        }
    }
    top = word_b4;
    num = sizeof(word_b4) / sizeof(WORDPARAM);
    for (i = 0; i < num; i++) {
        if (id == top[i].ID) {
            res = &top[i];
            return res;
        }
    }
    top = word_c4;
    num = sizeof(word_c4) / sizeof(WORDPARAM);
    for (i = 0; i < num; i++) {
        if (id == top[i].ID) {
            res = &top[i];
            return res;
        }
    }

    return 0;
}

WORDPARAM* WORLD_MAN::GetWordParamFromEvCode(int evcode, int part)
{
    WORDPARAM* res;
    WORDPARAM* top;
    int i;
    int num;
    EVENTAREA_INFO* info;
    info = FindEventAreaInfo(evcode);

    switch (part) {
    case 0:
        top = word_a1;
        num = sizeof(word_a1) / sizeof(WORDPARAM);
        for (i = 0; i < num; i++) {
            if (strcmp(top[i].word, info->wordA) == 0) {
                res = &top[i];
                return res;
            }
        }
        break;
    case 1:
        top = word_b1;
        num = sizeof(word_b1) / sizeof(WORDPARAM);
        for (i = 0; i < num; i++) {
            if (strcmp(top[i].word, info->wordB) == 0) {
                res = &top[i];
                return res;
            }
        }
        break;
    case 2:
        top = word_c1;
        num = sizeof(word_c1) / sizeof(WORDPARAM);
        for (i = 0; i < num; i++) {
            if (strcmp(top[i].word, info->wordC) == 0) {
                res = &top[i];
                return res;
            }
        }
        break;
    }

    switch (part) {
    case 0:
        top = word_a2;
        num = sizeof(word_a2) / sizeof(WORDPARAM);
        for (i = 0; i < num; i++) {
            if (strcmp(top[i].word, info->wordA) == 0) {
                res = &top[i];
                return res;
            }
        }
        break;
    case 1:
        top = word_b2;
        num = sizeof(word_b2) / sizeof(WORDPARAM);
        for (i = 0; i < num; i++) {
            if (strcmp(top[i].word, info->wordB) == 0) {
                res = &top[i];
                return res;
            }
        }
        break;
    case 2:
        top = word_c2;
        num = sizeof(word_c2) / sizeof(WORDPARAM);
        for (i = 0; i < num; i++) {
            if (strcmp(top[i].word, info->wordC) == 0) {
                res = &top[i];
                return res;
            }
        }
        break;
    }

    switch (part) {
    case 0:
        top = word_a3;
        num = sizeof(word_a3) / sizeof(WORDPARAM);
        for (i = 0; i < num; i++) {
            if (strcmp(top[i].word, info->wordA) == 0) {
                res = &top[i];
                return res;
            }
        }
        break;
    case 1:
        top = word_b3;
        num = sizeof(word_b3) / sizeof(WORDPARAM);
        for (i = 0; i < num; i++) {
            if (strcmp(top[i].word, info->wordB) == 0) {
                res = &top[i];
                return res;
            }
        }
        break;
    case 2:
        top = word_c3;
        num = sizeof(word_c3) / sizeof(WORDPARAM);
        for (i = 0; i < num; i++) {
            if (strcmp(top[i].word, info->wordC) == 0) {
                res = &top[i];
                return res;
            }
        }
        break;
    }

    switch (part) {
    case 0:
        top = word_a4;
        num = sizeof(word_a4) / sizeof(WORDPARAM);
        for (i = 0; i < num; i++) {
            if (strcmp(top[i].word, info->wordA) == 0) {
                return &top[i];
            }
        }
        break;
    case 1:
        top = word_b4;
        num = sizeof(word_b4) / sizeof(WORDPARAM);
        for (i = 0; i < num; i++) {
            if (strcmp(top[i].word, info->wordB) == 0) {
                return &top[i];
            }
        }
        break;
    case 2:
        top = word_c4;
        num = sizeof(word_c4) / sizeof(WORDPARAM);
        for (i = 0; i < num; i++) {
            if (strcmp(top[i].word, info->wordC) == 0) {
                return &top[i];
            }
        }
        break;
    }

    return 0;
}

int WORLD_MAN::GetWordParamPart(int id)
{
    WORDPARAM* res; // Unused
    WORDPARAM* top;
    int i;
    int num;

    top = word_a1;
    num = sizeof(word_a1) / sizeof(WORDPARAM);
    for (i = 0; i < num; i++) {
        if (id == top[i].ID) {
            res = &top[i];
            return 0;
        }
    }
    top = word_b1;
    num = sizeof(word_b1) / sizeof(WORDPARAM);
    for (i = 0; i < num; i++) {
        if (id == top[i].ID) {
            res = &top[i];
            return 1;
        }
    }
    top = word_c1;
    num = sizeof(word_c1) / sizeof(WORDPARAM);
    for (i = 0; i < num; i++) {
        if (id == top[i].ID) {
            res = &top[i];
            return 2;
        }
    }

    top = word_a2;
    num = sizeof(word_a2) / sizeof(WORDPARAM);
    for (i = 0; i < num; i++) {
        if (id == top[i].ID) {
            res = &top[i];
            return 0;
        }
    }
    top = word_b2;
    num = sizeof(word_b2) / sizeof(WORDPARAM);
    for (i = 0; i < num; i++) {
        if (id == top[i].ID) {
            res = &top[i];
            return 1;
        }
    }
    top = word_c2;
    num = sizeof(word_c2) / sizeof(WORDPARAM);
    for (i = 0; i < num; i++) {
        if (id == top[i].ID) {
            res = &top[i];
            return 2;
        }
    }

    top = word_a3;
    num = sizeof(word_a3) / sizeof(WORDPARAM);
    for (i = 0; i < num; i++) {
        if (id == top[i].ID) {
            res = &top[i];
            return 0;
        }
    }
    top = word_b3;
    num = sizeof(word_b3) / sizeof(WORDPARAM);
    for (i = 0; i < num; i++) {
        if (id == top[i].ID) {
            res = &top[i];
            return 1;
        }
    }
    top = word_c3;
    num = sizeof(word_c3) / sizeof(WORDPARAM);
    for (i = 0; i < num; i++) {
        if (id == top[i].ID) {
            res = &top[i];
            return 2;
        }
    }

    top = word_a4;
    num = sizeof(word_a4) / sizeof(WORDPARAM);
    for (i = 0; i < num; i++) {
        if (id == top[i].ID) {
            res = &top[i];
            return 0;
        }
    }
    top = word_b4;
    num = sizeof(word_b4) / sizeof(WORDPARAM);
    for (i = 0; i < num; i++) {
        if (id == top[i].ID) {
            res = &top[i];
            return 1;
        }
    }
    top = word_c4;
    num = sizeof(word_c4) / sizeof(WORDPARAM);
    for (i = 0; i < num; i++) {
        if (id == top[i].ID) {
            res = &top[i];
            return 2;
        }
    }

    return -1;
}

int WORLD_MAN::GetWordParamID(char* str)
{
    WORDPARAM* res;
    WORDPARAM* top;
    int i;
    int num;
    top = word_a1;
    num = sizeof(word_a1) / sizeof(WORDPARAM);
    for (i = 0; i < num; i++) {
        res = &top[i];
        if (strcmp(res->word, str) == 0) {
            return top[i].ID;
        }
    }
    top = word_b1;
    num = sizeof(word_b1) / sizeof(WORDPARAM);
    for (i = 0; i < num; i++) {
        res = &top[i];
        if (strcmp(res->word, str) == 0) {
            return top[i].ID;
        }
    }
    top = word_c1;
    num = sizeof(word_c1) / sizeof(WORDPARAM);
    for (i = 0; i < num; i++) {
        res = &top[i];
        if (strcmp(res->word, str) == 0) {
            return top[i].ID;
        }
    }

    top = word_a2;
    num = sizeof(word_a2) / sizeof(WORDPARAM);
    for (i = 0; i < num; i++) {
        res = &top[i];
        if (strcmp(res->word, str) == 0) {
            return top[i].ID;
        }
    }
    top = word_b2;
    num = sizeof(word_b2) / sizeof(WORDPARAM);
    for (i = 0; i < num; i++) {
        res = &top[i];
        if (strcmp(res->word, str) == 0) {
            return top[i].ID;
        }
    }
    top = word_c2;
    num = sizeof(word_c2) / sizeof(WORDPARAM);
    for (i = 0; i < num; i++) {
        res = &top[i];
        if (strcmp(res->word, str) == 0) {
            return top[i].ID;
        }
    }

    top = word_a3;
    num = sizeof(word_a3) / sizeof(WORDPARAM);
    for (i = 0; i < num; i++) {
        res = &top[i];
        if (strcmp(res->word, str) == 0) {
            return top[i].ID;
        }
    }
    top = word_b3;
    num = sizeof(word_b3) / sizeof(WORDPARAM);
    for (i = 0; i < num; i++) {
        res = &top[i];
        if (strcmp(res->word, str) == 0) {
            return top[i].ID;
        }
    }
    top = word_c3;
    num = sizeof(word_c3) / sizeof(WORDPARAM);
    for (i = 0; i < num; i++) {
        res = &top[i];
        if (strcmp(res->word, str) == 0) {
            return top[i].ID;
        }
    }

    top = word_a4;
    num = sizeof(word_a4) / sizeof(WORDPARAM);
    for (i = 0; i < num; i++) {
        res = &top[i];
        if (strcmp(res->word, str) == 0) {
            return top[i].ID;
        }
    }
    top = word_b4;
    num = sizeof(word_b4) / sizeof(WORDPARAM);
    for (i = 0; i < num; i++) {
        res = &top[i];
        if (strcmp(res->word, str) == 0) {
            return top[i].ID;
        }
    }
    top = word_c4;
    num = sizeof(word_c4) / sizeof(WORDPARAM);
    for (i = 0; i < num; i++) {
        res = &top[i];
        if (strcmp(res->word, str) == 0) {
            return top[i].ID;
        }
    }

    return -1;
}
int WORLD_MAN::GetFieldAttrb()
{
    switch (wordparam->fieldType) {
    case 0:
    case 1:
    case 2:
    case 3:
        return 2;
    case 4:
        if (wordparam->weather > 5) {
            return 4;
        }
        else {
            return 3;
        }
    case 5:
    case 6:
        return 1;
    case 7:
        return 0;
    case 8:
        if (wordparam->weather > 5) {
            return 4;
        }
        else {
            return 5;
        }
    case 9:
        if (wordparam->weather < 4) {
            return 3;
        }
        return wordparam->weather < 6 ? 1 : 4;

    case 10:
        if (wordparam->weather < 4) {
            return 3;
        }
        return wordparam->weather < 6 ? 5 : 4;
    default:

        return 2;
    }
}

int WORLD_MAN::GetFood()
{
    switch (flag) {
    case 1:
        switch (fieldtype) {
        case 0:
            return 0x17;

        case 1:
            return 0x18;

        case 2:
            return 0x19;

        case 3:
            return 0x1A;

        case 5:
            return 0x1B;

        case 6:
            return 0x1C;

        case 7:
            return 0x1D;

        case 8:
            return 0x1E;

        case 9:
            return 0x1F;

        case 10:
            return 0x20;

        case 4:
            return 0x21;
        }
        break;

    case 2:
        switch (GetDungeonType()) {
        case 0:
        case 4:
            return 0x22;

        case 1:
        case 5:
            return 0x23;

        case 2:
        case 6:
            return 0x24;

        case 3:
        case 7:
            return 0x25;

        case 8:
        case 9:
            return 0x21;
        }
        break;
    }

    return 0x17;
}

void WORLD_MAN::SetTransMode(int m)
{
    transMode = m;
}

int WORLD_MAN::GetTransMode()
{
    return transMode;
}

void WORLD_MAN::SetTransCenter(float* p)
{
    sceVu0CopyVector(transCenter, p);
}

void WORLD_MAN::GetTransCenter(float* p)
{
    sceVu0CopyVector(p, transCenter);
}

void WORLD_MAN::SetTransDiff(float* p)
{
    sceVu0CopyVector(transDiff, p);
}

void WORLD_MAN::SetMapAlpha(float a)
{
    mapAlpha = a;
}

float WORLD_MAN::GetMapAlpha()
{
    return mapAlpha;
}

void WORLD_MAN::SetABC()
{
    EVENTAREA_INFO* code;

#ifdef VERSION_JP
    if (eventAreaNumber > 12) {
#else
    if (eventAreaNumber > 12 && eventAreaNumber != 126) {
#endif
        code = ccGetEventAreaInfo(eventAreaNumber);
        if (code) {
            A = GetWordParamID(code->wordA);
            B = GetWordParamID(code->wordB);
            C = GetWordParamID(code->wordC);
            SimGenerateCode(A, B, C);
        }
    }
}

void WORLD_MAN::SetEventData()
{
    EDITDUNGEON* now;
    ROOMDATA* roomdata;
    sceVu0FVECTOR dmy;
    float dirc;
    int i;

    now = GetEditDungeonPtr(eventAreaNumber);

    if (now) {
        if (game->GetArea() == 2 && now) {
            roomdata = now->roomname;
            for (i = 0; i < now->roomnum; i++) {
                if (roomdata[i].eventFlag) {
                    eventMng->SetEventPoint(roomdata[i].floor, roomdata[i].index, roomdata[i].eventFlag);
                }
            }

            for (i = 0; i < now->gimnum; i++) {
                switch (now->gimname[i].type) {
                case 2:
                    dmy[0] = now->gimname[i].x;
                    dmy[1] = now->gimname[i].y;
                    dmy[2] = 0.0f;
                    switch (now->gimname[i].direc) {
                    case 0:
                        dirc = 0.0f;
                        break;
                    case 1:
                        dirc = 3.14159265358979323846f;
                        break;
                    case 2:
                        dirc = 1.57079632679489661923f;
                        break;
                    case 3:
                        dirc = -1.57079632679489661923f;
                        break;
                    }
                    eventMng->SetEventPos(now->gimname[i].floor, now->gimname[i].index, now->gimname[i].kind, dirc, dmy);
                    break;
                case 3:
                    if (now->gimname[i].kind >= 7 && now->gimname[i].kind < 27) {
                        dmy[0] = now->gimname[i].x;
                        dmy[1] = now->gimname[i].y;
                        dmy[2] = 0.0f;
                        sceVu0CopyVector(warpPoint[now->gimname[i].kind - 7].pos, dmy);
                        warpPoint[now->gimname[i].kind - 7].block = now->gimname[i].index;
                    }
                    break;
                }
            }
        }
    }
}

int WORLD_MAN::ShowMap()
{
    EVENTAREA_INFO* info;

    switch (flag) {
    case 1:
        if (eventAreaNumber) {
            info = FindEventAreaInfo(eventAreaNumber);
            if (info->model == 1) {
                return 1;
            }
        }
        world->ShowMap();
        return 1;
    case 2:

        return dungeon[game->GetDungeon()]->ShowMap();
    default:
        return 1;
    }
}

void WORLD_MAN::ChangeMapMode()
{
    switch (flag) {
    case 0:
        townMapMode++;
        if (townMapMode == 2) {
            townMapMode = 0;
        }
        break;
    case 1:
        fieldMapMode++;
        if (fieldMapMode == 3) {
            fieldMapMode = 0;
        }
        break;
    case 2:
        dungeonMapMode++;
        if (dungeonMapMode == 2) {
            dungeonMapMode = 0;
        }
        break;
    }
}

void WORLD_MAN::SetPrevRoom(float* pos)
{
    prevBlock = game->block;
    prevFloor = game->floor;
    sceVu0CopyVector(prevPos, pos);
}

void WORLD_MAN::GoPrevRoom()
{
    prevFlag = 1;
    eventAreaNumber = ccCheckEventAreaNum(A, B, C);

    sceVu0CopyVector(position, prevPos);

    game->ChangeScene(2, game->GetTown(), game->GetField(), game->GetDungeon(), prevFloor, prevBlock);
}

void WORLD_MAN::SetDungeonMarkerPoint(float* in0, float* in1)
{
    sceVu0CopyVector(inPoint[0], in0);
    sceVu0CopyVector(inPoint[1], in1);
}

void WORLD_MAN::GetDungeonMarkerPoint(float* in0, float* in1)
{
    sceVu0CopyVector(in0, inPoint[0]);
    sceVu0CopyVector(in1, inPoint[1]);
}

void WORLD_MAN::SetLastStage()
{
    switch (flag) {
    case 1:
        if (eventAreaNumber <= 8) {
            ((EVENTAREAB0*)eventmap)->NextStage();
        }
        break;
    }
}

static int eventAreaInfoNum = sizeof(eventAreaInfo) / sizeof(EVENTAREA_INFO);

EVENTAREA_INFO* ccGetEventAreaInfo(int num)
{
    EVENTAREA_INFO* ret;
    int i;

    ret = 0;
    if (num == 71 && (saveData->eventFlag[217] & 0x4000000000000000L)) {
        return &eventAreaInfo2;
    }
    if (num == 47 && volumeNum >= 3) {
        return &eventAreaInfo3;
    }
    for (i = 0; i < eventAreaInfoNum; i++) {
        if (num == eventAreaInfo[i].code) {
            ret = &eventAreaInfo[i];
            break;
        }
    }
    return ret;
}

int ccCheckEventAreaNum(int A, int B, int C)
{
    WORDPARAM* wA;
    WORDPARAM* wB;
    WORDPARAM* wC;
    int ret;
    int i;
    wA = worldman->GetWordParamPtr(A);
    wB = worldman->GetWordParamPtr(B);
    wC = worldman->GetWordParamPtr(C);

    for (i = 0; i < eventAreaInfoNum; i++) {
        if (eventAreaInfo[i].wordA) {
            if (eventAreaInfo[i].server == game->GetServer() && strcmp(eventAreaInfo[i].wordA, wA->word) == 0 && strcmp(eventAreaInfo[i].wordB, wB->word) == 0
                && strcmp(eventAreaInfo[i].wordC, wC->word) == 0) {
                ret = eventAreaInfo[i].code;
                return ret;
            }
        }
    }
    return 0;
}

void ccThFieldDispDelete(void*)
{
    worldman->Quit();
}

void ccThFieldDisp(void* data)
{
    ccTscb* tsm;
    tsm = (ccTscb*)data;
    tsm->name = "WORLD";

    SetDeleteFunc(tsm, ccThFieldDispDelete, 0);

    tsm->Breath(1);
    while (1) {
        tsm->Breath(1);
        worldman->Draw();
    }
}

void fieldSel()
{
}

void dungeonSel()
{
}
