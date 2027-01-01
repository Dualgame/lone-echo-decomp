#include "engine/libs/components/scriptnodes/crunscriptnode.h"
#include "engine/libs/components/cscriptcs.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/essentials/cmemorycontext.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::CRunScriptNode::CRunScriptNode() {}
namespace NRadEngine {
void CRunScriptNode::Enter(const SRunScriptNodeData &data) {
    CComponentHandle<CScriptCS> hscript;
    ComponentHandle(hscript, data.actor, data.script);
    if (hscript.Valid()) {
        CScriptCS::MT *scriptcs = hscript.ComponentSystem<CScriptCS>();
        scriptcs->DeferredRun(hscript.Component());
    } else
        do {
            NWriteLog::WriteLog(NWriteLog::eError, 0, "RunScriptNode couldn't find actor %s script component %s", data.actor.String(), data.script.String());
        } while (0);
}
}

void NRadEngine::CRunScriptNode::Exit(const ::NRadEngine::SRunScriptNodeData &) {}
unsigned int NRadEngine::CRunScriptNode::Update(const ::NRadEngine::SRunScriptNodeData &) { return 0; }
