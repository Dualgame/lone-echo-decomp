#include "game/r14/r14components/r14scriptnodes/cr14poiremovereportsnode.h"
#include "game/r14/r14components/cr14dialoguepoics.h"
#include "game/r14/r14utils/cr14utils.h"
#include "engine/libs/error/errormacros.h"
#include "game/r14/r14utils/cr14damagetypes.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::NRadGame::CR14POIRemoveReportsNode::CR14POIRemoveReportsNode() {}
namespace NRadEngine { namespace NRadGame {
void CR14POIRemoveReportsNode::Enter(const SR14POIRemoveReportsNodeData &data) {
    CComponentHandle<CR14DialoguePOICS> hpoi;
    ComponentHandle(hpoi, data.actorname, data.componentname);
    if (hpoi.Valid()) {
        CR14DialoguePOICS::MT *cs = hpoi.ComponentSystem<CR14DialoguePOICS>();
        cs->DeferredRemoveAllReports(hpoi.Component());
    } else
        do {
            CFixedStringT<256> actorname_(data.actorname.String());
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0,
                                    "~ Scriptnode can't find actor/component ~\n\tScript:           %s\n\tNode Type:        %s\n\tNode UUID:        %08llx\n\tTarget Actor:     %s\n\tTarget Component: %s\n",
                                    context->script->name.String(), "CR14POIRemoveReportsNode", context->currentnode,
                                    actorname_.SubString(actorname_.IndexOf("~~", 1, 0) + 1, (unsigned __int64)-1).Ascii(), data.componentname.String());
            } while (0);
        } while (0);
}
}}

void NRadEngine::NRadGame::CR14POIRemoveReportsNode::Exit(const ::NRadEngine::NRadGame::SR14POIRemoveReportsNodeData &) {}
__int64 NRadEngine::NRadGame::CR14POIRemoveReportsNode::Update(const ::NRadEngine::NRadGame::SR14POIRemoveReportsNodeData &) { return 0; }
