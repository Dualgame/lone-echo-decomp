#include "game/r14/r14components/r14scriptnodes/cr14setplayervelocitynode.h"
#include "game/r14/r14components/cr14playernavcs.h"
#include "game/r14/r14utils/cr14utils.h"
#include "engine/libs/error/errormacros.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::NRadGame::CR14SetPlayerVelocityNode::CR14SetPlayerVelocityNode() {}
namespace NRadEngine { namespace NRadGame {
void CR14SetPlayerVelocityNode::Enter(const SR14SetPlayerVelocityNodeData &data) {
    CComponentHandle<CR14PlayerNavCS> hnav;
    ComponentHandle(hnav, CR14Utils::kActorIDPlayer, kEmptySymbol);
    if (!hnav.Valid()) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "CR14SetPlayerVelocityNode couldn't find playernav."); } while (0);
        return;
    }
    CR14PlayerNavCS::MT *cs = hnav.ComponentSystem<CR14PlayerNavCS>();
    C3Vector velocity = data.velocity;
    cs->DeferredSetVelocity(hnav.Component(), velocity);
}
}}

void NRadEngine::NRadGame::CR14SetPlayerVelocityNode::Exit(const ::NRadEngine::NRadGame::SR14SetPlayerVelocityNodeData &) {}
__int64 NRadEngine::NRadGame::CR14SetPlayerVelocityNode::Update(const ::NRadEngine::NRadGame::SR14SetPlayerVelocityNodeData &) { return 0; }
