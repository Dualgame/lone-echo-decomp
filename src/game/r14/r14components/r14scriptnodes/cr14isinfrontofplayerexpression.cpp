#include "game/r14/r14components/r14scriptnodes/cr14isinfrontofplayerexpression.h"
#include "game/r14/r14components/cr14playernavcs.h"
#include "game/r14/r14utils/cr14utils.h"
#include "engine/libs/components/ctransformcs.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/ctransf.h"

namespace NRadEngine {
void NRadGame::CR14IsInFrontOfPlayerExpression::operator()(SOutput &output, SScriptThread &context) const {
    output.output = 0.0f;
    CComponentHandle<NRadGame::CR14PlayerNavCS> hplayernav(SComponentNodeUtils::GameSpaceMT(context, kEmptySymbol), NRadGame::CR14Utils::kActorIDPlayer, kEmptySymbol);
    if (!hplayernav.Valid()) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "CR14IsInFrontOfPlayerExpression couldn't find playernav."); } while (0);
        return;
    }
    NRadGame::CR14PlayerNavCS::MT *playernavcs = hplayernav.ComponentSystem<NRadGame::CR14PlayerNavCS>();
    CComponentHandle<CTransformCS> transcomphandle;
    SComponentNodeUtils::ComponentHandle(context, transcomphandle, actor, kEmptySymbol);
    if (transcomphandle.Valid()) {
        CTransformCS::MT *transformcs = SComponentNodeUtils::GameSpaceMT(context, kEmptySymbol)->FindComponentSystemMT<CTransformCS>();
        C3Vector targetposition = transformcs->LocalPosition(transcomphandle.Component());
        CTransfQ playerxf = CTransfQ::Combine(CTransfQ(playernavcs->Transform(hplayernav.Component())), transformcs->ComputeWorldToParentTransfQ(transcomphandle.Component()));
        C3Vector playerposition = playerxf.T();
        C3Vector playerforward = playerxf.R().LeftMultUnitZ();
        C3Vector vectortotarget = targetposition - playerposition;
        vectortotarget = C3Vector::ProjectionOnPlane(vectortotarget, playernavcs->Transform(hplayernav.Component()).R().LeftMultUnitY());
        vectortotarget.Normalize();
        float dotproductresult = C3Vector::Dot(playerforward, vectortotarget);
        if (dotproductresult < 1.1920929e-07f)
            return;
        float anglebetweenvectors = C3Vector::AngleBetweenUnit(playerforward, vectortotarget);
        float anglethresholdinradians = angle * 0.0174532924f;
        if (anglebetweenvectors < anglethresholdinradians)
            output.output = 1.0f;
    } else {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "CR14IsInFrontOfPlayerExpression couldn't find valid component on actor %s", actor.String()); } while (0);
    }
}
}
