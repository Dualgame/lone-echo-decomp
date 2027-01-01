#include "engine/libs/components/scriptnodes/cfirstenabledcomponentexpression.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/game/cncagamespace.h"
#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/script/scriptutils.h"
namespace NRadEngine {
void CFirstEnabledComponentExpression::operator()(SOutput &output, SScriptThread &context) const {
    if (actor == kEmptySymbol)
        return;
    CncaGameSpace::MT *gamespace;
    SActor actor_;
    if (!SComponentNodeUtils::Actor(context, actor, gamespace, actor_)) {
        do {
            CFixedStringT<256> actorname_(actor.String());
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0,
                                    "~ Scriptnode can't find actor ~\n\tScript:           %s\n\tNode Type:        %s\n\tNode UUID:        %08llx\n\tTarget Actor:     %s\n",
                                    context.script->name.String(), "FirstEnabledComponentExpression", context.currentnode,
                                    actorname_.SubString(actorname_.IndexOf("~~", 1, 0) + 1, (unsigned __int64)-1).Ascii());
            } while (0);
        } while (0);
    } else {
        CComponentSystemMT *cs = gamespace->FindComponentSystemMT(type);
        if (!cs)
            return;
        const SCompactPoolHandle handle = ((CComponentSystem *)cs)->AnyEnabledComponent(actor_);
        if (handle.Valid()) {
            output.componentname = ((CComponentSystem *)cs)->ComponentID(handle).componentname;
            output.valid = true;
        }
    }
}
}
