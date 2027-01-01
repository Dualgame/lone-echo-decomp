#include "engine/libs/gs/cgresourcetracker.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgcomputelighting.h"
#include "engine/libs/gs/compute/cgautoexposurecs.h"
#include "engine/libs/properties/cpropertylist.h"
#include "engine/libs/nodes/clevel.h"
#include "engine/libs/crypt/crypt.h"
#include "engine/libs/netservice/nstypes.h"
#include "game/r14net/r14netcommon/r14netconfig.h"
#include "game/r14/r14components/cr14rocketmancs.h"
#include "components/ccomponentsystem.h"
#include "game/r14/r14components/cr14touchinteractcs.h"
#include "game/r14/r14utils/cr14utils.h"
#include "engine/libs/components/ctransformcs.h"
#include "engine/libs/numerics/cquaternion.h"
#include "engine/libs/simulation/cclock.h"
#include "game/r14/r14components/cr14playernavcs.h"

namespace NRadEngine { namespace NRadGame {
int CR14RocketManCS::InitRocketManCI(SR14RocketManCI &ci, const SR14RocketManCD::SProperties &cd, SComponentID compid, SCompactPoolHandle comphandle, unsigned __int64 dataidx, void *context) {
    ci.dataidx = dataidx;
    ci.trans.Find(gamespace, compid.actor, kEmptySymbol);
    ci.ti.Find(gamespace, compid.actor, compid.componentname);
    ci.hplayer.Find(gamespace, CR14Utils::kActorIDPlayer, kEmptySymbol);
    RAD_ASSERT(ci.trans.Valid());
    RAD_ASSERT(ci.ti.Valid());
    ci.ti.ComponentSystem<CR14TouchInteractCS>()->GetST()->SetMoveablePriority(ci.ti.Component(), 10);
    return 0;
}
}}

namespace NRadEngine {
NRadGame::CR14RocketManCS::CR14RocketManCS(const CComponentSystemInit &init)
    : CComponentSystem(init), datatable(nullptr), components() {}
}

namespace NRadEngine { namespace NRadGame {
CR14RocketManCS::~CR14RocketManCS() {}
}}

namespace NRadEngine {
namespace NRadGame {
int CR14RocketManCS::Initialize() {
    RAD_RETURN_ON_ERROR(CComponentSystem::Initialize());
    return InitializeComponentsFromData(datatable, components, &CR14RocketManCS::InitRocketManCI, 0);
}
}
}

namespace NRadEngine {
namespace NRadGame {
void CR14RocketManCS::FlyMeToTheMoon()
{
    for (unsigned __int64 i = 0; i < components.numitems; ++i) {
        SR14RocketManCI &ci = components.entries[i];
        CR14TouchInteractCS::MT *tics = ci.ti.ComponentSystem<CR14TouchInteractCS>();
        SCompactPoolHandle ticomp = ci.ti.Component();
        CTransformCS::MT *transcs = ci.trans.ComponentSystem<CTransformCS>();
        SCompactPoolHandle transcomp = ci.trans.Component();
        CR14PlayerNavCS::MT *playernavcs = ci.hplayer.ComponentSystem<CR14PlayerNavCS>();
        SCompactPoolHandle hplayernavpool = ci.hplayer.Component();
        const unsigned int enabled = i < components.numenabled;
        if (tics->Held(ticomp)) {
            CTransfQ rockettrans = transcs->ComputeLocalToWorldTransfQ(transcomp);
            CQuaternion rocketori = rockettrans.R();
            rocketori.Normalize();
            float angle;
            C3Vector axis(0.0f);
            CQuaternion framedelta = ci.lastrocketori * rocketori.Inverse();
            framedelta.ToAngleAxis(angle, axis);
            if (angle > 0.392699093f)
                ci.curplayerori = rocketori;
            ci.lastrocketori = rocketori;
            if (tics->AttachedThisFrame(ticomp)) {
                ci.curplayerori = rocketori;
            } else if (enabled) {
                float dt = GameSpaceClock()->TimeDelta();
                CQuaternion targetori = rocketori;
                CQuaternion currenttodesired = ci.curplayerori * targetori.Inverse();
                currenttodesired = currenttodesired.Inverse();
                CQuaternion deltatoapply = CQuaternion::Slerp(0.75f * dt, CQuaternion(), currenttodesired);
                ci.curplayerori = deltatoapply * ci.curplayerori;
                ci.curplayerori.Normalize();
                playernavcs->DeferredRotatePlayer(hplayernavpool, deltatoapply, 0);
            }
            if (enabled)
                playernavcs->DeferredSetVelocity(hplayernavpool, rocketori.LeftMultUnitZ() * ci.speed);
        }
    }
}
}
}

namespace NRadEngine { namespace NRadGame {
int CR14RocketManCS::Shutdown() {
    components.Shutdown();
    datatable = nullptr;
    return CComponentSystem::Shutdown();
}
}}
