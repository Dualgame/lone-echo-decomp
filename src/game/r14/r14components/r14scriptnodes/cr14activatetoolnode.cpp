#include "game/r14/r14components/r14scriptnodes/cr14activatetoolnode.h"
#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/script/scriptutils.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "game/r14/r14components/cr14toolabilitymanagercs.h"
void NRadEngine::NRadGame::CR14ActivateToolNode::Enter(const ::NRadEngine::NRadGame::SR14ActivateToolNodeData &) {}

void NRadEngine::NRadGame::CR14ActivateToolNode::Exit(const ::NRadEngine::NRadGame::SR14ActivateToolNodeData &) {}
namespace NRadEngine { namespace NRadGame {
unsigned int CR14ActivateToolNode::Update(const SR14ActivateToolNodeData& data) {
    CComponentHandle<CR14ToolAbilityManagerCS> hmanager;
    ComponentHandle(hmanager, data.actorname, data.componentname);
    if (hmanager.Valid()) {
        CR14ToolAbilityManagerCS::MT* cs = hmanager.ComponentSystem<CR14ToolAbilityManagerCS>();
        if (data.enable)
            cs->DeferredQueueToolActivation(hmanager.Component(), (EToolAbilities)data.tool, data.state);
        else
            cs->DeferredQueueToolActivation(hmanager.Component(), (EToolAbilities)0, kEmptySymbol);
    } else {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "R14ActivateToolNode couldn't find actor %s, component %s", data.actorname.String(), data.componentname.String()); } while (0);
    }
    return 0;
}
}}
