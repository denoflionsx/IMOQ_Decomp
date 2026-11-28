#ifndef DEBUGMODE_H
#define DEBUGMODE_H

// Debug mode (configure.py --debug-mode, IMOQ_DEBUG_MODE): see docs/build.md
#ifdef IMOQ_DEBUG_MODE

class ccSaveData;

// Kite's gold to the cap, and every Virus Core to the most the inventory holds once the story has
// taught gate hacking (earlier, a hacked gate softlocks Mia's tutorial at Twin Hills). Runs on a new
// game, on every load and when the gate hacking menu opens.
void ccDebugRefill(ccSaveData* s);

#endif

#endif
