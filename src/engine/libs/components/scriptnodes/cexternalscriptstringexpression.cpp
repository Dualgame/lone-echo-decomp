#include "engine/libs/components/scriptnodes/cexternalscriptstringexpression.h"
#include "engine/libs/components/cscriptcs.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/script/scriptutils.h"

namespace NRadEngine {
void CExternalScriptStringExpression::operator()(SOutput &output, SScriptThread &context) const {
    output.output = "";
    CComponentHandle<CScriptCS> hscript;
    SComponentNodeUtils::ComponentHandle(context, hscript, actor, component);
    if (hscript.Valid()) {
        const CScriptCS::MT *cs = hscript.ComponentSystem<CScriptCS>();
        output.output = cs->String(hscript.Component(), name);
    } else
        do {
            CFixedStringT<256> actorname_(actor.String());
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0,
                                    "~ Scriptnode can't find actor/component ~\n\tScript:           %s\n\tNode Type:        %s\n\tNode UUID:        %08llx\n\tTarget Actor:     %s\n\tTarget Component: %s\n",
                                    context.script->name.String(), "ExternalScriptString", context.currentnode,
                                    actorname_.SubString(actorname_.IndexOf("~~", 1, 0) + 1, (unsigned __int64)-1).Ascii(), component.String());
            } while (0);
        } while (0);
}
}
