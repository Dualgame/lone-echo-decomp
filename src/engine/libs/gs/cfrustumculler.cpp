#include "engine/libs/gs/cfrustumculler.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/c44matrix.h"
#include "engine/libs/numerics/cbox.h"
#include "engine/libs/numerics/ccone.h"
#include "engine/libs/numerics/csphere.h"
#include "engine/libs/simd/constants.h"
#include "engine/libs/simd/creal4impl.h"
#include "engine/libs/simd/creal4x4impl.h"
#include "engine/libs/simd/cuint4impl.h"

namespace NRadEngine {
using namespace NRadSimd;

const CReal4 CFrustumCuller::initcorners[8] = {
    CReal4(-1.0f, 1.0f, 0.0f, 1.0f), CReal4(1.0f, 1.0f, 0.0f, 1.0f), CReal4(1.0f, -1.0f, 0.0f, 1.0f), CReal4(-1.0f, -1.0f, 0.0f, 1.0f),
    CReal4(-1.0f, 1.0f, 1.0f, 1.0f), CReal4(1.0f, 1.0f, 1.0f, 1.0f), CReal4(1.0f, -1.0f, 1.0f, 1.0f), CReal4(-1.0f, -1.0f, 1.0f, 1.0f)};
}

namespace NRadEngine {
CReal4 CFrustumCuller::NormalizedPlane(const CReal4 &plane)
{
    return plane * LenInv(plane.Swz10<eLX, eLY, eLZ, e0>());
}
}

namespace NRadEngine {
void CFrustumCuller::ComputeFrustumCorners(const CReal4x4 &invviewproj, CReal4 *const corners)
{
    for (unsigned __int64 i = 0; i < 8; ++i) {
        const CReal4 corner = Transform(initcorners[i], invviewproj);
        corners[i] = corner.Swz10<eLX, eLY, eLZ, e0>() / corner.Swz10<eLW, eLW, eLW, eLW>();
    }
}
}

namespace NRadEngine {
void CFrustumCuller::Prepare(const C44Matrix &viewproj_, unsigned int computecorners)
{
    const CReal4x4 viewproj = viewproj_.ToSimd();
    CReal4x4 vpt = viewproj;
    vpt.row3 = -vpt.row3;
    vpt = Transpose(vpt);

    nearplane = NormalizedPlane(vpt.row2);
    farplane = NormalizedPlane(vpt.row3 - vpt.row2);
    leftplane = NormalizedPlane(vpt.row3 + vpt.row0);
    rightplane = NormalizedPlane(vpt.row3 - vpt.row0);
    bottomplane = NormalizedPlane(vpt.row3 + vpt.row1);
    topplane = NormalizedPlane(vpt.row3 - vpt.row1);

    const CReal4 lr_dist = (leftplane, rightplane).Swz20<eLW, eRW, eLW, eRW>();
    const CReal4 bt_dist = (bottomplane, topplane).Swz20<eLW, eRW, eLW, eRW>();
    lrbt_dist = (lr_dist, bt_dist).Swz20<eLX, eLY, eRX, eRY>();
    nf_dist = (nearplane, farplane).Swz20<eLW, eRW, eLW, eRW>();

    const CReal4 zero;
    const CReal4 one(1.0f);
    const CReal4 negone(-1.0f);
    const CReal4 eps(1.192092896e-07F * 4.0f);
    leftsign = Select(negone, one, leftplane > zero);
    rightsign = Select(negone, one, rightplane > zero);
    bottomsign = Select(negone, one, bottomplane > zero);
    topsign = Select(negone, one, topplane > zero);
    nearsign = Select(negone, one, nearplane > zero);
    farsign = Select(negone, one, farplane > zero);

    const CReal4 dots = TwoWayDot(leftplane.Swz10<eLX, eLY, eLZ, e0>(), rightplane, bottomplane.Swz10<eLX, eLY, eLZ, e0>(), topplane);
    isortho = All(Abs(dots + one) < eps);

    if (computecorners)
        ComputeFrustumCorners(InvAcr(viewproj), frustumcorners);
    computedcorners = computecorners;
    prepared = 1;
}
}

