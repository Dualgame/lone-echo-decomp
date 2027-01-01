#include "game/r14/r14components/cr14flagbasecs.h"
#include "numerics/c3vector.h"
#include "numerics/cmath.h"
#include "numerics/csphere.h"
#include "nodes/ccameranode.h"
#include "game/r14/r14utils/cr14damagetypes.h"
#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/components/ctransformcs.h"
#include "engine/libs/error/cerrmsg.h"
#include "engine/libs/essentials/safecast.h"
#include "engine/libs/game/cncagamespace.h"
#include "game/r14/r14components/cr14flagcs.h"
#include "engine/libs/logging/writelog.h"
#include "engine/libs/containers/csimpletable.h"
#include "engine/libs/containers/cstackallocator.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/threading/cthreaddata.h"
#include "engine/libs/numerics/ctransf.h"

namespace NRadEngine {
namespace NRadGame {
int CR14FlagBaseCS::InitNetFlagBaseCI(SR14FlagBaseCI &ci, const SR14FlagBaseCD::SProperties &props, SComponentID compid, SCompactPoolHandle, unsigned __int64 dataidx, void *)
{
    ci.dataidx = uint32_(dataidx);
    ci.xfhandle = xfcs->Component(compid.actor, kEmptySymbol);
    if (!xfcs->IsComponentValid(ci.xfhandle))
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14flagbasecs.cpp", 61, RAD_SYM("RAD:DATA ERROR"), "Failed to initialize because couldn't find the transform component on the actor");
    if (props.respawnsphere.r > 0.0f) {
        ci.respawnrule = SR14FlagBaseCI::eUseSphere;
    } else if (props.respawnbox.halfdims.x != 0.0f && props.respawnbox.halfdims.y != 0.0f && props.respawnbox.halfdims.z != 0.0f) {
        ci.respawnrule = SR14FlagBaseCI::eUseBox;
    } else {
        ci.respawnrule = SR14FlagBaseCI::eUseDistance;
    }
    ci.lastscorepointvalue = 0;
    ci.lastscoreteamid = 0;
    return 0;
}
}
}

namespace NRadEngine { namespace NRadGame {
CR14FlagBaseCS::CR14FlagBaseCS(const CComponentSystemInit &init) : CComponentSystem(init), datatable(nullptr), components() {}
}}

namespace NRadEngine { namespace NRadGame {
CR14FlagBaseCS::~CR14FlagBaseCS() {}
}}

namespace NRadEngine {
namespace NRadGame {
int CR14FlagBaseCS::Initialize()
{
    flagcs = static_cast<CR14FlagCS::MT *>(GameSpaceMT()->FindComponentSystem(RAD_SYM("R14Flag")));
    if (!flagcs)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14flagbasecs.cpp", 99, RAD_SYM("RAD:CODE ERROR"), "NetFlagCS not found in game space during CR14FlagBaseCS::Initialize");
    xfcs = static_cast<CTransformCS::MT *>(GameSpaceMT()->FindComponentSystem(RAD_SYM("ncaTransform")));
    if (!xfcs)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14flagbasecs.cpp", 104, RAD_SYM("RAD:CODE ERROR"), "CTransformCS not found in game space during CR14FlagBaseCS::Initialize");
    phcs = static_cast<CPhysicsCS::MT *>(GameSpaceMT()->FindComponentSystem(RAD_SYM("ncaPhysics")));
    if (!phcs)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14flagbasecs.cpp", 109, RAD_SYM("RAD:CODE ERROR"), "PhysicsCS not found in game space during CR14FlagBaseCS::Initialize");
    int erval = CComponentSystem::Initialize();
    if (erval != 0)
        return erval;
    return InitializeComponentsFromData(datatable, components, &CR14FlagBaseCS::InitNetFlagBaseCI, 0);
}
}
}
namespace NRadEngine { namespace NRadGame {
int CR14FlagBaseCS::Shutdown() {
    components.Shutdown();
    datatable = nullptr;
    return CComponentSystem::Shutdown();
}
}}

