#include "engine/libs/components/scriptnodes/ccomponentexistsexpression.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/game/cncagamespace.h"
#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/script/scriptutils.h"
namespace NRadEngine {
void CComponentExistsExpression::operator()(SOutput &output, SScriptThread &context) const {
    output.output = false;
    CncaGameSpace::MT *gamespace;
    SActor actor_;
    if (!SComponentNodeUtils::Actor(context, actor, gamespace, actor_)) {
        do {
            CFixedStringT<256> actorname_(actor.String());
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0,
                                    "~ Scriptnode can't find actor ~\n\tScript:           %s\n\tNode Type:        %s\n\tNode UUID:        %08llx\n\tTarget Actor:     %s\n",
                                    context.script->name.String(), "ComponentExists", context.currentnode,
                                    actorname_.SubString(actorname_.IndexOf("~~", 1, 0) + 1, (unsigned __int64)-1).Ascii());
            } while (0);
        } while (0);
    } else {
        const CTable<CComponentSystem *> *systems = gamespace->FindComponentSystemsOfTypeMT(type);
        if (systems) {
            for (unsigned __int64 i = 0, count = systems->Used(); i < count; ++i) {
                SCompactPoolHandle handle = (*systems)[i]->Component(actor_, component);
                if (handle.Valid()) {
                    output.output = true;
                    break;
                }
            }
        }
    }
}
}
