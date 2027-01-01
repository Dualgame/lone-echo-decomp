#include "game/r14/r14components/r14scriptnodes/cr14forceholdreleasenode.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/logging/writelog.h"
#include "game/r14/r14components/cr14playernavcs.h"
#include "game/r14/r14utils/cr14utils.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::NRadGame::CR14ForceHoldReleaseNode::CR14ForceHoldReleaseNode() {}

namespace NRadEngine { namespace NRadGame {
void CR14ForceHoldReleaseNode::Enter(const SR14ForceHoldReleaseNodeData &data) {
    CComponentHandle<CR14PlayerNavCS> hplayernav;
    ComponentHandle(hplayernav, CR14Utils::kActorIDPlayer, kEmptySymbol);
    if (!hplayernav.Valid()) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "CR14ForceHoldReleaseNode couldn't find playernav."); } while (0);
    } else {
        CR14PlayerNavCS::MT *playernavcs = hplayernav.ComponentSystem<CR14PlayerNavCS>();
        if (data.hand == 0)
            playernavcs->DeferredForceReleaseHeldObject(hplayernav.Component(), eLeftArm, 0);
        else if (data.hand == 1)
            playernavcs->DeferredForceReleaseHeldObject(hplayernav.Component(), eRightArm, 0);
        else if (data.hand == 2)
            playernavcs->DeferredForceReleaseHeldObjects(hplayernav.Component(), 0);
    }
}
}}

void NRadEngine::NRadGame::CR14ForceHoldReleaseNode::Exit(const ::NRadEngine::NRadGame::SR14ForceHoldReleaseNodeData &) {}
__int64 NRadEngine::NRadGame::CR14ForceHoldReleaseNode::Update(const ::NRadEngine::NRadGame::SR14ForceHoldReleaseNodeData &) { return 0; }
