#include "game/r14/r14prencasystems/cr14touchinteractquery.h"
#include "game/r14/r14data/sr14meshhit.h"
#include "engine/libs/game/cncagamespace.h"
#include "engine/libs/simulation/cbvhtree.h"
#include "engine/libs/numerics/cray.h"
#include "engine/libs/numerics/ctransf.h"
#include "engine/libs/physics/cphbody.h"
#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/nodes/clevel.h"
#include "engine/libs/presence/cpresence.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/cphysicscs.h"
#include "game/r14/r14components/cr14leveltouchinteractcs.h"
#include "game/r14/r14components/cr14playernavcs.h"
#include "game/r14/r14components/cr14staticarttouchinteractcs.h"
#include "game/r14/r14components/cr14touchinteractcs.h"
#include "game/r14/r14components/r14playershareddata.h"
#include <float.h>
#include "engine/libs/essentials/csymbol64.h"

namespace NRadEngine { namespace NRadGame {
unsigned int CR14TouchInteractQuery::RayQueryStatic(const CncaGameSpace::MT *plrgamespace, const CRay &r, SMeshHit &outstatichit, float &outt) {
    CncaGameSpace::MT *hitgs = nullptr;
    SBVHHit hit;
    unsigned int staticintersected = plrgamespace->StaticRaycast(r, hit, hitgs);
    if (staticintersected) {
        outstatichit.gamespace = hitgs->LevelName();
        CTransfQ worldtolevel;
        hitgs->ComputeWorldToLevel(worldtolevel);
        outstatichit.phhitresult.colpt = (r.origin + r.dir * hit.t) * worldtolevel;
        outstatichit.phhitresult.colnml = hit.n * worldtolevel.R();
        outstatichit.phhitresult.colnml.Normalize();
        outstatichit.phhitresult.toc = hit.t;
        outstatichit.bvhuserdata = hit.userdata;
        outstatichit.phhitresult.hit = 0;
        outt = hit.t;
        return 1;
    }
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
unsigned int CR14TouchInteractQuery::RayQueryDynamic(const CncaGameSpace::MT *plrgamespace, const CRay &r, CPhId filterbybodyid, SMeshHit &outdynhit, float &outt) {
    unsigned int dynintersected = plrgamespace->IntersectDynamicBody(r, outdynhit.phhitresult, CFlagsT<unsigned int, 1>(0xb), filterbybodyid, 1);
    if (dynintersected) {
        outt = outdynhit.phhitresult.toc;
        const CPhBody *b = outdynhit.phhitresult.phtarget.ResolveBody();
        if (b && b->Context()) {
            if (b->Context()->IsType<CComponentSystem>())
                outdynhit.gamespace = static_cast<CComponentSystem *>(b->Context())->GameSpaceMT()->LevelName();
            else if (b->Context()->IsType<CLevel>())
                outdynhit.gamespace = static_cast<CLevel *>(b->Context())->AssetID();
        }
        if (b)
            outdynhit.phhitresult.colnml = b->SamplePointToNorm(outdynhit.phhitresult.smplept);
        return 1;
    }
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
static unsigned int RayQuery(const CncaGameSpace::MT *plrgamespace, const CRay &r, float maxdist, SMeshHit &outhit, CPhId filterbybodyid)
{
    RAD_ASSERT(plrgamespace != nullptr);
    SMeshHit statichit;
    SMeshHit dynhit;
    float statict = FLT_MAX;
    float dynt = FLT_MAX;
    unsigned int hitstatic = CR14TouchInteractQuery::RayQueryStatic(plrgamespace, r, statichit, statict);
    unsigned int hitdyn = CR14TouchInteractQuery::RayQueryDynamic(plrgamespace, r, filterbybodyid, dynhit, dynt);
    if (!hitstatic && !hitdyn)
        return 0;
    float closestt = FLT_MAX;
    if (hitdyn && hitstatic) {
        CPhBody *body = dynhit.phhitresult.phtarget.ResolveBody();
        if (body && body->Context() && body->Context()->IsType<CLevel>() && r.dir.Mag() * statict < maxdist)
            dynt = FLT_MAX;
        outhit = statict < dynt ? statichit : dynhit;
        closestt = statict < dynt ? statict : dynt;
    } else if (hitstatic) {
        outhit = statichit;
        closestt = statict;
    } else {
        outhit = dynhit;
        closestt = dynt;
    }
    if (r.dir.Mag() * closestt < maxdist)
        return 1;
    return 0;
}
}}

NRadEngine::NRadGame::CR14TouchInteractQuery::CR14TouchInteractQuery() : staticartcs(nullptr), lvlphcs(nullptr), gs(nullptr) {}

namespace NRadEngine { namespace NRadGame {
int CR14TouchInteractQuery::Initialize(CncaGameSpace::MT *gs_) {
    gs = (NRadEngine_CncaGameSpace_MT *)gs_;
    staticartcs = ((CncaGameSpace::MT *)gs)->GetST()->FindComponentSystem<CR14StaticArtTouchInteractCS>();
    lvlphcs = ((CncaGameSpace::MT *)gs)->GetST()->FindComponentSystem<CR14LevelTouchInteractCS>();
    return 0;
}
}}

namespace NRadEngine {
namespace NRadGame {
CComponentHandle<CR14TouchInteractCS> CR14TouchInteractQuery::HandleFromPhTarget(CPhTarget target, unsigned int hitstatic, CR14StaticArtTouchInteractCS *staticartcs, CR14LevelTouchInteractCS *lvlcs, EGrabTarget types, CLocalComponentHandle<CR14PlayerNavCS> &playernav)
{
    CComponentHandle<CR14TouchInteractCS> handle;
    CPhBody *body = target.ResolveBody();
    if (!body) {
        if ((types & eGTStatic) && hitstatic) {
            RAD_ASSERT(staticartcs != nullptr);
            SCompactPoolHandle statichandle = staticartcs->GetFreeHoldable();
            CR14TouchInteractCS *tics = staticartcs;
            handle.Set(tics->GetMT(), statichandle);
        }
    } else {
        CR14PlayerNavCS::MT *pncs = playernav.ComponentSystem<CR14PlayerNavCS>();
        CComponentHandle<CPhysicsCS> phcomp = CPhysicsCS::ComponentFromBody(body);
        SActorGUID actorid = CPhysicsCS::ActorFromBody(body);
        unsigned int validactor = actorid.actor.Valid();
        CR14TouchInteractCS *cs = nullptr;
        SCompactPoolHandle tihnd;
        if (validactor)
            FindAnyCompSystemAndPoolHandlePreferEnabled<CR14TouchInteractCS>(cs, tihnd, phcomp.GamespaceMT(), actorid.actor);
        if (cs) {
            CR14TouchInteractCS *foundcs = cs;
            SCompactPoolHandle hfound = tihnd;
            if (foundcs->Enabled(hfound) && (types & eGTTouch))
                handle.Set(foundcs->GetMT(), hfound);
        } else if ((types & (eGTDynamic | eGTLevel)) || ((types & eGTImmovable) && !pncs->CanMoveBody(playernav.Component(), *body))) {
            RAD_ASSERT(lvlcs != nullptr);
            SCompactPoolHandle dynhandle = lvlcs->GetFreeHoldable(body);
            CR14TouchInteractCS *tics = lvlcs;
            handle.Set(tics->GetMT(), dynhandle);
        }
    }
    if (handle.Valid() && !handle.ComponentSystem<CR14TouchInteractCS>()->ConstraintsRegistered())
        handle.Invalidate();
    return handle;
}
}
}

namespace NRadEngine {
namespace NRadGame {
}
}
namespace NRadEngine {
namespace NRadGame {
}
}
namespace NRadEngine {
namespace NRadGame {
CComponentHandle<CR14TouchInteractCS> CR14TouchInteractQuery::Query(const CRay &r, float maxdist, SMeshHit &outhit, EGrabTarget grabtargets, CPhId filterbybodyid)
{
    RAD_ASSERT(gs != nullptr);
    CR14TouchInteractCS::SR14TouchInteractQuery query(r.origin);
    CR14TouchInteractCS::FindClosestGrabbableGlobal((CncaGameSpace::MT *)gs, query);
    if (query.handle.Valid())
        return query.handle;
    outhit = SMeshHit();
    if (!RayQuery((const CncaGameSpace::MT *)gs, r, maxdist, outhit, filterbybodyid))
        return CComponentHandle<CR14TouchInteractCS>();
    return HandleFromPhTarget(outhit.phhitresult.phtarget, outhit.HitStaticGeo(), staticartcs, lvlphcs, grabtargets, hplayernav);
}
}
}