namespace NRadEngine {
void CFrustumCuller::AABBVisible(const CBox &aabb, unsigned int &partial, unsigned int &full) const
{
    const C3Vector min_ = aabb.GetMin();
    const C3Vector max_ = aabb.GetMax();
    const CReal4 min(min_.x, min_.y, min_.z, 0.0f);
    const CReal4 max(max_.x, max_.y, max_.z, 0.0f);
    const CReal4 center = (min + max) * CReal4(0.5f);
    const CReal4 halfdiag = center - min;
    CReal4 n = MulAdd(halfdiag, nearsign, center);
    CReal4 f = MulAdd(halfdiag, farsign, center);
    CReal4 l = MulAdd(halfdiag, leftsign, center);
    CReal4 r = MulAdd(halfdiag, rightsign, center);
    CReal4 b = MulAdd(halfdiag, bottomsign, center);
    CReal4 t = MulAdd(halfdiag, topsign, center);
    CReal4 nf = TwoWayDot(n, nearplane, f, farplane);
    CReal4 lrbt = FourWayDot(l, leftplane, r, rightplane, b, bottomplane, t, topplane);
    partial = All((nf > nf_dist) & (lrbt > lrbt_dist));
    if (!partial) {
        full = 0;
        return;
    }

    const CReal4 neghalfdiag = -halfdiag;
    n = MulAdd(neghalfdiag, nearsign, center);
    f = MulAdd(neghalfdiag, farsign, center);
    l = MulAdd(neghalfdiag, leftsign, center);
    r = MulAdd(neghalfdiag, rightsign, center);
    b = MulAdd(neghalfdiag, bottomsign, center);
    t = MulAdd(neghalfdiag, topsign, center);
    nf = TwoWayDot(n, nearplane, f, farplane);
    lrbt = FourWayDot(l, leftplane, r, rightplane, b, bottomplane, t, topplane);
    full = All((nf >= nf_dist) & (lrbt >= lrbt_dist));
}
}

namespace NRadEngine {
unsigned int CFrustumCuller::AABBVisible(const CBox &aabb) const
{
    const C3Vector min_ = aabb.GetMin();
    const C3Vector max_ = aabb.GetMax();
    const CReal4 min(min_.x, min_.y, min_.z, 0.0f);
    const CReal4 max(max_.x, max_.y, max_.z, 0.0f);
    const CReal4 center = (min + max) * CReal4(0.5f);
    const CReal4 halfdiag = center - min;
    const CReal4 n = MulAdd(halfdiag, nearsign, center);
    const CReal4 f = MulAdd(halfdiag, farsign, center);
    const CReal4 l = MulAdd(halfdiag, leftsign, center);
    const CReal4 r = MulAdd(halfdiag, rightsign, center);
    const CReal4 b = MulAdd(halfdiag, bottomsign, center);
    const CReal4 t = MulAdd(halfdiag, topsign, center);
    const CReal4 nf = TwoWayDot(n, nearplane, f, farplane);
    const CReal4 lrbt = FourWayDot(l, leftplane, r, rightplane, b, bottomplane, t, topplane);
    return All((nf > nf_dist) & (lrbt > lrbt_dist));
}
}

