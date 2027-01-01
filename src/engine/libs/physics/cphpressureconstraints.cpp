#include "engine/libs/gs/cgresourcetracker.h"
#include "engine/libs/physics/cphpressureconstraints.h"
#include "engine/libs/essentials/csymbol64.h"
namespace NRadEngine {
const CSymbol64 CPhPressureConstraints::type_ = RAD_SYM("physics|cphpressureconstraints");
}

#include <stddef.h>
namespace NRadEngine { class CPhPressureConstraints; }
namespace NRadEngine { struct SPhParticleA; }
namespace NRadEngine {
struct SPhPressureProjectTask {
public:
    const ::NRadEngine::CPhPressureConstraints * pres;
    unsigned __int64 from;
    unsigned __int64 count;
    float scale;
    float scale3;
    float kk;
    float pad;
    ::NRadEngine::SPhParticleA * accum;
    void Main();
};
}
static_assert(sizeof(::NRadEngine::SPhPressureProjectTask) == 48, "sizeof NRadEngine::SPhPressureProjectTask");
static_assert(offsetof(::NRadEngine::SPhPressureProjectTask, pres) == 0, "offsetof NRadEngine::SPhPressureProjectTask::pres");
static_assert(offsetof(::NRadEngine::SPhPressureProjectTask, from) == 8, "offsetof NRadEngine::SPhPressureProjectTask::from");
static_assert(offsetof(::NRadEngine::SPhPressureProjectTask, count) == 16, "offsetof NRadEngine::SPhPressureProjectTask::count");
static_assert(offsetof(::NRadEngine::SPhPressureProjectTask, scale) == 24, "offsetof NRadEngine::SPhPressureProjectTask::scale");
static_assert(offsetof(::NRadEngine::SPhPressureProjectTask, scale3) == 28, "offsetof NRadEngine::SPhPressureProjectTask::scale3");
static_assert(offsetof(::NRadEngine::SPhPressureProjectTask, kk) == 32, "offsetof NRadEngine::SPhPressureProjectTask::kk");
static_assert(offsetof(::NRadEngine::SPhPressureProjectTask, pad) == 36, "offsetof NRadEngine::SPhPressureProjectTask::pad");
static_assert(offsetof(::NRadEngine::SPhPressureProjectTask, accum) == 40, "offsetof NRadEngine::SPhPressureProjectTask::accum");
#include "physics/cphpressureconstraints.h"
#include "physics/cphbody.h"
#include "physics/cphgeo.h"
#include "containers/cstackallocator.h"
#include "multicore/ctaskkernel.h"
#include "numerics/cgeomath.h"
#include "numerics/cgeomath_impl.h"
#include "threading/cthreaddata.h"
#include <float.h>

namespace NRadEngine {
void CPhPressureConstraints::GeneratePressureVolume(SPxCtPressureData &def)
{
    CThreadData<CStackAllocator, 0> alloc;
    unsigned __int64 size = def.particles.count * sizeof(unsigned short);
    unsigned short *pcount = (unsigned short *)alloc->DirectAlloc(size, 0);
    CMemory::Fill(pcount, 0, size);
    def.origin = 0xffff;
    unsigned short sharecount = 0;
    for (unsigned short i = 0; i < def.triangles.count * 3; ++i) {
        unsigned short idx = indices[def.triangles.index + i];
        unsigned short count = ++pcount[idx];
        if (count > sharecount) {
            sharecount = count;
            def.origin = indices[idx];
        }
    }
    RAD_ASSERT(def.origin != 0xffff);
    alloc->DirectFree((const char *)pcount, 0);
    def.triangles.bcount = def.triangles.count - sharecount;
    unsigned short front = 0;
    unsigned short back = def.triangles.count - 1;
    while (front != back && back >= def.triangles.bcount) {
        unsigned short *a = &indices[def.triangles.index + front * 3];
        if (a[0] == def.origin || a[1] == def.origin || a[2] == def.origin) {
            unsigned short *x = &indices[def.triangles.index + back * 3];
            for (unsigned __int64 i = 0; i < 3; ++i) {
                unsigned short temp = a[i];
                a[i] = x[i];
                x[i] = temp;
            }
            --back;
        } else {
            ++front;
        }
    }
}
}

namespace NRadEngine {
void CPhPressureConstraints::SetupFullBody(const CPhTarget &body)
{
    Setup(body);
    const SPhGeoFull &geof = b->Geo().Full();
    data.Grow();
    constraints.Grow();
    SPxCtPressureData &def = data[data.Last()];
    def.Reset();
    def.particles.count = geof.bpartsn;
    def.triangles.index = (unsigned int)indices.Used();
    def.triangles.count = (unsigned short)geof.btrisn;
    indices.Reserve(def.triangles.count * 3);
    indices.GrowAll();
    for (unsigned __int64 i = 0; i < def.triangles.count; ++i) {
        const CPhTriangle &tri = geof.triangles[i];
        indices[def.triangles.index + i * 3] = (unsigned short)tri.p0;
        indices[def.triangles.index + i * 3 + 1] = (unsigned short)tri.p1;
        indices[def.triangles.index + i * 3 + 2] = (unsigned short)tri.p2;
    }
    GeneratePressureVolume(def);
    CGeoMath::STriangles<unsigned short> voltris(&indices[def.triangles.index], 3 * sizeof(unsigned short), def.triangles.bcount);
    CGeoMath::SVectors gp(&geof.particles[0].p.x, sizeof(CPhParticle), geof.bpartsn);
    def.volume = CGeoMath::Volume(gp, voltris, def.origin);
    Revert();
}
}

