#include "nodes/cphysicsnode.h"
#include "engine/libs/gs/data/sgirradiancevolumedata.h"
#include "engine/libs/gs/compute/cgcomputelighting.h"
#include "engine/libs/physics/cphbody.h"
#include "engine/libs/physics/cphsystem.h"
#include "engine/libs/multicore/ctaskkernel.h"
#include "engine/libs/essentials/cglobal.h"
#include "engine/libs/scene/cnode.h"
#include "containers/cstackallocator.h"
#include "multicore/ctaskscheduler.h"
#include "numerics/c33matrix.h"
#include "physics/cphzone.h"
#include "presence/cpresence.h"
#include "simulation/cclock.h"
#include "threading/cthreaddata.h"

namespace NRadEngine {
void CPhysicsNode::PushTransformToPhysicsMT(CTaskKernel &, const STask &task)
{
    SBatchedPushData &bdata = *static_cast<SBatchedPushData *>(task.mem);
    CNode *iterator = bdata.startchild;
    const CTransfQ &ltw = bdata.node->LocalToWorld();
    for (unsigned __int64 i = 0; i < 8 && iterator; ++i, iterator = static_cast<CNode *>(iterator->Next())) {
        if (iterator->IsType<CNode3D>())
            static_cast<CNode3D *>(iterator)->PushTransformToPhysics(ltw, bdata.dirty, bdata.unitscale);
    }
}
}

namespace NRadEngine {
void CPhysicsNode::PushTransformToPhysics(const CTransfQ &ptoworld, unsigned int dirty, unsigned int unitscale)
{
    dirty = dirty || status.True(0x80) || status.True(0x400);
    CPhBody *b = body.ResolveBody();
    CPhZone *z = zone.ResolveZone();
    if (b && RealTimeSim()) {
        float timescale = 1.0f / CGlobal<CClock, 0>::Instance()->CurTimeScale();
        b->SetLocalTimeScale(timescale);
    }
    if (dirty) {
        if (b && b->LocallyActive() && b->DynamicMode()) {
            CQuaternion orient = ptoworld.R() * ToLocal().Q();
            orient.Normalize();
            b->SetOrientGoal(orient);
            b->SetPolarization(orient, 1);
            unsigned __int64 particleidx = b->ParticleIndex();
            C3Vector newpos = ToLocal().T() * ptoworld;
            if (status.True(0x1000)) {
                b->ItemZone().MTLock();
                if (particleidx == (unsigned __int64)-1)
                    b->SetPosImmediate(newpos, 1, 1, 0);
                else
                    b->SetParticleImmediate(newpos, particleidx, 1, 1, 0);
                b->SetVelocity(C3Vector::zero, 0);
                b->SetAngularVelocity(C3Vector::zero);
                b->ItemZone().MTUnlock();
            } else {
                if (particleidx == (unsigned __int64)-1)
                    b->SetPosGoal(newpos);
                else
                    b->SetParticleGoal(newpos, particleidx);
                if (b->Integrates()) {
                    b->SetVelocity(vel * ptoworld.R(), 0);
                    b->SetAngularVelocity(angvel * ptoworld.R());
                }
            }
        }
        if (z && status.False(0x200)) {
            if (status.True(0x800)) {
                z->SetTransf(ToLocal());
                status.Clear(0x800);
            } else {
                z->SetTransfGoal(ToLocal());
            }
        }
    }
    status.Clear(0x1000);
    if (ChildHasPhysics()) {
        if (!z || status.True(0x200)) {
            ltoworld.SetT(ToLocal().T());
            ltoworld.SetR(ToLocal().Q());
            ltoworld.SetS(1.0f);
        } else {
            ltoworld = CTransfQ(C3Vector(0.0f), CQuaternion(), 1.0f);
        }
        ltoworld.Append(ptoworld);

        CNode *iterator = static_cast<CNode *>(Children().Head());
        unsigned __int64 idx = 8;
        CGlobal<CTaskScheduler, 0> scheduler(0);
        CThreadData<CTaskKernel, 0> kernel;
        TTaskGroup *group = scheduler->AddGroup();
        CThreadData<CStackAllocator, 0> alloc;
        __int64 numtasks = 0;
        while (iterator) {
            if (idx == 8) {
                SBatchedPushData *data = (SBatchedPushData *)alloc->DirectAlloc(sizeof(SBatchedPushData), 0);
                data->startchild = iterator;
                data->node = this;
                data->dirty = dirty;
                data->unitscale = unitscale;
                scheduler->AddTask(&PushTransformToPhysicsMT, data, 0, group, 0, (unsigned int)-1, (unsigned int)-1, eTaskPriorityNormal,
                                   "PushTransformToPhysicsMT", 0x80ff0000);
                ++numtasks;
                idx = 1;
                iterator = static_cast<CNode *>(iterator->Next());
            } else {
                ++idx;
                iterator = static_cast<CNode *>(iterator->Next());
            }
        }
        kernel->SyncOnGroup(group, eTaskGroupSyncAny, "<sync>");
        scheduler->RemoveGroup(group);
        while (--numtasks >= 0)
            alloc->DirectFree();
    }
    status.Clear(0x80);
}
}

