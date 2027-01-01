#pragma once

#include <stddef.h>
namespace NRadEngine { class C2Vector; }
namespace NRadEngine { class C2iVector; }
namespace NRadEngine {
class C2iVector {
public:
    int x;
    int y;
    C2iVector(bool);
    C2iVector(int = 0);
    C2iVector(int, int);
    C2iVector(const ::NRadEngine::C2Vector &);
    void Get(int &, int &) const;
    void Set(int, int);
    const int & operator[](unsigned __int64) const;
    int & operator[](unsigned __int64);
    ::NRadEngine::C2iVector & operator+=(const ::NRadEngine::C2iVector &);
    ::NRadEngine::C2iVector & operator+=(int);
    ::NRadEngine::C2iVector & operator-=(const ::NRadEngine::C2iVector &);
    ::NRadEngine::C2iVector & operator-=(int);
    ::NRadEngine::C2iVector & operator*=(const ::NRadEngine::C2iVector &);
    ::NRadEngine::C2iVector & operator*=(int);
    ::NRadEngine::C2iVector & operator/=(const ::NRadEngine::C2iVector &);
    ::NRadEngine::C2iVector & operator/=(int);
    ::NRadEngine::C2iVector operator-() const;
    int SquaredMag() const;
    int Mag() const;
    int SumC() const;
    unsigned int IsUnit() const;
    void Normalize();
    void SetMag(const int);
    static ::NRadEngine::C2iVector Min(const ::NRadEngine::C2iVector &, const ::NRadEngine::C2iVector &);
    static ::NRadEngine::C2iVector Max(const ::NRadEngine::C2iVector &, const ::NRadEngine::C2iVector &);
    void Minimize(const ::NRadEngine::C2iVector &);
    void Maximize(const ::NRadEngine::C2iVector &);
    static int Dot(const ::NRadEngine::C2iVector &, const ::NRadEngine::C2iVector &);
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::C2iVector) == 8, "sizeof NRadEngine::C2iVector");
static_assert(offsetof(::NRadEngine::C2iVector, x) == 0, "offsetof NRadEngine::C2iVector::x");
static_assert(offsetof(::NRadEngine::C2iVector, y) == 4, "offsetof NRadEngine::C2iVector::y");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
#ifndef RAD_ASSERT
#define RAD_ASSERT(cond) do { } while (0)
#endif
namespace NRadEngine {
template <class I> int C2iVector::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(x);
    RAD_INSPECT(y);
    return 0;
}
}

namespace NRadEngine {
inline C2iVector::C2iVector(int v) : x(v), y(v) {}
inline C2iVector::C2iVector(int ax, int ay) : x(ax), y(ay) {}
inline const int &C2iVector::operator[](unsigned __int64 index) const { RAD_ASSERT(index < 2); return (&x)[index]; }
inline int &C2iVector::operator[](unsigned __int64 index) { RAD_ASSERT(index < 2); return (&x)[index]; }
inline C2iVector &C2iVector::operator+=(const C2iVector &v) { x += v.x; y += v.y; return *this; }
inline C2iVector operator+(const C2iVector &a, const C2iVector &b) { return C2iVector(a.x + b.x, a.y + b.y); }
inline unsigned int operator==(const C2iVector &a, const C2iVector &b) { return a.x == b.x && a.y == b.y; }
inline C2iVector operator*(const C2iVector &a, const C2iVector &b) { return C2iVector(a.x * b.x, a.y * b.y); }
inline unsigned int operator!=(const C2iVector &a, const C2iVector &b) { return a.x != b.x || a.y != b.y; }
}
#include "engine/libs/numerics/c2vector.h"
namespace NRadEngine {
inline C2Vector::C2Vector(const C2iVector &v) : x((float)v.x), y((float)v.y) {}
}