namespace NRadEngine {
void CPhPressureConstraints::Revert()
{
    RAD_ASSERT(Alive());
    for (unsigned __int64 i = 0, used = constraints.Used(); i < used; ++i) {
        const SPxCtPressureData &def = Definition(i);
        constraints[i].volume = def.volume;
    }
}
}

namespace NRadEngine {
void CPhPressureConstraints::Freeze()
{
    RAD_ASSERT(Alive());
    UpdateTransientData();
    RAD_ASSERT(b != 0);
    for (unsigned __int64 i = 0, used = constraints.Used(); i < used; ++i) {
        SConstraint &cons = constraints[i];
        const SPxCtPressureData &def = Definition(i);
        CGeoMath::STriangles<unsigned short> voltris(&indices[def.triangles.index], 3 * sizeof(unsigned short), def.triangles.bcount);
        cons.volume = CGeoMath::Volume(b->FrozenOffRange(), voltris, def.origin);
    }
}
}

namespace NRadEngine {
inline void SPhPressureProjectTask::Main() { pres->ProjectRange(this); }
}

namespace NRadEngine {
void CPhPressureConstraints::ProjectRange(SPhPressureProjectTask *task) const
{
    RAD_ASSERT(task->from < constraints.Used());
    RAD_ASSERT(task->count > 0);
    unsigned __int64 coreid = CThreadData<CTaskKernel, 0>()->CoreID();
    CStackAllocator *alloc = CThreadData<CStackAllocator, 0>::Instance();
    for (unsigned __int64 i = task->from, to = task->from + task->count; i < to; ++i) {
        const SConstraint &cons = constraints[i];
        const SPxCtPressureData &def = Definition(i);
        const CGeoMath::SVectors &parts = b->PRange();
        CGeoMath::STriangles<unsigned short> voltris(&indices[def.triangles.index], 3 * sizeof(unsigned short), def.triangles.bcount);
        CGeoMath::STriangles<unsigned short> alltris(&indices[def.triangles.index], 3 * sizeof(unsigned short), def.triangles.count);
        float tgtvol = cons.volume * task->scale3 * pressure * b->VolumeMul();
        float curvol = CGeoMath::Volume(parts, voltris, def.origin);
        float force = tgtvol - curvol;
        const unsigned __int64 count = parts.count;
        C3Vector *grad = (C3Vector *)alloc->DirectAlloc(count * sizeof(C3Vector), 0);
        CMemory::Fill(grad, 0, count * sizeof(C3Vector));
        unsigned short i0, i1, i2;
        C3Vector t0(false), t1(false), t2(false);
        for (unsigned __int64 j = 0; j < alltris.count; ++j) {
            alltris.Indices(i0, i1, i2, j);
            alltris.Get(t0, t1, t2, parts, j);
            grad[i0] += C3Vector::Cross(t1, t2);
            grad[i1] += C3Vector::Cross(t2, t0);
            grad[i2] += C3Vector::Cross(t0, t1);
        }
        float sumsq = 0.0f;
        for (unsigned __int64 j = 0; j < count; ++j) {
            grad[j] *= convergence;
            sumsq += grad[j].SquaredMag();
        }
        if (sumsq > FLT_EPSILON) {
            force /= sumsq;
            for (unsigned __int64 j = 0; j < count; ++j) {
                if (grad[j] != C3Vector(0.0f)) {
                    C3Vector offset = grad[j] * force * task->kk;
                    SPhParticleA::Accumulate(task->accum, j, count, coreid, offset, 1.0f);
                }
            }
        }
        alloc->DirectFree((const char *)grad, 0);
    }
}
}

namespace NRadEngine {
void CPhPressureConstraints::Project(float relax, SPhParticleA *accum, float scale) const {
    unsigned __int64 used = constraints.Used();
    if (used == 0)
        return;
    UpdateTransientData();
    float goalscale = b->GoalScale();
    float goalscale3 = goalscale * goalscale * goalscale;
    float kk = CGeoMath::LinearizeStrength(k * scale, relax) * b->ctstrength;
    SPhPressureProjectTask task = {this, 0, 8, goalscale, goalscale3, kk, 0.0f, accum};
    unsigned __int64 ntasks = used / 8;
    unsigned __int64 rem = used - ntasks * 8;
    for (unsigned __int64 i = 0; i < ntasks; ++i) {
        task.from = i * 8;
        PhRunTask(task, &b->group_, "ph|press_const|project", eTaskPriorityNormal);
    }
    if (rem) {
        task.from = ntasks * 8;
        task.count = rem;
        PhRunTask(task, &b->group_, "ph|press_const|project", eTaskPriorityNormal);
    }
}
}
