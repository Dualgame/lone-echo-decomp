#include "engine/libs/components/scriptnodes/csetexternalscriptstring.h"
#include "engine/libs/components/cscriptcs.h"

#include "engine/libs/components/scriptnodes/csetexternalscriptstring.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/game/cncagame.h"
#include "engine/libs/game/cncagamespace.h"
#include "engine/libs/essentials/csymbol64.h"
NRadEngine::CSetExternalScriptString::CSetExternalScriptString() {}
namespace NRadEngine {
void CSetExternalScriptString::Enter(const SSetExternalScriptStringData &data) {
    CComponentHandle<CScriptCS> hscript;
    ComponentHandle(hscript, data.actor, data.component);
    if (!hscript.Valid()) {
        do {
            CFixedStringT<256> actorname_(data.actor.String());
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0,
                                    "~ Scriptnode can't find actor/component ~\n\tScript:           %s\n\tNode Type:        %s\n\tNode UUID:        %08llx\n\tTarget Actor:     %s\n\tTarget Component: %s\n",
                                    context->script->name.String(), "SetExternalScriptString", context->currentnode,
                                    actorname_.SubString(actorname_.IndexOf("~~", 1, 0) + 1, (unsigned __int64)-1).Ascii(), data.component.String());
            } while (0);
        } while (0);
        return;
    }
    CScriptCS::MT *script = hscript.ComponentSystem<CScriptCS>();
    script->DeferredSetString(hscript.Component(), data.name, data.value.Ascii());
    marker = script->DeferredMethodMarker();
}
}

void NRadEngine::CSetExternalScriptString::Exit(const ::NRadEngine::SSetExternalScriptStringData &) {}
namespace NRadEngine {
unsigned int CSetExternalScriptString::Update(const SSetExternalScriptStringData &) {
    return !marker.Ready();
}
}
