#include "game/r14/r14game/cr14furyphbody.h"
#include "essentials/csymbol64.h"
#include "numerics/c3vector.h"
#include "script/cscriptinstance.h"
#include "gs/cgtexturecache.h"
#include "containers/cmemblock.h"
#include "containers/ctable.h"
#include "numerics/cmath.h"
#include "numerics/ckdop.h"
#include "engine/libs/containers/cstackallocator.h"
#include "engine/libs/numerics/c3lvector.h"
#include "engine/libs/numerics/cgeomath_impl.h"
#include "engine/libs/physics/cphbody.h"
#include "engine/libs/physics/cphgeo.h"
#include "engine/libs/physics/cphparticle.h"
#include "engine/libs/physics/cphzone.h"
#include "engine/libs/physics/phcollision.h"
#include "engine/libs/threading/cthreaddata.h"
#include "engine/libs/containers/csparsegrid.h"
#include "game/r14/r14game/cr14furyphnarrowphase.h"
#include "game/r14/r14game/cr14furyphzone.h"
using namespace NRadEngine;
template <> inline void CKDop<3>::Unite(const CKDop &o) {
    for (unsigned __int64 i = 0; i < 9; ++i) { l[i] = CMath::Min(l[i], o.l[i]); h[i] = CMath::Max(h[i], o.h[i]); }
}

namespace NRadEngine { namespace NRadGame {
void CR14FuryPhBody::Initialize(CR14FuryPhZone *zone_, CPhBody *body) {
    originalzone = &body->ItemZone();
    id = body->Id();
    originalzoneid = id;
    zone = zone_;
    rbounds = 0xffff;
}
}}

::NRadEngine::CPhId NRadEngine::NRadGame::CR14FuryPhBody::Id() { return id; }

namespace NRadEngine { namespace NRadGame {
CKDop<3> CR14FuryPhBody::Hull() const { return dop; }
}}

namespace NRadEngine { namespace NRadGame {
inline CKDop<3> CR14FuryPhBody::Hull_() const { return CGeoMath::Bounds<3>(PRange(), 0.001f); }
}}

namespace NRadEngine { namespace NRadGame {
inline float CR14FuryPhBody::PolarizationK() const { return zone->originalzone->Body(originalzoneid).PolarizationK(); }
CGeoMath::SLerpVectors CR14FuryPhBody::LerpRange(float t) const { return CGeoMath::SLerpVectors(t, QRange(), PRange()); }
}}

namespace NRadEngine {
namespace NRadGame {
void CR14FuryPhBody::MaintainSweptHull()
{
    pdop = Hull_();
    dop = CKDop<3>::Union(qdop, pdop);
}
}
}

namespace NRadEngine { namespace NRadGame {
void CR14FuryPhBody::VoxelizeSweptHull() { VoxelizeBoundsInto(zone->grid, dop, 0); }
}}

namespace NRadEngine {
namespace NRadGame {
void CR14FuryPhBody::VoxelizeBoundsInto(CSparseGrid &grid, const CKDop<3> &tdop, unsigned int fulldop)
{
    if (rbounds == 0xffff)
        rbounds = grid.CreateRecord((unsigned short)(unsigned int)Id(), 0xffff, 0xffff);
    RAD_ASSERT(grid.Record(rbounds).owner == (unsigned short)(unsigned int)Id());
    grid.DeleteTokensOf(rbounds);
    if (fulldop)
        grid.Voxelize(tdop, rbounds);
    else
        grid.Voxelize(tdop.Bounds(), rbounds);
}
}
}

