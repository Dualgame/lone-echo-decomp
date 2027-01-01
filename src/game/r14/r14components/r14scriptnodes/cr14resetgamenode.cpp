#include "game/r14/r14components/r14scriptnodes/cr14resetgamenode.h"
#include "game/r14/r14game/cr14game.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::NRadGame::CR14ResetGameNode::CR14ResetGameNode() {}

void NRadEngine::NRadGame::CR14ResetGameNode::Enter(const ::NRadEngine::NRadGame::SR14ResetGameNodeData &) {}
void NRadEngine::NRadGame::CR14ResetGameNode::Exit(const ::NRadEngine::NRadGame::SR14ResetGameNodeData &) {}

namespace NRadEngine {
unsigned int NRadGame::CR14ResetGameNode::Update(const SR14ResetGameNodeData &data) {
    CGlobal<CR14Game>(nullptr)->RequestReset(data.uselastcheckpoint);
    return 0;
}
}
