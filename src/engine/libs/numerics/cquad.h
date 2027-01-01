#pragma once

#include "engine/libs/numerics/c2vector.h"
#include <stddef.h>
namespace NRadEngine { class C2Vector; }
namespace NRadEngine { class CiQuad; }
namespace NRadEngine { class CQuad; }
namespace NRadEngine {
class CQuad {
protected:
    float _rnd(float) const;
public:
    ::NRadEngine::C2Vector l;
    ::NRadEngine::C2Vector h;
    CQuad(float = 0.0f);
    CQuad(float, float, float, float);
    CQuad(const ::NRadEngine::C2Vector &);
    CQuad(const ::NRadEngine::C2Vector &, const ::NRadEngine::C2Vector &);
    CQuad(const ::NRadEngine::CiQuad &);
    void Get(float &, float &, float &, float &) const;
    void Get(::NRadEngine::C2Vector &, ::NRadEngine::C2Vector &) const;
    void Set(float, float, float, float);
    void Set(const ::NRadEngine::C2Vector &, const ::NRadEngine::C2Vector &);
    ::NRadEngine::CQuad & operator+=(const ::NRadEngine::CQuad &);
    ::NRadEngine::CQuad & operator-=(const ::NRadEngine::CQuad &);
    ::NRadEngine::CQuad & operator*=(const ::NRadEngine::CQuad &);
    ::NRadEngine::CQuad & operator/=(const ::NRadEngine::CQuad &);
    ::NRadEngine::CQuad operator-() const;
    void Stretch(float, float);
    void Stretch(const ::NRadEngine::C2Vector &);
    void Offset(float, float);
    void Offset(const ::NRadEngine::C2Vector &);
    unsigned int NotEmpty() const;
    unsigned int Empty() const;
    unsigned int Invalid() const;
    unsigned int NotInvalid() const;
    unsigned int Encloses(const ::NRadEngine::C2Vector &) const;
    unsigned int Encloses(const ::NRadEngine::CQuad &) const;
    unsigned int Contains(const ::NRadEngine::C2Vector &) const;
    unsigned int Contains(const ::NRadEngine::CQuad &) const;
    unsigned int InOpenR(const ::NRadEngine::C2Vector &) const;
    unsigned int InOpenR(const ::NRadEngine::CQuad &) const;
    float Width() const;
    float Height() const;
    ::NRadEngine::C2Vector TopLeft() const;
    ::NRadEngine::C2Vector TopRight() const;
    ::NRadEngine::C2Vector BottomLeft() const;
    ::NRadEngine::C2Vector BottomRight() const;
    ::NRadEngine::C2Vector Center() const;
    void Center(const ::NRadEngine::CQuad &);
    ::NRadEngine::C2Vector Diagonal() const;
    void SetWidth(float);
    void SetHeight(float);
    void CenterV(const ::NRadEngine::CQuad &);
    void CenterH(const ::NRadEngine::CQuad &);
    void AlignTop(const ::NRadEngine::CQuad &);
    void AlignLeft(const ::NRadEngine::CQuad &);
    void AlignBottom(const ::NRadEngine::CQuad &);
    void AlignRight(const ::NRadEngine::CQuad &);
    static ::NRadEngine::CQuad Lerp(const ::NRadEngine::CQuad &, const ::NRadEngine::CQuad &, const ::NRadEngine::CQuad &);
    static ::NRadEngine::CQuad Intersection(const ::NRadEngine::CQuad &, const ::NRadEngine::CQuad &);
    static ::NRadEngine::CQuad Intersection(const ::NRadEngine::CQuad &, const ::NRadEngine::CQuad &, const ::NRadEngine::CQuad &);
    static ::NRadEngine::CQuad Union(const ::NRadEngine::CQuad &, const ::NRadEngine::CQuad &);
    static ::NRadEngine::CQuad Union(const ::NRadEngine::CQuad &, const ::NRadEngine::C2Vector &);
    const ::NRadEngine::CQuad & Intersect(const ::NRadEngine::CQuad &);
    const ::NRadEngine::CQuad & Unite(const ::NRadEngine::CQuad &);
    const ::NRadEngine::CQuad & Expand(const ::NRadEngine::C2Vector &);
    unsigned int IntersectsCircle(const ::NRadEngine::C2Vector &, float) const;
    static ::NRadEngine::CQuad ClippedLocal(const ::NRadEngine::CQuad &, const ::NRadEngine::CQuad &);
    static unsigned int Difference(const ::NRadEngine::CQuad &, const ::NRadEngine::CQuad &, ::NRadEngine::CQuad *);
    float ValueH() const;
    float ValueV() const;
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::CQuad) == 16, "sizeof NRadEngine::CQuad");
static_assert(offsetof(::NRadEngine::CQuad, l) == 0, "offsetof NRadEngine::CQuad::l");
static_assert(offsetof(::NRadEngine::CQuad, h) == 8, "offsetof NRadEngine::CQuad::h");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int CQuad::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(l);
    RAD_INSPECT(h);
    return 0;
}
}

namespace NRadEngine {
inline float CQuad::Width() const { return h.x - l.x; }
inline float CQuad::Height() const { return h.y - l.y; }
inline C2Vector CQuad::Diagonal() const { return C2Vector(Width(), Height()); }
}
namespace NRadEngine {
inline CQuad::CQuad(float v) : l(v), h(v) {}
inline CQuad::CQuad(const C2Vector &al, const C2Vector &ah) : l(al), h(ah) {}
}
inline NRadEngine::C2Vector NRadEngine::CQuad::BottomLeft() const { return l; }

#include "engine/libs/numerics/ciquad.h"
inline NRadEngine::CQuad::CQuad(const NRadEngine::CiQuad &q) : l(q.l), h(q.h) {}

namespace NRadEngine {
inline CQuad::CQuad(float lx, float ly, float hx, float hy) : l(lx, ly), h(hx, hy) {}
inline void CQuad::Offset(const C2Vector &o)
{
    l.x += o.x;
    l.y += o.y;
    h.x += o.x;
    h.y += o.y;
}
inline void CQuad::Offset(float x, float y)
{
    l.x += x;
    l.y += y;
    h.x += x;
    h.y += y;
}
inline CQuad operator+(const CQuad &a, const CQuad &b) { return CQuad(a.l + b.l, a.h + b.h); }
inline CQuad operator-(const CQuad &a, const CQuad &b) { return CQuad(a.l - b.l, a.h - b.h); }
}

inline NRadEngine::C2Vector NRadEngine::CQuad::TopRight() const { return h; }

inline NRadEngine::C2Vector NRadEngine::CQuad::BottomRight() const { return C2Vector(h.x, l.y); }
inline NRadEngine::C2Vector NRadEngine::CQuad::TopLeft() const { return C2Vector(l.x, h.y); }
