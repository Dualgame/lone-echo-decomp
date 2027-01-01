#include "engine/libs/properties/cpropertylist.h"
#include "engine/libs/nodes/clevel.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "physics/cphzone.h"
#include "components/csynccs.h"
#include "numerics/cquaternion.h"
#include "numerics/ctransf.h"
#include "numerics/c3vector.h"
#include "components/cmodelcs.h"
#include "essentials/csymbol64.h"
#include "runtime/data/csimpleshapes.h"
#include "components/cactorlodcs.h"
#include "components/sactor.h"
#include "containers/ccompactpool.h"
#include "game/cncagame.h"
#include "essentials/cmemory.h"
#include "animation/canimsamplemask.h"
#include "components/canimationcs.h"
#include "components/cphysicscs.h"
#include "components/ctransformcs.h"
#include "engine/cengine.h"
#include "events/ceventdb.h"
#include "game/cgamesavestream.h"
#include "game/cncagamespace.h"
#include "nodes/cphysicsnode.h"
#include "physics/cphbody.h"
#include "simulation/cclock.h"
#include "threading/cdeferredmethodqueue.h"
#include "threading/cthreaddata.h"
#include "engine/libs/script/cscriptinstance.h"
#include "threading/clockfreequeue.h"
#include "engine/libs/events/ceventdb_impl.h"

namespace NRadEngine {
void SSyncCI::SSyncParticipant::SaveEarlyUpdate(CSyncCS *)
{
    joint.savedearlyupdate = CFlagsT<unsigned int, 1>(0);
    if (joint.jointindex == 0xffffffff || !anim.Valid())
        return;
    CAnimationCS::MT *acs = anim.ComponentSystem<CAnimationCS>();
    const CAnimSampleMask *earlyupdatemask = acs->EarlyUpdateMask(anim.Component());
    if (!earlyupdatemask)
        return;
    unsigned int t, r, s;
    earlyupdatemask->TransformUsage((EAnimChannelUsage)0, joint.jointindex, t, r, s);
    joint.savedearlyupdate.SetTo(1, t);
    joint.savedearlyupdate.SetTo(2, r);
    joint.savedearlyupdate.SetTo(4, s);
    if (zerojoint.jointindex != 0xffffffff) {
        earlyupdatemask->TransformUsage((EAnimChannelUsage)0, zerojoint.jointindex, t, r, s);
        zerojoint.savedearlyupdate.SetTo(1, t);
        zerojoint.savedearlyupdate.SetTo(2, r);
        zerojoint.savedearlyupdate.SetTo(4, s);
    }
}
}

namespace NRadEngine {
void SSyncCI::SSyncParticipant::RestoreEarlyUpdate(CSyncCS *)
{
    if (joint.jointindex == 0xffffffff || !anim.Valid())
        return;
    CAnimationCS::MT *acs = anim.ComponentSystem<CAnimationCS>();
    acs->DeferredSetEarlyUpdateJoint(anim.Component(), joint.jointindex, joint.savedearlyupdate.True(1), joint.savedearlyupdate.True(2),
                                     joint.savedearlyupdate.True(4));
    if (zerojoint.jointindex != 0xffffffff)
        acs->DeferredSetEarlyUpdateJoint(anim.Component(), zerojoint.jointindex, zerojoint.savedearlyupdate.True(1), zerojoint.savedearlyupdate.True(2),
                                         zerojoint.savedearlyupdate.True(4));
}
}

namespace NRadEngine {
int CSyncCS::InitSyncCI(SSyncCI &ci, const SSyncCD::SProperties &cd, SComponentID compid, SCompactPoolHandle comphandle, unsigned __int64 dataidx, void *context) {
    ci.flags = 0;
    ci.groupname = kEmptySymbol;
    ci.curtime = 0.0f;
    ci.goaltimeinv = 0.0f;
    ci.rotblendtime = 0.0f;
    ci.rotblendtimeinv = 0.0f;
    ci.matchdirrefpoint = kEmptySymbol;
    ci.matchdirtimer = 0.0f;
    ci.matchdirduration = 0.0f;
    ci.matchdirstart = 0.0f;
    ci.matchdirtarget = 0.0f;
    return 0;
}
}

namespace NRadEngine {
int CSyncCS::SaveLoadInternal(CGameSaveStream &s)
{
    if (s.Loading()) {
        CGlobal<CEngine> engine(0);
        CPhZone *zone = engine->RootNode3D()->Zone().ResolveZone();
        zone->MTLock();
        for (unsigned __int64 i = 0; i < syncgroups.Used(); ++i) {
            if (syncgroups[i].collbody.ResolveBody()) {
                zone->DeleteBody(syncgroups[i].collbody.Id());
                syncgroups[i].collbody.Reset();
            }
        }
        zone->MTUnlock();
        for (unsigned __int64 i = 0; i < components.numitems; ++i) {
            SSyncCI &ci = components.entries[i];
            if (ci.flags.True(3))
                ExitSync(ci);
        }
    }
    return 0;
}
}

namespace NRadEngine {
unsigned int CSyncCS::IsSyncValid(SSyncCI &ci) const
{
    return ci.self.trans.Valid() && (ci.target.trans.Valid() || ci.target.usepos);
}
}

