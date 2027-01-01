#include "engine/libs/components/scriptnodes/csetlevellightintensitynode.h"
void NRadEngine::CSetLevelLightIntensityNode::Enter(const ::NRadEngine::SSetLevelLightIntensityNodeData &) {}

void NRadEngine::CSetLevelLightIntensityNode::Exit(const ::NRadEngine::SSetLevelLightIntensityNodeData &) {}

namespace NRadEngine {
unsigned int CSetLevelLightIntensityNode::Update(const SSetLevelLightIntensityNodeData &data) {
    CncaGameSpace::MT *gs = GameSpaceMT(data.level);
    if (gs)
        gs->DeferredSetLightIntensity(data.light, data.intensity, data.hex);
    else
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "~ SetLevelLightIntensityNode can't find gamespace ~\n\tScript:           %s\n\tNode UUID:        %08llx\n\tGamespace:        %s\n",
                            context->script->name.String(), context->currentnode, data.level.String()); } while (0);
    return 0;
}
}
