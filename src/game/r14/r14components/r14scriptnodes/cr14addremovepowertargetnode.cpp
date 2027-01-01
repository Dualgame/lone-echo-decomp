#include "game/r14/r14components/r14scriptnodes/cr14addremovepowertargetnode.h"
#include "game/r14/r14components/cr14powercs.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::NRadGame::CR14AddRemovePowerTargetNode::CR14AddRemovePowerTargetNode() {}
namespace NRadEngine { namespace NRadGame {
void CR14AddRemovePowerTargetNode::Enter(const SR14AddRemovePowerTargetNodeData &data) {
    CComponentHandle<CR14PowerCS> hsource;
    ComponentHandle(hsource, data.sourceactor, data.sourcecomponent);
    if (!hsource.Valid()) {
        do {
            CFixedStringT<256> actorname_(data.sourceactor.String());
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0,
                                    "~ Scriptnode can't find actor/component ~\n\tScript:           %s\n\tNode Type:        %s\n\tNode UUID:        %08llx\n\tTarget Actor:     %s\n\tTarget Component: %s\n",
                                    context->script->name.String(), "R14AddRemovePowerTargetNode", context->currentnode,
                                    actorname_.SubString(actorname_.IndexOf("~~", 1, 0) + 1, (unsigned __int64)-1).Ascii(), data.sourcecomponent.String());
            } while (0);
        } while (0);
        return;
    }
    CComponentHandle<CR14PowerCS> htarget;
    ComponentHandle(htarget, data.targetactor, data.targetcomponent);
    if (!htarget.Valid()) {
        do {
            CFixedStringT<256> actorname_(data.targetactor.String());
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0,
                                    "~ Scriptnode can't find actor/component ~\n\tScript:           %s\n\tNode Type:        %s\n\tNode UUID:        %08llx\n\tTarget Actor:     %s\n\tTarget Component: %s\n",
                                    context->script->name.String(), "R14AddRemovePowerTargetNode", context->currentnode,
                                    actorname_.SubString(actorname_.IndexOf("~~", 1, 0) + 1, (unsigned __int64)-1).Ascii(), data.targetcomponent.String());
            } while (0);
        } while (0);
        return;
    }
    if (data.add)
        CR14PowerCS::Link(hsource, htarget, (SR14PowerCD::EPowerTargetGroup)data.group, 0);
    else
        CR14PowerCS::Unlink(hsource, htarget, (SR14PowerCD::EPowerTargetGroup)data.group, 0);
}
}}

void NRadEngine::NRadGame::CR14AddRemovePowerTargetNode::Exit(const ::NRadEngine::NRadGame::SR14AddRemovePowerTargetNodeData &) {}
unsigned int NRadEngine::NRadGame::CR14AddRemovePowerTargetNode::Update(const ::NRadEngine::NRadGame::SR14AddRemovePowerTargetNodeData &) { return 0; }