namespace NRadEngine {
namespace NRadGame {
void CR14FuryPhBody::ComputeTriDOP(unsigned __int64 i, unsigned int tag)
{
    RAD_ASSERT(ttridops.Allocated() == Geo().Full().btrisn);
    SPhTriTaggedDOP tagged = ttridops[i];
    const CPhTriangle &tri = Geo().Full().triangles[i];
    const C3Vector &p0p = particleps[tri.p0];
    const C3Vector &p1p = particleps[tri.p1];
    const C3Vector &p2p = particleps[tri.p2];
    const C3Vector &p0q = particleqs[tri.p0];
    const C3Vector &p1q = particleqs[tri.p1];
    const C3Vector &p2q = particleqs[tri.p2];
    C3Vector pp0 = p0p;
    C3Vector pp1 = p1p;
    C3Vector pp2 = p2p;
    tagged.dop = CKDop<3>(pp0);
    tagged.dop.Unite(pp1);
    tagged.dop.Unite(pp2);
    if (tag & 0x80000000) {
        tagged.dop.Unite(p0q);
        tagged.dop.Unite(p1q);
        tagged.dop.Unite(p2q);
        tagged.f.c = (p0q + p1q + p2q) * 0.33333f;
        tagged.t.c = (pp0 + pp1 + pp2) * 0.33333f;
        float d0 = (p0q - tagged.f.c).SquaredMag();
        float d1 = (p1q - tagged.f.c).SquaredMag();
        float d2 = (p2q - tagged.f.c).SquaredMag();
        tagged.f.r = CMath::Sqrt(CMath::Max(d0, d1, d2));
        d0 = (pp0 - tagged.t.c).SquaredMag();
        d1 = (pp1 - tagged.t.c).SquaredMag();
        d2 = (pp2 - tagged.t.c).SquaredMag();
        tagged.t.r = CMath::Sqrt(CMath::Max(d0, d1, d2));
    }
    tagged.dop.Stretch(0.0001f);
    RAD_ASSERT(tagged.dop.Valid());
    RAD_ASSERT(tagged.dop.Intersects(pp0));
    RAD_ASSERT(tagged.dop.Intersects(pp1));
    RAD_ASSERT(tagged.dop.Intersects(pp2));
    if (tag & 0x80000000) {
        RAD_ASSERT(tagged.dop.Intersects(p0q));
        RAD_ASSERT(tagged.dop.Intersects(p1q));
        RAD_ASSERT(tagged.dop.Intersects(p2q));
    }
    tagged.tag = tag;
    ttridops[i] = tagged;
}
}
}

namespace NRadEngine {
namespace NRadGame {
void CR14FuryPhBody::ComputeParDOP(unsigned __int64 i, unsigned int tag)
{
    RAD_ASSERT(tpardops.Allocated() == Geo().BPartCount());
    SPhFeaTaggedDOP &tagged = tpardops[i];
    const C3Vector &parp = particleps[i];
    const C3Vector &parq = particleqs[i];
    C3Vector pp = parp;
    tagged.dop = CKDop<3>(pp);
    if (tag & 0x80000000)
        tagged.dop.Unite(parq);
    tagged.dop.Stretch(0.0001f);
    RAD_ASSERT(tagged.dop.Valid());
    tagged.tag = tag;
}
}
}

namespace NRadEngine {
namespace NRadGame {
void CR14FuryPhBody::ComputeEdgDOP(unsigned __int64 i, unsigned int tag)
{
    RAD_ASSERT(tedgdops.Allocated() == Geo().Full().bedgesn);
    SPhFeaTaggedDOP &tagged = tedgdops[i];
    const CPhEdge &edge = Geo().Full().edges[i];
    const C3Vector &p0p = particleps[edge.p0];
    const C3Vector &p1p = particleps[edge.p1];
    const C3Vector &p0q = particleqs[edge.p0];
    const C3Vector &p1q = particleqs[edge.p1];
    C3Vector pp0 = p0p;
    C3Vector pp1 = p1p;
    tagged.dop = CKDop<3>(pp0);
    tagged.dop.Unite(pp1);
    if (tag & 0x80000000) {
        tagged.dop.Unite(p0q);
        tagged.dop.Unite(p1q);
    }
    tagged.dop.Stretch(0.0001f);
    RAD_ASSERT(tagged.dop.Valid());
    tagged.tag = tag;
}
}
}

namespace NRadEngine { namespace NRadGame {
const CPhGeo &CR14FuryPhBody::Geo() const { return originalzone->Body(originalzoneid).Geo(); }
}}

