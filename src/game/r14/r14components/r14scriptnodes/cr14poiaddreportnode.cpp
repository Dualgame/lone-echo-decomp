#include "game/r14/r14components/r14scriptnodes/cr14poiaddreportnode.h"
#include "game/r14/r14utils/cr14damagetypes.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/script/scriptutils.h"
#include "game/r14/r14components/cr14dialoguepoics.h"

#include "game/r14/r14components/r14scriptnodes/cr14poiaddreportnode.h"
#include "engine/libs/essentials/csymbol64.h"
NRadEngine::NRadGame::CR14POIAddReportNode::CR14POIAddReportNode() {}

namespace NRadEngine {
void NRadGame::CR14POIAddReportNode::Enter(const SR14POIAddReportNodeData &data) {
    CComponentHandle<CR14DialoguePOICS> hcomp;
    ComponentHandle(hcomp, data.actorname, data.componentname);
    if (hcomp.Valid()) {
        CR14DialoguePOICS::MT *acs = hcomp.ComponentSystem<CR14DialoguePOICS>();
        acs->DeferredAddReport(hcomp.Component(), data.scenename, data.text.Ascii());
        marker = acs->DeferredMethodMarker();
    } else
        do {
            CFixedStringT<256> actorname_(data.actorname.String());
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0,
                                    "~ Scriptnode can't find actor/component ~\n\tScript:           %s\n\tNode Type:        %s\n\tNode UUID:        %08llx\n\tTarget Actor:     %s\n\tTarget Component: %s\n",
                                    context->script->name.String(), "CR14POIAddReportNode", context->currentnode,
                                    actorname_.SubString(actorname_.IndexOf("~~", 1, 0) + 1, (unsigned __int64)-1).Ascii(), data.componentname.String());
            } while (0);
        } while (0);
}
}

void NRadEngine::NRadGame::CR14POIAddReportNode::Exit(const ::NRadEngine::NRadGame::SR14POIAddReportNodeData &) {}
namespace NRadEngine { namespace NRadGame {
__int64 CR14POIAddReportNode::Update(const SR14POIAddReportNodeData &data) {
    return marker.Ready() ? 0 : -1;
}
}}
