#include "game/r14/r14components/r14scriptnodes/cr14distancetoplayerexpression.h"
#include "game/r14/r14components/cr14playernavcs.h"
#include "engine/libs/components/ctransformcs.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/ctransf.h"
#include "game/r14/r14utils/cr14utils.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/error/errormacros.h"
namespace NRadEngine { namespace NRadGame {
void CR14DistanceToPlayerExpression::operator()(SOutput &output, SScriptThread &context) const {
    output.output = 0.0f;
    CComponentHandle<CR14PlayerNavCS> hplayernav(SComponentNodeUtils::GameSpaceMT(context, kEmptySymbol), CR14Utils::kActorIDPlayer, kEmptySymbol);
    if (!hplayernav.Valid()) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "CR14DistanceToPlayerExpression couldn't find playernav."); } while (0);
        return;
    }
    CR14PlayerNavCS::MT *playernavcs = hplayernav.ComponentSystem<CR14PlayerNavCS>();
    CComponentHandle<CTransformCS> transcomphandle;
    SComponentNodeUtils::ComponentHandle(context, transcomphandle, actor, kEmptySymbol);
    if (transcomphandle.Valid()) {
        CTransformCS::MT *transformcs = SComponentNodeUtils::GameSpaceMT(context, kEmptySymbol)->FindComponentSystemMT<CTransformCS>();
        C3Vector targetposition = transformcs->LocalPosition(transcomphandle.Component());
        C3Vector playerposition = playernavcs->FinalTransform(hplayernav.Component()).T() * transformcs->ComputeWorldToParentTransfQ(transcomphandle.Component());
        output.output = (targetposition - playerposition).Mag();
    } else {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "CR14DistanceToPlayerExpression couldn't find valid transform component on actor %s.  Make sure it at least has a model.", actor.String()); } while (0);
    }
}
}}
