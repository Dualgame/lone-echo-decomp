#include "game/rx/rxcomponents/crxrespawncs.h"
#include "numerics/ctransf.h"
#include "game/rx/rxcomponents/crxrespawntargetcs.h"
#include "engine/libs/components/ctransformcs.h"
#include "engine/libs/game/cncagamespace.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/game/cgamesavestream.h"
#include "engine/libs/numerics/cmath.h"
#include "engine/libs/error/errormacros.h"
#include "engine/libs/simulation/cclock.h"

namespace NRadEngine { namespace NRadGame {
int SRxRespawnCI::SaveLoad(CGameSaveStream &s, CComponentSystem &cs, SCompactPoolHandle hpool) {
    s.Copy(respawnsremaining);
    s.Copy(lastlsrespawn);
    s.Copy(timeoffscreen);
    s.Copy(respawning);
    s.Copy(ready);
    return 0;
}
}}

namespace NRadEngine {
namespace NRadGame {
int CRxRespawnCS::InitRespawnCI(SRxRespawnCI &ci, const SRxRespawnCD::SProperties &cd, SComponentID compid, SCompactPoolHandle hcomp, unsigned __int64 dataidx, void *data)
{
    ci.dataidx = dataidx;
    ci.respawnsremaining = cd.limit;
    ci.hself.Set(GetMT(), hcomp);
    ci.htransform.Find(gamespace, SActor(cd.lookup.actorid), CTransformCS::Identity_());
    if (gamespace->LevelName() == RAD_SYM("aln_rs1_int_060_pod_room") && cd.lookup.actornodeid == 0x9af04cf3360e9e04ull)
        ci.lastlsrespawn = ci.htransform.ComponentSystem<CTransformCS>()->ComputeLocalToLevelTransfQ(ci.htransform.Component()).T();
    else
        ci.lastlsrespawn = ci.htransform.ComponentSystem<CTransformCS>()->ComputeLocalToWorldTransfQ(ci.htransform.Component()).T();
    ci.timeoffscreen = 0.0f;
    CTableXT<CComponentHandle<CRxRespawnTargetCS> > &targets = respawntargets[ci.dataidx];
    targets.Setup(CMemParmsT<unsigned __int64>(cd.targets.Used(), 0, CMemoryContext::CurrentPtr()), 0);
    targets.GrowAll();
    for (unsigned __int64 i = 0, iused = targets.Used(); i < iused; ++i) {
        const SActorComponentPair &target = cd.targets[i];
        targets[i].Find(gamespace, target.actor.NodeID(), target.component);
        if (!targets[i].Valid())
            do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "'%s' / '%s' specified '%s' / '%s' as a RespawnTarget but could not be found.",
                gamespace->ActorShortDisplayName(compid.actor), cd.lookup.name.String(), target.actor.NodeID().String(), target.component.String()); } while (0);
    }
    return 0;
}
}
}

namespace NRadEngine {
namespace NRadGame {
int CRxRespawnCS::SaveLoadInternal(CGameSaveStream &s)
{
    CncaGame &game = *gamespace->GetST()->Game();
    unsigned __int64 n = respawntargets.Used();
    s.Copy(n);
    if (s.Loading())
        respawntargets.SetUsed(CMath::Min(n, respawntargets.Allocated()));
    for (unsigned __int64 i = 0; i < n; ++i) {
        unsigned __int64 count = 0;
        if (i < respawntargets.Used())
            count = respawntargets[i].Used();
        s.Copy(count);
        if (s.Loading() && i < respawntargets.Used())
            respawntargets[i].SetUsed(CMath::Min(count, respawntargets[i].Allocated()));
        for (unsigned __int64 j = 0; j < count; ++j) {
            CComponentHandle<CRxRespawnTargetCS> temp;
            (i < respawntargets.Used() && j < respawntargets[i].Used() ? respawntargets[i][j] : temp).SaveLoad(s, game);
        }
    }
    return SaveLoadComponentInstances(s, components);
}
}
}

namespace NRadEngine { namespace NRadGame {
int CRxRespawnCS::SaveLoadComponentInternal(CGameSaveStream &s, SComponentID compid) { return SaveLoadComponentInstance(s, components, compid); }
}}

namespace NRadEngine {
NRadGame::CRxRespawnCS::CRxRespawnCS(const CComponentSystemInit &init)
    : CComponentSystem(init), datatable(nullptr), components(), cameratrans(C3Vector(0.0f), CQuaternion(), 1.0f), callbacks(), lastcallbackhandle(0xffffffffffffffffull), respawntargets() {}
}

namespace NRadEngine { namespace NRadGame {
CRxRespawnCS::~CRxRespawnCS() {}
}}

namespace NRadEngine {
namespace NRadGame {
int CRxRespawnCS::Initialize()
{
    RAD_RETURN_ON_ERROR(CComponentSystem::Initialize());
    respawntargets.Setup(CMemParmsT<unsigned __int64>(datatable->Used(), 0, CMemoryContext::CurrentPtr()), 0);
    respawntargets.GrowAll();
    callbacks.Setup(CMemParmsT<unsigned __int64>(0x80, 0, CMemoryContext::CurrentPtr()));
    RAD_RETURN_ON_ERROR(InitializeComponentsFromData(datatable, components, &CRxRespawnCS::InitRespawnCI, 0));
    return 0;
}
}
}

