#include "game/r14/r14components/r14scriptnodes/cr14touchconnectedexpression.h"
#include "engine/libs/vr/cvr.h"
namespace NRadEngine { namespace NRadGame {
void CR14TouchConnectedExpression::operator()(SOutput &output, SScriptThread &thread) const {
    if (index == 0)
        output.output = CVR::LeftTouchConnected() != 0;
    else if (index == 1)
        output.output = CVR::RightTouchConnected() != 0;
    else
        output.output = false;
}
}}
#include "engine/libs/properties/cpropertylist.h"
#include "engine/libs/nodes/clevel.h"
