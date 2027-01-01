#include "game/r14/r14components/cr14stickysurfacecs.h"
#include "components/ctransformcs.h"
#include "containers/ccompactpool.h"
#include "components/scomponentid.h"
#include "nodes/ccameranode.h"
#include "engine/libs/components/ctransformcs.h"
#include <stddef.h>
namespace NRadEngine { class CTransformCS; }
namespace NRadEngine { namespace NRadGame { namespace  {
struct SInitStickySurfaceCI {
public:
    ::NRadEngine::CTransformCS * tcs;
};
}}}
static_assert(sizeof(::NRadEngine::NRadGame::SInitStickySurfaceCI) == 8, "sizeof NRadEngine::NRadGame::SInitStickySurfaceCI");
static_assert(offsetof(::NRadEngine::NRadGame::SInitStickySurfaceCI, tcs) == 0, "offsetof NRadEngine::NRadGame::SInitStickySurfaceCI::tcs");
#include "engine/libs/error/errormacros.h"
#include "engine/libs/error/cerrordb.h"
#include "engine/libs/game/cncagamespace.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/numerics/ccylinder.h"
#include "engine/libs/numerics/cobb.h"
#include "engine/libs/numerics/cquaternion.h"
#include "engine/libs/numerics/ctransf.h"

namespace NRadEngine {
int NRadEngine::NRadGame::CR14StickySurfaceCS::InitStickySurfaceCI(NRadEngine::NRadGame::SR14StickySurfaceCI &ci, const NRadEngine::NRadGame::SR14StickySurfaceCD::SProperties &cd, NRadEngine::SComponentID compid, NRadEngine::SCompactPoolHandle comphandle, unsigned __int64 dataidx, void *context)
{
    ci.dataidx = dataidx;
    NRadEngine::CTransformCS *tcs = *static_cast<NRadEngine::CTransformCS **>(context);
    ci.th.Set(tcs->GetMT(), tcs->Component(compid.actor, NRadEngine::kEmptySymbol));
    return 0;
}
}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14StickySurfaceCS::InVolume(SR14StickySurfaceCI &ci, C3Vector localpos, unsigned int dynamic) {
    const SR14StickySurfaceCD::SProperties &cd = (*datatable)[ci.dataidx];
    COBB volume = cd.volume;
    if (dynamic)
        volume = cd.volume.Transform(ci.th.ComponentSystem<CTransformCS>()->ComputeLocalToLevelTransfQ(ci.th.Component()));
    if (!cd.cylinder)
        return volume.Intersects(localpos);
    const CQuaternion &q = volume.Orientation();
    C3Vector axis(0.0f);
    float radius = 0.0f;
    switch (cd.cylinderaxis) {
    case 0:
        axis = q.LeftMultUnitX();
        radius = volume.HalfDims().y;
        break;
    case 1:
        axis = q.LeftMultUnitY();
        radius = volume.HalfDims().x;
        break;
    case 2:
        axis = q.LeftMultUnitZ();
        radius = volume.HalfDims().y;
        break;
    }
    axis *= volume.AxisMag(cd.cylinderaxis);
    CCylinder cylinder(volume.Center() - axis * q, axis * 2.0f, radius);
    return cylinder.Intersects(localpos);
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14StickySurfaceCS::Initialize() {
    RAD_RETURN_ON_ERROR(CComponentSystem::Initialize());
    SInitStickySurfaceCI init;
    init.tcs = gamespace->GetST()->FindComponentSystem<CTransformCS>();
    return InitializeComponentsFromData(datatable, components, &CR14StickySurfaceCS::InitStickySurfaceCI, &init);
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14StickySurfaceCS::Shutdown() {
    components.Shutdown();
    datatable = nullptr;
    return CComponentSystem::Shutdown();
}
}}
