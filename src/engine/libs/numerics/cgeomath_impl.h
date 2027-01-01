#pragma once
#include "numerics/cgeomath.h"
#include "numerics/cbox.h"

namespace NRadEngine {
template <> inline double CGeoMath::Epsilon<double>() { return 2.2204460492503131e-016; }
template <> inline float CGeoMath::Epsilon<float>() { return 1.1920929e-07f; }
template <class M> inline unsigned int CGeoMath::InverseTensor(M &out, const M &in) {
    auto det = in.Determinant();
    if (CMath::Abs(det) > Epsilon<decltype(det)>()) {
        out = in.Inverse(det);
        return 1;
    }
    return 0;
}
template <class T> C3Vector CGeoMath::CenterOfMassParticle(const T &parts, SCluster clust) {
    C3Vector com(0.0f);
    float weight = 0.0f;
    if (!clust.indices) {
        for (unsigned __int64 i = 0; i < parts.Used(); ++i)
            com += parts[i];
        weight += (float)parts.Used();
    } else if (!clust.weights) {
        for (unsigned __int64 i = 0; i < clust.count; ++i)
            com += clust.Get(parts, i);
        weight += (float)clust.count;
    } else {
        for (unsigned __int64 i = 0; i < clust.count; ++i) {
            const float w = clust.Weight(i);
            com += w * clust.Get(parts, i);
            weight += w;
        }
    }
    return com / weight;
}
template <class T> C3Vector CGeoMath::LinearVelocity(const T &vels, SCluster clust) {
    C3Vector vel(0.0f);
    if (!clust.indices) {
        for (unsigned __int64 i = 0; i < vels.Used(); ++i)
            vel += vels[i];
        vel /= (float)vels.Used();
    } else if (!clust.weights) {
        for (unsigned __int64 i = 0; i < clust.count; ++i)
            vel += clust.Get(vels, i);
        vel /= (float)clust.count;
    } else {
        float weight = 0.0f;
        for (unsigned __int64 i = 0; i < clust.count; ++i) {
            const float w = clust.Weight(i);
            vel += clust.Get(vels, i) * w;
            weight += w;
        }
        vel /= weight;
    }
    return vel;
}
template <int N, class T> CKDop<N> CGeoMath::Bounds(const T &parts, float radius, SCluster clust) {
    CKDop<N> dop;
    if (!clust.indices) {
        for (unsigned __int64 i = 0; i < parts.Used(); ++i)
            dop.Unite(parts[i]);
    } else {
        for (unsigned __int64 i = 0; i < clust.count; ++i)
            dop.Unite(clust.Get(parts, i));
    }
    dop.Stretch(radius);
    return dop;
}
}

namespace NRadEngine {
template <class T0, class T1, class M>
C3Vector CGeoMath::AngularVelocity(const C3Vector &com, const M &iit, const T0 &parts, const T1 &vels, SCluster clust) {
    C3Vector omega(0.0f);
    if (!clust.indices) {
        for (unsigned __int64 i = 0; i < parts.count; ++i)
            omega += C3Vector::Cross(parts[i] - com, vels[i]);
    } else if (!clust.weights) {
        for (unsigned __int64 i = 0; i < clust.count; ++i)
            omega += C3Vector::Cross(clust.Get(parts, i) - com, clust.Get(vels, i));
    } else {
        for (unsigned __int64 i = 0; i < clust.count; ++i)
            omega += C3Vector::Cross(clust.Get(parts, i) - com, clust.Get(vels, i)) * clust.Weight(i);
    }
    return omega * iit;
}
template <class T0, class T1> C3Vector CGeoMath::AngularVelocity(const T0 &parts, const T1 &vels, SCluster clust) {
    C33lMatrix it(false);
    C33lMatrix iit(false);
    const C3Vector com = CenterOfMassParticle(parts);
    AngularVelocityTensor(it, com, parts);
    if (!InverseTensor(iit, it))
        return C3Vector(0.0f);
    return AngularVelocity(com, iit, parts, vels, clust);
}
}