namespace NRadEngine {
namespace NRadGame {
void SR14FuryPhDeltaParms::Construct(CR14FuryPhZone *z, const CR14FuryPhCtCollision &coll)
{
    zone = z;
    toc = INFINITY;
    pbody = &zone->Body(coll.bp);
    tbody = &zone->Body(coll.bt);
    tri = &tbody->Geo().Full().triangles[coll.t];
    tid = coll.t;
    pid = coll.p;
    dq = CPlane(tbody->particleqs[tri->p0], tbody->particleqs[tri->p1], tbody->particleqs[tri->p2]).DistSigned(pbody->particleqs[coll.p]);
    cstatic = 0;
    ptx = &pbody->pclextras[coll.p];
    t0x = &tbody->pclextras[tri->p0];
    t1x = &tbody->pclextras[tri->p1];
    t2x = &tbody->pclextras[tri->p2];
    ivp = pbody->pvelvects[coll.p];
    ivt0 = C3Vector(0.0f);
    ivt1 = C3Vector(0.0f);
    ivt2 = C3Vector(0.0f);
    const unsigned int tag = zone->originalzone->PTag();
    ptx->ptag = tag;
    t0x->ptag = t1x->ptag = t2x->ptag = tag;
    const CPhBody &originalpbody = zone->originalzone->Body(pbody->originalzoneid);
    const CPhBody &originaltbody = zone->originalzone->Body(tbody->originalzoneid);
    mp_ = originalpbody.InverseMass();
    mt_ = originaltbody.InverseMass();
    mp_ *= originalpbody.Priority() <= originaltbody.Priority() ? 1 : 0;
    mt_ *= originaltbody.Priority() <= originalpbody.Priority() ? 1 : 0;
    RAD_ASSERT(mp_ + mt_ > 0.0f);
    foundatoc = 0;
    ftoc = INFINITY;
    avgsum = 0.0f;
    avgpoc = avgnrm = avgclv = C3Vector(0.0f);
}
}
}

namespace NRadEngine {
namespace NRadGame {
void SR14FuryPhEdgeDeltaParms::Construct(CR14FuryPhZone *z, const CR14FuryPhCtEdgeCollision &coll)
{
    zone = z;
    toc = INFINITY;
    ebody = &zone->Body(coll.be);
    fbody = &zone->Body(coll.bf);
    const SPhGeoFull &egeof = ebody->Geo().Full();
    const SPhGeoFull &fgeof = fbody->Geo().Full();
    eedge = &egeof.edges[coll.e];
    fedge = &fgeof.edges[coll.f];
    RAD_ASSERT(eedge->t0 != 0xffffffff);
    RAD_ASSERT(fedge->t0 != 0xffffffff);
    etri0 = &egeof.triangles[eedge->t0];
    etri1 = eedge->t1 != 0xffffffff ? &egeof.triangles[eedge->t1] : 0;
    ftri0 = &fgeof.triangles[fedge->t0];
    ftri1 = fedge->t1 != 0xffffffff ? &fgeof.triangles[fedge->t1] : 0;
    ep0x = &ebody->pclextras[eedge->p0];
    ep1x = &ebody->pclextras[eedge->p1];
    fp0x = &fbody->pclextras[fedge->p0];
    fp1x = &fbody->pclextras[fedge->p1];
    ive0 = ebody->pvelvects[eedge->p0];
    ive1 = ebody->pvelvects[eedge->p1];
    ivf0 = fbody->pvelvects[fedge->p0];
    ivf1 = fbody->pvelvects[fedge->p1];
    const unsigned int tag = zone->originalzone->PTag();
    ep0x->ptag = ep1x->ptag = tag;
    fp0x->ptag = fp1x->ptag = tag;
    const CPhBody &originalebody = zone->originalzone->Body(ebody->originalzoneid);
    const CPhBody &originalfbody = zone->originalzone->Body(fbody->originalzoneid);
    me_ = originalebody.InverseMass();
    mf_ = originalfbody.InverseMass();
    me_ *= originalebody.Priority() <= originalfbody.Priority() ? 1 : 0;
    mf_ *= originalfbody.Priority() <= originalebody.Priority() ? 1 : 0;
    RAD_ASSERT(me_ + mf_ > 0.0f);
    foundatoc = 0;
    ftoc = INFINITY;
    avgsum = 0.0f;
    avgpoc = avgnrm = avgclv = C3Vector(0.0f);
}
}
}
namespace NRadEngine { namespace NRadGame {
float CR14FuryPhBody::EvaluateCollision(SR14FuryPhDeltaParms &p) {
    if (!CollidedDynamic(p))
        return HUGE_VALF;
    p.foundatoc = 1;
    return p.toc;
}
}}
namespace NRadEngine { namespace NRadGame {
float CR14FuryPhBody::EvaluateCollision(SR14FuryPhEdgeDeltaParms &p) {
    if (!Collided(p))
        return HUGE_VALF;
    p.foundatoc = 1;
    return p.toc;
}
}}

