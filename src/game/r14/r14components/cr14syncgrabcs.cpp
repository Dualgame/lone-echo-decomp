#include "game/r14/r14components/cr14syncgrabcs.h"
#include "components/ccomponentsystem.h"
#include "game/cgamesavestream.h"
#include "containers/ccompactpool.h"
#include "engine/libs/game/cgamesavestream.h"
#include "game/r14/r14utils/cr14damagetypes.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgautoexposurecs.h"
#include <stddef.h>
namespace NRadEngine { class CAnimationCS; }
namespace NRadEngine { class CTransformCS; }
namespace NRadEngine { namespace NRadGame { class CR14SocketPlugCS; }}
namespace NRadEngine { namespace NRadGame { class CR14TouchInteractCS; }}
namespace NRadEngine { namespace NRadGame { namespace  {
struct SInitSyncGrabCI {
public:
    ::NRadEngine::CAnimationCS * acs;
    ::NRadEngine::CTransformCS * tcs;
    ::NRadEngine::NRadGame::CR14SocketPlugCS * spcs;
    ::NRadEngine::NRadGame::CR14TouchInteractCS * tics;
};
}}}
static_assert(sizeof(::NRadEngine::NRadGame::SInitSyncGrabCI) == 32, "sizeof NRadEngine::NRadGame::SInitSyncGrabCI");
static_assert(offsetof(::NRadEngine::NRadGame::SInitSyncGrabCI, acs) == 0, "offsetof NRadEngine::NRadGame::SInitSyncGrabCI::acs");
static_assert(offsetof(::NRadEngine::NRadGame::SInitSyncGrabCI, tcs) == 8, "offsetof NRadEngine::NRadGame::SInitSyncGrabCI::tcs");
static_assert(offsetof(::NRadEngine::NRadGame::SInitSyncGrabCI, spcs) == 16, "offsetof NRadEngine::NRadGame::SInitSyncGrabCI::spcs");
static_assert(offsetof(::NRadEngine::NRadGame::SInitSyncGrabCI, tics) == 24, "offsetof NRadEngine::NRadGame::SInitSyncGrabCI::tics");
#include "engine/libs/game/cncagamespace.h"
#include "engine/libs/components/canimationcs.h"
#include "game/r14/r14components/cr14bodycs.h"
#include "game/r14/r14components/cr14touchinteractcs.h"
#include "engine/libs/error/cerrordb.h"
#include "engine/libs/components/ctransformcs.h"
#include "engine/libs/numerics/cnurbscurve.h"
#include "engine/libs/runtime/data/ssplinedata.h"
#include "game/r14/r14components/cr14socketplugcs.h"
#include "game/r14/r14components/sr14rumbledata.h"
#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "game/r14/r14utils/cr14utils.h"
#include "engine/libs/numerics/ctransf.h"
#include "engine/libs/simulation/cclock.h"
#include "engine/libs/animation/splayanimspec.h"
#include "engine/libs/numerics/cmathutil.h"
#include "engine/libs/numerics/cobb.h"
#include "game/r14/r14components/cr14playernavcs.h"
#include "game/r14/r14components/sr14graboffset.h"

namespace NRadEngine { namespace NRadGame {
static void MirrorRotation(CQuaternion &rotation)
{
    rotation.x *= -1.0f;
    rotation.w *= -1.0f;
}
}}

namespace NRadEngine { namespace NRadGame {
static void MirrorTranslation(C3Vector &translation)
{
    translation.x *= -1.0f;
}
}}

namespace NRadEngine { namespace NRadGame {
static void MirrorTransform(CTransfQ &transform)
{
    MirrorRotation(transform.R());
    MirrorTranslation(transform.T());
}
}}

namespace NRadEngine {
int NRadEngine::NRadGame::SR14SyncGrabCI::SaveLoad(NRadEngine::CGameSaveStream &s, NRadEngine::CComponentSystem &cs, NRadEngine::SCompactPoolHandle hcomp)
{
    s.Copy(activegrab);
    s.Copy(flags);
    s.Copy(synctime);
    s.Copy(inittrans);
    s.Copy(tgttrans);
    if (s.Loading())
    {
        graboffset.id = 0xffffffff;
        graboffset.arm = NRadEngine::NRadGame::eInvalidArm;
    }
    return 0;
}
}

