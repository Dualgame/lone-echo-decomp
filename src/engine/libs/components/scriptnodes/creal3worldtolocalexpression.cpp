#include "engine/libs/components/scriptnodes/creal3worldtolocalexpression.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/components/ctransformcs.h"
#include "engine/libs/numerics/ctransf.h"
namespace NRadEngine {
void CReal3WorldToLocalExpression::operator()(SOutput &output, SScriptThread &context) const {
    CComponentHandle<CTransformCS> comphandle;
    SComponentNodeUtils::ComponentHandle(context, comphandle, actor, component);
    if (comphandle.Valid()) {
        CTransformCS::MT *cs = comphandle.ComponentSystem<CTransformCS>();
        CTransfQ worldoffsetxform(offset);
        const CTransfQ worldtolocalxform = cs->ComputeWorldToLocalTransfQ(comphandle.Component());
        worldoffsetxform.Append(worldtolocalxform);
        output.output = worldoffsetxform.T();
    } else {
        do {
            CFixedStringT<256> actorname_(actor.String());
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0,
                                    "~ Scriptnode can't find actor/component ~\n\tScript:           %s\n\tNode Type:        %s\n\tNode UUID:        %08llx\n\tTarget Actor:     %s\n\tTarget Component: %s\n",
                                    context.script->name.String(), "CReal3WorldToLocalExpression", context.currentnode,
                                    actorname_.SubString(actorname_.IndexOf("~~", 1, 0) + 1, (unsigned __int64)-1).Ascii(), component.String());
            } while (0);
        } while (0);
    }
}
}