namespace NRadEngine {
namespace NRadGame {
unsigned int CR14FuryPhBody::CollidedDynamic(SR14FuryPhDeltaParms &p)
{
    SPhSearchParms s(p.pbody->particleps[p.pid], p.tbody->particleps[p.tri->p0],
                     p.tbody->particleps[p.tri->p1], p.tbody->particleps[p.tri->p2],
                     p.pbody->particleqs[p.pid], p.tbody->particleqs[p.tri->p0],
                     p.tbody->particleqs[p.tri->p1], p.tbody->particleqs[p.tri->p2]);
    s.TimesOfCoplanarity();
    const double end = p.zone->originalzone->TimeRatioInv();
    for (unsigned __int64 i = 0; i < 3; ++i) {
        if (s.r[i] >= end)
            break;
        if (p.Collision(s.r[i]))
            return 1;
    }
    return p.Collision(end);
}
}
}

namespace NRadEngine {
namespace NRadGame {
unsigned int CR14FuryPhBody::Collided(SR14FuryPhEdgeDeltaParms &p)
{
    SPhSearchParms s(p.ebody->particleps[p.eedge->p0], p.ebody->particleps[p.eedge->p1],
                     p.fbody->particleps[p.fedge->p0], p.fbody->particleps[p.fedge->p1],
                     p.ebody->particleqs[p.eedge->p0], p.ebody->particleqs[p.eedge->p1],
                     p.fbody->particleqs[p.fedge->p0], p.fbody->particleqs[p.fedge->p1]);
    s.TimesOfCoplanarity();
    const double end = p.zone->originalzone->TimeRatioInv();
    for (unsigned __int64 i = 0; i < 3; ++i) {
        if (s.r[i] >= end)
            break;
        if (p.Collision(s.r[i]))
            return 1;
    }
    return p.Collision(end);
}
}
}
namespace NRadEngine { namespace NRadGame {
void CR14FuryPhBody::ProjectCollision(SR14FuryPhDeltaParms &p, CR14FuryPhCtCollision &) {
    p.PrepareResolutionData();
    p.Resolve();
    p.RecordCollision();
}
}}
namespace NRadEngine { namespace NRadGame {
void CR14FuryPhBody::ProjectCollision(SR14FuryPhEdgeDeltaParms &p, CR14FuryPhCtEdgeCollision &) {
    p.PrepareResolutionData();
    p.Resolve();
    p.RecordCollision();
}
}}

namespace NRadEngine {
namespace NRadGame {
float CR14FuryPhBody::StepImpulseRotWeight(float toc, const C3Vector &poc, const C3Vector &nrm, float invmass, C33Matrix &iit_)
{
    const C3Vector com = comq + (comp - comq) * toc;
    if (PolarizationK() < 1.0f) {
        C33lMatrix it, iit;
        CGeoMath::InertiaTensorParticle(it, com, LerpRange(toc));
        if (CGeoMath::InverseTensor(iit, it))
            iit_ = iit.To33Matrix();
        else
            iit_.Zero();
    } else {
        iit_.Zero();
    }
    const C3Vector c = C3Vector::Cross(poc - com, nrm);
    return c.Dot(c * iit_ * invmass);
}
}
}

namespace NRadEngine { namespace NRadGame {
void CR14FuryPhBody::ApplyStepImpulse(const C3Vector &pos, const C3Vector &dv, float t, float dt, unsigned int tag, const C33Matrix &tensor,
                                      const C3Vector &offset)
{
    const unsigned __int64 used = particleps.Used();
    const C3Vector vel = comp - comq;
    const C3Vector com = comq + vel * t;
    const float k = 1.0f - PolarizationK();
    const C3Vector avel = C3Vector::Cross(pos - com, dv) * tensor * k;
    for (unsigned __int64 i = 0; i < used; ++i) {
        C3Vector &p = particleps[i];
        const C3Vector &q = particleqs[i];
        CPhParticleX &px = pclextras[i];
        const C3Vector pv = p - q;
        const C3Vector pp = q + pv * t;
        const C3Vector v = pv + dv + C3Vector::Cross(avel, pp - com);
        p = pp + offset + v * dt;
        px.ptag = tag;
    }
    comp = com + (vel + dv) * dt;
}
}}

