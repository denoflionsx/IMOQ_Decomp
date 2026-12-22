#ifndef DEBUGMODE_H
#define DEBUGMODE_H

#ifdef IMOQ_DEBUG_MODE

class ccSaveData;

// Refill gold immediately. Virus Cores must wait for Mia's gate tutorial.
void ccDebugRefill(ccSaveData* s);

#endif

#endif
