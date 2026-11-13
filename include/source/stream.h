#line 2 "D:\\usr\\RpgUS\\prog\\source\\stream.h"
#ifndef STREAM_H
#define STREAM_H

class ccStream;
class ccStreamLoadPlay;
class ccTscb;

extern ccStreamLoadPlay* strPtr;

int ccGetStreamCode();
void ccThExecuteStream(ccTscb* tsm);
ccStream* ccGetStreamAdrs();

class ccStreamLoadTbl {
public:
    /* 0x00 */ char* name;
    /* 0x04 */ ccStream* adrs;
    /* 0x08 */ signed short type;
    /* 0x0A */ signed short flag;
    /* 0x0C */ unsigned int gzip;
    /* 0x10 */ int ofs;
    /* 0x14 */ int size;
}; /* size 0x18 */
typedef char check_size_ccStreamLoadTbl[sizeof(ccStreamLoadTbl) == 0x18 ? 1 : -1];

void ccRequestLoadStream(int code);
void ccRequestLoadStreamGateHack(int code, int nowArea, int afterArea);
unsigned int ccGetStreamFrame();
signed short ccGetStreamNum();

#endif
