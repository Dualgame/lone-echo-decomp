#pragma once
#include "numerics/ccurve.h"

namespace NRadEngine {

template <class T> class CTable;
struct SSplineData;

class CNurbsCurve : public CCurve {
public:
    unsigned __int64 degree;
    const float *knots;
    unsigned __int64 nknots;
    const C3Vector *points;
    const C3Vector *samples;
    unsigned __int64 nsamples;
    const C3Vector *dpoints;
    unsigned int closed;
    unsigned int padding;
protected:
    unsigned __int64 FindKnotSpan(float &, unsigned __int64) const;
    unsigned __int64 EvaluateBasisFunctions(float &, float *, unsigned __int64) const;
    C3Vector DerivativePoint(unsigned __int64) const;
public:
    CNurbsCurve() : degree(0), knots(0), nknots(0), points(0), samples(0), nsamples(0), dpoints(0), closed(0) {}
    virtual ~CNurbsCurve() {}
    void Initialize(unsigned __int64, const float *, unsigned __int64, const C3Vector *, unsigned __int64, unsigned int);
    void Initialize(const SSplineData &);
    void SetSamples(const C3Vector *, unsigned __int64);
    inline void SetSamples(const CTable<C3Vector> &);
    void SetDerivatives(const C3Vector *, unsigned __int64);
    inline void SetDerivatives(const CTable<C3Vector> &);
    int Validate() const;
    void CalcSamples(C3Vector *, unsigned __int64) const;
    void CalcSamples(CTable<C3Vector> &) const;
    void CalcDerivatives(C3Vector *, unsigned __int64) const;
    void CalcDerivatives(CTable<C3Vector> &) const;
    unsigned __int64 RecommendedNumSamples() const;
    unsigned int IsPeriodic() const { return (closed & 2) != 0; }
    virtual float GetDomainStart() const { return knots[degree]; }
    virtual float GetDomainEnd() const { return knots[nknots - degree - 1]; }
    virtual unsigned int IsClosed() const { return closed; }
    virtual unsigned int IsValid() const { return nknots != 0; }
    virtual void Evaluate(float, C3Vector &) const;
    virtual void Derive(float, C3Vector &) const;
    virtual void Derive2(float, C3Vector &) const;
    virtual float ClosestFirstGuess(const C3Vector &) const;
    virtual float ClosestPlanarFirstGuess(const C3Vector &, const C3Vector &) const;
};

}
