#include "game/r14/r14components/r14scriptnodes/cr14setironmannode.h"
#include "game/r14/r14components/cr14playernavcs.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::NRadGame::CR14SetIronManNode::CR14SetIronManNode() {}
void NRadEngine::NRadGame::CR14SetIronManNode::Enter(const ::NRadEngine::NRadGame::SR14SetIronManNodeData &) {}

void NRadEngine::NRadGame::CR14SetIronManNode::Exit(const ::NRadEngine::NRadGame::SR14SetIronManNodeData &) {}
namespace NRadEngine { namespace NRadGame {

__int64 CR14SetIronManNode::Update(const SR14SetIronManNodeData & data)
{
    SR14IronmanMultipliers current;
    CR14PlayerNavCS::IronManMultipliers(current);

    SR14IronmanMultipliers next;
    next.singlehandmaxvel[0] = data.setmaxvelonehandl ? data.maxvelonehandl : current.singlehandmaxvel[0];
    next.singlehandmaxvel[1] = data.setmaxvelonehandr ? data.maxvelonehandr : current.singlehandmaxvel[1];
    next.doublehandmaxvel[0] = data.setmaxveltwohandl ? data.maxveltwohandl : current.doublehandmaxvel[0];
    next.doublehandmaxvel[1] = data.setmaxveltwohandr ? data.maxveltwohandr : current.doublehandmaxvel[1];
    next.accel[0] = data.setaccell ? data.accell : current.accel[0];
    next.accel[1] = data.setaccelr ? data.accelr : current.accel[1];

    CR14PlayerNavCS::SetIronManMultipliers(next);

    return 0;
}

}}
