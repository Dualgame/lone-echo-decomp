#include "r14/r14components/cr14pointscancs.h"
namespace NRadEngine { namespace NRadGame {
}}
namespace NRadEngine { namespace NRadGame {
}}

#include "game/r14/r14components/cr14pointscancs.h"
#include "engine/libs/error/errormacros.h"
namespace NRadEngine { namespace NRadGame {
int CR14PointScanCS::InitScanCI(SR14PointScanCI &ci, const SR14PointScanCD::SProperties &, SComponentID, SCompactPoolHandle, unsigned __int64 dataidx, void *) {
    ci.dataidx = dataidx;
    return 0;
}

int CR14PointScanCS::Initialize() {
    RAD_RETURN_ON_ERROR(CComponentSystem::Initialize());
    RAD_RETURN_ON_ERROR(InitializeComponentsFromData(datatable, components, &CR14PointScanCS::InitScanCI, 0));
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14PointScanCS::Shutdown() {
    components.Shutdown();
    datatable = nullptr;
    return CComponentSystem::Shutdown();
}
}}
