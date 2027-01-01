#include "animation/canimik.h"
#include "engine/libs/animation/cblender.h"
#include "engine/libs/animation/data/canimpose.h"
#include "engine/libs/animation/data/skeletontypes.h"
#include "engine/libs/containers/ctemptable.h"
#include "engine/libs/numerics/c33matrix.h"
#include "engine/libs/numerics/cmath.h"
#include "engine/libs/numerics/cquaternion.h"
#include "engine/libs/numerics/ctransf.h"
#include "engine/libs/threading/cthreaddata.h"

#include "animation/data/canimpose.h"
#include "animation/cblender.h"

namespace NRadEngine {
static void GetFrame(const C3Vector &p, const C3Vector &d, C33Matrix &fwd, C33Matrix &inv)
{
    C3Vector &x = inv.Row0();
    C3Vector &y = inv.Row1();
    C3Vector &z = inv.Row2();
    x = p.Normalized();
    const float ddotx = C3Vector::Dot(d, x);
    y = d - x * ddotx;
    y.Normalize();
    z = C3Vector::Cross(x, y);
    fwd = inv.Transpose();
}

static float FindD(float a, float b, float c)
{
    RAD_ASSERT(c != 0.0f);
    const float d = (c + (a * a - b * b) / c) / 2.0f;
    return CMath::Max(0.0f, CMath::Min(a, d));
}
static float FindE(float a, float d) { return CMath::Sqrt(a * a - d * d); }
}

namespace NRadEngine {
static unsigned int Solve(float a, float b, const C3Vector &p, const C3Vector &d, C3Vector &q)
{
    C33Matrix fwd, inv;
    GetFrame(p, d, fwd, inv);
    const C3Vector r = inv * p;
    const float dist = FindD(a, b, r.Mag());
    const float e = FindE(a, dist);
    const C3Vector s(dist, e, 0.0f);
    q = fwd * s;
    return dist > 0.0f && dist < a;
}
}

namespace NRadEngine {
static unsigned int SolveTwoBoneIK(const C3Vector &j1parent, const C3Vector &j1, const C3Vector &j2, const C3Vector &bendtarget, C3Vector &endeffector, C3Vector &result)
{
    const C3Vector j1l = j1 - j1parent;
    const C3Vector j2l = j2 - j1parent;
    C3Vector endeffectorl = endeffector - j1parent;
    const C3Vector bendtargetl = bendtarget;
    RAD_ASSERT(bendtargetl != endeffectorl);
    const float a = j1l.Mag();
    const float b = (j2l - j1l).Mag();
    const unsigned int solved = Solve(a, b, endeffectorl, bendtargetl, result);
    if (!solved)
        endeffectorl = result + (endeffectorl - result).Normalized() * b;
    const float tolerance = 0.0001f;
    RAD_ASSERT(CMath::FuzzyCmpEQ(a, result.Mag(), tolerance));
    RAD_ASSERT(CMath::FuzzyCmpEQ(b, (endeffectorl - result).Mag(), tolerance));
    result += j1parent;
    endeffector = endeffectorl + j1parent;
    return solved;
}
}

namespace NRadEngine {
static void CalculatePoleVector(const C3Vector &j1parent, const C3Vector &j1, const C3Vector &j2, C3Vector &polevector)
{
    const C3Vector toparent = j1parent - j1;
    const C3Vector toj2 = j2 - j1;
    polevector = (toparent + toj2) * -1.0f;
}
}

namespace NRadEngine {
void CAnimIK::ComputeJointOffset(const CAnimPose &pose, SAnimJointOffsetParams &params)
{
    RAD_ASSERT(pose.Space() == eJointPoseObjectSpace);
    CTransfQ offsetjoint_ = pose.TransformUsage(eJointTransform)[params.offsetjointidx];
    CTransfQ joint_ = pose.TransformUsage(eJointTransform)[params.jointidx];
    CTransfQ offseteffector_(C3Vector(0.0f));
    if (params.offseteffector)
        params.offseteffector->Evaluate(offseteffector_);
    CTransfQ finaloffset(C3Vector(0.0f));
    const float origoffsetscale = offsetjoint_.S();
    offseteffector_.SetS(1.0f);
    if (!params.usestaticoffset) {
        joint_.SetS(1.0f);
        offsetjoint_.SetS(1.0f);
        CTransfQ inverseoffset = offsetjoint_;
        inverseoffset.Invert();
        finaloffset = joint_;
        finaloffset.Append(inverseoffset);
    } else
        finaloffset.Append(params.staticoffset);
    finaloffset.Append(offseteffector_);
    finaloffset.SetS(origoffsetscale);
    if (!params.offseteffector) {
        finaloffset.T() = offsetjoint_.T();
        finaloffset.R() = offsetjoint_.R();
        finaloffset.SetS(offsetjoint_.S());
    }
    if (params.outblender)
        params.outblender->Set(finaloffset);
}
}

