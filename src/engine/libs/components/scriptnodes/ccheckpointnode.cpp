#include "engine/libs/components/scriptnodes/ccheckpointnode.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/ccheckpointcs.h"
#include "engine/libs/game/cncagame.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::CCheckpointNode::CCheckpointNode() {}

namespace NRadEngine {
void CCheckpointNode::Enter(const SCheckpointNodeData &data) {
    CComponentHandle<CCheckpointCS> hcheckpoint(GameSpaceMT(kEmptySymbol), data.actor, data.checkpoint);
    if (hcheckpoint.Valid())
        hcheckpoint.GamespaceMT()->SetActiveCheckpoint(data.checkpoint);
    else
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "CheckpointNode couldn't find actor %s, checkpoint %s", data.actor.String(), data.checkpoint.String()); } while (0);
}
}

void NRadEngine::CCheckpointNode::Exit(const ::NRadEngine::SCheckpointNodeData &) {}
unsigned int NRadEngine::CCheckpointNode::Update(const ::NRadEngine::SCheckpointNodeData &) { return 0; }