namespace NRadEngine {
namespace NRadGame {
void CR14FlagBaseCS::Update()
{
    CMemParmsT<unsigned __int64> mparms(flagcs->FlagCount(), 0, CThreadData<CStackAllocator, 0>::Instance());
    CSimpleTable<SCompactPoolHandle> flagsinbase(mparms);
    for (unsigned short i = 0; i < components.numenabled; ++i) {
        const SR14FlagBaseCD::SProperties &props = (*datatable)[i];
        SR14FlagBaseCI &ci = components.entries[i];
        SCompactPoolHandle hbase = components.HandleFromCompactIndex(i);
        flagcs->GetFlagsInEnemyBase(flagsinbase, i, (unsigned int)props.teamid);
        const unsigned __int64 numflags = flagsinbase.Used();
        for (unsigned __int64 j = 0; j < numflags; ++j) {
            const SCompactPoolHandle hflag = flagsinbase[j];
            unsigned __int64 points = zone0pointvalue;
            C3Vector lastposition = flagcs->LastAttachedPosition(hflag);
            const unsigned short zone = ScoreZoneIndex(i, lastposition);
            if (zone == 1)
                points = zone0pointvalue;
            else if (zone == 2)
                points = zone1pointvalue;
            else if (zone == 3)
                points = zone2pointvalue;
            ci.lastscorepointvalue = uint16_(points);
            ci.lastscoreteamid = uint16_(props.teamid == 0 ? 1 : 0);
            EmitOnScore(hbase);
            do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "EmitOnScore: team(%u) , point value(%u)", ci.lastscoreteamid, ci.lastscorepointvalue); } while (0);
        }
    }
}
}
}

namespace NRadEngine {
namespace NRadGame {
C3Vector CR14FlagBaseCS::Position(unsigned short compidx) const
{
    const SR14FlagBaseCI &ci = components.entries[compidx];
    return xfcs->ComputeLocalToLevelTransfQ(ci.xfhandle).t;
}
}
}

namespace NRadEngine {
namespace NRadGame {

static inline unsigned int ZoneNotEmpty(const CSphere &s)
{
    return s.r > 0.0f;
}

static inline unsigned int ZoneContains(const CSphere &s, const C3Vector &p)
{
    return s.SquaredD(p) < CMath::Square(s.r);
}

unsigned short CR14FlagBaseCS::ScoreZoneIndex(unsigned short compidx, C3Vector pos) const
{
    const SR14FlagBaseCD::SProperties& cd = (*datatable)[compidx];
    if (ZoneNotEmpty(cd.scorezone0) && ZoneContains(cd.scorezone0, pos))
        return 1;
    if (ZoneNotEmpty(cd.scorezone1) && ZoneContains(cd.scorezone1, pos))
        return 2;
    if (ZoneNotEmpty(cd.scorezone2) && ZoneContains(cd.scorezone2, pos))
        return 3;
    return 0;
}

}
}

namespace NRadEngine { namespace NRadGame {
unsigned __int64 CR14FlagBaseCS::zone0pointvalue = 1;
unsigned __int64 CR14FlagBaseCS::zone1pointvalue = 2;
unsigned __int64 CR14FlagBaseCS::zone2pointvalue = 3;
}}

namespace NRadEngine { namespace NRadGame {
CSphere CR14FlagBaseCS::BaseSphere(unsigned short compidx) const { return (*datatable)[compidx].goalsphere; }
}}

namespace NRadEngine { namespace NRadGame {
CSphere CR14FlagBaseCS::ShotOnGoalSphere(SCompactPoolHandle hnd) const { return (*datatable)[components.GetEntryIndex(hnd)].shotongoalsphere; }
}}

namespace NRadEngine { namespace NRadGame {
COBB CR14FlagBaseCS::BaseOBB(unsigned short compidx) const { return (*datatable)[compidx].goalbox; }
}}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14FlagBaseCS::TeamID(unsigned short compidx) const { return (unsigned int)(*datatable)[compidx].teamid; }
}}

namespace NRadEngine { namespace NRadGame {
unsigned short CR14FlagBaseCS::LastScoreTeam(SCompactPoolHandle hndl) const { return components.Get(hndl).lastscoreteamid; }
}}

namespace NRadEngine { namespace NRadGame {
unsigned short CR14FlagBaseCS::LastScorePointAmount(SCompactPoolHandle hndl) const { return components.Get(hndl).lastscorepointvalue; }
}}

namespace NRadEngine { namespace NRadGame {
unsigned short CR14FlagBaseCS::ScoreZoneIndex(SCompactPoolHandle hndl, C3Vector pos) const { return ScoreZoneIndex(components.GetEntryIndex(hndl), pos); }
void CR14FlagBaseCS::GetScoreZones(unsigned short compidx, CSphere &z0, CSphere &z1, CSphere &z2) const {
    const SR14FlagBaseCD::SProperties &cd = (*datatable)[compidx];
    z0 = cd.scorezone0;
    z1 = cd.scorezone1;
    z2 = cd.scorezone2;
}
}}
