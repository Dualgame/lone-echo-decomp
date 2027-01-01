#include "engine/libs/essentials/utils.h"
#include "numerics/cgeomath.h"
#include "numerics/c34matrix.h"
#include "numerics/c3vector.h"
#include "numerics/c3lvector.h"
#include "numerics/c4vector.h"
#include "numerics/cmath.h"
#include "numerics/cplane.h"
#include "numerics/cquaternion.h"
#include "numerics/cray.h"
#include "numerics/csphere.h"
namespace NRadEngine {
static __forceinline double MulSign(double a, double b) { return b < 0.0 ? -a : a; }
}

namespace NRadEngine {
static inline double MaxNonDiag(const double *m) {
    return CMath::Max<double>(CMath::Abs(m[1]), CMath::Abs(m[2]), CMath::Abs(m[3]), CMath::Abs(m[6]), CMath::Abs(m[7]), CMath::Abs(m[11]));
}
}
namespace NRadEngine {

static __forceinline void JacobiRotate(double *a, double *b, double s, double c) {
    const double a_[4] = { a[0], a[1], a[2], a[3] };
    const double b_[4] = { b[0], b[1], b[2], b[3] };
    for (unsigned __int64 i = 0; i < 4; ++i) {
        a[i] = a_[i] * c + b_[i] * s;
        b[i] = b_[i] * c - a_[i] * s;
    }
}
}
namespace NRadEngine {

static __forceinline void JacobiRotate(double &a, double &b, double s, double c) {
    const double a_ = a;
    const double b_ = b;
    a = a_ * c + b_ * s;
    b = b_ * c - a_ * s;
}
}
namespace NRadEngine {

static __forceinline void JacobiCompute(double &app, double &aqq, double &apq, double t, double &arp, double &asp, double &arq, double &asq,
                          double *vp, double *vq) {
    if (CMath::Abs(apq) > t) {
        const double tan2phi = 0.5 * (app - aqq) / apq;
        const double tanphi = MulSign(CMath::Sqrt(tan2phi * tan2phi + 1.0), tan2phi) - tan2phi;
        const double tanphi2 = tanphi * tanphi;
        const double sin2phi = tanphi2 / (1.0 + tanphi2);
        const double cos2phi = 1.0 - sin2phi;
        const double sinphi = MulSign(CMath::Sqrt(sin2phi), tanphi);
        const double cosphi = CMath::Sqrt(cos2phi);
        const double app_ = app;
        const double aqq_ = aqq;
        const double cross = 2.0 * sinphi * cosphi * apq;
        app = app_ * cos2phi + aqq_ * sin2phi + cross;
        aqq = app_ * sin2phi + aqq_ * cos2phi - cross;
        apq = 0.0;
        JacobiRotate(arp, arq, sinphi, cosphi);
        JacobiRotate(asp, asq, sinphi, cosphi);
        JacobiRotate(vp, vq, sinphi, cosphi);
    }
}
}
namespace NRadEngine {

void Jacobi(double *__restrict m, double *__restrict eigen) {
    const unsigned __int64 zz = 10, zw = 11, ww = 15;
    for (double t = MaxNonDiag(m) * 0.1; t > 1e-20; t = MaxNonDiag(m) * 0.1) {
        JacobiCompute(m[0], m[5], m[1], t, m[2], m[3], m[6], m[7], eigen + 0, eigen + 4);
        JacobiCompute(m[zz], m[ww], m[zw], t, m[2], m[6], m[3], m[7], eigen + 8, eigen + 12);
        JacobiCompute(m[0], m[zz], m[2], t, m[1], m[3], m[6], m[zw], eigen + 0, eigen + 8);
        JacobiCompute(m[5], m[ww], m[7], t, m[1], m[6], m[3], m[zw], eigen + 4, eigen + 12);
        JacobiCompute(m[0], m[ww], m[3], t, m[1], m[2], m[7], m[zw], eigen + 0, eigen + 12);
        JacobiCompute(m[5], m[zz], m[6], t, m[1], m[7], m[2], m[zw], eigen + 4, eigen + 8);
    }
}
}

namespace NRadEngine {
static void MatMul_(double *r, const double *a, const double *b) {
    for (unsigned __int64 y = 0; y < 16; y += 4)
        for (unsigned __int64 x = 0; x < 4; ++x)
            r[y + x] = a[y] * b[x] + a[y + 1] * b[x + 4] + a[y + 2] * b[x + 8] + a[y + 3] * b[x + 12];
}
}

namespace NRadEngine {
static void MatMulTrans_(double *r, const double *a, const double *b) {
    for (unsigned __int64 y = 0; y < 16; y += 4)
        for (unsigned __int64 x = 0; x < 16; x += 4)
            r[y + x / 4] = a[y] * b[x] + a[y + 1] * b[x + 1] + a[y + 2] * b[x + 2] + a[y + 3] * b[x + 3];
}
}
namespace NRadEngine {

CQuaternion CGeoMath::FinalizeOrientation(const C34Matrix &m, SEigenBasis &eigen) {
    double t = m.a0 + m.b1 + m.c2;
    double a = m.a1 + m.b0;
    double b = m.a2 + m.c0;
    double c = m.b2 + m.c1;
    double x = m.d0;
    double y = m.d1;
    double z = m.d2;
    double d = 2.0f * m.a0 - t;
    double e = 2.0f * m.b1 - t;
    double f = 2.0f * m.c2 - t;
    double s[16] = { d, a, b, x,
                     a, e, c, y,
                     b, c, f, z,
                     x, y, z, t };
    eigen.Orthonormalize();
    double temp[16];
    MatMul_(temp, eigen.eigen, s);
    MatMulTrans_(s, temp, eigen.eigen);
    Jacobi(s, eigen.eigen);
    unsigned int i;
    if (s[0] > s[5] && s[0] > s[10] && s[0] > s[15])
        i = 0;
    else if (s[5] > s[10] && s[5] > s[15])
        i = 4;
    else
        i = s[10] > s[15] ? 8 : 12;
    const double *q = &eigen.eigen[i];
    return CQuaternion(C4Vector((float)q[0], (float)q[1], (float)q[2], (float)q[3]));
}
}
namespace NRadEngine {

CQuaternion CGeoMath::Orientation(const C3Vector &pos, const SVectors &parts, const SVectors &offsets, SEigenBasis &eigen) {
    C34Matrix mat(0.0f);
    PrepareOrientation(mat, pos, parts, offsets);
    return FinalizeOrientation(mat, eigen);
}
}
namespace NRadEngine {

CQuaternion CGeoMath::Orientation(const C3Vector &pos, const SVectors &parts, const SVectors &offsets, SEigenBasis &eigen,
                                  SCluster clust) {
    C34Matrix mat(0.0f);
    PrepareOrientation(mat, pos, parts, offsets, clust);
    return FinalizeOrientation(mat, eigen);
}
}
#include "numerics/c44matrix.h"
#include "numerics/cgeomath_impl.h"
namespace NRadEngine {
static void PrepareTransformation_(C33Matrix &m, const C3Vector &a, const C3Vector &b) {
    m.Row0() += b.x * a;
    m.Row1() += b.y * a;
    m.Row2() += b.z * a;
}
}
namespace NRadEngine {
static void PrepareTransformation_(C33Matrix &m, const C3Vector &a, const C3Vector &b, float weight) {
    m.Row0() += b.x * a * weight;
    m.Row1() += b.y * a * weight;
    m.Row2() += b.z * a * weight;
}
}
namespace NRadEngine {
static void PrepareTransformation_(C33Matrix &m, C33Matrix &q, const C3Vector &a, const C3Vector &b) {
    PrepareTransformation_(m, a, b);
    PrepareTransformation_(q, b, b);
}
}
namespace NRadEngine {
static void PrepareTransformation_(C33Matrix &m, C33Matrix &q, const C3Vector &a, const C3Vector &b, float weight) {
    PrepareTransformation_(m, a, b, weight);
    PrepareTransformation_(q, b, b, weight);
}
}
namespace NRadEngine {
C33Matrix CGeoMath::FinalizeTransformation(const C33Matrix &a, const C33Matrix &b) {
    return b * a;
}
}

