#include "game/r14/r14components/r14scriptnodes/cr14setstarintensitynode.h"

#include "game/r14/r14game/cr14game.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::NRadGame::CR14SetStarIntensityNode::CR14SetStarIntensityNode() {}

void NRadEngine::NRadGame::CR14SetStarIntensityNode::Enter(const ::NRadEngine::NRadGame::SR14SetStarIntensityNodeData &) {}
void NRadEngine::NRadGame::CR14SetStarIntensityNode::Exit(const ::NRadEngine::NRadGame::SR14SetStarIntensityNodeData &) {}
namespace NRadEngine {
unsigned int NRadGame::CR14SetStarIntensityNode::Update(const SR14SetStarIntensityNodeData &data) {
    CGlobal<CR14Game>::Instance()->SetStarRenderingIntensity(data.intensity);
    return 0;
}
}
