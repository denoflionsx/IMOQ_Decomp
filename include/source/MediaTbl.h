#ifndef MEDIATBL_H
#define MEDIATBL_H

class StrData {
public:
    /* 0x0 */ char* name;
    /* 0x4 */ char* comment; // two NUL-separated lines
    /* 0x8 */ int StrNum; // stream number; -1 ends the list
}; /* size 0xc */

extern StrData Stream[90];

#endif