namespace NRadEngine {
void CSyncCS::CalculateCenter(SSyncCI &ci, const CTransfQ &selfworld, const CTransfQ &targetworld) const
{
    ci.center.R() = CQuaternion::Slerp(ci.compromisepercent.rot, selfworld.R(), targetworld.R());
    ci.center.T().x = CMath::Lerp(ci.compromisepercent.xz, selfworld.T().x, targetworld.T().x);
    ci.center.T().z = CMath::Lerp(ci.compromisepercent.xz, selfworld.T().z, targetworld.T().z);
    ci.center.T().y = CMath::Lerp(ci.compromisepercent.y, selfworld.T().y, targetworld.T().y);
    ci.center.SetS(CMath::Lerp(ci.compromisepercent.s, selfworld.S(), targetworld.S()));
}
}

namespace NRadEngine {
void CSyncCS::CalculateInterp(SSyncCI &ci, const CTransfQ &selffrom, const CTransfQ &targetfrom) const
{
    CQuaternion inv = ci.center.R().Inverse();
    const C3Vector &center = ci.center.T();
    ci.self.interpfrom.R() = selffrom.R() * inv;
    ci.self.interpfrom.SetT((selffrom.T() - center) * inv);
    ci.target.interpfrom.R() = targetfrom.R() * inv;
    ci.target.interpfrom.SetT((targetfrom.T() - center) * inv);
}
}

namespace NRadEngine {

CTransfQ CSyncCS::SyncTransform(const SSyncCI::SSyncParticipant &pt) const
{
    CTransfQ refpointrans;
    const CAnimationCS::MT *acs = pt.anim.ComponentSystem<CAnimationCS>();
    SCompactPoolHandle anim = pt.anim.Component();
    if (pt.joint.refpointindex == 0xffffffffffffffff) {
        if (pt.joint.jointindex == 0xffffffff)
            return refpointrans;
        refpointrans = acs->Joint(anim, pt.joint.jointindex);
        refpointrans.SetS(1.0f);
        return refpointrans;
    }
    const CModelCS::MT *mcs = pt.model.ComponentSystem<CModelCS>();
    SCompactPoolHandle model = pt.model.Component();
    const CTransformData *refpoint = mcs->RefPoint(model, pt.joint.refpointindex);
    refpointrans = refpoint->trans;
    if (refpoint->parent != kEmptySymbol) {
        CTransfQ modeltrans = mcs->TransfQ(model);
        CTransfQ jointtrans = acs->Joint(anim, refpoint->parent);
        jointtrans.Append(modeltrans);
        refpointrans.Append(jointtrans);
    }
    refpointrans.SetS(1.0f);
    return refpointrans;
}
}

namespace NRadEngine {
void CSyncCS::ComputeSyncToWorldTransform(const SSyncCI::SSyncParticipant &pt, CTransfQ &result) const
{
    if (pt.usepos) {
        result = pt.pos;
        return;
    }
    const CTransformCS::MT *tcs = pt.trans.ComponentSystem<CTransformCS>();
    result = SyncTransform(pt);
    result.Append(tcs->ComputeLocalToWorldTransfQ(pt.trans.Component()));
    const CPhysicsCS::MT *pcs = pt.phys.ComponentSystem<CPhysicsCS>();
    SCompactPoolHandle phys = pt.phys.Component();
    if (pt.phys.Valid() && pcs->IntegrationEnabled(phys)) {
        float dt = GameSpaceClock()->TimeDelta();
        result.T() += pcs->LocalVelocity(phys) * dt;
    }
    result.R().Normalize();
}
}

namespace NRadEngine {
void CSyncCS::ApplySync(SSyncCI &ci, SSyncCI::SSyncParticipant &pt, float progress) const
{
    if (pt.usepos)
        return;
    CTransfQ trans;
    trans.R() = CQuaternion::Slerp(progress * ci.goalpercent.rot, pt.interpfrom.R(), CQuaternion());
    if (ci.flags.True(0x800)) {
        trans.T().x = pt.interpfrom.T().x;
        trans.T().z = pt.interpfrom.T().z;
        trans.T().y = pt.interpfrom.T().y;
    } else {
        trans.T().x = pt.interpfrom.T().x * (1.0f - progress * ci.goalpercent.xz);
        trans.T().z = pt.interpfrom.T().z * (1.0f - progress * ci.goalpercent.xz);
        trans.T().y = pt.interpfrom.T().y * (1.0f - progress * ci.goalpercent.y);
    }
    trans.Append(ci.center);
    CTransformCS::MT *tcs = pt.trans.ComponentSystem<CTransformCS>();
    SCompactPoolHandle htrans = pt.trans.Component();
    trans.Append(tcs->ComputeWorldToParentTransfQ(htrans));
    CTransfQ synctrans = SyncTransform(pt);
    trans.Prepend(synctrans.Inverse());
    pt.newpos = trans.T();
    if (CMath::Abs(pt.newpos.x) < 1.1920929e-07f)
        pt.newpos.x = 0.0f;
    if (CMath::Abs(pt.newpos.y) < 1.1920929e-07f)
        pt.newpos.y = 0.0f;
    if (CMath::Abs(pt.newpos.z) < 1.1920929e-07f)
        pt.newpos.z = 0.0f;
    if (ci.SyncRotation() && ci.goalpercent.rot > 0.0f)
        tcs->DeferredSetLocalRotation(htrans, trans.R().Normalized());
    C3Vector prevpos = tcs->LocalPosition(htrans);
    if (ci.flags.False(0x800) && ci.SyncTranslation() && (ci.goalpercent.xz > 0.0f || ci.goalpercent.y > 0.0f)) {
        if (ci.flags.True(8))
            pt.newpos.y = prevpos.y;
        CPhysicsCS::MT *pcs = pt.phys.ComponentSystem<CPhysicsCS>();
        SCompactPoolHandle phys = pt.phys.Component();
        unsigned int valid = pt.phys.Valid();
        if (valid && pcs->IntegrationEnabled(phys)) {
            float dt = GameSpaceClock()->TimeDelta();
            if (!CMath::FuzzyCmpEQ(dt, 0.0f, 4.76837158e-07f)) {
                C3Vector velocity = (pt.newpos - prevpos) / dt;
                pcs->DeferredSetInheritedLocalVelocity(phys, C3Vector::zero);
                pcs->DeferredSetLocalVelocity(phys, velocity);
                tcs->DeferredSetLocalPosition(htrans, pt.newpos);
            }
        } else {
            if (valid)
                pcs->DeferredSetLocalVelocity(phys, pt.newpos - prevpos);
            tcs->DeferredSetLocalPosition(htrans, pt.newpos);
        }
    }
}
}

