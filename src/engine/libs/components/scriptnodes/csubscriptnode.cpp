#include "engine/libs/components/scriptnodes/csubscriptnode.h"
#include "engine/libs/components/cscriptcs.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/essentials/csymbol64.h"

NRadEngine::CSubScriptNode::CSubScriptNode() : component(::NRadEngine::CSymbol64((__int64)-1)) {}

namespace NRadEngine {
void CSubScriptNode::Enter(const SSubScriptNodeData &data) {
    STempString<512> name = MakeTStrPrintF<512>("script_%08llx", context->currentnode);
    component = CSymbol64(CSymbol64::CalculateSymbolValue(name.Ascii(), -1, 1, (unsigned __int64)-1, 1));
    CComponentHandle<CScriptCS> hscript;
    ComponentHandle(hscript, data.actorname, component);
    if (hscript.Valid()) {
        if (data.condition) {
            CScriptCS::MT *scriptcs = hscript.ComponentSystem<CScriptCS>();
            SComponentID scriptid = ScriptComponentID();
            CComponentHandle<CScriptCS> hthis(GameSpaceMT(kEmptySymbol), scriptid.actor, scriptid.componentname);
            scriptcs->DeferredTransferParticipants(hthis, hscript.Component());
            scriptcs->DeferredRun(hscript.Component());
            marker = scriptcs->DeferredMethodMarker();
        }
    } else
        do {
            NWriteLog::WriteLog(NWriteLog::eError, 0, "SubScriptNode couldn't find actor '%s' script component '%s'", data.actorname.String(), component.String());
        } while (0);
}
}

namespace NRadEngine {
void CSubScriptNode::Exit(const SSubScriptNodeData &data) {
    CComponentHandle<CScriptCS> hscript;
    ComponentHandle(hscript, data.actorname, component);
    if (hscript.Valid()) {
        CScriptCS::MT *scriptcs = hscript.ComponentSystem<CScriptCS>();
        scriptcs->DeferredStop(hscript.Component());
    }
}
}

namespace NRadEngine {
unsigned int CSubScriptNode::Update(const SSubScriptNodeData &data) {
    if (!marker.Ready())
        return 1;
    CComponentHandle<CScriptCS> hscript;
    ComponentHandle(hscript, data.actorname, component);
    if (!hscript.Valid())
        return 0;
    if (!data.condition)
        return 0;
    CScriptCS::MT *scriptcs = hscript.ComponentSystem<CScriptCS>();
    return scriptcs->Running(hscript.Component()) ? 1 : 0;
}
}
