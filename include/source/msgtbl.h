#line 2 "D:\\usr\\RpgUS\\prog\\source\\msgtbl.h"
#ifndef MSGTBL_H
#define MSGTBL_H

#include "source/message.h"

extern ccEvMsgData* breedTeachMsgTbl[];
#ifndef VERSION_JP
extern ccEvMsgData* breedTeachMsgTbl2[];
#endif
extern ccEvMsgData** spcMsgTbl[];
#ifdef VERSION_JP
extern ccEvMsgData* spcMsgPartyIn1[];
extern ccEvMsgData* spcMsgPartyIn2[];
extern ccEvMsgData* spcMsgPartyOut[];
extern ccEvMsgData* spcMsgPresent[];
#else
extern ccEvMsgData* spcMsgPartyIn10[];
extern ccEvMsgData* spcMsgPartyIn11[];
extern ccEvMsgData* spcMsgPartyIn20[];
extern ccEvMsgData* spcMsgPartyIn21[];
extern ccEvMsgData* spcMsgPartyOut10[];
extern ccEvMsgData* spcMsgPartyOut11[];
extern ccEvMsgData* spcMsgPresent10[];
extern ccEvMsgData* spcMsgPresent11[];
#endif
extern ccEvMsgData pgEvoMsg[];
extern ccEvMsgData kiteSelfTalk[];
#if defined(VERSION_KR) || defined(VERSION_PAL)
// A grunty once three adults are raised and mail 324 has arrived
extern ccEvMsgData breedRaceMsg0[];
// The Flag Race desk
extern ccEvMsgData breedRaceMsg1[];
extern ccEvMsgData* breedRaceRankMsg[];
// Completing the item registry
extern ccEvMsgData itemCompleteAllCompleteMsg[];
#endif

#endif