namespace NRadEngine {
void CSyncCS::ApplySync(SSyncCI &ci, float progress) const
{
    CTransfQ selfworld;
    CTransfQ targetworld;
    ComputeSyncToWorldTransform(ci.self, selfworld);
    ComputeSyncToWorldTransform(ci.target, targetworld);
    CalculateCenter(ci, selfworld, targetworld);
    if (AffectSelf(ci))
        ApplySync(ci, ci.self, progress);
    if (AffectTarget(ci))
        ApplySync(ci, ci.target, progress);
}
}

namespace NRadEngine {
void CSyncCS::SetupSyncTransforms(SSyncCI &ci) const
{
    CTransfQ selfworld;
    CTransfQ targetworld;
    ComputeSyncToWorldTransform(ci.self, selfworld);
    ComputeSyncToWorldTransform(ci.target, targetworld);
    CalculateCenter(ci, selfworld, targetworld);
    CalculateInterp(ci, selfworld, targetworld);
}
}

namespace NRadEngine {
void CSyncCS::SyncCompletion(SSyncCI &ci) const
{
    if (ci.flags.False(0x800)) {
        ci.flags.Clear(0x581);
        ci.flags.Set(2);
    }
    ApplySync(ci, 1.0f);
    if (ci.flags.True(4))
        ci.compromisepercent = SCompromiseData(1.0f);
    else
        ci.compromisepercent = SCompromiseData(0.0f);
    SetupSyncTransforms(ci);
}
}

namespace NRadEngine {
C3Vector CSyncCS::GetRefPointDirection(SSyncCI::SSyncParticipant &pt, CSymbol64 refpointname)
{
    CModelCS::MT *mcs = pt.model.ComponentSystem<CModelCS>();
    SCompactPoolHandle model = pt.model.comp;
    if (pt.model.transerable)
    {
        CModelCS::MT *cs = pt.model.ComponentSystem<CModelCS>();
        if (cs)
        {
            SActorGUID current = pt.model.game->CurrentActorGUID(SActorGUID(pt.model.gamespace, pt.model.actor));
            model = cs->Component(current.actor, pt.model.compname);
        }
    }
    unsigned __int64 index = mcs->RefPointIndex(model, refpointname);
    const CTransformData *refpoint = mcs->RefPoint(model, index);
    C3Vector result = -refpoint->trans.T().Normalized();
    result = result * mcs->TransfQ(model).R();
    return result * mcs->ComputeLocalToWorldTransfQ(model);
}
}

namespace NRadEngine {
void CSyncCS::UpdateMatchDir(SSyncCI &ci)
{
    ci.matchdirtimer += GameSpaceClock()->TimeDelta();
    float t = CMath::Clamp(ci.matchdirtimer / ci.matchdirduration, 0.0f, 1.0f);
    float refyaw = ci.matchdirstart + t * (ci.matchdirtarget - ci.matchdirstart);
    C3Vector refdir = GetRefPointDirection(ci.self, ci.matchdirrefpoint).ProjectXZ();
    refdir.Normalize();
    float curryaw = CMath::ArcTan2(refdir.x, refdir.z);
    CQuaternion rot;
    rot.FromAngleAxis(refyaw - curryaw, C3Vector::unity);
    CTransfQ trans;
    trans.R() = rot;
    trans.T() = ci.center.T() - ci.center.T() * rot;
    ApplyMatchDir(ci.self, trans, AffectSelf(ci), ci.flags.True(0x18));
    ApplyMatchDir(ci.target, trans, AffectTarget(ci), ci.flags.True(0x28));
    if (ci.matchdirtimer > ci.matchdirduration)
        ci.flags.Clear(0x200);
}
}

