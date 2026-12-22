#line 2 "D:\\usr\\RpgUS\\prog\\source\\strtblp.cpp"
#include "source/strtbl.h"

#include "source/strtblp_files.inc"

#ifdef VERSION_JP
STREAMDATA* streamTblp[134] = {
    strTitle1_1Tblp, strTitle1_2Tblp, str0001Tblp, str0090Tblp, str0110Tblp, str0120Tblp,
    str0130Tblp, str0150Tblp, str0240Tblp, str0250Tblp, str0300Tblp, str0301Tblp,
    str0305Tblp, str0350Tblp, str0570Tblp, str0580Tblp, str0610Tblp, str9101Tblp,
    str9102Tblp, strdummyTblp, str9104Tblp, strTitle2_1Tblp, strTitle2_2Tblp, str0695Tblp,
    str0710Tblp, str0770Tblp, str0780Tblp, str0820Tblp, str0880Tblp, str0885Tblp,
    str0932Tblp, str1040Tblp, str1041Tblp, str1050Tblp, str1070Tblp, str1090Tblp,
    str9201Tblp, str9202Tblp, str9203Tblp, str9204Tblp, str9205Tblp, str9206Tblp,
    str9207Tblp, str9301Tblp, str9302Tblp, str9303Tblp, str9304Tblp, strdummyTblp,
    str9902Tblp, str9903Tblp, strTitle3_1Tblp, strTitle3_2Tblp, str1195Tblp, str1200Tblp,
    str1210Tblp, str1250Tblp, str1270Tblp, str1280Tblp, str1310Tblp, str1420Tblp,
    str1430Tblp, str1460Tblp, str1492Tblp, str1500Tblp, str1610Tblp, str1620Tblp,
    str9401Tblp, str9402Tblp, str9408Tblp, str9502Tblp, str9503Tblp, str9504Tblp,
    str9505Tblp, str9912Tblp, str9913Tblp, strTitle4_1Tblp, strTitle4_2Tblp, str1795Tblp,
    str1800Tblp, str1930Tblp, str1940Tblp, str1980Tblp, str2020Tblp, str2030Tblp,
    str2031Tblp, str2060Tblp, str2061Tblp, str2062Tblp, str2070Tblp, str9601Tblp,
    str9602Tblp, str9603Tblp, str9604Tblp, str9701Tblp, str9702Tblp, str9703Tblp,
    str9704Tblp, str9705Tblp, str9706Tblp, str9801Tblp, str9802Tblp, str9824Tblp,
    str9922Tblp, str9923Tblp, str9932Tblp, str9934Tblp, str6100Tbl, str7000Tbl,
    str8000Tbl, str8100Tbl, str8200Tbl, str8300Tbl, str8801Tbl, str8802Tbl,
    str8803Tbl, str8804Tbl, str8805Tbl, str8806Tbl, str8807Tbl, str8808Tbl,
    str3001Tbl, str3010Tbl, str3020Tbl, str3030Tbl, str3040Tbl, str3110Tbl,
    str3111Tbl, str3200Tbl, str3340Tbl, str3420Tbl, str3430Tbl, str3440Tbl,
    str3450Tbl, strdummyTblp,
};
#else
STREAMDATA* streamTblE[140] = {
    strTitle1_1TblE, strTitle1_2TblE, str0001TblE, str0090TblE,  str0110TblE,  str0120TblE, str0130TblE,    str0150TblE,    str0240TblE,  str0250TblE,    str0300TblE,
    str0301TblE,     str0305TblE,     str0350TblE, str0570TblE,  str0580TblE,  str0610TblE, str9101TblE,    str9102TblE,    strdummyTblE, str9104TblE,    strTitle2_1TblE,
    strTitle2_2TblE, str0695TblE,     str0710TblE, str0770TblE,  str0780TblE,  str0820TblE, str0880TblE,    str0885TblE,    str0932TblE,  str1040TblE,    str1041TblE,
    str1050TblE,     str1070TblE,     str1090TblE, str9201TblE,  str9202TblE,  str9203TblE, str9204TblE,    str9205TblE,    str9206TblE,  str9207TblE,    str9301TblE,
    str9302TblE,     str9303TblE,     str9304TblE, strdummyTblE, str9902TblE,  str9903TblE, strTitle3_1Tbl, strTitle3_2Tbl, str1195Tbl,   str1200Tbl,     str1210Tbl,
    str1250Tbl,      str1270Tbl,      str1280Tbl,  str1310Tbl,   str1420Tbl,   str1430Tbl,  str1460Tbl,     str1492Tbl,     str1500Tbl,   str1610Tbl,     str1620Tbl,
    str9401Tbl,      str9402Tbl,      str9408Tbl,  str9502Tbl,   str9503Tbl,   str9504Tbl,  str9505Tbl,     str9912Tbl,     str9913Tbl,   strTitle4_1Tbl, strTitle4_2Tbl,
    str1795Tbl,      str1800Tbl,      str1930Tbl,  str1931Tbl,   str1940Tbl,   str1980Tbl,  str2020Tbl,     str2021Tbl,     str2030Tbl,   str2031Tbl,     str2060Tbl,
    str2061Tbl,      str2062Tbl,      str2063Tbl,  str2064Tbl,   str2065Tbl, str2070Tbl,  str2080Tbl,     str9601Tbl,     str9602Tbl,   str9603Tbl,     str9604Tbl,
    str9701Tbl,      str9702Tbl,      str9703Tbl,  str9704Tbl,   str9705Tbl,   str9706Tbl,  str9801Tbl,     str9802Tbl,     str9824Tbl,   str9922Tbl,     str9923Tbl,
    str9932Tbl,      str9934Tbl,      str6100TblE, str7000TblE,  str8000TblE,  str8100TblE, str8200TblE,    str8300TblE,    str8801TblE,  str8802TblE,    str8803TblE,
    str8804TblE,     str8805TblE,     str8806TblE, str8807TblE,  str8808TblE,  str3001Tbl,  str3010TblE,    str3020TblE,    str3030TblE,  str3040TblE,    str3110Tbl,
    str3111Tbl,      str3200Tbl,      str3340Tbl,  str3420Tbl,   str3430Tbl,   str3440Tbl,  str3450Tbl,     strdummyTblE,
};
#endif
