#include "engine/libs/gs/cgresourcetracker.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgcomputelighting.h"
#include "engine/libs/gs/compute/cgautoexposurecs.h"
#include "engine/libs/properties/cpropertylist.h"
#include "engine/libs/nodes/clevel.h"
#include "game/r14/r14components/cr14areadialoguecs.h"
#include "components/ccomponentsystem.h"
#include "engine/libs/components/ctransformcs.h"
#include "engine/libs/game/cncagamespace.h"
#include "engine/libs/error/cerrmsg.h"
#include "engine/libs/containers/csimpletable.h"
#include "engine/libs/numerics/cobb.h"
#include "engine/libs/numerics/csphere.h"
#include "engine/libs/numerics/ctransf.h"
#include "game/r14/r14components/cr14playernavcs.h"
#include "game/r14/r14utils/cr14utils.h"

namespace NRadEngine { namespace NRadGame {
int CR14AreaDialogueCS::InitAreaDialogueCI(SR14AreaDialogueCI &ci, const SR14AreaDialogueCD::SProperties &cd, SComponentID compid, SCompactPoolHandle comphandle, unsigned __int64 dataidx, void *context) {
    ci.data = const_cast<SR14AreaDialogueCD::SProperties *>(&cd);
    ci.thandle = tcs->Component(compid.actor, kEmptySymbol);
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {

CR14AreaDialogueCS::CR14AreaDialogueCS(const ::NRadEngine::CComponentSystemInit & init)
    : CComponentSystem(init), datatable(nullptr), components(), active(), tcs(nullptr)
{
}

}}

namespace NRadEngine { namespace NRadGame {
CR14AreaDialogueCS::~CR14AreaDialogueCS()
{
}
}}

namespace NRadEngine {
namespace NRadGame {
int CR14AreaDialogueCS::Initialize()
{
    int erval = CComponentSystem::Initialize();
    if (erval != 0)
        return erval;
    tcs = gamespace->GetST()->FindComponentSystemMT<CTransformCS>();
    if (!tcs)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14areadialoguecs.cpp", 0x41, RAD_SYM("RAD:CODE ERROR"), "CTransformCS not found in game space during CR14AreaDialogueCS::Initialize");
    erval = InitializeComponentsFromData(datatable, components, &CR14AreaDialogueCS::InitAreaDialogueCI, 0);
    if (erval != 0)
        return erval;
    active.Setup(CMemParmsT<unsigned __int64>(components.numitems));
    return 0;
}
}
}

namespace NRadEngine { namespace NRadGame {
int CR14AreaDialogueCS::Shutdown() {
    components.Shutdown();
    datatable = nullptr;
    return CComponentSystem::Shutdown();
}
}}

namespace NRadEngine {
namespace NRadGame {
void CR14AreaDialogueCS::Update()
{
    active.RemoveAll();
    CComponentHandle<CR14PlayerNavCS> playernavcomphandle(gamespace, CR14Utils::kActorIDPlayer, kEmptySymbol);
    CR14PlayerNavCS::MT *playernavcs = playernavcomphandle.ComponentSystem<CR14PlayerNavCS>();
    if (!playernavcs)
        return;
    CTransfQS camera = playernavcs->FinalTransform(playernavcomphandle.Component());
    for (unsigned short i = 0; i < components.numenabled; ++i) {
        const SR14AreaDialogueCI &comp = components.entries[i];
        CTransfQ transform = tcs->ComputeWorldToLocalTransfQ(comp.thandle);
        C3Vector pt = camera.T() * transform;
        unsigned int intersects = 0;
        for (unsigned __int64 k = 0, kused = comp.data->spheres.Used(); k < kused && !intersects; ++k) {
            if (comp.data->spheres[k].Intersects(pt))
                intersects = 1;
        }
        for (unsigned __int64 k = 0, kused = comp.data->boxes.Used(); k < kused && !intersects; ++k) {
            if (comp.data->boxes[k].Intersects(pt))
                intersects = 1;
        }
        if (intersects) {
            SCompactPoolHandle handle = components.HandleFromCompactIndex(i);
            active.Grow(handle);
        }
    }
}
}
}