namespace NRadEngine {
void CSyncCS::ApplyMatchDir(SSyncCI::SSyncParticipant &pt, const CTransfQ &rot, unsigned int translate, unsigned int)
{
    CTransformCS::MT *tcs = pt.trans.ComponentSystem<CTransformCS>();
    SCompactPoolHandle trans = pt.trans.Component();
    CTransfQ transf = tcs->ComputeParentToWorldTransfQ(trans);
    CTransfQ toparent = transf.Inverse();
    transf.Append(rot);
    transf.Append(toparent);
    CQuaternion nodequat = tcs->LocalRotation(trans);
    tcs->DeferredSetLocalRotation(trans, nodequat * transf.R());
    if (!translate)
        return;
    pt.newpos = pt.newpos * transf;
    C3Vector prevpos = tcs->LocalPosition(trans);
    CPhysicsCS::MT *pcs = pt.phys.ComponentSystem<CPhysicsCS>();
    SCompactPoolHandle phys = pt.phys.Component();
    unsigned int validphys = pt.phys.Valid();
    if (validphys && pcs->IntegrationEnabled(phys)) {
        float dt = GameSpaceClock()->TimeDelta();
        if (!CMath::FuzzyCmpEQ(dt, 0.0f, 4.76837158e-07f)) {
            C3Vector velocity = (pt.newpos - prevpos) / dt;
            pcs->DeferredSetInheritedLocalVelocity(phys, C3Vector::zero);
            pcs->DeferredSetLocalVelocity(phys, velocity);
        }
    } else {
        tcs->DeferredSetLocalPosition(trans, pt.newpos);
    }
}
}

namespace NRadEngine {
void CSyncCS::ForceSyncComplete(SSyncCI &ci) {
    if (!IsSyncValid(ci)) {
        ExitSync(ci);
        return;
    }
    ApplySync(ci, 1.0f);
    SyncCompletion(ci);
}
}

namespace NRadEngine {

void CSyncCS::ExitSync(SSyncCI &ci)
{
    unsigned int selfvalid = ci.self.trans.Valid();
    unsigned int targetvalid = ci.target.trans.Valid();
    SSyncGroup *group = FindGroup(ci.groupname);
    if (group && group->collbody.ResolveBody())
        StopPushOut(ci.groupname);
    if (selfvalid)
        RemoveMember(ci.self, ci.groupname);
    if (targetvalid)
        RemoveMember(ci.target, ci.groupname);
    if (selfvalid && ci.self.joint.jointindex != 0xffffffff)
        ci.self.RestoreEarlyUpdate(this);
    if (targetvalid && ci.target.joint.jointindex != 0xffffffff)
        ci.target.RestoreEarlyUpdate(this);
    ci.flags.Clear(0x583);
    ci.groupname = kEmptySymbol;
}
}

namespace NRadEngine {
CSyncCS::SSyncGroup *CSyncCS::FindGroup(CSymbol64 groupname)
{
    for (unsigned __int64 i = 0; i < syncgroups.Used(); ++i) {
        if (syncgroups[i].name == groupname)
            return &syncgroups[i];
    }
    return 0;
}
}

namespace NRadEngine {
void CSyncCS::AddMember(SSyncCI::SSyncParticipant &pt, SSyncGroup &group)
{
    if (group.phys.Used() == 0) {
        CPhBody *body = group.collbody.ResolveBody();
        if (body) {
            body->ItemZone().MTLock();
            body->SetLocallyActive(1, 1);
            body->ItemZone().MTUnlock();
        }
    }
    CPhysicsCS::MT *pcs = pt.phys.ComponentSystem<CPhysicsCS>();
    if (!pcs)
        return;
    if (pt.phys.Valid()) {
        CPhTarget body = pcs->PrimaryBody(pt.phys.Component());
        if (body.HasTarget()) {
            CPhZone &zone = body.TargetZone();
            zone.MTLock();
            for (unsigned __int64 i = 0; i < group.phys.Used(); ++i) {
                CComponentHandle<CPhysicsCS> &phys = group.phys[i];
                if (!phys.Valid())
                    continue;
                pcs = phys.ComponentSystem<CPhysicsCS>();
                CPhTarget target = pcs->PrimaryBody(phys.Component());
                if (target.HasTarget())
                    zone.AddExclusionRecord(target, body);
            }
            zone.MTUnlock();
        }
    }
    group.phys.Grow(pt.phys);
    group.trans.Grow(pt.trans);
    group.anim.Grow(pt.anim);
}
}

namespace NRadEngine {
void CSyncCS::AddMember(SSyncCI::SSyncParticipant &participant, CSymbol64 groupname)
{
    SSyncGroup *sg = FindGroup(groupname);
    if (sg) {
        AddMember(participant, *sg);
    } else if (syncgroups.Used() < syncgroups.Allocated()) {
        syncgroups.Grow();
        SSyncGroup &group = syncgroups.GetLast();
        group.name = groupname;
        AddMember(participant, group);
    }
}
}

namespace NRadEngine {
void CSyncCS::RemoveMember(SSyncCI::SSyncParticipant &pt, SSyncGroup &group)
{
    for (unsigned __int64 i = 0; i < group.trans.Used();) {
        if (group.trans[i] == pt.trans) {
            group.phys[i] = group.phys.GetLast();
            group.phys.RemoveLast();
            group.trans[i] = group.trans.GetLast();
            group.trans.RemoveLast();
            group.anim[i] = group.anim.GetLast();
            group.anim.RemoveLast();
        } else {
            ++i;
        }
    }
    CPhysicsCS::MT *pcs = pt.phys.ComponentSystem<CPhysicsCS>();
    if (!pcs)
        return;
    if (pt.phys.Valid()) {
        CPhTarget body = pcs->PrimaryBody(pt.phys.Component());
        if (body.HasTarget()) {
            CPhZone &zone = body.TargetZone();
            zone.MTLock();
            for (unsigned __int64 i = 0; i < group.phys.Used(); ++i) {
                CComponentHandle<CPhysicsCS> &phys = group.phys[i];
                if (!phys.Valid())
                    continue;
                pcs = phys.ComponentSystem<CPhysicsCS>();
                CPhTarget target = pcs->PrimaryBody(phys.Component());
                if (target.HasTarget())
                    zone.RemoveExclusionRecord(target, body);
            }
            zone.MTUnlock();
        }
    }
}
}

