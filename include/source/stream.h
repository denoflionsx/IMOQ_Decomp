#ifndef STREAM_H
#define STREAM_H

class ccStream;
class ccStreamLoadPlay;
class ccTscb;

extern ccStreamLoadPlay* strPtr;

int ccGetStreamCode();
void ccThExecuteStream(ccTscb* tsm);
ccStream* ccGetStreamAdrs();

#endif
