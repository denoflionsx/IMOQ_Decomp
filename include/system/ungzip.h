// Gzip decoder (system/ungzip.cpp). Only what other files use so far.
#ifndef UNGZIP_H
#define UNGZIP_H

class ccRingBufferTh;

class ccUngzip {  // size 0x44
public:
    /* 0x00 */ ccRingBufferTh* rb;
    /* 0x04 */ ccRingBufferTh* wb;
    /* 0x08 */ int method;
    /* 0x0C */ unsigned int flags;
    /* 0x10 */ unsigned int time_stamp;
    /* 0x14 */ char* ifname;
    /* 0x18 */ int exit_code;
    /* 0x1C */ unsigned int WSIZE;
    /* 0x20 */ unsigned char* window;
    /* 0x24 */ unsigned char* window2;
    /* 0x28 */ unsigned int outcnt;
    /* 0x2C */ unsigned int bytes_out;
    /* 0x30 */ char* progname;
    /* 0x34 */ unsigned int inptr;
    /* 0x38 */ unsigned char* inbuf;
    /* 0x3C */ unsigned int insize;
    /* 0x40 */ unsigned int crc;

    ccUngzip();
    ~ccUngzip();
    void SetBuffer(ccRingBufferTh* r, ccRingBufferTh* w);
    void Decode(unsigned int n);
};
typedef char check_size_ccUngzip[sizeof(ccUngzip) == 0x44 ? 1 : -1];

#endif
