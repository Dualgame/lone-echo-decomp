#pragma once
#ifndef RAD_ASSERT
#define RAD_ASSERT(cond) do { } while (0)
#endif
#include "numerics/cquaternion.h"
#include "essentials/padding.h"

namespace NRadEngine {

class C44Matrix;
class C34Matrix;
class CTransfQS;

class CTransfQ {
public:
    CQuaternion r;
    C3Vector t;
    float s;
    CTransfQ(const C3Vector &at = C3Vector(), const CQuaternion &ar = CQuaternion(), float as = 1.0f) : r(ar), t(at), s(as) {}
    explicit CTransfQ(const CTransfQS &q);
    const C3Vector &T() const { return t; }
    C3Vector &T() { return t; }
    const CQuaternion &R() const { return r; }
    CQuaternion &R() { return r; }
    float S() const { return s; }
    float &S() { return s; }
    void From(const C44Matrix &);
    void From(const C34Matrix &);
    void SetT(float x, float y, float z) { t.Set(x, y, z); }
    void SetT(const C3Vector &at) { SetT(at.x, at.y, at.z); }
    void OffsetT(const C3Vector &o) { t.x -= o.x; t.y -= o.y; t.z -= o.z; }
    void SetR(const CQuaternion &ar) { r = ar; }
    void SetS(float as) { s = as; }
    void SetI() { t = C3Vector(0.0f); r.Identity(); s = 1.0f; }
    void Prepend(const CTransfQ &);
    void Append(const CTransfQ &);
    static CTransfQ Combine(const CTransfQ &a, const CTransfQ &b) { CTransfQ c = a; c.Append(b); return c; }
    void Invert();
    CTransfQ Inverse() const { CTransfQ inv = *this; inv.Invert(); return inv; }
    void ToMatrix(C34Matrix &) const;
    void ToMatrix(C44Matrix &) const;
    void ToMatrixInverse(C34Matrix &) const;
    void ToMatrixInverse(C44Matrix &) const;
    void ToMatrixInverse(C33Matrix &) const;
    void Apply(C44Matrix &) const;
    static CTransfQ CalcChild(const CTransfQ &parent, const CTransfQ &local) { CTransfQ child = local; child.Append(parent); return child; }
    static CTransfQ CalcLocal(const CTransfQ &parent, const CTransfQ &world) { CTransfQ local = parent; local.Invert(); local.Prepend(world); return local; }
    static CTransfQ CalcDelta(const CTransfQ &from, const CTransfQ &to) { CTransfQ delta = from; delta.Invert(); delta.Append(to); return delta; }
    unsigned int operator==(const CTransfQ &) const;
    unsigned int operator!=(const CTransfQ &) const;
    static const CTransfQ identity;
    template <class I> int Inspect(I &);
};

unsigned int operator==(const C4Vector &, const C4Vector &);
inline unsigned int operator!=(const C4Vector &a, const C4Vector &b) { return a.Compare(b) != 0; }

inline void CTransfQ::Invert() {
    RAD_ASSERT(s != 0.0f);
    s = 1.0f / s;
    r = r.Conjugate();
    t = -t;
    t = t * r;
    t *= s;
}
inline void CTransfQ::Append(const CTransfQ &rhs) {
    t = t * rhs.R() * rhs.S() + rhs.T();
    r = rhs.r * r;
    s *= rhs.s;
}
inline void CTransfQ::Prepend(const CTransfQ &lhs) {
    C3Vector dt = lhs.T();
    dt *= s;
    dt = dt * r;
    t += dt;
    r *= lhs.r;
    s *= lhs.s;
}
inline unsigned int CTransfQ::operator==(const CTransfQ &rhs) const {
    return r == rhs.r && t == rhs.t && s == rhs.s;
}

inline C3Vector operator*(const C3Vector &v, const CTransfQ &x) { return v * x.s * x.r + x.t; }
inline unsigned int CTransfQ::operator!=(const CTransfQ &rhs) const { return !(*this == rhs); }

class CTransfQS {
public:
    CQuaternion r;
    C3Vector t;
    C3Vector s;
    SPad<8> padding;
    CTransfQS(bool) : r(false), t(false), s(false) {}
    CTransfQS(const C3Vector &at = C3Vector(0.0f), const CQuaternion &ar = CQuaternion(), const C3Vector &as = C3Vector(1.0f)) : r(ar), t(at), s(as) {}
    CTransfQS(const CTransfQ &q) : r(q.R()), t(q.T()), s(q.S()), padding() {}
    const CQuaternion &R() const { return r; }
    CQuaternion &R() { return r; }
    CQuaternion &Q() { return r; }
    const CQuaternion &Q() const { return r; }
    C3Vector &S() { return s; }
    const C3Vector &S() const { return s; }
    void SetI() { t = C3Vector(0.0f); r.Identity(); s = C3Vector(1.0f); }
    void Prepend(const CTransfQS &);
    const C3Vector &T() const { return t; }
    C3Vector &T() { return t; }
    void SetT(float x, float y, float z) { t.Set(x, y, z); }
    void SetT(const C3Vector &at) { SetT(at.x, at.y, at.z); }
    void OffsetT(const C3Vector &v) { t.x -= v.x; t.y -= v.y; t.z -= v.z; }
    void SetR(const CQuaternion &q) { r = q; }
    void SetQ(const CQuaternion &q) { r = q; }
    void SetS(const C3Vector &v) { s = v; }
    void Append(const CTransfQS &);
    void Append(const CTransfQ &);
    void Invert();
    void From(const C44Matrix &);
    CTransfQS Inverse() const;
    void From(const C34Matrix &);
    void ToMatrix(C34Matrix &) const;
    void ToMatrix(C44Matrix &) const;
    void ToMatrixInverse(C34Matrix &) const;
    void ToMatrixInverse(C44Matrix &) const;
    void ToMatrixInverse(C33Matrix &) const;
    static const CTransfQS identity;
    template <class T0> int Inspect(T0 &);
};
inline CTransfQ::CTransfQ(const CTransfQS &q) : r(q.R()), t(q.T()), s(q.S().x) { RAD_ASSERT(CMath::FuzzyCmpEQ(q.S().x, q.S().y) && CMath::FuzzyCmpEQ(q.S().x, q.S().z)); }

inline C3Vector operator*(const C3Vector &v, const CTransfQS &x) { return v * x.s * x.r + x.t; }
inline C3Vector &operator*=(C3Vector &v, const CTransfQ &x) { v = v * x; return v; }
inline C3Vector &operator*=(C3Vector &v, const CTransfQS &x) { v = v * x; return v; }

}
#include "engine/libs/containers/cflags.h"
#include "engine/libs/numerics/c2vector.h"
#include <stddef.h>
namespace NRadEngine { class C2Vector; }
namespace NRadEngine { class C33Matrix; }
namespace NRadEngine { class CTransfQ; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine {
class CTransf2D {
public:
    ::NRadEngine::C2Vector t;
    float r;
    ::NRadEngine::C2Vector s;
    ::NRadEngine::CFlagsT<unsigned int,1> options;
    void SetT(float, float);
    void SetT(const ::NRadEngine::C2Vector &);
    void OffsetT(float, float);
    void OffsetT(const ::NRadEngine::C2Vector &);
    void SetR(float);
    void SetS(float, float);
    void SetS(const ::NRadEngine::C2Vector &);
    void SetI();
    void SetSRT();
    void SetTRS();
    void ToMatrix(::NRadEngine::C33Matrix &) const;
    void ToMatrixInverse(::NRadEngine::C33Matrix &) const;
    void Apply(::NRadEngine::C33Matrix &) const;
    void ApplyInverse(::NRadEngine::C33Matrix &) const;
    CTransf2D(const ::NRadEngine::C2Vector &, float, const ::NRadEngine::C2Vector &);
    const ::NRadEngine::C2Vector & T() const;
    ::NRadEngine::C2Vector & T();
    const ::NRadEngine::C2Vector & S() const;
    ::NRadEngine::C2Vector & S();
    float R() const;
    unsigned int IsSRT() const;
    unsigned int IsTRS() const;
    unsigned int IsUnitS() const;
};
}
static_assert(sizeof(::NRadEngine::CTransf2D) == 24, "sizeof NRadEngine::CTransf2D");
static_assert(offsetof(::NRadEngine::CTransf2D, t) == 0, "offsetof NRadEngine::CTransf2D::t");
static_assert(offsetof(::NRadEngine::CTransf2D, r) == 8, "offsetof NRadEngine::CTransf2D::r");
static_assert(offsetof(::NRadEngine::CTransf2D, s) == 12, "offsetof NRadEngine::CTransf2D::s");
static_assert(offsetof(::NRadEngine::CTransf2D, options) == 20, "offsetof NRadEngine::CTransf2D::options");
namespace NRadEngine {
class CTransfQc8 {
public:
    char rx;
    char ry;
    char rz;
    char tx;
    char ty;
    char tz;
    char s;
    void From(const ::NRadEngine::CTransfQ &, const ::NRadEngine::C3Vector &, const float);
};
}
static_assert(sizeof(::NRadEngine::CTransfQc8) == 7, "sizeof NRadEngine::CTransfQc8");
static_assert(offsetof(::NRadEngine::CTransfQc8, rx) == 0, "offsetof NRadEngine::CTransfQc8::rx");
static_assert(offsetof(::NRadEngine::CTransfQc8, ry) == 1, "offsetof NRadEngine::CTransfQc8::ry");
static_assert(offsetof(::NRadEngine::CTransfQc8, rz) == 2, "offsetof NRadEngine::CTransfQc8::rz");
static_assert(offsetof(::NRadEngine::CTransfQc8, tx) == 3, "offsetof NRadEngine::CTransfQc8::tx");
static_assert(offsetof(::NRadEngine::CTransfQc8, ty) == 4, "offsetof NRadEngine::CTransfQc8::ty");
static_assert(offsetof(::NRadEngine::CTransfQc8, tz) == 5, "offsetof NRadEngine::CTransfQc8::tz");
static_assert(offsetof(::NRadEngine::CTransfQc8, s) == 6, "offsetof NRadEngine::CTransfQc8::s");
namespace NRadEngine {
class CTransfQc16 {
public:
    short rx;
    short ry;
    short rz;
    short tx;
    short ty;
    short tz;
    short s;
    void From(const ::NRadEngine::CTransfQ &, const ::NRadEngine::C3Vector &, const float);
};
}
static_assert(sizeof(::NRadEngine::CTransfQc16) == 14, "sizeof NRadEngine::CTransfQc16");
static_assert(offsetof(::NRadEngine::CTransfQc16, rx) == 0, "offsetof NRadEngine::CTransfQc16::rx");
static_assert(offsetof(::NRadEngine::CTransfQc16, ry) == 2, "offsetof NRadEngine::CTransfQc16::ry");
static_assert(offsetof(::NRadEngine::CTransfQc16, rz) == 4, "offsetof NRadEngine::CTransfQc16::rz");
static_assert(offsetof(::NRadEngine::CTransfQc16, tx) == 6, "offsetof NRadEngine::CTransfQc16::tx");
static_assert(offsetof(::NRadEngine::CTransfQc16, ty) == 8, "offsetof NRadEngine::CTransfQc16::ty");
static_assert(offsetof(::NRadEngine::CTransfQc16, tz) == 10, "offsetof NRadEngine::CTransfQc16::tz");
static_assert(offsetof(::NRadEngine::CTransfQc16, s) == 12, "offsetof NRadEngine::CTransfQc16::s");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int CTransfQ::Inspect(I &inspector) {
    RAD_INSPECT_AS(r, "Orientation");
    RAD_INSPECT_AS(t, "Position");
    RAD_INSPECT_AS(s, "Scale");
    return 0;
}
}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int CTransfQS::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT_AS(r, "Orientation");
    RAD_INSPECT_AS(t, "Position");
    RAD_INSPECT_AS(s, "Scale");
    RAD_INSPECT(padding);
    return 0;
}
}

inline unsigned int NRadEngine::CTransf2D::IsSRT() const { return options.False(65536); }
