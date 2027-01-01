#include "engine/libs/components/scriptnodes/cpointinvolumeexpression.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/game/cncagamespace.h"
#include "engine/libs/runtime/data/sshapelist.h"
#include "engine/libs/numerics/cobb.h"
#include "engine/libs/numerics/csphere.h"
#include "engine/libs/numerics/ctransf.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/threading/cthreaddata.h"
#include "engine/libs/essentials/cmemorycontext.h"
namespace NRadEngine {
void CPointInVolumeExpression::operator()(SOutput &output, SScriptThread &context) const {
    output.output = false;
    CncaGameSpace::MT *gamespace = SComponentNodeUtils::GameSpaceMT(context, kEmptySymbol);
    CThreadData<CStackAllocator, 0> stkalloc;
    const SShapeLists &shapelists = gamespace->ShapeLists();
    const unsigned __int64 nboxes = shapelists.BoxCount(volume);
    const unsigned __int64 nspheres = shapelists.SphereCount(volume);
    unsigned __int64 nshapes = nboxes + nspheres;
    if (nshapes == 0) {
        do {
            NWriteLog::WriteLog(NWriteLog::eError, 0, "CPointInVolumeExpression couldn't find volume %s", volume.String());
        } while (0);
        return;
    } else if (nshapes > 1) {
        do {
            NWriteLog::WriteLog(NWriteLog::eWarning, 0, "CPointInVolumeExpression found more than one volume with the name %s", volume.String());
        } while (0);
    }
    CTransfQ leveltoworld(C3Vector(0.0f));
    gamespace->ComputeLevelToWorld(leveltoworld);
    if (nboxes > 0) {
        CTable<const COBB *> boxes(CMemParmsT<unsigned __int64>(nboxes, 0, stkalloc));
        shapelists.Boxes(volume, boxes);
        const COBB *box = boxes[0];
        if (box->Transform(leveltoworld).Intersects(point))
            output.output = true;
    } else if (nspheres > 0) {
        CTable<const CSphere *> spheres(CMemParmsT<unsigned __int64>(nspheres, 0, stkalloc));
        shapelists.Spheres(volume, spheres);
        const CSphere *spherevolume = spheres[0];
        const CSphere worldsphere(spherevolume->c + leveltoworld.T(), spherevolume->r);
        if (worldsphere.Intersects(point))
            output.output = true;
    }
}
}