namespace NRadEngine {
void CSyncCS::RemoveMember(SSyncCI::SSyncParticipant &pt, CSymbol64 groupname)
{
    for (unsigned __int64 i = 0; i < syncgroups.Used();) {
        SSyncGroup &sg = syncgroups[i];
        if (syncgroups[i].name != groupname) {
            ++i;
            continue;
        }
        RemoveMember(pt, sg);
        if (sg.trans.Used() == 0) {
            CPhBody *body = sg.collbody.ResolveBody();
            if (body) {
                body->ItemZone().MTLock();
                body->SetLocallyActive(0, 1);
                body->ItemZone().MTUnlock();
            }
            sg.Reset();
            syncgroups[i] = syncgroups.GetLast();
            syncgroups.RemoveLast();
        } else {
            ++i;
        }
    }
}
}

namespace NRadEngine {
void CSyncCS::CopySetupParams(SSyncCI &ci, const SSyncSetup &setup)
{
    CncaGameSpace::MT *selfgamespace = gamespace->GameSpaceMT(setup.selfgamespace);
    ci.self.model.Find(selfgamespace, setup.self, kEmptySymbol);
    ci.self.anim.Find(selfgamespace, setup.self, kEmptySymbol);
    ci.self.trans.Find(selfgamespace, setup.self, kEmptySymbol);
    ci.self.phys.Find(selfgamespace, setup.self, kEmptySymbol);
    if (setup.selfrefpoint != kEmptySymbol) {
        CModelCS::MT *mcs = ci.self.model.ComponentSystem<CModelCS>();
        if (!mcs) {
            do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Sync could not find self model for specified refpoint '%s'", setup.selfrefpoint.String()); } while (0);
            return;
        }
        ci.self.joint.refpointindex = mcs->RefPointIndex(ci.self.model.Component(), setup.selfrefpoint);
        if (ci.self.joint.refpointindex == 0xffffffff) {
            do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Sync could not find specified self refpoint '%s'", setup.selfrefpoint.String()); } while (0);
            return;
        }
    } else {
        ci.self.joint.refpointindex = 0xffffffffffffffff;
    }
    if (setup.selfjoint != kEmptySymbol) {
        CAnimationCS::MT *acs = ci.self.anim.ComponentSystem<CAnimationCS>();
        if (!acs) {
            do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Sync could not find self animation component for specified self joint '%s'", setup.selfjoint.String()); } while (0);
            return;
        }
        SCompactPoolHandle h = ci.self.anim.Component();
        ci.self.joint.jointindex = acs->JointIndex(h, setup.selfjoint);
        if (ci.self.joint.jointindex == 0xffffffff) {
            do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Sync could not find specified self joint '%s'", setup.selfjoint.String()); } while (0);
            return;
        }
        ci.self.zerojoint.jointindex = acs->JointIndex(h, RAD_SYM("zerojoint"));
    } else {
        ci.self.joint.jointindex = 0xffffffff;
    }
    ci.self.joint.savedearlyupdate = CFlagsT<unsigned int, 1>(0);
    ci.flags.SetTo(0x80, setup.flags.True(4));
    CncaGameSpace::MT *targetgamespace = gamespace->GameSpaceMT(setup.targetgamespace);
    ci.target.model.Find(targetgamespace, setup.target, kEmptySymbol);
    ci.target.anim.Find(targetgamespace, setup.target, kEmptySymbol);
    ci.target.trans.Find(targetgamespace, setup.target, kEmptySymbol);
    ci.target.phys.Find(targetgamespace, setup.target, kEmptySymbol);
    if (setup.targetrefpoint != kEmptySymbol) {
        CModelCS::MT *mcs = ci.target.model.ComponentSystem<CModelCS>();
        if (!mcs) {
            do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Sync could not find target model for specified refpoint '%s'", setup.targetrefpoint.String()); } while (0);
            return;
        }
        SCompactPoolHandle h = ci.target.model.Component();
        ci.target.joint.refpointindex = mcs->RefPointIndex(h, setup.targetrefpoint);
        if (ci.target.joint.refpointindex == 0xffffffff) {
            do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Sync could not find specified self refpoint '%s'", setup.targetrefpoint.String()); } while (0);
            return;
        }
    } else {
        ci.target.joint.refpointindex = 0xffffffffffffffff;
    }
    if (setup.targetjoint != kEmptySymbol) {
        CAnimationCS::MT *acs = ci.target.anim.ComponentSystem<CAnimationCS>();
        if (!acs) {
            do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Sync could not find target animation component for specified target joint '%s'", setup.targetjoint.String()); } while (0);
            return;
        }
        SCompactPoolHandle h = ci.target.anim.Component();
        ci.target.joint.jointindex = acs->JointIndex(h, setup.targetjoint);
        if (ci.target.joint.jointindex == 0xffffffff) {
            do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Sync could not find specified self refpoint '%s'", setup.targetjoint.String()); } while (0);
            return;
        }
        ci.target.zerojoint.jointindex = acs->JointIndex(h, RAD_SYM("zerojoint"));
    } else {
        ci.target.joint.jointindex = 0xffffffff;
    }
    ci.target.joint.savedearlyupdate = CFlagsT<unsigned int, 1>(0);
    ci.target.usepos = setup.flags.True(2);
    ci.target.pos = setup.targettransform;
    ci.flags.SetTo(0x100, setup.flags.True(8));
    ci.SetIsPrimary(setup.flags.True(1));
    if (setup.rotationfirstblendtime > 1.1920929e-07f) {
        ci.rotblendtime = setup.rotationfirstblendtime;
        ci.rotblendtimeinv = 1.0f / setup.rotationfirstblendtime;
        ci.flags.Set(0x800);
    }
    ci.groupname = setup.groupname;
    ci.SetSyncTranslation(setup.flags.True(0x20));
    ci.SetSyncRotation(setup.flags.True(0x40));
}
}

