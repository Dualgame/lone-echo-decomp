#include "engine/libs/gs/cgresourcetracker.h"
#include "engine/libs/physics/cphdistanceconstraints.h"
#include "engine/libs/essentials/csymbol64.h"
namespace NRadEngine {
const CSymbol64 CPhDistanceConstraints::type_ = RAD_SYM("physics|cphdistanceconstraints");
}

#include <stddef.h>
namespace NRadEngine { class CPhDistanceConstraints; }
namespace NRadEngine { struct SPhParticleA; }
namespace NRadEngine {
struct SPhDistanceProjectTask {
public:
    const ::NRadEngine::CPhDistanceConstraints * dist;
    unsigned __int64 from;
    unsigned __int64 count;
    float scale;
    float kk;
    ::NRadEngine::SPhParticleA * accum;
    void Main();
};
}
static_assert(sizeof(::NRadEngine::SPhDistanceProjectTask) == 40, "sizeof NRadEngine::SPhDistanceProjectTask");
static_assert(offsetof(::NRadEngine::SPhDistanceProjectTask, dist) == 0, "offsetof NRadEngine::SPhDistanceProjectTask::dist");
static_assert(offsetof(::NRadEngine::SPhDistanceProjectTask, from) == 8, "offsetof NRadEngine::SPhDistanceProjectTask::from");
static_assert(offsetof(::NRadEngine::SPhDistanceProjectTask, count) == 16, "offsetof NRadEngine::SPhDistanceProjectTask::count");
static_assert(offsetof(::NRadEngine::SPhDistanceProjectTask, scale) == 24, "offsetof NRadEngine::SPhDistanceProjectTask::scale");
static_assert(offsetof(::NRadEngine::SPhDistanceProjectTask, kk) == 28, "offsetof NRadEngine::SPhDistanceProjectTask::kk");
static_assert(offsetof(::NRadEngine::SPhDistanceProjectTask, accum) == 32, "offsetof NRadEngine::SPhDistanceProjectTask::accum");
#include "physics/cphdistanceconstraints.h"
#include "physics/cphbody.h"
#include "physics/cphgeo.h"
#include "containers/cstackallocator.h"
#include "multicore/ctaskkernel.h"
#include "numerics/cgeomath.h"
#include "numerics/cgeomath_impl.h"
#include "threading/cthreaddata.h"
#include <float.h>

namespace NRadEngine {
void CPhDistanceConstraints::SetupCons(unsigned __int64 i, unsigned int p0, unsigned int p1)
{
    const SPhGeoFull &geof = b->Geo().Full();
    SPxCtDistanceData &d = data[i];
    d.p0 = p0;
    d.p1 = p1;
    d.dist = (geof.particles[p1].p - geof.particles[p0].p).Mag();
}
}

namespace NRadEngine {
void CPhDistanceConstraints::SetupEdges(const CPhTarget &body, SPhBodyData::EDistMode mode_)
{
    Setup(body);
    const SPhGeoFull &geof = b->Geo().Full();
    mode = mode_;
    stretch = b->data.stretchpct;
    compress = b->data.compresspct;
    unsigned __int64 count = geof.edges.Used();
    data.Reset(count, 0);
    constraints.Reset(count, 0);
    for (unsigned __int64 i = 0; i < count; ++i) {
        const CPhEdge &edge = geof.edges[i];
        SetupCons(i, edge.p0, edge.p1);
    }
    Revert();
}
}

namespace NRadEngine {
void CPhDistanceConstraints::SetupOpposites(const CPhTarget &body, SPhBodyData::EDistMode mode_)
{
    Setup(body);
    const SPhGeoFull &geof = b->Geo().Full();
    mode = mode_;
    stretch = 0.0f;
    compress = 0.0f;
    unsigned __int64 ec = 0;
    for (unsigned __int64 i = 0; i < geof.bedgesn; ++i)
        ec += geof.edges[i].t1 != 0xffffffff ? 1 : 0;
    unsigned __int64 count = ec + (geof.triangles.Used() - geof.btrisn);
    data.Reset(count, 0);
    constraints.Reset(count, 0);
    unsigned __int64 cur = 0;
    for (unsigned __int64 i = 0; i < geof.bedgesn; ++i) {
        const CPhEdge &edge = geof.edges[i];
        if (edge.t1 != 0xffffffff)
            SetupCons(cur++, edge.p2, edge.p3);
    }
    for (unsigned __int64 i = geof.btrisn; i < geof.triangles.Used(); ++i) {
        const CPhTriangle &tri = geof.triangles[i];
        SetupCons(cur++, tri.p3, tri.p4);
    }
    Revert();
}
}

