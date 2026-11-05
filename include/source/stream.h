// Streamed loads and playback (source/stream.cpp), only what other files use
// so far.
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
