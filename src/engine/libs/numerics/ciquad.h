#pragma once

#include "engine/libs/numerics/c2ivector.h"
#include <stddef.h>
namespace NRadEngine { class C2iVector; }
namespace NRadEngine { class CQuad; }
namespace NRadEngine { class CiQuad; }
namespace NRadEngine {
class CiQuad {
protected:
    int _rnd(int) const;
public:
    ::NRadEngine::C2iVector l;
    ::NRadEngine::C2iVector h;
    CiQuad(int);
    CiQuad(int, int, int, int);
    CiQuad(const ::NRadEngine::C2iVector &);
    CiQuad(const ::NRadEngine::C2iVector &, const ::NRadEngine::C2iVector &);
    CiQuad(const ::NRadEngine::CQuad &);
    void Get(int &, int &, int &, int &) const;
    void Get(::NRadEngine::C2iVector &, ::NRadEngine::C2iVector &) const;
    void Set(int, int, int, int);
    void Set(const ::NRadEngine::C2iVector &, const ::NRadEngine::C2iVector &);
    ::NRadEngine::CiQuad & operator+=(const ::NRadEngine::CiQuad &);
    ::NRadEngine::CiQuad & operator-=(const ::NRadEngine::CiQuad &);
    ::NRadEngine::CiQuad & operator*=(const ::NRadEngine::CiQuad &);
    ::NRadEngine::CiQuad & operator/=(const ::NRadEngine::CiQuad &);
    ::NRadEngine::CiQuad operator-() const;
    void Stretch(int, int);
    void Stretch(const ::NRadEngine::C2iVector &);
    void Offset(int, int);
    void Offset(const ::NRadEngine::C2iVector &);
    unsigned int NotEmpty() const;
    unsigned int Empty() const;
    unsigned int Invalid() const;
    unsigned int NotInvalid() const;
    unsigned int Encloses(const ::NRadEngine::C2iVector &) const;
    unsigned int Encloses(const ::NRadEngine::CiQuad &) const;
    unsigned int Contains(const ::NRadEngine::C2iVector &) const;
    unsigned int Contains(const ::NRadEngine::CiQuad &) const;
    unsigned int InOpenR(const ::NRadEngine::C2iVector &) const;
    unsigned int InOpenR(const ::NRadEngine::CiQuad &) const;
    int Width() const;
    int Height() const;
    ::NRadEngine::C2iVector TopLeft() const;
    ::NRadEngine::C2iVector TopRight() const;
    ::NRadEngine::C2iVector BottomLeft() const;
    ::NRadEngine::C2iVector BottomRight() const;
    ::NRadEngine::C2iVector Center() const;
    void Center(const ::NRadEngine::CiQuad &);
    ::NRadEngine::C2iVector Diagonal() const;
    void SetWidth(int);
    void SetHeight(int);
    void CenterV(const ::NRadEngine::CiQuad &);
    void CenterH(const ::NRadEngine::CiQuad &);
    void AlignTop(const ::NRadEngine::CiQuad &);
    void AlignLeft(const ::NRadEngine::CiQuad &);
    void AlignBottom(const ::NRadEngine::CiQuad &);
    void AlignRight(const ::NRadEngine::CiQuad &);
    static ::NRadEngine::CiQuad Intersection(const ::NRadEngine::CiQuad &, const ::NRadEngine::CiQuad &);
    static ::NRadEngine::CiQuad Intersection(const ::NRadEngine::CiQuad &, const ::NRadEngine::CiQuad &, const ::NRadEngine::CiQuad &);
    static ::NRadEngine::CiQuad Union(const ::NRadEngine::CiQuad &, const ::NRadEngine::CiQuad &);
    ::NRadEngine::CiQuad Intersect(const ::NRadEngine::CiQuad &);
    ::NRadEngine::CiQuad Unite(const ::NRadEngine::CiQuad &);
    static ::NRadEngine::CiQuad ClippedLocal(const ::NRadEngine::CiQuad &, const ::NRadEngine::CiQuad &);
    static unsigned int Difference(const ::NRadEngine::CiQuad &, const ::NRadEngine::CiQuad &, ::NRadEngine::CiQuad *);
    int ValueH() const;
    int ValueV() const;
};
}
static_assert(sizeof(::NRadEngine::CiQuad) == 16, "sizeof NRadEngine::CiQuad");
static_assert(offsetof(::NRadEngine::CiQuad, l) == 0, "offsetof NRadEngine::CiQuad::l");
static_assert(offsetof(::NRadEngine::CiQuad, h) == 8, "offsetof NRadEngine::CiQuad::h");

namespace NRadEngine {
inline CiQuad::CiQuad(int v) : l(v), h(v) {}
}

inline NRadEngine::CiQuad::CiQuad(int lx, int ly, int hx, int hy) : l(lx, ly), h(hx, hy) {}

inline int NRadEngine::CiQuad::Width() const { return h.x - l.x; }
inline int NRadEngine::CiQuad::Height() const { return h.y - l.y; }
