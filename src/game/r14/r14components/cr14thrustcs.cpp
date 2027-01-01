#include "engine/libs/gs/cgresourcetracker.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgcomputelighting.h"
#include "engine/libs/gs/compute/cgautoexposurecs.h"
#include "engine/libs/properties/cpropertylist.h"
#include "engine/libs/nodes/clevel.h"
#include "game/r14/r14components/cr14thrustcs.h"
#include "game/r14/r14components/cr14playernavcs.h"
#include "components/cactorlodcs.h"
#include "components/sactor.h"
#include "containers/ccompactpool.h"
#include "game/cncagame.h"
#include <stddef.h>
namespace NRadEngine { class CPhysicsCS; }
namespace NRadEngine { class CTransformCS; }
namespace NRadEngine { namespace NRadGame { class CR14TouchInteractCS; }}
namespace NRadEngine { namespace NRadGame { namespace  {
struct SInitThrustCI {
public:
    ::NRadEngine::CPhysicsCS * pcs;
    ::NRadEngine::CTransformCS * tcs;
    ::NRadEngine::NRadGame::CR14TouchInteractCS * tics;
};
}}}
static_assert(sizeof(::NRadEngine::NRadGame::SInitThrustCI) == 24, "sizeof NRadEngine::NRadGame::SInitThrustCI");
static_assert(offsetof(::NRadEngine::NRadGame::SInitThrustCI, pcs) == 0, "offsetof NRadEngine::NRadGame::SInitThrustCI::pcs");
static_assert(offsetof(::NRadEngine::NRadGame::SInitThrustCI, tcs) == 8, "offsetof NRadEngine::NRadGame::SInitThrustCI::tcs");
static_assert(offsetof(::NRadEngine::NRadGame::SInitThrustCI, tics) == 16, "offsetof NRadEngine::NRadGame::SInitThrustCI::tics");

namespace NRadEngine { namespace NRadGame {
int CR14ThrustCS::InitThrustCI(SR14ThrustCI& ci,const SR14ThrustCD::SProperties&,SComponentID compid,SCompactPoolHandle,unsigned __int64 dataidx,void* userdata) {
    auto systems=static_cast<CComponentSystem**>(userdata);
    ci.dataidx=dataidx;
    ci.washeld=0;
    ci.touchinteract=systems[2]->Component(compid.actor,kEmptySymbol);
    ci.physics=systems[0]->Component(compid.actor,kEmptySymbol);
    ci.transform=systems[1]->Component(compid.actor,kEmptySymbol);
    return 0;
}
}}

namespace NRadEngine {
void NRadGame::CR14ThrustCS::OnComponentDisabled(SCompactPoolHandle hcomp)
{
    CComponentHandle<NRadGame::CR14PlayerNavCS> & pn = playernav;
    NRadGame::CR14PlayerNavCS::MT * pncs = pn.ComponentSystem<NRadGame::CR14PlayerNavCS>();
    if (!pncs)
        return;

    NRadGame::SR14ThrustCI & ci = components.Get(hcomp);
    if (ci.washeld) {
        unsigned short idx = components.GetEntryIndex(hcomp);
        SCompactPoolHandle navcomp = pn.comp;
        if (pn.transerable) {
            NRadGame::CR14PlayerNavCS::MT * current = pn.ComponentSystem<NRadGame::CR14PlayerNavCS>();
            if (current) {
                SActorGUID guid = pn.game->CurrentActorGUID(SActorGUID(pn.gamespace, pn.actor));
                navcomp = current->Component(guid.actor, pn.compname);
            }
        }
        pncs->DeferredRemoveExternalForce(navcomp, components.owners[idx].actor);
    }
    ci.washeld = 0;
}
}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/error/cerrordb.h"
#include "engine/libs/game/cncagamespace.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/components/ctransformcs.h"
#include "engine/libs/components/cphysicscs.h"
#include "game/r14/r14components/cr14playernavcs.h"
#include "game/r14/r14components/cr14touchinteractcs.h"
#include "game/r14/r14utils/cr14utils.h"
namespace NRadEngine { namespace NRadGame {
int CR14ThrustCS::Initialize() {
    RAD_RETURN_ON_ERROR(CComponentSystem::Initialize());
    playernav.Find(gamespace, CR14Utils::kActorIDPlayer, kEmptySymbol);
    if (!playernav.Valid())
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14thrustcs.cpp", 0x59, RAD_SYM("RAD:DATA ERROR"), "Could not find player nav component on player!");
    SInitThrustCI init;
    init.pcs = gamespace->GetST()->FindComponentSystem<CPhysicsCS>();
    init.tics = gamespace->GetST()->FindComponentSystem<CR14TouchInteractCS>();
    init.tcs = gamespace->GetST()->FindComponentSystem<CTransformCS>();
    return InitializeComponentsFromData(datatable, components, &CR14ThrustCS::InitThrustCI, &init);
}
}}

