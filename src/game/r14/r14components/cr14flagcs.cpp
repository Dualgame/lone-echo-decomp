#include "engine/libs/gs/cgresourcetracker.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgcomputelighting.h"
#include "engine/libs/gs/compute/cgautoexposurecs.h"
#include "engine/libs/properties/cpropertylist.h"
#include "engine/libs/nodes/clevel.h"
#include "engine/libs/error/cerrmsg.h"
#include "engine/libs/game/cncagamespace.h"
#include "game/r14/r14components/cr14flagbasecs.h"
#include "game/r14/r14components/cr14flagcs.h"
#include "engine/libs/components/cphysicscs.h"
#include "engine/libs/components/ctransformcs.h"
#include "game/r14/r14components/cr14touchinteractcs.h"
#include "engine/libs/numerics/c33matrix.h"
#include "engine/libs/numerics/cobb.h"
#include "engine/libs/numerics/cray.h"
#include "engine/libs/numerics/csphere.h"
#include "engine/libs/numerics/intersections.h"
#include <float.h>
#include "engine/libs/essentials/safecast.h"
#include "engine/libs/components/ccomponenthandle.h"

namespace NRadEngine { namespace NRadGame {
int CR14FlagCS::InitNetFlagCI(SR14FlagCI &ci, const SR14FlagCD::SProperties &cd, SComponentID compid, SCompactPoolHandle comphandle, unsigned __int64 dataidx, void *context) {
    ci.dataidx = uint32_(dataidx);
    ci.xfhandle = xfcs->Component(compid.actor, kEmptySymbol);
    if (!xfcs->IsComponentValid(ci.xfhandle))
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14flagcs.cpp", 43, RAD_SYM("RAD:DATA ERROR"), "Failed to initialize because couldn't find the transform component on the actor");
    ci.phhandle = phcs->Component(compid.actor, kEmptySymbol);
    if (!phcs->IsComponentValid(ci.phhandle))
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14flagcs.cpp", 48, RAD_SYM("RAD:DATA ERROR"), "Failed to initialize CR14FlagCS because couldn't find the physics component on the actor");
    ci.touchinteracthandle.Find(gamespace, compid.actor, kEmptySymbol);
    ci.flags.SetTo(1, 1);
    ci.closestbasecompidx = (unsigned int)-1;
    ci.positionscored = C3Vector::zero;
    ci.initialpos = xfcs->LocalPosition(ci.xfhandle);
    return 0;
}
}}
namespace NRadEngine {
namespace NRadGame {
int CR14FlagCS::InitializeNetFlagCIBaseData()
{
    CR14FlagBaseCS::MT *basecs = static_cast<CR14FlagBaseCS::MT *>(GameSpaceMT()->FindComponentSystem(RAD_SYM("R14FlagBase")));
    if (!basecs)
        return 0;
    for (unsigned short i = 0; i < components.numitems; ++i) {
        const SR14FlagCD::SProperties &props = (*datatable)[i];
        SR14FlagCI &ci = components.entries[i];
        const CSymbol64 basenodeid = props.homebaseactor.NodeID();
        CncaGameSpace *actorgs = 0;
        SActor actor((unsigned short)0xffff);
        ci.basehandle.index = 0xffff;
        if (!GameSpaceMT()->GetST()->Actor(basenodeid, actorgs, actor))
            return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14flagcs.cpp", 85, RAD_SYM("RAD:DATA ERROR"), "Flag has no home base associated with it");
        ci.basehandle = basecs->AnyComponent(actor);
    }
    return 0;
}
}
}

namespace NRadEngine {
NRadGame::CR14FlagCS::CR14FlagCS(const CComponentSystemInit &init) : CComponentSystem(init), datatable(nullptr)
{
}
}

namespace NRadEngine { namespace NRadGame {
CR14FlagCS::~CR14FlagCS() {}
}}

