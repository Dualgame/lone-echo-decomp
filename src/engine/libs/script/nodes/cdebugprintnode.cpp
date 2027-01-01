#include "engine/libs/script/nodes/cdebugprintnode.h"

#include "components/scriptnodes/scomponentnodeutils.h"
#include "components/cscriptcs.h"
#include "components/scomponentid.h"
#include "script/scriptutils.h"
#include "game/cncagamespace.h"
#include "essentials/cmemorycontext.h"
namespace NRadEngine {
void CDebugPrintNode::Enter(const SDebugPrintNodeData &data)
{
    if (data.verbose) {
        SActor scriptactor;
        CncaGameSpace::MT *gs;
        SComponentNodeUtils::Actor(*context, kEmptySymbol, gs, scriptactor);
        NWriteLog::WriteLog(static_cast<NWriteLog::ELogLevel>(1 << data.loglevel), 0,
            "[DEBUGPRINT] %s\n\tScript:    %s\n\tNodeID:    %llx\n\tActor:     %s\n\tGamespace: %s", data.message,
            context->script->name.String(), context->currentnode, gs->ActorName(scriptactor).String(), gs->LevelName().String());
    } else {
        NWriteLog::WriteLog(static_cast<NWriteLog::ELogLevel>(1 << data.loglevel), 0, "[DEBUGPRINT] %s", data.message);
    }
}
}

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::CDebugPrintNode::CDebugPrintNode() {}

void NRadEngine::CDebugPrintNode::Exit(const ::NRadEngine::SDebugPrintNodeData &) {}
unsigned int NRadEngine::CDebugPrintNode::Update(const ::NRadEngine::SDebugPrintNodeData &) { return 0; }
