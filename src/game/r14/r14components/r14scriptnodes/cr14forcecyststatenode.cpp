#include "game/r14/r14components/r14scriptnodes/cr14forcecyststatenode.h"

#include "engine/libs/essentials/csymbol64.h"
namespace NRadEngine { namespace NRadGame {
static const CSymbol64 kSpaceballStateNames[] = {
    RAD_SYM("Unpowered"),
    RAD_SYM("Powering Up"),
    RAD_SYM("Powering Down"),
    RAD_SYM("Idle"),
    RAD_SYM("Active"),
    RAD_SYM("Agitated"),
    RAD_SYM("Triggered"),
    RAD_SYM("Exploding"),
    RAD_SYM("Decaying"),
    RAD_SYM("Resting"),
    RAD_SYM("Regenerating"),
};
}}
#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/script/scriptutils.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/containers/cfixedstring.h"
#include "game/r14/r14components/cr14spaceballcs.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::NRadGame::CR14ForceCystStateNode::CR14ForceCystStateNode() {}

namespace NRadEngine { namespace NRadGame {
void CR14ForceCystStateNode::Enter(const SR14ForceCystStateNodeData& data) {
    CComponentHandle<CR14SpaceballCS> hspaceball;
    ComponentHandle(hspaceball, data.actorname, data.componentname);
    if (!hspaceball.Valid())
        do {
            CFixedStringT<256> actorname_(data.actorname.String());
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0,
                                    "~ Scriptnode can't find actor/component ~\n\tScript:           %s\n\tNode Type:        %s\n\tNode UUID:        %08llx\n\tTarget Actor:     %s\n\tTarget Component: %s\n",
                                    context->script->name.String(), "CR14ForceCystStateNode", context->currentnode,
                                    actorname_.SubString(actorname_.IndexOf("~~", 1, 0) + 1, (unsigned __int64)-1).Ascii(), data.componentname.String());
            } while (0);
        } while (0);
    else
        for (unsigned int i = 0; i < 11; ++i) {
            if (data.state == kSpaceballStateNames[i])
                hspaceball.ComponentSystem<CR14SpaceballCS>()->DeferredForceState(hspaceball.Component(), (CR14SpaceballCS::ESpaceballState)i, data.lock);
        }
}
}}

void NRadEngine::NRadGame::CR14ForceCystStateNode::Exit(const ::NRadEngine::NRadGame::SR14ForceCystStateNodeData &) {}
unsigned int NRadEngine::NRadGame::CR14ForceCystStateNode::Update(const ::NRadEngine::NRadGame::SR14ForceCystStateNodeData &) { return 0; }
