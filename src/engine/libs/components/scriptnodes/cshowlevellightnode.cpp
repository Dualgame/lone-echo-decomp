#include "engine/libs/components/scriptnodes/cshowlevellightnode.h"
void NRadEngine::CShowLevelLightNode::Enter(const ::NRadEngine::SShowLevelLightNodeData &) {}

void NRadEngine::CShowLevelLightNode::Exit(const ::NRadEngine::SShowLevelLightNodeData &) {}

namespace NRadEngine {
unsigned int CShowLevelLightNode::Update(const SShowLevelLightNodeData &data) {
    CncaGameSpace::MT *gs = GameSpaceMT(data.level);
    if (gs)
        gs->DeferredSetLightEnabled(data.light, data.show, data.hex);
    else
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "~ ShowLevelLightNode can't find gamespace ~\n\tScript:           %s\n\tNode UUID:        %08llx\n\tLevel:            %s\n\tGamespace:        %s\n",
                            context->script->name.String(), context->currentnode, gs->LevelNameStr(), data.level.String()); } while (0);
    return 0;
}
}
