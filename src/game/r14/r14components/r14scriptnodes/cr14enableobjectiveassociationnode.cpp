#include "game/r14/r14components/r14scriptnodes/cr14enableobjectiveassociationnode.h"
#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/script/scriptutils.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/containers/cfixedstring.h"
#include "game/r14/r14components/cr14standardpoics.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::NRadGame::CR14EnableObjectiveAssociationNode::CR14EnableObjectiveAssociationNode() {}

namespace NRadEngine { namespace NRadGame {
void CR14EnableObjectiveAssociationNode::Enter(const SR14EnableObjectiveAssociationNodeData& data) {
    CComponentHandle<CR14StandardPOICS> hpoi;
    ComponentHandle(hpoi, data.actorname, data.componentname);
    if (!hpoi.Valid())
        do {
            CFixedStringT<256> actorname_(data.actorname.String());
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0,
                                    "~ Scriptnode can't find actor/component ~\n\tScript:           %s\n\tNode Type:        %s\n\tNode UUID:        %08llx\n\tTarget Actor:     %s\n\tTarget Component: %s\n",
                                    context->script->name.String(), "CR14EnableObjectiveAssociationNode", context->currentnode,
                                    actorname_.SubString(actorname_.IndexOf("~~", 1, 0) + 1, (unsigned __int64)-1).Ascii(), data.componentname.String());
            } while (0);
        } while (0);
    else {
        CR14StandardPOICS::MT* poics = hpoi.ComponentSystem<CR14StandardPOICS>();
        SCompactPoolHandle hpool = hpoi.Component();
        poics->DeferredEnableObjectiveAssociation(hpool, data.enable, data.objective);
    }
}
}}

void NRadEngine::NRadGame::CR14EnableObjectiveAssociationNode::Exit(const ::NRadEngine::NRadGame::SR14EnableObjectiveAssociationNodeData &) {}
__int64 NRadEngine::NRadGame::CR14EnableObjectiveAssociationNode::Update(const ::NRadEngine::NRadGame::SR14EnableObjectiveAssociationNodeData &) { return 0; }
