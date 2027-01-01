#include "engine/libs/gs/cgresourcetracker.h"
#include "engine/libs/physics/cphshapeconstraints.h"
#include "engine/libs/essentials/csymbol64.h"
namespace NRadEngine {
const CSymbol64 CPhShapeConstraints::type_ = RAD_SYM("physics|cphshapeconstraints");
}

#include <stddef.h>
#include "numerics/c3vector.h"
#include "essentials/cmemory.h"
#include "physics/cphshapeconstraints.h"
#include "physics/cphid.h"
#include "physics/cphgeo.h"
#include "physics/data/spxdata.h"
#include "engine/libs/physics/cphbody.h"
#include "physics/cphdistanceconstraints.h"
namespace NRadEngine { class CPhShapeConstraints; }
namespace NRadEngine { struct SPhParticleA; }
namespace NRadEngine {
struct SPhShapeProjectTask {
public:
    const ::NRadEngine::CPhShapeConstraints * shap;
    unsigned __int64 from;
    unsigned __int64 count;
    float scale;
    float kk;
    float pkk;
    float pad;
    ::NRadEngine::SPhParticleA * accum;
    void Main();
};
}
static_assert(sizeof(::NRadEngine::SPhShapeProjectTask) == 48, "sizeof NRadEngine::SPhShapeProjectTask");
static_assert(offsetof(::NRadEngine::SPhShapeProjectTask, shap) == 0, "offsetof NRadEngine::SPhShapeProjectTask::shap");
static_assert(offsetof(::NRadEngine::SPhShapeProjectTask, from) == 8, "offsetof NRadEngine::SPhShapeProjectTask::from");
static_assert(offsetof(::NRadEngine::SPhShapeProjectTask, count) == 16, "offsetof NRadEngine::SPhShapeProjectTask::count");
static_assert(offsetof(::NRadEngine::SPhShapeProjectTask, scale) == 24, "offsetof NRadEngine::SPhShapeProjectTask::scale");
static_assert(offsetof(::NRadEngine::SPhShapeProjectTask, kk) == 28, "offsetof NRadEngine::SPhShapeProjectTask::kk");
static_assert(offsetof(::NRadEngine::SPhShapeProjectTask, pkk) == 32, "offsetof NRadEngine::SPhShapeProjectTask::pkk");
static_assert(offsetof(::NRadEngine::SPhShapeProjectTask, pad) == 36, "offsetof NRadEngine::SPhShapeProjectTask::pad");
static_assert(offsetof(::NRadEngine::SPhShapeProjectTask, accum) == 40, "offsetof NRadEngine::SPhShapeProjectTask::accum");
#include "engine/libs/numerics/cquaternion.h"
#include "engine/libs/numerics/c34matrix.h"
#include "engine/libs/containers/cstackallocator.h"
#include "engine/libs/multicore/ctaskkernel.h"
#include "engine/libs/essentials/types.h"
#include "engine/libs/numerics/cgeomath_impl.h"

namespace NRadEngine {
void CPhShapeConstraints::SetupFullBody(const CPhTarget &body) {
    Setup(body);
    constraints.Grow();
    clusters.Grow();
    constraints[constraints.Last()].idx = offsets.Used();
    const SPhGeoFull &geof = *b->Geo().full;
    SPxClusterData &clust = clusters[clusters.Last()];
    clust.Reset();
    clust.offsets.index = doffsets.Used();
    clust.offsets.count = geof.particles.used;
    unsigned __int64 used = geof.poffsetp.used;
    doffsets.Reset(used, 0);
    offsets.Reset(used, 0);
    if (used)
        CMemory::Copy(&doffsets[0], geof.poffsetp.mem.ptr, used * sizeof(C3Vector));
    Revert();
}
}

