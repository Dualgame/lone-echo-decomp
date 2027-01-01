#include "game/r14/r14components/r14scriptnodes/cr14lockactivepoinode.h"
#include "game/r14/r14components/cr14dialoguepoics.h"
#include "game/r14/r14utils/cr14damagetypes.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::NRadGame::CR14LockActivePOINode::CR14LockActivePOINode() {}
namespace NRadEngine { namespace NRadGame {
void CR14LockActivePOINode::Enter(const SR14LockActivePOINodeData &data) {
    CR14DialoguePOICS::LockActivePOI();
}
}}

void NRadEngine::NRadGame::CR14LockActivePOINode::Exit(const ::NRadEngine::NRadGame::SR14LockActivePOINodeData &) {}
__int64 NRadEngine::NRadGame::CR14LockActivePOINode::Update(const ::NRadEngine::NRadGame::SR14LockActivePOINodeData &) { return 0; }
