// Special (non-player) characters joining and leaving (source/spc.cpp).
#ifndef SPC_H
#define SPC_H

class ccChar;

ccChar* inviteSpc(int spcID);
void disbandSpc(int spcID);
void ccSpcMessageOpenTrapBox();

#endif