namespace NRadEngine {
void CPhShapeConstraints::SetupParticles(const CPhTarget &body)
{
    Setup(body);
    const SPhGeoFull &geof = b->Geo().Full();
    const unsigned __int64 count = geof.particles.Used();
    clusters.Reserve(count);
    constraints.Reserve(count);
    for (unsigned int i = 0; i < count; ++i) {
        const SPhRange &adj = geof.adjpar[i];
        constraints.Grow();
        clusters.Grow();
        constraints[constraints.Last()].idx = (unsigned int)doffsets.Used();
        SPxClusterData &cluster = clusters.GetLast();
        cluster.Reset();
        cluster.offsets.index = cluster.indices.index = (unsigned int)dindices.Used();
        cluster.offsets.count = cluster.indices.count = adj.count + 1;
        dindices.Grow((unsigned short)i);
        for (unsigned __int64 k = 0; k < adj.count; ++k) {
            const unsigned short x = (unsigned short)geof.adjacency[adj.first + k];
            dindices.Grow(x);
        }
        const CGeoMath::SVectors gp(&geof.particles[0].p.x, sizeof(CPhParticle), geof.particles.Used());
        const C3Vector com = CGeoMath::CenterOfMassParticle(gp, GeoCluster(i));
        doffsets.Grow(geof.particles[i].p - com);
        for (unsigned __int64 k = 0; k < adj.count; ++k) {
            const unsigned int x = geof.adjacency[adj.first + k];
            doffsets.Grow(geof.particles[x].p - com);
        }
    }
    offsets.Reset(doffsets.Used(), 0);
    Revert();
}
}

namespace NRadEngine {
void CPhShapeConstraints::SetupFEM(unsigned int plus, const CPhTarget &body)
{
    Setup(body);
    const SPhGeoFull &geof = b->Geo().Full();
    const unsigned __int64 count = geof.tetras.Used();
    clusters.Reserve(count);
    constraints.Reserve(count);
    unsigned __int64 offsused = count * 4;
    if (plus) {
        for (unsigned __int64 i = 0; i < count; ++i)
            offsused += (geof.tetras[i].p4 != SInvalidIndex()) + (geof.tetras[i].p5 != SInvalidIndex()) + (geof.tetras[i].p6 != SInvalidIndex()) +
                        (geof.tetras[i].p7 != SInvalidIndex());
    }
    dindices.Reserve(offsused);
    doffsets.Reserve(offsused);
    for (unsigned int i = 0; i < count; ++i) {
        const CPhTetra &tet = geof.tetras[i];
        constraints.Grow();
        clusters.Grow();
        constraints[constraints.Last()].idx = (unsigned int)doffsets.Used();
        SPxClusterData &cluster = clusters[clusters.Last()];
        cluster.Reset();
        cluster.indices.index = (unsigned int)dindices.Used();
        cluster.indices.count = 4;
        if (plus)
            cluster.indices.count += (geof.tetras[i].p7 != SInvalidIndex()) + (geof.tetras[i].p6 != SInvalidIndex()) + (geof.tetras[i].p5 != SInvalidIndex()) +
                                     (geof.tetras[i].p4 != SInvalidIndex());
        cluster.offsets.index = (unsigned int)doffsets.Used();
        cluster.offsets.count = cluster.indices.count;
        dindices.Grow((unsigned short)tet.p0);
        dindices.Grow((unsigned short)tet.p1);
        dindices.Grow((unsigned short)tet.p2);
        dindices.Grow((unsigned short)tet.p3);
        if (plus) {
            if (tet.p4 != SInvalidIndex())
                dindices.Grow((unsigned short)tet.p4);
            if (tet.p5 != SInvalidIndex())
                dindices.Grow((unsigned short)tet.p5);
            if (tet.p6 != SInvalidIndex())
                dindices.Grow((unsigned short)tet.p6);
            if (tet.p7 != SInvalidIndex())
                dindices.Grow((unsigned short)tet.p7);
        }
        const CGeoMath::SVectors gp(&geof.particles[0].p.x, sizeof(CPhParticle), geof.particles.Used());
        const C3Vector com = CGeoMath::CenterOfMassParticle(gp, GeoCluster(i));
        doffsets.Grow(geof.particles[tet.p0].p - com);
        doffsets.Grow(geof.particles[tet.p1].p - com);
        doffsets.Grow(geof.particles[tet.p2].p - com);
        doffsets.Grow(geof.particles[tet.p3].p - com);
        if (plus) {
            if (tet.p4 != SInvalidIndex())
                doffsets.Grow(geof.particles[tet.p4].p - com);
            if (tet.p5 != SInvalidIndex())
                doffsets.Grow(geof.particles[tet.p5].p - com);
            if (tet.p6 != SInvalidIndex())
                doffsets.Grow(geof.particles[tet.p6].p - com);
            if (tet.p7 != SInvalidIndex())
                doffsets.Grow(geof.particles[tet.p7].p - com);
        }
    }
    offsets.Reset(doffsets.Used(), 0);
    Revert();
}
}

