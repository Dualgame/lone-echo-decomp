#include "game/r14/r14components/r14scriptnodes/cr14unlockactivepoinode.h"
#include "game/r14/r14components/cr14dialoguepoics.h"
#include "game/r14/r14utils/cr14damagetypes.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::NRadGame::CR14UnlockActivePOINode::CR14UnlockActivePOINode() {}
namespace NRadEngine { namespace NRadGame {
void CR14UnlockActivePOINode::Enter(const SR14UnlockActivePOINodeData &data) {
    CR14DialoguePOICS::UnlockActivePOI();
}
}}

void NRadEngine::NRadGame::CR14UnlockActivePOINode::Exit(const ::NRadEngine::NRadGame::SR14UnlockActivePOINodeData &) {}
__int64 NRadEngine::NRadGame::CR14UnlockActivePOINode::Update(const ::NRadEngine::NRadGame::SR14UnlockActivePOINodeData &) { return 0; }