namespace NRadEngine {
namespace NRadGame {
int CR14FlagCS::Initialize()
{
    xfcs = GameSpaceMT()->GetST()->FindComponentSystem<CTransformCS>();
    if (!xfcs)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14flagcs.cpp", 111, RAD_SYM("RAD:CODE ERROR"), "CTransformCS not found in game space during Initialize");
    phcs = GameSpaceMT()->GetST()->FindComponentSystem<CPhysicsCS>();
    if (!phcs)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14flagcs.cpp", 116, RAD_SYM("RAD:CODE ERROR"), "CPhysicsCS not found in game space during Initialize");
    tics = GameSpaceMT()->GetST()->FindComponentSystem<CR14TouchInteractCS>();
    if (!tics)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14flagcs.cpp", 121, RAD_SYM("RAD:CODE ERROR"), "CR14TouchInteractCS not found in game space during Net Flag Initialize");
    int erval = CComponentSystem::Initialize();
    if (erval != 0)
        return erval;
    return InitializeComponentsFromData(datatable, components, &CR14FlagCS::InitNetFlagCI, 0);
}
}
}
namespace NRadEngine { namespace NRadGame {
int CR14FlagCS::Shutdown() {
    components.Shutdown();
    datatable = nullptr;
    return CComponentSystem::Shutdown();
}
}}

namespace NRadEngine {
extern const float kBaseSize;
namespace NRadGame {
void CR14FlagCS::Update()
{
    for (unsigned short i = 0; i < components.numenabled; ++i) {
        SR14FlagCI &ci = components.entries[i];
        CR14FlagBaseCS::MT *fbcs = gamespace->FindComponentSystemMT<CR14FlagBaseCS>();
        if (!fbcs)
            return;
        const unsigned __int64 numbasecomps = fbcs->BaseCount();
        const C3Vector flagpos = LocalPosition(components.HandleFromCompactIndex(i));
        ci.flags.SetTo(1u, 0, 0);
        ci.flags.SetTo(4u, 0, 0);
        unsigned short homebasecompidx = 0xffff;
        if (ci.basehandle.Valid())
            homebasecompidx = fbcs->ComponentIndex(ci.basehandle);
        ci.disttoclosestbase = FLT_MAX;
        ci.closestbasecompidx = 0xffffffff;
        for (unsigned short basecompidx = 0; basecompidx < numbasecomps; ++basecompidx) {
            const C3Vector basepos = fbcs->Position(basecompidx);
            const CSphere basesphere = fbcs->BaseSphere(basecompidx);
            const COBB baseobb = fbcs->BaseOBB(basecompidx);
            const float dist = (basepos - flagpos).Mag();
            if (dist < ci.disttoclosestbase) {
                ci.disttoclosestbase = dist;
                ci.closestbasecompidx = basecompidx;
            }
            unsigned int inbase = 0;
            const C3Vector zero_(0.0f);
            const CRay r(ci.lastpos, flagpos - ci.lastpos);
            if (basesphere.NotEmpty())
                inbase = IntersectsSweptPointSphere(r, basesphere, ci.positionscored);
            else if (!baseobb.HasZeroVolume()) {
                float t;
                inbase = IntersectsSweptPointOBB(r, baseobb, t, ci.positionscored);
            } else {
                const CSphere s(basepos, kBaseSize);
                inbase = IntersectsSweptPointSphere(r, s, ci.positionscored);
            }
            if (inbase) {
                ci.flags.SetTo(4u, 1, 0);
                if (homebasecompidx == basecompidx)
                    ci.flags.SetTo(1u, 1, 0);
            }
            CSphere zspheres[3];
            fbcs->GetScoreZones(basecompidx, zspheres[0], zspheres[1], zspheres[2]);
            const unsigned short lastzone = fbcs->ScoreZoneIndex(basecompidx, ci.lastpos);
            const unsigned short currzone = fbcs->ScoreZoneIndex(basecompidx, flagpos);
            if (lastzone != currzone) {
                const SCompactPoolHandle hcomp = components.HandleFromCompactIndex(i);
                ci.pointzonebarrierintersectionpt = (ci.lastpos + flagpos) * 0.5f;
                ci.pointzonebarrierintersectionteamid = uint16_(fbcs->TeamID(basecompidx));
                const C3Vector forward = (ci.pointzonebarrierintersectionpt - basepos).Normalized();
                const C3Vector up = C3Vector::unity;
                C3Vector right = C3Vector::Cross(up, forward);
                const float rlen = right.Mag();
                if (rlen != 0.0f)
                    right = right * (1.0f / rlen);
                const CQuaternion zr = CQuaternion::QFromRotationMatrix(C33Matrix(right, up, forward));
                ci.pointzonebarrierintersectionrotation = zr;
                EmitOnPointScoreZoneChanged(hcomp);
            }
        }
        ci.lastpos = flagpos;
    }
}
}
}

