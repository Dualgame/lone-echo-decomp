#include "game/r14/r14components/r14scriptnodes/cr14trackerpositionexpression.h"
#include "engine/libs/vr/cvr.h"
namespace NRadEngine { namespace NRadGame {
void CR14TrackerPositionExpression::operator()(SOutput &output, SScriptThread &thread) const {
    output.output = CVR::TrackerPosition(index);
}
}}
#include "engine/libs/properties/cpropertylist.h"
#include "engine/libs/nodes/clevel.h"
