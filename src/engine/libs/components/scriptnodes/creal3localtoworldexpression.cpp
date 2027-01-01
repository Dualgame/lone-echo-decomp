#include "engine/libs/components/scriptnodes/creal3localtoworldexpression.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/components/ctransformcs.h"
#include "engine/libs/numerics/ctransf.h"
namespace NRadEngine {
void CReal3LocalToWorldExpression::operator()(SOutput &output, SScriptThread &context) const {
    CComponentHandle<CTransformCS> comphandle;
    SComponentNodeUtils::ComponentHandle(context, comphandle, actor, component);
    if (comphandle.Valid()) {
        CTransformCS::MT *cs = comphandle.ComponentSystem<CTransformCS>();
        CTransfQ localoffsetxform(offset);
        const CTransfQ localtoworldxform = cs->ComputeLocalToWorldTransfQ(comphandle.Component());
        localoffsetxform.Append(localtoworldxform);
        output.output = localoffsetxform.T();
    } else {
        do {
            CFixedStringT<256> actorname_(actor.String());
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0,
                                    "~ Scriptnode can't find actor/component ~\n\tScript:           %s\n\tNode Type:        %s\n\tNode UUID:        %08llx\n\tTarget Actor:     %s\n\tTarget Component: %s\n",
                                    context.script->name.String(), "CReal3LocalToWorldExpression", context.currentnode,
                                    actorname_.SubString(actorname_.IndexOf("~~", 1, 0) + 1, (unsigned __int64)-1).Ascii(), component.String());
            } while (0);
        } while (0);
    }
}
}
