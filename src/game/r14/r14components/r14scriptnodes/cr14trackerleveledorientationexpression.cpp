#include "game/r14/r14components/r14scriptnodes/cr14trackerleveledorientationexpression.h"
#include "vr/cvr.h"
#include "components/scriptnodes/cactivecheckpointexpression.h"
#include "script/scriptutils.h"
#include "engine/libs/vr/cvr.h"
#include "engine/libs/properties/cpropertylist.h"
#include "engine/libs/nodes/clevel.h"

namespace NRadEngine {
namespace NRadGame {

void CR14TrackerLeveledOrientationExpression::operator()(CR14TrackerLeveledOrientationExpression::SOutput &output, ::NRadEngine::SScriptThread &context) const {
    output.output = CVR::TrackerLeveledOrientation(index);
}

}
}
