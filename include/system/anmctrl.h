#ifndef ANMCTRL_H
#define ANMCTRL_H

class ccAnmIndex;

// Animation control blocks are read from CCS frame data; each type has a fixed
// value form (flag 1) and a keyed linear form (flag 2) with matching work areas.
class ccAnmCtrl {
public:
    /* 0x00 */ unsigned short ccstag;
}; /* size 0x2 */

class ccAnmCtrlWork {
public:
    /* 0x00 */ ccAnmCtrlWork* next;
    /* 0x04 */ ccAnmCtrl* ctrl;
    /* 0x08 */ ccAnmIndex* anmIndex;
} __attribute__((aligned(16))); /* size 0x10 */

class ccAnmIndexCntTbl {
public:
    /* 0x00 */ unsigned int lcnum;
    /* 0x04 */ ccAnmCtrl* ctrl;
}; /* size 0x8 */

class ccAnmCtrlColorFix {
public:
    /* 0x00 */ unsigned int val;
}; /* size 0x4 */

class ccAnmCtrlColorFixWork {
public:
    /* 0x00 */ unsigned int val;
} __attribute__((aligned(16))); /* size 0x10 */

class ccAnmCtrlColorLinerKey {
public:
    /* 0x00 */ unsigned int time;
    /* 0x04 */ unsigned int val;
}; /* size 0x8 */

class ccAnmCtrlColorLiner {
public:
    /* 0x00 */ unsigned int keyNum;
    /* 0x04 */ ccAnmCtrlColorLinerKey keyTbl[0];
}; /* size 0x4 */

class ccAnmCtrlColorLinerWork {
public:
    /* 0x00 */ unsigned int val;
    /* 0x04 */ unsigned int fcnt;
    /* 0x08 */ ccAnmCtrlColorLinerKey* key;
} __attribute__((aligned(16))); /* size 0x10 */

class ccAnmCtrlFloatFix {
public:
    /* 0x00 */ float val;
}; /* size 0x4 */

class ccAnmCtrlFloatFixWork {
public:
    /* 0x00 */ float val;
} __attribute__((aligned(16))); /* size 0x10 */

class ccAnmCtrlFloatLinerKey {
public:
    /* 0x00 */ unsigned int time;
    /* 0x04 */ float val;
}; /* size 0x8 */

class ccAnmCtrlFloatLiner {
public:
    /* 0x00 */ unsigned int keyNum;
    /* 0x04 */ ccAnmCtrlFloatLinerKey keyTbl[0];
}; /* size 0x4 */

class ccAnmCtrlFloatLinerWork {
public:
    /* 0x00 */ float val;
    /* 0x04 */ unsigned int fcnt;
    /* 0x08 */ ccAnmCtrlFloatLinerKey* key;
} __attribute__((aligned(16))); /* size 0x10 */

class ccAnmCtrlFVec3Fix {
public:
    /* 0x00 */ float x;
    /* 0x04 */ float y;
    /* 0x08 */ float z;
}; /* size 0xc */

class ccAnmCtrlFVec3FixWork {
public:
    /* 0x00 */ ccAnmCtrlFVec3Fix* fix;
} __attribute__((aligned(16))); /* size 0x10 */

class ccAnmCtrlFVec3LinerKey {
public:
    /* 0x00 */ unsigned int time;
    /* 0x04 */ float x;
    /* 0x08 */ float y;
    /* 0x0C */ float z;
}; /* size 0x10 */

class ccAnmCtrlFVec3Liner {
public:
    /* 0x00 */ unsigned int keyNum;
    /* 0x04 */ ccAnmCtrlFVec3LinerKey keyTbl[0];
}; /* size 0x4 */

class ccAnmCtrlFVec3LinerWork {
public:
    /* 0x00 */ float x;
    /* 0x04 */ float y;
    /* 0x08 */ float z;
    /* 0x0C */ unsigned int fcnt;
    /* 0x10 */ ccAnmCtrlFVec3LinerKey* key;
} __attribute__((aligned(16))); /* size 0x20 */

// Fixed rotations are stored in degrees.
class ccAnmCtrlRotFix {
public:
    /* 0x00 */ float vec[4];
}; /* size 0x10 */

class ccAnmCtrlRotFixWork {
public:
    /* 0x00 */ float mat[4][4] __attribute__((aligned(16)));
}; /* size 0x40 */

class ccAnmCtrlRotLinerKey {
public:
    /* 0x00 */ float axis[4] __attribute__((aligned(16)));
    /* 0x10 */ unsigned int time;
}; /* size 0x20 */

class ccAnmCtrlRotLiner {
public:
    /* 0x00 */ unsigned int keyNum;
    /* 0x10 */ float mat[4][4] __attribute__((aligned(16)));
    /* 0x50 */ ccAnmCtrlRotLinerKey keyTbl[0];
}; /* size 0x50 */

class ccAnmCtrlRotLinerWork {
public:
    /* 0x00 */ float mat[4][4] __attribute__((aligned(16)));
    /* 0x40 */ unsigned int fcnt;
    /* 0x44 */ ccAnmCtrlRotLinerKey* key;
}; /* size 0x50 */

#endif
