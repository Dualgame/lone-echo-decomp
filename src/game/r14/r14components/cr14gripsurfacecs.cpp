#include "engine/libs/gs/cgresourcetracker.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgcomputelighting.h"
#include "engine/libs/gs/compute/cgautoexposurecs.h"
#include "engine/libs/properties/cpropertylist.h"
#include "engine/libs/nodes/clevel.h"
#include "game/r14/r14utils/cr14damagetypes.h"
#include "game/r14/r14components/cr14gripsurfacecs.h"
#include "components/ccomponentsystem.h"
#include "engine/libs/containers/cset.h"
#include "engine/libs/containers/csimplequeue.h"
#include "engine/libs/containers/cstackallocator.h"
#include "engine/libs/threading/cthreaddata.h"
#include "engine/libs/game/cncagamespace.h"
#include "engine/libs/numerics/cgeomath.h"
#include "engine/libs/numerics/cmath.h"
#include "engine/libs/numerics/cray.h"
#include "engine/libs/physics/cphbody.h"
#include "engine/libs/physics/cphgeo.h"
#include "game/r14/r14data/sr14meshhit.h"
#include "game/r14/r14prencasystems/cr14touchinteractquery.h"
#include <float.h>
#include "engine/libs/numerics/cgeomath_impl.h"

namespace NRadEngine {
namespace NRadGame {

CR14GripSurfaceCS::CR14GripSurfaceCS(const CComponentSystemInit &init)
    : CComponentSystem(init)
    , data(nullptr)
    , components()
{
}

}
}

namespace NRadEngine { namespace NRadGame {
CR14GripSurfaceCS::~CR14GripSurfaceCS() {}
}}

namespace NRadEngine {
namespace NRadGame {

int CR14GripSurfaceCS::Initialize()
{
    int erval = CComponentSystem::Initialize();
    if (erval == 0)
        erval = InitializeComponentsFromData(data, components, &CR14GripSurfaceCS::InitGripSurfaceCI, 0);
    return erval;
}

}
}