namespace NRadEngine {
namespace NRadGame {
float SR14FuryPhDeltaParms::LowestTimeBound(unsigned int tag) const
{
    float t = INFINITY;
    if (!psoft) {
        if (pbody->rctag_ == tag && t > pbody->rcrft_)
            t = pbody->rcrft_;
    } else {
        if (ptx->rtag == tag && t > ptx->crft)
            t = ptx->crft;
    }
    if (!tsoft) {
        if (tbody->rctag_ == tag && t > tbody->rcrft_)
            t = tbody->rcrft_;
    } else {
        if (t0x->rtag == tag && t > t0x->crft)
            t = t0x->crft;
        if (t1x->rtag == tag && t > t1x->crft)
            t = t1x->crft;
        if (t2x->rtag == tag && t > t2x->crft)
            t = t2x->crft;
    }
    return t;
}
}
}

namespace NRadEngine {
namespace NRadGame {
float SR14FuryPhEdgeDeltaParms::LowestTimeBound(unsigned int tag) const
{
    float t = INFINITY;
    if (!esoft) {
        if (ebody->rctag_ == tag && t > ebody->rcrft_)
            t = ebody->rcrft_;
    } else {
        if (ep0x->rtag == tag && t > ep0x->crft)
            t = ep0x->crft;
        if (ep1x->rtag == tag && t > ep1x->crft)
            t = ep1x->crft;
    }
    if (!fsoft) {
        if (fbody->rctag_ == tag && t > fbody->rcrft_)
            t = fbody->rcrft_;
    } else {
        if (fp0x->rtag == tag && t > fp0x->crft)
            t = fp0x->crft;
        if (fp1x->rtag == tag && t > fp1x->crft)
            t = fp1x->crft;
    }
    return t;
}
}
}

namespace NRadEngine {
namespace NRadGame {
unsigned int SR14FuryPhDeltaParms::Collision(double t)
{
    RAD_ASSERT(t >= 0.0 && t <= 1.0);
    toc = (float)t;
    const C3lVector ptq(pbody->particleqs[pid]);
    const C3lVector t0q(tbody->particleqs[tri->p0]);
    const C3lVector t1q(tbody->particleqs[tri->p1]);
    const C3lVector t2q(tbody->particleqs[tri->p2]);
    const C3lVector ptv_ = C3lVector(pbody->particleps[pid]) - ptq;
    const C3lVector t0v_ = C3lVector(tbody->particleps[tri->p0]) - t0q;
    const C3lVector t1v_ = C3lVector(tbody->particleps[tri->p1]) - t1q;
    const C3lVector t2v_ = C3lVector(tbody->particleps[tri->p2]) - t2q;
    ptv = ptv_.To3Vector();
    t0v = t0v_.To3Vector();
    t1v = t1v_.To3Vector();
    t2v = t2v_.To3Vector();
    poc = (ptq + ptv_ * t).To3Vector();
    tt0 = (t0q + t0v_ * t).To3Vector();
    tt1 = (t1q + t1v_ * t).To3Vector();
    tt2 = (t2q + t2v_ * t).To3Vector();
    C3lVector planen_(0.0);
    double planed_;
    planen_ = C3lVector::Cross(C3lVector(tt1 - tt0), C3lVector(tt2 - tt0));
    const double mag2 = planen_.SquaredMag();
    if (CMath::FuzzyCmpEQ(mag2, 0.0, 2.2204460492503131e-16))
        return 0;
    planen_ *= CMath::InvSqrt(mag2);
    planed_ = C3lVector::Dot(planen_, C3lVector(tt0));
    psoft = 1;
    tsoft = 1;
    cplane.n = planen_.To3Vector();
    cplane.d = (float)planed_;
    if (CMath::Abs(cplane.Dist(poc)) >= 1e-4f)
        return 0;
    ponp = cplane.Projection(poc);
    nrm = cplane.n;
    return CGeoMath::PointInTriangleL(ponp, tt0, tt1, tt2);
}
}
}

namespace NRadEngine {
namespace NRadGame {
void SR14FuryPhDeltaParms::PrepareResolutionData()
{
    CGeoMath::Barycentrics(ponp, tt0, tt1, tt2, u, v, w);
    rvel = ClosingVelocity();
    if (C3Vector::Dot(nrm, rvel) > 0.0f)
        nrm = -nrm;
    mp = mp_;
    mt = mt_;
    if (psoft != tsoft) {
        if (psoft)
            mp *= pbody->particleps.Used();
        else
            mt *= tbody->particleps.Used();
    }
    sws = 0.0f;
    swr = 0.0f;
    if (mp != 0.0f) {
        const float wt = mp;
        sws += wt;
        if (psoft) {
            swr += wt;
        } else {
            swr += mp;
            swr += pbody->StepImpulseRotWeight(toc, poc, nrm, mp, piit);
        }
    }
    if (mt != 0.0f) {
        const float wt = (u * u + v * v + w * w) * mt;
        sws += wt;
        if (tsoft) {
            swr += wt;
        } else {
            swr += mt;
            swr += tbody->StepImpulseRotWeight(toc, poc, nrm, mt, tiit);
        }
    }
}
}
}