namespace NRadEngine {
C3Vector CGeoMath::ClosestTrianglePoint(const C3Vector &p, const C3Vector &a, const C3Vector &b, const C3Vector &c,
                                        unsigned int &region) {
    C3Vector ab = b - a;
    C3Vector ac = c - a;
    C3Vector ap = p - a;
    float d1 = C3Vector::Dot(ab, ap);
    float d2 = C3Vector::Dot(ac, ap);
    if (d1 <= 0.0f && d2 <= 0.0f) {
        region = 1;
        return a;
    }
    C3Vector bp = p - b;
    float d3 = C3Vector::Dot(ab, bp);
    float d4 = C3Vector::Dot(ac, bp);
    if (d3 >= 0.0f && d4 <= d3) {
        region = 2;
        return b;
    }
    float vc = d1 * d4 - d3 * d2;
    if (vc <= 0.0f && d1 >= 0.0f && d3 <= 0.0f) {
        float v = d1 / (d1 - d3);
        region = 4;
        return a + v * ab;
    }
    C3Vector cp = p - c;
    float d5 = C3Vector::Dot(ab, cp);
    float d6 = C3Vector::Dot(ac, cp);
    if (d6 >= 0.0f && d5 <= d6) {
        region = 3;
        return c;
    }
    float vb = d5 * d2 - d1 * d6;
    if (vb <= 0.0f && d2 >= 0.0f && d6 <= 0.0f) {
        float w = d2 / (d2 - d6);
        region = 5;
        return a + w * ac;
    }
    float va = d3 * d6 - d5 * d4;
    if (va <= 0.0f && (d4 - d3) >= 0.0f && (d5 - d6) >= 0.0f) {
        float w = (d4 - d3) / ((d4 - d3) + (d5 - d6));
        region = 6;
        return b + w * (c - b);
    }
    float denom = 1.0f / (va + vb + vc);
    float v = vb * denom;
    float w = vc * denom;
    region = 0;
    return a + ab * v + ac * w;
}
}

namespace NRadEngine {
unsigned int CGeoMath::EdgeCollision(const C3Vector &e0, const C3Vector &e1, const C3Vector &f0, const C3Vector &f1,
                                     C3Vector &ep, C3Vector &fp, float &ew, float &fw, float maxdist) {
    CRay e(e0, e1 - e0);
    CRay f(f0, f1 - f0);
    if (e.dir.Mag() < 2.3841858e-07f || f.dir.Mag() < 2.3841858e-07f)
        return 0;
    ClosestPointsOnLines(e, f, ep, fp, ew, fw);
    if (ew < 0.0f || ew > 1.0f || fw < 0.0f || fw > 1.0f)
        return 0;
    return (fp - ep).SquaredMag() < maxdist * maxdist;
}
}

namespace NRadEngine {

static unsigned int SolveQuadratic(double a, double b, double c, float &r0, float &r1) {
    double discr = b * b - 4.0 * a * c;
    if (CMath::Abs(discr) <= 4.440892098500626e-16) {
        r0 = r1 = (float)(-0.5 * b / a);
    } else {
        if (discr < 0.0)
            return 0;
        const double sq = CMath::Sqrt(discr);
        const double inv = -0.5 / a;
        r0 = (float)((b - sq) * inv);
        r1 = (float)((b + sq) * inv);
        if (r0 > r1)
            swap(r0, r1);
    }
    return 1;
}
}
namespace NRadEngine {
static float CircSegArea2(const C3Vector &a, const C3Vector &b, float r2) {
    const float dot = C3Vector::Dot(a, b);
    const float cross = C3Vector::Cross(a, b).Mag();
    const float angle = CMath::ArcTan2(cross, dot);
    return angle * r2 - cross;
}
}

namespace NRadEngine {
unsigned int CGeoMath::SweptSpherePointCollision(const C3Vector &q, const C3Vector &p, const C3Vector &v, float radius,
                                                 float &toc, C3Vector &poc, C3Vector &nrm) {
    C3Vector d = p - q;
    float a = v.SquaredMag();
    float b = 2.0f * C3Vector::Dot(v, d);
    float c = d.SquaredMag() - radius * radius;
    float s0, s1;
    if (SolveQuadratic(a, b, c, s0, s1)) {
        toc = CMath::Min(s0, s1);
        s1 = CMath::Max(s0, s1);
        if (toc > 1.0f || s1 < 0.0f)
            return 0;
        toc = CMath::Max(toc, 0.0f);
    } else {
        toc = 0.0f;
    }
    poc = p + v * toc;
    nrm = poc - q;
    float nmag = nrm.Mag();
    if (nmag < 1.1920929e-07f || nmag > radius + 1.1920929e-07f)
        return 0;
    nrm *= 1.0f / nmag;
    poc = q + radius * nrm;
    return 1;
}
}

