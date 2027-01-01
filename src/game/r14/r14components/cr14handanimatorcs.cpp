#include <stddef.h>
#include "components/ccomponentsystem.h"
#include "numerics/cplane.h"
#include "numerics/cray.h"
#include "physics/cphbody.h"
#include "physics/cphgeo.h"
#include "physics/cphparticle.h"
#include "simulation/cbvhtree.h"
#include "simulation/cclock.h"
#include "threading/cfiber.h"
#include "threading/cthreaddata.h"
#include <limits>
#include "game/r14/r14components/cr14handanimatorcs.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgautoexposurecs.h"
#include "animation/canimik.h"
#include "animation/canimposestack.h"
#include "animation/canimsetresource.h"
#include "animation/data/canimdata.h"
#include "components/canimationcs.h"
#include "components/cmodelcs.h"
#include "containers/cpriorityq.h"
#include "containers/cset.h"
#include "containers/cstackallocator.h"
#include "nodes/clevel.h"
#include "error/cerrmsg.h"
#include "error/errormacros.h"
#include "essentials/cmemory.h"
#include "essentials/safecast.h"
#include "game/cncagamespace.h"
#include "game/r14/r14components/cr14bodycs.h"
#include "game/r14/r14components/cr14playernavcs.h"
#include "game/r14/r14components/cr14touchinteractcs.h"
#include "game/r14/r14utils/cr14utils.h"
#include "multicore/ctaskkernel.h"
#include "multicore/ctaskscheduler.h"
#include "numerics/cmathutil.h"
namespace NRadEngine { namespace NRadGame { struct STriangleSurface; }}
namespace NRadEngine { namespace NRadGame {
struct STriangleSurface {
    STriangleSurface();
    STriangleSurface(unsigned int, float);
    unsigned int tri;
    float distance;
    static unsigned int HasHigherPriority(const ::NRadEngine::NRadGame::STriangleSurface &, const ::NRadEngine::NRadGame::STriangleSurface &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::STriangleSurface) == 8, "sizeof NRadEngine::NRadGame::STriangleSurface");
static_assert(offsetof(::NRadEngine::NRadGame::STriangleSurface, tri) == 0, "offsetof NRadEngine::NRadGame::STriangleSurface::tri");
static_assert(offsetof(::NRadEngine::NRadGame::STriangleSurface, distance) == 4, "offsetof NRadEngine::NRadGame::STriangleSurface::distance");
#include "engine/libs/essentials/cglobal.h"

namespace NRadEngine {
namespace NRadGame {
}
extern const float kMaxHingeAngle;
extern const float kMaxHingeAngleThumb;
extern const float kMaxHingeAngleStage2Thumb;
extern const float kHingeStartAngle;
extern const float kFingerHingeStepSize;
extern const float kFingerTipDist;
extern const float kPressButtonFingerRadius;
extern const float kFingerSpringSmoothTime;
extern const float kFingerTipSpringSmoothTime;
extern const float kThumbSpringSmoothTime;
extern const float kFinger3BendRadiusStart;
extern const float kFinger3BendRadiusEnd;
extern const float kFinger3BendPercent;
extern const unsigned __int64 kMaxFingerSearchSize;
extern const unsigned __int64 kEnableDynamicFingerSearching;
extern const unsigned __int64 kEnableStaticFingerSearching;
extern const unsigned __int64 kDoTwoStageThumbRotation;
extern const unsigned __int64 kOnlySearchInFingerDir;
extern const unsigned __int64 kEnableFingerShadowRays;
extern const unsigned __int64 kEnableFingerContactIK;
extern const unsigned __int64 kDoFingerTipRotation;
namespace NRadGame {
static const CSymbol64 kLeftJointNames[5][3] = {
    {RAD_SYM("EXP_L1_Thumb1"), RAD_SYM("EXP_L1_Thumb2"), RAD_SYM("EXP_L1_Thumb3")},
    {RAD_SYM("EXP_L1_Index1"), RAD_SYM("EXP_L1_Index2"), RAD_SYM("EXP_L1_Index3")},
    {RAD_SYM("EXP_L1_Middle1"), RAD_SYM("EXP_L1_Middle2"), RAD_SYM("EXP_L1_Middle3")},
    {RAD_SYM("EXP_L1_Ring1"), RAD_SYM("EXP_L1_Ring2"), RAD_SYM("EXP_L1_Ring3")},
    {RAD_SYM("EXP_L1_Pinky1"), RAD_SYM("EXP_L1_Pinky2"), RAD_SYM("EXP_L1_Pinky3")},
};
static const CSymbol64 kRightJointNames[5][3] = {
    {RAD_SYM("EXP_R1_Thumb1"), RAD_SYM("EXP_R1_Thumb2"), RAD_SYM("EXP_R1_Thumb3")},
    {RAD_SYM("EXP_R1_Index1"), RAD_SYM("EXP_R1_Index2"), RAD_SYM("EXP_R1_Index3")},
    {RAD_SYM("EXP_R1_Middle1"), RAD_SYM("EXP_R1_Middle2"), RAD_SYM("EXP_R1_Middle3")},
    {RAD_SYM("EXP_R1_Ring1"), RAD_SYM("EXP_R1_Ring2"), RAD_SYM("EXP_R1_Ring3")},
    {RAD_SYM("EXP_R1_Pinky1"), RAD_SYM("EXP_R1_Pinky2"), RAD_SYM("EXP_R1_Pinky3")},
};
static const CSymbol64 kArmHandJointNames[2] = {RAD_SYM("EXP_L1_Hand1"), RAD_SYM("EXP_R1_Hand1")};
static const CSymbol64 kThumbPistonJointNames[2][2] = {
    {RAD_SYM("EXP_L1_ThumbPiston1"), RAD_SYM("EXP_L1_ThumbPiston2")},
    {RAD_SYM("EXP_R1_ThumbPiston1"), RAD_SYM("EXP_R1_ThumbPiston2")},
};
static const CSymbol64 kThumbPistonTgtJointNames[2][2] = {
    {RAD_SYM("EXP_L1_ThumbPiston2"), RAD_SYM("EXP_L1_ThumbPiston1")},
    {RAD_SYM("EXP_R1_ThumbPiston2"), RAD_SYM("EXP_R1_ThumbPiston1")},
};
static const CSymbol64 kThumbPistonUpJointNames[2][2] = {
    {RAD_SYM("EXP_L1_Index1"), RAD_SYM("EXP_L1_Index1")},
    {RAD_SYM("EXP_R1_Index1"), RAD_SYM("EXP_R1_Index1")},
};
unsigned int SFingerContactTask::CastRay(CncaGameSpace::MT *gamespace, CRay r, float len, float &tout)
{
    unsigned int hit = 0;
    if (usebvh)
    {
        CncaGameSpace::MT *hitspace = 0;
        SBVHHit bvhhit;
        hit = gamespace->StaticRaycast(r, bvhhit, hitspace);
        tout = bvhhit.t;
    }
    else
    {
        CPhId filter = rayfilter;
        SDynRayQueryResults results;
        r.dir *= len;
        hit = gamespace->IntersectDynamicBody(r, results, rayflags, filter, 0);
        tout = results.toc * len;
    }
    return hit;
}
}
}

namespace NRadEngine {
namespace NRadGame {
unsigned int SFingerContactTask::TriangleCircleIntersect(CPhBody *contactbody, unsigned __int64 triidx, const CPlane &circleplane, const C3Vector &circleorigin, float circleradius, unsigned __int64 &edge0out, C3Vector &intersect0out, unsigned __int64 &edge1out, C3Vector &intersect1out)
{
    const CPhTriangle &tri = contactbody->Geo().Full().triangles[triidx];
    const CTable<CPhParticle> &particles = contactbody->Particles();
    const CPhEdge &edge0 = contactbody->Geo().Full().edges[tri.e0];
    const CPhEdge &edge1 = contactbody->Geo().Full().edges[tri.e1];
    const CPhEdge &edge2 = contactbody->Geo().Full().edges[tri.e2];

    float time0 = 0.0f;
    unsigned __int64 edgeidx0 = tri.e0;
    C3Vector pt0(0.0f);
    unsigned int intersect0 = circleplane.Intersection(particles[edge0.p0].p, particles[edge0.p1].p, pt0, time0);
    float time1 = 0.0f;
    C3Vector pt1(0.0f);
    unsigned __int64 edgeidx1 = tri.e1;
    unsigned int intersect1 = circleplane.Intersection(particles[edge1.p0].p, particles[edge1.p1].p, pt1, time1);
    if (!intersect0 && intersect1)
    {
        intersect0 = circleplane.Intersection(particles[edge2.p0].p, particles[edge2.p1].p, pt0, time0);
        edgeidx0 = tri.e2;
    }
    else if (intersect0 && !intersect1)
    {
        intersect1 = circleplane.Intersection(particles[edge2.p0].p, particles[edge2.p1].p, pt1, time1);
        edgeidx1 = tri.e2;
    }

    unsigned int withincircle0 = 0;
    unsigned int withincircle1 = 0;
    if (intersect0 && intersect1)
    {
        C3Vector topt0 = pt0 - circleorigin;
        C3Vector topt1 = pt1 - circleorigin;
        withincircle0 = topt0.Mag() < circleradius ? 1 : 0;
        withincircle1 = topt1.Mag() < circleradius ? 1 : 0;
        if (!withincircle1)
        {
            C3Vector toorigindir = topt1.Normalized() * -1.0f;
            float radiusdelta = topt1.Mag() - circleradius;
            float radiusrate = (pt0 - pt1).Normalized().Dot(toorigindir);
            if (radiusrate > 4.76837158e-07f && radiusdelta / radiusrate < (pt0 - pt1).Mag())
            {
                pt1 += (pt0 - pt1).Normalized() * (radiusdelta / radiusrate);
                topt1 = pt1 - circleorigin;
                withincircle1 = 1;
            }
        }
        if (!withincircle0)
        {
            C3Vector toorigindir = topt0.Normalized() * -1.0f;
            float radiusdelta = topt0.Mag() - circleradius;
            float radiusrate = (pt1 - pt0).Normalized().Dot(toorigindir);
            if (radiusrate > 4.76837158e-07f && radiusdelta / radiusrate < (pt0 - pt1).Mag())
            {
                pt0 += (pt1 - pt0).Normalized() * (radiusdelta / radiusrate);
                topt0 = pt0 - circleorigin;
                withincircle0 = 1;
            }
        }
    }
    edge0out = edgeidx0;
    edge1out = edgeidx1;
    intersect0out = pt0;
    intersect1out = pt1;
    return withincircle0 && withincircle1;
}
}
}
namespace NRadEngine {
class CGDebugRenderer;
namespace NRadGame {
STriangleSurface::STriangleSurface() {}
STriangleSurface::STriangleSurface(unsigned int t, float d) : tri(t), distance(d) {}
unsigned int STriangleSurface::HasHigherPriority(const STriangleSurface &l_, const STriangleSurface &r_) { return l_.distance < r_.distance; }
unsigned int SFingerContactTask::TraceSurface(float startang, float endang, const C3Vector &hingeaxis, const CQuaternion &startingoffset, CQuaternion &goalout, float &goalangleout, float &surfaceradius)
{
    CPhBody *contactbody = ci->surface[arm].bodytarget.ResolveBody();
    if (contactbody == 0)
        return 0;

    CGlobal<CGDebugRenderer> debugrenderer(0);
    const unsigned __int64 child = 0;
    CTransfQ hand = ci->handtargets[arm];
    const CModelCS::MT *modelcs = ci->model.ComponentSystem<CModelCS>();
    CTransfQ toworld = modelcs->ComputeLocalToWorldTransfQ(ci->model.Component());
    CTransfQ finger3 = ci->jointbasepose[arm][f][2];
    finger3.Append(hand);
    CTransfQ currsegment = ci->jointbasepose[arm][f][child];
    currsegment.Append(hand);
    CQuaternion currsegmentstart = currsegment.R();
    C3Vector fingertipoffsetdir = finger3.R().LeftMultUnitX();
    if (arm == 1)
        fingertipoffsetdir *= -1.0f;
    C3Vector tofingertip = finger3.T() - currsegment.T();
    tofingertip += fingertipoffsetdir * kFingerTipDist;
    C3Vector tofingertiplocal = tofingertip * currsegmentstart.Inverse();
    C3Vector fingertipworld = tofingertiplocal * (currsegmentstart * startingoffset) + currsegment.T();
    fingertipworld = fingertipworld * toworld;
    C3Vector currsegmentworld = currsegment.T() * toworld;
    C3Vector tofingertipworld = fingertipworld - currsegmentworld;
    C3Vector hingeaxisworld = hingeaxis * (currsegmentstart * startingoffset);
    hingeaxisworld = hingeaxisworld * toworld.R();
    hingeaxisworld.Normalize();
    C3Vector circleorigin = currsegmentworld;
    float circleradius = tofingertip.Mag();
    CPlane rotationplane(hingeaxisworld, hingeaxisworld.Dot(circleorigin));
    C3Vector circlex = tofingertipworld - tofingertipworld.Dot(hingeaxisworld) * hingeaxisworld;
    circlex.Normalize();
    C3Vector circley = hingeaxisworld.Cross(circlex);
    circley.Normalize();

    CStackAllocator *allocator = CThreadData<CStackAllocator, 0>::Instance();
    CMemParmsT<unsigned __int64> parms(kMaxFingerSearchSize + 1, 0, allocator);
    CPriorityQ<STriangleSurface, STriangleSurface> openlist(parms);
    CSet<unsigned int, CTable> visitqueued(parms);
    unsigned int starttri = ci->surface[arm].samplept.feature;
    if (ci->surface[arm].samplept.type == 2)
        starttri = contactbody->Geo().Full().edges[ci->surface[arm].samplept.feature].t0;
    float maxfingerangle = endang * -1.0f;
    float planetipbuffer = CMath::ArcTan2(kPressButtonFingerRadius, circleradius);
    unsigned int foundfirstintersect = 0;
    unsigned int numvisited = 0;
    openlist.Enqueue(STriangleSurface(starttri, 0.0f));
    visitqueued.Add(starttri);
    const CTable<CPhParticle> &particles = contactbody->Particles();
    float maxsurfaceradius = 0.0f;
    while (openlist.HasEntries() && numvisited < kMaxFingerSearchSize)
    {
        ++numvisited;
        unsigned int triidx = openlist.Dequeue().tri;
        const CPhTriangle &tri = contactbody->Geo().Full().triangles[triidx];
        unsigned __int64 intersectedge0 = (unsigned __int64)-1;
        unsigned __int64 intersectedge1 = (unsigned __int64)-1;
        C3Vector intersect0(0.0f);
        C3Vector intersect1(0.0f);
        unsigned int circleintersects = TriangleCircleIntersect(contactbody, triidx, rotationplane, circleorigin, circleradius, intersectedge0, intersect0, intersectedge1, intersect1);
        if (circleintersects)
        {
            C3Vector tointersect0 = intersect0 - circleorigin;
            C3Vector tointersect1 = intersect1 - circleorigin;
            maxsurfaceradius = CMath::Max(tointersect0.Mag(), tointersect1.Mag());
            if (!foundfirstintersect)
            {
                if (kOnlySearchInFingerDir)
                {
                    openlist.DiscardAll();
                    visitqueued.RemoveAll();
                }
                foundfirstintersect = 1;
            }
            float x0 = tointersect0.Dot(circlex);
            float y0 = tointersect0.Dot(circley);
            float x1 = tointersect1.Dot(circlex);
            float y1 = tointersect1.Dot(circley);
            float angle0 = CMath::ArcTan2(y0, x0);
            const float kOnCircleEps = 0.001f;
            if (tointersect0.SquaredMag() < CMath::Square(circleradius) + kOnCircleEps)
                angle0 += planetipbuffer;
            float angle1 = CMath::ArcTan2(y1, x1);
            if (tointersect1.SquaredMag() < CMath::Square(circleradius) + kOnCircleEps)
                angle1 += planetipbuffer;
            maxfingerangle = CMath::Max<float>(angle0, angle1, maxfingerangle);
        }
        for (int e = 0; e < 3; ++e)
        {
            unsigned int eidx = e == 0 ? tri.e0 : e == 1 ? tri.e1 : tri.e2;
            const CPhEdge &curredge = contactbody->Geo().Full().edges[eidx];
            if (curredge.tcount == 2)
            {
                unsigned int othertri = curredge.t0 != triidx ? curredge.t0 : curredge.t1;
                do { RAD_ASSERT(othertri != (unsigned int)-1); } while (0);
                if (othertri == (unsigned int)-1)
                    continue;
                unsigned int followtriangle = 1;
                if (kOnlySearchInFingerDir)
                {
                    if (!circleintersects)
                        followtriangle = !foundfirstintersect;
                    else if (eidx != intersectedge0 && eidx != intersectedge1)
                        followtriangle = 0;
                }
                if (followtriangle && !visitqueued.Contains(othertri) && visitqueued.Used() < kMaxFingerSearchSize)
                {
                    C3Vector edgecenter = particles[curredge.p0].p + 0.5f * (particles[curredge.p1].p - particles[curredge.p0].p);
                    openlist.Enqueue(STriangleSurface(othertri, (edgecenter - circleorigin).SquaredMag()));
                    visitqueued.Add(othertri);
                }
            }
        }
    }
    goalangleout = maxfingerangle * -1.0f;
    goalangleout = CMath::Max(goalangleout, startang);
    CQuaternion fingerrot = CQuaternion::QFromAngleAxis(goalangleout * -1.0f, hingeaxis);
    fingerrot *= startingoffset;
    currsegment.R() = currsegmentstart * fingerrot;
    currsegment.R().Normalize();
    goalout = currsegment.R();
    surfaceradius = maxsurfaceradius;
    return foundfirstintersect;
}
}
}

namespace NRadEngine {
namespace NRadGame {
void SFingerContactTask::RotateToCollide(unsigned __int64 segment, float startang, float endang, const C3Vector &hingeaxis, const CQuaternion &startingoffset, CQuaternion &goalout, unsigned int &collidedout, unsigned int &occludedout)
{
    CTransfQ hand = ci->handtargets[arm];
    const CModelCS::MT *modelcs = ci->model.ComponentSystem<CModelCS>();
    CTransfQ toworld = modelcs->ComputeLocalToWorldTransfQ(ci->model.Component());
    CncaGameSpace::MT *gamespace = modelcs->GameSpaceMT();
    CTransfQ finger3 = ci->jointbasepose[arm][f][2];
    finger3.Append(hand);
    float hangle = kFingerHingeStepSize * 0.0174532924f;
    CTransfQ currsegment = ci->jointbasepose[arm][f][segment];
    currsegment.Append(hand);
    float curr = startang;
    unsigned int collided = 0;
    CQuaternion currsegmentstart = currsegment.R();
    C3Vector fingertipoffsetdir = finger3.R().LeftMultUnitX();
    if (arm == 1)
        fingertipoffsetdir *= -1.0f;
    C3Vector tofingertip = finger3.T() - currsegment.T();
    tofingertip += fingertipoffsetdir * kFingerTipDist;
    C3Vector tofingertiplocal = tofingertip * currsegmentstart.Inverse();
    C3Vector lastfingertipworld = tofingertip + currsegment.T();
    lastfingertipworld = lastfingertipworld * toworld;
    CQuaternion firstrotation = CQuaternion::QFromAngleAxis(curr * -1.0f, hingeaxis);
    firstrotation *= startingoffset;
    C3Vector firstfingertip = tofingertiplocal * firstrotation * currsegmentstart + currsegment.T();
    C3Vector firstfingertipworld = firstfingertip;
    firstfingertipworld = firstfingertipworld * toworld;
    lastfingertipworld = firstfingertipworld;
    curr += hangle;
    unsigned int shadowed = 0;
    while (curr <= endang + 1.1920929e-07f && !collided && !shadowed)
    {
        CRay r(C3Vector(0.0f), C3Vector(0.0f));
        CQuaternion fingerrot = CQuaternion::QFromAngleAxis(curr * -1.0f, hingeaxis);
        fingerrot *= startingoffset;
        currsegment.R() = currsegmentstart * fingerrot;
        currsegment.R().Normalize();
        C3Vector fingertip = tofingertiplocal * fingerrot * currsegmentstart + currsegment.T();
        C3Vector fingertipworld = fingertip;
        fingertipworld = fingertipworld * toworld;
        r.origin = lastfingertipworld;
        r.dir = fingertipworld - lastfingertipworld;
        float raylen = r.dir.Mag();
        if (raylen > 4.76837158e-07f)
            r.dir /= raylen;
        float maxt = raylen;
        maxt += kPressButtonFingerRadius + 4.76837158e-07f;
        float rayt = HUGE_VALF;
        unsigned int occluded = CastRay(gamespace, r, maxt, rayt);
        if (occluded && rayt < maxt)
        {
            collided = 1;
            float t = (rayt - kPressButtonFingerRadius) / (fingertipworld - lastfingertipworld).Mag();
            t = CMath::Clamp(t, 0.0f, 1.0f);
            float finalang = CMath::Lerp(t, curr - hangle, curr);
            CQuaternion finalfingerrot = CQuaternion::QFromAngleAxis(finalang * -1.0f, hingeaxis);
            finalfingerrot = finalfingerrot * startingoffset;
            currsegment.R() = currsegmentstart * finalfingerrot;
            currsegment.R().Normalize();
        }
        if (!collided && kEnableFingerShadowRays)
        {
            r.origin = currsegment.T() * toworld;
            r.dir = fingertipworld - currsegment.T() * toworld;
            float shadowraylen = r.dir.Mag();
            if (shadowraylen > 4.76837158e-07f)
                r.dir /= shadowraylen;
            float shadowrayt = HUGE_VALF;
            unsigned int shadowrayhit = CastRay(gamespace, r, shadowraylen, shadowrayt);
            shadowed = shadowrayhit && shadowrayt < (fingertipworld - currsegment.T() * toworld).Mag();
        }
        lastfingertipworld = fingertipworld;
        curr += hangle;
    }
    collidedout = collided;
    occludedout = shadowed;
    goalout = currsegment.R();
}
}
}
namespace NRadEngine {
namespace NRadGame {
void SFingerContactTask::UpdateFingerContacts()
{
    CTransfQ hand = ci->handtargets[arm];
    CTransfQ finger1 = ci->jointbasepose[arm][f][0];
    finger1.Append(hand);
    CQuaternion initialfinger1 = finger1.R();
    CTransfQ finger3 = ci->jointbasepose[arm][f][2];
    finger3.Append(hand);
    CQuaternion initialfinger3 = finger3.R();
    initialfinger3.Normalize();

    CQuaternion finger1goal;
    CPhBody *contactbody = ci->surface[arm].bodytarget.ResolveBody();
    float endang = kMaxHingeAngle * 0.0174532924f;
    if (f == 0)
        endang = kMaxHingeAngleThumb * 0.0174532924f;
    float startang = kHingeStartAngle * 0.0174532924f;
    unsigned int dosearch = (kEnableDynamicFingerSearching && !usebvh) || (kEnableStaticFingerSearching && usebvh);
    unsigned int finger1collided = 0;
    unsigned int finger1occluded = 0;
    float surfaceradius = 100.0f;
    C3Vector hingeaxis = C3Vector::unitz;
    if (dosearch && contactbody)
    {
        float fingerangle = 0.0f;
        unsigned int intersection = TraceSurface(startang, endang, hingeaxis, CQuaternion(), finger1goal, fingerangle, surfaceradius);
        startang = CMath::Max(fingerangle - kFingerHingeStepSize * 0.0174532924f, startang);
        if (!usebvh && kDoTwoStageThumbRotation && f == 0 && !intersection)
        {
            CQuaternion offset = CQuaternion::QFromAngleAxis(kMaxHingeAngleThumb * 0.0174532924f * -1.0f, C3Vector::unitz);
            endang = kMaxHingeAngleStage2Thumb * 0.0174532924f;
            float thumbradius2 = 0.0f;
            TraceSurface(0.0f, endang, C3Vector::unity * -1.0f, offset, finger1goal, fingerangle, thumbradius2);
            surfaceradius = CMath::Max(surfaceradius, thumbradius2);
        }
    }
    if (usebvh || !dosearch)
    {
        CQuaternion offset;
        RotateToCollide(0, startang, endang, hingeaxis, offset, finger1goal, finger1collided, finger1occluded);
        if (kDoTwoStageThumbRotation && f == 0 && !finger1collided && !finger1occluded)
        {
            endang = kMaxHingeAngleStage2Thumb * 0.0174532924f;
            offset = CQuaternion::QFromAngleAxis(kMaxHingeAngleThumb * 0.0174532924f * -1.0f, C3Vector::unitz);
            RotateToCollide(0, 0.0f, endang, C3Vector::unity * -1.0f, offset, finger1goal, finger1collided, finger1occluded);
        }
    }

    if (kFingerSpringSmoothTime > 1.1920929e-07f)
    {
        CSpringQ &finger1spring = segmentsprings[0];
        CQuaternion finalfinger1goal = (finger1goal * initialfinger1.Inverse()).Normalized();
        if (startblend < 1.1920929e-07f || CMath::FuzzyCmpLT(startblend, 1.0f, 4.76837158e-07f))
            finger1spring.Reset(finalfinger1goal);
        finger1spring.SetGoal(finalfinger1goal);
        finger1spring.TimeStep(dt);

        CQuaternion finger3start = initialfinger3 * initialfinger1.Inverse();
        C3Vector rotationaxis = finger1goal.LeftMultUnitX().Cross(initialfinger1.LeftMultUnitX());
        unsigned int bendup = 0;
        if (rotationaxis.SquaredMag() > 1.1920929e-07f)
            bendup = rotationaxis.Dot(initialfinger1.LeftMultUnitZ()) > 1.1920929e-07f ? 1 : 0;
        if (f != 0 && bendup)
        {
            C3Vector tofinger3 = finger3.T() - finger1.T();
            float r = tofinger3.Mag();
            float bendstart = r + kFinger3BendRadiusStart;
            float bendend = r + kFinger3BendRadiusEnd;
            float bendlen = surfaceradius - bendstart;
            float maxlen = CMath::Abs(bendend - bendstart);
            float radiusblend = 0.0f;
            if (bendlen > 1.1920929e-07f && maxlen > 1.1920929e-07f)
                radiusblend = CMath::Clamp(bendlen / maxlen, 0.0f, 1.0f);
            radiusblend = 1.0f - radiusblend;
            if (radiusblend > 1.1920929e-07f)
            {
                CQuaternion tipextra = CQuaternion::Slerp(kFinger3BendPercent * radiusblend, CQuaternion(), finalfinger1goal);
                tipextra.Normalize();
                finger3start = finger3start * tipextra;
            }
        }
        CQuaternion finger3goal = finger3start * finger1goal;
        CQuaternion finalfinger3goal = (finger3goal * initialfinger3.Inverse()).Normalized();
        CSpringQ &finger3spring = segmentsprings[2];
        if (startblend < 1.1920929e-07f || CMath::FuzzyCmpLT(startblend, 1.0f, 4.76837158e-07f))
            finger3spring.Reset(finalfinger3goal);
        finger3spring.SetGoal(finalfinger3goal);
        finger3spring.TimeStep(dt);
    }
}
}
}

namespace NRadEngine {
namespace NRadGame {
void SFingerContactTask::UpdateFingerAnimPoses()
{
    const CAnimationCS::MT *animcs = ci->anim.ComponentSystem<CAnimationCS>();
    CTransfQ hand = animcs->Joint(ci->anim.Component(), ci->handjointidxs[arm]);
    CTransfQ finger1 = ci->jointbasepose[arm][f][0];
    finger1.Append(hand);
    CQuaternion finger1start = finger1.R();
    finger1start.Normalize();
    CSpringQ &finger1spring = segmentsprings[0];
    CQuaternion finger1goal = finger1spring.Current() * finger1start;
    finger1goal.Normalize();
    CTransfQ finger3 = ci->jointbasepose[arm][f][2];
    finger3.Append(hand);
    CQuaternion finger3start = finger3.R();
    finger3start.Normalize();
    CSpringQ &finger3spring = segmentsprings[2];
    CQuaternion finger3goal = finger3spring.Current() * finger3start;
    finger3goal.Normalize();

    CTransfQ finger3anim = animcs->Joint(ci->anim.Component(), ci->jointidxs[arm][f][2]);
    CTransfQ finger1anim = animcs->Joint(ci->anim.Component(), ci->jointidxs[arm][f][0]);
    CQuaternion finger1current = CQuaternion::Slerp(currentblend, finger1anim.R(), finger1goal);
    finger1current.Normalize();
    CTransfQ finger1currenttrans = finger1;
    finger1currenttrans.SetR(finger1current);
    finger1currenttrans.SetT(finger1anim.T());
    unsafeanimcs->SetJointAndChildren(ci->anim.Component(), ci->jointidxs[arm][f][0], finger1currenttrans);
    if (kDoFingerTipRotation)
    {
        CTransfQ finger3animafter = animcs->Joint(ci->anim.Component(), ci->jointidxs[arm][f][2]);
        CQuaternion finger3current = CQuaternion::Slerp(currentblend, finger3anim.R(), finger3goal);
        finger3current.Normalize();
        CTransfQ finger3currenttrans = finger3;
        finger3currenttrans.SetR(finger3current);
        finger3currenttrans.SetT(finger3animafter.T());
        unsafeanimcs->SetJointAndChildren(ci->anim.Component(), ci->jointidxs[arm][f][2], finger3currenttrans);
    }
}
}
}

namespace NRadEngine {
namespace NRadGame {
static void Task_UpdateFingerContacts(CTaskKernel &, const STask &task) { static_cast<SFingerContactTask *>(task.mem)->UpdateFingerContacts(); }
static void Task_UpdateFingerAnimPoses(CTaskKernel &, const STask &task) { static_cast<SFingerContactTask *>(task.mem)->UpdateFingerAnimPoses(); }
void SR14HandAnimatorCI::Transfer(SR14HandAnimatorCI &from)
{
    dataidx = from.dataidx;
    anim = from.anim;
    model = from.model;
    body = from.body;
    CMemory::Copy(jointidxs, from.jointidxs, sizeof(jointidxs));
    CMemory::Copy(jointsprings, from.jointsprings, sizeof(jointsprings));
    CMemory::Copy(handtargets, from.handtargets, sizeof(handtargets));
    CMemory::Copy(handjointidxs, from.handjointidxs, sizeof(handjointidxs));
    CMemory::Copy(jointbasepose, from.jointbasepose, sizeof(jointbasepose));
    CMemory::Copy(blendramps, from.blendramps, sizeof(blendramps));
    CMemory::Copy(blendsmoothin, from.blendsmoothin, sizeof(blendsmoothin));
    CMemory::Copy(blendsmoothout, from.blendsmoothout, sizeof(blendsmoothout));
    CMemory::Copy(surface, from.surface, sizeof(surface));
    tasks.Transfer(from.tasks);
}
}
}
namespace NRadEngine {
namespace NRadGame {
int CR14HandAnimatorCS::InitHandAnimatorCI(SR14HandAnimatorCI &ci, const SR14HandAnimatorCD::SProperties &cd, SComponentID compid, SCompactPoolHandle comphandle, unsigned __int64 dataidx, void *context)
{
    ci.dataidx = dataidx;
    ci.anim.Find(gamespace, compid.actor, kEmptySymbol);
    ci.model.Find(gamespace, compid.actor, kEmptySymbol);
    CAnimationCS::MT *animcs = ci.anim.ComponentSystem<CAnimationCS>();
    const CSkeletonData &skel = animcs->Skeleton(ci.anim.Component());

    CResourceInstanceT<CAnimSetResource> handcontactanimset;
    RAD_CHECK_RETURN(handcontactanimset.LoadAndInit(cd.handcontactanim.animset, 0));
    const CAnimData *contactanim = handcontactanimset->FindAnimData(cd.handcontactanim.name);
    if (contactanim == 0)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14handanimatorcs.cpp", 0x37b, RAD_SYM("RAD:DATA ERROR"), "Animation %s not found in animation set %s. This was specified as a base hand pose animation for actor %s in gamespace %s.",
                                          cd.handcontactanim.name.String(), cd.handcontactanim.animset.String(), gamespace->ActorDisplayName(compid.actor), gamespace->LevelNameStr());

