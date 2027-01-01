#include "engine/libs/components/cinstancemodelcs.h"
#include "engine/libs/components/cphysicscs.h"
#include "engine/libs/components/ctransformcs.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/containers/cmemblock.h"
#include "engine/libs/containers/csimplequeue.h"
#include "engine/libs/containers/cstackallocator.h"
#include "engine/libs/error/cerrmsg.h"
#include "engine/libs/essentials/cglobal.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/essentials/utils.h"
#include "engine/libs/game/cgamesavestream.h"
#include "engine/libs/game/cncagame.h"
#include "engine/libs/game/cncagamespace.h"
#include "engine/libs/numerics/ckdop.h"
#include "engine/libs/numerics/cobb.h"
#include "engine/libs/numerics/crandom.h"
#include "engine/libs/physics/cphzone.h"
#include "engine/libs/physics/cphzone_trianglequery.h"
#include "engine/libs/simulation/cclock.h"
#include "engine/libs/threading/cthreaddata.h"
#include "game/r14/r14components/cr14huskcs.h"
#include "game/r14/r14components/cr14playernavcs.h"
#include "game/r14/r14utils/cr14damagetypes.h"
#include "game/r14/r14utils/cr14utils.h"
#include "game/r14/r14game/cr14game.h"
namespace NRadEngine {
extern const unsigned __int64 kR14HusksEnabled;
extern const unsigned __int64 kR14MaxActiveHusks;
extern const unsigned __int64 kR14MaxCreepHusks;
extern const unsigned __int64 kR14MaxBitHusks;
extern const unsigned __int64 kR14MaxIntactHusks;
extern const unsigned __int64 kR14HuskPlayerTransformCount;
extern const float kR14HuskTransformRecordDelay;
extern const float kR14HuskBodyPartVelocity;
extern const float kR14HuskBodyPartAngularVelocity;
}

