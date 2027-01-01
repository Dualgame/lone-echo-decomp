#include "engine/libs/gs/cgresourcetracker.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgcomputelighting.h"
#include "engine/libs/gs/compute/cgautoexposurecs.h"
#include "engine/libs/properties/cpropertylist.h"
#include "engine/libs/nodes/clevel.h"
#include "game/r14/r14components/cr14inputpointercs.h"
#include "components/ccomponentsystem.h"
#include "game/r14/r14components/cr14playernavcs.h"
#include "essentials/csymbol64.h"
#include "engine/libs/components/ccanvasuics.h"
#include "engine/libs/containers/cstackallocator.h"
#include "engine/libs/threading/cthreaddata.h"
#include <math.h>
#include "game/r14/r14utils/cr14utils.h"

namespace NRadEngine {

template <>
CComponentHandle<NRadGame::CR14PlayerNavCS>::CComponentHandle()
    : game(nullptr), gamespace(CSymbol64(-1LL)), compsys(CSymbol64(-1LL)), actor(), comp(), compname(CSymbol64(-1LL)) {}

}

namespace NRadEngine {
namespace NRadGame {

CR14InputPointerCS::CR14InputPointerCS(const CComponentSystemInit & init)
    : CComponentSystem(init), datatable(nullptr), components(), playercshandle() {}

}
}

namespace NRadEngine { namespace NRadGame {
CR14InputPointerCS::~CR14InputPointerCS() {}
}}

namespace NRadEngine { namespace NRadGame {
void CR14InputPointerCS::SetData(const CTableXT<SR14InputPointerCD::SProperties> *p) { datatable = p; }
}}

namespace NRadEngine {
namespace NRadGame {
int CR14InputPointerCS::Initialize()
{
    int erval = CComponentSystem::Initialize();
    if (erval != 0)
        return erval;
    playercshandle.Find(gamespace, CR14Utils::kActorIDPlayer, kEmptySymbol);
    return InitializeComponentsFromData(datatable, components, &CR14InputPointerCS::InitInputPointerCI, 0);
}
}
}

namespace NRadEngine { namespace NRadGame {
int CR14InputPointerCS::Shutdown() {
    components.Shutdown();
    datatable = nullptr;
    return CComponentSystem::Shutdown();
}
}}

namespace NRadEngine {
extern const float kButtonFingerHoverDistance;
namespace NRadGame {
void CR14InputPointerCS::Update()
{
    CR14PlayerNavCS::MT *playercs = playercshandle.ComponentSystem<CR14PlayerNavCS>();
    SCompactPoolHandle hplayernavpool = playercshandle.Component();
    C3Vector indexpos[2] = {
        playercs->FinalRightIndexFingerTip(hplayernavpool),
        playercs->FinalLeftIndexFingerTip(hplayernavpool),
    };
    CMemParmsT<unsigned __int64> mp(gamespace->NumGameSpaces(), 0, CThreadData<CStackAllocator, 0>::Instance());
    CTable<CCanvasUICS::MT *> systable(mp);
    gamespace->GlobalFindComponentSystemMT<CCanvasUICS>(&systable);
    for (unsigned __int64 sysidx = 0; sysidx < systable.Used(); ++sysidx)
    {
        CCanvasUICS::MT *cs = systable[sysidx];
        unsigned short numcomps = cs->NumEnabledComponents();
        for (unsigned short compidx = 0; compidx < numcomps; ++compidx)
        {
            SCompactPoolHandle hndl = cs->HandleFromIndex(compidx);
            C3Vector closestprojp(0.0f);
            C3Vector closestp(0.0f);
            float closestmag = HUGE_VALF;
            unsigned int isinteractive = cs->IsInteractive(hndl);
            if (isinteractive)
            {
                CTransfQ xf = cs->Transform(hndl);
                C3Vector canvaspos = xf.T();
                C3Vector canvasx = xf.R().TimesUnitX();
                C3Vector canvasy = xf.R().TimesUnitY();
                C3Vector canvasz = xf.R().TimesUnitZ();
                C2Vector extents = cs->CanvasWorldSize(hndl) * 0.5f;
                for (unsigned __int64 i = 0; i < 2; ++i)
                {
                    C3Vector fingerpos = indexpos[i];
                    C3Vector projp = C3Vector::ProjectionOnPlane(fingerpos - canvaspos, canvasz) + canvaspos;
                    float x = (projp - canvaspos).Dot(canvasx);
                    float y = (projp - canvaspos).Dot(canvasy);
                    float xsign = CMath::Sign(x);
                    float ysign = CMath::Sign(y);
                    x = CMath::Min(CMath::Abs(x), extents.x);
                    y = CMath::Min(CMath::Abs(y), extents.y);
                    x *= xsign;
                    y *= ysign;
                    projp = canvaspos + canvasx * x + canvasy * y;
                    float mag = (projp - fingerpos).SquaredMag();
                    if (mag < closestmag)
                    {
                        closestprojp = projp;
                        closestp = fingerpos;
                        closestmag = mag;
                    }
                }
            }
            float hoverdistsqr = kButtonFingerHoverDistance * kButtonFingerHoverDistance;
            unsigned int enabled = closestmag <= hoverdistsqr && isinteractive;
            cs->EnablePointer(hndl, enabled);
            cs->SetPointerPosition(hndl, closestp, closestprojp);
        }
    }
}
}
}