namespace NRadEngine {

void CSyncCS::UpdateComponents()
{
    CSimpleTable<SCompactPoolHandle> sorted;
    sorted.Setup(CMemParmsT<unsigned __int64>(components.numenabled, 0, CThreadData<CStackAllocator, 0>::Instance()));
    for (unsigned short i = 0; i < components.numenabled; ++i) {
        SSyncCI &ci = components.entries[i];
        if (ci.flags.False(3))
            continue;
        if (!IsSyncValid(ci)) {
            ExitSync(ci);
            continue;
        }
        SCompactPoolHandle hpool = components.HandleFromCompactIndex(i);
        if (ci.IsPrimary())
            sorted.Insert(0, hpool);
        else
            sorted.Grow(hpool);
    }
    for (unsigned short i = 0; i < sorted.Used(); ++i) {
        SSyncCI &ci = components.Get(sorted[i]);
        if (ci.flags.True(0x400))
            ci.curtime = 1.0f / ci.goaltimeinv;
        unsigned int setup = ci.flags.True(0x180);
        ci.flags.Clear(0x180);
        if (setup)
            SetupSyncTransforms(ci);
        float progress = 1.0f;
        unsigned int completed = 0;
        if (ci.flags.True(1)) {
            ci.curtime += GameSpaceClock()->TimeDelta();
            progress = GetProgress(ci);
            if (CMath::FuzzyCmpEQ(progress, 1.0f, 1.1920929e-07f)) {
                if (ci.flags.True(0x800)) {
                    progress = 1.0f;
                    SyncCompletion(ci);
                    ci.flags.Clear(0x800);
                    ci.curtime = 0.0f;
                    completed = 1;
                } else {
                    progress = 1.0f;
                    SyncCompletion(ci);
                    completed = 1;
                }
            }
        }
        if (!completed && ci.flags.True(3))
            ApplySync(ci, progress);
        if (ci.flags.True(0x200))
            UpdateMatchDir(ci);
    }
}
}

namespace NRadEngine {
void CSyncCS::UpdateSyncGroups()
{
    for (unsigned short sgidx = 0; sgidx < syncgroups.Used(); ++sgidx) {
        SSyncGroup &sg = syncgroups[sgidx];
        unsigned __int64 used = sg.trans.Used();
        if (used == 0)
            continue;
        CPhBody *body = sg.collbody.ResolveBody();
        if (body) {
            C3Vector com(0.0f);
            for (unsigned __int64 i = 0; i < used; ++i) {
                CComponentHandle<CTransformCS> &trans = sg.trans[i];
                CTransformCS::MT *tcs = trans.ComponentSystem<CTransformCS>();
                com += tcs->LocalPosition(trans.Component());
                CComponentHandle<CPhysicsCS> &hphys = sg.phys[i];
                if (hphys.Valid()) {
                    CPhysicsCS::MT *pcs = hphys.ComponentSystem<CPhysicsCS>();
                    SCompactPoolHandle phys = hphys.Component();
                    pcs->DeferredSetForceWarp(phys, 0);
                    if (sg.savedvelvalid)
                        pcs->DeferredSetLocalVelocity(phys, pcs->LocalVelocity(phys) + sg.savedvel);
                }
            }
            com /= (float)used;
            body->ItemZone().MTLock();
            body->SetPosImmediate(com + C3Vector::unity * 0.5f, 1, 1, 1);
            CPhBodyParticles particles(*body);
            if (sg.pushjoint == kEmptySymbol) {
                CComponentHandle<CTransformCS> &trans = sg.trans[0];
                CTransformCS::MT *tcs = trans.ComponentSystem<CTransformCS>();
                const CQuaternion &q = tcs->LocalRotation(trans.Component());
                body->SetOrientImmediate(q, 1, 1, 1);
                body->SetPolarization(q, 1);
            } else if (sg.anim[0].Valid()) {
                CComponentHandle<CAnimationCS> &anim = sg.anim[0];
                CAnimationCS::MT *acs = anim.ComponentSystem<CAnimationCS>();
                const CQuaternion &q = acs->Joint(anim.Component(), sg.pushjoint).R();
                body->SetOrientImmediate(q, 1, 1, 1);
                body->SetPolarization(q, 1);
            }
            body->ItemZone().MTUnlock();
            CTable<CPhParticleQ> &particleqs = particles.ParticleQs();
            for (unsigned __int64 i = 0; i < particleqs.Used(); ++i)
                particleqs[i].q = com + C3Vector::unity * 0.5f;
            sg.attemptedpos = com + C3Vector::unity * 0.5f;
        }
        sg.savedvelvalid = 0;
    }
}
}

