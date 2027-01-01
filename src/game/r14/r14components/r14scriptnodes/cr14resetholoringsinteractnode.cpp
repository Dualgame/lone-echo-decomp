#include "game/r14/r14components/r14scriptnodes/cr14resetholoringsinteractnode.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/game/cncagamespace.h"
#include "game/r14/r14components/cr14holoringsinteractcs.h"
#include "engine/libs/components/cphysicscs.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::NRadGame::CR14ResetHoloRingsInteractNode::CR14ResetHoloRingsInteractNode() {}
void NRadEngine::NRadGame::CR14ResetHoloRingsInteractNode::Enter(const ::NRadEngine::NRadGame::SR14ResetHoloRingsInteractNodeData &) {}

void NRadEngine::NRadGame::CR14ResetHoloRingsInteractNode::Exit(const ::NRadEngine::NRadGame::SR14ResetHoloRingsInteractNodeData &) {}

namespace NRadEngine {
unsigned int NRadGame::CR14ResetHoloRingsInteractNode::Update(const SR14ResetHoloRingsInteractNodeData &data) {
    CComponentHandle<CR14HoloRingsInteractCS> hcomp;
    ComponentHandle(hcomp, data.actorname, data.componentname);
    if (hcomp.Valid()) {
        hcomp.ComponentSystem<CR14HoloRingsInteractCS>()->DeferredReset(hcomp.Component());
    } else
        do {
            NWriteLog::WriteLog(NWriteLog::eError, 0, "R14ResetHoloRingsInteractNode couldn't find actor %s, component %s", data.actorname.String(), data.componentname.String());
        } while (0);
    return 0;
}
}
