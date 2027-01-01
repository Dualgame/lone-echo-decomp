#include "engine/libs/components/scriptnodes/ccomponentenabledexpression.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/containers/ctable.h"
namespace NRadEngine {
void CComponentEnabledExpression::operator()(SOutput &output, SScriptThread &context) const {
    output.output = 0.0f;
    CncaGameSpace::MT *gamespace;
    SActor act;
    if (!SComponentNodeUtils::Actor(context, actor, gamespace, act)) {
        do {
            CFixedStringT<256> actorname(actor.String());
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0,
                                    "~ Scriptnode can't find actor ~\n\tScript:           %s\n\tNode Type:        %s\n\tNode UUID:        %08llx\n\tTarget Actor:     %s\n",
                                    context.script->name.String(), "ComponentEnabled", context.currentnode,
                                    actorname.SubString(actorname.IndexOf("~~", 1, 0) + 1, (unsigned __int64)-1).Ascii());
            } while (0);
        } while (0);
        return;
    }
    const CTable<CComponentSystem *> *cstable = gamespace->FindComponentSystemsOfTypeMT(type);
    if (cstable) {
        for (unsigned __int64 i = 0, iused = cstable->Used(); i < iused; ++i) {
            CComponentSystem *cs = (*cstable)[i];
            const SCompactPoolHandle hcomponent = cs->Component(act, component);
            if (hcomponent.Valid()) {
                output.output = cs->Enabled(hcomponent) ? 1.0f : 0.0f;
                return;
            }
        }
    }
    CFixedStringT<256> actorname_(actor.String());
    do {
        NWriteLog::WriteLog(NWriteLog::eError, 0,
                            "~ Scriptnode can't find actor/component ~\n\tScript:           %s\n\tNode Type:        ComponentEnabled\n\tNode UUID:        %08llx\n\tComponent Type:   %s\n\tTarget Actor:     %s\n\tTarget Component: %s\n",
                            context.script->name.String(), context.currentnode, type.String(),
                            actorname_.SubString(actorname_.IndexOf("~~", 1, 0) + 1, (unsigned __int64)-1).Ascii(), component.String());
    } while (0);
}
}
