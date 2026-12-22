#line 2 "D:\\usr\\RpgUS\\prog\\source\\useitem.h"
#ifndef USEITEM_H
#define USEITEM_H

class ccChar;

int ccCheckItemUseful(int ca, int id);
int ccCheckSkillUseful(int sid);
#ifdef VERSION_JP
void ccUseItemRequest(ccChar* cp, ccChar* tp, int itemID);
#else
void ccUseItemRequest(ccChar* cp, ccChar* tp, int itemID, int pn);
#endif

#endif
