#include "engine/libs/gs/cgresourcetracker.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgcomputelighting.h"
#include "engine/libs/simulation/particles/cparticlesystem.h"
#include "simulation/particles/cparticlesystem.h"
#include "essentials/cmemory.h"
#include "simulation/particles/cparticle.h"
#include "simulation/particles/cparticlestate.h"
#include "engine/libs/simulation/particles/cparticlesystemcyclepool.h"
#include "engine/libs/simulation/particles/cparticle.h"
#include "engine/libs/simulation/particles/cparticlestate.h"
#include "engine/libs/essentials/cmemory.h"
#include "numerics/crandom.h"
#include "threading/cthreaddata.h"
#include "simulation/particles/cparticlesystemdata.h"
#include "simulation/particles/cparticlesystemresource.h"
#include "engine/libs/gs/cgparticlesysteminstance.h"
#include "engine/libs/simulation/particles/cparticlesystemresource.h"
#include "engine/libs/simulation/particles/cparticlesystemdata.h"
#include "numerics/c3vector.h"
#include "numerics/cmath.h"
#include "gs/cgparticlesysteminstance.h"
#include "numerics/crange.h"
#include "engine/libs/containers/cmemblock.h"
#include "engine/libs/engine/cengine.h"
#include "engine/libs/environment/cenvdata.h"
#include "engine/libs/essentials/callocatorselect.h"
#include "engine/libs/essentials/cglobal.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/numerics/c34matrix.h"
#include "engine/libs/numerics/cmathutil.h"
#include "engine/libs/numerics/cquantizer.h"
#include "engine/libs/numerics/cquaternion.h"
#include "engine/libs/runtime/cquantizerresource.h"
#include "engine/libs/simulation/particles/csimulation.h"

namespace NRadEngine {
static unsigned int Optimizer_(const CParticleSystemData & data, CParticleSystemData::EParm parm)
{
    return data.qrefs[parm].qop != CParticleSystemData::eIgnore;
}
}

namespace NRadEngine {
const CQuantizer &CParticleSystem::Quantizer(unsigned __int64 idx) const {
    RAD_ASSERT(psinstance != 0);
    RAD_ASSERT(psinstance->Quantizers().Used() > idx);
    return psinstance->Quantizers()[idx]->Quantizer();
}
}

namespace NRadEngine {
float CParticleSystem::Random() const {
    RAD_ASSERT(random_ != 0);
    return random_->real_();
}
}

namespace NRadEngine {
unsigned int CParticleSystem::SpawnFilter() const { return Random() < Data().SpawnOdds(); }
}

namespace NRadEngine {
unsigned int CParticleSystem::AgeSpawnFilter(float age, float prevage) const {
    return prevage < Data().SpawnAge() && age >= Data().SpawnAge() && SpawnFilter();
}
}

namespace NRadEngine {
float CParticleSystem::Qv(CParticleSystemData::EParm p) const {
    const unsigned int qindex = Data().ParameterQ(p);
    const CParticleSystemData::EParmFuncOf fo = Data().ParameterFuncOf(p);
    const float fof = fo != CParticleSystemData::eFRandom ? pscycl->funcof[fo] : Random();
    if (qindex != 31) {
        const CQuantizer &q = Quantizer(qindex);
        const float qvalue = q.GetEntry(fof);
        return !Data().ParameterOpDerivativeMode(p) ? qvalue : qvalue - q.GetEntry(fof - 0.05f);
    }
    return fof;
}
}

namespace NRadEngine {
float CParticleSystem::Qm(CParticleSystemData::EParm p, float base, float qvalue) const {
    const CParticleSystemData &data = *prcast_<const CParticleSystemResource>(psinstance->resource)->data;
    switch (static_cast<CParticleSystemData::EParmOp>(data.qrefs[p].qop)) {
    case CParticleSystemData::eAdd:
        return base + qvalue;
    case CParticleSystemData::eSubtract:
        return base - qvalue;
    case CParticleSystemData::eMultiply:
        return base * qvalue;
    case CParticleSystemData::eReplace:
        return qvalue;
    case CParticleSystemData::eRandomizedAdd:
        return base + Random() * qvalue;
    case CParticleSystemData::eRandomizedSubtract:
        return base - Random() * qvalue;
    case CParticleSystemData::eRandomizedMultiply:
        return Random() * base * qvalue;
    case CParticleSystemData::eRandomizedReplace:
        return Random() * qvalue;
    }
    return base;
}
}

namespace NRadEngine {
static void SetColor(CImVector &col, float r, float g, float b, float a) {
    col.FromReal(r, g, b, CMath::Clamp<float>(a, 0.0f, 1.0f));
}
}

namespace NRadEngine {
static void SetAlpha(CImVector &col, float a) { col.SetA(CMath::Clamp<float>(a, 0.0f, 1.0f)); }
}

namespace NRadEngine {
void CParticleSystem::FullReset() {
    ResetCycleData();
    psinstance = nullptr;
}
}

namespace NRadEngine {
void CParticleSystem::UpdateFuncOfArray() {
    RAD_ASSERT(HasData());
    RAD_ASSERT(HasCycleData());
    const C3Vector pos = trs.T();
    const C3Vector spos = pos * strs;
    const float cage = CycleAge();
    const float sage = SilenceAge();
    pscycl->funcof[CParticleSystemData::eFSystemAge] = cage > 1.0f ? 1.0f : cage;
    pscycl->funcof[CParticleSystemData::eFSilenceAge] = sage > 1.0f ? 1.0f : sage;
    pscycl->funcof[CParticleSystemData::eFSystemPosX] = pos.x;
    pscycl->funcof[CParticleSystemData::eFSystemPosY] = pos.y;
    pscycl->funcof[CParticleSystemData::eFSystemPosZ] = pos.z;
    pscycl->funcof[CParticleSystemData::eFSceneSystemPosX] = spos.x;
    pscycl->funcof[CParticleSystemData::eFSceneSystemPosY] = spos.y;
    pscycl->funcof[CParticleSystemData::eFSceneSystemPosZ] = spos.z;
    if (opts.False(eInitialized)) {
        opts.Set(eInitialized);
        const CParticleSystemData &data = Data();
        const C3Vector &forces = data.Forces();
        pscycl->funcof[CParticleSystemData::eFForcesX] = forces.x;
        pscycl->funcof[CParticleSystemData::eFForcesY] = forces.y;
        pscycl->funcof[CParticleSystemData::eFForcesZ] = forces.z;
        pscycl->funcof[CParticleSystemData::eFUser0] = data.User0();
        pscycl->funcof[CParticleSystemData::eFUser1] = data.User1();
        pscycl->funcof[CParticleSystemData::eFRandomPerStep] = Random();
        const C2Vector &uvmin = data.InitialUVMin();
        pscycl->funcof[CParticleSystemData::eFUVMinU] = uvmin.x;
        pscycl->funcof[CParticleSystemData::eFUVMinV] = uvmin.y;
        const C2Vector &uvmax = data.InitialUVMax();
        pscycl->funcof[CParticleSystemData::eFUVMaxU] = uvmax.x;
        pscycl->funcof[CParticleSystemData::eFUVMaxV] = uvmax.y;
    }
    for (unsigned __int64 i = CParticleSystemData::eFParticleAge; i < CParticleSystemData::eParmFuncOfCount; ++i)
        pscycl->funcof[i] = 0.0f;
    UpdateSignalTransforms(1);
}
}

