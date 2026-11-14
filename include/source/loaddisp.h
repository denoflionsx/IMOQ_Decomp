#line 2 "D:\\usr\\RpgUS\\prog\\source\\loaddisp.h"
// Original header name unknown
#ifndef LOADDISP_H
#define LOADDISP_H

ccTscb* ccLoadDispInit();
void ccLoadDispThDel(void*);
void ccLoadDispTh(void* data);
int ccLoadDispCheck();

#endif
