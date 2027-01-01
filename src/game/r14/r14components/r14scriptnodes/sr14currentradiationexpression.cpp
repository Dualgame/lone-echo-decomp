#include "game/r14/r14components/r14scriptnodes/sr14currentradiationexpression.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/components/ctransformcs.h"
#include "engine/libs/numerics/ctransf.h"
#include "game/r14/r14components/cr14radiationcs.h"
namespace NRadEngine { namespace NRadGame {
void SR14CurrentRadiationExpression::operator()(SOutput &output, SScriptThread &context) const {
    CComponentHandle<CTransformCS> transformcomphandle;
    SComponentNodeUtils::ComponentHandle(context, transformcomphandle, actor, kEmptySymbol);
    if (transformcomphandle.Valid()) {
        CTransformCS::MT *transformcs = transformcomphandle.ComponentSystem<CTransformCS>();
        CncaGameSpace::MT *gs = transformcs->GameSpaceMT();
        const C3Vector position = transformcs->ComputeLocalToWorldTransfQ(transformcomphandle.Component()).T();
        const float gyps = CR14RadiationCS::GlobalGyPsAtPoint(gs, position, nullptr, nullptr, nullptr, nullptr);
        output.output = gyps;
    } else {
        do {
            CFixedStringT<256> actorname_(actor.String());
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0,
                                    "~ Scriptnode can't find actor/component ~\n\tScript:           %s\n\tNode Type:        %s\n\tNode UUID:        %08llx\n\tTarget Actor:     %s\n\tTarget Component: %s\n",
                                    context.script->name.String(), "R14CurrentRadiationExpression", context.currentnode,
                                    actorname_.SubString(actorname_.IndexOf("~~", 1, 0) + 1, (unsigned __int64)-1).Ascii(), CTransformCS::Identity_().String());
            } while (0);
        } while (0);
    }
}
}}