namespace NRadEngine { namespace NRadGame {
int CR14GripSurfaceCS::Shutdown() {
    components.Shutdown();
    data = nullptr;
    return CComponentSystem::Shutdown();
}
}}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14GripSurfaceCS::FindClosestBox(const C3Vector &point, const C3Vector &normal, COBB &boxout, float &boxdistout) {
    boxdistout = FLT_MAX;
    for (unsigned __int64 i = 0; i < components.numenabled; ++i) {
        const SR14GripSurfaceCI &comp = components.entries[i];
        const CTable<COBB> &boxes = data->datatable[comp.dataidx].boxes;
        for (unsigned __int64 boxidx = 0; boxidx < boxes.Used(); ++boxidx) {
            const C3Vector closestpt = boxes[boxidx].PointClosestTo(point);
            const float dist = (closestpt - point).Mag();
            if (dist < boxdistout) {
                boxout = boxes[boxidx];
                boxdistout = dist;
            }
        }
    }
    return boxdistout < FLT_MAX;
}
}}
namespace NRadEngine {
extern const unsigned __int64 kEnableGenericGrabAnims;
extern const unsigned __int64 kSearchGripSurfaceMetaData;
extern const unsigned __int64 kSearchForSurfaceNormal;
extern const float kMaxSurfaceSearchDist;
extern const float kMaxEdgeSearchDist;
extern const float kGripSurfaceRayLength;
extern const float kGripSurfaceRayOffset;
namespace NRadGame {
void CR14GripSurfaceCS::EstimateSurface(const SR14GripSurfaceQuery &query, SR14GripSurfaceEstimate &estimate)
{
    CncaGameSpace::MT *gs = (CncaGameSpace::MT *)query.gs;
    estimate.planepoint = query.colpt;
    estimate.planenormal = query.colnml;
    estimate.planenormal.Normalize();
    estimate.surfacetype = 1;
    estimate.samplept.type = CPhSamplePoint::eInvalid;
    if (query.bodytgt.ResolveBody()) {
        estimate.bodytarget = query.bodytgt;
        estimate.samplept = query.samplept;
    } else {
        estimate.bodytarget = CPhTarget();
    }
    if (!kEnableGenericGrabAnims)
        return;
    if (kSearchGripSurfaceMetaData) {
        CMemParmsT<unsigned __int64> mparms(gs->NumGameSpaces(), 0, CThreadData<CStackAllocator, 0>::Instance());
        CTable<CR14GripSurfaceCS::MT *> cslist(mparms);
        gs->GlobalFindComponentSystemMT<CR14GripSurfaceCS>(&cslist);
        float closestdist = 3.402823466e+38f;
        for (unsigned __int64 i = 0, iused = cslist.Used(); i < iused; ++i) {
            COBB box;
            float boxdist = 3.402823466e+38f;
            unsigned int found = cslist[i]->FindClosestBox(estimate.planepoint, estimate.planenormal, box, boxdist);
            if (found && boxdist < closestdist && boxdist < 0.0250000004f) {
                estimate.surfacetype = 0;
                estimate.box = box;
            }
        }
    }
    if (kSearchForSurfaceNormal && estimate.surfacetype == 1) {
        CRay ray(estimate.planepoint + estimate.planenormal * kGripSurfaceRayOffset, estimate.planenormal * -1.0f * kGripSurfaceRayLength);
        CPhId ignoreid(0xffffffff);
        C3Vector colpt(0.0f);
        C3Vector colnml(0.0f);
        CPhTarget bodytgt;
        CPhSamplePoint samplept;
        unsigned int intersected = query.bodytgt.ResolveBody() ? 1 : 0;
        if (!intersected) {
            float outt = 3.402823466e+38f;
            SMeshHit rayresult;
            intersected = CR14TouchInteractQuery::RayQueryDynamic((CncaGameSpace::MT *)query.gs, ray, ignoreid, rayresult, outt);
            colpt = rayresult.phhitresult.colpt;
            colnml = rayresult.phhitresult.colnml;
            if (intersected) {
                CPhBody *hitbody = rayresult.phhitresult.phtarget.ResolveBody();
                colpt = hitbody->SamplePointToLoc(rayresult.phhitresult.smplept);
                colnml = hitbody->SamplePointToNorm(rayresult.phhitresult.smplept);
            }
            bodytgt = rayresult.phhitresult.phtarget;
            samplept = rayresult.phhitresult.smplept;
        } else {
            colpt = query.colpt;
            colnml = query.colnml;
            bodytgt = query.bodytgt;
            samplept = query.samplept;
        }
        CPhBody *contactbody = bodytgt.ResolveBody();
        if (intersected && contactbody) {
            C3Vector palmdir(1.0f, 0.0f, 0.0f);
            if (query.leftarm)
                palmdir.x *= -1.0f;
            palmdir = palmdir * query.handtrans.R();
            estimate.planepoint = colpt;
            estimate.planenormal = colnml.Normalized();
            estimate.surfacetype = 1;
            estimate.bodytarget = contactbody->Target();
            estimate.samplept = samplept;
            C3Vector searchorigin = query.colpt;
            float bestdot = -1.00000191f;
            CPhSamplePoint &startpt = estimate.samplept;
            const unsigned int samplepttype = startpt.type;
            if (samplepttype == CPhSamplePoint::eTriangle) {
                unsigned __int64 maxvisited = 10;
                CStackAllocator *allocator = CThreadData<CStackAllocator, 0>::Instance();
                CSimpleQueue<unsigned int> openlist;
                openlist.Init(maxvisited + 1, 0, allocator);
                CMemParmsT<unsigned __int64> mparms(maxvisited, 0, allocator);
                CSet<unsigned int, CTable> visitqueued(mparms);
                openlist.Enqueue(startpt.feature);
                visitqueued.Add(startpt.feature);
                unsigned int numvisited = 0;
                unsigned int curtri;
                while (openlist.Dequeue(curtri) && numvisited < maxvisited) {
                    ++numvisited;
                    RAD_ASSERT(curtri != (unsigned int)-1);
                    const CPhTriangle &tri = contactbody->Geo().Full().triangles[curtri];
                    const CTable<CPhParticle> &particles = contactbody->Particles();
                    const C3Vector &t0 = particles[tri.p0].p;
                    const C3Vector &t1 = particles[tri.p1].p;
                    const C3Vector &t2 = particles[tri.p2].p;
                    C3Vector closestpoint = CGeoMath::ClosestTrianglePoint(searchorigin, t0, t1, t2);
                    C3Vector trianglenormal = C3Vector::Cross(t0, t1, t2);
                    trianglenormal.Normalize();
                    if ((searchorigin - closestpoint).SquaredMag() < CMath::Square(kMaxSurfaceSearchDist)) {
                        float palmdot = (-1.0f * palmdir).Dot(trianglenormal);
                        if (palmdot > bestdot) {
                            bestdot = palmdot;
                            estimate.planepoint = closestpoint;
                            estimate.planenormal = trianglenormal;
                            estimate.surfacetype = 1;
                            float u, v, w;
                            CGeoMath::Barycentrics(estimate.planepoint, t0, t1, t2, u, v, w);
                            estimate.samplept = CPhSamplePoint(curtri, CPhSamplePoint::eTriangle, u, v, w);
                            estimate.bodytarget = contactbody->Target();
                        }
                    }
                    for (int e = 0; e < 3; ++e) {
                        unsigned int eidx = e == 0 ? tri.e0 : (e == 1 ? tri.e1 : tri.e2);
                        const CPhEdge &curredge = contactbody->Geo().Full().edges[eidx];
                        if (curredge.tcount == 2) {
                            unsigned int othertri = curredge.t0 != curtri ? curredge.t0 : curredge.t1;
                            RAD_ASSERT(othertri != (unsigned int)-1);
                            if (othertri == (unsigned int)-1)
                                continue;
                            const CPhTriangle &phothertri = contactbody->Geo().Full().triangles[othertri];
                            const C3Vector &ot0 = particles[phothertri.p0].p;
                            const C3Vector &ot1 = particles[phothertri.p1].p;
                            const C3Vector &ot2 = particles[phothertri.p2].p;
                            C3Vector othertrianglenormal = C3Vector::Cross(ot0, ot1, ot2);
                            othertrianglenormal.Normalize();
                            const C3Vector &edgep0 = particles[curredge.p0].p;
                            const C3Vector &edgep1 = particles[curredge.p1].p;
                            C3Vector edgenormal = C3Vector::zero;
                            CalcEdgePalmNormal(palmdir, edgep0, edgep1, trianglenormal, othertrianglenormal, edgenormal);
                            if (edgenormal.SquaredMag() > 4.76837158e-07f) {
                                edgenormal.Normalize();
                                float linet;
                                C3Vector closestedgepoint = CGeoMath::ClosestPointOnSegment(edgep0, edgep1, searchorigin, linet);
                                if ((searchorigin - closestedgepoint).SquaredMag() < CMath::Square(kMaxEdgeSearchDist)) {
                                    float palmdot = (-1.0f * palmdir).Dot(edgenormal);
                                    if (palmdot > bestdot) {
                                        bestdot = palmdot;
                                        estimate.planepoint = closestedgepoint;
                                        estimate.planenormal = edgenormal;
                                        estimate.surfacetype = 1;
                                        estimate.samplept = CPhSamplePoint(eidx, CPhSamplePoint::eEdge, 1.0f - linet, 0.0f, 0.0f);
                                        estimate.bodytarget = contactbody->Target();
                                    }
                                }
                            }
                            if (!visitqueued.Contains(othertri) && visitqueued.Used() < maxvisited) {
                                openlist.Enqueue(othertri);
                                visitqueued.Add(othertri);
                            }
                        }
                    }
                }
            }
        }
    }
}
}}