namespace NRadEngine {
void CFrustumCuller::AABBVisibleIgnoreNearZ(const CBox &aabb, unsigned int &partial, unsigned int &full) const
{
    const C3Vector min_ = aabb.GetMin();
    const C3Vector max_ = aabb.GetMax();
    const CReal4 min(min_.x, min_.y, min_.z, 0.0f);
    const CReal4 max(max_.x, max_.y, max_.z, 0.0f);
    const CReal4 center = (min + max) * CReal4(0.5f);
    const CReal4 halfdiag = center - min;
    CReal4 f = MulAdd(halfdiag, farsign, center);
    CReal4 l = MulAdd(halfdiag, leftsign, center);
    CReal4 r = MulAdd(halfdiag, rightsign, center);
    CReal4 b = MulAdd(halfdiag, bottomsign, center);
    CReal4 t = MulAdd(halfdiag, topsign, center);
    f = Dot(f, farplane);
    CReal4 f_dist = farplane.Swz10<eLW, eLW, eLW, eLW>();
    CReal4 lrbt = FourWayDot(l, leftplane, r, rightplane, b, bottomplane, t, topplane);
    partial = All((f > f_dist) & (lrbt > lrbt_dist));
    if (!partial) {
        full = 0;
        return;
    }

    const CReal4 neghalfdiag = -halfdiag;
    f = MulAdd(neghalfdiag, farsign, center);
    l = MulAdd(neghalfdiag, leftsign, center);
    r = MulAdd(neghalfdiag, rightsign, center);
    b = MulAdd(neghalfdiag, bottomsign, center);
    t = MulAdd(neghalfdiag, topsign, center);
    f = Dot(f, farplane);
    f_dist = farplane.Swz10<eLW, eLW, eLW, eLW>();
    lrbt = FourWayDot(l, leftplane, r, rightplane, b, bottomplane, t, topplane);
    full = All((f > f_dist) & (lrbt > lrbt_dist));
}
}

namespace NRadEngine {
unsigned int CFrustumCuller::AABBVisibleIgnoreNearZ(const CBox &aabb) const
{
    const C3Vector min_ = aabb.GetMin();
    const C3Vector max_ = aabb.GetMax();
    const CReal4 min(min_.x, min_.y, min_.z, 0.0f);
    const CReal4 max(max_.x, max_.y, max_.z, 0.0f);
    const CReal4 center = (min + max) * CReal4(0.5f);
    const CReal4 halfdiag = center - min;
    CReal4 f = MulAdd(halfdiag, farsign, center);
    const CReal4 l = MulAdd(halfdiag, leftsign, center);
    const CReal4 r = MulAdd(halfdiag, rightsign, center);
    const CReal4 b = MulAdd(halfdiag, bottomsign, center);
    const CReal4 t = MulAdd(halfdiag, topsign, center);
    f = Dot(f, farplane);
    const CReal4 f_dist = farplane.Swz10<eLW, eLW, eLW, eLW>();
    const CReal4 lrbt = FourWayDot(l, leftplane, r, rightplane, b, bottomplane, t, topplane);
    return All((f > f_dist) & (lrbt > lrbt_dist));
}
}

namespace NRadEngine {
unsigned int CFrustumCuller::SphereVisible(const CSphere &sphere) const
{
    RAD_ASSERT(isortho == false);
    const CReal4 c(sphere.c.x, sphere.c.y, sphere.c.z, 0.0f);
    const CReal4 r(sphere.r);
    const CReal4 ndotc = Dot(nearplane, c).Negate<0u, 0xffffffffu, 0u, 0xffffffffu>();
    const CReal4 lrbtdotc = FourWayDot(leftplane, c, rightplane, c, bottomplane, c, topplane, c);
    return All(((nf_dist - ndotc) <= r) & ((lrbt_dist - lrbtdotc) <= r));
}
}

namespace NRadEngine {
unsigned int CFrustumCuller::SphereVisibleOrthoIgnoreNearZ(const CSphere &sphere) const
{
    RAD_ASSERT(isortho);
    const CReal4 c(sphere.c.x, sphere.c.y, sphere.c.z, 0.0f);
    const CReal4 r(sphere.r);
    const CReal4 ndotc = Dot(nearplane, c);
    CReal4 lbdotc = TwoWayDot(leftplane, c, bottomplane, c);
    lbdotc = (-lbdotc, lbdotc).Swz20<eLX, eRX, eLY, eRY>();
    const CReal4 f_dist = farplane.Swz10<eLW, eLW, eLW, eLW>();
    return All(((f_dist + ndotc) <= r) & ((lrbt_dist + lbdotc) <= r));
}
}

