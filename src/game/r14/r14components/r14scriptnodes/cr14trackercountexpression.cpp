#include "game/r14/r14components/r14scriptnodes/cr14trackercountexpression.h"
#include "engine/libs/vr/cvr.h"
namespace NRadEngine { namespace NRadGame {
void CR14TrackerCountExpression::operator()(SOutput &output, SScriptThread &thread) const {
    output.total = CVR::TrackerCount();
    output.connected = 0;
    for (unsigned __int64 i = 0; i < output.total; ++i) {
        if (CVR::TrackerConnected(i))
            ++output.connected;
    }
}
}}
#include "engine/libs/properties/cpropertylist.h"
#include "engine/libs/nodes/clevel.h"