namespace NRadEngine {
namespace NRadGame {
int CR14ThrustCS::Shutdown()
{
    CR14PlayerNavCS::MT *playercs = playernav.ComponentSystem<CR14PlayerNavCS>();
    if (playercs) {
        for (unsigned short i = 0; i < components.numitems; ++i) {
            SR14ThrustCI &ci = components.entries[i];
            if (ci.washeld)
                playercs->DeferredRemoveExternalForce(playernav.Component(), components.owners[i].actor);
        }
    }
    components.Shutdown();
    datatable = nullptr;
    return CComponentSystem::Shutdown();
}
}
}

#include "engine/libs/simulation/cclock.h"
#include "engine/libs/numerics/cmath.h"
#include <float.h>
namespace NRadEngine {
namespace NRadGame {
void CR14ThrustCS::Update()
{
    float dt = GameSpaceClock()->TimeDelta();
    CPhysicsCS::MT *physicscs = gamespace->FindComponentSystemMT<CPhysicsCS>();
    CTransformCS::MT *transformcs = gamespace->FindComponentSystemMT<CTransformCS>();
    CR14TouchInteractCS::MT *touchinteractcs = gamespace->FindComponentSystemMT<CR14TouchInteractCS>();
    CR14PlayerNavCS::MT *playercs = playernav.ComponentSystem<CR14PlayerNavCS>();
    for (unsigned short i = 0; i < components.numenabled; ++i) {
        SR14ThrustCI &ci = components.entries[i];
        const SR14ThrustCD::SProperties &cd = (*datatable)[ci.dataidx];
        CTransfQ refpointtf = transformcs->ComputeLocalToWorldTransfQ(ci.transform);
        refpointtf.Prepend(cd.refpoint);
        C3Vector thrustdir = refpointtf.R().LeftMultUnitZ();
        C3Vector velocity = physicscs->LocalVelocity(ci.physics);
        CTransfQ parenttoworld = transformcs->ComputeParentToWorldTransfQ(ci.transform);
        velocity = velocity * parenttoworld.R();
        float speed = velocity.Dot(thrustdir);
        if (speed < cd.maxspeed) {
            float deltaspeed = cd.accel * dt;
            deltaspeed = CMath::Min(deltaspeed, cd.maxspeed - speed);
            velocity += thrustdir * deltaspeed;
            velocity = velocity * parenttoworld.Inverse().R();
            physicscs->DeferredSetLocalVelocity(ci.physics, velocity);
        }
        if (touchinteractcs && touchinteractcs->IsComponentValid(ci.touchinteract)) {
            unsigned int held = touchinteractcs->Held(ci.touchinteract);
            if (held) {
                if (!ci.washeld) {
                    playercs->DeferredAddExternalForce(playernav.Component(), components.owners[i].actor, thrustdir, cd.maxspeed, cd.accel, FLT_MAX);
                    ci.washeld = 1;
                } else {
                    playercs->DeferredUpdateExternalForce(playernav.Component(), components.owners[i].actor, thrustdir, cd.maxspeed, cd.accel, FLT_MAX);
                }
            } else if (ci.washeld) {
                playercs->DeferredRemoveExternalForce(playernav.Component(), components.owners[i].actor);
                ci.washeld = 0;
            }
        }
    }
}
}
}