namespace NRadEngine { namespace NRadGame {
void CR14FlagCS::GetFlagsInEnemyBase(CSimpleTable<SCompactPoolHandle> &hndls, unsigned short basecompidx, unsigned int baseteamid) {
    hndls.SetUsed(0);
    for (unsigned short i = 0; i < components.numenabled; i++) {
        SR14FlagCI &ci = components.entries[i];
        const SR14FlagCD::SProperties &cd = (*datatable)[i];
        if (ci.closestbasecompidx == basecompidx && ci.flags.True(4) && cd.teamid != baseteamid && ci.flags.True(8)) {
            ci.flags.SetTo(8, 0);
            hndls.Grow(components.HandleFromCompactIndex(i));
        }
    }
}
}}
namespace NRadEngine { namespace NRadGame {
unsigned __int64 CR14FlagCS::FlagCount() const { return components.numenabled; }
}}

namespace NRadEngine { namespace NRadGame {
C3Vector CR14FlagCS::LocalPosition(SCompactPoolHandle hcomp) const
{
    const SR14FlagCI &ci = components.Get(hcomp);
    return xfcs->LocalPosition(ci.xfhandle);
}
}}

namespace NRadEngine { namespace NRadGame {
C3Vector CR14FlagCS::LastAttachedPosition(SCompactPoolHandle handle) const { return tics->LastHeldWorldPosition(components.Get(handle).touchinteracthandle.Component()); }
}}

namespace NRadEngine {
namespace NRadGame {
SCompactPoolHandle CR14FlagCS::HomeBaseHandle(SCompactPoolHandle hcomp) const
{
    const SR14FlagCI &ci = components.Get(hcomp);
    return ci.basehandle;
}

C3Vector CR14FlagCS::HomeBasePosition(SCompactPoolHandle hcomp) const
{
    const SCompactPoolHandle hbase = HomeBaseHandle(hcomp);
    CR14FlagBaseCS::MT *fbcs = gamespace->FindComponentSystemMT<CR14FlagBaseCS>();
    if (hbase.Valid()) {
        return fbcs->Position(fbcs->ComponentIndex(hbase));
    } else {
        const SR14FlagCI &ci = components.Get(hcomp);
        return ci.initialpos;
    }
}
}
}

namespace NRadEngine {
namespace NRadGame {
void CR14FlagCS::EnableScoring(SCompactPoolHandle hcomponent, unsigned int enable) {
    components.Get(hcomponent).flags.SetTo(0x8 , enable);
}
}
}

namespace NRadEngine { namespace NRadGame {
C3Vector CR14FlagCS::PositionScored(SCompactPoolHandle handle) const { return components.Get(handle).positionscored; }
}}

namespace NRadEngine { namespace NRadGame {
C3Vector CR14FlagCS::PointZoneBarrierIntersectionPt(SCompactPoolHandle handle) const { return components.Get(handle).pointzonebarrierintersectionpt; }
}}

namespace NRadEngine { namespace NRadGame {
CQuaternion CR14FlagCS::PointZoneBarrierIntersectionRotation(SCompactPoolHandle handle) const { return components.Get(handle).pointzonebarrierintersectionrotation; }
}}

namespace NRadEngine { namespace NRadGame {
unsigned short CR14FlagCS::PointZoneBarrierIntersectionTeamId(SCompactPoolHandle handle) const { return components.Get(handle).pointzonebarrierintersectionteamid; }
}}
