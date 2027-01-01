#pragma once
#include "numerics/c3vector.h"

namespace NRadEngine {

class CCurve {
public:
    CCurve();
    virtual ~CCurve();
    virtual float GetDomainStart() const = 0;
    virtual float GetDomainEnd() const = 0;
    virtual unsigned int IsClosed() const = 0;
    virtual unsigned int IsValid() const = 0;
    virtual void Evaluate(float, C3Vector &) const = 0;
    virtual void Derive(float, C3Vector &) const = 0;
    virtual void Derive2(float, C3Vector &) const = 0;
    virtual float ClosestFirstGuess(const C3Vector &) const = 0;
    virtual float ClosestPlanarFirstGuess(const C3Vector &, const C3Vector &) const = 0;
    float Closest(C3Vector &, const C3Vector &, float, float) const;
};

}
