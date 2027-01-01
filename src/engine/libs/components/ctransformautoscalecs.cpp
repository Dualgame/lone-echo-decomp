#include "engine/libs/gs/cgresourcetracker.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgcomputelighting.h"
#include "engine/libs/gs/compute/cgautoexposurecs.h"
#include "components/ctransformautoscalecs.h"
#include "components/ccomponentsystem.h"
#include "components/ctransformcs.h"
#include "containers/ccompactpool.h"
#include "error/cerrmsg.h"
#include "game/cncagame.h"
#include "game/cncagamespace.h"
#include "engine/libs/engine/cengine.h"
#include "engine/libs/essentials/cglobal.h"
#include "engine/libs/nodes/ccameranode.h"
#include "engine/libs/numerics/c44matrix.h"
#include "engine/libs/numerics/c4vector.h"
#include "engine/libs/numerics/cmath.h"

namespace NRadEngine {
int CTransformAutoScaleCS::InitTransformAutoScaleCI(STransformAutoScaleCI &ci, const STransformAutoScaleCD::SProperties &cd, SComponentID compid, SCompactPoolHandle comphandle, unsigned __int64 dataidx, void *context) {
    const CTransformCS *xfcs = *static_cast<CTransformCS **>(context);
    ci.htransf = xfcs->Component(compid.actor, cd.transformname);
    ci.dataidx = dataidx;
    return 0;
}
}

namespace NRadEngine {
void CTransformAutoScaleCS::OnComponentRecycled(SCompactPoolHandle h) {
    STransformAutoScaleCI &ci = components.Get(h);
    ci.htransf.generation++;
}
}

namespace NRadEngine {
CTransformAutoScaleCS::CTransformAutoScaleCS(const CComponentSystemInit &init)
    : CComponentSystem(init), datatable(nullptr), components()
{
}
}

namespace NRadEngine {
CTransformAutoScaleCS::~CTransformAutoScaleCS() {}
}

namespace NRadEngine {
int CTransformAutoScaleCS::Initialize()
{
    int erval = CComponentSystem::Initialize();
    if (erval)
        return erval;

    CTransformCS *compinit = gamespace->GetST()->FindComponentSystem<CTransformCS>();
    if (!compinit)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/components/ctransformautoscalecs.cpp", 79,
                                          RAD_SYM("RAD:DATA ERROR"), "Couldn't find transform component for the transform auto scale componeent");

    return InitializeComponentsFromData(datatable, components, &CTransformAutoScaleCS::InitTransformAutoScaleCI, &compinit);
}
}

namespace NRadEngine {
void CTransformAutoScaleCS::Update()
{
    CTransformCS::MT *tcs = gamespace->FindComponentSystemMT<CTransformCS>();
    if (!tcs)
        return;
    CGlobal<CEngine> engine(0);
    CCameraNode *cam = engine->CameraNode(0);
    RAD_ASSERT(cam != nullptr);
    C44Matrix viewmat;
    C44Matrix projmat;
    cam->ComputeViewProj(viewmat, projmat, 0);
    const float nearplane = cam->NearPlane();
    for (unsigned __int64 i = 0, numcomps = components.numenabled; i < numcomps; ++i) {
        const STransformAutoScaleCI &ci = components.entries[i];
        const STransformAutoScaleCD::SProperties &cd = (*datatable)[ci.dataidx];
        CTransfQ worldxform = tcs->ComputeLocalToWorldTransfQ(ci.htransf);
        C3Vector viewpos = worldxform.T() * viewmat;
        C4Vector projvec(1.0f, 0.0f, CMath::Max(nearplane, viewpos.z), 1.0f);
        projvec = projvec * projmat;
        projvec /= projvec.w * 2.0f;
        const float size = CMath::Max(CMath::Abs(projvec.x), CMath::Abs(projvec.y));
        float scaledsize = size;
        scaledsize = CMath::Max(scaledsize, cd.minscreenpercentage);
        scaledsize = CMath::Min(scaledsize, cd.maxscreenpercentage);
        tcs->DeferredSetLocalScale(ci.htransf, scaledsize / size);
    }
}
}

namespace NRadEngine {
int CTransformAutoScaleCS::Shutdown() {
    components.Shutdown();
    datatable = nullptr;
    return CComponentSystem::Shutdown();
}
}
