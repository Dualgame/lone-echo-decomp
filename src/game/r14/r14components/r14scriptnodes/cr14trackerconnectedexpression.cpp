#include "game/r14/r14components/r14scriptnodes/cr14trackerconnectedexpression.h"
#include "engine/libs/vr/cvr.h"
namespace NRadEngine { namespace NRadGame {
void CR14TrackerConnectedExpression::operator()(SOutput &output, SScriptThread &thread) const {
    output.output = CVR::TrackerConnected(index) == 1;
}
}}
#include "engine/libs/properties/cpropertylist.h"
#include "engine/libs/nodes/clevel.h"