namespace NRadEngine {
void CParticleSystem::UpdateSignalTransforms(unsigned int system) {
    CEngine *inst = CGlobal<CEngine>::Instance();
    if (inst && inst->IsPaused(CEngine::ePauseSimulation))
        return;
    for (unsigned int i = 0; i < 5; ++i) {
        SParticleSignalTransform &pst_ = pst[i];
        const unsigned int timebased = pst_.t.TimeBased();
        if (pst_.funcof == 0xffffffff && !timebased)
            continue;
        const unsigned int issystem = pst_.funcof < CParticleSystemData::eFUVMinU ? 1 : 0;
        RAD_ASSERT(timebased || pst_.funcof < CParticleSystemData::eParmFuncOfCount);
        if (timebased) {
            if (system)
                pst_.t.Update(olelapsed);
        } else if (system == issystem || !issystem) {
            const float value = pscycl->funcof[pst_.funcof];
            pst_.t.Update(value);
        }
        pscycl->funcof[CParticleSystemData::eFCustomSignal0 + i] = pst_.t.Value();
    }
}
}

namespace NRadEngine {
unsigned int CParticleSystem::AddParticle() {
    pscycl->particles.Grow(0, 1);
    pscycl->parstates.Grow(0, 2);
    return 1;
}
}

namespace NRadEngine {
void CParticleSystem::RemoveParticle(unsigned __int64 at) {
    unsigned __int64 last = pscycl->particles.Last();
    CParticle &p_ = pscycl->particles[at];
    if (at < last) {
        CParticle &l_ = pscycl->particles[last];
        CMemory::Move(pscycl->parstates.GetEntry(at * 2), pscycl->parstates.GetEntry(last * 2), sizeof(CParticleState) * 2);
        CMemory::Move(&p_, &l_, sizeof(CParticle));
    }
    pscycl->parstates.SetUsed(pscycl->parstates.Used() - 2, 0);
    pscycl->particles.RemoveLast();
}
}

namespace NRadEngine {
void CParticleSystem::AddToBounds(const C3Vector &pos) {
    if (pos.x < pscycl->bounds.b.x)
        pscycl->bounds.b.x = pos.x;
    else if (pos.x > pscycl->bounds.t.x)
        pscycl->bounds.t.x = pos.x;
    if (pos.y < pscycl->bounds.b.y)
        pscycl->bounds.b.y = pos.y;
    else if (pos.y > pscycl->bounds.t.y)
        pscycl->bounds.t.y = pos.y;
    if (pos.z < pscycl->bounds.b.z)
        pscycl->bounds.b.z = pos.z;
    else if (pos.z > pscycl->bounds.t.z)
        pscycl->bounds.t.z = pos.z;
}
}