namespace NRadEngine {

void CAnimIK::ProcessTwoBoneIK(CAnimPose &pose, const SAnimTwoBoneIKParams &params)
{
    RAD_ASSERT(pose.Space() == eJointPoseObjectSpace);
    const CSkeletonData &skel = pose.Skeleton();
    const unsigned int joint1parent = params.joint1parent;
    const unsigned int joint1 = params.joint1;
    const unsigned int joint2 = params.joint2;
    CTransfQ *posejoints = pose.TransformUsage(eJointTransform);
    const CTable<SSkeletonJoint> &jointtree = skel.JointTree();
    C3Vector endeffector_(0.0f);
    C3Vector solvedelbow(0.0f);
    CTransfQ endeff(C3Vector(0.0f));
    if (params.endeffector) {
        params.endeffector->Evaluate(endeff);
        endeffector_ = endeff.T();
    }
    float ikblend = params.ikblend;
    float oriblend = params.oriblend;
    if (params.useeffectorscale) {
        ikblend = endeff.S() - 1.0f;
        oriblend = endeff.S() - 1.0f;
    }
    if (CMath::FuzzyCmpEQ(ikblend, 0.0f, 4.76837158e-07f) && CMath::FuzzyCmpEQ(oriblend, 0.0f, 4.76837158e-07f))
        return;

    const C3Vector j1parent = posejoints[joint1parent].T();
    C3Vector j1 = posejoints[joint1].T();
    C3Vector j2 = posejoints[joint2].T();
    C3Vector polevector_(0.0f);
    if (params.polevector) {
        CTransfQ polevec(C3Vector(0.0f));
        params.polevector->Evaluate(polevec);
        polevector_ = polevec.T();
    } else
        CalculatePoleVector(j1parent, j1, j2, polevector_);
    const unsigned int solved = SolveTwoBoneIK(j1parent, j1, j2, polevector_, endeffector_, solvedelbow);

    const unsigned __int64 numjoints = pose.CountUsage(eJointTransform);
    CThreadData<CStackAllocator, 0> salloc;
    CTransfQ *tempjoints = (CTransfQ *)salloc->DirectAlloc(numjoints * sizeof(CTransfQ), 0);
    CAnimPose::ToJointSpace<CTransfQ>(tempjoints, posejoints, skel, posejoints[joint1parent], jointtree[joint1parent].firstchild);

    C3Vector ap = solvedelbow - j1parent;
    C3Vector bp = endeffector_ - solvedelbow;
    C3Vector a_ = j1 - j1parent;
    a_.Normalize();
    ap.Normalize();
    const CQuaternion q1(a_, ap);
    CQuaternion src = posejoints[joint1parent].R();
    CQuaternion tmp = q1 * src;
    posejoints[joint1parent].R() = CQuaternion::Slerp(ikblend, src, tmp);
    CAnimPose::ToObjectSpace<CTransfQ>(posejoints, tempjoints, skel, posejoints[joint1parent], jointtree[joint1parent].firstchild);

    j1 = posejoints[joint1].T();
    j2 = posejoints[joint2].T();
    C3Vector b_ = j2 - j1;
    b_.Normalize();
    bp.Normalize();
    const CQuaternion q2(b_, bp);
    src = posejoints[joint1].R();
    tmp = q2 * src;
    posejoints[joint1].R() = CQuaternion::Slerp(ikblend, src, tmp);
    CAnimPose::ToObjectSpace<CTransfQ>(posejoints, tempjoints, skel, posejoints[joint1], jointtree[joint1].firstchild);

    tmp = endeff.R();
    src = posejoints[joint2].R();
    CQuaternion localrot = src.Inverse() * tmp;
    localrot = CQuaternion::Slerp(oriblend, CQuaternion(), localrot);
    tempjoints[joint2].R() = tempjoints[joint2].R() * localrot;
    CAnimPose::ToObjectSpace<CTransfQ>(posejoints, tempjoints, skel, posejoints[joint1], joint2);
    salloc->DirectFree((const char *)tempjoints, 0);
}
}