    unsigned __int64 rig = (unsigned __int64)-1;
    for (__int64 i = skel.Rigs().Last(); i >= 0 && rig == (unsigned __int64)-1; --i)
        rig = contactanim->rigs.FindKey(skel.Rigs()[i].name);
    const CAnimData::SRig &animrig = contactanim->rigs.GetValue(rig);
    unsigned int usagediffs[14];
    for (unsigned __int64 u = 0; u < 14; ++u)
    {
        if (skel.CountUsage(u) > animrig.usagecounts[u])
            usagediffs[u] = uint32_(skel.CountUsage(u)) - animrig.usagecounts[u];
        else
            usagediffs[u] = 0;
    }

    SAnimSampleContext samplectxt;
    samplectxt.interp = eAnimInterpNone;
    samplectxt.utime = 0;
    samplectxt.skeleton = &skel;
    samplectxt.rigidx = rig;
    samplectxt.usagediffs = usagediffs;
    samplectxt.framehints = 0;
    samplectxt.looping = 0;
    contactanim->ComputeSamplingInfo(samplectxt);

    CAnimPose temppose;
    CAnimPoseStack posestack;
    posestack.Initialize(skel);
    posestack.Push(1);
    posestack.Sample(samplectxt, *contactanim, 0, 1);
    posestack.AttachToPose(temppose, 1);
    temppose.ToSpace((EJointPoseSpace)1);
    CTransfQ *contactposejoints = temppose.TransformUsage((EAnimChannelUsage)0);

