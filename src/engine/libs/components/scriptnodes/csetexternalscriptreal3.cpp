#include "engine/libs/components/scriptnodes/csetexternalscriptreal3.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "components/cscriptcs.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::CSetExternalScriptReal3::CSetExternalScriptReal3() {}

namespace NRadEngine {
void CSetExternalScriptReal3::Enter(const SSetExternalScriptReal3Data &data)
{
    CComponentHandle<CScriptCS> handle;
    ComponentHandle(handle, data.actor, data.component);
    if (!handle.Valid())
        do {
            CFixedStringT<256> actorname_(data.actor.String());
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0,
                                    "~ Scriptnode can't find actor/component ~\n\tScript:           %s\n\tNode Type:        %s\n\tNode UUID:        %08llx\n\tTarget Actor:     %s\n\tTarget Component: %s\n",
                                    context->script->name.String(), "SetExternalScriptReal3", context->currentnode,
                                    actorname_.SubString(actorname_.IndexOf("~~", 1, 0) + 1, (unsigned __int64)-1).Ascii(), data.component.String());
            } while (0);
        } while (0);
    else {
        CScriptCS::MT *script = handle.ComponentSystem<CScriptCS>();
        script->DeferredSetReal3(handle.Component(), data.name, data.value);
    }
}
}

void NRadEngine::CSetExternalScriptReal3::Exit(const ::NRadEngine::SSetExternalScriptReal3Data &) {}
unsigned int NRadEngine::CSetExternalScriptReal3::Update(const ::NRadEngine::SSetExternalScriptReal3Data &) { return 0; }
