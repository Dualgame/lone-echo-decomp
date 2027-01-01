#include "game/r14/r14components/r14scriptnodes/cr14setlevelvisiblenode.h"
#include "engine/libs/game/cncagamespace.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::NRadGame::CR14SetLevelVisibleNode::CR14SetLevelVisibleNode() {}

namespace NRadEngine {
void NRadGame::CR14SetLevelVisibleNode::Enter(const SR14SetLevelVisibleNodeData &data) {
    for (unsigned __int64 ilevel = 0; ilevel < data.levels.Used(); ++ilevel) {
        const SShowLevelDesc &desc = data.levels[ilevel];
        CncaGameSpace::MT *gs = GameSpaceMT(desc.levelname);
        if (!gs) {
            do { NWriteLog::WriteLog(NWriteLog::eError, 0,
                                "~ CR14SetLevelVisibleNode can't find specified level ~\n\tScript:           %s\n\tNode UUID:        %08llx\n\tLevel:            %s\n\tShow:             %s\n",
                                context->script->name.String(), context->currentnode, desc.levelname.String(), desc.show ? "True" : "False"); } while (0);
        } else {
            gs->DeferredSetVisible(desc.show);
        }
    }
}
}

void NRadEngine::NRadGame::CR14SetLevelVisibleNode::Exit(const ::NRadEngine::NRadGame::SR14SetLevelVisibleNodeData &) {}
__int64 NRadEngine::NRadGame::CR14SetLevelVisibleNode::Update(const ::NRadEngine::NRadGame::SR14SetLevelVisibleNodeData &) { return 0; }
