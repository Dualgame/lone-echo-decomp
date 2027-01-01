#include "game/r14/r14components/r14scriptnodes/cr14headsetconnectedexpression.h"
#include "engine/libs/vr/cvr.h"
namespace NRadEngine { namespace NRadGame {
void CR14HeadsetConnectedExpression::operator()(SOutput &output, SScriptThread &thread) const {
    output.output = CVR::HeadsetConnected() != 0;
}
}}
#include "engine/libs/properties/cpropertylist.h"
#include "engine/libs/nodes/clevel.h"
