#pragma once

#include <stddef.h>
namespace NRadEngine { class C2iVector; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { class C3iVector; }
namespace NRadEngine {
class C3iVector {
public:
    int x;
    int y;
    int z;
    C3iVector(bool);
    C3iVector(int);
    C3iVector(int, int, int);
    C3iVector(const ::NRadEngine::C2iVector &);
    C3iVector(const ::NRadEngine::C3Vector &);
    void Get(int &, int &, int &) const;
    void Set(int, int, int);
    operator ::NRadEngine::C2iVector() const;
    ::NRadEngine::C3iVector & operator+=(const ::NRadEngine::C3iVector &);
    ::NRadEngine::C3iVector & operator+=(int);
    ::NRadEngine::C3iVector & operator-=(const ::NRadEngine::C3iVector &);
    ::NRadEngine::C3iVector & operator-=(int);
    ::NRadEngine::C3iVector & operator*=(const ::NRadEngine::C3iVector &);
    ::NRadEngine::C3iVector & operator*=(int);
    ::NRadEngine::C3iVector & operator/=(const ::NRadEngine::C3iVector &);
    ::NRadEngine::C3iVector & operator/=(int);
    ::NRadEngine::C3iVector operator-() const;
    int SquaredMag() const;
    int Mag() const;
    int SumC() const;
    unsigned int IsUnit() const;
    void Normalize();
    void SetMag(const int);
    static ::NRadEngine::C3iVector Min(const ::NRadEngine::C3iVector &, const ::NRadEngine::C3iVector &);
    static ::NRadEngine::C3iVector Max(const ::NRadEngine::C3iVector &, const ::NRadEngine::C3iVector &);
    void Minimize(const ::NRadEngine::C3iVector &);
    void Maximize(const ::NRadEngine::C3iVector &);
    static int Dot(const ::NRadEngine::C3iVector &, const ::NRadEngine::C3iVector &);
    static ::NRadEngine::C3iVector Cross(const ::NRadEngine::C3iVector &, const ::NRadEngine::C3iVector &);
};
}
static_assert(sizeof(::NRadEngine::C3iVector) == 12, "sizeof NRadEngine::C3iVector");
static_assert(offsetof(::NRadEngine::C3iVector, x) == 0, "offsetof NRadEngine::C3iVector::x");
static_assert(offsetof(::NRadEngine::C3iVector, y) == 4, "offsetof NRadEngine::C3iVector::y");
static_assert(offsetof(::NRadEngine::C3iVector, z) == 8, "offsetof NRadEngine::C3iVector::z");

inline NRadEngine::C3iVector::C3iVector(int ax, int ay, int az) : x(ax), y(ay), z(az) {}
inline NRadEngine::C3iVector::C3iVector(int v) : x(v), y(v), z(v) {}
