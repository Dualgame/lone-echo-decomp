#pragma once

#include <stddef.h>
namespace NRadEngine {
class CPhPoly3 {
protected:
    void ProcessRoot(double);
    void Linear(double, double);
    void Quadratic(double, double, double);
public:
    CPhPoly3(double, double);
    double l;
    double h;
    unsigned int n;
    unsigned int pad;
    double r[3];
    void ComputeRoots(double, double, double, double);
    static double Derivative(double, double, double, double, double);
};
}
static_assert(sizeof(::NRadEngine::CPhPoly3) == 48, "sizeof NRadEngine::CPhPoly3");
static_assert(offsetof(::NRadEngine::CPhPoly3, l) == 0, "offsetof NRadEngine::CPhPoly3::l");
static_assert(offsetof(::NRadEngine::CPhPoly3, h) == 8, "offsetof NRadEngine::CPhPoly3::h");
static_assert(offsetof(::NRadEngine::CPhPoly3, n) == 16, "offsetof NRadEngine::CPhPoly3::n");
static_assert(offsetof(::NRadEngine::CPhPoly3, pad) == 20, "offsetof NRadEngine::CPhPoly3::pad");
static_assert(offsetof(::NRadEngine::CPhPoly3, r) == 24, "offsetof NRadEngine::CPhPoly3::r");

#include <math.h>
namespace NRadEngine {
inline CPhPoly3::CPhPoly3(double al, double ah) : l(al), h(ah), n(0), pad(0) { r[0] = r[1] = r[2] = INFINITY; }
}