namespace NRadEngine {
void CPhysicsNode::PullTransformFromPhysics() {
    CTransfQ transform;
    if ((status.flags[0] & 0x200) && parent)
        transform = ComputeWorldToParentTransfQ(this);
    PullTransformFromPhysics(transform);
}
}

namespace NRadEngine {
void CPhysicsNode::PullTransformFromPhysicsMT(CTaskKernel &, const STask &task)
{
    SBatchedPullData &bdata = *static_cast<SBatchedPullData *>(task.mem);
    CNode *iterator = bdata.startchild;
    const CTransfQ &wtli = bdata.node->WorldToLocal();
    for (unsigned __int64 i = 0; i < 8 && iterator; ++i, iterator = static_cast<CNode *>(iterator->Next())) {
        if (iterator->IsType<CNode3D>())
            static_cast<CNode3D *>(iterator)->PullTransformFromPhysics(wtli);
    }
}
}

namespace NRadEngine {
void CPhysicsNode::PullTransformFromPhysics(const CTransfQ &wtoparent)
{
    const CPhBody *b = body.ResolveBody();
    if (b && b->LocallyActive() && b->DynamicMode() && !b->Asleep() && status.False(0x4000)) {
        unsigned __int64 particleidx = b->ParticleIndex();
        if (particleidx == (unsigned __int64)-1)
            CNode3D::SetT(b->PosGoal() * wtoparent);
        else
            CNode3D::SetT(b->ParticleGoal(particleidx) * wtoparent);
        if (b->PolarizationK() == 1.0f && (status.False(0x2000) || b->RigidCollision() == 1.0f)) {
            CNode3D::SetQ(wtoparent.R() * b->Polarization());
        } else if (b->PolarizationK() == 1.0f) {
            CQuaternion outputq = wtoparent.R() * b->OrientImmediate();
            C33Matrix mat = outputq;
            if (CMath::Abs(mat.Row2().y) > 0.999999881f) {
                mat = C33Matrix();
            } else {
                mat.Row0() = C3Vector::unity.Cross(mat.Row2()).Normalized();
                mat.Row2() = mat.Row0().Cross(C3Vector::unity).Normalized();
                mat.Row1() = C3Vector::unity;
            }
            outputq.FromRotationMatrix(mat);
            CNode3D::SetQ(wtoparent.R() * outputq);
        } else {
            CNode3D::SetQ(wtoparent.R() * b->OrientImmediate());
        }
        SetVelocity(b->Velocity() * wtoparent.R());
        SetAngularVelocity(b->AngularVelocity() * wtoparent.R());
    }
    status.Clear(0x80);
    if (ChildHasPhysics()) {
        if (status.True(0x200) && parent) {
            wtolocal.SetT(ToLocal().T());
            wtolocal.SetR(ToLocal().Q());
            wtolocal.SetS(1.0f);
            wtolocal.Invert();
            wtolocal.Prepend(wtoparent);
        }

        CNode *iterator = static_cast<CNode *>(Children().Head());
        unsigned __int64 idx = 8;
        CGlobal<CTaskScheduler, 0> scheduler(0);
        CThreadData<CTaskKernel, 0> kernel;
        TTaskGroup *group = scheduler->AddGroup();
        CThreadData<CStackAllocator, 0> alloc;
        __int64 numtasks = 0;
        while (iterator) {
            if (idx == 8) {
                SBatchedPullData *data = (SBatchedPullData *)alloc->DirectAlloc(sizeof(SBatchedPullData), 0);
                data->startchild = iterator;
                data->node = this;
                scheduler->AddTask(&PullTransformFromPhysicsMT, data, 0, group, 0, (unsigned int)-1, (unsigned int)-1, eTaskPriorityNormal,
                                   "PullTransformFromPhysicsMT", 0x80ff0000);
                ++numtasks;
                idx = 1;
                iterator = static_cast<CNode *>(iterator->Next());
            } else {
                ++idx;
                iterator = static_cast<CNode *>(iterator->Next());
            }
        }
        kernel->SyncOnGroup(group, eTaskGroupSyncAny, "<sync>");
        scheduler->RemoveGroup(group);
        while (--numtasks >= 0)
            alloc->DirectFree();
    }
}
}

