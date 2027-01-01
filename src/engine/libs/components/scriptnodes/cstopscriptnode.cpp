#include "engine/libs/components/scriptnodes/cstopscriptnode.h"
#include "engine/libs/components/cscriptcs.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/essentials/cmemorycontext.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::CStopScriptNode::CStopScriptNode() {}

namespace NRadEngine {
void CStopScriptNode::Enter(const SStopScriptNodeData &data) {
    CComponentHandle<CScriptCS> hscript;
    ComponentHandle(hscript, data.actor, data.script);
    if (hscript.Valid()) {
        CScriptCS::MT *scriptcs = hscript.ComponentSystem<CScriptCS>();
        scriptcs->DeferredStop(hscript.Component());
    } else
        do {
            NWriteLog::WriteLog(NWriteLog::eError, 0, "StopScriptNode couldn't find actor %s script component %s", data.actor.String(), data.script.String());
        } while (0);
}
}

void NRadEngine::CStopScriptNode::Exit(const ::NRadEngine::SStopScriptNodeData &) {}
unsigned int NRadEngine::CStopScriptNode::Update(const ::NRadEngine::SStopScriptNodeData &) { return 0; }