namespace NRadEngine {

void CGeoMath::SEigenBasis::Orthonormalize() {
    double *const r0 = eigen;
    double *const r1 = eigen + 4;
    double *const r2 = eigen + 8;
    double *const r3 = eigen + 12;
    NormalizeRow(r0);
    SubtractRowProjection(r1, r0);
    NormalizeRow(r1);
    SubtractRowProjection(r2, r0);
    SubtractRowProjection(r2, r1);
    NormalizeRow(r2);
    SubtractRowProjection(r3, r0);
    SubtractRowProjection(r3, r1);
    SubtractRowProjection(r3, r2);
    NormalizeRow(r3);
}

}
namespace NRadEngine {
unsigned int CGeoMath::SweptSphereSegmentCollision(const C3Vector &q0, const C3Vector &q1, const C3Vector &p,
                                                   const C3Vector &v, float radius, float &toc, C3Vector &poc,
                                                   C3Vector &nrm) {
    C3Vector pq = p - q0;
    C3Vector qq = q1 - q0;
    float rsmag = qq.SquaredMag();
    float rmag = CMath::Sqrt(rsmag);
    if (rmag < 1.1920929e-07f)
        return SweptSpherePointCollision((q0 + q1) * 0.5f, p, v, radius, toc, poc, nrm);
    C3Vector r = qq * (1.0f / rmag);
    C3Vector s = pq - C3Vector::Dot(pq, r) * r;
    C3Vector w = v - C3Vector::Dot(v, r) * r;
    float a = w.SquaredMag();
    float b = 2.0f * C3Vector::Dot(s, w);
    float c = s.SquaredMag() - radius * radius;
    float s0, s1;
    if (SolveQuadratic(a, b, c, s0, s1)) {
        toc = CMath::Min(s0, s1);
        const float tmax = CMath::Max(s0, s1);
        if (toc > 1.0f || tmax < 0.0f)
            return 0;
        toc = CMath::Max(toc, 0.0f);
    } else {
        toc = 0.0f;
    }
    poc = p + v * toc;
    float rd = C3Vector::Dot(r, poc - q0);
    if (rd < 0.0f || rd > rmag)
        return 0;
    C3Vector cp = q0 + rd * r;
    nrm = poc - cp;
    float nmag = nrm.Mag();
    if (nmag < 1.1920929e-07f || nmag > radius + 1.1920929e-07f)
        return 0;
    nrm *= 1.0f / nmag;
    poc = cp + radius * nrm;
    return 1;
}
}

namespace NRadEngine {

unsigned int CGeoMath::SweptSphereTriangleCollision(const C3Vector &q0, const C3Vector &q1, const C3Vector &q2,
                                                    const C3Vector &p, const C3Vector &v, float radius, float &toc,
                                                    C3Vector &poc, C3Vector &nrm) {
    nrm = C3Vector::Cross(q0, q1, q2);
    float nrmmag = nrm.Mag();
    unsigned int degenerate = nrmmag < 1.1920929e-07f;
    if (!degenerate)
        nrm *= 1.0f / nrmmag;
    CPlane tpln(nrm, q0);
    float ndv = C3Vector::Dot(nrm, v);
    const C3Vector pv = p + v;
    float dp = tpln.DistSigned(p);
    float dq = tpln.DistSigned(pv);
    if (dp > radius && dq > radius)
        return 0;
    if (!degenerate) {
        if (CMath::Abs(ndv) < 1.1920929e-07f) {
            if (CMath::Abs(dq) >= radius)
                return 0;
            toc = 0.0f;
        } else {
            float toe;
            toc = (radius - dp) / ndv;
            toe = (-radius - dp) / ndv;
            if (toc > toe)
                swap(toc, toe);
            if (toc > 1.0f || toe < 0.0f)
                return 0;
            toc = CMath::Max(toc, 0.0f);
        }
        poc = CMath::Lerp(toc, p, pv);
        C3Vector ponp = tpln.Projection(poc);
        if (PointInTriangle(ponp, q0, q1, q2)) {
            poc = ponp + nrm * radius;
            return 1;
        }
    }
    C3Vector xpoc, xnrm;
    float xtoc;
    unsigned int found = SweptSphereSegmentCollision(q0, q1, p, v, radius, toc, poc, nrm);
    if (SweptSphereSegmentCollision(q1, q2, p, v, radius, xtoc, xpoc, xnrm) && (!found || xtoc < toc)) {
        found = 1;
        toc = xtoc;
        poc = xpoc;
        nrm = xnrm;
    }
    if (SweptSphereSegmentCollision(q2, q0, p, v, radius, xtoc, xpoc, xnrm) && (!found || xtoc < toc)) {
        found = 1;
        toc = xtoc;
        poc = xpoc;
        nrm = xnrm;
    }
    if (found)
        return 1;
    found = SweptSpherePointCollision(q0, p, v, radius, toc, poc, nrm);
    if (SweptSpherePointCollision(q1, p, v, radius, xtoc, xpoc, xnrm) && (!found || xtoc < toc)) {
        found = 1;
        toc = xtoc;
        poc = xpoc;
        nrm = xnrm;
    }
    if (SweptSpherePointCollision(q2, p, v, radius, xtoc, xpoc, xnrm) && (!found || xtoc < toc)) {
        found = 1;
        toc = xtoc;
        poc = xpoc;
        nrm = xnrm;
    }
    return found;
}

}
namespace NRadEngine {
unsigned int CGeoMath::ResolvePointInSweptSphere(const CSphere &from, const CSphere &to, C3Vector &p, float rad) {
    unsigned int result = 0;
    CSphere s0 = from;
    CSphere s1 = to;
    s0.r += rad;
    s1.r += rad;
    if (s0.r > s1.r)
        swap(s0, s1);
    C3Vector dir = s0.c - s1.c;
    const float dirsm = dir.SquaredMag();
    float dirm = CMath::Sqrt(dirsm);
    const float dif = s1.r - s0.r;
    const unsigned int hascone = dif > 1.1920929e-07f && dirm > 1.1920929e-07f;
    C3Vector conetip(0.0f);
    float conecos = 0.0f;
    float radratio = 1.0f;
    if (hascone) {
        const float tipdist = dirm * s0.r / dif;
        const float hyp = tipdist + dirm;
        const float side = CMath::Sqrt(hyp * hyp - s1.r * s1.r);
        radratio = hyp / side;
        const float scale = tipdist / dirm + 1.0f;
        conetip = s1.c + dir * scale;
        conecos = s1.r / hyp;
    }
    const C3Vector up(0.0f, 1.0f, 0.0f);
    if (dif >= dirm) {
        dir = p - s1.c;
        dirm = dir.Mag();
        if (dirm < 1.1920929e-07f) {
            dirm = 1.1920929e-07f;
            dir = C3Vector(0.0f, 1.1920929e-07f, 0.0f);
        }
        if (dirm < s1.r) {
            p = s1.c + dir * (1.0f / dirm) * s1.r;
            result = 1;
        }
    } else {
        const float t = C3Vector::Dot(p - s1.c, dir) / dirsm;
        const float dist = t * dirm;
        if (dist >= -s1.r && dist <= dirm + s0.r) {
            C3Vector s0dif = p - s0.c;
            C3Vector s1dif = p - s1.c;
            const float s0mag = s0dif.Mag();
            const float s1mag = s1dif.Mag();
            if (s0mag < 1.1920929e-07f) {
                p = s0.c + dir * (1.0f / dirm) * s0.r;
                result = 1;
            } else if (s1mag < 1.1920929e-07f) {
                p = s1.c - dir * (1.0f / dirm) * s1.r;
                result = 1;
            } else {
                const C3Vector s0dir = s0dif / s0mag;
                const C3Vector dirn = dir / dirm;
                const float s0cos = C3Vector::Dot(s0dir, dirn);
                if (s0cos > conecos) {
                    if (s0mag < s0.r) {
                        s0dif *= s0.r / s0mag;
                        p = s0.c + s0dif;
                        result = 1;
                    }
                } else {
                    const C3Vector s1dir = s1dif / s1mag;
                    const float s1cos = C3Vector::Dot(s1dir, dirn);
                    if (s1cos < conecos) {
                        if (s1mag < s1.r) {
                            s1dif *= s1.r / s1mag;
                            p = s1.c + s1dif;
                            result = 1;
                        }
                    } else {
                        const float r = CMath::Lerp(t, s1.r, s0.r) * radratio;
                        const C3Vector axispos = t * dir + s1.c;
                        C3Vector out = p - axispos;
                        float outm = out.Mag();
                        if (outm < r) {
                            if (outm < 1.1920929e-07f) {
                                out = dir.Perp();
                                outm = out.Mag();
                            }
                            out *= r / outm;
                            C3Vector pos = axispos + out;
                            if (hascone) {
                                const C3Vector cone = conetip - (axispos + out);
                                pos -= C3Vector::ProjectionOnVector(pos - p, cone);
                            }
                            p = pos;
                            result = 1;
                        }
                    }
                }
            }
        }
    }
    return result;
}
}