namespace NRadEngine {
namespace NRadGame {
void SR14FuryPhDeltaParms::Resolve()
{
    const unsigned int ptag = zone->PTag();
    float rvdotn;
    C3Vector tvel(false);
    float tvlen;
    Tangential(rvel, nrm, rvdotn, tvel, tvlen);
    const float ss = rvdotn / sws;
    const float sr = rvdotn / swr;
    float sf;
    float df;
    sf = df = 0.0f;
    if (tvlen < sf)
        df = tvlen;
    float fs = CMath::Min(df, tvlen) / sws;
    float fr = CMath::Min(df, tvlen) / swr;
    const float tratio = zone->originalzone->TimeRatio();
    const float tratio_ = zone->originalzone->TimeRatioInv();
    const float toc_ = tratio_ - toc;
    const C3Vector sbias = ResolutionBias(nrm);
    const C3Vector impulses = ss * nrm + fs * tvel;
    const C3Vector impulser = sr * nrm + fr * tvel;
    const float impmag = -(rvdotn * toc_ * (zone->originalzone->SubstepCurrentElapsedsInv() / zone->originalzone->TimeScale()));
    avgpoc += poc * impmag;
    avgnrm += nrm * impmag;
    avgclv += InitialClosingVelocity() * impmag;
    avgsum += impmag;
    if (0.0f < mp) {
        const C3Vector imps = -impulses * mp;
        const C3Vector soft0 = poc + (ptv + imps) * toc_ + sbias;
        if (psoft) {
            pbody->particleps[pid] = CMath::Lerp(tratio, pbody->particleqs[pid], soft0);
            ptx->ptag = ptag;
        } else {
            const C3Vector impr = -impulser * mp;
            const unsigned __int64 nparts = pbody->particleps.Used();
            CStackAllocator *alloc = CThreadData<CStackAllocator, 0>::Instance();
            C3Vector *softres = (C3Vector *)alloc->DirectAlloc(nparts * sizeof(C3Vector), 0);
            for (unsigned __int64 i = 0; i < nparts; ++i)
                softres[i] = pbody->particleps[i];
            softres[pid] = soft0;
            pbody->ApplyStepImpulse(poc, impr, toc, toc_, ptag, piit, sbias);
            for (unsigned __int64 i = 0; i < nparts; ++i) {
                C3Vector &p = pbody->particleps[i];
                p = CMath::Lerp(tratio, pbody->particleqs[i], CMath::Lerp(0.0f, softres[i], p));
            }
            alloc->DirectFree((const char *)softres, 0);
        }
    }
    if (0.0f < mt) {
        const C3Vector imps = impulses * mt;
        const C3Vector vel0 = t0v + imps * u;
        const C3Vector vel1 = t1v + imps * v;
        const C3Vector vel2 = t2v + imps * w;
        const C3Vector soft0 = tt0 - sbias + vel0 * toc_;
        const C3Vector soft1 = tt1 - sbias + vel1 * toc_;
        const C3Vector soft2 = tt2 - sbias + vel2 * toc_;
        if (tsoft) {
            tbody->particleps[tri->p0] = CMath::Lerp(tratio, tbody->particleqs[tri->p0], soft0);
            tbody->particleps[tri->p1] = CMath::Lerp(tratio, tbody->particleqs[tri->p1], soft1);
            tbody->particleps[tri->p2] = CMath::Lerp(tratio, tbody->particleqs[tri->p2], soft2);
            t0x->ptag = t1x->ptag = t2x->ptag = ptag;
        } else {
            const C3Vector impr = impulser * mt;
            const unsigned __int64 nparts = tbody->particleps.Used();
            CStackAllocator *alloc = CThreadData<CStackAllocator, 0>::Instance();
            C3Vector *softres = (C3Vector *)alloc->DirectAlloc(nparts * sizeof(C3Vector), 0);
            for (unsigned __int64 i = 0; i < nparts; ++i)
                softres[i] = tbody->particleps[i];
            const CPhTriangle &tri = tbody->Geo().Full().triangles[tid];
            softres[tri.p0] = soft0;
            softres[tri.p1] = soft1;
            softres[tri.p2] = soft2;
            tbody->ApplyStepImpulse(poc, impr, toc, toc_, ptag, tiit, -sbias);
            for (unsigned __int64 i = 0; i < nparts; ++i) {
                C3Vector &p = tbody->particleps[i];
                p = CMath::Lerp(tratio, tbody->particleqs[i], CMath::Lerp(0.0f, softres[i], p));
            }
            alloc->DirectFree((const char *)softres, 0);
        }
    }
}
}
}