    for (unsigned __int64 arm = 0; arm < 2; ++arm)
    {
        ci.handjointidxs[arm] = skel.JointLookup(kArmHandJointNames[arm]);
        CTransfQ handtrans = contactposejoints[ci.handjointidxs[arm]];
        CTransfQ handtransinv = handtrans.Inverse();
        ci.blendramps[arm].Reset(0.0f);
        for (unsigned __int64 f = 0; f < 5; ++f)
        {
            for (unsigned __int64 s = 0; s < 3; ++s)
            {
                if (arm == 0)
                    ci.jointidxs[arm][f][s] = skel.JointLookup(kLeftJointNames[f][s]);
                else
                    ci.jointidxs[arm][f][s] = skel.JointLookup(kRightJointNames[f][s]);
                ci.jointsprings[arm][f][s].Reset(CQuaternion());
                if (s == 2)
                    ci.jointsprings[arm][f][s].SetSmoothTime(kFingerTipSpringSmoothTime);
                else if (f == 0)
                    ci.jointsprings[arm][f][s].SetSmoothTime(kThumbSpringSmoothTime);
                else
                    ci.jointsprings[arm][f][s].SetSmoothTime(kFingerSpringSmoothTime);
                ci.jointbasepose[arm][f][s] = contactposejoints[ci.jointidxs[arm][f][s]];
                ci.jointbasepose[arm][f][s].Append(handtransinv);
                ci.jointbasepose[arm][f][s].R().Normalize();
            }
        }
        for (unsigned __int64 p = 0; p < 2; ++p)
        {
            SAnimAimConstraintParams &piston = ci.thumbpistons[arm][p];
            piston.jointidx = skel.JointLookup(kThumbPistonJointNames[arm][p]);
            piston.targetjointidx = skel.JointLookup(kThumbPistonTgtJointNames[arm][p]);
            piston.upjointidx = skel.JointLookup(kThumbPistonUpJointNames[arm][p]);
            piston.aimdir = C3Vector::unitx;
            piston.updir = C3Vector::unity;
            if (arm == 1)
            {
                piston.aimdir = -piston.aimdir;
                piston.updir = -piston.updir;
            }
        }
    }
    ci.tasks.Setup(CMemParmsT<unsigned __int64>(10, 0, CMemoryContext::CurrentPtr()));
    posestack.Pop(1);
    RAD_CHECK_RETURN(handcontactanimset.UnloadAndShutdown());
    ci.graboffset[0].priority = SR14GrabOffset::eHandAnimator;
    ci.graboffset[1].priority = SR14GrabOffset::eHandAnimator;
    CFiber::Suspend(0);
    return 0;
}
}
}

namespace NRadEngine {
NRadEngine::NRadGame::CR14HandAnimatorCS::CR14HandAnimatorCS(const NRadEngine::CComponentSystemInit & init)
    : NRadEngine::CComponentSystem(init), datatable(nullptr), components() {}
}

namespace NRadEngine { namespace NRadGame {
CR14HandAnimatorCS::~CR14HandAnimatorCS() {}
}}

namespace NRadEngine { namespace NRadGame {
int CR14HandAnimatorCS::Initialize() {
    RAD_RETURN_ON_ERROR(CComponentSystem::Initialize());
    RAD_RETURN_ON_ERROR(InitializeComponentsFromData(datatable, components, &CR14HandAnimatorCS::InitHandAnimatorCI, 0));
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14HandAnimatorCS::Shutdown() {
    components.Shutdown();
    datatable = nullptr;
    return CComponentSystem::Shutdown();
}
}}
namespace NRadEngine {
namespace NRadGame {
void CR14HandAnimatorCS::UpdateFingerContacts()
{
    if (!kEnableFingerContactIK)
        return;
    const CClock *clock = GameSpaceClock();
    float dt = clock->TimeDelta();
    CThreadData<CTaskKernel, 0> taskkernel;
    CTaskScheduler &taskscheduler = taskkernel->Scheduler();
    TTaskGroup *taskgroup = updategroup;
    CComponentHandle<CR14PlayerNavCS> hplayernav;
    hplayernav.Find(gamespace, CR14Utils::kActorIDPlayer, kEmptySymbol);
    CR14PlayerNavCS::MT *playernavcs = hplayernav.ComponentSystem<CR14PlayerNavCS>();
    for (unsigned __int64 i = 0; i < components.numenabled; ++i)
    {
        SR14HandAnimatorCI &ci = components.entries[i];
        ci.tasks.RemoveAll();
        for (unsigned __int64 armidx = 0; armidx < 2; ++armidx)
        {
            const EArm arm = (EArm)armidx;
            CPhBody *heldbody = playernavcs->GetBodyHandIsHoldingOnto(hplayernav.Component(), arm);
            if (heldbody == 0 && ci.graboffset[armidx].Valid())
                playernavcs->RemoveGrabOffset(hplayernav.Component(), ci.graboffset[armidx]);
            CLinearRamp<float> &blendramp = ci.blendramps[arm];
            unsigned int doblend = blendramp.Current() < 1.0f ? 1 : 0;
            float startblend = CMathUtil::accelstep_(blendramp.Current(), 0.0f, ci.blendsmoothin[arm], 1.0f - ci.blendsmoothout[arm], 1.0f);
            blendramp.TimeStep(dt);
            if (blendramp.Goal() < 1.1920929e-07f)
                continue;
            float currentblend = CMathUtil::accelstep_(blendramp.Current(), 0.0f, ci.blendsmoothin[arm], 1.0f - ci.blendsmoothout[arm], 1.0f);
            unsigned int usebvh = 1;
            CFlagsT<unsigned int, 1> rayflags(0);
            CPhId rayfilter((unsigned int)-1);
            if (heldbody && !heldbody->StaticMode())
            {
                usebvh = 0;
                rayflags = heldbody->StaticMode() ? 2 : 1;
                rayfilter = heldbody->Target().Id();
                if (heldbody->BodyType().True(2) && doblend)
                {
                    CComponentHandle<CR14TouchInteractCS> touchhandle = playernavcs->HoldableObject(hplayernav.Component(), arm);
                    CR14TouchInteractCS::MT *touchcs = touchhandle.ComponentSystem<CR14TouchInteractCS>();
                    CTransfQ goalhandpos = ci.handtargets[arm];
                    CQuaternion orioffset;
                    C3Vector posoffset(0.0f);
                    CR14BodyCS::MT *bodycs = ci.body.ComponentSystem<CR14BodyCS>();
                    SCompactPoolHandle bodycomp = ci.body.Component();
                    bodycs->ControllerToHandJointOffset(bodycomp, arm, posoffset, orioffset);
                    goalhandpos.SetR(goalhandpos.R() * orioffset.Inverse());
                    goalhandpos.SetT(goalhandpos.T() - posoffset * goalhandpos.R());
                    const CModelCS::MT *modelcs = ci.model.ComponentSystem<CModelCS>();
                    CTransfQ toworld = modelcs->ComputeLocalToWorldTransfQ(ci.model.Component());
                    goalhandpos.Append(toworld);
                    CTransfQ holdabletrans(heldbody->PosImmediate(), heldbody->OrientImmediate(), 1.0f);
                    CTransfQ attachdeltatransf = goalhandpos.Inverse();
                    attachdeltatransf.Prepend(holdabletrans);
                    attachdeltatransf.R().Normalize();
                    attachdeltatransf.T() = CMath::Lerp(currentblend, touchcs->AttachObjectToHandTransform(touchhandle.Component(), arm).T(), attachdeltatransf.T());
                    attachdeltatransf.R() = CQuaternion::Slerp(currentblend, touchcs->AttachObjectToHandTransform(touchhandle.Component(), arm).R(), attachdeltatransf.R());
                    attachdeltatransf.R().Normalize();
                    RAD_ASSERT(touchcs->Held(touchhandle.Component()));
                    ci.graboffset[armidx].arm = arm;
                    ci.graboffset[armidx].transform = attachdeltatransf;
                    touchcs->AddGrabOffset(touchhandle.Component(), ci.graboffset[armidx]);
                }
            }
            else if (heldbody && heldbody->StaticMode() && heldbody->Context())
                usebvh = heldbody->Context()->IsType<CLevel>();
            for (unsigned __int64 f = 0; f < 5; ++f)
            {
                ci.tasks.Grow();
                SFingerContactTask &fingertask = ci.tasks.GetLast();
                fingertask.ci = &ci;
                fingertask.arm = arm;
                fingertask.f = f;
                fingertask.startblend = startblend;
                fingertask.currentblend = currentblend;
                fingertask.dt = dt;
                fingertask.segmentsprings = &ci.jointsprings[arm][f][0];
                fingertask.unsafeanimcs = 0;
                fingertask.usebvh = usebvh;
                fingertask.rayflags = rayflags;
                fingertask.rayfilter = rayfilter;
                taskscheduler.AddTask(Task_UpdateFingerContacts, &fingertask, sizeof(fingertask), taskgroup, 0, (unsigned int)-1, (unsigned int)-1, eTaskPriorityNormal, "<task>", 0x800000ff);
            }
        }
    }
}
}
}

namespace NRadEngine {
namespace NRadGame {
void CR14HandAnimatorCS::UpdateFingerAnimPoses()
{
    if (!kEnableFingerContactIK)
        return;
    const CClock *clock = GameSpaceClock();
    float dt = clock->TimeDelta();
    CThreadData<CTaskKernel, 0> taskkernel;
    CTaskScheduler &taskscheduler = taskkernel->Scheduler();
    TTaskGroup *taskgroup = updategroup;
    for (unsigned __int64 i = 0; i < components.numenabled; ++i)
    {
        SR14HandAnimatorCI &ci = components.entries[i];
        CAnimationCS *animcs = ci.anim.ComponentSystem<CAnimationCS>()->GetST();
        ci.tasks.RemoveAll();
        for (unsigned __int64 armidx = 0; armidx < 2; ++armidx)
        {
            CLinearRamp<float> &blendramp = ci.blendramps[armidx];
            if (blendramp.Current() < 1.1920929e-07f)
                continue;
            float currentblend = CMathUtil::accelstep_(blendramp.Current(), 0.0f, ci.blendsmoothin[armidx], 1.0f - ci.blendsmoothout[armidx], 1.0f);
            for (unsigned __int64 f = 0; f < 5; ++f)
            {
                ci.tasks.Grow();
                SFingerContactTask &fingertask = ci.tasks.GetLast();
                fingertask.ci = &ci;
                fingertask.arm = armidx;
                fingertask.f = f;
                fingertask.startblend = currentblend;
                fingertask.currentblend = currentblend;
                fingertask.dt = dt;
                fingertask.segmentsprings = ci.jointsprings[armidx][f];
                fingertask.unsafeanimcs = animcs;
                fingertask.usebvh = 1;
                taskscheduler.AddTask(Task_UpdateFingerAnimPoses, &fingertask, sizeof(fingertask), taskgroup, 0, (unsigned int)-1, (unsigned int)-1, eTaskPriorityNormal, "<task>", 0x800000ff);
            }
        }
    }
}
}
}

namespace NRadEngine {
namespace NRadGame {
void CR14HandAnimatorCS::UpdateThumbPistonAnimPoses()
{
    if (!kEnableFingerContactIK)
        return;
    for (unsigned __int64 i = 0; i < components.numenabled; ++i)
    {
        SR14HandAnimatorCI &ci = components.entries[i];
        CAnimationCS *animcs = ci.anim.ComponentSystem<CAnimationCS>()->GetST();
        CAnimPose &pose = animcs->WritableCurrentPose(ci.anim.Component());
        for (unsigned __int64 arm = 0; arm < 2; ++arm)
        {
            if (ci.blendramps[arm].Current() < 1.1920929e-07f)
                continue;
            for (unsigned __int64 p = 0; p < 2; ++p)
            {
                const SAnimAimConstraintParams &piston = ci.thumbpistons[arm][p];
                CAnimIK::ProcessAimConstraintIK(pose, piston);
            }
        }
    }
}
}
}

namespace NRadEngine { namespace NRadGame {
void CR14HandAnimatorCS::SetBodyComponent(SCompactPoolHandle hcomp, CLocalComponentHandle<CR14BodyCS> &hbody) { components.Get(hcomp).body = hbody; }
}}

namespace NRadEngine { namespace NRadGame {
void CR14HandAnimatorCS::SetFingerContactBlend(SCompactPoolHandle hcomp, EArm arm, float blendpct, float blendtime, float smoothin, float smoothout) {
    SR14HandAnimatorCI &ci = components.Get(hcomp);
    ci.blendramps[arm].SetGoal(blendpct);
    ci.blendramps[arm].SetInverseSpeed(blendtime);
    ci.blendsmoothin[arm] = smoothin;
    ci.blendsmoothout[arm] = smoothout;
}
}}

namespace NRadEngine { namespace NRadGame {
CTransfQ CR14HandAnimatorCS::TargetHandTransform(SCompactPoolHandle cmpt, EArm arm) const { return components.Get(cmpt).handtargets[arm]; }
}}

namespace NRadEngine { namespace NRadGame {
void CR14HandAnimatorCS::SetTargetHandTransform(SCompactPoolHandle hcomp, EArm arm, const CTransfQ &hand) { components.Get(hcomp).handtargets[arm] = hand; }
}}

namespace NRadEngine { namespace NRadGame {
void CR14HandAnimatorCS::SetTargetSurface(SCompactPoolHandle hcomp, EArm arm, const SR14GripSurfaceEstimate &surface) { components.Get(hcomp).surface[arm] = surface; }
}}