namespace NRadEngine {
void CParticleSystem::Integrate(unsigned __int64 at, const C3Vector &forces) {
    CParticle &p = pscycl->particles[at];
    const float prevage = p.age;
    p.age += olelapsed * p.lifei;
    const unsigned int mustspawn = canspawn && AgeSpawnFilter(p.age, prevage) ? 1 : 0;
    CParticleState &vp = pscycl->parstates[at * 2];
    CParticleState &vc = pscycl->parstates[at * 2 + 1];
    if (1.0f <= p.age) {
        if (mustspawn)
            SpawnSystem(vc.pos, vc.pos - vp.pos, vc.col, vc.scale);
        RemoveParticle(at);
        return;
    }
    const C3Vector vel = vc.pos - vp.pos;
    pscycl->funcof[CParticleSystemData::eFParticleAge] = p.age;
    pscycl->funcof[CParticleSystemData::eFParticlePosX] = vc.pos.x;
    pscycl->funcof[CParticleSystemData::eFParticlePosY] = vc.pos.y;
    pscycl->funcof[CParticleSystemData::eFParticlePosZ] = vc.pos.z;
    pscycl->funcof[CParticleSystemData::eFParticleSpeedSq] = vel.SquaredMag();
    pscycl->funcof[CParticleSystemData::eFParticleInvMass] = vc.imass;
    pscycl->funcof[CParticleSystemData::eFParticleScale] = vc.scale;
    pscycl->funcof[CParticleSystemData::eFParticleUVMinU] = vc.uvmin.x;
    pscycl->funcof[CParticleSystemData::eFParticleUVMinV] = vc.uvmin.y;
    pscycl->funcof[CParticleSystemData::eFParticleUVMaxU] = vc.uvmax.x;
    pscycl->funcof[CParticleSystemData::eFParticleUVMaxV] = vc.uvmax.y;
    pscycl->funcof[CParticleSystemData::eFParticleUVScale] = vc.uvscale;
    pscycl->funcof[CParticleSystemData::eFParticleUVAngle] = vc.uvangle;
    pscycl->funcof[CParticleSystemData::eFParticleSpeedScale] = popti.speedscale ? Q_(CParticleSystemData::ePSpeedScale, 1.0f) : 1.0f;
    const C3Vector pforces(popti.forcesx ? Q_(CParticleSystemData::ePForcesX, forces.x) : forces.x,
                           popti.forcesy ? Q_(CParticleSystemData::ePForcesY, forces.y) : forces.y,
                           popti.forcesz ? Q_(CParticleSystemData::ePForcesZ, forces.z) : forces.z);
    pscycl->funcof[CParticleSystemData::eFParticleForcesX] = pforces.x;
    pscycl->funcof[CParticleSystemData::eFParticleForcesY] = pforces.y;
    pscycl->funcof[CParticleSystemData::eFParticleForcesZ] = pforces.z;
    UpdateSignalTransforms(0);
    const C3Vector prev = vc.pos - vel * pscycl->funcof[CParticleSystemData::eFParticleSpeedScale];
    vp = vc;
    const float r = popti.redd ? Q_(CParticleSystemData::ePRedD, p.r) : p.r;
    const float g = popti.greend ? Q_(CParticleSystemData::ePGreenD, p.g) : p.g;
    const float b = popti.blued ? Q_(CParticleSystemData::ePBlueD, p.b) : p.b;
    const float a = popti.alphad ? Q_(CParticleSystemData::ePAlphaD, p.a) : p.a;
    SetColor(vc.col, r, g, b, a * fadefact);
    if (popti.imass)
        vc.imass = Q_(CParticleSystemData::ePInvMassD, p.imass);
    if (popti.scale)
        vc.scale = Q_(CParticleSystemData::ePScale, p.scale);
    if (popti.uvminx)
        vc.uvmin.x = Q_(CParticleSystemData::ePUVMinU, p.uvmin.x);
    if (popti.uvminy)
        vc.uvmin.y = Q_(CParticleSystemData::ePUVMinV, p.uvmin.y);
    if (popti.uvmaxx)
        vc.uvmax.x = Q_(CParticleSystemData::ePUVMaxU, p.uvmax.x);
    if (popti.uvmaxy)
        vc.uvmax.y = Q_(CParticleSystemData::ePUVMaxV, p.uvmax.y);
    if (popti.uvscale)
        vc.uvscale = Q_(CParticleSystemData::ePUVScale, p.uvscale);
    if (popti.uvangle)
        vc.uvangle = Q_(CParticleSystemData::ePUVAngle, p.uvangle);
    vc.age = p.age;
    vc.pos += ((vc.pos - prev) * lratio + pforces * (vc.imass * lelapsedsq)) * p.conservepos;
    if (opts.True(eRotateRM) && !vp.Collided()) {
        CQuaternion dq;
        dq.x = Q_(CParticleSystemData::ePAngVelX, p.agv.x);
        dq.y = Q_(CParticleSystemData::ePAngVelY, p.agv.y);
        dq.z = Q_(CParticleSystemData::ePAngVelZ, p.agv.z);
        vc.ori += (dq * vp.ori) * (olelapsed * 0.5f * p.conserverot);
        vc.ori.Normalize();
    } else if (opts.True(eDirectRM)) {
        const C3Vector dir = vc.pos - prev;
        if (dir.SquaredMag() > 0.0001f)
            vc.ori.Set(0.0f, dir);
    }
    if (usebounds)
        AddToBounds(vc.pos);
    if (mustspawn)
        SpawnSystem(vc.pos, vc.pos - vp.pos, vc.col, vc.scale);
}
}

namespace NRadEngine {
void CParticleSystem::IntegrateSubset(unsigned __int64 at, const C3Vector &forces) {
    CParticle &p = pscycl->particles[at];
    const float prevage = p.age;
    p.age += olelapsed * p.lifei;
    const unsigned int mustspawn = canspawn && AgeSpawnFilter(p.age, prevage) ? 1 : 0;
    CParticleState &vp = pscycl->parstates[at * 2];
    CParticleState &vc = pscycl->parstates[at * 2 + 1];
    if (1.0f <= p.age) {
        if (mustspawn)
            SpawnSystem(vc.pos, vc.pos - vp.pos, vc.col, vc.scale);
        RemoveParticle(at);
        return;
    }
    const C3Vector vel = vc.pos - vp.pos;
    pscycl->funcof[CParticleSystemData::eFParticleAge] = p.age;
    const C3Vector prev = vc.pos - vel * Q_(CParticleSystemData::ePSpeedScale, 1.0f);
    vp = vc;
    const float a = Q_(CParticleSystemData::ePAlphaD, p.a);
    SetAlpha(vc.col, a * fadefact);
    vc.scale = Q_(CParticleSystemData::ePScale, p.scale);
    vc.uvangle = Q_(CParticleSystemData::ePUVAngle, p.uvangle);
    vc.age = p.age;
    vc.pos += p.conservepos * ((vc.pos - prev) * lratio + forces * (vc.imass * lelapsedsq));
    if (opts.True(eRotateRM) && !vp.Collided()) {
        vc.ori += (p.agv * vp.ori) * (olelapsed * 0.5f * p.conserverot);
        vc.ori.Normalize();
    } else if (opts.True(eDirectRM)) {
        const C3Vector dir = vc.pos - prev;
        vc.ori.Set(0.0f, dir);
    }
    if (usebounds)
        AddToBounds(vc.pos);
    if (mustspawn)
        SpawnSystem(vc.pos, vc.pos - vp.pos, vc.col, vc.scale);
}
}

namespace NRadEngine {
void CParticleSystem::Collide(unsigned __int64 at) {
    CParticleState &vp = pscycl->parstates[at * 2];
    CParticleState &vc = pscycl->parstates[at * 2 + 1];
    const float planey = UseOverrideCollisionPlaneOffset() ? OverrideCollisionPlaneOffset() : Data().CollisionPlaneOffset();
    if (planey > vc.pos.y && vp.pos.y >= planey - 0.001f) {
        if (vp.pos.y < planey + 0.001f)
            vp.pos.y = planey;
        if (Data().DeathOnCollision()) {
            if (canspawn && Data().SpawnOnCollision() && SpawnFilter())
                SpawnSystem(vc.pos, vc.pos - vp.pos, vc.col, vc.scale);
            RemoveParticle(at);
            return;
        }
        C3Vector eve = vc.pos - vp.pos;
        const float t = (planey - vp.pos.y) / eve.y;
        const C3Vector poc = vp.pos + eve * t;
        eve.y = -eve.y;
        vc.pos = poc;
        vp.pos = poc - eve * (Data().RestitutionFactor() * vc.imass);
        vc.SetCollided(1);
        if (canspawn && Data().SpawnOnCollision() && SpawnFilter())
            SpawnSystem(vc.pos, eve, vc.col, vc.scale);
    } else {
        vc.SetCollided(0);
    }
}
}