namespace NRadEngine {
int CSyncCS::Initialize()
{
    RAD_CHECK_RETURN(CComponentSystem::Initialize());
    syncgroups.Setup(CMemParmsT<unsigned __int64>(16, 0, &Allocator()), 0);
    syncqueue.Initialize(16);

    RAD_CHECK_RETURN(InitializeComponentsFromData(datatable, components, &CSyncCS::InitSyncCI, nullptr));
    eventlistener = gamespace->GetST()->RegisterEventListener<SComponentEvent, CSyncCS, &CSyncCS::HandleEvent>(this, RAD_SYM("camera_cut"));
    return 0;
}
}

namespace NRadEngine {
int CSyncCS::Shutdown()
{
    CGlobal<CEngine> engine(0);
    CPhZone *zone = engine->RootNode3D()->Zone().ResolveZone();
    zone->MTLock();
    for (unsigned __int64 i = 0; i < syncgroups.Used(); ++i) {
        if (syncgroups[i].collbody.ResolveBody())
            zone->DeleteBody(syncgroups[i].collbody.Id());
    }
    zone->MTUnlock();
    syncqueue.Shutdown();
    syncgroups.Reset();
    components.Shutdown();
    datatable = 0;
    if (eventlistener != 0xffffffffffffffff) {
        gamespace->GetST()->UnregisterEventListener<SComponentEvent>(eventlistener);
        eventlistener = 0xffffffffffffffff;
    }
    return CComponentSystem::Shutdown();
}
}

namespace NRadEngine {
unsigned int CSyncCS::HandleEvent(const SComponentEvent &event)
{
    if (event.name == RAD_SYM("camera_cut")) {
        for (unsigned __int64 i = 0; i < components.numenabled; i++) {
            SSyncCI &ci = components.entries[i];
            if (ci.flags.True(1))
                QueueSyncCompletion(ci);
        }
    }
    return 0;
}
}

namespace NRadEngine {
void CSyncCS::UpdatePrePhysics()
{
    UpdateComponents();
    UpdateSyncGroups();
    CPair<SCompactPoolHandle, SSyncSetup> entry;
    while (syncqueue.Dequeue(entry))
        SyncToTarget(entry.first, entry.second);
}
}

namespace NRadEngine {
void CSyncCS::UpdatePostPhysics()
{
    for (unsigned short sgidx = 0; sgidx < syncgroups.Used(); ++sgidx) {
        SSyncGroup &sg = syncgroups[sgidx];
        unsigned __int64 used = sg.trans.Used();
        if (used == 0)
            continue;
        CPhBody *body = sg.collbody.ResolveBody();
        if (body) {
            C3Vector finalpos = body->PosImmediate();
            C3Vector offset = (finalpos - sg.attemptedpos) * 0.05f;
            offset.y = 0.0f;
            float dt = GameSpaceClock()->TimeDelta();
            if (dt > 1.1920929e-07f)
                sg.savedvel = offset / dt;
            sg.savedvelvalid = 1;
            for (unsigned __int64 i = 0; i < used; ++i) {
                CComponentHandle<CPhysicsCS> &hphys = sg.phys[i];
                CComponentHandle<CTransformCS> &htrans = sg.trans[i];
                if (htrans.Valid()) {
                    CTransformCS::MT *tcs = htrans.ComponentSystem<CTransformCS>();
                    SCompactPoolHandle trans = htrans.Component();
                    tcs->DeferredSetLocalPosition(trans, tcs->LocalPosition(trans) + offset);
                }
                if (hphys.Valid())
                    hphys.ComponentSystem<CPhysicsCS>()->DeferredSetLocalVelocity(hphys.Component(), sg.savedvel);
            }
        }
    }
}
}

namespace NRadEngine {
void CSyncCS::StartPushOut(CSymbol64 groupname, C2Vector xrange, C2Vector zrange, CSymbol64 orijoint)
{
    SSyncGroup *group = FindGroup(groupname);
    if (!group)
        return;
    if (group->collbody.ResolveBody()) {
        do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "Attempting to start sync pushout on group '%s', which already has a body.", groupname.String()); } while (0);
        return;
    }
    CGlobal<CEngine> engine(0);
    CPhZone *zone = engine->RootNode3D()->Zone().ResolveZone();
    zone->MTLock();
    CPhId bodyid = zone->CreateBody();
    CPhBody &body = zone->Body(bodyid);
    group->collbody = body.Target();
    C3Vector verts[4] = {
        C3Vector(xrange.y, 0.0f, zrange.y),
        C3Vector(xrange.y, 0.0f, zrange.x),
        C3Vector(xrange.x, 0.0f, zrange.x),
        C3Vector(xrange.x, 0.0f, zrange.y),
    };
    body.SetupQuad(verts, kEmptySymbol, 1);
    body.SetPriority(-1000.0f);
    body.ColExclude().Flags() = 0x2f;
    body.BodyType().Flags() = 1;
    body.SetDynamicCollision(1);
    body.SetLocallyActive(1, 1);
    body.SetEffectCollision(0);
    body.SetForceFieldCollision(0);
    body.SetFeelsForceFields(0);
    body.SetIntegrates(0);
    body.SetDynamicFriction(0.0f);
    body.SetStaticFriction(0.0f);
    body.SetPolarizationK(1.0f);
    zone->MTUnlock();
    group->pushjoint = orijoint;
}
}

