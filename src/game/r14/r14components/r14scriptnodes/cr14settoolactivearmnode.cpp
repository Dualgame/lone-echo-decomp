#include "game/r14/r14components/r14scriptnodes/cr14settoolactivearmnode.h"
#include "game/r14/r14components/cr14toolabilitycs.h"
#include "game/r14/r14utils/cr14utils.h"
#include "engine/libs/error/errormacros.h"
void NRadEngine::NRadGame::CR14SetToolActiveArmNode::Enter(const ::NRadEngine::NRadGame::SR14SetToolActiveArmNodeData &) {}

void NRadEngine::NRadGame::CR14SetToolActiveArmNode::Exit(const ::NRadEngine::NRadGame::SR14SetToolActiveArmNodeData &) {}
namespace NRadEngine { namespace NRadGame {
unsigned int CR14SetToolActiveArmNode::Update(const SR14SetToolActiveArmNodeData &data) {
    CComponentHandle<CR14ToolAbilityCS> htool;
    ComponentHandle(htool, data.actorname, data.componentname);
    if (htool.Valid()) {
        CR14ToolAbilityCS::MT *cs = htool.ComponentSystem<CR14ToolAbilityCS>();
        cs->DeferredSetActiveArm(htool.Component(), data.arm);
    } else
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "CR14SetToolActiveArmNode couldn't find actor '%s', component '%s'", data.actorname.String(), data.componentname.String()); } while (0);
    return 0;
}
}}