namespace NRadEngine {
static const CParticleSystemData & OptimizerData_(const CParticleSystem * ps)
{
    return *static_cast<const CParticleSystemResource *>(ps->psinstance->resource)->data;
}

void CParticleSystem::InitOptimizer()
{
    popti.forcesx = Optimizer_(OptimizerData_(this), CParticleSystemData::ePForcesX);
    popti.forcesy = Optimizer_(OptimizerData_(this), CParticleSystemData::ePForcesY);
    popti.forcesz = Optimizer_(OptimizerData_(this), CParticleSystemData::ePForcesZ);
    popti.imass = Optimizer_(OptimizerData_(this), CParticleSystemData::ePInvMassD);
    popti.scale = Optimizer_(OptimizerData_(this), CParticleSystemData::ePScale);
    popti.speedscale = Optimizer_(OptimizerData_(this), CParticleSystemData::ePSpeedScale);
    popti.redd = Optimizer_(OptimizerData_(this), CParticleSystemData::ePRedD);
    popti.greend = Optimizer_(OptimizerData_(this), CParticleSystemData::ePGreenD);
    popti.blued = Optimizer_(OptimizerData_(this), CParticleSystemData::ePBlueD);
    popti.alphad = Optimizer_(OptimizerData_(this), CParticleSystemData::ePAlphaD);
    popti.uvminx = Optimizer_(OptimizerData_(this), CParticleSystemData::ePUVMinU);
    popti.uvminy = Optimizer_(OptimizerData_(this), CParticleSystemData::ePUVMinV);
    popti.uvmaxx = Optimizer_(OptimizerData_(this), CParticleSystemData::ePUVMaxU);
    popti.uvmaxy = Optimizer_(OptimizerData_(this), CParticleSystemData::ePUVMaxV);
    popti.uvscale = Optimizer_(OptimizerData_(this), CParticleSystemData::ePUVScale);
    popti.uvangle = Optimizer_(OptimizerData_(this), CParticleSystemData::ePUVAngle);
}
}

namespace NRadEngine {
unsigned int CParticleSystem::CanUseSubsetIntegration() {
    InitOptimizer();
    if (popti.forcesx || popti.forcesy || popti.forcesz || popti.imass ||
        popti.redd || popti.greend || popti.blued ||
        popti.uvminx || popti.uvminy || popti.uvmaxx || popti.uvmaxy ||
        popti.uvscale || popti.uvangle)
        return 0;
    const CParticleSystemData &data = *static_cast<CParticleSystemResource *>(psinstance->resource)->data;
    if (static_cast<CParticleSystemData::EParmOp>(data.qrefs[49].qop) != CParticleSystemData::eIgnore ||
        static_cast<CParticleSystemData::EParmOp>(data.qrefs[50].qop) != CParticleSystemData::eIgnore ||
        static_cast<CParticleSystemData::EParmOp>(data.qrefs[51].qop) != CParticleSystemData::eIgnore)
        return 0;
    if (static_cast<CParticleSystemData::EParmFuncOf>(data.qrefs[29].qfunc) > CParticleSystemData::eFParticleAge ||
        static_cast<CParticleSystemData::EParmFuncOf>(data.qrefs[42].qfunc) > CParticleSystemData::eFParticleAge ||
        static_cast<CParticleSystemData::EParmFuncOf>(data.qrefs[33].qfunc) > CParticleSystemData::eFParticleAge ||
        static_cast<CParticleSystemData::EParmFuncOf>(data.qrefs[39].qfunc) > CParticleSystemData::eFParticleAge)
        return 0;
    return 1;
}
}

namespace NRadEngine {
void CParticleSystem::ComputeInitialDirection(C3Vector &dir, float espeed) {
    const float espread = Q_(CParticleSystemData::eESpread, Data().EmitSpread());
    const float xyrot = Random() * espread;
    const float zxrot = Random() * 6.2831855f;
    if (!Data().TangentEmission()) {
        dir.x = -espeed * CMath::Sin(xyrot);
        dir.y = espeed * CMath::Cos(xyrot);
    } else {
        dir.x = -espeed * CMath::Cos(xyrot);
        dir.y = espeed * CMath::Sin(xyrot);
    }
    dir.z = -dir.x * CMath::Sin(zxrot);
    dir.x *= CMath::Cos(zxrot);
}
}

