#include "engine/libs/gs/cgresourcetracker.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgcomputelighting.h"
#include "engine/libs/gs/compute/cgautoexposurecs.h"
#include "engine/libs/numerics/ctransf.h"
#include "engine/libs/numerics/cobb.h"
#include "engine/libs/numerics/csphere.h"
#include "engine/libs/essentials/csymbol64.h"

#include "game/r14/r14components/cr14pointscanoverridecs.h"
#include "engine/libs/game/cncagamespace.h"
#include "containers/ctable.h"
#include "essentials/cmemorycontext.h"
#include "engine/libs/threading/cthreaddata.h"
#include "engine/libs/error/errormacros.h"

namespace NRadEngine { namespace NRadGame {
int CR14PointScanOverrideCS::InitPointScanOverrideCI(SR14PointScanOverrideCI &ci, const SR14PointScanOverrideCD::SProperties &, SComponentID, SCompactPoolHandle, unsigned __int64 dataidx, void *) {
    ci.dataidx = dataidx;
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
CR14PointScanOverrideCS::CR14PointScanOverrideCS(const CComponentSystemInit& init)
    : CComponentSystem(init), datatable(0) {}
}}

namespace NRadEngine { namespace NRadGame {
CR14PointScanOverrideCS::~CR14PointScanOverrideCS() {}
}}

namespace NRadEngine { namespace NRadGame {

int CR14PointScanOverrideCS::Initialize() {
    RAD_RETURN_ON_ERROR(CComponentSystem::Initialize());
    RAD_RETURN_ON_ERROR(InitializeComponentsFromData(datatable, components, &CR14PointScanOverrideCS::InitPointScanOverrideCI, 0));
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14PointScanOverrideCS::Shutdown() {
    components.Shutdown();
    datatable = nullptr;
    return CComponentSystem::Shutdown();
}
}}

namespace NRadEngine { namespace NRadGame {
CSymbol64 CR14PointScanOverrideCS::OverrideName(const C3Vector &pointws) const
{
    CTransfQ worldtolevel(C3Vector(0.0f), CQuaternion(), 1.0f);
    gamespace->ComputeWorldToLevel(worldtolevel);
    const C3Vector pointls = pointws * worldtolevel;
    const unsigned short iused = components.numenabled;
    for (unsigned short i = 0; i < iused; ++i) {
        const SR14PointScanOverrideCD::SProperties &cd = (*datatable)[components.entries[i].dataidx];
        const CTable<COBB> &boxes = cd.boxes;
        const CTable<CSphere> &spheres = cd.spheres;
        for (unsigned __int64 j = 0; j < boxes.Used(); ++j) {
            if (boxes[j].Encloses(pointls))
                return cd.resourcename;
        }
        for (unsigned __int64 j = 0; j < spheres.Used(); ++j) {
            if (spheres[j].Encloses(pointls))
                return cd.resourcename;
        }
    }
    return kEmptySymbol;
}
}}

namespace NRadEngine { namespace NRadGame {
CSymbol64 CR14PointScanOverrideCS::OverrideNameGlobal(const C3Vector& pointws, CncaGameSpace::MT* gs)
{
    CMemParmsT<unsigned __int64> mparms(gs->NumGameSpaces(), 0, CThreadData<CStackAllocator, 0>::Instance());
    CTable<CR14PointScanOverrideCS::MT*> scs(mparms);
    gs->GlobalFindComponentSystemMT<CR14PointScanOverrideCS>(&scs);
    for (unsigned __int64 i = 0, iused = scs.Used(); i < iused; ++i)
    {
        CSymbol64 result = scs[i]->OverrideName(pointws);
        if (result != kEmptySymbol)
            return result;
    }
    return kEmptySymbol;
}
}}
