// Special (non-player) characters joining and leaving (source/spc.cpp).
#ifndef SPC_H
#define SPC_H

class ccChar;
class ccSpcChar;

ccChar* inviteSpc(int spcID);
void disbandSpc(int spcID);
void ccSpcMessageOpenTrapBox();
void ccSpcSleep();
void ccSpcWakeup();
ccSpcChar* ccSpcGetCharPtr(int i);

#endif
