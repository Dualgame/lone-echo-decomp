#include "game/r14/r14components/r14scriptnodes/cr14poirenamereportnode.h"
#include "game/r14/r14components/cr14dialoguepoics.h"
#include "game/r14/r14utils/cr14damagetypes.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::NRadGame::CR14POIRenameReportNode::CR14POIRenameReportNode() {}
namespace NRadEngine { namespace NRadGame {
void CR14POIRenameReportNode::Enter(const SR14POIRenameReportNodeData &data) {
    CComponentHandle<CR14DialoguePOICS> hcomp;
    ComponentHandle(hcomp, data.actorname, data.componentname);
    if (hcomp.Valid()) {
        CR14DialoguePOICS::MT *acs = hcomp.ComponentSystem<CR14DialoguePOICS>();
        acs->DeferredRenameReport(hcomp.Component(), data.scenename, data.text.Ascii());
        marker = acs->DeferredMethodMarker();
    } else {
        do {
            CFixedStringT<256> actorname_(data.actorname.String());
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0,
                                    "~ Scriptnode can't find actor/component ~\n\tScript:           %s\n\tNode Type:        %s\n\tNode UUID:        %08llx\n\tTarget Actor:     %s\n\tTarget Component: %s\n",
                                    context->script->name.String(), "CR14POIRenameReportNode", context->currentnode,
                                    actorname_.SubString(actorname_.IndexOf("~~", 1, 0) + 1, (unsigned __int64)-1).Ascii(), data.componentname.String());
            } while (0);
        } while (0);
    }
}
}}

void NRadEngine::NRadGame::CR14POIRenameReportNode::Exit(const ::NRadEngine::NRadGame::SR14POIRenameReportNodeData &) {}

namespace NRadEngine { namespace NRadGame {
__int64 CR14POIRenameReportNode::Update(const SR14POIRenameReportNodeData &) { return marker.Ready() ? 0 : -1; }
}}
