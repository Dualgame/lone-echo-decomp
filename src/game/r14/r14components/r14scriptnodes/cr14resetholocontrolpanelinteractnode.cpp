#include "game/r14/r14components/r14scriptnodes/cr14resetholocontrolpanelinteractnode.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/game/cncagamespace.h"
#include "game/r14/r14components/cr14holocontrolpanelinteractcs.h"
#include "engine/libs/components/cphysicscs.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::NRadGame::CR14ResetHoloControlPanelInteractNode::CR14ResetHoloControlPanelInteractNode() {}
void NRadEngine::NRadGame::CR14ResetHoloControlPanelInteractNode::Enter(const ::NRadEngine::NRadGame::SR14ResetHoloControlPanelInteractNodeData &) {}

void NRadEngine::NRadGame::CR14ResetHoloControlPanelInteractNode::Exit(const ::NRadEngine::NRadGame::SR14ResetHoloControlPanelInteractNodeData &) {}

namespace NRadEngine {
unsigned int NRadGame::CR14ResetHoloControlPanelInteractNode::Update(const SR14ResetHoloControlPanelInteractNodeData &data) {
    CComponentHandle<CR14HoloControlPanelInteractCS> hcomp;
    ComponentHandle(hcomp, data.actorname, data.componentname);
    if (hcomp.Valid()) {
        hcomp.ComponentSystem<CR14HoloControlPanelInteractCS>()->DeferredReset(hcomp.Component(), data.fliptarget);
    } else
        do {
            NWriteLog::WriteLog(NWriteLog::eError, 0, "R14ResetHoloControlPanelInteractNode couldn't find actor %s, component %s", data.actorname.String(), data.componentname.String());
        } while (0);
    return 0;
}
}