namespace NRadEngine {
void CParticleSystem::SubEmitParticles(unsigned __int64 count, const CRange &range0, const CRange &range1) {
    const unsigned int maxparticles = Data().MaxParticles();
    if (maxparticles != -1 && pscycl->particles.Used() > maxparticles)
        return;
    count = CMath::Min<unsigned __int64>(count, maxparticles - pscycl->particles.Used());

    const float eoffset = Qv(CParticleSystemData::eEOffset);
    const float elife = Qv(CParticleSystemData::eELife);
    const float espeed = Qv(CParticleSystemData::eESpeed);
    const float eimass = Qv(CParticleSystemData::eEInvMass);
    const float escale = Qv(CParticleSystemData::eEScale);
    const float ered = Qv(CParticleSystemData::eERed);
    const float egreen = Qv(CParticleSystemData::eEGreen);
    const float eblue = Qv(CParticleSystemData::eEBlue);
    const float ealpha = Qv(CParticleSystemData::eEAlpha);
    const float euvscale = Qv(CParticleSystemData::eEUVScale);
    const float euvangle = Qv(CParticleSystemData::eEUVAngle);
    if (opts.True(eRotateRM)) {
        eorient.x = Qv(CParticleSystemData::eEOrientX);
        eorient.y = Qv(CParticleSystemData::eEOrientY);
        eorient.z = Qv(CParticleSystemData::eEOrientZ);
        eangvel.x = Qv(CParticleSystemData::eEAngVelX);
        eangvel.y = Qv(CParticleSystemData::eEAngVelY);
        eangvel.z = Qv(CParticleSystemData::eEAngVelZ);
    }
    if (DisableEmissionInterpolation()) {
        pscycl->tprev = strs.Row3();
        pscycl->rprev = strs;
        SetDisableEmissionInterpolation(0);
    }

    C3Vector dir;
    C3Vector pdir;
    const C3Vector tdelta = pscycl->tprev - strs.Row3();
    const CParticleSystemData &data = Data();
    while (count--) {
        float lifes = Qm(CParticleSystemData::eELife, data.LifeTime().Value(), elife);
        if (lifes < 0.0005f)
            continue;
        if (lifes > 100.0f)
            lifes = 100.0f;
        if (!AddParticle())
            continue;
        const unsigned __int64 i = pscycl->particles.Last();
        CParticle &p = pscycl->particles[i];
        CParticleState &vp = pscycl->parstates[i * 2];
        CParticleState &vc = pscycl->parstates[i * 2 + 1];
        p.age = 0.0f;
        p.lifei = 1.0f / lifes;
        float conserve = Q_(CParticleSystemData::ePConservePos, Data().ConservePos().Value());
        p.conservepos = CMath::Saturate(conserve / 100.0f);
        conserve = Q_(CParticleSystemData::ePConserveRot, Data().ConserveRot().Value());
        p.conserverot = CMath::Saturate(conserve / 100.0f);

        if (data.SphereEmitter()) {
            const float espread = Q_(CParticleSystemData::eESpread, data.EmitSpread());
            const float speed = Qm(CParticleSystemData::eESpeed, data.InitialSpeed().Value(), espread);
            dir = RandomObj().C3Vector_(espread * 2.0f);
            vc.pos = dir * range0.Value();
            dir = dir * speed * llscale;
            vc.pos.y += Qm(CParticleSystemData::eEOffset, data.EmitOffset().Value(), eoffset);
        } else {
            if (data.QuadEmitter()) {
                vc.pos.x = range0.Value();
                vc.pos.z = range1.Value();
            } else {
                const float dist = range0.Value();
                float s, c;
                CMath::SinCos(Random() * 6.2831855f, s, c);
                vc.pos.x = -dist * s;
                vc.pos.z = dist * c;
            }
            vc.pos.y = Qm(CParticleSystemData::eEOffset, data.EmitOffset().Value(), eoffset);
            const float speed = Qm(CParticleSystemData::eESpeed, data.InitialSpeed().Value(), espeed);
            ComputeInitialDirection(dir, speed * llscale);
        }

        if (data.UseSceneCoordinates()) {
            if (!data.AutoInertialVelocity()) {
                vc.pos = vc.pos * strs + tdelta * Random();
                pdir = C34Matrix::mul3v33m_(dir, pscycl->rprev);
                dir = C34Matrix::mul3v33m_(dir, strs);
                dir += (pdir - dir) * Random();
            } else {
                vc.pos = vc.pos * strs;
                dir = C34Matrix::mul3v33m_(dir, strs);
                dir -= tdelta * data.InertialVelocityScale();
            }
        }

        vc.states = 0;
        if (data.EmitUniformColor()) {
            const float cr = Random();
            p.r = Qm(CParticleSystemData::eERed, CMathUtil::lerp_(cr, data.InitialRed().l, data.InitialRed().h), ered);
            p.g = Qm(CParticleSystemData::eEGreen, CMathUtil::lerp_(cr, data.InitialGreen().l, data.InitialGreen().h), egreen);
            p.b = Qm(CParticleSystemData::eEBlue, CMathUtil::lerp_(cr, data.InitialBlue().l, data.InitialBlue().h), eblue);
        } else {
            p.r = Qm(CParticleSystemData::eERed, data.InitialRed().Value(), ered);
            p.g = Qm(CParticleSystemData::eEGreen, data.InitialGreen().Value(), egreen);
            p.b = Qm(CParticleSystemData::eEBlue, data.InitialBlue().Value(), eblue);
        }
        p.a = Qm(CParticleSystemData::eEAlpha, data.InitialAlpha().Value(), ealpha);
        vc.imass = p.imass = Qm(CParticleSystemData::eEInvMass, data.InitialInverseMass().Value(), eimass);
        vc.scale = p.scale = Qm(CParticleSystemData::eEScale, data.InitialScale().Value(), escale);
        vc.uvmin.x = p.uvmin.x = pscycl->funcof[CParticleSystemData::eFUVMinU];
        vc.uvmin.y = p.uvmin.y = pscycl->funcof[CParticleSystemData::eFUVMinV];
        vc.uvmax.x = p.uvmax.x = pscycl->funcof[CParticleSystemData::eFUVMaxU];
        vc.uvmax.y = p.uvmax.y = pscycl->funcof[CParticleSystemData::eFUVMaxV];
        ApplyInitialFlipbook(p, vc);
        vc.uvscale = p.uvscale = Qm(CParticleSystemData::eEUVScale, data.InitialUVScale().Value(), euvscale);
        vc.uvangle = p.uvangle = Qm(CParticleSystemData::eEUVAngle, data.InitialUVAngle().Value(), euvangle);
        SetColor(vc.col, p.r, p.g, p.b, p.a * fadefact);

        if (opts.True(eRotateRM)) {
            const float ox = Qm(CParticleSystemData::eEOrientX, data.InitialOrientX().Value(), eorient.x);
            const float oy = Qm(CParticleSystemData::eEOrientY, data.InitialOrientY().Value(), eorient.y);
            const float oz = Qm(CParticleSystemData::eEOrientZ, data.InitialOrientZ().Value(), eorient.z);
            agv.x = Qm(CParticleSystemData::eEAngVelX, data.InitialAngVelX().Value(), eangvel.x) * lscale;
            agv.y = Qm(CParticleSystemData::eEAngVelY, data.InitialAngVelY().Value(), eangvel.y) * lscale;
            agv.z = Qm(CParticleSystemData::eEAngVelZ, data.InitialAngVelZ().Value(), eangvel.z) * lscale;
            CQuaternion qx(0.0f, 0.0f, 0.0f, 0.0f);
            CQuaternion qy(0.0f, 0.0f, 0.0f, 0.0f);
            CQuaternion qz(0.0f, 0.0f, 0.0f, 0.0f);
            CMath::SinCos(ox * 0.5f, qx.x, qx.w);
            CMath::SinCos(oy * 0.5f, qy.y, qy.w);
            CMath::SinCos(oz * 0.5f, qz.z, qz.w);
            p.agv.Set(0.0f, agv);
            vc.ori = qz * (qy * qx);
        } else if (opts.True(eDirectRM)) {
            vc.ori.Set(0.0f, C3Vector(0.0f, 1.0f, 0.0f));
        }
        vp = vc;
        vp.pos = vc.pos - dir;
    }
}
}

