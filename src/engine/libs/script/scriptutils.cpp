#include "engine/libs/script/scriptutils.h"
#include "engine/libs/components/cscriptcs.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/game/cncagamespace.h"
#include "engine/libs/essentials/cmemorycontext.h"
namespace NRadEngine {
unsigned int SScriptBindings::ExternalFunctionExists(const void *scriptthread_, CSymbol64 actor, CSymbol64 component, CSymbol64 functionname)
{
    const SScriptThread *scriptthread = static_cast<const SScriptThread *>(scriptthread_);
    CncaGameSpace::MT *gs = SComponentNodeUtils::GameSpaceMT(*scriptthread, kEmptySymbol);
    CComponentHandle<CScriptCS> scriptcomp(gs, actor, component);
    if (!scriptcomp.Valid()) {
        const SScriptContext *script = scriptthread->script;
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "~ FunctionCall could not find actor / component ~\n\tScript:           %s\n\tNode UUID:        %08llx\n\tLevel:            %s\n\tActor:            %s\n\tComponent:        %s\n\tFunction:         %s\n",
            script->name.String(), scriptthread->currentnode, gs->LevelNameStr(), actor.String(), component.String(), functionname.String()); } while (0);
        return 0;
    }
    if (!scriptcomp.ComponentSystem<CScriptCS>()->FunctionExists(scriptcomp.Component(), functionname)) {
        const SScriptContext *script = scriptthread->script;
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "~ Could not find function ~\n\tScript:           %s\n\tNode UUID:        %08llx\n\tLevel:            %s\n\tActor:            %s\n\tComponent:        %s\n\tFunction:         %s\n",
            script->name.String(), scriptthread->currentnode, gs->LevelNameStr(), actor.String(), component.String(), functionname.String()); } while (0);
        return 0;
    }
    return 1;
}
}

namespace NRadEngine {
void SScriptBindings::ExternalFunctionSetParam(const void *scriptthread_, CSymbol64 actor, CSymbol64 component, CSymbol64 functionname, CSymbol64 paramname, const void *value, void *out)
{
    const SScriptThread *scriptthread = static_cast<const SScriptThread *>(scriptthread_);
    CncaGameSpace::MT *gs = SComponentNodeUtils::GameSpaceMT(*scriptthread, kEmptySymbol);
    CComponentHandle<CScriptCS> scriptcomp(gs, actor, component);
    if (scriptcomp.Valid())
        scriptcomp.ComponentSystem<CScriptCS>()->FunctionSetParam(scriptcomp.Component(), functionname, paramname, value, out);
}
}

namespace NRadEngine {
void SScriptBindings::ExternalFunctionCall(const void *scriptthread_, CSymbol64 actor, CSymbol64 component, CSymbol64 functionname, void *params, void *out, __int64 nodeid)
{
    const SScriptThread *scriptthread = static_cast<const SScriptThread *>(scriptthread_);
    CncaGameSpace::MT *gs = SComponentNodeUtils::GameSpaceMT(*scriptthread, kEmptySymbol);
    CComponentHandle<CScriptCS> scriptcomp(gs, actor, component);
    if (scriptcomp.Valid()) {
        const SComponentID id = SComponentNodeUtils::ScriptComponentID(*scriptthread);
        scriptcomp.ComponentSystem<CScriptCS>()->DeferredFunctionCall(scriptcomp.Component(), functionname, params, out,
                                                                      gs->ActorNodeID(id.actor), id.componentname, nodeid);
    }
}
}

namespace NRadEngine {
void SScriptBindings::ExternalFunctionRebind(const void *scriptthread_, CSymbol64 actor, CSymbol64 component, void *params, void *out, __int64 nodeid)
{
    const SScriptThread *scriptthread = static_cast<const SScriptThread *>(scriptthread_);
    CncaGameSpace::MT *gs = SComponentNodeUtils::GameSpaceMT(*scriptthread, kEmptySymbol);
    CComponentHandle<CScriptCS> scriptcomp(gs, actor, component);
    if (scriptcomp.Valid()) {
        const SComponentID id = SComponentNodeUtils::ScriptComponentID(*scriptthread);
        scriptcomp.ComponentSystem<CScriptCS>()->DeferredFunctionRebind(scriptcomp.Component(), params, out, gs->ActorNodeID(id.actor), id.componentname, nodeid);
    }
}
}