namespace NRadEngine {
void CAnimIK::ProcessOneBoneIK(CAnimPose &pose, const SAnimOneBoneIKParams &params)
{
    RAD_ASSERT(pose.Space() == eJointPoseObjectSpace);
    const CSkeletonData &skel = pose.Skeleton();
    const unsigned int joint1parent = params.joint1parent;
    const unsigned int joint1 = params.joint1;
    CTransfQ *posejoints = pose.TransformUsage(eJointTransform);
    const CTable<SSkeletonJoint> &jointtree = skel.JointTree();
    CTransfQ endeff(C3Vector(0.0f));
    if (params.endeffector)
        params.endeffector->Evaluate(endeff);
    float ikblend = params.ikblend;
    float oriblend = params.oriblend;
    if (params.useeffectorscale) {
        ikblend = endeff.S() - 1.0f;
        oriblend = endeff.S() - 1.0f;
    }
    if (CMath::FuzzyCmpEQ(ikblend, 0.0f, 4.76837158e-07f) && CMath::FuzzyCmpEQ(oriblend, 0.0f, 4.76837158e-07f))
        return;
    const unsigned __int64 numjoints = pose.CountUsage(eJointTransform);
    CThreadData<CStackAllocator, 0> salloc;
    CTransfQ targettrans(C3Vector(0.0f));
    targettrans.T() = CMath::Lerp(ikblend, posejoints[joint1].T(), endeff.T());
    targettrans.R() = CQuaternion::Slerp(oriblend, posejoints[joint1].R(), endeff.R());
    targettrans.Append(posejoints[joint1parent].Inverse());
    CTransfQ *tempjoints = (CTransfQ *)salloc->DirectAlloc(numjoints * sizeof(CTransfQ), 0);
    CAnimPose::ToJointSpace<CTransfQ>(tempjoints, posejoints, skel, posejoints[joint1parent], jointtree[joint1parent].firstchild);
    tempjoints[joint1] = targettrans;
    CAnimPose::ToObjectSpace<CTransfQ>(posejoints, tempjoints, skel, posejoints[joint1parent], jointtree[joint1parent].firstchild);
    salloc->DirectFree((const char *)tempjoints, 0);
}
}

namespace NRadEngine {
void CAnimIK::ProcessTwistJointIK(CAnimPose &pose, const SAnimTwistJointParams &params)
{
    RAD_ASSERT(pose.Space() == eJointPoseObjectSpace);
    const CSkeletonData &skel = pose.Skeleton();
    const unsigned int twistinjoint = params.twistinjoint;
    const unsigned int twistoutjoint1 = params.twistoutjoint1;
    const unsigned int twistoutjoint2 = params.twistoutjoint2;
    const C3Vector twistinaxis = params.twistinaxis;
    CTransfQ *posejoints = pose.TransformUsage(eJointTransform);
    const CTransfQ *bindposejoints = skel.BindPoseUsage(eJointTransform);
    const CTable<SSkeletonJoint> &jointtree = skel.JointTree();
    const unsigned int injointparent = jointtree[twistinjoint].parent;
    CTransfQ inparent = posejoints[injointparent];
    inparent.Invert();
    CTransfQ intemp = posejoints[twistinjoint];
    intemp.Append(inparent);
    const CQuaternion inrot = intemp.R();
    C3Vector newaxis = twistinaxis * inrot;
    newaxis.Normalize();
    const CQuaternion axisquat(newaxis, twistinaxis);
    const CQuaternion deltaquat = axisquat * inrot;
    const C3Vector finalvec3 = deltaquat.To3D() * twistinaxis;
    const float val = CMath::Sqrt(1.0f - CMath::Clamp<float>(finalvec3.SquaredMag(), 0.0f, 1.0f));
    const CQuaternion twistdelta(val, finalvec3);
    CQuaternion twistlimit = twistdelta;
    const float rotangle = CMath::ArcCos(twistdelta.w) * 2.0f * 57.2957802f;
    const float lasthemisphere = *params.lasthemisphere;
    const float maxval = CMath::Max(twistdelta.x, CMath::Max(twistdelta.y, twistdelta.z));
    const float minval = CMath::Min(twistdelta.x, CMath::Min(twistdelta.y, twistdelta.z));
    const float hemisphere = (CMath::Abs(maxval) > CMath::Abs(minval) ? maxval : minval) < 0.0f ? -1.0f : 1.0f;
    if (rotangle < 90.0f)
        *params.lasthemisphere = hemisphere;
    else if (hemisphere != lasthemisphere)
        twistlimit = CQuaternion(0.0f, twistinaxis) * lasthemisphere;
    const unsigned __int64 numjoints = pose.CountUsage(eJointTransform);
    CThreadData<CStackAllocator, 0> salloc;
    CTransfQ *tempjoints = (CTransfQ *)salloc->DirectAlloc(numjoints * sizeof(CTransfQ), 0);
    if (twistoutjoint1 != 0xffffffff) {
        const unsigned int outjointparent1 = jointtree[twistoutjoint1].parent;
        const float twistoutweight1 = params.twistoutweight1 * params.twistblend;
        const C3Vector twistoutaxis1 = params.twistoutaxis1;
        CAnimPose::ToJointSpace<CTransfQ>(tempjoints, posejoints, skel, posejoints[outjointparent1], twistoutjoint1);
        const CQuaternion orientout(twistinaxis, twistoutaxis1);
        CQuaternion twistin = twistdelta;
        if (CMath::Abs(twistoutweight1) < 1.0f)
            twistin = twistlimit;
        const CQuaternion twistout = orientout.Inverse() * twistin * orientout;
        const CQuaternion finalout = CQuaternion::Slerp(twistoutweight1, CQuaternion(), twistout);
        tempjoints[twistoutjoint1].R() = bindposejoints[twistoutjoint1].R() * finalout;
        CAnimPose::ToObjectSpace<CTransfQ>(posejoints, tempjoints, skel, posejoints[outjointparent1], twistoutjoint1);
    }
    if (twistoutjoint2 != 0xffffffff) {
        const unsigned int outjointparent2 = jointtree[twistoutjoint2].parent;
        const float twistoutweight2 = params.twistoutweight2 * params.twistblend;
        const C3Vector twistoutaxis2 = params.twistoutaxis2;
        CAnimPose::ToJointSpace<CTransfQ>(tempjoints, posejoints, skel, posejoints[outjointparent2], twistoutjoint2);
        const CQuaternion orientout(twistinaxis, twistoutaxis2);
        CQuaternion twistin = twistdelta;
        if (CMath::Abs(twistoutweight2) < 1.0f)
            twistin = twistlimit;
        const CQuaternion twistout = orientout.Inverse() * twistin * orientout;
        const CQuaternion finalout = CQuaternion::Slerp(twistoutweight2, CQuaternion(), twistout);
        tempjoints[twistoutjoint2].R() = bindposejoints[twistoutjoint2].R() * finalout;
        CAnimPose::ToObjectSpace<CTransfQ>(posejoints, tempjoints, skel, posejoints[outjointparent2], twistoutjoint2);
    }
    salloc->DirectFree((const char *)tempjoints, 0);
}
}

