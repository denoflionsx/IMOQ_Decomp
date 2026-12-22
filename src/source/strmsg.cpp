#include <span>
#include "source/message.h"
#include <iterator>

#include "source/strmsg_text.inc"

ccEvMsgData* evStrMsgTbl[] = {
    0, 0, 0, strMsg0090, strMsg0110, strMsg0120, 0, strMsg0150,
    strMsg0240, strMsg0250, strMsg0300, strMsg0301, strMsg0305, strMsg0350, strMsg0570, strMsg0580,
    strMsg0610, 0, 0, 0, 0, 0, 0, 0,
    0, strMsg0770, strMsg0780, strMsg0820, strMsg0880, strMsg0885, strMsg0932, strMsg1040,
    strMsg1041, strMsg1050, strMsg1070, strMsg1090, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, strMsg1210, strMsg1250,
    strMsg1270, strMsg1280, strMsg1310, strMsg1420, strMsg1430, strMsg1460, strMsg1492, strMsg1500,
    strMsg1610, strMsg1620, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, strMsg1800, strMsg1930,
    strMsg1931, strMsg1940, strMsg1980, strMsg2020, strMsg2021, strMsg2030, strMsg2031, strMsg2060,
    strMsg2061, strMsg2062, strMsg2063, strMsg2064, strMsg2065, strMsg2070, strMsg2080, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, strMsg3001, 0,
    0, 0, 0, strMsg3110, strMsg3111, strMsg3200, strMsg3340, strMsg3420,
    strMsg3430, strMsg3440, strMsg3450, 0,
};

ccEvMsgData* evStrMsgTblp[] = {
    0, 0, 0, strMsg0090p, strMsg0110p, strMsg0120p, 0, strMsg0150p,
    strMsg0240p, strMsg0250p, strMsg0300p, strMsg0301p, strMsg0305p, strMsg0350p, strMsg0570p, strMsg0580p,
    strMsg0610p, 0, 0, 0, 0, 0, 0, 0,
    0, strMsg0770p, strMsg0780p, strMsg0820p, strMsg0880p, strMsg0885p, strMsg0932p, strMsg1040p,
    strMsg1041p, strMsg1050p, strMsg1070p, strMsg1090p, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, strMsg1210p, strMsg1250p,
    strMsg1270p, strMsg1280p, strMsg1310p, strMsg1420p, strMsg1430p, strMsg1460p, strMsg1492p, strMsg1500p,
    strMsg1610p, strMsg1620p, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, strMsg1800p, strMsg1930p,
    strMsg1931p, strMsg1940p, strMsg1980p, strMsg2020p, strMsg2021p, strMsg2030p, strMsg2031p, strMsg2060p,
    strMsg2061p, strMsg2062p, strMsg2063p, strMsg2064p, strMsg2065p, strMsg2070p, strMsg2080p, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, strMsg3001, 0,
    0, 0, 0, strMsg3110, strMsg3111, strMsg3200, strMsg3340, strMsg3420,
    strMsg3430, strMsg3440, strMsg3450, 0,
};

ccEvMsgData* ccGetStreamMessages(int code, bool parody)
{
    const std::span<ccEvMsgData*> tracks = parody ? std::span<ccEvMsgData*>(evStrMsgTblp) : std::span<ccEvMsgData*>(evStrMsgTbl);
    return code >= 0 && code < std::ssize(tracks) ? tracks[code] : nullptr;
}