namespace NRadEngine {
extern const unsigned __int64 kEnableWideEdgeGrabAngles;
namespace NRadGame {
unsigned int CR14GripSurfaceCS::CalcEdgePalmNormal(const C3Vector &palmdir, const C3Vector &edgep1, const C3Vector &edgep2, const C3Vector &normal1, const C3Vector &normal2, C3Vector &palmnormalout)
{
    unsigned int plaminsideedge = 0;
    palmnormalout = normal1 + normal2;
    if (kEnableWideEdgeGrabAngles) {
        C3Vector palmmatch = palmdir * -1.0f;
        C3Vector edgedir = edgep2 - edgep1;
        if (edgedir.SquaredMag() > 4.76837158e-07f) {
            edgedir.Normalize();
            palmmatch = palmmatch - palmmatch.Dot(edgedir) * edgedir;
            if (palmmatch.SquaredMag() > 4.76837158e-07f) {
                palmmatch.Normalize();
                C3Vector palmcross1 = palmmatch.Cross(normal1);
                C3Vector palmcross2 = palmmatch.Cross(normal2);
                C3Vector cross12 = normal1.Cross(normal2);
                C3Vector cross21 = normal2.Cross(normal1);
                if (palmcross1.Dot(cross21) > 0.0f && palmcross2.Dot(cross12) > 0.0f) {
                    float edgepct = CMath::Clamp<float>(CMath::Abs(palmdir.Dot(edgedir)), 0.0f, 1.0f);
                    if (palmnormalout.SquaredMag() > 4.76837158e-07f) {
                        C3Vector blended = CMath::Lerp(edgepct, palmmatch, palmnormalout.Normalized());
                        if (blended.SquaredMag() > 4.76837158e-07f)
                            palmnormalout = blended.Normalized();
                    } else {
                        palmnormalout = palmmatch;
                    }
                    plaminsideedge = 1;
                }
            }
        }
    }
    if (palmnormalout.SquaredMag() > 4.76837158e-07f)
        palmnormalout.Normalize();
    return plaminsideedge;
}
}}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14GripSurfaceCS::CalcEdgePalmNormal(const C3Vector &palmdir, CPhBody *contactbody, unsigned int eidx, C3Vector &palmnormalout)
{
    if (!contactbody || eidx >= contactbody->Geo().Full().edges.Used())
        return 0;
    const CTable<CPhParticle> &particles = contactbody->Particles();
    const CPhEdge &curredge = contactbody->Geo().Full().edges[eidx];
    unsigned int palminsidedge = 0;
    if (curredge.tcount == 2) {
        unsigned int curtri = curredge.t0;
        unsigned int othertri = curredge.t1;
        if (othertri == (unsigned int)-1 || curtri == (unsigned int)-1)
            return 0;
        const CPhTriangle &tri = contactbody->Geo().Full().triangles[curtri];
        const C3Vector &t0 = particles[tri.p0].p;
        const C3Vector &t1 = particles[tri.p1].p;
        const C3Vector &t2 = particles[tri.p2].p;
        C3Vector trianglenormal = C3Vector::Cross(t0, t1, t2);
        trianglenormal.Normalize();
        const CPhTriangle &phothertri = contactbody->Geo().Full().triangles[othertri];
        const C3Vector &ot0 = particles[phothertri.p0].p;
        const C3Vector &ot1 = particles[phothertri.p1].p;
        const C3Vector &ot2 = particles[phothertri.p2].p;
        C3Vector othertrianglenormal = C3Vector::Cross(ot0, ot1, ot2);
        othertrianglenormal.Normalize();
        const C3Vector &edgep0 = particles[curredge.p0].p;
        const C3Vector &edgep1 = particles[curredge.p1].p;
        palminsidedge = CalcEdgePalmNormal(palmdir, edgep0, edgep1, trianglenormal, othertrianglenormal, palmnormalout);
        if (!palminsidedge) {
            C3Vector start = palmnormalout;
            if (trianglenormal.Dot(palmdir * -1.0f) > othertrianglenormal.Dot(palmdir * -1.0f))
                palmnormalout = trianglenormal;
            else
                palmnormalout = othertrianglenormal;
            C3Vector edgedir = edgep0 - edgep1;
            if (edgedir.SquaredMag() > 4.76837158e-07f) {
                edgedir.Normalize();
                float edgepct = CMath::Clamp<float>(CMath::Abs(palmdir.Dot(edgedir)), 0.0f, 1.0f);
                C3Vector blended = CMath::Lerp(edgepct, palmnormalout, start);
                if (blended.SquaredMag() > 4.76837158e-07f)
                    palmnormalout = blended.Normalized();
            }
        }
    }
    return palminsidedge;
}
}}
