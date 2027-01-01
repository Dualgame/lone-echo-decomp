#include <stddef.h>
namespace NRadEngine { class CPhysicsCS; }
namespace NRadEngine { namespace NRadGame { namespace  {
struct SInitInAtmosphereCI {
public:
    ::NRadEngine::CPhysicsCS * pcs;
};
}}}
static_assert(sizeof(::NRadEngine::NRadGame::SInitInAtmosphereCI) == 8, "sizeof NRadEngine::NRadGame::SInitInAtmosphereCI");
static_assert(offsetof(::NRadEngine::NRadGame::SInitInAtmosphereCI, pcs) == 0, "offsetof NRadEngine::NRadGame::SInitInAtmosphereCI::pcs");
#include "game/r14/r14components/cr14inatmospherecs.h"
#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/game/cgamesavestream.h"
namespace NRadEngine {
namespace NRadGame {
int SR14InAtmosphereCI::SaveLoad(CGameSaveStream &s, CComponentSystem &, SCompactPoolHandle) {
    s.Copy(inatmosphere);
    return 0;
}
}
}

#include "engine/libs/error/cerrordb.h"
#include "game/r14/r14utils/cr14utils.h"
#include "engine/libs/components/ctransformcs.h"
#include "engine/libs/components/cphysicscs.h"
#include "engine/libs/game/cncagamespace.h"
#include "engine/libs/physics/cphbody.h"
namespace NRadEngine {
namespace NRadGame {
int CR14InAtmosphereCS::InitInAtmosphereCI(SR14InAtmosphereCI &ci, const SR14InAtmosphereCD::SProperties &cd, SComponentID compid, SCompactPoolHandle comphandle, unsigned __int64 dataidx, void *context)
{
    ci.inatmosphere = cd.startinatmosphere;
    SInitInAtmosphereCI *init = static_cast<SInitInAtmosphereCI *>(context);
    SCompactPoolHandle ph = init->pcs->Component(compid.actor, kEmptySymbol);
    CPhBody *b = init->pcs->PrimaryBody(ph).ResolveBody();
    if (b)
        b->SetVisibleToEvents(1);
    return 0;
}
}
}

namespace NRadEngine { namespace NRadGame {
int CR14InAtmosphereCS::SaveLoadInternal(CGameSaveStream &s) { return SaveLoadComponentInstances(s, components); }
}}

namespace NRadEngine { namespace NRadGame {
int CR14InAtmosphereCS::SaveLoadComponentInternal(CGameSaveStream &s, SComponentID compid) { return SaveLoadComponentInstance(s, components, compid); }
}}

namespace NRadEngine {
namespace NRadGame {
int CR14InAtmosphereCS::Initialize()
{
    int erval = CComponentSystem::Initialize();
    if (erval != 0)
        return erval;
    SInitInAtmosphereCI init;
    init.pcs = gamespace->GetST()->FindComponentSystem<CPhysicsCS>();
    return InitializeComponentsFromData(datatable, components, &CR14InAtmosphereCS::InitInAtmosphereCI, &init);
}
}
}

namespace NRadEngine { namespace NRadGame {
int CR14InAtmosphereCS::Shutdown() {
    components.Shutdown();
    datatable = nullptr;
    return CComponentSystem::Shutdown();
}
}}
