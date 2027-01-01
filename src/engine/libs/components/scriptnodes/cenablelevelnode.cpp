#include "engine/libs/components/scriptnodes/cenablelevelnode.h"
#include "engine/libs/game/cncagame.h"
#include "engine/libs/essentials/csymbol64.h"

NRadEngine::CEnableLevelNode::CEnableLevelNode() {}

namespace NRadEngine {
void CEnableLevelNode::Enter(const SEnableLevelNodeData &data) {
    setlevelenabled = 0;
    nodedata = &data;
    CncaGameMT *game = GameSpaceMT(kEmptySymbol)->GameMT();
    if (game->IsGameSpaceLoading(nodedata->levelname))
        do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "EnableLevel node on script '%s' called for level '%s' but it's not done loading yet.", context->script->name.String(),
                            nodedata->levelname.String()); } while (0);
}
}

void NRadEngine::CEnableLevelNode::Exit(const ::NRadEngine::SEnableLevelNodeData &) {}

namespace NRadEngine {
unsigned int CEnableLevelNode::Update(const SEnableLevelNodeData &) {
    CncaGameMT *game = GameSpaceMT(kEmptySymbol)->GameMT();
    CncaGameSpace::MT *gs = game->GameSpaceMT(nodedata->levelname);
    if (game->IsGameSpaceLoading(nodedata->levelname))
        return 1;
    if (!gs || !gs->Initialized()) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "EnableLevel node on script '%s' called for level '%s', which isn't loaded!", context->script->name.String(),
                            nodedata->levelname.String()); } while (0);
        return 0;
    }
    if (!setlevelenabled)
        RegisterExclusiveUpdate(&CEnableLevelNode::UpdateExclusive, eExclusiveUpdatePriorityNormal);
    return !setlevelenabled;
}
}

namespace NRadEngine {
void CEnableLevelNode::UpdateExclusive() {
    CncaGame *game = GameSpaceMT(kEmptySymbol)->GetST()->Game();
    CncaGameSpace *gs = game->GameSpace(nodedata->levelname);
    setlevelenabled = 1;
    if (nodedata->enable)
        game->EnableGameSpace(gs);
    else
        game->DisableGameSpace(gs);
}
}
