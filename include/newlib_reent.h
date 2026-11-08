#ifndef NEWLIB_REENT_H
#define NEWLIB_REENT_H

struct __sFILE;
struct _Bigint;

struct tm {
    int tm_sec;
    int tm_min;
    int tm_hour;
    int tm_mday;
    int tm_mon;
    int tm_year;
    int tm_wday;
    int tm_yday;
    int tm_isdst;
};

// Partial newlib state through the random-number seed.
struct _reent {
    /* 0x00 */ int _errno;
    /* 0x04 */ struct __sFILE* _stdin;
    /* 0x08 */ struct __sFILE* _stdout;
    /* 0x0C */ struct __sFILE* _stderr;
    /* 0x10 */ int _inc;
    /* 0x14 */ char _emergency[25];
    /* 0x30 */ int _current_category;
    /* 0x34 */ const char* _current_locale;
    /* 0x38 */ int __sdidinit;
    /* 0x3C */ void (*__cleanup)(struct _reent*);
    /* 0x40 */ struct _Bigint* _result;
    /* 0x44 */ int _result_k;
    /* 0x48 */ struct _Bigint* _p5s;
    /* 0x4C */ struct _Bigint** _freelist;
    /* 0x50 */ int _cvtlen;
    /* 0x54 */ char* _cvtbuf;
    /* 0x58 */ union {
        struct {
            unsigned int _unused_rand;
            char* _strtok_last;
            char _asctime_buf[26];
            struct tm _localtime_buf;
            int _gamma_signgam;
            /* 0x50 */ unsigned long long _rand_next;
        } _reent;
    } _new;
};

extern struct _reent* _impure_ptr;

#endif
