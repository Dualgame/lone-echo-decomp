#include "engine/libs/components/scriptnodes/csetexternalscriptflag.h"
#include "engine/libs/components/cscriptcs.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/script/scriptutils.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::CSetExternalScriptFlag::CSetExternalScriptFlag() {}
namespace NRadEngine {
void CSetExternalScriptFlag::Enter(const SSetExternalScriptFlagData &data) {
    CComponentHandle<CScriptCS> hscript;
    ComponentHandle(hscript, data.actor, data.component);
    if (!hscript.Valid())
        do {
            CFixedStringT<256> actorname_(data.actor.String());
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0,
                                    "~ Scriptnode can't find actor/component ~\n\tScript:           %s\n\tNode Type:        %s\n\tNode UUID:        %08llx\n\tTarget Actor:     %s\n\tTarget Component: %s\n",
                                    context->script->name.String(), "SetExternalScriptFlag", context->currentnode,
                                    actorname_.SubString(actorname_.IndexOf("~~", 1, 0) + 1, (unsigned __int64)-1).Ascii(), data.component.String());
            } while (0);
        } while (0);
    else {
        CScriptCS::MT *script = hscript.ComponentSystem<CScriptCS>();
        script->DeferredSetFlag(hscript.Component(), data.name, data.value != 0);
    }
}
}

void NRadEngine::CSetExternalScriptFlag::Exit(const ::NRadEngine::SSetExternalScriptFlagData &) {}
unsigned int NRadEngine::CSetExternalScriptFlag::Update(const ::NRadEngine::SSetExternalScriptFlagData &) { return 0; }
