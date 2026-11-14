#line 2 "D:\\usr\\RpgUS\\prog\\source\\strdemo.h"
// Original header name unknown
#ifndef STRDEMO_H
#define STRDEMO_H

int ccGetStreamDemoMsg();
void ccInitStreamDemoThread();
void ccEndStreamDemoThread();
void ccSetStreamDemoThread(ccStream* ccs);

extern ccLayer* strEffLayer;
extern int eventMsg;

#endif
