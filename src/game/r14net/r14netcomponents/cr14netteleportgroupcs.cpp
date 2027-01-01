#include "game/r14net/r14netcomponents/cr14netteleportgroupcs.h"
#include "components/ccomponentsystem.h"
#include "engine/libs/essentials/safecast.h"

namespace NRadEngine { namespace NRadGame {
int CR14NetTeleportGroupCS::InitNetTeleportGroupCI(SR14NetTeleportGroupCI &ci, const SR14NetTeleportGroupCD::SProperties &cd, SComponentID compid, SCompactPoolHandle comphandle, unsigned __int64 dataidx, void *context) {
    ci.dataidx = uint16_(dataidx);
    return 0;
}
}}

namespace NRadEngine {
namespace NRadGame {

int CR14NetTeleportGroupCS::Initialize()
{
    int erval = CComponentSystem::Initialize();
    if (!erval)
        erval = InitializeComponentsFromData(datatable, components, &CR14NetTeleportGroupCS::InitNetTeleportGroupCI, 0);
    return erval;
}

}
}
namespace NRadEngine { namespace NRadGame {
int CR14NetTeleportGroupCS::Shutdown() {
    components.Shutdown();
    datatable = nullptr;
    return CComponentSystem::Shutdown();
}
}}

namespace NRadEngine { namespace NRadGame {
CTransfQ CR14NetTeleportGroupCS::FindTeleportLocation(SCompactPoolHandle hpool) const {
    const SR14NetTeleportGroupCI &ci = components.Get(hpool);
    const SR14NetTeleportGroupCD::SProperties &cd = (*datatable)[ci.dataidx];
    if (cd.transforms.Used() > 0)
        return cd.transforms[0];
    return CTransfQ(C3Vector(0.0f), CQuaternion(), 1.0f);
}
}}