namespace NRadEngine {
void CParticleSystem::SubEmitParticles() {
    const CParticleSystemData &data = Data();
    float rate = CMath::Max(Q_(CParticleSystemData::eERate, data.EmitRate()), 0.0f);
    if (!DisableFadingRange() && 16.0f < sqdistnc) {
        if (data.FadingRange().h <= sqdistnc) {
            rate = 0.0f;
        } else if (16.0f >= data.FadingRange().l || data.FadingRange().l <= sqdistnc) {
            rate *= 0.4f;
        } else {
            const float rmag = data.FadingRange().l - 16.0f;
            RAD_ASSERT(rmag > 0.0f);
            rate *= 0.4f + 0.6f * ((data.FadingRange().l - sqdistnc) / rmag);
        }
    }
    if (data.BurstEmission()) {
        pscycl->emitfrc = 0.0f;
        pscycl->emitted = rate;
        SetHasBursted(1);
    } else {
        pscycl->emitted += rate * olelapsed;
    }
    if (0.0f > pscycl->emitted) {
        pscycl->emitted = 0.0f;
        pscycl->emitfrc = 0.0f;
    }
    const unsigned __int64 count = CMathUtil::fuint_pi(pscycl->emitted) - CMathUtil::fuint_pi(pscycl->emitfrc);
    if (count == 0)
        return;
    pscycl->emitfrc = pscycl->emitted;
    const C2Vector &uvmin = data.InitialUVMin();
    pscycl->funcof[CParticleSystemData::eFUVMinU] = Q_(CParticleSystemData::eEUVMinU, uvmin.x);
    pscycl->funcof[CParticleSystemData::eFUVMinV] = Q_(CParticleSystemData::eEUVMinV, uvmin.y);
    const C2Vector &uvmax = data.InitialUVMax();
    pscycl->funcof[CParticleSystemData::eFUVMaxU] = Q_(CParticleSystemData::eEUVMaxU, uvmax.x);
    pscycl->funcof[CParticleSystemData::eFUVMaxV] = Q_(CParticleSystemData::eEUVMaxV, uvmax.y);
    float outer = Q_(CParticleSystemData::eEOuter, data.EmitRadius());
    float inner = Q_(CParticleSystemData::eEInner, data.EmitInnerRadius());
    if (!data.QuadEmitter() && outer < inner)
        outer = inner;
    const CRange range0 = data.QuadEmitter() ? CRange(-outer, outer) : CRange(inner, outer);
    const CRange range1(-inner, inner);
    SubEmitParticles(count, range0, range1);
}
}

namespace NRadEngine {
void CParticleSystem::EmitParticles() {
    if (NoEmission() || (Data().BurstEmission() && Bursted()))
        return;
    SubEmitParticles();
    pscycl->funcof[CParticleSystemData::eFRandomPerStep] = Random();
}
}

namespace NRadEngine {
void CParticleSystem::EvolveParticles() {
    const CParticleSystemData &data = Data();
    const float ss = Q_(CParticleSystemData::eSysScale, data.SystemScale()) * ovrscale;
    trs.SetS(C3Vector(CMath::Max(ss, 0.0001f)));
    const C3Vector &dforces = data.Forces();
    C3Vector forces(Q_(CParticleSystemData::eForcesX, dforces.x), Q_(CParticleSystemData::eForcesY, dforces.y), Q_(CParticleSystemData::eForcesZ, dforces.z));
    if (data.ScaleWithSystem())
        forces *= trs.S().x;
    pscycl->funcof[CParticleSystemData::eFForcesX] = forces.x;
    pscycl->funcof[CParticleSystemData::eFForcesY] = forces.y;
    pscycl->funcof[CParticleSystemData::eFForcesZ] = forces.z;
    pscycl->funcof[CParticleSystemData::eFUser0] = Q_(CParticleSystemData::eUser0, data.User0());
    pscycl->funcof[CParticleSystemData::eFUser1] = Q_(CParticleSystemData::eUser1, data.User1());
    usebounds = Attractable() && pscycl->attrid != 0xffff ? 1 : 0;
    RAD_ASSERT(usebounds == false || pscycl->aspaceid != (NRadEngine::uint32(-1)));
    if (usebounds && pscycl->particles.Used())
        pscycl->bounds.b = pscycl->bounds.t = pscycl->parstates[1].pos;
    else
        pscycl->bounds.b = pscycl->bounds.t = C3Vector(0.0f);
    if (opts.True(eUseSubsetIntegration)) {
        for (unsigned __int64 i = pscycl->particles.Used(); i--;)
            IntegrateSubset(i, forces);
    } else {
        for (unsigned __int64 i = pscycl->particles.Used(); i--;)
            Integrate(i, forces);
    }
    if (data.EnableCollision()) {
        for (unsigned __int64 i = pscycl->particles.Used(); i--;)
            Collide(i);
    }
}
}