namespace NRadEngine {
namespace NRadGame {
unsigned int SR14FuryPhEdgeDeltaParms::Collision(double t)
{
    RAD_ASSERT(t >= 0.0 && t <= 1.0);
    toc = (float)t;
    const C3lVector e0q(ebody->particleqs[eedge->p0]);
    const C3lVector e1q(ebody->particleqs[eedge->p1]);
    const C3lVector f0q(fbody->particleqs[fedge->p0]);
    const C3lVector f1q(fbody->particleqs[fedge->p1]);
    const C3lVector e0vl = C3lVector(ebody->particleps[eedge->p0]) - e0q;
    const C3lVector e1vl = C3lVector(ebody->particleps[eedge->p1]) - e1q;
    const C3lVector f0vl = C3lVector(fbody->particleps[fedge->p0]) - f0q;
    const C3lVector f1vl = C3lVector(fbody->particleps[fedge->p1]) - f1q;
    e0v = e0vl.To3Vector();
    e1v = e1vl.To3Vector();
    f0v = f0vl.To3Vector();
    f1v = f1vl.To3Vector();
    ee0 = (e0q + e0vl * t).To3Vector();
    ee1 = (e1q + e1vl * t).To3Vector();
    ff0 = (f0q + f0vl * t).To3Vector();
    ff1 = (f1q + f1vl * t).To3Vector();
    fsoft = 1;
    esoft = 1;
    CGeoMath::ClosestPointsOnSegments(ee0, ee1, ff0, ff1, ep, fp, ew, fw);
    const float dist = (fp - ep).Mag();
    return dist < 1e-4f ? 1 : 0;
}
}
}

namespace NRadEngine {
namespace NRadGame {
void SR14FuryPhEdgeDeltaParms::PrepareResolutionData()
{
    ComputeSeparationNormal();
    rvel = ClosingVelocity();
    poc = (fp + ep) * 0.5f;
    if (C3Vector::Dot(nrm, rvel) > 0.0f)
        nrm = -nrm;
    else if (nrm == C3Vector(0.0f) && rvel.Mag() > 1.1920929e-07f)
        nrm = -rvel.Normalized();
    me = me_;
    mf = mf_;
    if (esoft != fsoft) {
        if (esoft)
            me *= ebody->particleps.Used();
        else
            mf *= fbody->particleps.Used();
    }
    swr = 0.0f;
    sws = 0.0f;
    if (me != 0.0f) {
        const float ew_ = 1.0f - ew;
        const float wt = (ew_ * ew_ + ew * ew) * me;
        sws += wt;
        if (esoft) {
            swr += wt;
        } else {
            swr += me;
            swr += ebody->StepImpulseRotWeight(toc, poc, nrm, me, eiit);
        }
    }
    if (mf != 0.0f) {
        const float fw_ = 1.0f - fw;
        const float wt = (fw_ * fw_ + fw * fw) * mf;
        sws += wt;
        if (fsoft) {
            swr += wt;
        } else {
            swr += mf;
            swr += fbody->StepImpulseRotWeight(toc, poc, nrm, mf, fiit);
        }
    }
}
}
}

