#include "game/r14/r14components/r14scriptnodes/cr14registercinobjectivenode.h"
#include "engine/libs/crypt/crypt.h"
#include "engine/libs/netservice/nstypes.h"
#include "game/r14net/r14netcommon/r14netconfig.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "game/r14/r14utils/cr14utils.h"
#include "game/r14/r14components/cr14objectivetrackercs.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::NRadGame::CR14RegisterCinObjectiveNode::CR14RegisterCinObjectiveNode() {}

namespace NRadEngine {
void NRadGame::CR14RegisterCinObjectiveNode::Enter(const SR14RegisterCinObjectiveNodeData &data) {
    CComponentHandle<CR14ObjectiveTrackerCS> htracker;
    htracker.Find(GameSpaceMT(kEmptySymbol), CR14Utils::kActorIDPlayer, kEmptySymbol);
    if (!htracker.Valid()) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "R14RegisterCinObjectiveNode couldn't find objective tracker on the player!"); } while (0);
        return;
    }
    CR14ObjectiveTrackerCS::MT *trackercs = htracker.ComponentSystem<CR14ObjectiveTrackerCS>();
    CFixedTable<CSymbol64, 10> playdependencies;
    for (unsigned __int64 i = 0, n = data.playdependencies.Used(); i < n; ++i)
        playdependencies.Grow(data.playdependencies[i].objectivename);
    CFixedTable<CSymbol64, 10> interruptobjs;
    for (unsigned __int64 i = 0, n = data.interruptobjs.Used(); i < n; ++i)
        interruptobjs.Grow(data.interruptobjs[i].objectivename);
    trackercs->GetST()->RegisterCinematicObjective(data.objectivename, data.playrequiresnode, data.playrequiresexpression, playdependencies,
                                                   data.nodecaninterrupt, interruptobjs);
}
}

void NRadEngine::NRadGame::CR14RegisterCinObjectiveNode::Exit(const ::NRadEngine::NRadGame::SR14RegisterCinObjectiveNodeData &) {}
unsigned int NRadEngine::NRadGame::CR14RegisterCinObjectiveNode::Update(const ::NRadEngine::NRadGame::SR14RegisterCinObjectiveNodeData &) { return 0; }
