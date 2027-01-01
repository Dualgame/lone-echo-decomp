#include "engine/libs/components/scriptnodes/csetlevellightcolornode.h"
void NRadEngine::CSetLevelLightColorNode::Enter(const ::NRadEngine::SSetLevelLightColorNodeData &) {}

void NRadEngine::CSetLevelLightColorNode::Exit(const ::NRadEngine::SSetLevelLightColorNodeData &) {}

namespace NRadEngine {
unsigned int CSetLevelLightColorNode::Update(const SSetLevelLightColorNodeData &data) {
    CncaGameSpace::MT *gs = GameSpaceMT(data.level);
    if (gs)
        gs->DeferredSetLightColor(data.light, C3Vector(data.r, data.g, data.b), data.hex);
    else
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "~ SetLevelLightColorNode can't find gamespace ~\n\tScript:           %s\n\tNode UUID:        %08llx\n\tGamespace:        %s\n",
                            context->script->name.String(), context->currentnode, data.level.String()); } while (0);
    return 0;
}
}
