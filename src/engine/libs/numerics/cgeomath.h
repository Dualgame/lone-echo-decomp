#pragma once
#include "engine/libs/containers/cmemblock.h"

#ifndef RAD_ASSERT
#define RAD_ASSERT(cond) do { } while (0)
#endif
#include "numerics/ckdop.h"
#include "numerics/c33matrix.h"
#include "numerics/c34matrix.h"
#include "containers/cflags.h"
#include "numerics/c3lvector.h"
#include "numerics/cray.h"
#include "numerics/csphere.h"
#include "numerics/cplane.h"
#include "numerics/c22matrix.h"

namespace NRadEngine {

class C44Matrix;
class CGeoMath {
public:
    struct SVectors {
        const char *first;
        unsigned __int64 stride;
        unsigned __int64 count;
        SVectors(const float *f, unsigned __int64 s, unsigned __int64 n) : first(reinterpret_cast<const char *>(f)), stride(s), count(n) {}
        SVectors(const C3Vector *v, unsigned __int64 n) : first(reinterpret_cast<const char *>(v)), stride(sizeof(C3Vector)), count(n) {}
        unsigned __int64 Used() const { return count; }
        const C3Vector & operator[](unsigned __int64 i) const { RAD_ASSERT(i < count); return *reinterpret_cast<const C3Vector *>(first + i * stride); }
    };
    struct SLerpVectors {
        SVectors v0;
        SVectors v1;
        float t;
        unsigned int padding;
        SLerpVectors(float at, const SVectors &a, const SVectors &b) : v0(a), v1(b), t(at), padding(0) { RAD_ASSERT(v0.Used() == v1.Used()); }
        C3Vector operator[](unsigned __int64 i) const { return CMath::Lerp(t, v0[i], v1[i]); }
        unsigned __int64 Used() const { return v0.Used(); }
    };
    struct SCluster {
        unsigned __int64 count;
        const unsigned short *indices;
        const float *weights;
        SCluster(unsigned __int64 n = 0, const unsigned short *i = 0, const float *w = 0) : count(n), indices(i), weights(w) {}
        float Weight(unsigned __int64 i) const { RAD_ASSERT(i < count); return weights[i]; }
        template <class T> C3Vector Get(const T &parts, unsigned __int64 i) const { RAD_ASSERT(i < count); return parts[indices[i]]; }
    };
    template <class T> struct STriangles {
        const char *first;
        unsigned __int64 stride;
        unsigned __int64 count;
        STriangles(const T *f, unsigned __int64 s, unsigned __int64 n) : first(reinterpret_cast<const char *>(f)), stride(s), count(n) {}
        void Indices(T &i0, T &i1, T &i2, unsigned __int64 index) const {
            RAD_ASSERT(index < count);
            const T *tri = reinterpret_cast<const T *>(reinterpret_cast<const char *>(first) + index * stride);
            i0 = tri[0];
            i1 = tri[1];
            i2 = tri[2];
        }
        template <class V> void Get(C3Vector &t0, C3Vector &t1, C3Vector &t2, const V &parts, unsigned __int64 index) const {
            RAD_ASSERT(index < count);
            const T *tri = reinterpret_cast<const T *>(reinterpret_cast<const char *>(first) + index * stride);
            t0 = parts[tri[0]];
            t1 = parts[tri[1]];
            t2 = parts[tri[2]];
        }
    };
    template <class V, class T> static float Volume(const V &, const STriangles<T> &, unsigned short);
    template <class V, class T> static float Area(const V &, const STriangles<T> &);
    struct SEigenBasis {
        double eigen[16];
    protected:
        static void NormalizeRow(double *__restrict r) {
            const double s = CMath::InvSqrt(r[0] * r[0] + r[1] * r[1] + r[2] * r[2] + r[3] * r[3]);
            r[0] *= s;
            r[1] *= s;
            r[2] *= s;
            r[3] *= s;
        }
        static void SubtractRowProjection(double *__restrict r, const double *__restrict b) {
            const double dot = r[0] * b[0] + r[1] * b[1] + r[2] * b[2] + r[3] * b[3];
            r[0] -= dot * b[0];
            r[1] -= dot * b[1];
            r[2] -= dot * b[2];
            r[3] -= dot * b[3];
        }
    public:
        SEigenBasis() { Reset(); }
        void Reset() {
            eigen[0] = eigen[5] = eigen[10] = eigen[15] = 1.0;
            eigen[1] = eigen[2] = eigen[3] = eigen[4] = 0.0;
            eigen[6] = eigen[7] = eigen[8] = eigen[9] = 0.0;
            eigen[11] = eigen[12] = eigen[13] = eigen[14] = 0.0;
        }
        void Orthonormalize();
    };
    struct SPoint {
        C3Vector v;
    };
    struct SDynPoint {
        SPoint q;
        SPoint p;
    };
    struct SEdge {
        SPoint p[2];
    };
    struct SDynEdge {
        SDynPoint p[2];
    };
    struct SEdgeCollision {
        SEdge e;
        SEdge f;
        SPoint ep;
        SPoint fp;
        C3Vector n;
        C22Matrix k;
        float toc;
        float d;
    };
    struct STriangle {
        SPoint p[3];
    };
    struct SDynTriangle {
        SDynPoint p[3];
    };
    struct STriCollision {
        SPoint p;
        STriangle t;
        SPoint tp;
        C3Vector k;
        C3Vector n;
        float toc;
        float d;
    };
    static void PrepareOrientation_(C34Matrix &mat, const C3Vector &a, const C3Vector b) {
        mat.Row0() += b.x * a; mat.Row1() += b.y * a; mat.Row2() += b.z * a;
        mat.Row3() += C3Vector::Cross(b, a);
    }
    static void PrepareOrientation_(C34Matrix &mat, const C3Vector &a, const C3Vector b, float k) {
        mat.Row0() += b.x * a * k; mat.Row1() += b.y * a * k; mat.Row2() += b.z * a * k;
        mat.Row3() += C3Vector::Cross(b, a) * k;
    }
    template <class T0, class T1>
    static void PrepareOrientation(C34Matrix &mat, const C3Vector &pos, const T0 &parts, const T1 &offsets) {
        for (unsigned __int64 i = 0; i < parts.count; ++i)
            PrepareOrientation_(mat, parts[i] - pos, offsets[i]);
    }
    template <class T0, class T1>
    static void PrepareOrientation(C34Matrix &mat, const C3Vector &pos, const T0 &parts, const T1 &offsets, SCluster clust);
    template <class T0, class T1>
    static void PrepareOrientation(C34Matrix &mat, const C3Vector &pos, const T0 &parts, const T1 &offsets, const C3Vector &offset, float mass, SCluster clust, unsigned int);
    template <class M, class S> static C33lMatrix ClosingImpulseMatrix(const C3Vector &pos, const C3Vector &com, S imass, const M &iit);
    template <class M, class S> static C3Vector ClosingImpulse(const C3Vector &p0, const C3Vector &p1, const C3Vector &com0, const C3Vector &com1, S im0, S im1, const M &iit0, const M &iit1);
    template <class M, class S> static C3Vector ClosingImpulse(const C3Vector &pos, const C3Vector &delta, const C3Vector &com, S imass, const M &iit) {
        return delta * ClosingImpulseMatrix(pos, com, imass, iit);
    }
    template <class T0, class T1>
    static void PrepareOrientation(C34Matrix &mat, const C3Vector &pos, const T0 &parts, const T1 &offsets, const C34Matrix &offt, float k, SCluster clust, unsigned int indexoffsets);
    template <class T> static float SupportMin(const C3Vector &dir, const T &parts, SCluster clust);
    template <class T> static float SupportMax(const C3Vector &dir, const T &parts, SCluster clust);
    static CQuaternion FinalizeOrientation(const C34Matrix &, SEigenBasis &);
    static CQuaternion Orientation(const C3Vector &, const SVectors &, const SVectors &, SEigenBasis &);
    static CQuaternion Orientation(const C3Vector &, const SVectors &, const SVectors &, SEigenBasis &, SCluster);
    static C3Vector ClosestTrianglePoint(const C3Vector &p, const C3Vector &t0, const C3Vector &t1, const C3Vector &t2) {
        unsigned int region;
        return ClosestTrianglePoint(p, t0, t1, t2, region);
    }
    static C3Vector ClosestTrianglePoint(const C3Vector &, const C3Vector &, const C3Vector &, const C3Vector &, unsigned int &);
    static float LinearizeStrength(float s, float e);
    static unsigned int Interferes(const CFlagsT<unsigned int, 1> &a, const CFlagsT<unsigned int, 1> &b, const CFlagsT<unsigned int, 1> &c,
                                   const CFlagsT<unsigned int, 1> &d) {
        return Interferes(a, d) && Interferes(b, c);
    }
    static unsigned int Interferes(const CFlagsT<unsigned int, 1> &a, const CFlagsT<unsigned int, 1> &b) {
        return b.True(0x80000000u) == a.True(b.Flags() & ~0x80000000u);
    }
    static unsigned int TriangleCollision(const C3Vector &, const C3Vector &, float, const C3Vector &, const C3Vector &, const C3Vector &, C3Vector &, C3Vector &,
                                          float &, __int64 &, unsigned int);
    static unsigned int EdgeCollision(const C3Vector &, const C3Vector &, const C3Vector &, const C3Vector &, C3Vector &,
                                      C3Vector &, float &, float &, float);
    static unsigned int SweptSpherePointCollision(const C3Vector &, const C3Vector &, const C3Vector &, float, float &,
                                                  C3Vector &, C3Vector &);
    static unsigned int SweptSphereSegmentCollision(const C3Vector &, const C3Vector &, const C3Vector &, const C3Vector &,
                                                    float, float &, C3Vector &, C3Vector &);
    static unsigned int SweptSphereTriangleCollision(const C3Vector &, const C3Vector &, const C3Vector &, const C3Vector &,
                                                     const C3Vector &, float, float &, C3Vector &, C3Vector &);
    static void ClosestPointsOnLines(const CRay &, const CRay &, C3Vector &, C3Vector &, float &, float &);
    static C3Vector ClosestPointOnSegment(const C3Vector &, const C3Vector &, const C3Vector &, float &);
    static void ClosestPointsOnSegments(const C3Vector &, const C3Vector &, const C3Vector &, const C3Vector &, C3Vector &, C3Vector &, float &, float &);
    static unsigned int PointInSweptSphere(const CSphere &, const CSphere &, const C3Vector &);
    static unsigned int ResolvePointInSweptSphere(const CSphere &, const CSphere &, C3Vector &, float);
    static CBox BoundsOfSweptSphere(const CSphere &from, const CSphere &to);
    static unsigned int Barycentrics(const C3Vector &, const C3Vector &, const C3Vector &, const C3Vector &, float &, float &,
                                     float &);
    static unsigned int PointInTriangle(const C3Vector &, const C3Vector &, const C3Vector &, const C3Vector &);
    static unsigned int PointInTriangleL(const C3Vector &, const C3Vector &, const C3Vector &, const C3Vector &);
    template <class T> static C3Vector CenterOfMassParticle(const T &parts, SCluster clust = SCluster());
    template <class M, class T> static void InertiaTensorParticle(M &tensor, const C3Vector &com, const T &parts, SCluster clust = SCluster());
    template <class M> static void OffsetInertiaTensor(M &tensor, const C3Vector &offset, float mass);
    template <class M> static unsigned int InverseTensor(M &out, const M &in);
    template <class T> static C3Vector LinearVelocity(const T &vels, SCluster clust = SCluster());
    template <class T0, class T1> static C3Vector AngularVelocity(const T0 &parts, const T1 &vels, SCluster clust = SCluster());
    template <class M, class T> static void AngularVelocityTensor(M &tensor, const C3Vector &com, const T &parts, SCluster clust = SCluster());
    template <class T0, class T1, class M> static C3Vector AngularVelocity(const C3Vector &com, const M &iit, const T0 &parts, const T1 &vels, SCluster clust);
    template <int N, class T> static CKDop<N> Bounds(const T &parts, float radius, SCluster clust = SCluster());
    static void ExpandTriangle(C3Vector &, C3Vector &, C3Vector &, float);
    template <class T, int BITS, int DIM, int N> struct SHash {
        static T Key(const T *k) {
            const T v = k[N];
            return ((v << (BITS / DIM * N)) ^ (v >> (BITS - BITS / DIM * N))) ^ SHash<T, BITS, DIM, N + 1>::Key(k);
        }
    };
    template <class T, int BITS, int DIM> struct SHash<T, BITS, DIM, DIM> {
        static T Key(const T *) { return 0; }
    };
    template <class T, int BITS, int DIM> static T ComputeHash(const T *k) { return (k[0] ^ SHash<T, BITS, DIM, 1>::Key(k)) & ((1 << BITS) - 1); }
    template <class T, int BITS> static T ComputeHash(T a, T b, T c) {
        const T k[3] = {a, b, c};
        return ComputeHash<T, BITS, 3>(k);
    }
    template <class T0, class T1>
    static void PrepareOrientation(C34Matrix &mat, const C3Vector &pos, const T0 &parts, const T1 &offsets, const C44Matrix &offt, float k, SCluster clust);
    static CQuaternion Orientation(const C3Vector &, const SVectors &, const SVectors &, const C3Vector &, SEigenBasis &, SCluster);
    static CQuaternion Orientation(const C3Vector &, const SVectors &, const SVectors &, const C34Matrix &, SEigenBasis &, SCluster);
    static CQuaternion Orientation(const C3Vector &, const SVectors &, const SVectors &, const C44Matrix &, SEigenBasis &, SCluster);
    static float PrepareTransformation(C33Matrix &, C33Matrix &, const C3Vector &, const SVectors &, const SVectors &, SCluster);
    static float PrepareTransformation(C33Matrix &, const C3Vector &, const SVectors &, const SVectors &, SCluster);
    static float PrepareTransformation(C33Matrix &, const SVectors &, SCluster);
    static C33Matrix FinalizeTransformation(const C33Matrix &, const C33Matrix &);
    static C33Matrix ComputeTransformation(const C33Matrix &, const C3Vector &, const SVectors &, const SVectors &, SCluster);
    static C33Matrix ComputeNormedTransform(const C33Matrix &, const C3Vector &, const SVectors &, const SVectors &, SCluster);
    static CQuaternion &FastOrientFromTransform(const C33Matrix &, CQuaternion &);
    static unsigned int ResolveAngleConstraints(CQuaternion, CQuaternion &, float, float, float, unsigned __int64);
    static void StretchAngleConstraints(CQuaternion, CQuaternion, float &, float &, float &);
    static unsigned int SolveTriDiagonal(unsigned __int64, float *, float *, float *, float *, float *);
    static unsigned int SolveCycTriDiagonal(unsigned __int64, float *, float *, float *, float *, float *);
    static unsigned int NonPenetrationFilter(const C3Vector &, const C3Vector &, const C3Vector &, const C3Vector &, const C3Vector &, const C3Vector &, const C3Vector &, const C3Vector &, float);
    static unsigned int SphereEdgeIntersection(const CSphere &, C3Vector &, C3Vector &);
    static float TriSphereArea2(const CSphere &, const C3Vector &, const C3Vector &, const C3Vector &, C3Vector *, C3Vector *);
    static float DistToLine(const C3Vector &, const C3Vector &, const C3Vector &);
    static C3Vector TriangleNormal(const C3Vector &, const C3Vector &, const C3Vector &);
    static float EdgeConvexity(const C3Vector &, const C3Vector &, const C3Vector &, const C3Vector &);
    static C3Vector EdgeNormal(const C3Vector &, const C3Vector &, const C3Vector &, const C3Vector &);
    static C3Vector BiasedEdgeNormal(const C3Vector &, const C3Vector &, const C3Vector &, const C3Vector &);
    static void Covariance(const SVectors &, C3Vector &, float[6]);
    static void SymmetricEigenvectors(float[6], C3Vector &, C3Vector &, C3Vector &);
    static C33Matrix CovBasis(const C33Matrix &);
    static C33Matrix CovBasis(const SVectors &);
    static C3Vector GeometricCentroid(const SVectors &, const C3Vector &, const C3Vector &, const C3Vector &, const C3Vector &);
    static void BoundingBox(const SVectors &, C3Vector &, C3Vector[3], C3Vector &, C3Vector &);
    static void BoundingCylinder(const SVectors &, C3Vector &, C3Vector &, float &, float &, float &);
    static void BoundingCapsule(const SVectors &, C3Vector &, C3Vector &, float &, float &, float &);
protected:
    template <class M> static void PrepareParticleTensor(M &it, const C3Vector &r, float mass);
    template <class M> static void FinalizeParticleTensor(M &it);
    template <class T> static T Epsilon();
};

}
namespace NRadEngine {
inline float CGeoMath::LinearizeStrength(float s, float e) { return s >= 1.0f ? 1.0f : 1.0f - CMath::Pow(1.0f - s, e); }
}
