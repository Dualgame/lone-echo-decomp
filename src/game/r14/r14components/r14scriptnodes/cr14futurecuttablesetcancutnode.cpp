#include "game/r14/r14components/r14scriptnodes/cr14futurecuttablesetcancutnode.h"
#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/script/scriptutils.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/containers/cfixedstring.h"
#include "game/r14/r14components/cr14futurecuttablecs.h"
#include "engine/libs/components/cphysicscs.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::NRadGame::CR14FutureCuttableSetCanCutNode::CR14FutureCuttableSetCanCutNode() {}

namespace NRadEngine { namespace NRadGame {
void CR14FutureCuttableSetCanCutNode::Enter(const SR14FutureCuttableSetCanCutNodeData& data) {
    CComponentHandle<CR14FutureCuttableCS> hcuttable;
    ComponentHandle(hcuttable, data.actor, data.component);
    if (!hcuttable.Valid())
        do {
            CFixedStringT<256> actorname_(data.actor.String());
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0,
                                    "~ Scriptnode can't find actor/component ~\n\tScript:           %s\n\tNode Type:        %s\n\tNode UUID:        %08llx\n\tTarget Actor:     %s\n\tTarget Component: %s\n",
                                    context->script->name.String(), "R14FutureCuttableSetCanCutNode", context->currentnode,
                                    actorname_.SubString(actorname_.IndexOf("~~", 1, 0) + 1, (unsigned __int64)-1).Ascii(), data.component.String());
            } while (0);
        } while (0);
    else {
        CR14FutureCuttableCS::MT* cs = hcuttable.ComponentSystem<CR14FutureCuttableCS>();
        cs->DeferredSetCanCut(hcuttable.Component(), data.cancut);
    }
}
}}

void NRadEngine::NRadGame::CR14FutureCuttableSetCanCutNode::Exit(const ::NRadEngine::NRadGame::SR14FutureCuttableSetCanCutNodeData &) {}
unsigned int NRadEngine::NRadGame::CR14FutureCuttableSetCanCutNode::Update(const ::NRadEngine::NRadGame::SR14FutureCuttableSetCanCutNodeData &) { return 0; }
