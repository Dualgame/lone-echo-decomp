#include "game/r14/r14components/r14scriptnodes/cr14setholoholdblendernodenode.h"
#include "game/r14/r14components/cr14holoholdinteractcs.h"
#include "engine/libs/components/cphysicscs.h"
#include "game/r14/r14utils/cr14utils.h"
#include "engine/libs/error/errormacros.h"
void NRadEngine::NRadGame::CR14SetHoloHoldBlenderNodeNode::Enter(const ::NRadEngine::NRadGame::SR14SetHoloHoldBlenderNodeNodeData &) {}

void NRadEngine::NRadGame::CR14SetHoloHoldBlenderNodeNode::Exit(const ::NRadEngine::NRadGame::SR14SetHoloHoldBlenderNodeNodeData &) {}
namespace NRadEngine { namespace NRadGame {
unsigned int CR14SetHoloHoldBlenderNodeNode::Update(const SR14SetHoloHoldBlenderNodeNodeData &data) {
    CComponentHandle<CR14HoloHoldInteractCS> hblend;
    ComponentHandle(hblend, data.actorname, data.componentname);
    if (hblend.Valid())
        hblend.ComponentSystem<CR14HoloHoldInteractCS>()->DeferredSetBlenderValue(hblend.Component(), data.val);
    else
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "R14SetHoloHoldBlenderNode couldn't find actor %s, comp %s", data.actorname.String(), data.componentname.String()); } while (0);
    return 0;
}
}}
