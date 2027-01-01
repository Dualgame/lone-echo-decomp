#include "game/r14/r14components/r14scriptnodes/cr14cameralookingatshapeexpression.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/components/ctransformcs.h"
#include "engine/libs/components/cmodelcs.h"
#include "game/r14/r14components/cr14playernavcs.h"
#include "game/r14/r14utils/cr14utils.h"
#include "engine/libs/runtime/data/sshapelist.h"
#include "engine/libs/threading/cthreaddata.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/numerics/ctransf.h"
#include "engine/libs/numerics/cray.h"
#include "engine/libs/numerics/cobb.h"
#include "engine/libs/numerics/csphere.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::NRadGame::CR14CameraLookingAtShapeExpression::CR14CameraLookingAtShapeExpression() : actorname(::NRadEngine::CSymbol64((__int64)-1)), modelname(::NRadEngine::CSymbol64((__int64)-1)), shapename(::NRadEngine::CSymbol64((__int64)-1)) {}
namespace NRadEngine { namespace NRadGame {
void CR14CameraLookingAtShapeExpression::operator()(SOutput &output, SScriptThread &context) const {
    output.output = false;
    CTransfQ leveltoworld;
    SComponentNodeUtils::GameSpaceMT(context, kEmptySymbol)->ComputeLevelToWorld(leveltoworld);
    CncaGameSpace::MT *gs = SComponentNodeUtils::GameSpaceMT(context, kEmptySymbol);
    CComponentHandle<CR14PlayerNavCS> hplayernav(gs, CR14Utils::kActorIDPlayer, kEmptySymbol);
    if (!hplayernav.Valid()) {
        do {
            NWriteLog::WriteLog(NWriteLog::eError, 0, "CR14CameraLookingAtShapeExpression couldn't find playernav.");
        } while (0);
        return;
    }
    CR14PlayerNavCS::MT *playernavcs = hplayernav.ComponentSystem<CR14PlayerNavCS>();
    const CTransfQS cameratransform = playernavcs->FinalTransform(hplayernav.Component());
    const float raylength = 100.0f;
    CRay ray(cameratransform.T(), cameratransform.R().LeftMultUnitZ() * raylength);
    unsigned int intersects = 0;
    CThreadData<CStackAllocator, 0> stkalloc;
    const SShapeLists *shapelists = nullptr;
    if (actorname != kEmptySymbol) {
        CComponentHandle<CModelCS> comphandle;
        SComponentNodeUtils::ComponentHandle(context, comphandle, actorname, modelname);
        if (comphandle.Valid()) {
            CModelCS::MT *cs = comphandle.ComponentSystem<CModelCS>();
            shapelists = &cs->ShapeLists(comphandle.Component());
            CComponentHandle<CTransformCS> thandle;
            SComponentNodeUtils::ComponentHandle(context, thandle, actorname, kEmptySymbol);
            const CTransformCS::MT *tcs = thandle.ComponentSystem<CTransformCS>();
            const CTransfQ transform = tcs->ComputeWorldToLocalTransfQ(thandle.Component());
            ray = ray.Transform(transform);
        } else {
            return;
        }
    } else {
        shapelists = &SComponentNodeUtils::GameSpaceMT(context, kEmptySymbol)->ShapeLists();
    }
    unsigned __int64 nshapes = shapelists->BoxCount(shapename);
    if (nshapes > 0) {
        CTable<const COBB *> boxes(CMemParmsT<unsigned __int64>(nshapes, 0, stkalloc));
        shapelists->Boxes(shapename, boxes);
        if (boxes[0]->Transform(leveltoworld).IntersectsRay(ray))
            intersects = 1;
        output.output = intersects ? true : false;
        return;
    }
    nshapes = shapelists->SphereCount(shapename);
    if (nshapes > 0) {
        CTable<const CSphere *> spheres(CMemParmsT<unsigned __int64>(nshapes, 0, stkalloc));
        shapelists->Spheres(shapename, spheres);
        if (spheres[0]->Transform(leveltoworld).IntersectsRay(ray))
            intersects = 1;
        output.output = intersects ? true : false;
        return;
    }
    do {
        NWriteLog::WriteLog(NWriteLog::eError, 0, "CR14CameraLookingAtShapeExpression couldn't find box/sphere named '%s'",
                            shapename.String());
    } while (0);
}
}}
