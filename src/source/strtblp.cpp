#line 2 "D:\\usr\\RpgUS\\prog\\source\\strtblp.cpp"
#include "source/strtbl.h"

#include "source/strtblp_files.inc"

#ifdef VERSION_JP
STREAMDATA* streamTblp[106] = {
    strTitle1_1Tblp, strTitle1_2Tblp, str0001Tblp, str0090Tblp, str0110Tblp, str0120Tblp,
    str0130Tblp, str0150Tblp, str0240Tblp, str0250Tblp, str0300Tblp, str0301Tblp,
    str0305Tblp, str0350Tblp, str0570Tblp, str0580Tblp, str0610Tblp, str9101Tblp,
    str9102Tblp, strdummyTblp, str9104Tblp, strTitle2_1Tblp, strTitle2_2Tblp, str0695Tblp,
    str0710Tblp, str0770Tblp, str0780Tblp, str0820Tblp, str0880Tblp, str0885Tblp,
    str0932Tblp, str1040Tblp, str1041Tblp, str1050Tblp, str1070Tblp, str1090Tblp,
    str9201Tblp, str9202Tblp, str9203Tblp, str9204Tblp, str9205Tblp, str9206Tblp,
    strdummyTblp, str9301Tblp, str9302Tblp, str9303Tblp, strdummyTblp, str9901Tblp,
    str9902Tblp, str9903Tblp, strTitle3_1Tblp, strTitle3_2Tblp, str1200Tblp, str1210Tblp,
    str1250Tblp, str1280Tblp, str1310Tblp, str1420Tblp, str1430Tblp, str1460Tblp,
    str1492Tblp, str1500Tblp, str1610Tblp, str1620Tblp, str9401Tblp, str9504Tblp,
    str9912Tblp, str9913Tblp, strTitle4_1Tblp, strTitle4_2Tblp, strdummyTblp, strdummyTblp,
    strdummyTblp, strdummyTblp, strdummyTblp, strdummyTblp, strdummyTblp, strdummyTblp,
    strdummyTblp, strdummyTblp, strdummyTblp, str9704Tblp, str9705Tblp, str9802Tblp,
    str9921Tblp, str9922Tblp, str9923Tblp, str9931Tblp, str9932Tblp, str9933Tblp,
    str9934Tblp, str6100Tblp, str7000Tblp, str8000Tblp, str8100Tblp, str8200Tblp,
    str8300Tblp, str8801Tblp, str8802Tblp, str8803Tblp, str8804Tblp, str8805Tblp,
    str8806Tblp, str8807Tblp, str8808Tblp, strdummyTblp,
};
#elif defined(VERSION_KR)
STREAMDATA* streamTblE[140] = {
    strTitle1_1TblK, strTitle1_1TblK, str0001TblK, str0090TblE, str0110TblE, str0120TblE,
    str0130TblE, str0150TblE, str0240TblE, str0250TblE, str0300TblE, str0301TblE,
    str0305TblE, str0350TblE, str0570TblE, str0580TblE, str0610TblE, str9101TblE,
    str9102TblE, strdummyTblE, str9104TblE, strTitle2_1TblK, strTitle2_1TblK, str0695TblE,
    str0710TblE, str0770TblE, str0780TblE, str0820TblE, str0880TblE, str0885TblE,
    str0932TblE, str1040TblE, str1041TblE, str1050TblE, str1070TblE, str1090TblE,
    str9201TblE, str9202TblE, str9203TblE, str9204TblE, str9205TblE, str9206TblE,
    str9207TblE, str9301TblE, str9302TblE, str9303TblE, str9304TblE, strdummyTblE,
    str9902TblE, str9903TblE, strTitle3_1TblK, strTitle3_1TblK, str1195TblE, str1200TblE,
    str1210TblE, str1250TblE, str1270TblE, str1280TblE, str1310TblE, str1420TblE,
    str1430TblE, str1460TblE, str1492TblE, str1500TblE, str1610TblE, str1620TblE,
    str9401TblE, str9402TblE, str9408TblE, str9502TblE, str9503TblE, str9504TblE,
    str9505TblE, str9912TblE, str9913TblE, strTitle4_1TblK, strTitle4_1TblK, str1795TblE,
    str1800TblE, str1930TblE, str1931TblE, str1940TblE, str1980TblE, str2020TblE,
    str2021TblE, str2030TblE, str2031TblE, str2060TblE, str2061TblE, str2062TblE,
    str2063TblE, str2064TblE, str2065TblE, str2070TblE, str2080TblE, str9601TblE,
    str9602TblE, str9603TblE, str9604TblE, str9701TblE, str9702TblE, str9703TblE,
    str9704TblE, str9705TblE, str9706TblE, str9801TblE, str9802TblE, str9824TblE,
    str9922TblE, str9923TblE, str9932TblE, str9934TblE, str6100TblE, str7000TblE,
    str8000TblE, str8100TblE, str8200TblE, str8300TblE, str8801TblE, str8802TblE,
    str8803TblE, str8804TblE, str8805TblE, str8806TblE, str8807TblE, str8808TblE,
    str3001TblE, str3010TblE, str3020TblE, str3030TblE, str3040TblE, str3110TblE,
    str3111TblE, str3200TblE, str3340TblE, str3420TblE, str3430TblE, str3440TblE,
    str3450TblE, strdummyTblE,
};
#else
STREAMDATA* streamTblE[134] = {
    strTitle1_1TblE, strTitle1_2TblE, str0001TblE, str0090TblE,  str0110TblE, str0120TblE, str0130TblE,    str0150TblE,    str0240TblE,  str0250TblE,    str0300TblE,
    str0301TblE,     str0305TblE,     str0350TblE, str0570TblE,  str0580TblE, str0610TblE, str9101TblE,    str9102TblE,    strdummyTblE, str9104TblE,    strTitle2_1Tbl,
    strTitle2_2Tbl,  str0695Tbl,      str0710Tbl,  str0770Tbl,   str0780Tbl,  str0820Tbl,  str0880Tbl,     str0885Tbl,     str0932Tbl,   str1040Tbl,     str1041Tbl,
    str1050Tbl,      str1070Tbl,      str1090Tbl,  str9201Tbl,   str9202Tbl,  str9203Tbl,  str9204Tbl,     str9205Tbl,     str9206Tbl,   str9207Tbl,     str9301Tbl,
    str9302Tbl,      str9303Tbl,      str9304Tbl,  strdummyTblE, str9902Tbl,  str9903Tbl,  strTitle3_1Tbl, strTitle3_2Tbl, str1195Tbl,   str1200Tbl,     str1210Tbl,
    str1250Tbl,      str1270Tbl,      str1280Tbl,  str1310Tbl,   str1420Tbl,  str1430Tbl,  str1460Tbl,     str1492Tbl,     str1500Tbl,   str1610Tbl,     str1620Tbl,
    str9401Tbl,      str9402Tbl,      str9408Tbl,  str9502Tbl,   str9503Tbl,  str9504Tbl,  str9505Tbl,     str9912Tbl,     str9913Tbl,   strTitle4_1Tbl, strTitle4_2Tbl,
    str1795Tbl,      str1800Tbl,      str1930Tbl,  str1940Tbl,   str1980Tbl,  str2020Tbl,  str2030Tbl,     str2031Tbl,     str2060Tbl,   str2061Tbl,     str2062Tbl,
    str2070Tbl,      str9601Tbl,      str9602Tbl,  str9603Tbl,   str9604Tbl,  str9701Tbl,  str9702Tbl,     str9703Tbl,     str9704Tbl,   str9705Tbl,     str9706Tbl,
    str9801Tbl,      str9802Tbl,      str9824Tbl,  str9922Tbl,   str9923Tbl,  str9932Tbl,  str9934Tbl,     str6100TblE,    str7000TblE,  str8000TblE,    str8100TblE,
    str8200TblE,     str8300TblE,     str8801TblE, str8802TblE,  str8803TblE, str8804TblE, str8805TblE,    str8806TblE,    str8807TblE,  str8808TblE,    str3001Tbl,
    str3010Tbl,      str3020Tbl,      str3030Tbl,  str3040Tbl,   str3110Tbl,  str3111Tbl,  str3200Tbl,     str3340Tbl,     str3420Tbl,   str3430Tbl,     str3440Tbl,
    str3450Tbl,      strdummyTblE,
};
#endif