namespace NRadEngine {
void CPhDistanceConstraints::Revert() { const auto count=constraints.iused; for(unsigned __int64 i=0;i<count;++i) static_cast<SConstraint*>(constraints.mem)[i].dist=data[i].dist; }
}

namespace NRadEngine {
void CPhDistanceConstraints::Freeze()
{
    RAD_ASSERT(Alive());
    UpdateTransientData();
    for (unsigned __int64 i = 0, used = constraints.Used(); i < used; ++i) {
        const SPxCtDistanceData &def = Definition(i);
        const C3Vector &p0 = b->FrozenOffset(def.p0);
        const C3Vector &p1 = b->FrozenOffset(def.p1);
        float curdist = (p1 - p0).Mag();
        SConstraint &cons = constraints[i];
        float dif = curdist - cons.dist;
        float maxd = cons.dist * stretch;
        float mind = cons.dist * compress;
        if (mode != SPhBodyData::eDistModePushOnly && dif > maxd)
            cons.dist = curdist / (1.0f + stretch);
        if (mode != SPhBodyData::eDistModePullOnly && dif < -mind && compress + FLT_EPSILON < 1.0f)
            cons.dist = curdist / (1.0f - compress);
    }
}
}

namespace NRadEngine {
inline void SPhDistanceProjectTask::Main() { dist->ProjectRange(this); }
}