namespace NRadEngine {
void CAnimIK::ProcessAimConstraintIK(CAnimPose &pose, const SAnimAimConstraintParams &params)
{
    RAD_ASSERT(pose.Space() == eJointPoseObjectSpace);
    CTransfQ *posejoints = pose.TransformUsage(eJointTransform);
    const unsigned __int64 numjoints = pose.CountUsage(eJointTransform);
    C33Matrix rot;
    rot.Row2() = posejoints[params.targetjointidx].T() - posejoints[params.jointidx].T();
    rot.Row2().Normalize();
    rot.Row1() = posejoints[params.upjointidx].T() - posejoints[params.jointidx].T();
    rot.Row1().Normalize();
    rot.Row0() = C3Vector::Cross(rot.Row1(), rot.Row2());
    rot.Row0().Normalize();
    rot.Row1() = C3Vector::Cross(rot.Row2(), rot.Row0());
    rot.Row1().Normalize();
    C33Matrix baserot;
    baserot.Row2() = params.aimdir;
    baserot.Row1() = params.updir;
    baserot.Row0() = C3Vector::Cross(baserot.Row1(), baserot.Row2());
    baserot.Row0().Normalize();
    baserot = baserot.Inverse();
    rot = baserot * rot;
    const CSkeletonData &skel = pose.Skeleton();
    const unsigned int childidx = skel.JointTree()[params.jointidx].firstchild;
    if (childidx == 0xffffffff)
        posejoints[params.jointidx].R().FromRotationMatrix(rot);
    else {
        CTempArray<CTransfQ, 0> tempjoints(numjoints);
        CAnimPose::ToJointSpace<CTransfQ>(tempjoints.Get(), posejoints, skel, posejoints[params.jointidx], childidx);
        posejoints[params.jointidx].R().FromRotationMatrix(rot);
        CAnimPose::ToObjectSpace<CTransfQ>(posejoints, tempjoints.Get(), skel, posejoints[params.jointidx], childidx);
    }
}
}

namespace NRadEngine {
int CAnimIKCache::Initialize()
{
    if (flags.True(1)) {
        ++refcount;
        return 0;
    }
    ikjointcache.Setup(CMemParmsT<unsigned __int64>(0x80, 0));
    flags.Set(1);
    refcount = 1;
    return 0;
}
}

namespace NRadEngine {
int CAnimIKCache::Shutdown()
{
    if (flags.True(1)) {
        --refcount;
        if (refcount == 0) {
            ikjointcache.RemoveAll();
            flags.Clear(1);
        }
    }
    return 0;
}
}