namespace NRadEngine {
void CParticleSystem::Evolve(unsigned __int64 elapsed, unsigned int stopped) {
    if (!HasData() || agelifei == 0.0f || !ValidateCycleData())
        return;
    CCyclePoolSelect j_(pspool);
    CAllocatorSelect s_(pspool->mspace);
    pscycl->eframe = (unsigned int)CEnvData<CSimulationData, 0>::Instance_().CurrentTick();
    stopped = stopped || (IsStopped() && !SingleBeatRequested()) ? 1 : 0;
    const float devfr = (float)elapsed / 33.0f;
    if (lelapsed == 0) {
        lelapsed = (unsigned int)elapsed;
        llscale = devfr;
    } else {
        llscale = lscale;
    }
    lratio = (float)elapsed / (float)lelapsed;
    lscale = devfr;
    lelapsed = (unsigned int)elapsed;
    olelapsed = (float)lelapsed * 0.001f;
    lelapsedsq = olelapsed * olelapsed;
    CParticleSystem *ss = pscycl->spawns.Head();
    if (ss) {
        do {
            CParticleSystem *ssnx = static_cast<CParticleSystem *>(ss->Next());
            if (!ss->HasActivity())
                RAD_DELETE(ss);
            else
                ss->Evolve(elapsed, stopped);
            ss = ssnx;
        } while (ss);
    }
    if (stopped)
        return;
    EvaluateSubsetIntegration();
    canspawn = CanSpawn();
    tlcvalid = 0;
    const unsigned int direct = Data().BillboardMode() == CParticleSystemData::eBillboardAlignVelocity ? 1 : 0;
    const unsigned int rot = Data().BillboardMode() == CParticleSystemData::eBillboardNone ||
                             (Data().RotateBillboards() && Data().BillboardMode() != CParticleSystemData::eBillboardAlignVelocity) ? 1 : 0;
    opts.SetTo(eDirectRM, direct);
    opts.SetTo(eRotateRM, rot);
    if (introleft == 0.0f) {
        if (CycleAge() >= 1.0f) {
            if (sillifei == 0.0f || SilenceAge() >= 1.0f) {
                if (!Data().OnlyOneCycle()) {
                    StartCycle(0, 0);
                } else {
                    UpdateFuncOfArray();
                    EvolveParticles();
                }
            } else {
                UpdateFuncOfArray();
                EvolveParticles();
                pscycl->sil += olelapsed * sillifei;
            }
        }
        if (CycleAge() < 1.0f) {
            if (opts.False(eInitialized)) {
                pscycl->rprev = strs;
                pscycl->tprev = strs.Row3();
            }
            UpdateFuncOfArray();
            EmitParticles();
            EvolveParticles();
            pscycl->age += olelapsed * agelifei;
        }
    } else {
        introleft -= olelapsed;
        if (0.0f > introleft)
            introleft = 0.0f;
    }
    UpdateInertialFrame();
    pscycl->rprev = strs;
    pscycl->tprev = strs.Row3();
    if (SingleBeatRequested()) {
        SetSingleBeatRequested(0);
        SetIsStopped(1);
    }
    if (InIntro() || HasActiveSpawns() || pscycl->particles.Used())
        pscycl->noactivity = 0;
    else
        ++pscycl->noactivity;
}
}

namespace NRadEngine {
void CParticleSystem::SpawnSystem(const C3Vector &pos, const C3Vector &vel, const CImVector &col, float scale) {
    RAD_ASSERT(HasData());
    RAD_ASSERT(HasCycleData());
    CParticleSystem *ss = RAD_NEW(CParticleSystem)(DefaultInit());
    ss->SetResource(CreateSpawnSystemData(Data().SpawnSystem()));
    if (Data().UseSceneCoordinates()) {
        if (!tlcvalid) {
            tolocal = strs.Inverse();
            tlcvalid = 1;
        }
        ss->ToLocal().SetT(pos * tolocal);
    } else {
        ss->ToLocal().SetT(pos);
    }
    if (Data().SpawnInheritsOrientation()) {
        RAD_ASSERT(Data().UseSceneCoordinates() == false || tlcvalid);
        ovel = Data().UseSceneCoordinates() ? C34Matrix::mul3v33m_(vel, tolocal) : ovel;
        const float sqmag = ovel.SquaredMag();
        if (sqmag > 0.0001f) {
            const CQuaternion rq(C3Vector(0.0f, 1.0f, 0.0f), vel.Normalized());
            ss->ToLocal().SetQ(rq);
        }
    }
    if (Data().SpawnInheritsScale())
        ss->SetOverrideScale(scale);
    if (Data().SpawnInheritsColor()) {
        ss->SetUseOverrideColor(1);
        ss->SetOverrideColor(col);
    }
    ss->SetUseAmbientScale(UseAmbientScale());
    ss->SetAmbientScale(AmbientScale());
    ss->SetDisableFadingRange(DisableFadingRange());
    ss->StartCycle(0, 1);
    ss->ValidateCycleData();
    pscycl->spawns.Insert(ss);
}
}

namespace NRadEngine {
void CParticleSystem::UpdateInertialFrame() {
    if (!Data().UseSceneCoordinates() || !Data().AutoInertialFrame())
        return;
    const C3Vector &tprev = pscycl->tprev;
    C3Vector curry = strs.Row3() - tprev;
    if (curry.SquaredMag() < 0.0005f)
        return;
    curry.Normalize();
    const C3Vector prevy = strs.Row1();
    C3Vector axis = C3Vector::Cross(prevy, curry);
    if (axis.SquaredMag() < 0.0005f)
        return;
    axis.Normalize();
    const float angle = CMath::ArcCos(C3Vector::Dot(prevy, curry));
    CQuaternion qr(false);
    qr.FromAngleAxis(angle, axis);
    trs.SetQ(qr * trs.Q());
}
}

namespace NRadEngine {
unsigned int CParticleSystem::OnSimulation(float elapsed)
{
    if (elapsed < 1.1920929e-07f)
        return 1;
    random_ = CThreadData<CRandom, 0>::Instance();
    Evolve((unsigned __int64)(elapsed * 1000.0f), 0);
    return 1;
}
}

namespace NRadEngine {
unsigned int CParticleSystem::OnProcessBasics() {
    if (!HasData() || !ValidateCycleData())
        return 0;
    if (pscycl->spawns.Head()) {
        for (CParticleSystem *ss = pscycl->spawns.Head(); ss; ss = static_cast<CParticleSystem *>(ss->Next()))
            ss->OnProcess();
    }
    return 1;
}
}

namespace NRadEngine {
unsigned int CParticleSystem::OnProcess() {
    if (!OnProcessBasics())
        return 0;
    C3Vector diff = strs.Row3() - campos;
    sqdistnc = diff.SquaredMag();
    fadefact = 1.0f;
    return 0;
}
}

