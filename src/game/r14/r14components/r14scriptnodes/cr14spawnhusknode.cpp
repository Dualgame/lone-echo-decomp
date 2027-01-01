#include "game/r14/r14components/r14scriptnodes/cr14spawnhusknode.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/error/errormacros.h"
#include "game/r14/r14utils/cr14utils.h"
#include "game/r14/r14components/cr14playernavcs.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::NRadGame::CR14SpawnHuskNode::CR14SpawnHuskNode() {}

namespace NRadEngine {
void NRadGame::CR14SpawnHuskNode::Enter(const SR14SpawnHuskNodeData &data) {
    CComponentHandle<CR14PlayerNavCS> hplayer;
    hplayer.Find(GameSpaceMT(kEmptySymbol), CR14Utils::kActorIDPlayer, kEmptySymbol);
    RAD_ASSERT(hplayer.Valid());
    if (hplayer.Valid())
        hplayer.ComponentSystem<CR14PlayerNavCS>()->DeferredSpawnHusk(hplayer.Component());
}
}

void NRadEngine::NRadGame::CR14SpawnHuskNode::Exit(const ::NRadEngine::NRadGame::SR14SpawnHuskNodeData &) {}
__int64 NRadEngine::NRadGame::CR14SpawnHuskNode::Update(const ::NRadEngine::NRadGame::SR14SpawnHuskNodeData &) { return 0; }
