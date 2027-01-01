#include "engine/libs/components/scriptnodes/csetlevellightattenuationnode.h"
void NRadEngine::CSetLevelLightAttenuationNode::Enter(const ::NRadEngine::SSetLevelLightAttenuationNodeData &) {}

void NRadEngine::CSetLevelLightAttenuationNode::Exit(const ::NRadEngine::SSetLevelLightAttenuationNodeData &) {}

namespace NRadEngine {
unsigned int CSetLevelLightAttenuationNode::Update(const SSetLevelLightAttenuationNodeData &data) {
    CncaGameSpace::MT *gs = GameSpaceMT(data.level);
    if (gs)
        gs->DeferredSetLightAttenuation(data.light, data.attenuation, data.hex);
    else
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "~ SetLevelLightAttenuationNode can't find gamespace ~\n\tScript:           %s\n\tNode UUID:        %08llx\n\tGamespace:        %s\n",
                            context->script->name.String(), context->currentnode, data.level.String()); } while (0);
    return 0;
}
}