namespace NRadEngine { namespace NRadGame {
void CR14SyncGrabCS::OnComponentDisabled(SCompactPoolHandle hcomponent)
{
    CComponentSystem::OnComponentDisabled(hcomponent);
    RAD_ASSERT(IsComponentValid(hcomponent));
    SR14SyncGrabCI &ci = components.Get(hcomponent);
    if (ci.flags.True(1)) {
        ci.synctime = 0.0f;
        CR14TouchInteractCS::MT *tics = gamespace->FindComponentSystemMT<CR14TouchInteractCS>();
        if (tics && tics->Held(ci.touchinteract))
            tics->RemoveGrabOffset(ci.touchinteract, ci.graboffset);
        CR14BodyCS::MT *bcs = body.ComponentSystem<CR14BodyCS>();
        unsigned int leftarm = ci.flags.True(8);
        if (ci.flags.True(4))
            bcs->DeferredPlayDefaultGripAnim(body.Component(), leftarm, 0);
        if (ci.flags.True(0x10)) {
            CAnimationCS::MT *acs = gamespace->FindComponentSystemMT<CAnimationCS>();
            acs->DeferredKillAnimationRoot(ci.anim);
        }
        bcs->DeferredSetSyncGrabActive(body.Component(), 0, leftarm);
        bcs->DeferredSetSyncGrabHandToObj(body.Component(), 0, leftarm);
        ci.flags = 0;
        ci.activegrab = kEmptySymbol;
    }
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14SyncGrabCS::InitSyncGrabCI(SR14SyncGrabCI &ci, const SR14SyncGrabCD::SResource &cd, SComponentID compid, SCompactPoolHandle comphandle, unsigned __int64 dataidx, void *context)
{
    SInitSyncGrabCI &init = *(SInitSyncGrabCI *)context;
    ci.dataidx = dataidx;
    ci.flags = 0;
    ci.synctime = 0.0f;
    ci.activegrab = kEmptySymbol;
    ci.touchinteract = init.tics->Component(compid.actor, kEmptySymbol);
    if (!init.tics->IsComponentValid(ci.touchinteract))
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14syncgrabcs.cpp", 0x8c, RAD_SYM("RAD:DATA ERROR"), "Could not find R14TouchInteract on actor %s", gamespace->ActorDisplayName(compid.actor));
    if (init.spcs)
        ci.socketplug = init.spcs->Component(compid.actor, kEmptySymbol);
    ci.transform = init.tcs->Component(compid.actor, kEmptySymbol);
    if (!init.tcs->IsComponentValid(ci.transform))
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14syncgrabcs.cpp", 0x96, RAD_SYM("RAD:DATA ERROR"), "Could not find transform component on actor %s", gamespace->ActorDisplayName(compid.actor));
    const SR14SyncGrabCD::SRuntimeData &rd = cd.runtimedatatable[ci.dataidx];
    if (rd.propanimset != kEmptySymbol) {
        if (!init.acs)
            return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14syncgrabcs.cpp", 0x9f, RAD_SYM("RAD:DATA ERROR"), "Actor %s has a prop animset in R14SyncGrab but the gamespace has no animation CS!", gamespace->ActorDisplayName(compid.actor));
        ci.anim = init.acs->Component(compid.actor, kEmptySymbol);
        if (!init.acs->IsComponentValid(ci.anim))
            return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14syncgrabcs.cpp", 0xa4, RAD_SYM("RAD:DATA ERROR"), "Could not find anim component on actor %s", gamespace->ActorDisplayName(compid.actor));
    }
    const SR14SyncGrabCD::SInitData &id = cd.initdatatable[ci.dataidx];
    const unsigned __int64 n = id.splines.Used();
    ci.curves.Setup(CMemParmsT<unsigned __int64>(n, 0, &Allocator()), 0);
    ci.curves.GrowAll();
    for (unsigned __int64 i = 0; i < n; ++i) {
        if (id.splines[i].controlpoints.Used() == 0)
            continue;
        id.splines[i].SetupNurbsCurve(ci.curves[i]);
    }
    ci.graboffset.priority = SR14GrabOffset::eSyncGrab;
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14SyncGrabCS::SaveLoadInternal(CGameSaveStream &s) { return SaveLoadComponentInstances(s, components); }
}}

namespace NRadEngine { namespace NRadGame {
int CR14SyncGrabCS::SaveLoadComponentInternal(CGameSaveStream &s, SComponentID compid) { return SaveLoadComponentInstance(s, components, compid); }
}}

namespace NRadEngine { namespace NRadGame {
int CR14SyncGrabCS::Initialize() {
    RAD_RETURN_ON_ERROR(CComponentSystem::Initialize());
    body.Find(gamespace, CR14Utils::kActorIDPlayer, kEmptySymbol);
    if (!body.Valid())
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14syncgrabcs.cpp", 0xd2, RAD_SYM("RAD:DATA ERROR"), "Could not find body component on player!");
    SInitSyncGrabCI init;
    init.acs = gamespace->GetST()->FindComponentSystem<CAnimationCS>();
    init.tcs = gamespace->GetST()->FindComponentSystem<CTransformCS>();
    init.spcs = gamespace->GetST()->FindComponentSystem<CR14SocketPlugCS>();
    init.tics = gamespace->GetST()->FindComponentSystem<CR14TouchInteractCS>();
    return InitializeComponentsFromData(data, components, &CR14SyncGrabCS::InitSyncGrabCI, &init);
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14SyncGrabCS::Shutdown() {
    CR14BodyCS::MT *bodycs = body.ComponentSystem<CR14BodyCS>();
    if (bodycs) {
        for (unsigned short i = 0; i < components.numitems; ++i) {
            SR14SyncGrabCI &ci = components.entries[i];
            unsigned int leftarm = ci.flags.True(8);
            if (ci.flags.True(4))
                bodycs->PlayDefaultGripAnim(body.Component(), leftarm, 1);
            bodycs->DeferredSetSyncGrabActive(body.Component(), 0, leftarm);
            bodycs->DeferredSetSyncGrabHandToObj(body.Component(), 0, leftarm);
        }
    }
    components.Shutdown();
    data = nullptr;
    return CComponentSystem::Shutdown();
}
}}

namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { extern const float kSyncGrabLerpSmoothIn; extern const float kSyncGrabLerpSmoothOut; }
namespace NRadEngine { namespace NRadGame {
void CR14SyncGrabCS::Update()
{
    float dt = GameSpaceClock()->TimeDelta();
    CAnimationCS::MT *acs = gamespace->FindComponentSystemMT<CAnimationCS>();
    CTransformCS::MT *tcs = gamespace->FindComponentSystemMT<CTransformCS>();
    CR14SocketPlugCS::MT *spcs = gamespace->FindComponentSystemMT<CR14SocketPlugCS>();
    CR14TouchInteractCS::MT *tics = gamespace->FindComponentSystemMT<CR14TouchInteractCS>();
    CR14BodyCS::MT *bcs = body.ComponentSystem<CR14BodyCS>();
    for (unsigned short i = 0; i < components.numenabled; ++i) {
        SR14SyncGrabCI &ci = components.entries[i];
        const SR14SyncGrabCD::SRuntimeData &rd = data->runtimedatatable[ci.dataidx];
        unsigned int held = tics->Held(ci.touchinteract);
        EArm arm = tics->GrabbedByArm(ci.touchinteract, eLeftArm) ? eLeftArm : eRightArm;
        unsigned int leftarm = arm == eLeftArm;
        unsigned int wasleftarm = ci.flags.True(8);
        if (!held || leftarm != wasleftarm) {
            if (ci.flags.True(1)) {
                ci.synctime = 0.0f;
                if (ci.flags.True(4))
                    bcs->DeferredPlayDefaultGripAnim(body.Component(), wasleftarm, 0);
                if (ci.flags.True(0x10))
                    acs->DeferredKillAnimationRoot(ci.anim);
                bcs->DeferredSetSyncGrabActive(body.Component(), 0, wasleftarm);
                bcs->DeferredSetSyncGrabHandToObj(body.Component(), 0, wasleftarm);
                ci.flags = 0;
                ci.activegrab = kEmptySymbol;
                CComponentHandle<CR14PlayerNavCS> hplayernav;
                hplayernav.Find(gamespace, CR14Utils::kActorIDPlayer, kEmptySymbol);
                if (hplayernav.Valid()) {
                    CR14PlayerNavCS::MT *playercs = hplayernav.ComponentSystem<CR14PlayerNavCS>();
                    SCompactPoolHandle hplayerpool = hplayernav.Component();
                    playercs->RemoveGrabOffset(hplayerpool, ci.graboffset);
                }
            }
            if (!held)
                continue;
        }
        if (ci.flags.False(1)) {
            ci.flags.Set(1);
            ci.flags.SetTo(8, leftarm);
            CTransfQ handtoworld = tics->HandWorldTransform(ci.touchinteract, arm);
            CTransfQ toworld = tcs->ComputeLocalToWorldTransfQ(ci.transform);
            CTransfQ tomodel = toworld.Inverse();
            CTransfQ handtomodel = CTransfQ::Combine(handtoworld, tomodel);
            unsigned __int64 defidx = (unsigned __int64)-1;
            CTransfQ bestreftrans;
            float bestrefdistsqr = 3.402823466e+38f;
            float bestreforidot = 1.17549435e-38f;
            for (unsigned __int64 j = 0; j < ci.curves.Used(); ++j) {
                const COBB &syncbox = rd.syncvolumes[j];
                if (!syncbox.HalfDims().IsEqualZ(C3Vector::zero, 0.001f) && !syncbox.Intersects(handtomodel.T()))
                    continue;
                const CNurbsCurve &curve = ci.curves[j];
                CTransfQ reftrans;
                switch (rd.grabtypes[j]) {
                case 0: {
                    const CTable<CTransfQ> &table = rd.refpointtables[j];
                    float bestdistsqr = 3.402823466e+38f;
                    float bestoridot = 1.17549435e-38f;
                    for (unsigned __int64 n = 0; n < table.Used(); ++n) {
                        CTransfQ trans = table[n];
                        if (leftarm)
                            MirrorTransform(trans);
                        float distsqr = (trans.T() - handtomodel.T()).SquaredMag();
                        float oridot = CMath::Abs(trans.R().Dot(handtomodel.R()));
                        if (CMath::FuzzyCmpGT(oridot, bestoridot, 4.76837158e-07f) || (CMath::FuzzyCmpEQ(oridot, bestoridot, 4.76837158e-07f) && CMath::FuzzyCmpLT(distsqr, bestdistsqr, 4.76837158e-07f))) {
                            bestdistsqr = distsqr;
                            bestoridot = oridot;
                            reftrans = trans;
                        }
                    }
                    break;
                }
                case 1: {
                    C3Vector closest;
                    float t = curve.Closest(closest, handtomodel.T(), 0.0f, 0.001f);
                    C3Vector tan;
                    curve.Derive(t, tan);
                    tan.Normalize();
                    reftrans = leftarm ? rd.lhreforis[j] : rd.reforis[j];
                    if (tan.Dot(reftrans.R().LeftMultUnitY()) < 0.0f)
                        tan *= -1.0f;
                    C3Vector torefori = reftrans.T() - closest;
                    torefori = C3Vector::ProjectionOnPlane(torefori, tan).Normalized();
                    if (rd.flags[j].True(1) && tan.Dot(handtomodel.R().LeftMultUnitY()) < 0.0f) {
                        CQuaternion quat = CQuaternion::QFromAngleAxis(3.14159274f, torefori);
                        reftrans.R() = quat * reftrans.R();
                    }
                    CQuaternion diff = handtomodel.R() * reftrans.R().Conjugate();
                    CQuaternion twist = diff.Twist(tan);
                    if (twist.SquaredMag() > 1.1920929e-07f) {
                        reftrans.R() = twist * reftrans.R();
                        torefori = twist.Conjugate() * torefori;
                        reftrans.T() = closest + rd.radii[j] * torefori;
                    }
                    break;
                }
                case 2: {
                    reftrans = rd.reforis[j];
                    C3Vector closest;
                    float t = curve.Closest(closest, handtomodel.T(), 0.0f, 0.001f);
                    C3Vector tan;
                    curve.Derive(t, tan);
                    tan.Normalize();
                    unsigned int opposite = 0;
                    float othert = t + 0.1f;
                    if (!curve.IsPeriodic() && CMath::FuzzyCmpGE(othert, curve.GetDomainEnd(), 4.76837158e-07f)) {
                        opposite = 1;
                        othert = t - 0.1f;
                    }
                    C3Vector othertan;
                    curve.Derive(othert, othertan);
                    othertan.Normalize();
                    C3Vector torefori = (reftrans.T() - rd.closestrefs[j]).Normalized();
                    C3Vector normal = (opposite ? othertan.Cross(tan) : tan.Cross(othertan)).Normalized();
                    if (rd.flags[j].True(1) && normal.Dot(handtomodel.R().LeftMultUnitY()) < 0.0f) {
                        C3Vector rotaxis = C3Vector::ProjectionOnPlane(torefori, normal);
                        CQuaternion quat = CQuaternion::QFromAngleAxis(3.14159274f, rotaxis);
                        reftrans.R() = quat * reftrans.R();
                        torefori -= 2.0f * C3Vector::Dot(torefori, normal) * normal;
                    }
                    if (leftarm)
                        MirrorRotation(reftrans.R());
                    CQuaternion diff = handtomodel.R() * reftrans.R().Conjugate();
                    CQuaternion twist = diff.Twist(normal);
                    if (twist.SquaredMag() > 1.1920929e-07f) {
                        reftrans.R() = (twist * reftrans.R()).Normalized();
                        torefori = (leftarm ? twist : twist.Conjugate()) * torefori;
                        C3Vector newref = (leftarm ? twist : twist.Conjugate()) * rd.closestrefs[j];
                        reftrans.T() = newref + rd.radii[j] * torefori;
                    }
                    if (leftarm)
                        MirrorTranslation(reftrans.T());
                    break;
                }
                case 3: {
                    reftrans = leftarm ? rd.lhreforis[j] : rd.reforis[j];
                    C3Vector closest;
                    float t = curve.Closest(closest, handtomodel.T(), 0.0f, 0.001f);
                    C3Vector tan;
                    curve.Derive(t, tan);
                    tan.Normalize();
                    if (tan.Dot(reftrans.R().LeftMultUnitY()) < 0.0f)
                        tan *= -1.0f;
                    if (rd.flags[j].True(1) && tan.Dot(handtomodel.R().LeftMultUnitY()) < 0.0f)
                        reftrans = leftarm ? rd.lhinvreforis[j] : rd.invreforis[j];
                    C3Vector closestref;
                    curve.Closest(closestref, reftrans.T(), 0.0f, 0.001f);
                    C3Vector offset = reftrans.T() - closestref;
                    reftrans.T() = closest + offset;
                    break;
                }
                case 4: {
                    reftrans = rd.reforis[j];
                    if (leftarm)
                        MirrorTransform(reftrans);
                    CQuaternion diff = reftrans.R() * handtomodel.R().Conjugate();
                    reftrans.T() = diff * reftrans.T();
                    reftrans.R() = handtomodel.R();
                    break;
                }
                }
                float distsqr = (reftrans.T() - handtomodel.T()).SquaredMag();
                float oridot = CMath::Abs(reftrans.R().Dot(handtomodel.R()));
                if (CMath::FuzzyCmpGT(oridot, bestreforidot, 4.76837158e-07f) || (CMath::FuzzyCmpEQ(oridot, bestreforidot, 4.76837158e-07f) && CMath::FuzzyCmpLT(distsqr, bestrefdistsqr, 4.76837158e-07f))) {
                    bestrefdistsqr = distsqr;
                    bestreforidot = oridot;
                    bestreftrans = reftrans;
                    defidx = j;
                }
            }
            if (defidx == (unsigned __int64)-1)
                continue;
            ci.activegrab = rd.names[defidx];
            ci.synctime = 0.0f;
            ci.inittrans = tics->AttachObjectToHandTransform(ci.touchinteract, arm);
            bestreftrans.Append(toworld);
            bestreftrans.Append(handtoworld.Inverse());
            ci.tgttrans = CTransfQ::Combine(ci.inittrans, bestreftrans.Inverse());
            ci.tgttrans.R().Normalize();
            if (CMath::FuzzyCmpEQ(rd.synctime, 0.0f, 4.76837158e-07f)) {
                RAD_ASSERT(tics->Held(ci.touchinteract));
                ci.graboffset.transform = ci.tgttrans;
                ci.graboffset.arm = arm;
                tics->AddGrabOffset(ci.touchinteract, ci.graboffset);
            } else {
                ci.flags.Set(2);
            }
            CSymbol64 anim = leftarm ? rd.lefthandgripanims[defidx] : rd.righthandgripanims[defidx];
            if (rd.gripanimset != kEmptySymbol && anim != kEmptySymbol) {
                ci.flags.Set(4);
                bcs->DeferredPlayGripAnim(body.Component(), rd.gripanimset, anim, gamespace->LevelName(), ci.flags.True(8), rd.blendtime);
            }
            if (rd.propanimset != kEmptySymbol && rd.propanims[defidx] != kEmptySymbol) {
                ci.flags.Set(0x10);
                SPlayAnimSpec spec(kEmptySymbol, 0);
                spec.animset = rd.propanimset;
                spec.name = rd.propanims[defidx];
                spec.transitionparms = 0;
                acs->DeferredPlayAnimation(ci.anim, spec, gamespace->LevelName(), 0);
            }
            bcs->DeferredSetSyncGrabActive(body.Component(), 1, leftarm);
            bcs->DeferredSetSyncGrabHandToObj(body.Component(), rd.synchandtoobj, leftarm);
            bcs->DeferredSetSyncGrabBlendOutTime(body.Component(), leftarm, rd.desynctime);
        }
        if (ci.flags.False(2))
            continue;
        if (spcs && spcs->IsComponentValid(ci.socketplug) && (spcs->ShouldRestoreGrabOffset(ci.socketplug) || spcs->State(ci.socketplug) == 2)) {
            ci.flags.Set(0x20);
            continue;
        }
        float totalsynctime = ci.flags.True(0x20) ? rd.socketsynctime : rd.synctime;
        ci.synctime = CMath::Clamp<float>(ci.synctime + dt, 0.0f, totalsynctime);
        float lerp = CMath::Clamp<float>(ci.synctime / totalsynctime, 0.0f, 1.0f);
        lerp = CMathUtil::accelstep_(lerp, 0.0f, kSyncGrabLerpSmoothIn, 1.0f - kSyncGrabLerpSmoothOut, 1.0f);
        CQuaternion quat = CQuaternion::Slerp(lerp, ci.inittrans.R(), ci.tgttrans.R());
        C3Vector pos = C3Vector::Lerp(lerp, ci.inittrans.T(), ci.tgttrans.T());
        ci.graboffset.transform = CTransfQ(pos, quat.Normalized(), 1.0f);
        ci.graboffset.arm = arm;
        RAD_ASSERT(tics->Held(ci.touchinteract));
        tics->AddGrabOffset(ci.touchinteract, ci.graboffset);
        if (CMath::FuzzyCmpEQ(ci.synctime, totalsynctime, 4.76837158e-07f))
            ci.flags.Clear(2);
    }
}
}}
