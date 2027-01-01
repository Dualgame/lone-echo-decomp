#include "game/r14/r14components/r14scriptnodes/cr14renamepoinode.h"
#include "game/r14/r14utils/cr14damagetypes.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/script/scriptutils.h"
#include "game/r14/r14components/cr14dialoguepoics.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::NRadGame::CR14RenamePOINode::CR14RenamePOINode() {}

namespace NRadEngine {
void NRadGame::CR14RenamePOINode::Enter(const SR14RenamePOINodeData &data) {
    CComponentHandle<CR14DialoguePOICS> hcomp;
    ComponentHandle(hcomp, data.actorname, data.componentname);
    if (hcomp.Valid()) {
        CR14DialoguePOICS::MT *acs = hcomp.ComponentSystem<CR14DialoguePOICS>();
        acs->DeferredSetText(hcomp.Component(), data.text.Ascii());
        marker = acs->DeferredMethodMarker();
    } else
        do {
            CFixedStringT<256> actorname_(data.actorname.String());
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0,
                                    "~ Scriptnode can't find actor/component ~\n\tScript:           %s\n\tNode Type:        %s\n\tNode UUID:        %08llx\n\tTarget Actor:     %s\n\tTarget Component: %s\n",
                                    context->script->name.String(), "CR14RenamePOINode", context->currentnode,
                                    actorname_.SubString(actorname_.IndexOf("~~", 1, 0) + 1, (unsigned __int64)-1).Ascii(), data.componentname.String());
            } while (0);
        } while (0);
}
}

void NRadEngine::NRadGame::CR14RenamePOINode::Exit(const ::NRadEngine::NRadGame::SR14RenamePOINodeData &) {}

namespace NRadEngine { namespace NRadGame {
__int64 CR14RenamePOINode::Update(const SR14RenamePOINodeData &) { return marker.Ready() ? 0 : -1; }
}}
