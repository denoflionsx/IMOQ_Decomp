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
extern EVENTAREACCS eventAreaCCS[20];
extern FIELD_INFO FIELDINFO[11], FIELDINFO2[11];

// 0xFF keeps the rolled value; dungeonSize uses 0
WORDPARAM word_a1[] = {
    { "\x96\x47\x82\xA6\x97\xA7\x82\xC2", 0, 900, 0xFF, 0, 0xFF, 0xFF, 1, 1, 0xFF, 0xFF, 0xFF }, // Bursting
    { "\x89\x42\x82\xB3\x82\xEA\x82\xB5", 1, 900, 0xFF, 0, 0xFF, 0xFF, 0, 1, 0xFF, 0xFF, 0xFF }, // Hidden
    { "\xE4\xA9\x94\x99\x82\xBD\x82\xE9", 2, 900, 0xFF, 0, 0xFF, 0xFF, 1, 2, 0xFF, 0xFF, 0xFF }, // Expansive
    { "\x89\xCA\x82\xC4\x82\xC8\x82\xAB", 3, 900, 0xFF, 0, 0xFF, 0xFF, 2, 2, 0xFF, 0xFF, 0xFF }, // Boundless
    { "\x95\xC2\x82\xB4\x82\xB3\x82\xEA\x82\xB5", 4, 900, 0xFF, 0, 0xFF, 0xFF, 1, 3, 0xFF, 0xFF, 0xFF }, // Closed
    { "\x90\xC3\x89\xB8\x82\xC8\x82\xE9", 5, 900, 0xFF, 0, 0xFF, 0xFF, 0, 3, 0xFF, 0xFF, 0xFF }, // Quiet
    { "\x96\x4C\x8F\xF5\x82\xC8\x82\xE9", 6, 900, 0xFF, 0, 0xFF, 0xFF, 2, 3, 0xFF, 0xFF, 0xFF }, // Plenteous
    { "\x8A\xA2\x89\xF0\x82\xB9\x82\xE9", 7, 900, 0xFF, 0, 0xFF, 0xFF, 1, 4, 0xFF, 0xFF, 0xFF }, // Collapsed
    { "\x8E\xF4\x82\xED\x82\xEA\x82\xB5", 8, 900, 0xFF, 0, 0xFF, 0xFF, 0, 4, 0xFF, 0xFF, 0xFF }, // Cursed
    { "\x96\x84\x82\xE0\x82\xEA\x82\xB5", 9, 900, 0xFF, 0, 0xFF, 0xFF, 2, 4, 0xFF, 0xFF, 0xFF }, // Buried
    { "\x8C\xC7\x97\xA7\x82\xB9\x82\xE9", 10, 900, 0xFF, 0, 0xFF, 0xFF, 0, 5, 0xFF, 0xFF, 0xFF }, // Lonely
    { "\x91\xE5\x82\xA2\x82\xC8\x82\xE9", 11, 900, 0xFF, 0, 0xFF, 0xFF, 1, 5, 0xFF, 0xFF, 0xFF }, // Great
    { "\x91\x49\x82\xCE\x82\xEA\x82\xB5", 12, 900, 0xFF, 0, 0xFF, 0xFF, 2, 5, 0xFF, 0xFF, 0xFF }, // Chosen
    { "\x98\x49\x8C\xA9\x82\xB9\x82\xE9", 116, 300, 0xFF, 0, 0, 2, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Discovered
    { "\x90\x53\x82\xC8\x82\xAB", 117, 300, 0xFF, 0, 1, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Indiscreet
    { "\x95\x40\x8B\xC8\x82\xAA\x82\xE9", 118, 300, 0xFF, 0, 2, 1, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Putrid
    { "\x8A\xF5\x82\xDC\x82\xED\x82\xB5\x82\xAB", 119, 300, 0xFF, 0, 3, 2, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Hideous
    { "\x8F\x5F\x82\xE7\x82\xA9\x82\xAB", 120, 300, 0xFF, 0, 4, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Soft
    { "\x94\xFC\x82\xB5\x82\xAB", 121, 300, 0xFF, 0, 5, 1, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Beautiful
    { "\x8C\x83\x93\x7B\x82\xB7\x82\xE9", 122, 300, 0xFF, 0, 6, 2, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Raging
    { "\x82\xB4\x82\xED\x82\xDF\x82\xAD", 123, 300, 0xFF, 0, 7, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Noisy
    { "\x8C\xA2\x97\x78\x82\xE9", 124, 300, 0xFF, 0, 4, 1, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Dog Dancing
    { "\x8B\x91\x90\xE2\x82\xB7\x82\xE9", 125, 300, 0xFF, 0, 5, 2, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Rejecting
    { "\x8C\xDF\x90\x87\x82\xB7\x82\xE9", 126, 300, 0xFF, 0, 0, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Sleepy
    { "\x92\xBE\x82\xDD\x82\xE4\x82\xAD", 127, 300, 0xFF, 0, 1, 1, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Sinking
    { "\x97\x7E\x90\x5B\x82\xAB", 128, 300, 0xFF, 0, 2, 2, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Greedy
    { "\x94\x59\x82\xDC\x82\xB5\x82\xAB", 129, 300, 0xFF, 0, 3, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Voluptuous
    { "\x91\x61\x82\xDC\x82\xB5\x82\xAB", 130, 300, 0xFF, 0, 4, 1, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Detestable
    { "\x8E\x9E\x82\xAB\x82\xB4\x82\xDE", 131, 999, 0xFF, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Chronicling
};

WORDPARAM word_b1[] = {
    { "\x89\xDF\x89\x7A\x82\xB5\x82\xCC", 13, 850, 0xFF, 0, 0xFF, 0xFF, 0xFF, 0xFF, -10, -10, 0xFF }, // Passed Over
    { "\x8B\xD6\x92\x66\x82\xCC", 14, 850, 0xFF, 0, 0xFF, 0xFF, 0xFF, 0xFF, -8, -8, 0xFF }, // Forbidden
    { "\x91\x9B\x97\xEC\x82\xCC", 15, 850, 0xFF, 0, 0xFF, 0xFF, 0xFF, 0xFF, -6, -6, 0xFF }, // Haunted
    { "\x91\xE5\x8D\xDF\x82\xCC", 16, 850, 0xFF, 0, 0xFF, 0xFF, 0xFF, 0xFF, -4, -4, 0xFF }, // Corrupted
    { "\x96\x59\x8B\x70\x82\xCC", 17, 850, 0xFF, 0, 0xFF, 0xFF, 0xFF, 0xFF, -2, -2, 0xFF }, // Oblivious
    { "\x8B\x76\x89\x93\x82\xCC", 18, 850, 0xFF, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Eternal
    { "\x94\xF7\x8F\xCE\x82\xCC", 19, 850, 0xFF, 0, 0xFF, 0xFF, 0xFF, 0xFF, 2, 2, 0xFF }, // Smiling
    { "\x99\x8B\x93\xDF\x82\xCC", 20, 850, 0xFF, 0, 0xFF, 0xFF, 0xFF, 0xFF, 4, 4, 0xFF }, // Momentary
    { "\x8E\xB8\x88\xD3\x82\xCC", 21, 850, 0xFF, 0, 0xFF, 0xFF, 0xFF, 0xFF, 6, 6, 0xFF }, // Despaired
    { "\x88\xD9\x8B\xB3\x82\xCC", 22, 850, 0xFF, 0, 0xFF, 0xFF, 0xFF, 0xFF, 7, 7, 0xFF }, // Pagan
    { "\x92\xBE\x96\xD9\x82\xCC", 23, 850, 0xFF, 0, 0xFF, 0xFF, 0xFF, 0xFF, 8, 8, 0xFF }, // Silent
    { "\x8D\xC5\x89\xCA\x82\xC4\x82\xCC", 24, 850, 0xFF, 0, 0xFF, 0xFF, 0xFF, 0xFF, 9, 9, 0xFF }, // Distant
    { "\x90\xE2\x96\x5D\x82\xCC", 25, 850, 0xFF, 0, 0xFF, 0xFF, 0xFF, 0xFF, 10, 10, 0xFF }, // Hopeless
    { "\x8C\xB4\x8F\x89\x82\xCC", 132, 250, 0, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 1 }, // Primitive
    { "\x89\xDF\x90\x48\x82\xCC", 133, 250, 1, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 2 }, // Gluttonous
    { "\x95\xA6\x8C\x8C\x82\xCC", 134, 250, 2, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0 }, // Hot-blooded
    { "\x94\x6A\x89\xF3\x8E\xD2\x82\xCC", 135, 250, 3, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 1 }, // Destroyer's
    { "\x8C\xC7\x8D\x82\x82\xCC", 136, 250, 4, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 2 }, // Solitary
    { "\x92\x4E\x82\xAA\x82\xBD\x82\xDF\x82\xCC", 137, 250, 5, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0 }, // Someone's
    { "\x94\xDE\x8F\x97\x82\xCC", 138, 250, 6, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 1 }, // Her
    { "\x9D\x7C\x82\xCC", 139, 250, 7, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 2 }, // Law's
    { "\x96\x82\x8F\x9C\x82\xAF\x82\xCC", 140, 250, 8, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0 }, // Talisman
    { "\x9E\xF2\x90\x46\x82\xCC", 141, 250, 9, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 1 }, // Orange
    { "\x91\x9F\x8A\xED\x94\x84\x82\xE8\x82\xCC", 142, 250, 10, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 2 }, // Organ Market
    { "\x8B\xEA\x96\xE3\x82\xCC", 143, 250, 0, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0 }, // Agonizing
    { "\x92\x6E\x94\x4D\x82\xCC", 144, 250, 1, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 1 }, // Geothermal
    { "\x8B\xE0\x90\x46\x82\xCC", 145, 250, 2, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 2 }, // Golden
    { "\x8F\xEE\x94\x4D\x82\xCC", 296, 250, 3, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0 }, // Passionate
};

WORDPARAM word_c1[] = {
    { "\x95\xC9\x96\xEC", 26, 800, 10, 0, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Aqua Field
    { "\x90\xB9\x88\xE6", 27, 800, 5, 0, 3, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Holy Ground
    { "\x8D\xB9\x8A\x43", 28, 800, 3, 0, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Sea of Sand
    { "\x97\xDD\x95\xC7", 29, 800, 7, 0, 3, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Fort Walls
    { "\x91\x6F\x8B\x75", 30, 800, 10, 0, 6, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Twin Hills
    { "\x94\x92\x96\x82", 31, 800, 6, 0, 2, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // White Devil
    { "\x8B\xDB\x8E\x85", 32, 800, 9, 0, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Hypha
    { "\x97\x86\x90\xF9", 33, 800, 7, 0, 4, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Spiral
    { "\x8A\x79\x89\x80", 34, 800, 8, 0, 3, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Paradise
    { "\x94\x4D\x8D\xBB", 35, 800, 2, 0, 1, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Fiery Sands
    { "\x91\xE5\x8A\x57", 36, 800, 0, 0, 2, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Great Seal
    { "\x97\x80\x93\x79", 37, 800, 8, 0, 4, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Fertile Land
    { "\x8B\x95\x96\xB3", 38, 800, 7, 0, 3, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Nothingness
    { "\x90\xF9\x97\xA5", 146, 200, 0xFF, 6, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Melody
    { "\x8E\x63\x97\xAF\x8E\x76\x94\x4F", 147, 200, 0xFF, 7, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Remnant
    { "\x90\x69\x8C\x52", 148, 200, 0xFF, 8, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // March
    { "\x8B\x90\x90\x6C", 149, 200, 0xFF, 9, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Giant
    { "\x8E\x8E\x8B\xE0\x90\xCE", 150, 200, 0xFF, 10, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Touchstone
    { "\x97\x7A\x8B\x53", 151, 200, 0xFF, 1, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Sunny Demon
    { "\x8E\x67\x82\xA2\x96\x82", 152, 200, 0xFF, 2, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Messenger
    { "\x8D\x81\x82\xE8", 153, 200, 0xFF, 3, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Scent
    { "\x90\x56\x8E\x96\x8E\xC0", 154, 200, 0xFF, 4, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // New Truth
    { "\x96\xE5", 155, 200, 0xFF, 5, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Gate
    { "\x8F\x84\x97\xE7", 156, 200, 0xFF, 6, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Pilgrimage
    { "\x8F\x88\x8C\x59\x8F\xEA", 157, 200, 0xFF, 7, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Scaffold
    { "\x89\x93\x97\x8B", 158, 200, 0xFF, 8, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Far Thunder
    { "\x8E\x4F\x90\x46\x82\xB7\x82\xDD\x82\xEA", 159, 200, 0xFF, 9, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Tri Pansy
    { "\x95\xF3\x8E\xEC", 160, 200, 0xFF, 10, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Treasure Gem
};

WORDPARAM word_a2[] = {
    { "\x8B\xF3\x91\x61\x82\xC8\x82\xE9", 39, 750, 0xFF, 1, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, -10, 0xFF }, // Soaring Sky
    { "\x88\xA3\x90\xD8\x82\xC8\x82\xE9", 40, 750, 0xFF, 3, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, -4, 0xFF }, // Dolorous
    { "\x96\xBC\x82\xE0\x82\xC8\x82\xAB", 41, 750, 0xFF, 4, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, -3, 0xFF }, // Nameless
    { "\x91\x68\x90\xB6\x82\xB7\x82\xE9", 42, 750, 0xFF, 4, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, -2, 0xFF }, // Resurrecting
    { "\x97\x65\x8E\xCD\x82\xC8\x82\xAB", 43, 750, 0xFF, 5, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, -1, 0xFF }, // Merciless
    { "\x96\xC5\x82\xD1\x82\xE4\x82\xAD", 44, 750, 0xFF, 5, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Dying
    { "\x82\xDC\x82\xCE\x82\xE4\x82\xAB", 45, 750, 0xFF, 6, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 2, 0xFF }, // Dazzling
    { "\x89\xD4\x8A\x4A\x82\xAD", 46, 750, 0xFF, 7, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 4, 0xFF }, // Blooming
    { "\x8E\x55\x88\xED\x82\xB7\x82\xE9", 47, 750, 0xFF, 8, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 6, 0xFF }, // Scattering
    { "\x96\xAC\x93\xAE\x82\xB7\x82\xE9", 48, 750, 0xFF, 9, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 8, 0xFF }, // Pulsating
    { "\x82\xC9\x82\xB6\x82\xE8\x8A\xF1\x82\xE9", 161, 300, 0xFF, 6, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Stalking
    { "\x82\xD9\x82\xEB\x8B\xEA\x82\xAB", 162, 300, 0xFF, 7, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Bitter
    { "\x96\x69\x82\xA6\x96\xD2\x82\xE9", 163, 300, 0xFF, 8, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Barking
    { "\x96\xB3\x96\x64\x82\xC8\x82\xE9", 164, 300, 0xFF, 9, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Reckless
    { "\x91\xE5\x8C\xE5\x82\xB9\x82\xE9", 165, 300, 0xFF, 10, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Perceived
    { "\x90\x53\x8D\x4C\x82\xAB", 166, 300, 0xFF, 1, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Generous
    { "\x8F\x5D\x8F\x87\x82\xC8\x82\xE9", 167, 300, 0xFF, 2, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Obedient
    { "\x82\xD9\x82\xC6\x82\xCE\x82\xB5\x82\xE9", 168, 300, 0xFF, 3, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Outpouring
    { "\x88\xDA\x82\xE8\x8B\x43\x82\xC8", 169, 300, 0xFF, 4, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Capricious
    { "\x95\xDF\x90\x48\x82\xB7\x82\xE9", 170, 300, 0xFF, 5, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Predatory
    { "\x82\xA9\x82\xE7\x82\xDD\x82\xC2\x82\xAD", 171, 300, 0xFF, 6, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Entwined
    { "\x90\xE3\x82\xF0\x8F\x6F\x82\xB7", 172, 300, 0xFF, 7, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Abrasive
    { "\x8C\xF5\x82\xC8\x82\xAB", 173, 300, 0xFF, 8, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Lightless
    { "\x8E\x70\x82\xC8\x82\xAB", 174, 300, 0xFF, 9, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Shapeless
    { "\x92\xEA\x92\x6D\x82\xEA\x82\xCA", 175, 300, 0xFF, 10, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Bottomless
};

WORDPARAM word_b2[] = {
    { "\x88\xF6\x89\x8F\x82\xCC", 49, 700, 0xFF, 0, 3, 0xFF, 0xFF, 0xFF, -10, 0xFF, 0xFF }, // Bounded
    { "\x8E\xD7\x8A\xE1\x82\xCC", 50, 700, 0xFF, 0, 2, 0xFF, 0xFF, 0xFF, -8, 0xFF, 0xFF }, // Evil-eyed
    { "\x8A\xF3\x8B\x81\x8E\xD2\x82\xCC", 51, 700, 0xFF, 0, 1, 0xFF, 0xFF, 0xFF, -6, 0xFF, 0xFF }, // Seeker's
    { "\x98\x66\x97\x90\x82\xCC", 52, 700, 0xFF, 0, 3, 0xFF, 0xFF, 0xFF, -4, 0xFF, 0xFF }, // Confused
    { "\x92\x51\x82\xAB\x82\xCC", 53, 700, 0xFF, 0, 0, 0xFF, 0xFF, 0xFF, -2, 0xFF, 0xFF }, // Grieving
    { "\x8B\xB6\x97\x90\x82\xCC", 54, 700, 0xFF, 0, 4, 0xFF, 0xFF, 0xFF, 2, 0xFF, 0xFF }, // Madness
    { "\x8C\xAB\x8E\xD2\x82\xCC", 55, 700, 0xFF, 0, 4, 0xFF, 0xFF, 0xFF, 4, 0xFF, 0xFF }, // Sage's
    { "\x96\xF1\x91\xA9\x82\xCC", 56, 700, 0xFF, 0, 7, 0xFF, 0xFF, 0xFF, 6, 0xFF, 0xFF }, // Promised
    { "\x89\xBB\x90\xCE\x82\xCC", 57, 700, 0xFF, 0, 2, 0xFF, 0xFF, 0xFF, 8, 0xFF, 0xFF }, // Fossil's
    { "\x8D\xC5\x88\xAB\x82\xCC", 58, 700, 0xFF, 0, 3, 0xFF, 0xFF, 0xFF, 10, 0xFF, 0xFF }, // Worst
    { "\x91\xE5\x8F\xCE\x82\xA2\x82\xCC", 176, 250, 0xFF, 0, 0, 2, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Guffawing
    { "\x97\x55\x89\xE9\x93\x94\x82\xCC", 177, 250, 0xFF, 0, 1, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Light Trap
    { "\x8D\xB0\x82\xCC", 178, 250, 0xFF, 0, 2, 1, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Soul
    { "\x8F\xAA\x90\x46\x82\xCC", 179, 250, 0xFF, 0, 3, 2, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Dusk
    { "\x8D\xA2\x98\x66\x82\xCC", 180, 250, 0xFF, 0, 4, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Bemused
    { "\x97\x90\x8E\x8B\x82\xCC", 181, 250, 0xFF, 0, 5, 1, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Astigmatic
    { "\x96\xBD\x8E\xE6\x82\xE8\x82\xCC", 182, 250, 0xFF, 0, 6, 2, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Fatal
    { "\x93\xB0\x81\x58\x8F\x84\x82\xE8\x82\xCC", 183, 250, 0xFF, 0, 7, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Unending
    { "\x90\xB6\x91\xB6\x8E\xD2\x82\xCC", 184, 250, 0xFF, 0, 4, 1, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Survivor's
    { "\x95\x73\x89\xC2\x90\x4E\x82\xCC", 185, 250, 0xFF, 0, 5, 2, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Sacred
    { "\x8B\x4E\x8E\x80\x89\xF1\x90\xB6\x82\xCC", 186, 250, 0xFF, 0, 0, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Miracle
    { "\x94\xDE\x82\xCC", 187, 250, 0xFF, 0, 1, 1, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // His
    { "\x97\x64\x8B\x43\x82\xCC", 188, 250, 0xFF, 0, 2, 2, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Ghostly
    { "\x8B\x74\x8F\x50\x82\xCC", 189, 250, 0xFF, 0, 3, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Vengeful
    { "\x96\xB2\x8C\xB6\x82\xCC", 190, 250, 0xFF, 0, 4, 1, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Fantasy
};

WORDPARAM word_c2[] = {
    { "\x90\x5B\x95\xA3", 297, 650, 0xFF, 0, 0xFF, 0xFF, 0xFF, 1, 0xFF, 0xFF, 0xFF }, // Abyss
    { "\x96\xA2\x96\x53\x90\x6C", 59, 650, 5, 0, 0xFF, 0xFF, 0xFF, 1, 0xFF, 0xFF, 0xFF }, // Widow
    { "\x95\x97\x96\xEC", 60, 650, 10, 0, 0xFF, 0xFF, 0xFF, 2, 0xFF, 0xFF, 0xFF }, // Prairie
    { "\x8D\xD9\x82\xAB", 61, 650, 2, 0, 0xFF, 0xFF, 0xFF, 2, 0xFF, 0xFF, 0xFF }, // Judgment
    { "\x8A\x96", 62, 650, 0, 0, 0xFF, 0xFF, 0xFF, 2, 0xFF, 0xFF, 0xFF }, // Furnace
    { "\x96\x82\x8B\xAB", 63, 650, 4, 0, 0xFF, 0xFF, 0xFF, 3, 0xFF, 0xFF, 0xFF }, // Haunted Land
    { "\x8B\xC9\x96\x6B", 64, 650, 5, 0, 0xFF, 0xFF, 0xFF, 3, 0xFF, 0xFF, 0xFF }, // Arctic
    { "\x8E\x55\x95\xE0\x93\xB9", 65, 650, 10, 0, 0xFF, 0xFF, 0xFF, 4, 0xFF, 0xFF, 0xFF }, // Walkway
    { "\x93\xB9\x95\x57", 66, 650, 3, 0, 0xFF, 0xFF, 0xFF, 4, 0xFF, 0xFF, 0xFF }, // Milestone
    { "\x92\x86\x90\x53\x8A\x6A", 67, 650, 1, 0, 0xFF, 0xFF, 0xFF, 5, 0xFF, 0xFF, 0xFF }, // Core
    { "\x8E\x80\x92\x6E", 191, 200, 0, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 1 }, // Dead Lands
    { "\x8C\xC0\x8A\x45", 192, 200, 1, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 2 }, // Limit
    { "\x96\x9C\x89\xD8\x8B\xBE", 193, 200, 2, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0 }, // Kaleidoscope
    { "\x8F\xD5\x93\xAE", 194, 200, 3, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 1 }, // Impulse
    { "\x8A\xB4\x82\xB6", 195, 200, 4, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 2 }, // Feeling
    { "\x89\xF1\x98\x4C", 196, 200, 5, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0 }, // Corridor
    { "\x90\x81\x82\xAB\x97\xAD\x82\xDC\x82\xE8", 197, 200, 6, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 1 }, // Drift
    { "\x94\x4C\x8E\x73\x8F\xEA", 198, 200, 7, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 2 }, // Cat Market
    { "\x89\x9C\x82\xCC\x89\x40", 199, 200, 8, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0 }, // Sanctum
    { "\x91\xAB\x89\xB9", 200, 200, 9, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 1 }, // Footstep
    { "\x88\xE2\x90\xD5\x8C\x51", 201, 200, 4, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 2 }, // Remains
    { "\x90\x85\x94\x6D\x8F\xD4", 202, 200, 0, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0 }, // Cabbage
    { "\x8D\xBB\x92\x6E\x8D\x96", 203, 200, 1, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 1 }, // Sand Trap
    { "\x91\xA2\x8A\xE2\x95\xA8\x8E\xBF", 204, 200, 2, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 2 }, // Raw Ore
    { "\x8B\xBE\x91\x9C\x90\xA2\x8A\x45", 205, 200, 3, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0 }, // Mirror World
    { "\x8E\xF4\x96\xE4\x8E\x67\x82\xA2", 299, 910, 2, 0, 0xFF, 0xFF, 0xFF, 5, 0xFF, 0xFF, 0xFF }, // Wavemaster
};

WORDPARAM word_a3[] = {
    { "\x92\x6B\x8F\xCE\x82\xB7\x82\xE9", 68, 600, 0xFF, 0, 3, 0xFF, 0xFF, 1, 0xFF, 6, 0xFF }, // Chatting
    { "\x8E\x8E\x82\xB3\x82\xEA\x82\xB5", 69, 600, 0xFF, 0, 0, 0xFF, 0xFF, 2, 0xFF, 0xFF, 0xFF }, // Tested
    { "\x8B\x74\x8A\xAA\x82\xAF\x82\xE9", 70, 600, 0xFF, 0, 4, 0xFF, 0xFF, 2, 0xFF, 6, 0xFF }, // Turbulent
    { "\x96\x9E\x82\xBF\x88\xEC\x82\xE9", 71, 600, 0xFF, 0, 1, 0xFF, 0xFF, 3, 0xFF, 0xFF, 0xFF }, // Rising
    { "\x97\xDC\x82\xB7\x82\xE9", 72, 600, 0xFF, 0, 0, 0xFF, 0xFF, 3, 0xFF, 6, 0xFF }, // Sorrowful
    { "\x92\xE8\x82\xDF\x82\xC8\x82\xAB", 73, 600, 0xFF, 0, 7, 0xFF, 0xFF, 4, 0xFF, 2, 0xFF }, // Fleeting
    { "\x8B\xA4\x96\xC2\x82\xB7\x82\xE9", 74, 600, 0xFF, 0, 1, 0xFF, 0xFF, 5, 0xFF, 4, 0xFF }, // Resonating
    { "\x8E\xE4\x82\xA9\x82\xEA\x82\xA0\x82\xA4", 206, 300, 0, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 1 }, // Attracting
    { "\x96\x61\x82\xAA\x82\xEA\x82\xB5", 207, 300, 1, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 2 }, // Spun
    { "\x94\xB2\x82\xAF\x97\x8E\x82\xBF\x82\xE9", 208, 300, 2, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0 }, // Lost
    { "\x96\x4F\x82\xAD\x82\xC8\x82\xAB", 209, 300, 3, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 1 }, // Incessant
    { "\x94\x64\x8E\xED\x82\xB7\x82\xE9", 210, 300, 4, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 2 }, // Seeding
    { "\x90\xB4\x8F\xF2\x82\xC8\x82\xE9", 211, 300, 5, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0 }, // Clean
    { "\x8C\xB5\x82\xA9\x82\xC8\x82\xE9", 212, 300, 6, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 1 }, // Solemn
    { "\x94\xF1\x96\x7D\x82\xC8\x82\xE9", 213, 300, 7, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 2 }, // Unusual
    { "\x82\xB5\x82\xBD\x82\xBD\x82\xE8\x82\xB5", 214, 300, 8, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0 }, // Dripping
    { "\x94\x4E\x8C\x6F\x82\xBD", 215, 300, 9, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 1 }, // Ancient
    { "\x94\x67\x91\xC5\x82\xC2", 216, 300, 10, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 2 }, // Billowing
    { "\x8E\xB9\x93\x69\x82\xB7\x82\xE9", 217, 300, 0, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0 }, // Jealous
    { "\x8B\x5B\x91\xD4\x82\xB9\x82\xB5", 218, 300, 1, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 1 }, // Mimic
    { "\x90\x49\x82\xDC\x82\xEA\x82\xB5", 219, 300, 2, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 2 }, // Corroded
    { "\x82\xD0\x82\xD1\x8A\x84\x82\xEA\x82\xBD", 220, 300, 3, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0 }, // Cracked
};

WORDPARAM word_b3[] = {
    { "\x96\x64\x97\xAA\x82\xCC", 75, 550, 0xFF, 0, 0xFF, 0xFF, 0xFF, 5, 1, 0xFF, 1 }, // Snaring
    { "\x8C\xF5\x91\xAC\x82\xCC", 76, 550, 0xFF, 0, 0xFF, 0xFF, 0xFF, 5, 2, 0xFF, 0 }, // Quicksilver
    { "\x95\x73\x90\x4D\x82\xCC", 77, 550, 0xFF, 0, 0xFF, 0xFF, 0xFF, 5, 3, 0xFF, 1 }, // Distrusting
    { "\x95\x73\x8B\xE4\x91\xD5\x93\x56\x82\xCC", 78, 550, 0xFF, 0, 0xFF, 0xFF, 0xFF, 5, 4, 0xFF, 2 }, // Implacable
    { "\x8F\xC5\x94\x4D\x82\xCC", 79, 550, 0xFF, 0, 0xFF, 0xFF, 0xFF, 5, 5, 0xFF, 1 }, // Sweltering
    { "\x8B\x80\x97\x74\x90\x46\x82\xCC", 80, 550, 0xFF, 0, 0xFF, 0xFF, 0xFF, 5, 6, 0xFF, 0 }, // Fallow
    { "\x8B\x55\x82\xE8\x82\xCC", 81, 550, 0xFF, 0, 0xFF, 0xFF, 0xFF, 5, 7, 0xFF, 2 }, // False
    { "\x89\x5E\x96\xBD\x82\xCC", 221, 250, 0xFF, 6, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Fated
    { "\x89\x5F\x8A\x43\x82\xCC", 222, 250, 0xFF, 7, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Sea of Cloud
    { "\x96\xB2\x8E\x59\x82\xDD\x82\xCC", 223, 250, 0xFF, 8, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Morphean
    { "\x8B\x9B\x97\x91\x82\xCC", 224, 250, 0xFF, 9, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Hard Roe
    { "\x95\xCE\x88\xA4\x82\xCC", 225, 250, 0xFF, 10, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Prejudiced
    { "\x82\xE4\x82\xE9\x82\xE4\x82\xE9\x82\xCC", 226, 250, 0xFF, 1, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Loose
    { "\x8E\x80\x8A\x44\x82\xCC", 227, 250, 0xFF, 2, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Lifeless
    { "\x97\x7A\x90\x46\x82\xCC", 228, 250, 0xFF, 3, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Sun-colored
    { "\x82\xA0\x82\xC8\x82\xBD\x82\xCC", 229, 250, 0xFF, 4, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Your
    { "\x91\x8A\x91\xCE\x98\x5F\x82\xCC", 230, 250, 0xFF, 5, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Relativistic
    { "\x90\xB6\x8E\xCF\x82\xA6\x82\xCC", 231, 250, 0xFF, 6, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Half-boiled
    { "\x8F\x6A\x8D\xD5\x82\xCC", 232, 250, 0xFF, 7, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Festive
    { "\x8F\x9F\x95\x89\x8E\x74\x82\xCC", 233, 250, 0xFF, 8, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Gambler's
    { "\x91\x4E\x8C\x8C\x82\xCC", 234, 250, 0xFF, 9, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Bloody
    { "\x95\x97\x8E\xD4\x82\xCC", 235, 250, 0xFF, 10, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Windmill's
    { "\x90\x5E\x8E\xC0\x82\xCC", 298, 550, 0xFF, 0, 0xFF, 0xFF, 0xFF, 5, 8, 0xFF, 1 }, // Truth's
    { "\x97\xA0\x90\xD8\x82\xE8\x82\xCC", 300, 920, 5, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Betrayed
};

WORDPARAM word_c3[] = {
    { "\x91\x6F\x8E\x71", 82, 500, 7, 8, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Twins
    { "\x90\xED\x89\xB3\x8F\x97", 83, 500, 4, 5, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Valkyrie
    { "\x95\x58\x95\xC7", 84, 500, 6, 8, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Ice Wall
    { "\x82\xB7\x82\xB7\x82\xE8\x92\x8E", 85, 500, 8, 5, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Sipping Bug
    { "\x93\xAC\x8B\x5A\x8F\xEA", 86, 500, 0, 8, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Arena
    { "\x8D\xAC\x93\xD7", 87, 500, 9, 6, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Chaos
    { "\x8B\x78\x8D\x6B\x92\x6E", 88, 500, 10, 7, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Grasslands
    { "\x82\xA2\x82\xC8\x82\xC8\x82\xAB", 236, 200, 0xFF, 0, 0, 2, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Neigh
    { "\x8C\xDC\x95\x53\x97\x85\x8A\xBF", 237, 200, 0xFF, 0, 1, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // 500 Lohan
    { "\x92\x65\x93\xB9", 238, 200, 0xFF, 0, 2, 1, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Trajectory
    { "\x93\xCB\x8B\x4E", 239, 200, 0xFF, 0, 3, 2, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Projection
    { "\x97\xFB\x8B\xE0\x8F\x70", 240, 200, 0xFF, 0, 4, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Alchemy
    { "\x95\xCA\x82\xEA\x93\xB9", 241, 200, 0xFF, 0, 5, 1, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Crossroad
    { "\x8E\xA8\x96\xC2\x82\xE8", 242, 200, 0xFF, 0, 6, 2, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Ringing Ears
    { "\x93\xD8\x91\x96\x82\xE8", 243, 200, 0xFF, 0, 7, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Hog's Run
    { "\x96\x9E\x82\xBF\x88\xF8\x82\xAB", 244, 200, 0xFF, 0, 4, 1, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Ebb and Flow
    { "\x94\xDF\x8C\x80", 245, 200, 0xFF, 0, 5, 2, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Tragedy
    { "\x97\xC5\x90\xFC", 246, 200, 0xFF, 0, 0, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Ridgeline
    { "\x8D\xBD\x8D\x9C", 247, 200, 0xFF, 0, 1, 1, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Clavicle
    { "\x97\x85\x90\x6A\x94\xD5", 248, 200, 0xFF, 0, 2, 2, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Compass
    { "\x8C\xC3\x90\xED\x8F\xEA", 249, 200, 0xFF, 0, 3, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Battlefield
    { "\x97\x45\x8B\x9B", 250, 200, 0xFF, 0, 4, 1, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Whale
    { "\x90\xB9\x8F\x97", 302, 500, 10, 0, 6, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Virgin
};

WORDPARAM word_a4[] = {
    { "\x8A\xE6\x96\xC0\x82\xC8\x82\xE9", 89, 450, 0xFF, 5, 0xFF, 2, 0xFF, 1, 0xFF, 0xFF, 1 }, // Bigoted
    { "\x90\xE2\x8B\xA9\x82\xB7\x82\xE9", 90, 450, 0xFF, 5, 0xFF, 0, 0xFF, 2, 0xFF, 0xFF, 0 }, // Screaming
    { "\x89\xDF\x8D\x93\x82\xC8\x82\xE9", 91, 450, 0xFF, 6, 0xFF, 1, 0xFF, 2, 0xFF, 0xFF, 1 }, // Cruel
    { "\x89\xD8\x97\xED\x82\xC8\x82\xE9", 92, 450, 0xFF, 7, 0xFF, 1, 0xFF, 3, 0xFF, 0xFF, 2 }, // Splendid
    { "\x96\xB2\x8B\xF2\x82\xE7\x82\xA4", 93, 450, 0xFF, 7, 0xFF, 0, 0xFF, 3, 0xFF, 0xFF, 1 }, // Dreaming
    { "\x95\xA8\x8C\xBE\x82\xED\x82\xCA", 94, 450, 0xFF, 7, 0xFF, 2, 0xFF, 3, 0xFF, 0xFF, 0 }, // Muted
    { "\x95\x85\x94\x73\x82\xB9\x82\xE9", 95, 450, 0xFF, 7, 0xFF, 1, 0xFF, 3, 0xFF, 0xFF, 0xFF }, // Rotting
    { "\x82\xBD\x82\xA8\x82\xE2\x82\xA9\x82\xC8", 96, 450, 0xFF, 8, 0xFF, 2, 0xFF, 4, 0xFF, 0xFF, 1 }, // Graceful
    { "\x97\xD6\x89\xF4\x82\xB7\x82\xE9", 97, 450, 0xFF, 10, 0xFF, 0, 0xFF, 5, 0xFF, 0xFF, 2 }, // Reincarnated
    { "\x88\xD0\x8A\x64\x82\xB7\x82\xE9", 251, 300, 0xFF, 6, 0, 2, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Intimidating
    { "\x95\x61\x82\xDF\x82\xE9", 252, 300, 0xFF, 7, 1, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Sickened
    { "\x97\xAA\x92\x44\x82\xB7\x82\xE9", 253, 300, 0xFF, 8, 2, 1, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Plundered
    { "\x89\xDF\x8F\xE8\x82\xC8\x82\xE9", 254, 300, 0xFF, 9, 3, 2, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Excessive
    { "\x96\xC0\x91\x96\x82\xB9\x82\xB5", 0xFF, 300, 0xFF, 10, 4, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Strayed
    { "\x82\xA8\x82\xDA\x82\xEB\x82\xC8\x82\xE9", 256, 300, 0xFF, 1, 5, 1, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Vaguely
    { "\x94\xE9\x82\xDF\x82\xE2\x82\xA9\x82\xC8", 257, 300, 0xFF, 2, 6, 2, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Secretive
    { "\x96\xB0\x82\xEA\x82\xCA", 258, 300, 0xFF, 3, 7, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Sleepless
    { "\x93\xE4\x82\xDF\x82\xAD", 259, 300, 0xFF, 4, 4, 1, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Mysterious
    { "\x82\xCC\x82\xBD\x82\xA4\x82\xC2", 260, 300, 0xFF, 5, 5, 2, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Writhing
    { "\x82\xA6\x82\xE0\x8C\xBE\x82\xA6\x82\xCA", 261, 300, 0xFF, 6, 0, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Unspeakable
    { "\x95\x97\x95\xCF\x82\xED\x82\xE8\x82\xC8", 262, 300, 0xFF, 7, 1, 1, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Strange
    { "\x91\xCF\x82\xA6\x82\xAA\x82\xBD\x82\xAB", 263, 300, 0xFF, 8, 2, 2, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Unenduring
    { "\x95\x97\x97\x56\x82\xD4", 264, 300, 0xFF, 9, 3, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Breezing
    { "\x94\xE4\x97\xDE\x82\xC8\x82\xAB", 265, 300, 0xFF, 10, 4, 1, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Unmatched
};

WORDPARAM word_b4[] = {
    { "\x98\x5A\x89\xD4\x82\xCC", 98, 400, 6, 0, 4, 0xFF, 1, 0xFF, 5, 0xFF, 0xFF }, // Snowflake's
    { "\x95\x97\x96\xE4\x82\xCC", 99, 400, 2, 0, 3, 0xFF, 2, 0xFF, 6, 0xFF, 0xFF }, // Wind Sand's
    { "\x95\x9C\x8F\x51\x82\xCC", 100, 400, 0, 0, 0, 0xFF, 1, 0xFF, 7, 0xFF, 0xFF }, // Vengeful
    { "\x90\x89\x97\xCE\x82\xCC", 101, 400, 4, 0, 2, 0xFF, 2, 0xFF, 8, 0xFF, 0xFF }, // Emerald
    { "\x8C\x8E\x89\xBA\x82\xCC", 102, 400, 7, 0, 2, 0xFF, 0, 0xFF, 8, 0xFF, 0xFF }, // Moonlit
    { "\x8B\xF3\x95\xA0\x82\xCC", 103, 400, 3, 0, 0, 0xFF, 2, 0xFF, 8, 0xFF, 0xFF }, // Starving
    { "\x89\xAD\x90\xE7\x96\x9C\x82\xCC", 104, 400, 8, 0, 3, 0xFF, 2, 0xFF, 8, 0xFF, 0xFF }, // Countless
    { "\x97\x55\x98\x66\x82\xCC", 105, 400, 9, 0, 2, 0xFF, 2, 0xFF, 9, 0xFF, 0xFF }, // Tempting
    { "\x97\xF9\x8D\x96\x82\xCC", 106, 400, 1, 0, 0, 0xFF, 1, 0xFF, 10, 0xFF, 0xFF }, // Purgatorial
    { "\x8E\xFA\x82\xED\x82\xEA\x82\xCC", 266, 250, 0xFF, 6, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Imprisoned
    { "\x89\x98\x90\x4A\x82\xCC", 267, 250, 0xFF, 7, 1, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Disgraced
    { "\x97\x74\x90\x46\x82\xCC", 268, 250, 0xFF, 8, 2, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Forest Green
    { "\x93\xDE\x97\x8E\x82\xCC", 269, 250, 0xFF, 9, 3, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Abyss'
    { "\x8E\xCC\x82\xC4\x90\x67\x82\xCC", 270, 250, 0xFF, 10, 4, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Desperate
    { "\x82\xCD\x82\xC8\x82\xDE\x82\xAF\x82\xCC", 271, 250, 0xFF, 1, 5, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Farewell
    { "\x90\x5F\x98\x62\x82\xCC", 272, 250, 0xFF, 2, 6, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Mythical
    { "\x89\xEF\x90\x53\x82\xCC", 273, 250, 0xFF, 3, 7, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Satisfying
    { "\x82\xED\x82\xBD\x82\xB5\x82\xCC", 274, 250, 0xFF, 4, 4, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // My
    { "\x8C\xB6\x89\x65\x82\xCC", 275, 250, 0xFF, 5, 5, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Illusionary
    { "\x92\xB9\x8C\xEA\x95\xB6\x96\x40\x82\xCC", 276, 250, 0xFF, 6, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Bird Grammar
    { "\x8D\xC4\x92\x61\x82\xCC", 277, 250, 0xFF, 7, 1, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Reborn
    { "\x90\x5F\x8F\x6F\x8B\x53\x96\x76\x82\xCC", 278, 250, 0xFF, 8, 2, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Elusive
    { "\x97\xB7\x90\x6C\x82\xCC", 279, 250, 0xFF, 9, 3, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Traveler's
    { "\x8C\xA9\x82\xB9\x82\xA9\x82\xAF\x82\xCC", 280, 250, 0xFF, 10, 4, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Pseudo
    { "\x8D\x87\x82\xED\x82\xB9\x8B\xBE\x82\xCC", 303, 250, 0xFF, 10, 6, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Facing Mirrors
    { "\x8E\x6E\x82\xDC\x82\xE8\x82\xCC", 304, 400, 0xFF, 10, 4, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Darkside
};

WORDPARAM word_c4[] = {
    { "\x94\xED\x96\x8C", 107, 350, 0xFF, 9, 7, 0xFF, 0xFF, 1, 0xFF, 5, 0xFF }, // Capsule
    { "\x8F\x68\x96\xBD\x8F\xE9", 108, 350, 0xFF, 8, 7, 0xFF, 0xFF, 1, 0xFF, 6, 0xFF }, // Fate Castle
    { "\x8F\x9D\x8D\xAD", 109, 350, 0xFF, 7, 7, 0xFF, 0xFF, 1, 0xFF, 7, 0xFF }, // Scars
    { "\x8B\x4D\x8C\xF6\x8E\x71", 110, 350, 0xFF, 6, 7, 0xFF, 0xFF, 1, 0xFF, 8, 0xFF }, // Nobleman
    { "\x95\xE6\x95\x57", 111, 350, 0xFF, 5, 7, 0xFF, 0xFF, 1, 0xFF, 8, 0xFF }, // Gravestone
    { "\x8A\xB1\x8A\x43", 112, 350, 0xFF, 4, 7, 0xFF, 0xFF, 1, 0xFF, 8, 0xFF }, // Dry Sea
    { "\x90\xB6\xE6\xD1", 113, 350, 0xFF, 3, 7, 0xFF, 0xFF, 1, 0xFF, 8, 0xFF }, // Sacrifice
    { "\x91\xC2\x93\x56\x8E\x67", 114, 350, 0xFF, 2, 7, 0xFF, 0xFF, 1, 0xFF, 9, 0xFF }, // Fallen Angel
    { "\x8D\xD5\x92\x64", 115, 350, 0xFF, 1, 7, 0xFF, 0xFF, 1, 0xFF, 10, 0xFF }, // Altar
    { "\x8D\xD4", 281, 250, 0xFF, 0, 0xFF, 2, 0xFF, 0xFF, 0xFF, 0xFF, 1 }, // Fort
    { "\x96\xEC\x97\xC7\x8B\x8D", 282, 250, 0xFF, 0, 0xFF, 0, 0xFF, 0xFF, 0xFF, 0xFF, 2 }, // Stray Bull
    { "\x94\xAD\x8C\x40", 283, 250, 0xFF, 0, 0xFF, 1, 0xFF, 0xFF, 0xFF, 0xFF, 0 }, // Excavation
    { "\x89\xCA\x82\xBD\x82\xB5\x8D\x87\x82\xA2", 284, 250, 0xFF, 0, 0xFF, 2, 0xFF, 0xFF, 0xFF, 0xFF, 1 }, // Duel
    { "\x94\xE9\x93\x83", 285, 250, 0xFF, 0, 0xFF, 0, 0xFF, 0xFF, 0xFF, 0xFF, 2 }, // Secret Tower
    { "\x90\xE2\x91\xCE\x96\x68\x8C\xE4", 286, 250, 0xFF, 0, 0xFF, 1, 0xFF, 0xFF, 0xFF, 0xFF, 0 }, // Pure Defense
    { "\x82\xA4\x82\xD4\x96\xD1", 287, 250, 0xFF, 0, 0xFF, 2, 0xFF, 0xFF, 0xFF, 0xFF, 1 }, // Downy Growth
    { "\x88\xC0\x91\xA7\x92\x6E", 288, 250, 0xFF, 0, 0xFF, 0, 0xFF, 0xFF, 0xFF, 0xFF, 2 }, // Safe Haven
    { "\x8F\x96\x8F\xEE\x8E\x8D\x90\x6C", 289, 250, 0xFF, 0, 0xFF, 1, 0xFF, 0xFF, 0xFF, 0xFF, 0 }, // Lyric Poet
    { "\x88\xC3\x8D\x86", 290, 250, 0xFF, 0, 0xFF, 2, 0xFF, 0xFF, 0xFF, 0xFF, 1 }, // Code
    { "\x95\xF3\x95\xA8\x8C\xC9", 291, 250, 0xFF, 0, 0xFF, 0, 0xFF, 0xFF, 0xFF, 0xFF, 2 }, // Treasury
    { "\x96\xE9\x8B\x83\x82\xAB\x91\x90", 292, 250, 0xFF, 0, 0xFF, 1, 0xFF, 0xFF, 0xFF, 0xFF, 0 }, // Night Grass
    { "\x8B\x54\x97\xF4", 293, 250, 0xFF, 0, 0xFF, 2, 0xFF, 0xFF, 0xFF, 0xFF, 1 }, // Crack
    { "\x8D\xC5\x91\x4F\x90\xFC", 294, 250, 0xFF, 0, 0xFF, 0, 0xFF, 0xFF, 0xFF, 0xFF, 2 }, // Frontline
    { "\x91\x83\x8C\x8A", 295, 250, 0xFF, 0, 0xFF, 1, 0xFF, 0xFF, 0xFF, 0xFF, 0 }, // Den
    { "\x8B\x52\x8E\x6D\x92\x63", 301, 930, 1, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }, // Knights
};

WORLD_MAN* worldman = new WORLD_MAN;

// Indexed by dungeon size
DUNGEON_INFO dungeonData[] = {
    { 2, 5 }, { 2, 5 }, { 2, 7 }, { 3, 7 }, { 3, 9 }, { 4, 7 }, { 4, 9 }, { 4, 11 }, { 5, 7 }, { 5, 9 }, { 5, 11 },
};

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
    { 14, "\x96\x47\x82\xA6\x97\xA7\x82\xC2", "\x89\xDF\x89\x7A\x82\xB5\x82\xCC", "\x95\xC9\x96\xEC", 0, 0xFF, 0, 0, 0, 2, 10, 0, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Bursting Passed Over Aqua Field
    { 15, "\x89\x42\x82\xB3\x82\xEA\x82\xB5", "\x8B\xD6\x92\x66\x82\xCC", "\x90\xB9\x88\xE6", 0, 1, 5, 5, 1, 2, 0xFF, 0xFF, 0, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Hidden Forbidden Holy Ground
    { 17, "\xE4\xA9\x94\x99\x82\xBD\x82\xE9", "\x91\x9B\x97\xEC\x82\xCC", "\x8D\xB9\x8A\x43", 0, 1, 11, 11, 0, 3, 3, 0, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Expansive Haunted Sea of Sand
    { 18, "\x89\xCA\x82\xC4\x82\xC8\x82\xAB", "\x91\xE5\x8D\xDF\x82\xCC", "\x97\xDD\x95\xC7", 0, 1, 43, 43, 0, 3, 7, 2, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Boundless Corrupted Fort Walls
    { 19, "\x95\xC2\x82\xB4\x82\xB3\x82\xEA\x82\xB5", "\x96\x59\x8B\x70\x82\xCC", "\x91\x6F\x8B\x75", 0, 1, 56, 56, 0, 3, 10, 2, 1, { 12, 2, 0, 0, 0, 0, 0, 0 } }, // Closed Oblivious Twin Hills
    { 20, "\x90\xC3\x89\xB8\x82\xC8\x82\xE9", "\x8B\x76\x89\x93\x82\xCC", "\x94\x92\x96\x82", 1, 1, 0, 0, 0, 3, 5, 2, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Quiet Eternal White Devil
    { 21, "\x96\x4C\x8F\xF5\x82\xC8\x82\xE9", "\x94\xF7\x8F\xCE\x82\xCC", "\x8B\xDB\x8E\x85", 0, 1, 84, 84, 0, 2, 9, 0, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Plenteous Smiling Hypha
    { 22, "\x8A\xA2\x89\xF0\x82\xB9\x82\xE9", "\x99\x8B\x93\xDF\x82\xCC", "\x97\x86\x90\xF9", 1, 1, 22, 22, 0, 3, 7, 2, 1, { 13, 1, 0, 2, 0, 0, 0, 0 } }, // Collapsed Momentary Spiral
    { 23, "\x8E\xF4\x82\xED\x82\xEA\x82\xB5", "\x8E\xB8\x88\xD3\x82\xCC", "\x8A\x79\x89\x80", 1, 1, 38, 38, 0, 3, 8, 3, 1, { 16, 1, 0, 3, 1, 2, 0, 0 } }, // Cursed Despaired Paradise
    { 24, "\x96\x84\x82\xE0\x82\xEA\x82\xB5", "\x88\xD9\x8B\xB3\x82\xCC", "\x94\x4D\x8D\xBB", 0, 1, 116, 116, 0, 2, 3, 1, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Buried Pagan Fiery Sands
    { 25, "\x8C\xC7\x97\xA7\x82\xB9\x82\xE9", "\x92\xBE\x96\xD9\x82\xCC", "\x91\xE5\x8A\x57", 0, 1, 123, 123, 0, 3, 6, 0, 1, { 14, 1, 1, 4, 2, 1, 0, 0 } }, // Lonely Silent Great Seal
    { 26, "\x91\xE5\x82\xA2\x82\xC8\x82\xE9", "\x8D\xC5\x89\xCA\x82\xC4\x82\xCC", "\x97\x80\x93\x79", 1, 1, 72, 72, 0, 2, 8, 3, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Great Distant Fertile Land
    { 27, "\x91\x49\x82\xCE\x82\xEA\x82\xB5", "\x90\xE2\x96\x5D\x82\xCC", "\x8B\x95\x96\xB3", 1, 1, 104, 104, 0, 3, 7, 2, 1, { 15, 1, 0, 1, 1, 4, 2, 1 } }, // Chosen Hopeless Nothingness
    { 16, "\x8A\xF5\x82\xDC\x82\xED\x82\xB5\x82\xAB", "\x92\x4E\x82\xAA\x82\xBD\x82\xDF\x82\xCC", "\x8B\x90\x90\x6C", 0, 1, 105, 105, 1, 2, 0xFF, 0xFF, 1, { 19, 1, 0, 0, 0, 0, 0, 0 } }, // Hideous Someone's Giant
    { 28, "\x91\x61\x82\xDC\x82\xB5\x82\xAB", "\x8B\xE0\x90\x46\x82\xCC", "\x97\x7A\x8B\x53", 0, 3, 0, 0, 0, 2, 10, 0, 0, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Detestable Golden Sunny Demon
    { 29, "\x98\x49\x8C\xA9\x82\xB9\x82\xE9", "\x8C\xB4\x8F\x89\x82\xCC", "\x8E\x8E\x8B\xE0\x90\xCE", 0, 1, 0, 0, 0, 2, 2, 1, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Discovered Primitive Touchstone
    { 30, "\x90\x53\x82\xC8\x82\xAB", "\x89\xDF\x90\x48\x82\xCC", "\x8F\x84\x97\xE7", 0, 1, 22, 22, 0, 2, 7, 0, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Indiscreet Gluttonous Pilgrimage
    { 31, "\x95\x40\x8B\xC8\x82\xAA\x82\xE9", "\x95\xA6\x8C\x8C\x82\xCC", "\x8F\x88\x8C\x59\x8F\xEA", 0, 1, 96, 96, 0, 2, 9, 0, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Putrid Hot-blooded Scaffold
    { 32, "\x8A\xF5\x82\xDC\x82\xED\x82\xB5\x82\xAB", "\x94\x6A\x89\xF3\x8E\xD2\x82\xCC", "\x89\x93\x97\x8B", 0, 1, 66, 66, 0, 2, 1, 3, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Hideous Destroyer's Far Thunder
    { 33, "\x8F\x5F\x82\xE7\x82\xA9\x82\xAB", "\x8C\xC7\x8D\x82\x82\xCC", "\x8E\x4F\x90\x46\x82\xB7\x82\xDD\x82\xEA", 1, 1, 6, 6, 0, 2, 4, 0, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Soft Solitary Tri Pansy
    { 34, "\x94\xFC\x82\xB5\x82\xAB", "\x92\x4E\x82\xAA\x82\xBD\x82\xDF\x82\xCC", "\x95\xF3\x8E\xEC", 1, 1, 19, 19, 0, 2, 10, 1, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Beautiful Someone's Treasure Gem
    { 35, "\x8C\x83\x93\x7B\x82\xB7\x82\xE9", "\x8F\xEE\x94\x4D\x82\xCC", "\x90\xF9\x97\xA5", 0, 1, 43, 43, 0, 2, 0, 0, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Raging Passionate Melody
    { 36, "\x94\x59\x82\xDC\x82\xB5\x82\xAB", "\x94\xDE\x8F\x97\x82\xCC", "\x8E\x63\x97\xAF\x8E\x76\x94\x4F", 0, 1, 11, 16, 0, 2, 0, 3, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Voluptuous Her Remnant
    { 37, "\x8A\xF5\x82\xDC\x82\xED\x82\xB5\x82\xAB", "\x91\x9F\x8A\xED\x94\x84\x82\xE8\x82\xCC", "\x8F\x88\x8C\x59\x8F\xEA", 0, 1, 84, 89, 0, 2, 9, 2, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Hideous Organ Market Scaffold
    { 38, "\x8C\xA2\x97\x78\x82\xE9", "\x8F\xEE\x94\x4D\x82\xCC", "\x8E\x4F\x90\x46\x82\xB7\x82\xDD\x82\xEA", 1, 1, 22, 27, 0, 2, 7, 0, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Dog Dancing Passionate Tri Pansy
    { 39, "\x91\x61\x82\xDC\x82\xB5\x82\xAB", "\x8B\xE0\x90\x46\x82\xCC", "\x8E\x67\x82\xA2\x96\x82", 0, 3, 23, 0, 0, 2, 3, 0, 0, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Detestable Golden Messenger
    { 40, "\x91\x61\x82\xDC\x82\xB5\x82\xAB", "\x8B\xE0\x90\x46\x82\xCC", "\x8D\x81\x82\xE8", 0, 3, 56, 0, 0, 2, 6, 0, 0, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Detestable Golden Scent
    { 41, "\x91\x61\x82\xDC\x82\xB5\x82\xAB", "\x8B\xE0\x90\x46\x82\xCC", "\x90\x56\x8E\x96\x8E\xC0", 0, 3, 85, 0, 0, 2, 7, 0, 0, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Detestable Golden New Truth
    { 42, "\x91\x61\x82\xDC\x82\xB5\x82\xAB", "\x8B\xE0\x90\x46\x82\xCC", "\x96\xE5", 0, 3, 125, 0, 0, 2, 9, 0, 0, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Detestable Golden Gate
    { 43, "\x8B\xF3\x91\x61\x82\xC8\x82\xE9", "\x88\xF6\x89\x8F\x82\xCC", "\x90\x5B\x95\xA3", 1, 1, 0, 0, 1, 2, 0xFF, 0xFF, 0, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Soaring Sky Bounded Abyss
    { 44, "\x88\xA3\x90\xD8\x82\xC8\x82\xE9", "\x8E\xD7\x8A\xE1\x82\xCC", "\x96\xA2\x96\x53\x90\x6C", 2, 1, 0, 0, 0, 3, 5, 2, 1, { 15, 1, 0, 0, 0, 0, 0, 0 } }, // Dolorous Evil-eyed Widow
    { 45, "\x96\xBC\x82\xE0\x82\xC8\x82\xAB", "\x8A\xF3\x8B\x81\x8E\xD2\x82\xCC", "\x95\x97\x96\xEC", 2, 1, 6, 6, 0, 3, 10, 0, 1, { 1, 2, 0, 0, 0, 0, 0, 0 } }, // Nameless Seeker's Prairie
    { 46, "\x91\x68\x90\xB6\x82\xB7\x82\xE9", "\x98\x66\x97\x90\x82\xCC", "\x8D\xD9\x82\xAB", 2, 1, 24, 24, 0, 3, 2, 1, 1, { 12, 2, 3, 1, 4, 1, 0, 0 } }, // Resurrecting Confused Judgment
    { 47, "\x97\x65\x8E\xCD\x82\xC8\x82\xAB", "\x92\x51\x82\xAB\x82\xCC", "\x8A\x96", 2, 1, 42, 42, 0, 3, 0, 3, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Merciless Grieving Furnace
    { 48, "\x96\xC5\x82\xD1\x82\xE4\x82\xAD", "\x8B\xB6\x97\x90\x82\xCC", "\x96\x82\x8B\xAB", 2, 1, 60, 60, 0, 3, 4, 0, 1, { 13, 1, 1, 2, 3, 1, 5, 1 } }, // Dying Madness Haunted Land
    { 49, "\x82\xDC\x82\xCE\x82\xE4\x82\xAB", "\x8C\xAB\x8E\xD2\x82\xCC", "\x8B\xC9\x96\x6B", 2, 1, 89, 89, 0, 2, 5, 2, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Dazzling Sage's Arctic
    { 50, "\x89\xD4\x8A\x4A\x82\xAD", "\x96\xF1\x91\xA9\x82\xCC", "\x8E\x55\x95\xE0\x93\xB9", 2, 1, 101, 101, 0, 3, 10, 0, 1, { 3, 2, 4, 3, 5, 2, 0, 0 } }, // Blooming Promised Walkway
    { 51, "\x8E\x55\x88\xED\x82\xB7\x82\xE9", "\x89\xBB\x90\xCE\x82\xCC", "\x93\xB9\x95\x57", 2, 1, 107, 107, 0, 3, 3, 0, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Scattering Fossil's Milestone
    { 52, "\x96\xAC\x93\xAE\x82\xB7\x82\xE9", "\x8D\xC5\x88\xAB\x82\xCC", "\x92\x86\x90\x53\x8A\x6A", 2, 1, 119, 119, 0, 3, 1, 3, 1, { 14, 1, 16, 1, 4, 3, 5, 3 } }, // Pulsating Worst Core
    { 53, "\x91\x61\x82\xDC\x82\xB5\x82\xAB", "\x8B\x74\x8F\x50\x82\xCC", "\x97\x7A\x8B\x53", 2, 3, 0, 0, 0, 2, 0xFF, 0xFF, 0, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Detestable Vengeful Sunny Demon
    { 54, "\x91\x61\x82\xDC\x82\xB5\x82\xAB", "\x8B\x74\x8F\x50\x82\xCC", "\x8E\x67\x82\xA2\x96\x82", 2, 3, 20, 0, 0, 2, 0xFF, 0xFF, 0, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Detestable Vengeful Messenger
    { 55, "\x91\x61\x82\xDC\x82\xB5\x82\xAB", "\x8B\x74\x8F\x50\x82\xCC", "\x8D\x81\x82\xE8", 2, 3, 42, 0, 0, 2, 0xFF, 0xFF, 0, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Detestable Vengeful Scent
    { 56, "\x91\x61\x82\xDC\x82\xB5\x82\xAB", "\x8B\x74\x8F\x50\x82\xCC", "\x90\x56\x8E\x96\x8E\xC0", 2, 3, 60, 0, 0, 2, 0xFF, 0xFF, 0, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Detestable Vengeful New Truth
    { 57, "\x91\x61\x82\xDC\x82\xB5\x82\xAB", "\x8B\x74\x8F\x50\x82\xCC", "\x96\xE5", 2, 3, 89, 0, 0, 2, 0xFF, 0xFF, 0, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Detestable Vengeful Gate
    { 58, "\x8C\xF5\x82\xC8\x82\xAB", "\x8D\xC5\x89\xCA\x82\xC4\x82\xCC", "\x8E\x80\x92\x6E", 2, 1, 18, 18, 0, 2, 0xFF, 0xFF, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Lightless Distant Dead Lands
    { 59, "\x82\xC9\x82\xB6\x82\xE8\x8A\xF1\x82\xE9", "\x92\xBE\x96\xD9\x82\xCC", "\x91\xAB\x89\xB9", 2, 1, 48, 48, 0, 2, 0xFF, 0xFF, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Stalking Silent Footstep
    { 60, "\x8A\xA2\x89\xF0\x82\xB9\x82\xE9", "\x88\xD9\x8B\xB3\x82\xCC", "\x88\xE2\x90\xD5\x8C\x51", 2, 1, 12, 12, 0, 2, 7, 0xFF, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Collapsed Pagan Remains
    { 61, "\x8E\x70\x82\xC8\x82\xAB", "\x91\x9B\x97\xEC\x82\xCC", "\x90\xB9\x88\xE6", 2, 1, 54, 54, 0, 2, 8, 0, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Shapeless Haunted Holy Ground
    { 62, "\x90\xC3\x89\xB8\x82\xC8\x82\xE9", "\x96\x59\x8B\x70\x82\xCC", "\x90\x85\x94\x6D\x8F\xD4", 2, 1, 30, 30, 0, 2, 0xFF, 0xFF, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Quiet Oblivious Cabbage
    { 63, "\x82\xD9\x82\xEB\x8B\xEA\x82\xAB", "\x95\xA6\x8C\x8C\x82\xCC", "\x8D\xBB\x92\x6E\x8D\x96", 2, 1, 72, 72, 0, 2, 0xFF, 0xFF, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Bitter Hot-blooded Sand Trap
    { 64, "\x92\xEA\x92\x6D\x82\xEA\x82\xCA", "\x90\xE2\x96\x5D\x82\xCC", "\x91\xAB\x89\xB9", 2, 1, 66, 66, 0, 2, 0xFF, 0xFF, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Bottomless Hopeless Footstep
    { 65, "\x92\xEA\x92\x6D\x82\xEA\x82\xCA", "\x91\xE5\x8F\xCE\x82\xA2\x82\xCC", "\x91\xA2\x8A\xE2\x95\xA8\x8E\xBF", 2, 1, 36, 36, 0, 2, 0xFF, 0xFF, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Bottomless Guffawing Raw Ore
    { 66, "\x82\xD9\x82\xEB\x8B\xEA\x82\xAB", "\x96\xB2\x8C\xB6\x82\xCC", "\x8B\xBE\x91\x9C\x90\xA2\x8A\x45", 1, 1, 118, 118, 1, 2, 0xFF, 0xFF, 1, { 20, 1, 0, 0, 0, 0, 0, 0 } }, // Bitter Fantasy Mirror World
    { 68, "\x88\xDA\x82\xE8\x8B\x43\x82\xC8", "\x93\xB0\x81\x58\x8F\x84\x82\xE8\x82\xCC", "\x89\xF1\x98\x4C", 2, 1, 57, 57, 0, 2, 0xFF, 0xFF, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Capricious Unending Corridor
    { 69, "\x92\xEA\x92\x6D\x82\xEA\x82\xCA", "\x8D\xB0\x82\xCC", "\x96\x9C\x89\xD8\x8B\xBE", 2, 1, 95, 95, 0, 2, 0xFF, 0xFF, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Bottomless Soul Kaleidoscope
    { 70, "\x8C\xF5\x82\xC8\x82\xAB", "\x95\x73\x89\xC2\x90\x4E\x82\xCC", "\x88\xE2\x90\xD5\x8C\x51", 2, 1, 113, 113, 0, 2, 0xFF, 0xFF, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Lightless Sacred Remains
    { 120, "\x8B\x91\x90\xE2\x82\xB7\x82\xE9", "\x96\x59\x8B\x70\x82\xCC", "\x8E\xF4\x96\xE4\x8E\x67\x82\xA2", 1, 1, 47, 119, 0, 2, 10, 0, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Rejecting Oblivious Wavemaster
    { 13, "\x96\xAC\x93\xAE\x82\xB7\x82\xE9", "\x90\x5E\x8E\xC0\x82\xCC", "\x92\x86\x90\x53\x8A\x6A", 2, 0, 0, 0, 1, 3, 10, 0, 0, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Pulsating Truth's Core
    { 67, "\x82\xD9\x82\xEB\x8B\xEA\x82\xAB", "\x96\xB2\x8C\xB6\x82\xCC", "\x8B\xBE\x91\x9C\x90\xA2\x8A\x45", 1, 1, 85, 85, 1, 2, 0xFF, 0xFF, 1, { 20, 1, 0, 0, 0, 0, 0, 0 } }, // Bitter Fantasy Mirror World
    { 71, "\x92\x6B\x8F\xCE\x82\xB7\x82\xE9", "\x96\x64\x97\xAA\x82\xCC", "\x91\x6F\x8E\x71", 3, 1, 0, 0, 0, 3, 7, 2, 1, { 4, 2, 0, 0, 0, 0, 0, 0 } }, // Chatting Snaring Twins
    { 72, "\x8E\x8E\x82\xB3\x82\xEA\x82\xB5", "\x8C\xF5\x91\xAC\x82\xCC", "\x90\xED\x89\xB3\x8F\x97", 3, 1, 9, 15, 0, 3, 4, 0, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Tested Quicksilver Valkyrie
    { 73, "\x8B\x74\x8A\xAA\x82\xAF\x82\xE9", "\x95\x73\x90\x4D\x82\xCC", "\x95\x58\x95\xC7", 3, 1, 18, 35, 0, 3, 6, 0, 1, { 14, 4, 6, 1, 7, 1, 0, 0 } }, // Turbulent Distrusting Ice Wall
    { 74, "\x96\x9E\x82\xBF\x88\xEC\x82\xE9", "\x95\x73\x8B\xE4\x91\xD5\x93\x56\x82\xCC", "\x82\xB7\x82\xB7\x82\xE8\x92\x8E", 3, 1, 33, 60, 0, 3, 8, 3, 1, { 15, 1, 7, 2, 8, 2, 0, 0 } }, // Rising Implacable Sipping Bug
    { 75, "\x97\xDC\x82\xB7\x82\xE9", "\x8F\xC5\x94\x4D\x82\xCC", "\x93\xAC\x8B\x5A\x8F\xEA", 3, 1, 51, 75, 0, 3, 0, 3, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Sorrowful Sweltering Arena
    { 76, "\x92\xE8\x82\xDF\x82\xC8\x82\xAB", "\x8B\x80\x97\x74\x90\x46\x82\xCC", "\x8D\xAC\x93\xD7", 3, 1, 63, 85, 0, 3, 7, 0, 1, { 6, 1, 7, 2, 8, 2, 16, 1 } }, // Fleeting Fallow Chaos
    { 77, "\x8B\xA4\x96\xC2\x82\xB7\x82\xE9", "\x8B\x55\x82\xE8\x82\xCC", "\x8B\x78\x8D\x6B\x92\x6E", 3, 1, 57, 95, 0, 3, 10, 0, 1, { 6, 1, 7, 3, 8, 1, 17, 1 } }, // Resonating False Grasslands
    { 78, "\x91\x61\x82\xDC\x82\xB5\x82\xAB", "\x8F\x9F\x95\x89\x8E\x74\x82\xCC", "\x97\x7A\x8B\x53", 3, 3, 0, 0, 0, 2, 0xFF, 0xFF, 0, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Detestable Gambler's Sunny Demon
    { 79, "\x91\x61\x82\xDC\x82\xB5\x82\xAB", "\x8F\x9F\x95\x89\x8E\x74\x82\xCC", "\x8E\x67\x82\xA2\x96\x82", 3, 3, 9, 0, 0, 2, 0xFF, 0xFF, 0, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Detestable Gambler's Messenger
    { 80, "\x91\x61\x82\xDC\x82\xB5\x82\xAB", "\x8F\x9F\x95\x89\x8E\x74\x82\xCC", "\x8D\x81\x82\xE8", 3, 3, 18, 0, 0, 2, 6, 3, 0, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Detestable Gambler's Scent
    { 81, "\x91\x61\x82\xDC\x82\xB5\x82\xAB", "\x8F\x9F\x95\x89\x8E\x74\x82\xCC", "\x90\x56\x8E\x96\x8E\xC0", 3, 3, 33, 0, 0, 2, 0xFF, 0xFF, 0, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Detestable Gambler's New Truth
    { 82, "\x91\x61\x82\xDC\x82\xB5\x82\xAB", "\x8F\x9F\x95\x89\x8E\x74\x82\xCC", "\x96\xE5", 3, 3, 51, 0, 0, 2, 0xFF, 0xFF, 0, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Detestable Gambler's Gate
    { 83, "\x8E\xE4\x82\xA9\x82\xEA\x82\xA0\x82\xA4", "\x89\x5E\x96\xBD\x82\xCC", "\x96\x9E\x82\xBF\x88\xF8\x82\xAB", 3, 1, 3, 15, 0, 2, 0xFF, 0xFF, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Attracting Fated Ebb and Flow
    { 84, "\x96\x61\x82\xAA\x82\xEA\x82\xB5", "\x91\x4E\x8C\x8C\x82\xCC", "\x94\xDF\x8C\x80", 3, 1, 21, 15, 0, 2, 7, 1, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Spun Bloody Tragedy
    { 85, "\xE4\xA9\x94\x99\x82\xBD\x82\xE9", "\x91\xE5\x8D\xDF\x82\xCC", "\x97\xC5\x90\xFC", 3, 1, 39, 25, 0, 2, 0xFF, 0xFF, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Expansive Corrupted Ridgeline
    { 86, "\x96\xC5\x82\xD1\x82\xE4\x82\xAD", "\x95\x97\x8E\xD4\x82\xCC", "\x82\xA2\x82\xC8\x82\xC8\x82\xAB", 3, 1, 42, 25, 0, 2, 0xFF, 0xFF, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Dying Windmill's Neigh
    { 87, "\x88\xA3\x90\xD8\x82\xC8\x82\xE9", "\x96\xF1\x91\xA9\x82\xCC", "\x8D\xBD\x8D\x9C", 3, 1, 27, 35, 0, 2, 0xFF, 0xFF, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Dolorous Promised Clavicle
    { 88, "\x8B\xF3\x91\x61\x82\xC8\x82\xE9", "\x8B\xB6\x97\x90\x82\xCC", "\x97\x85\x90\x6A\x94\xD5", 3, 1, 33, 35, 0, 2, 8, 5, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Soaring Sky Madness Compass
    { 89, "\x96\xC5\x82\xD1\x82\xE4\x82\xAD", "\x92\x51\x82\xAB\x82\xCC", "\x8C\xC3\x90\xED\x8F\xEA", 3, 1, 45, 45, 0, 2, 7, 4, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Dying Grieving Battlefield
    { 90, "\x82\xD0\x82\xD1\x8A\x84\x82\xEA\x82\xBD", "\x8D\xC5\x88\xAB\x82\xCC", "\x93\xB9\x95\x57", 3, 1, 15, 45, 0, 2, 0xFF, 0xFF, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Cracked Worst Milestone
    { 91, "\x96\xAC\x93\xAE\x82\xB7\x82\xE9", "\x89\x5F\x8A\x43\x82\xCC", "\x97\x45\x8B\x9B", 2, 1, 78, 55, 1, 2, 0xFF, 0xFF, 0, { 21, 1, 0, 0, 0, 0, 0, 0 } }, // Pulsating Sea of Cloud Whale
    { 92, "\x82\xB4\x82\xED\x82\xDF\x82\xAD", "\x95\x73\x89\xC2\x90\x4E\x82\xCC", "\x8E\xA8\x96\xC2\x82\xE8", 3, 1, 71, 55, 0, 2, 0xFF, 0xFF, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Noisy Sacred Ringing Ears
    { 93, "\x94\xF1\x96\x7D\x82\xC8\x82\xE9", "\x97\x64\x8B\x43\x82\xCC", "\x8E\x63\x97\xAF\x8E\x76\x94\x4F", 3, 1, 77, 65, 0, 2, 0xFF, 0xFF, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Unusual Ghostly Remnant
    { 94, "\x96\x69\x82\xA6\x96\xD2\x82\xE9", "\x95\xA6\x8C\x8C\x82\xCC", "\x8C\xDC\x95\x53\x97\x85\x8A\xBF", 3, 1, 83, 65, 0, 2, 0xFF, 0xFF, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Barking Hot-blooded 500 Lohan
    { 95, "\x94\x4E\x8C\x6F\x82\xBD", "\x94\x6A\x89\xF3\x8E\xD2\x82\xCC", "\x8C\xC3\x90\xED\x8F\xEA", 3, 1, 89, 75, 0, 2, 0xFF, 0xFF, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Ancient Destroyer's Battlefield
    { 96, "\x97\x7E\x90\x5B\x82\xAB", "\x8F\x9F\x95\x89\x8E\x74\x82\xCC", "\x90\x81\x82\xAB\x97\xAD\x82\xDC\x82\xE8", 3, 1, 95, 75, 0, 2, 0xFF, 0xFF, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Greedy Gambler's Drift
    { 97, "\x8E\x8E\x82\xB3\x82\xEA\x82\xB5", "\x96\xB2\x8E\x59\x82\xDD\x82\xCC", "\x97\xFB\x8B\xE0\x8F\x70", 3, 1, 101, 85, 0, 2, 7, 0, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Tested Morphean Alchemy
    { 98, "\x82\xA9\x82\xE7\x82\xDD\x82\xC2\x82\xAD", "\x95\xCE\x88\xA4\x82\xCC", "\x8D\xAC\x93\xD7", 3, 1, 107, 95, 0, 2, 0xFF, 0xFF, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Entwined Prejudiced Chaos
    { 99, "\x90\xE3\x82\xF0\x8F\x6F\x82\xB7", "\x8B\x55\x82\xE8\x82\xCC", "\x94\xDF\x8C\x80", 3, 1, 113, 105, 0, 2, 1, 0, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Abrasive False Tragedy
    { 121, "\x82\xC9\x82\xB6\x82\xE8\x8A\xF1\x82\xE9", "\x97\xA0\x90\xD8\x82\xE8\x82\xCC", "\x8B\x95\x96\xB3", 2, 1, 81, 120, 0, 2, 5, 2, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Stalking Betrayed Nothingness
    { 123, "\x90\x53\x8D\x4C\x82\xAB", "\x8D\xA2\x98\x66\x82\xCC", "\x90\xB9\x8F\x97", 3, 1, 83, 65, 0, 2, 5, 0, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Generous Bemused Virgin
    { 100, "\x8A\xE6\x96\xC0\x82\xC8\x82\xE9", "\x98\x5A\x89\xD4\x82\xCC", "\x94\xED\x96\x8C", 4, 1, 10, 15, 0, 3, 6, 0, 1, { 2, 3, 4, 3, 7, 2, 8, 2 } }, // Bigoted Snowflake's Capsule
    { 101, "\x90\xE2\x8B\xA9\x82\xB7\x82\xE9", "\x95\x97\x96\xE4\x82\xCC", "\x8F\x68\x96\xBD\x8F\xE9", 3, 1, 20, 35, 0, 3, 2, 1, 1, { 12, 1, 6, 3, 7, 2, 9, 2 } }, // Screaming Wind Sand's Fate Castle
    { 102, "\x89\xDF\x8D\x93\x82\xC8\x82\xE9", "\x95\x9C\x8F\x51\x82\xCC", "\x8F\x9D\x8D\xAD", 4, 1, 30, 45, 0, 3, 0, 3, 1, { 12, 1, 6, 2, 7, 2, 9, 2 } }, // Cruel Vengeful Scars
    { 103, "\x89\xD8\x97\xED\x82\xC8\x82\xE9", "\x90\x89\x97\xCE\x82\xCC", "\x8B\x4D\x8C\xF6\x8E\x71", 4, 1, 40, 55, 0, 3, 4, 0, 1, { 0, 3, 4, 3, 8, 3, 10, 3 } }, // Splendid Emerald Nobleman
    { 104, "\x96\xB2\x8B\xF2\x82\xE7\x82\xA4", "\x8C\x8E\x89\xBA\x82\xCC", "\x95\xE6\x95\x57", 4, 1, 50, 65, 0, 3, 7, 2, 1, { 1, 3, 5, 3, 9, 3, 10, 3 } }, // Dreaming Moonlit Gravestone
    { 105, "\x95\xA8\x8C\xBE\x82\xED\x82\xCA", "\x8B\xF3\x95\xA0\x82\xCC", "\x8A\xB1\x8A\x43", 4, 1, 60, 75, 0, 3, 3, 0, 1, { 2, 3, 6, 3, 9, 3, 11, 3 } }, // Muted Starving Dry Sea
    { 106, "\x95\x85\x94\x73\x82\xB9\x82\xE9", "\x89\xAD\x90\xE7\x96\x9C\x82\xCC", "\x90\xB6\xE6\xD1", 4, 1, 70, 85, 0, 3, 8, 3, 1, { 3, 3, 7, 3, 9, 3, 10, 3 } }, // Rotting Countless Sacrifice
    { 107, "\x82\xBD\x82\xA8\x82\xE2\x82\xA9\x82\xC8", "\x97\x55\x98\x66\x82\xCC", "\x91\xC2\x93\x56\x8E\x67", 3, 1, 80, 95, 0, 3, 9, 0, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Graceful Tempting Fallen Angel
    { 108, "\x97\xD6\x89\xF4\x82\xB7\x82\xE9", "\x97\xF9\x8D\x96\x82\xCC", "\x8D\xD5\x92\x64", 0, 1, 110, 110, 0, 3, 1, 3, 1, { 22, 1, 23, 1, 24, 1, 25, 1 } }, // Reincarnated Purgatorial Altar
    { 109, "\x91\x61\x82\xDC\x82\xB5\x82\xAB", "\x90\x5F\x8F\x6F\x8B\x53\x96\x76\x82\xCC", "\x97\x7A\x8B\x53", 4, 3, 0, 0, 0, 2, 255, 255, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Detestable Elusive Sunny Demon
    { 110, "\x91\x61\x82\xDC\x82\xB5\x82\xAB", "\x90\x5F\x8F\x6F\x8B\x53\x96\x76\x82\xCC", "\x8E\x67\x82\xA2\x96\x82", 4, 3, 0, 0, 0, 2, 255, 255, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Detestable Elusive Messenger
    { 111, "\x91\x61\x82\xDC\x82\xB5\x82\xAB", "\x90\x5F\x8F\x6F\x8B\x53\x96\x76\x82\xCC", "\x8D\x81\x82\xE8", 4, 3, 0, 0, 0, 2, 255, 255, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Detestable Elusive Scent
    { 112, "\x91\x61\x82\xDC\x82\xB5\x82\xAB", "\x90\x5F\x8F\x6F\x8B\x53\x96\x76\x82\xCC", "\x90\x56\x8E\x96\x8E\xC0", 4, 3, 0, 0, 0, 2, 255, 255, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Detestable Elusive New Truth
    { 113, "\x91\x61\x82\xDC\x82\xB5\x82\xAB", "\x90\x5F\x8F\x6F\x8B\x53\x96\x76\x82\xCC", "\x96\xE5", 4, 3, 0, 0, 0, 2, 255, 255, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Detestable Elusive Gate
    { 114, "\x95\x97\x97\x56\x82\xD4", "\x8C\xAB\x8E\xD2\x82\xCC", "\x8E\x55\x95\xE0\x93\xB9", 3, 1, 45, 45, 0, 2, 255, 255, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Breezing Sage's Walkway
    { 115, "\x8A\xA2\x89\xF0\x82\xB9\x82\xE9", "\x97\xB7\x90\x6C\x82\xCC", "\x8D\xD4", 4, 1, 55, 55, 0, 2, 255, 255, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Collapsed Traveler's Fort
    { 116, "\x96\xBC\x82\xE0\x82\xC8\x82\xAB", "\x8C\xA9\x82\xB9\x82\xA9\x82\xAF\x82\xCC", "\x8D\xB9\x8A\x43", 3, 1, 65, 65, 0, 2, 255, 255, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Nameless Pseudo Sea of Sand
    { 117, "\x94\xE4\x97\xDE\x82\xC8\x82\xAB", "\x8D\xC5\x88\xAB\x82\xCC", "\x90\x5B\x95\xA3", 3, 1, 75, 75, 0, 2, 255, 255, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Unmatched Worst Abyss
    { 118, "\x95\x61\x82\xDF\x82\xE9", "\x8E\xFA\x82\xED\x82\xEA\x82\xCC", "\x91\xC2\x93\x56\x8E\x67", 4, 1, 100, 100, 0, 2, 255, 255, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Sickened Imprisoned Fallen Angel
    { 119, "\x97\xD6\x89\xF4\x82\xB7\x82\xE9", "\x90\x5F\x8F\x6F\x8B\x53\x96\x76\x82\xCC", "\x8F\x96\x8F\xEE\x8E\x8D\x90\x6C", 4, 1, 110, 110, 0, 2, 255, 255, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Reincarnated Elusive Lyric Poet
    { 122, "\x8F\x5D\x8F\x87\x82\xC8\x82\xE9", "\x92\x4E\x82\xAA\x82\xBD\x82\xDF\x82\xCC", "\x8B\x52\x8E\x6D\x92\x63", 4, 1, 110, 110, 0, 2, 1, 3, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Obedient Someone's Knights
    { 124, "\x8C\x83\x93\x7B\x82\xB7\x82\xE9", "\x8D\x87\x82\xED\x82\xB9\x8B\xBE\x82\xCC", "\x90\xB9\x8F\x97", 4, 1, 83, 65, 0, 2, 255, 255, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Raging Facing Mirrors Virgin
    { 125, "\x89\x42\x82\xB3\x82\xEA\x82\xB5", "\x8E\x6E\x82\xDC\x82\xE8\x82\xCC", "\x90\xB9\x88\xE6", 4, 1, 117, 117, 0, 2, 255, 255, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } }, // Hidden Darkside Holy Ground
};

// Replace areas 71 and 47 once event 217 is done or from volume 3 on
// Chatting Snaring Twins
EVENTAREA_INFO eventAreaInfo2 = { 71, "\x92\x6B\x8F\xCE\x82\xB7\x82\xE9", "\x96\x64\x97\xAA\x82\xCC", "\x91\x6F\x8E\x71", 3, 1, 119, 119, 0, 3, 7, 2, 1, { 4, 2, 0, 0, 0, 0, 0, 0 } };
// Merciless Grieving Furnace
EVENTAREA_INFO eventAreaInfo3 = { 47, "\x97\x65\x8E\xCD\x82\xC8\x82\xAB", "\x92\x51\x82\xAB\x82\xCC", "\x8A\x96", 2, 1, 42, 122, 0, 3, 0, 3, 1, { 0, 0, 0, 0, 0, 0, 0, 0 } };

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
    "town01.ccs", "town02.ccs", "town03.ccs", "town04.ccs", "town05.ccs",
};

char* TownDCCS[] = {
    "town01d.ccs", "town02d.ccs", "town03d.ccs", "town04d.ccs", "town05.ccs",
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
    delete refLayer2;
    refLayer2 = 0;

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
                if (info->flag == 3) {
                    FIELDINFO2[fieldtype].backname[6] = bgnum + '1';

                    ccAddFileListName(16, FIELDINFO2[fieldtype].ccsname);
                    ccAddFileListName(16, FIELDINFO2[fieldtype].backname);
                }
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
                    game->ChangeArea(1, 9);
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
    objLayer->SetFrame(0, 0, 512.0f, 384.0f);
    obj2Layer = new ccLayer(-10, sysLayer.view);
    obj2Layer->SetFrame(0, 0, 512.0f, 384.0f);
    floorLayer = new ccLayer(-20, sysLayer.view);
    floorLayer->SetFrame(0, 0, 512.0f, 384.0f);
    charLayer = new ccLayer(10, sysLayer.view);
    charLayer->SetFrame(0, 0, 512.0f, 384.0f);
    effLayer = new ccLayer(20, sysLayer.view);
    effLayer->SetFrame(0, 0, 512.0f, 384.0f);
    refLayer = new ccLayer(30, sysLayer.view);
    refLayer->SetFrame(0, 0, 512.0f, 384.0f);
    refLayer2 = new ccLayer(5, sysLayer.view);
    refLayer2->SetFrame(0, 0, 512.0f, 384.0f);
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
            sceVu0CopyVector(position, dungeon[0]->startpos[1][0]);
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
        ccLayer::active = refLayer2;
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
void WORLD_MAN::SetLightDirc(float* dirc)
{
    sceVu0CopyVector(lightDirc, dirc);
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

    if (eventAreaNumber > 12) {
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