namespace NRadEngine {
CParticleSystem::CParticleSystem(const CPresenceInit &init) : CPresence(init) {
    CSimulationData *instance = CEnvData<CSimulationData, 0>::Instance();
    pspool = instance ? instance->CyclePool() : nullptr;
    pad_ = SPad<4>(0);
    popti.speedscale = 1;
    popti.forcesx = 1;
    popti.forcesy = 1;
    popti.forcesz = 1;
    popti.redd = 1;
    popti.greend = 1;
    popti.blued = 1;
    popti.alphad = 1;
    popti.imass = 1;
    popti.scale = 1;
    popti.uvminx = 1;
    popti.uvminy = 1;
    popti.uvmaxx = 1;
    popti.uvmaxy = 1;
    popti.uvscale = 1;
    popti.uvangle = 1;
    popti.unused = 16;
    usebounds = 0;
    canspawn = 0;
    tlcvalid = 0;
    olelapsed = 0.0f;
    lelapsedsq = 0.0f;
    llscale = 0.0f;
    fadefact = 1.0f;
    psinstance = nullptr;
    pscycl = nullptr;
    expansion = 8;
    lelapsed = 0;
    lscale = 1.0f;
    lratio = 1.0f;
    agelifei = 100.0f;
    sillifei = 0.0f;
    introleft = 0.0f;
    ambscale = CImVector::kWhite;
    ovrcoffset = 0.0f;
    ovrscale = 1.0f;
    malpha = 1.0f;
    amask = -1;
    ascale = 1.0f;
    opts.SetFlags(0);
    random_ = CThreadData<CRandom, 0>::Instance();
}
}

namespace NRadEngine {
CParticleSystem::~CParticleSystem() { FullReset(); }
}

namespace NRadEngine {
void CParticleSystem::SetResource(CGParticleSystemInstance *data) {
    FullReset();
    RAD_ASSERT(psinstance == 0);
    RAD_ASSERT(pscycl == 0);
    RAD_ASSERT(pspool != 0);
    psinstance = data;
    if (data) {
        SetUseAmbientScale(Data().UseAmbientLighting());
        for (unsigned int i = 0; i < 5; ++i)
            pst[i] = Data().SignalTransform(i);
    }
}
}

namespace NRadEngine {

void CParticleSystem::EvaluateSubsetIntegration() { opts.SetTo(eUseSubsetIntegration, CanUseSubsetIntegration()); }
}

namespace NRadEngine {
unsigned int CParticleSystem::CanSpawn() const {
    return HasData() && Data().SpawnSystem() && (Data().SpawnAge() > 0.0f || (Data().SpawnOnCollision() && Data().EnableCollision()));
}
}

namespace NRadEngine {
void CParticleSystem::ResetCycleData() {
    RemoveAllParticles(0);
    if (pscycl) {
        RemoveAllSpawns();
        RAD_ASSERT(pspool != 0);
        pspool->Remove(pscycl);
    }
    RAD_ASSERT(pscycl == 0);
    RAD_ASSERT(opts.False(eInitialized));
}
}

namespace NRadEngine {
unsigned int CParticleSystem::ValidateCycleData() {
    if (pscycl)
        return 1;
    RAD_ASSERT(pspool != 0);
    pscycl = pspool->Create(this, expansion);
    if (pscycl == 0)
        return 0;
    RAD_ASSERT(opts.False(eInitialized));
    return 1;
}
}

namespace NRadEngine {
void CParticleSystem::StartCycle(unsigned int reset, unsigned int intro)
{
    if (!psinstance || !prcast_<CParticleSystemResource>(psinstance->resource)->data)
        return;

    if (reset) {
        ResetCycleData();
    } else if (pscycl) {
        pscycl->emitfrc = 0.0f;
        pscycl->emitted = 0.0f;
        pscycl->sil = 0.0f;
        pscycl->age = 0.0f;
    }

    agelifei = sillifei = 0.0f;

    const CParticleSystemData &data = *prcast_<CParticleSystemResource>(psinstance->resource)->data;
    float cycle = data.sscale * ovrscale;
    float ss = CMath::Max(cycle, 0.0001f);
    trs.SetS(C3Vector(ss));
    cycle = data.cycle.Value();
    float silence = data.silence.Value();

    opts.SetTo(0x2u, 0);
    opts.SetTo(0x20u, 0);

    if (intro)
        introleft = data.intro;
    else
        introleft = 0.0f;

    agelifei = cycle > 0.0f ? 1.0f / cycle : 0.0f;
    sillifei = silence > 0.0f ? 1.0f / silence : 0.0f;
}
}

namespace NRadEngine {
void CParticleSystem::RemoveAllParticles(unsigned int optimize) {
    if (!pscycl)
        return;
    pscycl->particles.RemoveAll();
    pscycl->parstates.RemoveAll();
    if (optimize) {
        pscycl->particles.Optimize();
        pscycl->parstates.Optimize();
    }
}
}

namespace NRadEngine {
void CParticleSystem::RemoveAllSpawns() {
    if (!pscycl)
        return;
    while (pscycl->spawns.Head())
        RAD_DELETE(pscycl->spawns.Head());
}
}

namespace NRadEngine {
void CParticleSystem::SetAmbientScale(CImVector scale) {
    ambscale = scale;
    if (pscycl) {
        for (CParticleSystem *ps = pscycl->spawns.head; ps; ps = static_cast<CParticleSystem *>(ps->next))
            ps->SetAmbientScale(scale);
    }
}
}

void NRadEngine::CParticleSystem::EvaluateAttractable(unsigned int) {}

namespace NRadEngine {
void CParticleSystem::ApplyInitialFlipbook(CParticle &p_, CParticleState &vc_)
{
    CRange initialflipbook = prcast_<CParticleSystemResource>(psinstance->resource)->data->initialflipbook;
    float center = (initialflipbook.h - initialflipbook.l) * 0.5f + initialflipbook.l;
    if (center > 0.0f) {
        int startpage = (int)initialflipbook.Value();
        float stepsize = prcast_<CParticleSystemResource>(psinstance->resource)->data->euvmax.x;
        if (startpage != 0 && stepsize < 1.0f) {
            float minu = (float)(startpage - 1) * stepsize;
            float maxu = minu + stepsize;
            p_.uvmin.x = minu;
            vc_.uvmin.x = minu;
            p_.uvmax.x = maxu;
            vc_.uvmax.x = maxu;
        }
    }
}
}

namespace NRadEngine {
unsigned int CParticleSystem::HasData() const { return psinstance && psinstance->HasData(); }

const CParticleSystemData &CParticleSystem::Data() const {
    RAD_ASSERT(psinstance != 0);
    return psinstance->Data();
}
}