namespace NRadEngine {

unsigned int CGeoMath::Barycentrics(const C3Vector &pt, const C3Vector &t0, const C3Vector &t1, const C3Vector &t2,
                                    float &u, float &v, float &w) {
    C3lVector e0(t1 - t0), e1(t2 - t0), e2(pt - t0);
    double d00 = C3lVector::Dot(e0, e0);
    double d01 = C3lVector::Dot(e0, e1);
    double d11 = C3lVector::Dot(e1, e1);
    double d20 = C3lVector::Dot(e2, e0);
    double d21 = C3lVector::Dot(e2, e1);
    double denom = d00 * d11 - d01 * d01;
    if (CMath::Abs(denom) > 2.220446049250313e-16) {
        denom = 1.0 / denom;
        v = (float)((d11 * d20 - d01 * d21) * denom);
        w = (float)((d00 * d21 - d01 * d20) * denom);
        u = 1.0f - v - w;
        return 1;
    }
    u = v = w = 1.0f / 3.0f;
    return 0;
}
}

namespace NRadEngine {
unsigned int CGeoMath::PointInTriangle(const C3Vector &p, const C3Vector &t0, const C3Vector &t1, const C3Vector &t2) {
    const C3Vector e0 = t1 - t0;
    const C3Vector e1 = t2 - t0;
    const C3Vector d = t0 - p;
    const float a00 = C3Vector::Dot(e0, e0);
    const float a01 = C3Vector::Dot(e0, e1);
    const float a11 = C3Vector::Dot(e1, e1);
    const float b0 = C3Vector::Dot(d, e0);
    const float b1 = C3Vector::Dot(d, e1);
    const float s = a01 * b1 - a11 * b0;
    const float t = a01 * b0 - a00 * b1;
    return s >= 0.0f && t >= 0.0f && s + t <= CMath::Abs(a00 * a11 - a01 * a01);
}
}

namespace NRadEngine {
unsigned int CGeoMath::PointInTriangleL(const C3Vector &p, const C3Vector &t0, const C3Vector &t1, const C3Vector &t2) {
    const C3lVector t0l(t0);
    const C3lVector e0 = C3lVector(t1) - t0l;
    const C3lVector e1 = C3lVector(t2) - t0l;
    const C3lVector d = t0l - C3lVector(p);
    const double a00 = C3lVector::Dot(e0, e0);
    const double a01 = C3lVector::Dot(e0, e1);
    const double a11 = C3lVector::Dot(e1, e1);
    const double b0 = C3lVector::Dot(d, e0);
    const double b1 = C3lVector::Dot(d, e1);
    const double s = a01 * b1 - a11 * b0;
    const double t = a01 * b0 - a00 * b1;
    return s >= 0.0 && t >= 0.0 && s + t <= CMath::Abs(a00 * a11 - a01 * a01);
}
}

