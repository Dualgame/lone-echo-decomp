#include "engine/libs/components/scriptnodes/cactorlookingatshapeexpression.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/components/ctransformcs.h"
#include "engine/libs/components/cmodelcs.h"
#include "engine/libs/runtime/data/sshapelist.h"
#include "engine/libs/threading/cthreaddata.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/numerics/ctransf.h"
#include "engine/libs/numerics/cray.h"
#include "engine/libs/numerics/cobb.h"
#include "engine/libs/numerics/csphere.h"
namespace NRadEngine {
void CActorLookingAtShapeExpression::operator()(SOutput &output, SScriptThread &context) const {
    CTransfQ xf;
    CTransfQ leveltoworld;
    SComponentNodeUtils::GameSpaceMT(context, kEmptySymbol)->ComputeLevelToWorld(leveltoworld);
    if (jointname == kEmptySymbol) {
        CComponentHandle<CTransformCS> comphandle;
        SComponentNodeUtils::ComponentHandle(context, comphandle, actor, kEmptySymbol);
        if (!comphandle.Valid())
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0, "CActorLookingAtShapeExpression couldn't find valid  transform component on actor %s",
                                    actor.String());
            } while (0);
        CTransformCS::MT *xfcs = comphandle.ComponentSystem<CTransformCS>();
        const SCompactPoolHandle xfhandle = comphandle.Component();
        xf = xfcs->ComputeLocalToWorldTransfQ(xfhandle);
    } else {
        CComponentHandle<CModelCS> comphandle;
        SComponentNodeUtils::ComponentHandle(context, comphandle, actor, kEmptySymbol);
        if (!comphandle.Valid())
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0, "CActorLookingAtShapeExpression couldn't find valid model component on actor %s",
                                    actor.String());
            } while (0);
        CModelCS::MT *mcs = comphandle.ComponentSystem<CModelCS>();
        const unsigned int jointidx = mcs->JointIndex(comphandle.Component(), jointname);
        if (jointidx == -1) {
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0, "CActorLookingAtShapeExpression couldn't find a joint named %s on actor %s",
                                    actor.String(), jointname.String());
            } while (0);
            return;
        }
        xf = mcs->ComputeJointToWorldTransfQ(comphandle.Component(), jointidx);
    }
    const float raylength = 200.0f;
    CRay ray(xf.T(), xf.R().LeftMultUnitZ() * raylength);
    unsigned int intersects = 0;
    CThreadData<CStackAllocator, 0> stkalloc;
    const SShapeLists *shapelists = &SComponentNodeUtils::GameSpaceMT(context, kEmptySymbol)->ShapeLists();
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
        NWriteLog::WriteLog(NWriteLog::eError, 0, "CActorLookingAtShapeExpression couldn't find box/sphere named '%s'",
                            shapename.String());
    } while (0);
}
}
