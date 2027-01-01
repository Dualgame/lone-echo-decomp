#include "game/r14/r14components/r14scriptnodes/cr14setholoarcblendernode.h"
#include "game/r14/r14components/cr14holoarcinteractcs.h"
#include "engine/libs/components/cphysicscs.h"
#include "game/r14/r14utils/cr14utils.h"
#include "engine/libs/error/errormacros.h"
void NRadEngine::NRadGame::CR14SetHoloArcBlenderNode::Enter(const ::NRadEngine::NRadGame::SR14SetHoloArcBlenderNodeData &) {}

void NRadEngine::NRadGame::CR14SetHoloArcBlenderNode::Exit(const ::NRadEngine::NRadGame::SR14SetHoloArcBlenderNodeData &) {}
namespace NRadEngine { namespace NRadGame {
unsigned int CR14SetHoloArcBlenderNode::Update(const SR14SetHoloArcBlenderNodeData &data) {
    CComponentHandle<CR14HoloArcInteractCS> hblend;
    ComponentHandle(hblend, data.actorname, data.componentname);
    if (hblend.Valid())
        hblend.ComponentSystem<CR14HoloArcInteractCS>()->DeferredSetBlenderValue(hblend.Component(), data.val);
    else
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "R14SetHoloArcBlenderNode couldn't find actor %s, comp %s", data.actorname.String(), data.componentname.String()); } while (0);
    return 0;
}
}}
