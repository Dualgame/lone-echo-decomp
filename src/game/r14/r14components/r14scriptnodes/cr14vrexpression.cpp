#include "game/r14/r14components/r14scriptnodes/cr14vrexpression.h"
#include "engine/libs/vr/cvr.h"
#include "engine/libs/essentials/safecast.h"
namespace NRadEngine {
void CR14VRExpression::operator()(SOutput &output, SScriptThread &context) const {
    output.applicationvisible = CVR::Visible() ? true : false;
    output.wearingheadset = CVR::WearingHeadset() ? true : false;
    output.headsetconnected = CVR::HeadsetConnected() ? true : false;
    output.trackercount = uint32_(CVR::TrackerCount());
    output.lpos = CVR::LeftHandPos(1);
    output.lori = CVR::LeftHandOrientation(1);
    output.rpos = CVR::RightHandPos(1);
    output.rori = CVR::RightHandOrientation(1);
}
}
#include "engine/libs/properties/cpropertylist.h"
#include "engine/libs/nodes/clevel.h"
