#ifndef DEBUGMODE_H
#define DEBUGMODE_H

// Optional debug mode enabled by `configure.py --debug-mode` (IMOQ_DEBUG_MODE)
#ifdef IMOQ_DEBUG_MODE

class ccSaveData;

// Kite's gold to the cap, and every Virus Core to the most the inventory holds once Mia's gate
// hacking tutorial has started (a gate hacked before it softlocks the tutorial). Runs on a new game,
// on every load and when the gate hacking menu opens.
void ccDebugRefill(ccSaveData* s);

#endif

#endif
