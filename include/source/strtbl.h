#line 2 "D:\\usr\\RpgUS\\prog\\source\\strtbl.h"
#ifndef STRTBL_H
#define STRTBL_H

class STREAMDATA {
public:
    /* 0x00 */ char* name;
    /* 0x04 */ int ofs;
    /* 0x08 */ int size;
    /* 0x0C */ signed short type;
    /* 0x0E */ signed short flag;
    /* 0x10 */ unsigned int gzip; // Decompressed size
}; /* size 0x14 */
typedef char check_size_STREAMDATA[sizeof(STREAMDATA) == 0x14 ? 1 : -1];

class ccGateHackOut {
public:
    /* 0x00 */ signed short areaNum;
    /* 0x02 */ signed short tblNum;
}; /* size 0x4 */

extern STREAMDATA str7000TblPre[];
extern STREAMDATA str7000TblTown[];
extern STREAMDATA str7000TblTownC[];
extern STREAMDATA str7000TblAfter[];
extern STREAMDATA* streamTbl[];
extern ccGateHackOut str7000Out[];
extern STREAMDATA str7000TblPreE[];
extern STREAMDATA str7000TblTownE[];
extern STREAMDATA str7000TblTownCE[];
extern STREAMDATA str7000TblAfterE[];
extern STREAMDATA* streamTblE[];

#endif
