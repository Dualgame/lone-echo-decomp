#include "game/r14/r14components/r14scriptnodes/cr14clearcyststatelocknode.h"
#include "game/r14/r14components/cr14spaceballcs.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::NRadGame::CR14ClearCystStateLockNode::CR14ClearCystStateLockNode() {}
namespace NRadEngine { namespace NRadGame {
void CR14ClearCystStateLockNode::Enter(const SR14ClearCystStateLockNodeData &data) {
    CComponentHandle<CR14SpaceballCS> hspaceball;
    ComponentHandle(hspaceball, data.actorname, data.componentname);
    if (!hspaceball.Valid()) {
        do {
            CFixedStringT<256> actorname_(data.actorname.String());
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0,
                                    "~ Scriptnode can't find actor/component ~\n\tScript:           %s\n\tNode Type:        %s\n\tNode UUID:        %08llx\n\tTarget Actor:     %s\n\tTarget Component: %s\n",
                                    context->script->name.String(), "CR14ClearCystStateLockNode", context->currentnode,
                                    actorname_.SubString(actorname_.IndexOf("~~", 1, 0) + 1, (unsigned __int64)-1).Ascii(), data.componentname.String());
            } while (0);
        } while (0);
        return;
    }
    hspaceball.ComponentSystem<CR14SpaceballCS>()->DeferredClearStateLock(hspaceball.Component());
}
}}

void NRadEngine::NRadGame::CR14ClearCystStateLockNode::Exit(const ::NRadEngine::NRadGame::SR14ClearCystStateLockNodeData &) {}
unsigned int NRadEngine::NRadGame::CR14ClearCystStateLockNode::Update(const ::NRadEngine::NRadGame::SR14ClearCystStateLockNodeData &) { return 0; }
