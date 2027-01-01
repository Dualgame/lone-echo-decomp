#include "game/r14/r14components/r14scriptnodes/cr14trackerleveledpositionexpression.h"
#include "engine/libs/vr/cvr.h"
namespace NRadEngine { namespace NRadGame {
void CR14TrackerLeveledPositionExpression::operator()(SOutput &output, SScriptThread &thread) const {
    output.output = CVR::TrackerLeveledPosition(index);
}
}}
#include "engine/libs/properties/cpropertylist.h"
#include "engine/libs/nodes/clevel.h"
