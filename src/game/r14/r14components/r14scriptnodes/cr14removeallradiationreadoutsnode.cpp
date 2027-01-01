#include "game/r14/r14components/r14scriptnodes/cr14removeallradiationreadoutsnode.h"
#include "game/r14/r14game/cr14game.h"
#include "game/r14/r14components/cr14radiationreadoutcs.h"
#include "engine/libs/error/errormacros.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::NRadGame::CR14RemoveAllRadiationReadoutsNode::CR14RemoveAllRadiationReadoutsNode() {}

void NRadEngine::NRadGame::CR14RemoveAllRadiationReadoutsNode::Enter(const ::NRadEngine::NRadGame::SR14RemoveAllRadiationReadoutsNodeData &) {}
void NRadEngine::NRadGame::CR14RemoveAllRadiationReadoutsNode::Exit(const ::NRadEngine::NRadGame::SR14RemoveAllRadiationReadoutsNodeData &) {}

namespace NRadEngine {
__int64 NRadGame::CR14RemoveAllRadiationReadoutsNode::Update(const SR14RemoveAllRadiationReadoutsNodeData &data) {
    CR14RadiationReadoutCS::MT *cs = GameSpaceMT(kEmptySymbol)->GameMT<CR14Game>()->GlobalGameSpaceMT()->FindComponentSystemMT<CR14RadiationReadoutCS>();
    RAD_ASSERT(cs);
    cs->DeferredRemoveAll();
    return 0;
}
}