namespace NRadEngine {
template <class T0, class T1>
void CGeoMath::PrepareOrientation(C34Matrix &mat, const C3Vector &pos, const T0 &parts, const T1 &offsets, const C44Matrix &offt, float k, SCluster clust) {
    if (!clust.indices) {
        for (unsigned __int64 i = 0; i < parts.Used(); ++i)
            PrepareOrientation_(mat, parts[i] - pos, offsets[i] * offt, k);
    } else if (!clust.weights) {
        for (unsigned __int64 i = 0; i < clust.count; ++i)
            PrepareOrientation_(mat, clust.Get(parts, i) - pos, offsets[i] * offt, k);
    } else {
        for (unsigned __int64 i = 0; i < clust.count; ++i)
            PrepareOrientation_(mat, clust.Get(parts, i) - pos, offsets[i] * offt, k * clust.Weight(i));
    }
}
C3Vector CGeoMath::BiasedEdgeNormal(const C3Vector &e0, const C3Vector &e1, const C3Vector &p0, const C3Vector &p1) {
    const C3Vector n = C3Vector::Cross(e0, e1, p0) + C3Vector::Cross(e0, p1, e1);
    const float mag = n.Mag();
    if (mag > FLT_EPSILON)
        return n * 1.0f / mag;
    else
        return C3Vector(0.0f);
}
void CGeoMath::BoundingBox(const SVectors &points, C3Vector &center, C3Vector axes[3], C3Vector &mn, C3Vector &mx) {
    RAD_ASSERT(points.count > 0);
    float cov[6];
    C3Vector com(0.0f);
    Covariance(points, com, cov);
    SymmetricEigenvectors(cov, axes[0], axes[1], axes[2]);
    center = GeometricCentroid(points, com, axes[0], axes[1], axes[2]);
    mn.Set(HUGE_VALF, HUGE_VALF, HUGE_VALF);
    mx.Set(-HUGE_VALF, -HUGE_VALF, -HUGE_VALF);
    for (unsigned __int64 i = 0; i < points.count; i++) {
        const C3Vector d = points[i] - center;
        for (unsigned __int64 j = 0; j < 3; j++) {
            const float t = d.Dot(axes[j]);
            if (t > mx[j])
                mx[j] = t;
            if (t < mn[j])
                mn[j] = t;
        }
    }
}
void CGeoMath::Covariance(const SVectors &points, C3Vector &com, float cov[6]) {
    RAD_ASSERT(points.count > 0);
    for (unsigned __int64 i = 0; i < 6; i++)
        cov[i] = 0.0f;
    com = points[0];
    for (unsigned __int64 i = 1; i < points.count; i++)
        com += points[i];
    com *= 1.0f / (float)points.count;
    for (unsigned __int64 i = 0; i < points.count; i++) {
        const C3Vector d = points[i] - com;
        cov[0] += d.x * d.x;
        cov[1] += d.x * d.y;
        cov[2] += d.x * d.z;
        cov[3] += d.y * d.y;
        cov[4] += d.y * d.z;
        cov[5] += d.z * d.z;
    }
}
static void SymmetricEigenPair(float *m, float value, C3Vector &e0, C3Vector &e1) {
    unsigned __int64 row = 1;
    unsigned __int64 col = 1;
    const float d0 = m[0] - value;
    float best = CMath::Abs(d0);
    if (CMath::Abs(m[1]) > best) {
        best = CMath::Abs(m[1]);
        row = 1;
        col = 2;
    }
    if (CMath::Abs(m[2]) > best) {
        best = CMath::Abs(m[2]);
        row = 1;
        col = 3;
    }
    const float d1 = m[3] - value;
    if (CMath::Abs(d1) > best) {
        best = CMath::Abs(d1);
        row = 2;
        col = 2;
    }
    if (CMath::Abs(m[4]) > best) {
        best = CMath::Abs(m[4]);
        row = 2;
        col = 3;
    }
    const float d2 = m[5] - value;
    if (CMath::Abs(d2) > best) {
        row = 3;
        col = 3;
    }
    switch (row) {
    case 1:
        if (col == 3) {
            e0.Set(m[2], 0.0f, -d0);
            e1.Set(-m[1] * d0, d0 * d0 + m[2] * m[2], -m[1] * m[2]);
        } else {
            e0.Set(-m[1], d0, 0.0f);
            e1.Set(-m[2] * d0, -m[2] * m[1], d0 * d0 + m[1] * m[1]);
        }
        break;
    case 2:
        e0.Set(0.0f, -m[4], d1);
        e1.Set(d1 * d1 + m[4] * m[4], -m[1] * d1, -m[1] * m[4]);
        break;
    case 3:
        e0.Set(0.0f, -d2, m[4]);
        e1.Set(m[4] * m[4] + d2 * d2, -m[2] * m[4], -m[2] * d2);
        break;
    }
}
static void SymmetricEigenvector(float *m, float value, C3Vector &e) {
    const float a = m[0] - value;
    const float b = m[1];
    const float c = m[2];
    const float d = m[3] - value;
    const float f = m[4];
    const float g = m[5] - value;
    const float k00 = d * g - f * f;
    float best = CMath::Abs(k00);
    unsigned __int64 row = 1;
    const float k01 = c * f - b * g;
    if (CMath::Abs(k01) > best) {
        best = CMath::Abs(k01);
        row = 2;
    }
    const float k02 = b * f - c * d;
    if (CMath::Abs(k02) > best) {
        best = CMath::Abs(k02);
        row = 3;
    }
    const float k11 = a * g - c * c;
    if (CMath::Abs(k11) > best) {
        best = CMath::Abs(k11);
        row = 2;
    }
    const float k12 = b * c - f * a;
    if (CMath::Abs(k12) > best) {
        best = CMath::Abs(k12);
        row = 3;
    }
    const float k22 = a * d - b * b;
    if (CMath::Abs(k22) > best) {
        best = CMath::Abs(k22);
        row = 3;
    }
    if (row == 1)
        e.Set(k00, k01, k02);
    else if (row == 2)
        e.Set(k01, k11, k12);
    else
        e.Set(k02, k12, k22);
}
void CGeoMath::SymmetricEigenvectors(float m[6], C3Vector &e0, C3Vector &e1, C3Vector &e2) {
    const float tr = m[0] + m[3] + m[5];
    const float m11 = m[1] * m[1];
    const float m22 = m[2] * m[2];
    const float m44 = m[4] * m[4];
    const float m03 = m[0] * m[3];
    const float c1 = m03 - m11 + m[0] * m[5] - m22 + m[3] * m[5] - m44;
    const float c0 = m03 * m[5] + 2.0f * m[1] * m[2] * m[4] - m[0] * m44 - m[3] * m22 - m[5] * m11;
    const float tr2 = tr * tr;
    const float q = (9.0f * c1 * tr - 2.0f * tr2 * tr - 27.0f * c0) / 27.0f;
    const float h = q * 0.5f;
    const float third = tr / 3.0f;
    float r = CMath::Pow(CMath::Abs(h), 0.333333343f);
    if (h < 0.0f)
        r = -r;
    const float pair = third + r;
    SymmetricEigenPair(m, pair, e0, e1);
    const float single = third - 2.0f * r;
    if (single > pair) {
        e2 = e1;
        e1 = e0;
        SymmetricEigenvector(m, single, e0);
    } else {
        SymmetricEigenvector(m, single, e2);
    }
    if (e0.SquaredMag() < FLT_EPSILON || e1.SquaredMag() < FLT_EPSILON || e2.SquaredMag() < FLT_EPSILON) {
        e0.Set(1.0f, 0.0f, 0.0f);
        e1.Set(0.0f, 1.0f, 0.0f);
        e2.Set(0.0f, 0.0f, 1.0f);
    } else {
        e0.Normalize();
        e1.Normalize();
        e2.Normalize();
        if (e0.Cross(e1).Dot(e2) < 0.0f)
            e2 = -e2;
    }
}
C3Vector CGeoMath::GeometricCentroid(const SVectors &points, const C3Vector &com, const C3Vector &e0, const C3Vector &e1, const C3Vector &e2) {
    RAD_ASSERT(points.count > 0);
    C34Matrix basis(false);
    C34Matrix inv(false);
    basis.Row0() = e0;
    basis.Row1() = e1;
    basis.Row2() = e2;
    basis.Row3() = com;
    const float det = basis.Determinant();
    if (CMath::Abs(det) > 2.0f * FLT_EPSILON) {
        inv = basis.Adjoint() * (1.0f / det);
    } else {
        inv.Identity();
        inv.Row3() = -com;
    }
    const C3Vector p = points[0] * inv;
    CBox box(p, p);
    for (unsigned __int64 i = 1; i < points.count; i++)
        box.Unite(points[i] * inv);
    return box.Center() * basis;
}
void CGeoMath::BoundingCapsule(const SVectors &points, C3Vector &center, C3Vector &axis, float &mn, float &mx, float &radius) {
    BoundingCylinder(points, center, axis, mn, mx, radius);
    mn = HUGE_VALF;
    mx = -HUGE_VALF;
    const float r2 = radius * radius;
    for (unsigned __int64 i = 0; i < points.count; i++) {
        const C3Vector d = points[i] - center;
        const float t = d.Dot(axis);
        const C3Vector along = t * axis;
        const C3Vector perp = d - along;
        const float h = CMath::Sqrt(CMath::Max(r2 - perp.SquaredMag(), 0.0f));
        if (t + h < mn)
            mn = t + h;
        if (t - h > mx)
            mx = t - h;
    }
}
void CGeoMath::BoundingCylinder(const SVectors &points, C3Vector &center, C3Vector &axis, float &mn, float &mx, float &radius) {
    RAD_ASSERT(points.count > 0);
    float cov[6];
    C3Vector com(0.0f);
    C3Vector e1(0.0f);
    C3Vector e2(0.0f);
    Covariance(points, com, cov);
    SymmetricEigenvectors(cov, axis, e1, e2);
    center = GeometricCentroid(points, com, axis, e1, e2);
    float r2 = 0.0f;
    mn = HUGE_VALF;
    mx = -HUGE_VALF;
    for (unsigned __int64 i = 0; i < points.count; i++) {
        const C3Vector d = points[i] - center;
        const float t = d.Dot(axis);
        if (t > mx)
            mx = t;
        if (t < mn)
            mn = t;
        const C3Vector along = d.Dot(axis) * axis;
        const C3Vector perp = d - along;
        const float s = perp.SquaredMag();
        if (s > r2)
            r2 = s;
    }
    radius = CMath::Sqrt(r2);
}
C33Matrix CGeoMath::ComputeNormedTransform(const C33Matrix &iq, const C3Vector &com, const SVectors &parts, const SVectors &offsets, SCluster clust) {
    C33Matrix m(0.0f);
    const float weight = PrepareTransformation(m, com, parts, offsets, clust);
    return FinalizeTransformation(m * (1.0f / weight), iq);
}
float CGeoMath::PrepareTransformation(C33Matrix &m, const C3Vector &com, const SVectors &parts, const SVectors &offsets, SCluster clust) {
    if (!clust.indices) {
        for (unsigned __int64 i = 0; i < parts.count; ++i)
            PrepareTransformation_(m, parts[i] - com, offsets[i]);
        return (float)parts.count;
    } else if (!clust.weights) {
        for (unsigned __int64 i = 0; i < clust.count; ++i)
            PrepareTransformation_(m, clust.Get(parts, i) - com, offsets[i]);
        return (float)parts.count;
    } else {
        float sum = 0.0f;
        for (unsigned __int64 i = 0; i < clust.count; ++i) {
            const float weight = clust.Weight(i);
            PrepareTransformation_(m, clust.Get(parts, i) - com, offsets[i], weight);
            sum += weight;
        }
        return sum;
    }
}
C33Matrix CGeoMath::ComputeTransformation(const C33Matrix &iq, const C3Vector &com, const SVectors &parts, const SVectors &offsets, SCluster clust) {
    C33Matrix m(0.0f);
    PrepareTransformation(m, com, parts, offsets, clust);
    return FinalizeTransformation(m, iq);
}
C33Matrix CGeoMath::CovBasis(const SVectors &points) {
    float cov[6];
    C3Vector com(0.0f);
    C33Matrix m;
    Covariance(points, com, cov);
    SymmetricEigenvectors(cov, m.Row0(), m.Row1(), m.Row2());
    return m;
}
C33Matrix CGeoMath::CovBasis(const C33Matrix &inertia) {
    C33Matrix m = C33Matrix(inertia.Trace() * 0.5f) - inertia;
    float cov[6] = {m.a0, m.a1, m.a2, m.b1, m.b2, m.c2};
    SymmetricEigenvectors(cov, m.Row0(), m.Row1(), m.Row2());
    return m;
}
float CGeoMath::DistToLine(const C3Vector &p, const C3Vector &a, const C3Vector &b) {
    const C3Vector pa = p - a;
    const C3Vector pb = p - b;
    const C3Vector ba = b - a;
    const float denom = ba.Mag();
    RAD_ASSERT(CMath::Abs(denom) > FLT_EPSILON);
    const float num = C3Vector::Cross(pa, pb).Mag();
    return num / denom;
}
C3Vector CGeoMath::TriangleNormal(const C3Vector &a, const C3Vector &b, const C3Vector &c) {
    const C3Vector n = C3Vector::Cross(a, b, c);
    const float mag = n.Mag();
    if (mag > FLT_EPSILON)
        return n * 1.0f / mag;
    else
        return C3Vector(0.0f);
}
float CGeoMath::EdgeConvexity(const C3Vector &e0, const C3Vector &e1, const C3Vector &p0, const C3Vector &p1) {
    const C3Vector n = TriangleNormal(e0, e1, p0);
    C3Vector d = p1 - e0;
    d -= C3Vector::ProjectionOnVector(d, e1 - e0);
    const float mag = d.Mag();
    if (mag > FLT_EPSILON)
        d *= 1.0f / mag;
    else
        d = 0.0f;
    return -C3Vector::Dot(n, d);
}
C3Vector CGeoMath::EdgeNormal(const C3Vector &e0, const C3Vector &e1, const C3Vector &p0, const C3Vector &p1) {
    return (TriangleNormal(e0, e1, p0) + TriangleNormal(e0, p1, e1)).Normalized();
}
CQuaternion &CGeoMath::FastOrientFromTransform(const C33Matrix &m, CQuaternion &q) {
    C33Matrix r(false);
    for (unsigned __int64 i = 0; i < 64; i++) {
        q.ToRotationMatrix(r);
        C3Vector omega = C3Vector::Cross(r.Row0(), m.Row0()) + C3Vector::Cross(r.Row1(), m.Row1()) + C3Vector::Cross(r.Row2(), m.Row2());
        const float dot = CMath::Abs(C3Vector::Dot(r.Row0(), m.Row0()) + C3Vector::Dot(r.Row1(), m.Row1()) + C3Vector::Dot(r.Row2(), m.Row2()));
        omega *= 1.0f / (dot + 1e-9f);
        if (omega.Mag() < 1e-9f)
            break;
        q = (CQuaternion::QFromAngleAxis(omega) * q).Normalized();
    }
    return q;
}
unsigned int CGeoMath::NonPenetrationFilter(const C3Vector &a0, const C3Vector &b0, const C3Vector &c0, const C3Vector &p0, const C3Vector &a1, const C3Vector &b1, const C3Vector &c1, const C3Vector &p1, float eps) {
    const float neg = -eps;
    const C3Vector n0 = C3Vector::Cross(a0, b0, c0);
    const C3Vector n1 = C3Vector::Cross(a1, b1, c1);
    const C3Vector dn = C3Vector::Cross(a1 - a0, b1 - b0, c1 - c0);
    const C3Vector nm = (n0 + n1 - dn) * 0.5f;
    const C3Vector d0 = p0 - a0;
    const C3Vector d1 = p1 - a1;
    const float t0 = C3Vector::Dot(n0, d0);
    const float t1 = C3Vector::Dot(n1, d1);
    const float t2 = C3Vector::Dot(nm, d0);
    const float t3 = C3Vector::Dot(nm, d1);
    const float t4 = C3Vector::Dot(n1, d0);
    const float t5 = C3Vector::Dot(n0, d1);
    if ((t0 > eps && t1 > eps && 2.0f * t2 + t5 > eps && 2.0f * t3 + t4 > eps) || (t0 < neg && t1 < neg && 2.0f * t2 + t5 < neg && 2.0f * t3 + t4 < neg))
        return 1;
    return 0;
}
CQuaternion CGeoMath::Orientation(const C3Vector &pos, const SVectors &parts, const SVectors &offsets, const C3Vector &offt, SEigenBasis &eigen, SCluster clust) {
    C34Matrix mat(0.0f);
    PrepareOrientation(mat, pos, parts, offsets, offt, 1.0f, clust, 0);
    return FinalizeOrientation(mat, eigen);
}
CQuaternion CGeoMath::Orientation(const C3Vector &pos, const SVectors &parts, const SVectors &offsets, const C34Matrix &offt, SEigenBasis &eigen, SCluster clust) {
    C34Matrix mat(0.0f);
    PrepareOrientation(mat, pos, parts, offsets, offt, 1.0f, clust, 0);
    return FinalizeOrientation(mat, eigen);
}
CQuaternion CGeoMath::Orientation(const C3Vector &pos, const SVectors &parts, const SVectors &offsets, const C44Matrix &offt, SEigenBasis &eigen, SCluster clust) {
    C34Matrix mat(0.0f);
    PrepareOrientation(mat, pos, parts, offsets, offt, 1.0f, clust);
    return FinalizeOrientation(mat, eigen);
}
float CGeoMath::PrepareTransformation(C33Matrix &m, C33Matrix &q, const C3Vector &com, const SVectors &parts, const SVectors &offsets, SCluster clust) {
    if (!clust.indices) {
        for (unsigned __int64 i = 0; i < parts.count; ++i)
            PrepareTransformation_(m, q, parts[i] - com, offsets[i]);
        return (float)parts.count;
    } else if (!clust.weights) {
        for (unsigned __int64 i = 0; i < clust.count; ++i)
            PrepareTransformation_(m, q, clust.Get(parts, i) - com, offsets[i]);
        return (float)parts.count;
    } else {
        float sum = 0.0f;
        for (unsigned __int64 i = 0; i < clust.count; ++i) {
            const float weight = clust.Weight(i);
            PrepareTransformation_(m, q, clust.Get(parts, i) - com, offsets[i], weight);
            sum += weight;
        }
        return sum;
    }
}
float CGeoMath::PrepareTransformation(C33Matrix &m, const SVectors &parts, SCluster clust) {
    if (!clust.indices || !clust.weights) {
        for (unsigned __int64 i = 0; i < parts.count; ++i)
            PrepareTransformation_(m, parts[i], parts[i]);
        return (float)parts.count;
    } else {
        float sum = 0.0f;
        for (unsigned __int64 i = 0; i < clust.count; ++i) {
            const float weight = clust.Weight(i);
            PrepareTransformation_(m, parts[i], parts[i], weight);
            sum += weight;
        }
        return sum;
    }
}
unsigned int CGeoMath::ResolveAngleConstraints(CQuaternion ref, CQuaternion &q, float maxx, float maxy, float maxz, unsigned __int64 iterations) {
    for (unsigned __int64 i = 0; i < iterations; i++) {
        const CQuaternion rel = q.Conjugate() * ref;
        C33Matrix m;
        ToRotation_(rel, m);
        C3Vector omega(0.0f);
        float n = 0.0f;
        const float cx = CMath::Clamp<float>(m.a0, -1.0f, 1.0f);
        const float cy = CMath::Clamp<float>(m.b1, -1.0f, 1.0f);
        const float cz = CMath::Clamp<float>(m.c2, -1.0f, 1.0f);
        const float ax = CMath::ArcCos(cx);
        const float ay = CMath::ArcCos(cy);
        const float az = CMath::ArcCos(cz);
        const float sx = CMath::Sqrt(m.a1 * m.a1 + m.a2 * m.a2);
        const float sy = CMath::Sqrt(m.b2 * m.b2 + m.b0 * m.b0);
        const float sz = CMath::Sqrt(m.c0 * m.c0 + m.c1 * m.c1);
        if (ax > maxx && sx > FLT_EPSILON) {
            omega += C3Vector(0.0f, -m.a2, m.a1) * ((ax - maxx) / sx);
            n += 1.0f;
        }
        if (ay > maxy && sy > FLT_EPSILON) {
            omega += C3Vector(m.b2, 0.0f, -m.b0) * ((ay - maxy) / sy);
            n += 1.0f;
        }
        if (az > maxz && sz > FLT_EPSILON) {
            omega += C3Vector(-m.c1, m.c0, 0.0f) * ((az - maxz) / sz);
            n += 1.0f;
        }
        if (n == 0.0f)
            return 1;
        omega *= 1.0f / n;
        q *= CQuaternion::QFromAngleAxis(omega);
    }
    return 0;
}
unsigned int CGeoMath::SolveCycTriDiagonal(unsigned __int64 n, float *a, float *b, float *c, float *d, float *x) {
    if (n < 3 || CMath::Abs(b[0]) < FLT_EPSILON)
        return 0;
    float *last = c + n - 1;
    x[0] = a[0];
    const unsigned __int64 e = n - 1;
    unsigned __int64 j = 0;
    unsigned __int64 i = 1;
    float r, s;
    while (i < n - 2) {
        r = a[i] / b[j];
        b[i] -= r * c[j];
        d[i] -= r * d[j];
        if (CMath::Abs(b[i]) < FLT_EPSILON)
            return 0;
        s = *last / b[j];
        b[e] -= s * x[j];
        d[e] -= s * d[j];
        x[i] = -r * x[j];
        *last = -s * c[i];
        i++;
        j++;
    }
    r = a[i] / b[j];
    b[i] -= r * c[j];
    d[i] -= r * d[j];
    if (CMath::Abs(b[i]) < FLT_EPSILON)
        return 0;
    s = *last / b[j];
    b[e] -= s * x[j];
    d[e] -= s * d[j];
    x[i] = c[i] = c[i] - r * x[j];
    a[e] -= s * c[i];
    i++;
    j++;
    r = a[i] / b[j];
    b[i] -= r * c[j];
    d[i] -= r * d[j];
    if (CMath::Abs(b[i]) < FLT_EPSILON)
        return 0;
    x[e] = d[e] / b[e];
    i = e - 1;
    x[i] = (d[i] - c[i] * x[e]) / b[i];
    for (j = i - 1; i > 0; i--, j--)
        x[j] = (d[j] - c[j] * x[i] - x[j] * x[e]) / b[j];
    return 1;
}
unsigned int CGeoMath::SolveTriDiagonal(unsigned __int64 n, float *a, float *b, float *c, float *d, float *x) {
    if (n < 3 || CMath::Abs(b[0]) < FLT_EPSILON)
        return 0;
    for (unsigned __int64 i = 1; i < n; i++) {
        const float r = a[i] / b[i - 1];
        b[i] -= r * c[i - 1];
        d[i] -= r * d[i - 1];
        if (CMath::Abs(b[i]) < FLT_EPSILON)
            return 0;
    }
    x[n - 1] = d[n - 1] / b[n - 1];
    for (unsigned __int64 i = n - 1; i > 0; i--)
        x[i - 1] = (d[i - 1] - c[i - 1] * x[i]) / b[i - 1];
    return 1;
}
unsigned int CGeoMath::SphereEdgeIntersection(const CSphere &s, C3Vector &e0, C3Vector &e1) {
    const float r2 = s.r * s.r;
    const C3Vector d = e0 - s.c;
    const C3Vector e = e1 - e0;
    const float a = e.SquaredMag();
    const float b = 2.0f * C3Vector::Dot(d, e);
    const float c = d.SquaredMag() - r2;
    float t0, t1;
    if (!SolveQuadratic(a, b, c, t0, t1) || t0 > 1.0f || t1 < 0.0f)
        return 0;
    if (t1 < 1.0f)
        e1 = e0 + t1 * e;
    if (t0 > 0.0f)
        e0 += t0 * e;
    return 1;
}
void CGeoMath::StretchAngleConstraints(CQuaternion ref, CQuaternion q, float &maxx, float &maxy, float &maxz) {
    const CQuaternion rel = q.Conjugate() * ref;
    const float xx = 2.0f * rel.x * rel.x;
    const float yy = 2.0f * rel.y * rel.y;
    const float zz = 2.0f * rel.z * rel.z;
    const float cx = CMath::Clamp<float>(1.0f - (yy + zz), -1.0f, 1.0f);
    const float cy = CMath::Clamp<float>(1.0f - (xx + zz), -1.0f, 1.0f);
    const float cz = CMath::Clamp<float>(1.0f - (xx + yy), -1.0f, 1.0f);
    const float ax = CMath::ArcCos(cx);
    const float ay = CMath::ArcCos(cy);
    const float az = CMath::ArcCos(cz);
    maxx = CMath::Max(ax, maxx);
    maxy = CMath::Max(ay, maxy);
    maxz = CMath::Max(az, maxz);
}
static float TriCircArea2(const CSphere &s, C3Vector a, C3Vector b, C3Vector c, float r2) {
    if (C3Vector::Cross(a, b, c).Mag() < FLT_EPSILON)
        return 0.0f;
    C3Vector b1 = b;
    C3Vector c1 = c;
    CGeoMath::SphereEdgeIntersection(s, a, b);
    CGeoMath::SphereEdgeIntersection(s, a, c);
    if (CGeoMath::SphereEdgeIntersection(s, b1, c1)) {
        const float area = (C3Vector::Cross(a, b, b1) + C3Vector::Cross(a, b1, c1) + C3Vector::Cross(a, c1, c)).Mag();
        return area < FLT_EPSILON ? area : area + CircSegArea2(b - s.c, b1 - s.c, r2) + CircSegArea2(c1 - s.c, c - s.c, r2);
    } else {
        const float area = C3Vector::Cross(a, b, c).Mag();
        return area < FLT_EPSILON ? area : area + CircSegArea2(b - s.c, c - s.c, r2);
    }
}
float CGeoMath::TriSphereArea2(const CSphere &s, const C3Vector &a, const C3Vector &b, const C3Vector &c, C3Vector *pos, C3Vector *normal) {
    C3Vector n = C3Vector::Cross(a, b, c);
    const float mag = n.Mag();
    if (mag < FLT_EPSILON) {
        if (pos)
            *pos = (a + b + c) / 3.0f;
        if (normal)
            *normal = 0.0f;
        return 0.0f;
    }
    n /= mag;
    unsigned int region;
    const C3Vector p = ClosestTrianglePoint(s.c, a, b, c, region);
    if (pos)
        *pos = p;
    if (normal)
        *normal = n;
    const float d2 = (p - s.c).SquaredMag();
    float r2 = s.r * s.r;
    if (d2 + FLT_EPSILON > r2)
        return 0.0f;
    const unsigned int in0 = (a - s.c).SquaredMag() <= r2;
    const unsigned int in1 = (b - s.c).SquaredMag() <= r2;
    const unsigned int in2 = (c - s.c).SquaredMag() <= r2;
    if (in0 && in1 && in2)
        return mag;
    CPlane plane(n, a);
    CSphere circ;
    circ.c = plane.Projection(s.c);
    const float h2 = (s.c - circ.c).SquaredMag();
    r2 = CMath::Max(0.0f, r2 - h2);
    circ.r = CMath::Sqrt(r2);
    if (in0)
        return TriCircArea2(circ, a, b, c, r2);
    else if (in1)
        return TriCircArea2(circ, b, c, a, r2);
    else if (in2)
        return TriCircArea2(circ, c, a, b, r2);
    else if (region == 4)
        return TriCircArea2(circ, p, b, c, r2) + TriCircArea2(circ, p, c, a, r2);
    else if (region == 5)
        return TriCircArea2(circ, p, a, b, r2) + TriCircArea2(circ, p, b, c, r2);
    else if (region == 6)
        return TriCircArea2(circ, p, c, a, r2) + TriCircArea2(circ, p, a, b, r2);
    else
        return TriCircArea2(circ, p, a, b, r2) + TriCircArea2(circ, p, b, c, r2) + TriCircArea2(circ, p, c, a, r2);
}
}