namespace NRadEngine { namespace NRadGame {
void SR14FuryPhEdgeDeltaParms::Resolve()
{
    const unsigned int ptag = zone->PTag();
    float rvdotn;
    C3Vector tvel(false);
    float tvlen;
    Tangential(rvel, nrm, rvdotn, tvel, tvlen);
    const float ss = rvdotn / sws;
    const float sr = rvdotn / swr;
    float sf;
    float df;
    sf = df = 0.0f;
    float fs = CMath::Min(df, tvlen) / sws;
    float fr = CMath::Min(df, tvlen) / swr;
    const float tratio = zone->originalzone->TimeRatio();
    const float tratio_ = zone->originalzone->TimeRatioInv();
    const float toc_ = tratio_ - toc;
    const C3Vector sbias = ResolutionBias(nrm);
    const C3Vector impulses = ss * nrm + fs * tvel;
    const C3Vector impulser = sr * nrm + fr * tvel;
    const float impmag = -(rvdotn * toc_ * (zone->originalzone->SubstepCurrentElapsedsInv() / zone->originalzone->TimeScale()));
    avgpoc += poc * impmag;
    avgnrm += nrm * impmag;
    avgclv += InitialClosingVelocity() * impmag;
    avgsum += impmag;
    if (0.0f < me) {
        const C3Vector imps = -impulses * me;
        const float ew_ = 1.0f - ew;
        const C3Vector vel0 = e0v + imps * ew_;
        const C3Vector vel1 = e1v + imps * ew;
        const C3Vector soft0 = ee0 + sbias + vel0 * toc_;
        const C3Vector soft1 = ee1 + sbias + vel1 * toc_;
        if (esoft) {
            ebody->particleps[eedge->p0] = CMath::Lerp(tratio, ebody->particleqs[eedge->p0], soft0);
            ebody->particleps[eedge->p1] = CMath::Lerp(tratio, ebody->particleqs[eedge->p1], soft1);
            ep0x->ptag = ep1x->ptag = ptag;
        } else {
            const C3Vector impr = -impulser * me;
            const unsigned __int64 nparts = ebody->particleps.Used();
            CStackAllocator *alloc = CThreadData<CStackAllocator, 0>::Instance();
            C3Vector *softres = (C3Vector *)alloc->DirectAlloc(nparts * sizeof(C3Vector), 0);
            for (unsigned __int64 i = 0; i < nparts; ++i)
                softres[i] = ebody->particleps[i];
            const CPhEdge &edge = *eedge;
            softres[edge.p0] = soft0;
            softres[edge.p1] = soft1;
            ebody->ApplyStepImpulse(poc, impr, toc, toc_, ptag, eiit, sbias);
            for (unsigned __int64 i = 0; i < nparts; ++i) {
                C3Vector &p = ebody->particleps[i];
                p = CMath::Lerp(tratio, ebody->particleqs[i], CMath::Lerp(0.0f, softres[i], p));
            }
            alloc->DirectFree((const char *)softres, 0);
        }
    }
    if (0.0f < mf) {
        const C3Vector imps = impulses * mf;
        const float fw_ = 1.0f - fw;
        const C3Vector vel0 = f0v + imps * fw_;
        const C3Vector vel1 = f1v + imps * fw;
        const C3Vector soft0 = ff0 - sbias + vel0 * toc_;
        const C3Vector soft1 = ff1 - sbias + vel1 * toc_;
        if (fsoft) {
            fbody->particleps[fedge->p0] = CMath::Lerp(tratio, fbody->particleqs[fedge->p0], soft0);
            fbody->particleps[fedge->p1] = CMath::Lerp(tratio, fbody->particleqs[fedge->p1], soft1);
            fp0x->ptag = fp1x->ptag = ptag;
        } else {
            const C3Vector impr = impulser * mf;
            const unsigned __int64 nparts = fbody->particleps.Used();
            CStackAllocator *alloc = CThreadData<CStackAllocator, 0>::Instance();
            C3Vector *softres = (C3Vector *)alloc->DirectAlloc(nparts * sizeof(C3Vector), 0);
            for (unsigned __int64 i = 0; i < nparts; ++i)
                softres[i] = fbody->particleps[i];
            const CPhEdge &edge = *fedge;
            softres[edge.p0] = soft0;
            softres[edge.p1] = soft1;
            fbody->ApplyStepImpulse(poc, impr, toc, toc_, ptag, fiit, -sbias);
            for (unsigned __int64 i = 0; i < nparts; ++i) {
                C3Vector &p = fbody->particleps[i];
                p = CMath::Lerp(tratio, fbody->particleqs[i], CMath::Lerp(0.0f, softres[i], p));
            }
            alloc->DirectFree((const char *)softres, 0);
        }
    }
}
}}

namespace NRadEngine {
namespace NRadGame {
void SR14FuryPhEdgeDeltaParms::ComputeSeparationNormal()
{
    nrm = C3Vector::Cross(ee1 - ee0, ff1 - ff0);
    const float mag = nrm.Mag();
    if (mag > 1e-5f)
        nrm /= mag;
    else
        nrm = C3Vector(0.0f);
}
}
}

namespace NRadEngine {
template void CKDop<3>::Unite(const CKDop<3> &);
}