namespace NRadEngine { namespace NRadGame {
int CRxRespawnCS::Shutdown() {
    components.Shutdown();
    datatable = nullptr;
    return CComponentSystem::Shutdown();
}
}}

namespace NRadEngine { namespace NRadGame {
void CRxRespawnCS::Update() {
    const float dt = GameSpaceClock()->TimeDelta();
    CTransfQ worldtolevel(C3Vector(0.0f), CQuaternion(), 1.0f);
    gamespace->ComputeWorldToLevel(worldtolevel);
    for (unsigned __int64 i = 0; i < components.numenabled; ++i) {
        SRxRespawnCI &ci = components.entries[i];
        const SRxRespawnCD::SProperties &cd = (*datatable)[ci.dataidx];
        ci.ready = 0;
        CTransfQ leveltf = ci.htransform.ComponentSystem<CTransformCS>()->ComputeLocalToWorldTransfQ(ci.htransform.Component());
        leveltf.Append(worldtolevel);
        C3Vector topos = leveltf.T() - cameratrans.T();
        ci.playerdist = topos.Mag();
        if (CMath::FuzzyCmpEQ(ci.playerdist, 0.0f, 4.76837158203125e-07f))
            topos = C3Vector::zero;
        else
            topos /= ci.playerdist;
        if (topos.Dot(cameratrans.R().LeftMultUnitZ()) < 0.0f) {
            ci.timeoffscreen += dt;
            if (ci.timeoffscreen >= cd.timeoffscreen && ci.playerdist > cd.distance)
                ci.ready = 1;
        } else {
            ci.timeoffscreen = 0.0f;
        }
    }
}
}}

namespace NRadEngine {
namespace NRadGame {
void CRxRespawnCS::Teleport(SCompactPoolHandle hcomp, const CTransfQ &leveltf)
{
    SRxRespawnCI &ci = components.Get(hcomp);
    if (ci.respawning) {
        CTransfQ leveltoworld(C3Vector(0.0f), CQuaternion(), 1.0f);
        gamespace->ComputeLevelToWorld(leveltoworld);
        CTransfQ worldtf = CTransfQ::Combine(leveltf, leveltoworld);
        ci.lastlsrespawn = leveltf.T();
        ci.respawning = 0;
        ci.ready = 0;
        ci.timeoffscreen = 0.0f;
        if (ci.current != 0xffffffffffffffffull) {
            CTableXT<CComponentHandle<CRxRespawnTargetCS> > &targets = respawntargets[ci.dataidx];
            CRxRespawnTargetCS::MT *targetcs = targets[ci.current].ComponentSystem<CRxRespawnTargetCS>();
            SCompactPoolHandle htarget = targets[ci.current].Component();
            targetcs->Release(htarget);
            SRespawnParams params = {ci.hself, worldtf};
            for (unsigned __int64 i = 0; i < callbacks.Used(); ++i) {
                const SListener &listener = callbacks[i];
                listener.callback(params);
            }
            ci.current = 0xffffffffffffffffull;
        }
    }
}
}
}

namespace NRadEngine {
namespace NRadGame {
unsigned int CRxRespawnCS::Respawn(SCompactPoolHandle hcomp, unsigned int force)
{
    SRxRespawnCI &ci = components.Get(hcomp);
    const SRxRespawnCD::SProperties &cd = (*datatable)[ci.dataidx];
    if (ci.respawning)
        return 0;
    CTableXT<CComponentHandle<CRxRespawnTargetCS> > &targets = respawntargets[ci.dataidx];
    ci.current = 0xffffffffffffffffull;
    if (targets.Used() != 0) {
        for (unsigned __int64 i = 0, iused = targets.Used(); i < iused; ++i) {
            CRxRespawnTargetCS::MT *targetcs = targets[i].ComponentSystem<CRxRespawnTargetCS>();
            SCompactPoolHandle htarget = targets[i].Component();
            if (targetcs && (ci.ready || force) && targetcs->Reserve(htarget)) {
                ci.current = i;
                CTransfQ targettf = targetcs->WorldTransform(htarget);
                gamespace->DeferredWorldTeleport(components.Owner(hcomp).actor, targettf);
                EmitOnRespawn(hcomp);
                if (cd.limit && --ci.respawnsremaining == 0)
                    DisableComponent(hcomp, eEnableComponent);
                ci.respawning = 1;
                return 1;
            }
        }
    } else if (ci.ready || force) {
        gamespace->DeferredLocalTeleport(components.Owner(hcomp).actor, cd.originaltf);
        EmitOnRespawn(hcomp);
        if (cd.limit && --ci.respawnsremaining == 0)
            DisableComponent(hcomp, eEnableComponent);
        ci.respawning = 1;
        return 1;
    }
    return 0;
}
}
}

namespace NRadEngine {
namespace NRadGame {

void CRxRespawnCS::SetCameraTransform(CTransfQ camtrans)
{
    cameratrans = CTransfQ::identity;
    gamespace->ComputeWorldToLevel(cameratrans);
    cameratrans.Prepend(camtrans);
}

}
}
