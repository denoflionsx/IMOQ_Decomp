#ifndef SPC_H
#define SPC_H

class ccChar;

ccChar* inviteSpc(int spcID);
void disbandSpc(int spcID);
void ccSpcMessageOpenTrapBox();
void ccSpcSleep();
void ccSpcWakeup();
ccChar* ccSpcGetCharPtr(int i);

#endif
