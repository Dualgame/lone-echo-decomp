#include "engine/libs/components/scriptnodes/cmodelhasscenesetexpression.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/components/cmodelcs.h"
#include "engine/libs/essentials/csymbol64.h"

NRadEngine::CModelHasSceneSetExpression::CModelHasSceneSetExpression() : actor(::NRadEngine::CSymbol64((__int64)-1)), component(::NRadEngine::CSymbol64((__int64)-1)), setname(::NRadEngine::CSymbol64((__int64)-1)) {}

namespace NRadEngine {
void CModelHasSceneSetExpression::operator()(SOutput &output, SScriptThread &context) const {
    output.output = 0.0f;
    CComponentHandle<CModelCS> hmodel;
    SComponentNodeUtils::ComponentHandle(context, hmodel, actor, component);
    if (!hmodel.Valid()) {
        do {
            CFixedStringT<256> actorname_(actor.String());
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0,
                                    "~ Scriptnode can't find actor/component ~\n\tScript:           %s\n\tNode Type:        %s\n\tNode UUID:        %08llx\n\tTarget Actor:     %s\n\tTarget Component: %s\n",
                                    context.script->name.String(), "ModelHasSceneSetExpression", context.currentnode,
                                    actorname_.SubString(actorname_.IndexOf("~~", 1, 0) + 1, (unsigned __int64)-1).Ascii(), component.String());
            } while (0);
        } while (0);
        return;
    }
    const CModelCS::MT *mcs = hmodel.ComponentSystem<CModelCS>();
    unsigned int setidx = mcs->LookupSceneSetSet(hmodel.Component(), setname);
    if (setidx == -1)
        setidx = mcs->LookupSceneSetGroup(hmodel.Component(), setname);
    output.output = setidx != -1 ? 1.0f : 0.0f;
}
}
