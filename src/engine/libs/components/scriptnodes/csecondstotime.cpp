#include "engine/libs/components/scriptnodes/csecondstotime.h"
namespace NRadEngine {
void CSecondsToTime::operator()(SOutput &output, SScriptThread &) const {
    CFixedStringT<16> minstr;
    CFixedStringT<16> secstr;
    CFixedStringT<16> tenthstr;
    CFixedStringT<16> hundredthstr;
    output.value_out = "";
    const float mins = value_in / 60.0f;
    const float secs = value_in - (unsigned __int64)mins * 60.0f;
    const float tenths = (secs - (unsigned __int64)secs) * 10.0f;
    const float hundredths = (tenths - (unsigned __int64)tenths) * 10.0f;
    if (showminutes) {
        minstr.SPrintF("%02llu", (unsigned __int64)mins);
        output.value_out += minstr;
        if (showseconds)
            output.value_out += ":";
    }
    if (showseconds) {
        secstr.SPrintF("%02llu", (unsigned __int64)secs);
        output.value_out += secstr;
        if (showtenths)
            output.value_out += ".";
    }
    if (showtenths) {
        tenthstr.SPrintF("%1llu", (unsigned __int64)tenths);
        output.value_out += tenthstr;
    }
    if (showhundredths) {
        hundredthstr.SPrintF("%1llu", (unsigned __int64)hundredths);
        output.value_out += hundredthstr;
    }
}
}
#include "engine/libs/properties/cpropertylist.h"
#include "engine/libs/nodes/clevel.h"
