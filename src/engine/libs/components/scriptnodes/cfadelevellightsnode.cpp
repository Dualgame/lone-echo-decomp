#include "engine/libs/components/scriptnodes/cfadelevellightsnode.h"
void NRadEngine::CFadeLevelLightsNode::Enter(const ::NRadEngine::SFadeLevelLightsNodeData &) {}

void NRadEngine::CFadeLevelLightsNode::Exit(const ::NRadEngine::SFadeLevelLightsNodeData &) {}

namespace NRadEngine {
unsigned int CFadeLevelLightsNode::Update(const SFadeLevelLightsNodeData &data) {
    CncaGameSpace::MT *gs = GameSpaceMT(data.levelname);
    if (gs)
        gs->DeferredFadeLights(data.setname, data.fadein, data.fadetime);
    return 0;
}
}