namespace NRadEngine { namespace NRadGame {
inline CR14HuskCS::ER14ModelType CR14HuskCS::DeathToModel(ER14DamageType reason, ER14DamageLimb limb) const {
    switch (reason) {
    case eDTCreep:
        if (limb == eDLLeftArm)
            return eMTCreepedLHand;
        else if (limb == eDLRightArm)
            return eMTCreepedRHand;
        else
            return eMTCreepedHead;
    case eDTVelocity:
    case eDTCrushed:
    case eDTLaser:
    case eDTFuryThruster:
    case eDTElectricity:
        return eMTDismantled;
    default:
        return gamespace->GameMT<CR14Game>()->GameSettings().HighPerformanceMode() ? eMTRagdoll : eMTIntact;
    }
}
inline CR14HuskCS::ER14HuskType CR14HuskCS::ModelToHusk(ER14ModelType modeltype) const {
    return modeltype < eMTIntact ? eHTCreeped : (ER14HuskType)(modeltype - (eMTIntact - eHTIntact));
}
int CR14HuskCS::InitHuskCI(SR14HuskCI &ci, const SR14HuskCD::SProperties &cd, SComponentID compid, SCompactPoolHandle comphandle, unsigned __int64 dataidx, void *) {
    ci.dataidx = dataidx;
    ci.modeltype = cd.modeltype;
    ci.husktype = ModelToHusk((ER14ModelType)ci.modeltype);
    ci.hmodel.Find(GameSpaceMT(), compid.actor, kEmptySymbol);
    ci.hphysics.Find(GameSpaceMT(), compid.actor, kEmptySymbol);
    ci.htransform.Find(GameSpaceMT(), compid.actor, kEmptySymbol);
    ci.hself.Set(GetMT(), comphandle);
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14HuskCS::SaveLoadInternal(CGameSaveStream &s) {
    const unsigned __int64 modeltypecount = s.Version() ? eModelTypeCount : eMTRagdoll;
    const unsigned __int64 husktypecount = s.Version() ? eHuskTypeCount : eHTRagdoll;
    for (unsigned __int64 i = 0; i < modeltypecount; ++i)
        s.Copy(availables[i]);
    for (unsigned __int64 i = 0; i < husktypecount; ++i)
        s.Copy(activetypes[i]);
    s.Copy(activeq);
    s.Copy(disabledq);
    CncaGame *game = GameSpaceMT()->GetST()->Game();
    C3Vector worldoffset = game->WorldOffset();
    s.Copy(worldoffset);
    if (s.Loading()) {
        const C3Vector delta = game->WorldOffset() - worldoffset;
        if (!disabledq.IsEmpty()) {
            for (unsigned int i = disabledq.GetFirstIndex(); i != 0xffffffff; i = disabledq.GetNextIndex(i)) {
                SR14DeathRecord &deathrecord = components.Get(disabledq[i]).deathrecord;
                deathrecord.handworldtf[0].OffsetT(-delta);
                deathrecord.handworldtf[1].OffsetT(-delta);
                deathrecord.headworldtf.OffsetT(-delta);
            }
        }
    }
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14HuskCS::ActivateHusk(SCompactPoolHandle hpool) {
    SR14HuskCI &ci = components.Get(hpool);
    CSimpleQueue<SCompactPoolHandle> &atqueue = activetypes[ci.husktype];
    if (atqueue.Max() > 0 && atqueue.Full())
        DeactivateHusk(atqueue.GetFirst());
    if (activeq.Max() > 0 && activeq.Full())
        DeactivateHusk(activeq.GetFirst());
    atqueue.Enqueue(hpool);
    activeq.Enqueue(hpool);
    CSimpleQueue<SCompactPoolHandle> &avqueue = availables[ci.modeltype];
    if (!avqueue.IsEmpty()) {
        for (unsigned int i = avqueue.GetFirstIndex(); i != 0xffffffff; i = avqueue.GetNextIndex(i)) {
            if (avqueue[i] == hpool) {
                avqueue.Remove(i);
                break;
            }
        }
    }
    CSimpleQueue<SCompactPoolHandle> &dqueue = disabledq;
    if (!dqueue.IsEmpty()) {
        for (unsigned int i = dqueue.GetFirstIndex(); i != 0xffffffff; i = dqueue.GetNextIndex(i)) {
            if (dqueue[i] == hpool) {
                dqueue.Remove(i);
                break;
            }
        }
    }
    if (ci.husktype == eHTDismantled) {
        CTransformCS::MT *tfcs = gamespace->FindComponentSystemMT<CTransformCS>();
        CTransfQ basetf = tfcs->LocalTransform(ci.htransform.Component());
        for (unsigned __int64 i = ci.partstart; i < ci.partend; ++i) {
            SBodyPart &bodypart = bodyparts[i];
            gamespace->DeferredEnableActor(bodypart.actor);
            CTransfQ transform = bodypart.originaltf;
            transform.Append(basetf);
            tfcs->DeferredSetLocalTransform(bodypart.htransform.Component(), transform);
        }
    }
    gamespace->DeferredEnableActor(components.Owner(hpool).actor);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14HuskCS::DeactivateHusk(SCompactPoolHandle hpool) {
    SR14HuskCI &ci = components.Get(hpool);
    availables[ci.modeltype].Enqueue(hpool);
    CSimpleQueue<SCompactPoolHandle> &atqueue = activetypes[ci.husktype];
    if (!atqueue.IsEmpty()) {
        for (unsigned int i = atqueue.GetFirstIndex(); i != 0xffffffff; i = atqueue.GetNextIndex(i)) {
            if (atqueue[i] == hpool) {
                atqueue.Remove(i);
                break;
            }
        }
    }
    if (!activeq.IsEmpty()) {
        for (unsigned int i = activeq.GetFirstIndex(); i != 0xffffffff; i = activeq.GetNextIndex(i)) {
            if (activeq[i] == hpool) {
                activeq.Remove(i);
                break;
            }
        }
    }
    if (!disabledq.IsEmpty()) {
        for (unsigned int i = disabledq.GetFirstIndex(); i != 0xffffffff; i = disabledq.GetNextIndex(i)) {
            if (disabledq[i] == hpool) {
                disabledq.Remove(i);
                break;
            }
        }
    }
    SActor actor = components.Owner(hpool).actor;
    if (GameSpaceMT()->ActorEnabled(actor)) {
        if (ci.husktype == eHTDismantled) {
            for (unsigned __int64 i = ci.partstart; i < ci.partend; ++i)
                GameSpaceMT()->DeferredDisableActor(bodyparts[i].actor);
        }
        GameSpaceMT()->DeferredDisableActor(actor);
    }
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14HuskCS::DisableHusk(SCompactPoolHandle hpool) {
    SR14HuskCI &ci = components.Get(hpool);
    if (disabledq.Max() > 0 && disabledq.Full())
        DeactivateHusk(disabledq.GetFirst());
    disabledq.Enqueue(hpool);
    CSimpleQueue<SCompactPoolHandle> &atqueue = activetypes[ci.husktype];
    if (!atqueue.IsEmpty()) {
        for (unsigned int i = atqueue.GetFirstIndex(); i != 0xffffffff; i = atqueue.GetNextIndex(i)) {
            if (atqueue[i] == hpool) {
                atqueue.Remove(i);
                break;
            }
        }
    }
    if (!activeq.IsEmpty()) {
        for (unsigned int i = activeq.GetFirstIndex(); i != 0xffffffff; i = activeq.GetNextIndex(i)) {
            if (activeq[i] == hpool) {
                activeq.Remove(i);
                break;
            }
        }
    }
    SActor actor = components.Owner(hpool).actor;
    if (GameSpaceMT()->ActorEnabled(actor)) {
        if (ci.husktype == eHTDismantled) {
            for (unsigned __int64 i = ci.partstart; i < ci.partend; ++i)
                GameSpaceMT()->DeferredDisableActor(bodyparts[i].actor);
        }
        GameSpaceMT()->DeferredDisableActor(actor);
    }
}
}}

namespace NRadEngine { namespace NRadGame {
CR14HuskCS::CR14HuskCS(const CComponentSystemInit &init) : CComponentSystem(init), datatable(0), transformtimer(0.0f) {
    saveversion = 1;
}
}}

namespace NRadEngine { namespace NRadGame {
CR14HuskCS::~CR14HuskCS() {}
}}

namespace NRadEngine { namespace NRadGame {
int CR14HuskCS::Initialize() {
    RAD_RETURN_ON_ERROR(CComponentSystem::Initialize());
    RAD_RETURN_ON_ERROR(InitializeComponentsFromData(datatable, components, &CR14HuskCS::InitHuskCI, 0));
    unsigned __int64 bodypartcount = 0;
    unsigned __int64 modelcounts[eModelTypeCount];
    CMemory::Fill(modelcounts, 0, sizeof(modelcounts));
    for (unsigned short i = 0; i < components.numitems; ++i) {
        SR14HuskCI &ci = components.entries[i];
        ++modelcounts[ci.modeltype];
        bodypartcount += (*datatable)[ci.dataidx].additionalactors.Used();
    }
    for (unsigned int i = 0; i < eModelTypeCount; ++i)
        availables[i].Setup(CMemParmsT<unsigned __int64>(modelcounts[i], 0, &CMemoryContext::Current()));
    activetypes[eHTCreeped].Setup(CMemParmsT<unsigned __int64>(kR14MaxCreepHusks, 0, &CMemoryContext::Current()));
    activetypes[eHTIntact].Setup(CMemParmsT<unsigned __int64>(kR14MaxIntactHusks, 0, &CMemoryContext::Current()));
    activetypes[eHTDismantled].Setup(CMemParmsT<unsigned __int64>(kR14MaxBitHusks, 0, &CMemoryContext::Current()));
    activetypes[eHTRagdoll].Setup(CMemParmsT<unsigned __int64>(kR14MaxBitHusks, 0, &CMemoryContext::Current()));
    activeq.Setup(CMemParmsT<unsigned __int64>(kR14MaxActiveHusks, 0, &CMemoryContext::Current()));
    disabledq.Setup(CMemParmsT<unsigned __int64>(kR14MaxActiveHusks, 0, &CMemoryContext::Current()));
    for (unsigned short i = 0; i < components.numitems; ++i) {
        SR14HuskCI &ci = components.entries[i];
        availables[ci.modeltype].Enqueue(components.HandleFromCompactIndex(i));
    }
    hplayer.Find(GameSpaceMT(), CR14Utils::kActorIDPlayer, kEmptySymbol);
    playertransforms.Init(kR14HuskPlayerTransformCount, 0, &CMemoryContext::Current());
    bodyparts.Setup(CMemParmsT<unsigned __int64>(bodypartcount, 0, &CMemoryContext::Current()));
    CTransformCS::MT *tfcs = GameSpaceMT()->FindComponentSystemMT<CTransformCS>();
    for (unsigned __int64 compidx = 0; compidx < components.numitems; ++compidx) {
        SR14HuskCI &ci = components.entries[compidx];
        const SR14HuskCD::SProperties &cd = (*datatable)[ci.dataidx];
        ci.partstart = uint32_(bodyparts.Used());
        ci.partend = uint32_(ci.partstart + cd.additionalactors.Used());
        CTransfQ tfi = tfcs->LocalTransform(ci.htransform.Component()).Inverse();
        for (unsigned __int64 partidx = 0; partidx < cd.additionalactors.Used(); ++partidx) {
            bodyparts.Grow();
            CncaGameSpace::MT *gs = GameSpaceMT();
            SBodyPart &bodypart = bodyparts.GetLast();
            unsigned int found = GameSpaceMT()->ActorMT(cd.additionalactors[partidx].NodeID(), gs, bodypart.actor);
            bodypart.hphysics.Find(GameSpaceMT(), cd.additionalactors[partidx].NodeID(), kEmptySymbol);
            bodypart.htransform.Find(GameSpaceMT(), cd.additionalactors[partidx].NodeID(), kEmptySymbol);
            bodypart.originaltf = tfcs->LocalTransform(bodypart.htransform.Component());
            bodypart.originaltf.Append(tfi);
            RAD_ASSERT(bodypart.htransform.Valid());
            RAD_ASSERT(bodypart.hphysics.Valid());
            RAD_ASSERT(bodypart.actor.Valid());
            RAD_ASSERT(found);
        }
    }
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14HuskCS::Shutdown() {
    playertransforms.Reset(0);
    for (unsigned __int64 i = 0; i < eModelTypeCount; ++i)
        availables[i].RemoveAll();
    for (unsigned __int64 i = 0; i < eHuskTypeCount; ++i)
        activetypes[i].RemoveAll();
    activeq.RemoveAll();
    disabledq.RemoveAll();
    components.Shutdown();
    datatable = 0;
    return CComponentSystem::Shutdown();
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14HuskCS::Update() {
    CR14PlayerNavCS::MT *playercs = hplayer.ComponentSystem<CR14PlayerNavCS>();
    SCompactPoolHandle hplayerpool = hplayer.Component();
    if (!kR14HusksEnabled || playercs->IsDying(hplayerpool))
        return;
    transformtimer += CGlobal<CClock>::Instance()->TimeDelta();
    if (transformtimer >= kR14HuskTransformRecordDelay) {
        transformtimer = 0.0f;
        if (playertransforms.Full())
            playertransforms.Dequeue();
        playertransforms.Enqueue(playercs->FinalTransform(hplayerpool));
    }
}
}}

namespace NRadEngine {
namespace NRadGame {
void CR14HuskCS::OnGamespaceUnload(CncaGameSpace *gamespace_) {
    CComponentSystem::OnGamespaceUnload(gamespace_);
    if (gamespace_)
        ClearHusks(gamespace_->levelname);
}
}
}

namespace NRadEngine { namespace NRadGame {
void CR14HuskCS::OnGamespaceDisabled(CncaGameSpace *gs) {
    CComponentSystem::OnGamespaceDisabled(gs);
    RAD_ASSERT(gs);
    if (gs) {
        CSymbol64 gsname = gs->LevelName();
        if (!activeq.IsEmpty()) {
            for (unsigned int i = activeq.GetLastIndex(); i != 0xffffffff; i = activeq.GetPrevIndex(i)) {
                SCompactPoolHandle hpool = activeq[i];
                if (components.Get(hpool).deathrecord.gamespace == gsname)
                    DisableHusk(hpool);
            }
        }
    }
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14HuskCS::OnGamespaceEnabled(CncaGameSpace *gs) {
    CComponentSystem::OnGamespaceEnabled(gs);
    RAD_ASSERT(gs);
    if (gs && !disabledq.IsEmpty()) {
        CSymbol64 gsname = gs->LevelName();
        if (!disabledq.IsEmpty()) {
            for (unsigned int i = disabledq.GetLastIndex(); i != 0xffffffff; i = disabledq.GetPrevIndex(i)) {
                SCompactPoolHandle hpool = disabledq[i];
                SR14HuskCI &ci = components.Get(disabledq[i]);
                if (ci.deathrecord.gamespace == gsname) {
                    CSimpleQueue<SCompactPoolHandle> &atqueue = activetypes[ci.husktype];
                    if (!activeq.Full() && !atqueue.Full())
                        ActivateHusk(hpool);
                    else
                        DeactivateHusk(hpool);
                }
            }
        }
    }
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14HuskCS::Translate(const C3Vector &offset) {
    if (!disabledq.IsEmpty()) {
        for (unsigned int i = disabledq.GetFirstIndex(); i != 0xffffffff; i = disabledq.GetNextIndex(i)) {
            SR14DeathRecord &deathrecord = components.Get(disabledq[i]).deathrecord;
            deathrecord.handworldtf[0].OffsetT(-offset);
            deathrecord.handworldtf[1].OffsetT(-offset);
            deathrecord.headworldtf.OffsetT(-offset);
        }
    }
}
}}

namespace NRadEngine { namespace NRadGame {
CSymbol64 CR14HuskCS::SpawnHusk() {
    if (!kR14HusksEnabled)
        return kEmptySymbol;
    SR14DeathRecord deathrec = hplayer.ComponentSystem<CR14PlayerNavCS>()->DeathRecord(hplayer.Component());
    if (deathrec.gamespace == kEmptySymbol || deathrec.gamespace == RAD_SYM("r14_glb_global"))
        do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "R14HuskCS is spawning a husk with an empty or global gamespace. It probably won't be cleaned up correctly."); } while (0);
    ER14ModelType modeltype = DeathToModel(deathrec.reason, deathrec.limb);
    ER14HuskType husktype = ModelToHusk(modeltype);
    CSimpleQueue<SCompactPoolHandle> &avqueue = availables[modeltype];
    CSimpleQueue<SCompactPoolHandle> &atqueue = activetypes[husktype];
    while ((atqueue.Max() > 0 && atqueue.Full()) || (!atqueue.IsEmpty() && avqueue.IsEmpty()))
        DeactivateHusk(atqueue.GetFirst());
    if (activeq.Max() > 0 && activeq.Full())
        DeactivateHusk(activeq.GetFirst());
    if (avqueue.IsEmpty()) {
        do {
            NWriteLog::WriteLog(NWriteLog::eError, 0, "R14Husk: Not enough actors to satisfy spawn request.");
        } while (0);
        return kEmptySymbol;
    }
    SCompactPoolHandle hpool = avqueue.GetFirst();
    SR14HuskCI &ci = components.Get(hpool);
    ci.deathrecord = deathrec;
    ci.deathrecord.husknodeid = ActorNodeID(hpool);
    if (!ci.huskvisible)
        ShowHusk(hpool, 1);
    if (ci.husktype == eHTDismantled) {
        CPhysicsCS::MT *physcs = GameSpaceMT()->FindComponentSystemMT<CPhysicsCS>();
        CTransformCS::MT *tfcs = GameSpaceMT()->FindComponentSystemMT<CTransformCS>();
        RAD_ASSERT(tfcs && physcs);
        for (unsigned __int64 i = ci.partstart; i < ci.partend; ++i) {
            SBodyPart &bodypart = bodyparts[i];
            CRandom &random = CThreadData<CRandom, 0>::Instance_();
            float yaw = random.real_() * 6.28318548f;
            float pitch = random.real_() * 6.28318548f;
            float roll = random.real_() * 6.28318548f;
            float spin = random.real_() * kR14HuskBodyPartAngularVelocity;
            C3Vector randomvel = random.C3Vector_(3.14159274f) * kR14HuskBodyPartVelocity;
            CQuaternion randomrot;
            randomrot.FromEulerAngles(yaw, pitch, roll);
            tfcs->DeferredSetLocalRotation(bodypart.htransform.Component(), randomrot);
            SCompactPoolHandle hphyspool = bodypart.hphysics.Component();
            C3Vector omega = physcs->LocalAngularVelocity(hphyspool);
            omega = omega == C3Vector::zero ? C3Vector(0.0f, 0.0f, 1.0f) : omega.Normalized();
            physcs->DeferredSetLocalAngularVelocity(hphyspool, omega, spin);
            physcs->DeferredSetWorldVelocity(hphyspool, ci.deathrecord.worldvelocity + randomvel);
            GameSpaceMT()->DeferredEnableActor(bodypart.actor);
        }
    }
    playertransforms.RemoveAll();
    ActivateHusk(hpool);
    return components.Get(hpool).deathrecord.husknodeid;
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14HuskCS::ClearHusks(CSymbol64 gsname) {
    if (activeq.Used() == 0 && disabledq.Used() == 0)
        return;
    CSimpleTable<SCompactPoolHandle> todeactivate;
    todeactivate.AllocTemp(CThreadData<CStackAllocator, 0>::Instance_(), activeq.Used() + disabledq.Used());
    if (!activeq.IsEmpty()) {
        for (unsigned int i = activeq.GetLastIndex(); i != 0xffffffff; i = activeq.GetPrevIndex(i)) {
            SCompactPoolHandle hpool = activeq[i];
            SR14HuskCI &ci = components.Get(hpool);
            if (ci.deathrecord.gamespace == gsname)
                todeactivate.Grow(hpool);
        }
    }
    if (!disabledq.IsEmpty()) {
        for (unsigned int i = disabledq.GetLastIndex(); i != 0xffffffff; i = disabledq.GetPrevIndex(i)) {
            SCompactPoolHandle hpool = disabledq[i];
            SR14HuskCI &ci = components.Get(hpool);
            if (ci.deathrecord.gamespace == gsname)
                todeactivate.Grow(hpool);
        }
    }
    for (unsigned __int64 i = 0; i < todeactivate.Used(); ++i)
        DeactivateHusk(todeactivate[i]);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14HuskCS::ShowHusk(SCompactPoolHandle hpool, unsigned int show) {
    SR14HuskCI &ci = components.Get(hpool);
    if (show && !ci.huskvisible) {
        if (ci.hphysics.Valid())
            ci.hphysics.ComponentSystem<CPhysicsCS>()->DeferredEnableComponent(ci.hphysics.Component(), eEnableCustom);
        if (ci.hmodel.Valid())
            ci.hmodel.ComponentSystem<CInstanceModelCS>()->DeferredEnableComponent(ci.hmodel.Component(), eEnableCustom);
        if (ci.husktype == eHTDismantled) {
            for (unsigned __int64 i = ci.partstart; i < ci.partend; ++i)
                GameSpaceMT()->DeferredEnableActor(bodyparts[i].actor);
        }
    } else if (!show && ci.huskvisible) {
        if (ci.hphysics.Valid())
            ci.hphysics.ComponentSystem<CPhysicsCS>()->DeferredDisableComponent(ci.hphysics.Component(), eEnableCustom);
        if (ci.hmodel.Valid())
            ci.hmodel.ComponentSystem<CInstanceModelCS>()->DeferredDisableComponent(ci.hmodel.Component(), eEnableCustom);
        if (ci.husktype == eHTDismantled) {
            for (unsigned __int64 i = ci.partstart; i < ci.partend; ++i)
                GameSpaceMT()->DeferredDisableActor(bodyparts[i].actor);
        }
    }
    ci.huskvisible = show;
}
}}

namespace NRadEngine {
namespace NRadGame {
unsigned int CR14HuskCS::GetValidTransform(ER14DamageType damagetype, ER14DamageLimb, CTransfQS &latesttfinout) {
    ER14ModelType modeltype = DeathToModel(damagetype, eDLNonSpecific);
    ER14HuskType husktype = ModelToHusk(modeltype);
    if (husktype != eHTIntact)
        return 1;
    CSimpleQueue<SCompactPoolHandle> &avqueue = availables[modeltype];
    CSimpleQueue<SCompactPoolHandle> &atqueue = activetypes[husktype];
    SCompactPoolHandle hpool = avqueue.IsEmpty() ? atqueue.GetFirst() : avqueue.GetFirst();
    const SR14HuskCI &ci = components.Get(hpool);
    const SR14HuskCD::SProperties &cd = (*datatable)[ci.dataidx];
    CPhZone *zone = gamespace->ResolveZone();
    if (playertransforms.Full())
        playertransforms.Dequeue();
    playertransforms.Enqueue(latesttfinout);
    for (unsigned int i = playertransforms.GetLastIndex(); i != 0xffffffff; i = playertransforms.GetPrevIndex(i)) {
        COBB obb = cd.obb.Transform(CTransfQ(playertransforms[i].T(), playertransforms[i].R()));
        CKDop<3> dop(obb);
        SBodyQuery query;
        zone->BodyQuery(dop, query, CPhZone::eQueryDynSle, 0, 0);
        if (!query.bodyfound) {
            latesttfinout = playertransforms[i];
            return 1;
        }
    }
    return 0;
}
}
}

namespace NRadEngine { namespace NRadGame {
void CR14HuskCS::Teleport(SCompactPoolHandle hcomp, const CTransfQ &levelxf) {
    SR14HuskCI &ci = components.Get(hcomp);
    if (ci.husktype == eHTDismantled) {
        CPhysicsCS::MT *physcs = GameSpaceMT()->FindComponentSystemMT<CPhysicsCS>();
        for (unsigned __int64 i = ci.partstart; i < ci.partend; ++i) {
            SBodyPart &bodypart = bodyparts[i];
            C3Vector pos = bodypart.originaltf.T() * levelxf;
            physcs->DeferredWarpPosition(bodypart.hphysics.Component(), pos, 0);
        }
    }
}
}}