namespace NRadEngine {
void CSyncCS::StopPushOut(CSymbol64 groupname)
{
    SSyncGroup *group = FindGroup(groupname);
    if (group && group->collbody.ResolveBody()) {
        CGlobal<CEngine> engine(0);
        CPhZone *zone = engine->RootNode3D()->Zone().ResolveZone();
        zone->MTLock();
        zone->DeleteBody(group->collbody.Id());
        zone->MTUnlock();
        group->savedvelvalid = 0;
        group->collbody.Reset();
    }
}
}

namespace NRadEngine {
void CSyncCS::SyncToTarget(SCompactPoolHandle component, SSyncSetup setup)
{
    SSyncCI &ci = components.Get(component);
    CopySetupParams(ci, setup);
    if (!IsSyncValid(ci))
        return;
    ci.goalpercent.s = setup.selfpercent.s + setup.targetpercent.s;
    ci.goalpercent.xz = setup.selfpercent.xz + setup.targetpercent.xz;
    ci.goalpercent.y = setup.selfpercent.y + setup.targetpercent.y;
    ci.goalpercent.rot = setup.selfpercent.rot + setup.targetpercent.rot;
    if (ci.goalpercent.s > 0.0f)
        ci.compromisepercent.s = setup.selfpercent.s / ci.goalpercent.s;
    else
        ci.compromisepercent.s = 0.0f;
    if (ci.goalpercent.xz > 0.0f)
        ci.compromisepercent.xz = setup.selfpercent.xz / ci.goalpercent.xz;
    else
        ci.compromisepercent.xz = 0.0f;
    if (ci.goalpercent.y > 0.0f)
        ci.compromisepercent.y = setup.selfpercent.y / ci.goalpercent.y;
    else
        ci.compromisepercent.y = 0.0f;
    if (ci.goalpercent.rot > 0.0f)
        ci.compromisepercent.rot = setup.selfpercent.rot / ci.goalpercent.rot;
    else
        ci.compromisepercent.rot = 0.0f;
    ci.curtime = 0.0f;
    float avgcomp = (ci.compromisepercent.s + ci.compromisepercent.xz + ci.compromisepercent.y + ci.compromisepercent.rot) / 4.0f;
    AddMember(ci.self, setup.groupname);
    if (!ci.target.usepos)
        AddMember(ci.target, setup.groupname);
    ci.groupname = setup.groupname;
    if (ci.self.joint.jointindex != 0xffffffff) {
        ci.self.SaveEarlyUpdate(this);
        CAnimationCS::MT *acs = ci.self.anim.ComponentSystem<CAnimationCS>();
        acs->DeferredSetEarlyUpdateJoint(ci.self.anim.Component(), ci.self.joint.jointindex, 1, 1, 1);
        if (ci.self.zerojoint.jointindex != 0xffffffff)
            acs->DeferredSetEarlyUpdateJoint(ci.self.anim.Component(), ci.self.zerojoint.jointindex, 1, 1, 1);
        ci.flags.Set(0x80);
    }
    if (ci.target.joint.jointindex != 0xffffffff && !ci.target.usepos) {
        ci.target.SaveEarlyUpdate(this);
        CAnimationCS::MT *acs = ci.target.anim.ComponentSystem<CAnimationCS>();
        acs->DeferredSetEarlyUpdateJoint(ci.target.anim.Component(), ci.target.joint.jointindex, 1, 1, 1);
        if (ci.target.zerojoint.jointindex != 0xffffffff)
            acs->DeferredSetEarlyUpdateJoint(ci.target.anim.Component(), ci.target.zerojoint.jointindex, 1, 1, 1);
        ci.flags.Set(0x100);
    }
    ci.flags.Set(1);
    ci.flags.Clear(2);
    unsigned int synchtotarget = avgcomp > 0.5f || !AffectTarget(ci);
    if (setup.flags.True(0x10))
        synchtotarget = !synchtotarget;
    ci.flags.SetTo(4, synchtotarget);
    if (CMath::FuzzyCmpEQ(setup.time, 0.0f, 1.1920929e-07f)) {
        if (ci.flags.False(0x180)) {
            ForceSyncComplete(ci);
        } else {
            QueueSyncCompletion(ci);
            ci.goaltimeinv = 1.0f;
        }
        return;
    }
    ci.goaltimeinv = 1.0f / setup.time;
    if (ci.flags.False(0x180))
        SetupSyncTransforms(ci);
    if (setup.flags.True(0x80))
        StartPushOut(setup.groupname, setup.xrange, setup.zrange, setup.orijoint);
}
}

namespace NRadEngine {
void CSyncCS::DeferredSyncToTarget(SCompactPoolHandle hpool, const SSyncSetup &setup) {
    const unsigned int queued = syncqueue.Enqueue(CPair<SCompactPoolHandle, SSyncSetup>(hpool, setup));
    if (!queued)
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Unable to queue sync to target. Increase queue size."); } while (0);
}
}

namespace NRadEngine {
void CSyncCS::Translate(const C3Vector &offset)
{
    for (unsigned short entryidx = 0; entryidx < components.numenabled; ++entryidx) {
        SSyncCI &ci = components.entries[entryidx];
        ci.center.T() += offset;
        ci.self.pos.T() += offset;
        ci.target.pos.T() += offset;
    }
    unsigned __int64 iused = syncgroups.Used();
    for (unsigned __int64 i = 0; i < iused; ++i) {
        SSyncGroup &sg = syncgroups[i];
        sg.attemptedpos += offset;
    }
}
}