namespace NRadEngine {
unsigned int CFrustumCuller::ConeVisible(const CCone &cone) const
{
    const CReal4 ct(cone.t.x, cone.t.y, cone.t.z, 0.0f);
    const CReal4 zero;
    const CReal4 nfdott = TwoWayDot(nearplane, ct, farplane, ct);
    const CReal4 lrbtdott = FourWayDot(leftplane, ct, rightplane, ct, bottomplane, ct, topplane, ct);
    const CUInt4 nf_tipvis = (nfdott - nf_dist) >= zero;
    const CUInt4 lrbt_tipvis = (lrbtdott - lrbt_dist) >= zero;
    if (All(nf_tipvis & lrbt_tipvis))
        return 1;

    const CReal4 cd(cone.d.x, cone.d.y, cone.d.z, 0.0f);
    const CReal4 negcr(-cone.r);
    const CReal4 ch(cone.h);
    CReal4 mn = Cross(Normalize(Cross(nearplane.Swz10<eLX, eLY, eLZ, e0>(), cd)), cd);
    CReal4 mf = Cross(Normalize(Cross(farplane.Swz10<eLX, eLY, eLZ, e0>(), cd)), cd);
    const CReal4 ml = Cross(Normalize(Cross(leftplane.Swz10<eLX, eLY, eLZ, e0>(), cd)), cd);
    const CReal4 mr = Cross(Normalize(Cross(rightplane.Swz10<eLX, eLY, eLZ, e0>(), cd)), cd);
    const CReal4 mb = Cross(Normalize(Cross(bottomplane.Swz10<eLX, eLY, eLZ, e0>(), cd)), cd);
    const CReal4 mt = Cross(Normalize(Cross(topplane.Swz10<eLX, eLY, eLZ, e0>(), cd)), cd);

    const CUInt4 nearparallel = Abs(Dot(nearplane.Swz10<eLX, eLY, eLZ, e0>(), cd)) >= 1.0f - 1.192092896e-07F * 4.0f;
    mn = Select(mn, zero, nearparallel);
    mf = Select(mf, zero, nearparallel);

    const CReal4 endpoint = MulAdd(ch, cd, ct);
    const CReal4 qn = MulAdd(negcr, mn, endpoint);
    const CReal4 qf = MulAdd(negcr, mf, endpoint);
    const CReal4 ql = MulAdd(negcr, ml, endpoint);
    const CReal4 qr = MulAdd(negcr, mr, endpoint);
    const CReal4 qb = MulAdd(negcr, mb, endpoint);
    const CReal4 qt = MulAdd(negcr, mt, endpoint);

    const CReal4 nfdotq = TwoWayDot(nearplane, qn, farplane, qf);
    const CReal4 lrbtdotq = FourWayDot(leftplane, ql, rightplane, qr, bottomplane, qb, topplane, qt);
    const CUInt4 nf_endvis = (nfdotq - nf_dist) >= zero;
    const CUInt4 lrbt_endvis = (lrbtdotq - lrbt_dist) >= zero;
    return All((nf_tipvis | nf_endvis) & (lrbt_tipvis | lrbt_endvis));
}
}

namespace NRadEngine {
unsigned int CFrustumCuller::CapsuleVisible(const C3Vector &p1, const C3Vector &p2, float r) const
{
    const CReal4 p1_(p1.x, p1.y, p1.z, 0.0f);
    const CReal4 p2_(p2.x, p2.y, p2.z, 0.0f);
    const CReal4 negr(-r);
    const CReal4 nf_d1 = TwoWayDot(p1_, nearplane, p1_, farplane) - nf_dist;
    const CReal4 nf_d2 = TwoWayDot(p2_, nearplane, p2_, farplane) - nf_dist;
    if (Any(Max(nf_d1, nf_d2) < negr))
        return 0;
    const CReal4 lrbt_d1 = FourWayDot(p1_, leftplane, p1_, rightplane, p1_, bottomplane, p1_, topplane) - lrbt_dist;
    const CReal4 lrbt_d2 = FourWayDot(p2_, leftplane, p2_, rightplane, p2_, bottomplane, p2_, topplane) - lrbt_dist;
    return All(Max(lrbt_d1, lrbt_d2) >= negr);
}
}

namespace NRadEngine {
void CFrustumCuller::GetPlanes(CReal4 *const planes)
{
    planes[0] = nearplane;
    planes[1] = farplane;
    planes[2] = leftplane;
    planes[3] = rightplane;
    planes[4] = topplane;
    planes[5] = bottomplane;
}
}
