#include "game/r14/r14components/r14scriptnodes/cr14setobjectivetitlenode.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "game/r14/r14utils/cr14utils.h"
#include "game/r14/r14components/cr14objectivetrackercs.h"
#include "game/r14/r14game/cr14game.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::NRadGame::CR14SetObjectiveTitleNode::CR14SetObjectiveTitleNode() {}

namespace NRadEngine {
void NRadGame::CR14SetObjectiveTitleNode::Enter(const SR14SetObjectiveTitleNodeData &data) {
    CComponentHandle<CR14ObjectiveTrackerCS> htracker;
    htracker.Find(GameSpaceMT(kEmptySymbol)->GameMT<CR14Game>()->GlobalGameSpaceMT(), CR14Utils::kActorIDPlayer, kEmptySymbol);
    if (!htracker.Valid()) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "R14SetObjectiveTitleNode couldn't find objective tracker on the player!"); } while (0);
        return;
    }
    CR14ObjectiveTrackerCS *trackercs = htracker.ComponentSystem<CR14ObjectiveTrackerCS>();
    trackercs->DeferredSetTitleNode(data.objectivename, data.newtitle);
}
}

void NRadEngine::NRadGame::CR14SetObjectiveTitleNode::Exit(const ::NRadEngine::NRadGame::SR14SetObjectiveTitleNodeData &) {}
unsigned int NRadEngine::NRadGame::CR14SetObjectiveTitleNode::Update(const ::NRadEngine::NRadGame::SR14SetObjectiveTitleNodeData &) { return 0; }