namespace NRadEngine {
template <class T> float CGeoMath::SupportMin(const C3Vector &dir, const T &parts, SCluster clust) {
    float d = HUGE_VALF;
    if (!clust.indices) {
        for (unsigned __int64 i = 0; i < parts.Used(); ++i)
            d = CMath::Min(d, C3Vector::Dot(dir, parts[i]));
    } else {
        for (unsigned __int64 i = 0; i < clust.count; ++i)
            d = CMath::Min(d, C3Vector::Dot(dir, clust.Get(parts, i)));
    }
    return d;
}
template <class T> float CGeoMath::SupportMax(const C3Vector &dir, const T &parts, SCluster clust) {
    float d = -HUGE_VALF;
    if (!clust.indices) {
        for (unsigned __int64 i = 0; i < parts.Used(); ++i)
            d = CMath::Max(d, C3Vector::Dot(dir, parts[i]));
    } else {
        for (unsigned __int64 i = 0; i < clust.count; ++i)
            d = CMath::Max(d, C3Vector::Dot(dir, clust.Get(parts, i)));
    }
    return d;
}
template <class M> void CGeoMath::PrepareParticleTensor(M &it, const C3Vector &r, float mass) {
    const float x2 = r.x * r.x * mass;
    const float y2 = r.y * r.y * mass;
    const float z2 = r.z * r.z * mass;
    const float xy = r.x * r.y * mass;
    const float yz = r.y * r.z * mass;
    const float zx = r.z * r.x * mass;
    it.a0 += y2 + z2;
    it.b1 += z2 + x2;
    it.c2 += x2 + y2;
    it.a1 -= xy;
    it.a2 -= zx;
    it.b2 -= yz;
}
template <class M> void CGeoMath::FinalizeParticleTensor(M &it) {
    it.b0 = it.a1;
    it.c0 = it.a2;
    it.c1 = it.b2;
}
template <class M, class T> void CGeoMath::AngularVelocityTensor(M &it, const C3Vector &com, const T &parts, SCluster clust) {
    it.Zero();
    if (!clust.indices) {
        for (unsigned __int64 i = 0; i < parts.Used(); ++i)
            PrepareParticleTensor(it, parts[i] - com, 1.0f);
    } else if (!clust.weights) {
        for (unsigned __int64 i = 0; i < clust.count; ++i)
            PrepareParticleTensor(it, clust.Get(parts, i) - com, 1.0f);
    } else {
        for (unsigned __int64 i = 0; i < clust.count; ++i)
            PrepareParticleTensor(it, clust.Get(parts, i) - com, clust.Weight(i));
    }
    FinalizeParticleTensor(it);
}
template <class M, class T> void CGeoMath::InertiaTensorParticle(M &it, const C3Vector &com, const T &parts, SCluster clust) {
    AngularVelocityTensor(it, com, parts, clust);
    double count = !clust.indices ? (double)parts.Used() : (!clust.weights ? (double)clust.count : 0.0);
    if (clust.indices && clust.weights) {
        for (unsigned __int64 i = 0; i < clust.count; ++i)
            count += clust.Weight(i);
    }
    const double scale = 1.0 / count;
    it.a0 *= scale;
    it.a1 *= scale;
    it.a2 *= scale;
    it.b1 *= scale;
    it.b2 *= scale;
    it.c2 *= scale;
    FinalizeParticleTensor(it);
}
template <class M> void CGeoMath::OffsetInertiaTensor(M &it, const C3Vector &off, float mass) {
    it += M(off.SquaredMag()) * mass;
    it -= M(off.x * off.x, off.x * off.y, off.x * off.z, off.y * off.x, off.y * off.y, off.y * off.z, off.z * off.x, off.z * off.y, off.z * off.z) * mass;
}
template <class T0, class T1>
void CGeoMath::PrepareOrientation(C34Matrix &mat, const C3Vector &pos, const T0 &parts, const T1 &offsets, SCluster clust) {
    if (!clust.indices) {
        for (unsigned __int64 i = 0; i < parts.Used(); ++i)
            PrepareOrientation_(mat, parts[i] - pos, offsets[i]);
    } else if (!clust.weights) {
        for (unsigned __int64 i = 0; i < clust.count; ++i)
            PrepareOrientation_(mat, clust.Get(parts, i) - pos, offsets[i]);
    } else {
        for (unsigned __int64 i = 0; i < clust.count; ++i)
            PrepareOrientation_(mat, clust.Get(parts, i) - pos, offsets[i], clust.Weight(i));
    }
}
template <class T0, class T1>
void CGeoMath::PrepareOrientation(C34Matrix &mat, const C3Vector &pos, const T0 &parts, const T1 &offsets, const C3Vector &offt, float k, SCluster clust, unsigned int indexoffsets) {
    if (!clust.indices) {
        for (unsigned __int64 i = 0; i < parts.Used(); ++i)
            PrepareOrientation_(mat, parts[i] - pos, offsets[i] + offt, k);
    } else if (!clust.weights) {
        if (indexoffsets) {
            for (unsigned __int64 i = 0; i < clust.count; ++i)
                PrepareOrientation_(mat, clust.Get(parts, i) - pos, clust.Get(offsets, i) + offt, k);
        } else {
            for (unsigned __int64 i = 0; i < clust.count; ++i)
                PrepareOrientation_(mat, clust.Get(parts, i) - pos, offsets[i] + offt, k);
        }
    } else {
        if (indexoffsets) {
            for (unsigned __int64 i = 0; i < clust.count; ++i)
                PrepareOrientation_(mat, clust.Get(parts, i) - pos, clust.Get(offsets, i) + offt, k * clust.Weight(i));
        } else {
            for (unsigned __int64 i = 0; i < clust.count; ++i)
                PrepareOrientation_(mat, clust.Get(parts, i) - pos, offsets[i] + offt, k * clust.Weight(i));
        }
    }
}
template <class T0, class T1>
void CGeoMath::PrepareOrientation(C34Matrix &mat, const C3Vector &pos, const T0 &parts, const T1 &offsets, const C34Matrix &offt, float k, SCluster clust, unsigned int indexoffsets) {
    if (!clust.indices) {
        for (unsigned __int64 i = 0; i < parts.Used(); ++i)
            PrepareOrientation_(mat, parts[i] - pos, offsets[i] * offt, k);
    } else if (!clust.weights) {
        if (indexoffsets) {
            for (unsigned __int64 i = 0; i < clust.count; ++i)
                PrepareOrientation_(mat, clust.Get(parts, i) - pos, clust.Get(offsets, i) * offt, k);
        } else {
            for (unsigned __int64 i = 0; i < clust.count; ++i)
                PrepareOrientation_(mat, clust.Get(parts, i) - pos, offsets[i] * offt, k);
        }
    } else {
        if (indexoffsets) {
            for (unsigned __int64 i = 0; i < clust.count; ++i)
                PrepareOrientation_(mat, clust.Get(parts, i) - pos, clust.Get(offsets, i) * offt, k * clust.Weight(i));
        } else {
            for (unsigned __int64 i = 0; i < clust.count; ++i)
                PrepareOrientation_(mat, clust.Get(parts, i) - pos, offsets[i] * offt, k * clust.Weight(i));
        }
    }
}
template <class V, class T> float CGeoMath::Area(const V &parts, const STriangles<T> &tris) {
    float area = 0.0f;
    C3Vector t0(0.0f);
    C3Vector t1(0.0f);
    C3Vector t2(0.0f);
    for (unsigned __int64 i = 0; i < tris.count; ++i) {
        tris.Get(t0, t1, t2, parts, i);
        area += C3Vector::Cross(t0, t1, t2).Mag();
    }
    return area * 0.5f;
}
template <class V, class T> float CGeoMath::Volume(const V &parts, const STriangles<T> &tris, unsigned short origin) {
    float volume = 0.0f;
    const C3Vector ori = parts[origin];
    C3Vector t0(0.0f);
    C3Vector t1(0.0f);
    C3Vector t2(0.0f);
    for (unsigned __int64 i = 0; i < tris.count; ++i) {
        tris.Get(t0, t1, t2, parts, i);
        volume += C3Vector::Triple(ori, t0, t1, t2);
    }
    return volume * (1.0f / 6.0f);
}
template <class M, class S> C33lMatrix CGeoMath::ClosingImpulseMatrix(const C3Vector &p, const C3Vector &com, S imass, const M &iit) {
    const C3Vector r = p - com;
    const C33lMatrix cpm(0.0, -r.z, r.y, r.z, 0.0, -r.x, -r.y, r.x, 0.0);
    const C33lMatrix m = cpm.Transpose() * iit * cpm + C33lMatrix(imass);
    C33lMatrix inv(0.0);
    InverseTensor(inv, m);
    return inv;
}
template <class M, class S>
C3Vector CGeoMath::ClosingImpulse(const C3Vector &p0, const C3Vector &p1, const C3Vector &com0, const C3Vector &com1, S imass0, S imass1, const M &iit0, const M &iit1) {
    const S mass0 = 1.0f / imass0;
    imass0 = 1.0f;
    imass1 *= mass0;
    const M iit0_ = iit0 * mass0;
    const M iit1_ = iit1 * mass0;
    const C3Vector r0 = p0 - com0;
    const C3Vector r1 = p1 - com1;
    const C33lMatrix cpm0(0.0, -r0.z, r0.y, r0.z, 0.0, -r0.x, -r0.y, r0.x, 0.0);
    const C33lMatrix cpm1(0.0, -r1.z, r1.y, r1.z, 0.0, -r1.x, -r1.y, r1.x, 0.0);
    const C33lMatrix m0 = cpm0.Transpose() * iit0_ * cpm0;
    const C33lMatrix m1 = cpm1.Transpose() * iit1_ * cpm1;
    const C33lMatrix m = m0 + m1 + C33lMatrix(imass0 + imass1);
    C33lMatrix inv(false);
    InverseTensor(inv, m);
    return (p1 - p0) * inv * mass0;
}
inline unsigned int CGeoMath::TriangleCollision(const C3Vector &q, const C3Vector &p, float maxdist, const C3Vector &t0, const C3Vector &t1, const C3Vector &t2,
                                                C3Vector &ponp, C3Vector &nrm, float &toc, __int64 &planeside, unsigned int precise) {
    const CPlane cplane(t0, t1, t2);
    if (!CMath::FuzzyCmpEQ(cplane.n.SquaredMag(), 1.0f, 4.76837158e-07f))
        return 0;
    const float dq = cplane.DistSigned(q);
    const float dp = cplane.DistSigned(p);
    const float total = dq - dp;
    toc = CMath::Abs(total) > 1.1920929e-07f ? CMath::Saturate(dq / total) : 1.0f;
    planeside = CMath::Abs(dq + dp) <= CMath::Abs(total) ? 0 : (__int64)CMath::Sign(dq);
    if (planeside != 0 && CMath::Abs(dq) < CMath::Abs(dp))
        return 0;
    const C3Vector poc = CMath::Lerp(toc, q, p);
    if (CMath::Abs(cplane.Dist(poc)) >= maxdist)
        return 0;
    nrm = dq >= 0.0f ? cplane.n : -cplane.n;
    ponp = cplane.Projection(poc);
    return precise ? PointInTriangleL(ponp, t0, t1, t2) : PointInTriangle(ponp, t0, t1, t2);
}
static C3Vector TriVertexOffset_(const C3Vector &e0, const C3Vector &e1, float dist) {
    if (e1.SquaredMag() < 1.1920929e-07f)
        return C3Vector(0.0f);
    const float a = (e0 - C3Vector::ProjectionOnVector(e0, e1)).Mag();
    const float b = e0.Mag();
    const float c = a + dist;
    const float d = b * c / a - b;
    return e0.Normalized() * d;
}
inline void CGeoMath::ExpandTriangle(C3Vector &a, C3Vector &b, C3Vector &c, float dist) {
    const C3Vector ab = a - b;
    const C3Vector ac = a - c;
    const C3Vector bc = b - c;
    const C3Vector offa = TriVertexOffset_(ab, ac, dist) + TriVertexOffset_(ac, ab, dist);
    const C3Vector offb = TriVertexOffset_(-ab, bc, dist) + TriVertexOffset_(bc, -ab, dist);
    const C3Vector offc = TriVertexOffset_(-ac, -bc, dist) + TriVertexOffset_(-bc, -ac, dist);
    a += offa;
    b += offb;
    c += offc;
}
inline void CGeoMath::ClosestPointsOnLines(const CRay &r0, const CRay &r1, C3Vector &p0, C3Vector &p1, float &t0, float &t1) {
    const C3Vector w = r0.origin - r1.origin;
    const float a = r0.dir.Dot(r0.dir);
    const float c = r1.dir.Dot(r1.dir);
    const float e = r1.dir.Dot(w);
    const float d = r0.dir.Dot(w);
    const float b = r0.dir.Dot(r1.dir);
    const float det = a * c - b * b;
    if (CMath::Abs(det) > 1.1920929e-07f) {
        t0 = (b * e - d * c) / det;
    } else {
        const double detl = (double)a * c - (double)b * b;
        if (CMath::Abs(detl) > 2.2204460492503131e-016)
            t0 = (float)(((double)b * e - (double)d * c) / detl);
        else
            t0 = 0.0f;
    }
    t1 = (b * t0 + e) / c;
    p0 = r0.origin + r0.dir * t0;
    p1 = r1.origin + r1.dir * t1;
}
inline C3Vector CGeoMath::ClosestPointOnSegment(const C3Vector &a, const C3Vector &b, const C3Vector &p, float &t) {
    const C3Vector ab = b - a;
    const float d = (p - a).Dot(ab);
    if (d < 0.0f) {
        t = 0.0f;
        return a;
    }
    const float len2 = ab.SquaredMag();
    if (d < len2) {
        t = d / len2;
        return a + t * ab;
    }
    t = 1.0f;
    return b;
}
inline void CGeoMath::ClosestPointsOnSegments(const C3Vector &a0, const C3Vector &a1, const C3Vector &b0, const C3Vector &b1, C3Vector &p0, C3Vector &p1, float &t0, float &t1) {
    const CRay r0(a0, a1 - a0);
    const CRay r1(b0, b1 - b0);
    const float m0 = r0.dir.Mag();
    const float m1 = r1.dir.Mag();
    if (m0 < 2.38418579e-07f) {
        t0 = 0.0f;
        p0 = a0;
        p1 = ClosestPointOnSegment(b0, b1, p0, t1);
    } else if (m1 < 2.38418579e-07f) {
        t1 = 0.0f;
        p1 = b0;
        p0 = ClosestPointOnSegment(a0, a1, p1, t0);
    } else {
        ClosestPointsOnLines(r0, r1, p0, p1, t0, t1);
        if (0.0f > t0) {
            t0 = 0.0f;
            p0 = a0;
            p1 = ClosestPointOnSegment(b0, b1, p0, t1);
        } else if (1.0f < t0) {
            t0 = 1.0f;
            p0 = a1;
            p1 = ClosestPointOnSegment(b0, b1, p0, t1);
        } else if (0.0f > t1) {
            t1 = 0.0f;
            p1 = b0;
            p0 = ClosestPointOnSegment(a0, a1, p1, t0);
        } else if (1.0f < t1) {
            t1 = 1.0f;
            p1 = b1;
            p0 = ClosestPointOnSegment(a0, a1, p1, t0);
        }
    }
}
inline unsigned int CGeoMath::PointInSweptSphere(const CSphere &from, const CSphere &to, const C3Vector &p) {
    float t;
    const C3Vector c = ClosestPointOnSegment(from.c, to.c, p, t);
    const float len = (from.c - to.c).Mag();
    if (len + to.r < from.r)
        t = 0.0f;
    else if (len + from.r < to.r)
        t = 1.0f;
    const float r = CMath::Lerp(t, from.r, to.r);
    return (p - c).SquaredMag() < r * r;
}
inline CBox CGeoMath::BoundsOfSweptSphere(const CSphere &from, const CSphere &to) {
    const CBox box0(from.c - from.r, from.c + from.r);
    const CBox box1(to.c - to.r, to.c + to.r);
    return CBox::Union(box0, box1);
}
}
