#include <iterator>
#include "source/strtbl.h"

#include "source/strtbl_files.inc"

STREAMDATA* streamTblE[] = {
    strTitle1_1TblE, strTitle1_2TblE, str0001TblE, str0090TblE, str0110TblE, str0120TblE, str0130TblE,
    str0150TblE, str0240TblE, str0250TblE, str0300TblE, str0301TblE, str0305TblE, str0350TblE,
    str0570TblE, str0580TblE, str0610TblE, str9101TblE, str9102TblE, strdummyTblE, str9104TblE,
    strTitle2_1TblE, strTitle2_2TblE, str0695TblE, str0710TblE, str0770TblE, str0780TblE, str0820TblE,
    str0880TblE, str0885TblE, str0932TblE, str1040TblE, str1041TblE, str1050TblE, str1070TblE,
    str1090TblE, str9201TblE, str9202TblE, str9203TblE, str9204TblE, str9205TblE, str9206TblE,
    str9207TblE, str9301TblE, str9302TblE, str9303TblE, str9304TblE, strdummyTblE, str9902TblE,
    str9903TblE, strTitle3_1Tbl, strTitle3_2Tbl, str1195TblE, str1200TblE, str1210TblE, str1250TblE,
    str1270TblE, str1280TblE, str1310TblE, str1420TblE, str1430TblE, str1460TblE, str1492TblE,
    str1500TblE, str1610TblE, str1620TblE, str9401TblE, str9402TblE, str9408TblE, str9502TblE,
    str9503TblE, str9504TblE, str9505TblE, str9912TblE, str9913TblE, strTitle4_1Tbl, strTitle4_2Tbl,
    str1795TblE, str1800TblE, str1930TblE, str1931TblE, str1940TblE, str1980TblE, str2020TblE,
    str2021TblE, str2030TblE, str2031TblE, str2060TblE, str2061TblE, str2062TblE, str2063TblE,
    str2064TblE, str2065TblE, str2070TblE, str2080TblE, str9601TblE, str9602TblE, str9603TblE,
    str9604TblE, str9701TblE, str9702TblE, str9703TblE, str9704TblE, str9705TblE, str9706TblE,
    str9801TblE, str9802TblE, str9824TblE, str9922TblE, str9923TblE, str9932TblE, str9934TblE,
    str6100TblE, str7000TblE, str8000TblE, str8100TblE, str8200TblE, str8300TblE, str8801TblE,
    str8802TblE, str8803TblE, str8804TblE, str8805TblE, str8806TblE, str8807TblE, str8808TblE,
    str3001TblE, str3010TblE, str3020TblE, str3030TblE, str3040TblE, str3110TblE, str3111TblE,
    str3200TblE, str3340TblE, str3420TblE, str3430TblE, str3440TblE, str3450TblE, strdummyTblE,
};

// Japanese-voice tables for the Vol 1/2 streams (banks 6 and 7); 0 where the stream is the same in
// both languages.
STREAMDATA* streamTbl[] = {
    jpV1_strTitle1_1Tbl, jpV1_strTitle1_2Tbl, jpV1_str0001Tbl, jpV1_str0090Tbl, jpV1_str0110Tbl, jpV1_str0120Tbl,
    jpV1_str0130Tbl, jpV1_str0150Tbl, jpV1_str0240Tbl, jpV1_str0250Tbl, jpV1_str0300Tbl, jpV1_str0301Tbl,
    jpV1_str0305Tbl, jpV1_str0350Tbl, jpV1_str0570Tbl, jpV1_str0580Tbl, jpV1_str0610Tbl, jpV1_str9101Tbl,
    jpV1_str9102Tbl, 0, jpV1_str9104Tbl, jpV2_strTitle2_1Tbl, jpV2_strTitle2_2Tbl, jpV2_str0695Tbl, jpV2_str0710Tbl,
    jpV2_str0770Tbl, jpV2_str0780Tbl, jpV2_str0820Tbl, jpV2_str0880Tbl, jpV2_str0885Tbl, jpV2_str0932Tbl,
    jpV2_str1040Tbl, jpV2_str1041Tbl, jpV2_str1050Tbl, jpV2_str1070Tbl, jpV2_str1090Tbl, jpV2_str9201Tbl,
    jpV2_str9202Tbl, jpV2_str9203Tbl, jpV2_str9204Tbl, jpV2_str9205Tbl, jpV2_str9206Tbl, jpV2_str9207Tbl,
    jpV2_str9301Tbl, jpV2_str9302Tbl, jpV2_str9303Tbl, jpV2_str9304Tbl, 0, jpV2_str9902Tbl, jpV2_str9903Tbl, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
};
static_assert(std::size(streamTbl) == std::size(streamTblE));

int ccGetStreamCount()
{
    return static_cast<int>(std::size(streamTblE));
}

STREAMDATA* ccGetStreamData(int code, int voice)
{
    if (code < 0 || code >= ccGetStreamCount()) {
        return 0;
    }
    if (voice == 0 && streamTbl[code]) {
        return streamTbl[code];
    }
    return streamTblE[code];
}

STREAMDATA* ccGetGateHackTown(int town, bool crisis)
{
    static_assert(std::size(str7000TblTownE) == std::size(str7000TblTownCE));
    const int count = (std::ssize(str7000TblTownE) - 1) / 2;
    const auto index = town >= 0 && town < count ? town : 0;
    return (crisis ? str7000TblTownCE : str7000TblTownE) + index * 2;
}

STREAMDATA* ccGetGateHackDestination(int area)
{
    for (const auto& out : str7000Out) {
        if (out.areaNum == area && out.tblNum >= 0 && out.tblNum < (std::ssize(str7000TblAfterE) - 1) / 2) {
            return &str7000TblAfterE[out.tblNum * 2];
        }
    }
    return str7000TblAfterE;
}
