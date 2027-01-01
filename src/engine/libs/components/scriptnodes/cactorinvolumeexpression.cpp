#include "engine/libs/components/scriptnodes/cactorinvolumeexpression.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/components/ctransformcs.h"
#include "engine/libs/runtime/data/sshapelist.h"
#include "engine/libs/threading/cthreaddata.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/numerics/ctransf.h"
#include "engine/libs/numerics/cobb.h"
#include "engine/libs/numerics/csphere.h"
namespace NRadEngine {
void CActorInVolumeExpression::operator()(SOutput &output, SScriptThread &context) const {
    output.output = 0.0f;
    CncaGameSpace::MT *gs = SComponentNodeUtils::GameSpaceMT(context, kEmptySymbol);
    CComponentHandle<CTransformCS> xformcomphandle;
    SComponentNodeUtils::ComponentHandle(context, xformcomphandle, actor, kEmptySymbol);
    if (!xformcomphandle.Valid()) {
        do {
            NWriteLog::WriteLog(NWriteLog::eError, 0, "~ CActorInVolumeExpression can't find valid actor or transform component ~\n\tScript:           %s\n\tNode UUID:        %08llx\n\tLevel:            %s\n\tActor:            %s\n",
                                context.script->name.String(), context.currentnode, gs->LevelNameStr(), actor.String());
        } while (0);
        return;
    }
    CThreadData<CStackAllocator, 0> stkalloc;
    const SShapeLists &shapelists = gs->ShapeLists();
    const unsigned __int64 nboxes = shapelists.BoxCount(volume);
    const unsigned __int64 nspheres = shapelists.SphereCount(volume);
    const unsigned __int64 nshapes = nboxes + nspheres;
    if (nshapes == 0) {
        do {
            NWriteLog::WriteLog(NWriteLog::eError, 0, "~ CActorInVolumeExpression can't find specified volume  ~\n\tScript:           %s\n\tNode UUID:        %08llx\n\tLevel:            %s\n\tActor:            %s\n\tVolume:           %s\n",
                                context.script->name.String(), context.currentnode, gs->LevelNameStr(), actor.String(), volume.String());
        } while (0);
        return;
    }
    CTransfQ leveltoworld;
    gs->ComputeLevelToWorld(leveltoworld);
    CTransformCS::MT *xformcompsys = xformcomphandle.ComponentSystem<CTransformCS>();
    const C3Vector actorposition = xformcompsys->ComputeLocalToWorldTransfQ(xformcomphandle.Component()).T();
    if (nboxes > 0) {
        CTable<const COBB *> boxes(CMemParmsT<unsigned __int64>(nboxes, 0, stkalloc));
        shapelists.Boxes(volume, boxes);
        const COBB *boxvolume = boxes[0];
        if (boxvolume->Transform(leveltoworld).Intersects(actorposition))
            output.output = 1.0f;
    } else if (nspheres > 0) {
        CTable<const CSphere *> spheres(CMemParmsT<unsigned __int64>(nspheres, 0, stkalloc));
        shapelists.Spheres(volume, spheres);
        const CSphere *spherevolume = spheres[0];
        const CSphere worldsphere(spherevolume->c + leveltoworld.T(), spherevolume->r);
        if (worldsphere.Intersects(actorposition))
            output.output = 1.0f;
    }
}
}