namespace NRadEngine {
void CPhShapeConstraints::SetupClusters(const CPhTarget &body)
{
    Setup(body);
    const SPhGeoFull &geof = b->Geo().Full();
    unsigned __int64 count = 0;
    unsigned __int64 offsused = 0;
    for (unsigned __int64 i = 0, used = geof.clusters.Used(); i < used; ++i) {
        if (geof.clusters[i].flags.True(2)) {
            offsused += geof.clusters[i].count;
            ++count;
        }
    }
    clusters.Reserve(count);
    constraints.Reserve(count);
    dindices.Reserve(offsused);
    dweights.Reserve(offsused);
    doffsets.Reserve(offsused);
    for (unsigned __int64 i = 0, used = geof.clusters.Used(); i < used; ++i) {
        if (geof.clusters[i].flags.True(2)) {
            const CPhGeoCluster &geoc = geof.clusters[i];
            constraints.Grow();
            clusters.Grow();
            constraints[constraints.Last()].idx = (unsigned int)doffsets.Used();
            SPxClusterData &cluster = clusters[clusters.Last()];
            cluster.Reset();
            cluster.indices.index = (unsigned int)dindices.Used();
            cluster.weights.index = (unsigned int)dweights.Used();
            cluster.offsets.index = (unsigned int)doffsets.Used();
            cluster.indices.count = cluster.weights.count = cluster.offsets.count = geoc.count;
            for (unsigned __int64 k = 0, index = geoc.first; k < geoc.count; ++k, ++index) {
                dindices.Grow(geof.pindices[index]);
                dweights.Grow(geof.pweights[index]);
            }
            const CGeoMath::SVectors gp(&geof.particles[0].p.x, sizeof(CPhParticle), geof.particles.Used());
            const C3Vector com = CGeoMath::CenterOfMassParticle(gp, GeoCluster(clusters.Last()));
            for (unsigned __int64 k = 0, index = cluster.indices.index; k < geoc.count; ++k, ++index)
                doffsets.Grow(geof.particles[dindices[index]].p - com);
        }
    }
    offsets.Reset(doffsets.Used(), 0);
    Revert();
}
}

namespace NRadEngine {
void CPhShapeConstraints::Revert()
{
    RAD_ASSERT(Alive());
    for (unsigned __int64 i = 0, used = constraints.Used(); i < used; ++i)
    {
        SConstraint & c = constraints[i];
        c.eigen.Reset();
        const SPxClusterData & cluster = Cluster(i);
        if (cluster.offsets.count)
            CMemory::Copy(&offsets[c.idx], &doffsets[cluster.offsets.index], cluster.offsets.count * sizeof(C3Vector));
    }
}
}

namespace NRadEngine {
void CPhShapeConstraints::Freeze()
{
    RAD_ASSERT(Alive());
    UpdateTransientData();
    RAD_ASSERT(b != 0);
    for (unsigned __int64 i = 0, used = constraints.Used(); i < used; ++i) {
        const SConstraint &c = constraints[i];
        const SPxClusterData &cluster = Cluster(i);
        const C3Vector com = CGeoMath::CenterOfMassParticle(b->FrozenOffRange(), GeoCluster(i));
        for (unsigned __int64 j = 0; j < cluster.offsets.count; ++j) {
            const unsigned __int64 idx = cluster.indices.count ? dindices[cluster.indices.index + j] : j;
            offsets[c.idx + j] = b->FrozenOffset(idx) - com;
        }
    }
}
}

namespace NRadEngine {
void SPhShapeProjectTask::Main() { shap->ProjectRange(this); }
}

