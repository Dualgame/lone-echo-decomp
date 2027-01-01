#include "game/r14/r14components/r14scriptnodes/cr14recalibrateplayernode.h"
#include "game/r14/r14components/cr14playernavcs.h"
#include "game/r14/r14game/cr14game.h"
#include "engine/libs/vr/cvr.h"
#include "engine/libs/essentials/cglobal.h"
#include "game/r14/r14utils/cr14utils.h"
#include "engine/libs/error/errormacros.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::NRadGame::CR14RecalibratePlayerNode::CR14RecalibratePlayerNode() {}
void NRadEngine::NRadGame::CR14RecalibratePlayerNode::Enter(const ::NRadEngine::NRadGame::SR14RecalibratePlayerNodeData &) {}

void NRadEngine::NRadGame::CR14RecalibratePlayerNode::Exit(const ::NRadEngine::NRadGame::SR14RecalibratePlayerNodeData &) {}
namespace NRadEngine { namespace NRadGame {
__int64 CR14RecalibratePlayerNode::Update(const SR14RecalibratePlayerNodeData &) {
    if (CGlobal<CR14Game>(0)->NoVR())
        return 0;
    CComponentHandle<CR14PlayerNavCS> hnav;
    ComponentHandle(hnav, CR14Utils::kActorIDPlayer, kEmptySymbol);
    if (hnav.Valid())
        hnav.ComponentSystem<CR14PlayerNavCS>()->RecalibrateVR(hnav.Component());
    else
        CVR::CalibrateOrigin();
    return 0;
}
}}
