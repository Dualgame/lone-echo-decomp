#include "game/r14/r14components/r14scriptnodes/cr14trackertrackingexpression.h"
#include "engine/libs/vr/cvr.h"
namespace NRadEngine { namespace NRadGame {
void CR14TrackerTrackingExpression::operator()(SOutput &output, SScriptThread &thread) const {
    output.output = CVR::TrackerTracking(index) != 0;
}
}}
#include "engine/libs/properties/cpropertylist.h"
#include "engine/libs/nodes/clevel.h"
