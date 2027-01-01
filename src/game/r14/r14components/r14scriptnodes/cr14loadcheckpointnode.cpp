#include "game/r14/r14components/r14scriptnodes/cr14loadcheckpointnode.h"
#include "game/r14/r14game/cr14game.h"
#include "engine/libs/essentials/cglobal.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::NRadGame::CR14LoadCheckpointNode::CR14LoadCheckpointNode() {}

void NRadEngine::NRadGame::CR14LoadCheckpointNode::Enter(const ::NRadEngine::NRadGame::SR14LoadCheckpointNodeData &) {}
void NRadEngine::NRadGame::CR14LoadCheckpointNode::Exit(const ::NRadEngine::NRadGame::SR14LoadCheckpointNodeData &) {}
namespace NRadEngine { namespace NRadGame {
__int64 CR14LoadCheckpointNode::Update(const SR14LoadCheckpointNodeData &data) {
    CGlobal<CR14Game>::Instance()->LoadCheckpoint(data.level, data.checkpoint);
    return 0;
}
}}