namespace NRadEngine {
void CPhShapeConstraints::ProjectRange(SPhShapeProjectTask *task) const
{
    RAD_ASSERT(task->from < constraints.Used());
    RAD_ASSERT(task->count > 0);
    const unsigned __int64 coreid = CThreadData<CTaskKernel, 0>()->CoreID();
    const unsigned __int64 pcount = b->NumParticles();
    const unsigned int nooverride = !b->UseShapeOverride();
    for (unsigned __int64 i = task->from, to = task->from + task->count; i < to; ++i) {
        SConstraint &c = constraints[i];
        const SPxClusterData &cluster = Cluster(i);
        const CGeoMath::SCluster &clust = GeoCluster(i);
        const CGeoMath::SVectors offs(&offsets[c.idx].x, sizeof(C3Vector), cluster.offsets.count);
        const C3Vector com = CGeoMath::CenterOfMassParticle(b->PRange(), clust);
        CQuaternion ori(false);
        if (task->pkk == 1.0f) {
            ori = b->Polarization();
        } else {
            C34Matrix mat(0.0f);
            unsigned __int64 begin = 0;
            CGeoMath::PrepareOrientation(mat, com, b->PRange(), offs, clust);
            ori = CGeoMath::FinalizeOrientation(mat, c.eigen);
        }
        if (0.0f < task->pkk && 1.0f > task->pkk) {
            if (C4Vector::Dot(ori, b->Polarization()) < 0.0f)
                ori = CQuaternion(-ori);
            ori = CQuaternion(C4Vector::Lerp(task->pkk, ori, b->Polarization()));
            const float mag = ori.Mag();
            if (mag > FLT_EPSILON)
                ori.C4Vector::operator*=(1.0f / mag);
            else
                ori = b->Polarization();
        }
        C33Matrix r(false);
        ToRotation_(ori, r);
        C3Vector linerr(0.0f);
        CThreadData<CStackAllocator, 0> alloc;
        CSimpleTable<C3Vector> off;
        off.AllocTemp(*alloc, cluster.offsets.count);
        off.SetUsed(cluster.offsets.count);
        const CPhBodyParticles parts(*b);
        for (unsigned __int64 j = 0; j < cluster.offsets.count; ++j) {
            const unsigned __int64 idx = cluster.indices.count ? dindices[cluster.indices.index + j] : j;
            const C3Vector &p = parts.Particle(idx).p;
            const float wgt = cluster.weights.count ? dweights[cluster.weights.index + j] : 1.0f;
            const C3Vector cur = p - com;
            const C3Vector goal = offsets[c.idx + j] * task->scale * r;
            off[j] = goal - cur;
            if (nooverride) {
                off[j] *= task->kk * wgt;
            }
            linerr += off[j];
        }
        linerr *= 1.0f / cluster.offsets.count;
        for (unsigned __int64 j = 0; j < cluster.offsets.count; ++j) {
            const unsigned __int64 idx = cluster.indices.count ? dindices[cluster.indices.index + j] : j;
            SPhParticleA::Accumulate(task->accum, idx, pcount, coreid, off[j] - linerr, 1.0f);
        }
        off.FreeTemp(*alloc);
    }
}
}

namespace NRadEngine {

void CPhShapeConstraints::Project(float inviter, SPhParticleA *accum, float kmul) const
{
    RAD_ASSERT(Active());
    RAD_ASSERT(ItemZone().IsLocked());
    const unsigned __int64 used = constraints.Used();
    if (used == 0)
        return;
    UpdateTransientData();
    const float scale = b->GoalScale();
    float kk = b->UseShapeOverride() ? 1.0f : CGeoMath::LinearizeStrength(k * kmul, inviter);
    float pkk = b->UseShapeOverride() ? 0.0f : CGeoMath::LinearizeStrength(b->PolarizationK(), inviter);
    kk *= b->ctstrength;
    pkk *= b->ctstrength;
    SPhShapeProjectTask task = {this, 0, 8, scale, kk, pkk, 0.0f, accum};
    const unsigned __int64 tasks = used / 8;
    const unsigned __int64 leftover = used - tasks * 8;
    for (unsigned __int64 i = 0; i < tasks; ++i) {
        task.from = i * 8;
        PhRunTask(task, &b->group_, "ph|shape_const|project", (ETaskPriority)1);
    }
    if (leftover) {
        task.from = tasks * 8;
        task.count = leftover;
        task.Main();
    }
}
}
