#include "engine/libs/components/scriptnodes/cdistancefromoriginexpression.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/components/ctransformcs.h"
#include "engine/libs/numerics/ctransf.h"
namespace NRadEngine {
void CDistanceFromOriginExpression::operator()(SOutput &output, SScriptThread &context) const {
    output.output = 0.0f;
    CComponentHandle<CTransformCS> hxf;
    SComponentNodeUtils::ComponentHandle(context, hxf, actor, kEmptySymbol);
    if (!hxf.Valid()) {
        do {
            CFixedStringT<256> actorname_(actor.String());
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0,
                                    "~ Scriptnode can't find actor/component ~\n\tScript:           %s\n\tNode Type:        %s\n\tNode UUID:        %08llx\n\tTarget Actor:     %s\n\tTarget Component: %s\n",
                                    context.script->name.String(), "DistanceFromOriginExpression", context.currentnode,
                                    actorname_.SubString(actorname_.IndexOf("~~", 1, 0) + 1, (unsigned __int64)-1).Ascii(), CTransformCS::Identity_().String());
            } while (0);
        } while (0);
        return;
    }
    const CTransformCS::MT *xfcs = hxf.ComponentSystem<CTransformCS>();
    output.output = xfcs->ComputeLocalToWorldTransfQ(hxf.Component()).T().Mag();
}
}
