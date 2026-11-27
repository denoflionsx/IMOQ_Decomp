#ifndef CHARTBL_H
#define CHARTBL_H

class ccSpcParamData;

extern ccSpcParamData charTblVol[4][21];

ccSpcParamData* ccGetCharTbl(int vol);
ccSpcParamData* ccGetCurrentCharTbl();

#endif