namespace NRadEngine {
void CPhysicsNode::WakeDescendants()
{
    CPhBody *b = body.ResolveBody();
    if (b && b->Asleep())
        b->WakeUpDeferred();
    if (ChildHasPhysics()) {
        for (CNode *iterator = Children().Head(); iterator; iterator = static_cast<CNode *>(iterator->Next())) {
            if (iterator->IsType<CNode3D>())
                static_cast<CNode3D *>(iterator)->WakeDescendants();
        }
    }
}
}

namespace NRadEngine {
void CPhysicsNode::LinkToParent(CNode *into)
{
    CNode *oldparent = parent;
    CNode3D::LinkToParent(into);
    status.Clear(0x400);
    if (HasPhysics() || ChildHasPhysics()) {
        CNode *cur = oldparent;
        while (cur) {
            RAD_ASSERT(cur->ChildHasPhysics());
            unsigned int none = 1;
            const CNode *child = static_cast<const CNode *>(cur->Children().Head());
            while (child) {
                if (child->HasPhysics() || child->ChildHasPhysics()) {
                    none = 0;
                    break;
                }
                child = static_cast<const CNode *>(child->Next());
            }
            if (none) {
                cur->SetChildHasPhysics(0);
                cur = cur->Parent();
            } else {
                cur = 0;
            }
        }
        cur = into;
        while (cur && !cur->ChildHasPhysics()) {
            cur->SetChildHasPhysics(1);
            cur = cur->Parent();
        }
    }
    if (!into)
        return;
    CPhBody *b = body.ResolveBody();
    CPhysicsNode *pn = into->IsType<CPhysicsNode>() ? prcast_<CPhysicsNode>(into) : 0;
    CPhZone *pz = pn ? pn->Zone().ResolveZone() : 0;
    if (pz) {
        RAD_ASSERT(!zone.ResolveZone() || zone.ResolveZone() == pz);
        zone = pn->zone;
        status.Set(0x200);
    } else {
        if (!b && status.True(0x200)) {
            zone.Reset();
            status.Clear(0x200);
        }
        do {
            into = into->Parent();
        } while (into && !into->IsType<CPhysicsNode>());
        if (into) {
            pn = prcast_<CPhysicsNode>(into);
            zone = pn->zone;
            status.Set(0x200);
        } else {
            RAD_ASSERT(!b);
        }
    }
}
}

namespace NRadEngine {
void CPhysicsNode::SetBody(CPhTarget b)
{
    for (CNode *p = parent; p && !p->status.True(0x10); p = p->parent)
        p->status.Set(0x10);
    body = b;
    status.Set(0x188);
}
}

namespace NRadEngine {
void CPhysicsNode::ClearBody() {
    if (body.HasTarget()) {
        body.Reset();
        status.Clear(0x108);
        status.Set(0x80);
        if (!ChildHasPhysics()) {
            CNode *p = Parent();
            while (p) {
                unsigned int clear = 1;
                for (CNode *c = p->Children().Head(); c; c = static_cast<CNode *>(c->Next())) {
                    if (c->HasPhysics() || c->ChildHasPhysics()) {
                        clear = 0;
                        break;
                    }
                }
                if (clear) {
                    p->SetChildHasPhysics(0);
                    p = p->Parent();
                } else {
                    p = 0;
                }
            }
        }
    }
}
}

namespace NRadEngine {
void CPhysicsNode::SetInitialZoneGridSize(float side)
{
    initialzonegridsize = side;
}
}

namespace NRadEngine {
CPhTarget CPhysicsNode::CreatePhysicsZone(CAllocator *allocator) {
    CPhId zoneid = CGlobal<CPhSystem>::Instance()->CreateZone();
    CPhZone &z = CGlobal<CPhSystem>::Instance()->Zone(zoneid);
    zone = z.Target();
    z.Setup(initialzonegridsize, 2.0f, allocator);
    z.SetVisBasic(0);
    return zone;
}
}

namespace NRadEngine {
void CPhysicsNode::DestroyPhysicsZone()
{
    CPhZone *z = zone.ResolveZone();
    if (CGlobal<CPhSystem>::Valid()) {
        CGlobal<CPhSystem>(0)->DeleteZone(z->Id());
    }
    zone.Reset();
}
}

namespace NRadEngine {
float CPhysicsNode::initialzonegridsize = 12.0f;
}