namespace NRadEngine {
void CPhDistanceConstraints::ProjectRange(SPhDistanceProjectTask *task) const
{
    RAD_ASSERT(task->from < constraints.Used());
    RAD_ASSERT(task->count > 0);
    CPhBodyReadParticles parts(*b);
    const float kk_ = 0.5f * task->kk;
    unsigned __int64 coreid = CThreadData<CTaskKernel, 0>()->CoreID();
    unsigned __int64 pcount = b->NumParticles();
    switch (mode) {
    case SPhBodyData::eDistModeDefault:
        if (stretch == 0.0f && compress == 0.0f) {
            for (unsigned __int64 i = task->from, to = task->from + task->count; i < to; ++i) {
                const SConstraint &cons = constraints[i];
                const SPxCtDistanceData &def = Definition(i);
                const CPhParticle &p0 = parts.Particle(def.p0);
                const CPhParticle &p1 = parts.Particle(def.p1);
                C3Vector delta = p1.p - p0.p;
                float dmag = delta.Mag();
                if (dmag < FLT_EPSILON) {
                    dmag = FLT_EPSILON;
                    delta.Set(0.0f, dmag, 0.0f);
                }
                float invmag = kk_ / dmag;
                float consdist = cons.dist * task->scale;
                float dif = dmag - consdist;
                C3Vector offset = delta * dif * invmag;
                SPhParticleA::Accumulate(task->accum, def.p0, pcount, coreid, offset, 1.0f);
                SPhParticleA::Accumulate(task->accum, def.p1, pcount, coreid, -offset, 1.0f);
            }
        } else {
            for (unsigned __int64 i = task->from, to = task->from + task->count; i < to; ++i) {
                const SConstraint &cons = constraints[i];
                const SPxCtDistanceData &def = Definition(i);
                const CPhParticle &p0 = parts.Particle(def.p0);
                const CPhParticle &p1 = parts.Particle(def.p1);
                C3Vector delta = p1.p - p0.p;
                float dmag = delta.Mag();
                if (dmag < FLT_EPSILON) {
                    dmag = FLT_EPSILON;
                    delta.Set(0.0f, dmag, 0.0f);
                }
                float invmag = kk_ / dmag;
                float consdist = cons.dist * task->scale;
                float maxd = consdist * stretch;
                float mind = consdist * compress;
                float dif = dmag - consdist;
                if (dif > maxd && mode != SPhBodyData::eDistModePushOnly)
                    dif -= maxd;
                else if (dif < -mind && mode != SPhBodyData::eDistModePullOnly)
                    dif += mind;
                else
                    dif = 0.0f;
                C3Vector offset = delta * dif * invmag;
                SPhParticleA::Accumulate(task->accum, def.p0, pcount, coreid, offset, 1.0f);
                SPhParticleA::Accumulate(task->accum, def.p1, pcount, coreid, -offset, 1.0f);
            }
        }
        break;
    case SPhBodyData::eDistModePullOnly:
        for (unsigned __int64 i = task->from, to = task->from + task->count; i < to; ++i) {
            const SConstraint &cons = constraints[i];
            const SPxCtDistanceData &def = Definition(i);
            const CPhParticle &p0 = parts.Particle(def.p0);
            const CPhParticle &p1 = parts.Particle(def.p1);
            C3Vector delta = p1.p - p0.p;
            float dmag = delta.Mag();
            if (dmag < FLT_EPSILON) {
                dmag = FLT_EPSILON;
                delta.Set(0.0f, dmag, 0.0f);
            }
            float invmag = kk_ / dmag;
            float consdist = cons.dist * task->scale;
            float maxd = consdist * stretch;
            float dif = dmag - consdist;
            if (dif > maxd) {
                dif -= maxd;
                C3Vector offset = delta * dif * invmag;
                SPhParticleA::Accumulate(task->accum, def.p0, pcount, coreid, offset, 1.0f);
                SPhParticleA::Accumulate(task->accum, def.p1, pcount, coreid, -offset, 1.0f);
            } else {
                SPhParticleA::Accumulate(task->accum, def.p0, pcount, coreid, C3Vector(0.0f), 1.0f);
                SPhParticleA::Accumulate(task->accum, def.p1, pcount, coreid, C3Vector(0.0f), 1.0f);
            }
        }
        break;
    case SPhBodyData::eDistModePushOnly:
        for (unsigned __int64 i = task->from, to = task->from + task->count; i < to; ++i) {
            const SConstraint &cons = constraints[i];
            const SPxCtDistanceData &def = Definition(i);
            const CPhParticle &p0 = parts.Particle(def.p0);
            const CPhParticle &p1 = parts.Particle(def.p1);
            C3Vector delta = p1.p - p0.p;
            float dmag = delta.Mag();
            if (dmag < FLT_EPSILON) {
                dmag = FLT_EPSILON;
                delta.Set(0.0f, dmag, 0.0f);
            }
            float invmag = kk_ / dmag;
            float consdist = cons.dist * task->scale;
            float mind = consdist * compress;
            float dif = dmag - consdist;
            if (dif < -mind) {
                dif += mind;
                C3Vector offset = delta * dif * invmag;
                SPhParticleA::Accumulate(task->accum, def.p0, pcount, coreid, offset, 1.0f);
                SPhParticleA::Accumulate(task->accum, def.p1, pcount, coreid, -offset, 1.0f);
            } else {
                SPhParticleA::Accumulate(task->accum, def.p0, pcount, coreid, C3Vector(0.0f), 1.0f);
                SPhParticleA::Accumulate(task->accum, def.p1, pcount, coreid, C3Vector(0.0f), 1.0f);
            }
        }
        break;
    }
}
}

namespace NRadEngine {
void CPhDistanceConstraints::Project(float relax, SPhParticleA *accum, float scale) const {
    unsigned __int64 used = constraints.Used();
    if (used == 0)
        return;
    UpdateTransientData();
    float goalscale = b->GoalScale();
    float kk = CGeoMath::LinearizeStrength(k * scale, relax) * b->ctstrength;
    SPhDistanceProjectTask task = {this, 0, 0x100, goalscale, kk, accum};
    unsigned __int64 ntasks = used / 0x100;
    unsigned __int64 rem = used - ntasks * 0x100;
    for (unsigned __int64 i = 0; i < ntasks; ++i) {
        task.from = i * 0x100;
        PhRunTask(task, &b->group_, "ph|dist_const|project", eTaskPriorityNormal);
    }
    if (rem) {
        task.from = ntasks * 0x100;
        task.count = rem;
        PhRunTask(task, &b->group_, "ph|dist_const|project", eTaskPriorityNormal);
    }
}
}
