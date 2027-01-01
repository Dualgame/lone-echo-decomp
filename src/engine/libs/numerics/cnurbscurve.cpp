#include "numerics/cnurbscurve.h"
#include "essentials/csymbol64.h"
#include "containers/ctable.h"
#include "runtime/data/ssplinedata.h"
#include "error/cerrmsg.h"
#include "numerics/c3vector.h"
#include "numerics/cmath.h"

#define RAD_SRC RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/numerics/cnurbscurve.cpp"

namespace NRadEngine {

static unsigned int KnotsIsValid(const float *knots, const unsigned __int64 nknots, const unsigned __int64 deg) {
    for (unsigned __int64 i = 0; i < nknots - 1; ++i) {
        if (knots[i] > knots[i + 1])
            return 0;
        unsigned __int64 j = 1;
        while (j < nknots - i && knots[i] == knots[i + j])
            ++j;
        if (j > deg + 1)
            return 0;
    }
    return 1;
}

inline unsigned __int64 CNurbsCurve::RecommendedNumSamples() const { return (nknots - 2 * degree - 1) * 4; }
unsigned __int64 CNurbsCurve::FindKnotSpan(float &t, unsigned __int64 derv) const {
    const float *k = knots + derv;
    unsigned __int64 low = degree - derv;
    unsigned __int64 high = nknots - degree - derv - 1;
    if (t == k[high])
        return high - 1;
    if (t < k[low]) {
        if (closed & 1)
            t = k[high] - fabsf(fmodf(k[low] - t, k[high] - k[low]));
        else
            return low;
    } else if (t > k[high]) {
        if (closed & 1)
            t = k[low] + fabsf(fmodf(t - k[high], k[high] - k[low]));
        else
            return high - 1;
    }
    unsigned __int64 mid = (low + high) / 2;
    while (t < k[mid] || t >= k[mid + 1]) {
        if (t < k[mid])
            high = mid;
        else if (low != mid)
            low = mid;
        else
            low = mid + 1;
        mid = (low + high) / 2;
        if (low >= high)
            return (unsigned __int64)-1;
    }
    while (k[mid] == k[mid + 1])
        ++mid;
    return mid;
}
unsigned __int64 CNurbsCurve::EvaluateBasisFunctions(float &t, float *funcs, unsigned __int64 derv) const {
    const unsigned __int64 span = FindKnotSpan(t, derv);
    if (span == (unsigned __int64)-1)
        return span;
    float left[8], right[8];
    funcs[0] = 1.0f;
    const unsigned __int64 deg = degree - derv;
    for (unsigned __int64 i = 0; i < deg; ++i) {
        left[i] = t - knots[span + derv - i];
        right[i] = knots[span + derv + i + 1] - t;
        float saved = 0.0f;
        for (unsigned __int64 j = 0; j <= i; ++j) {
            const float temp = funcs[j] / (right[j] + left[i - j]);
            funcs[j] = saved + right[j] * temp;
            saved = left[i - j] * temp;
        }
        funcs[i + 1] = saved;
    }
    return span;
}
inline C3Vector CNurbsCurve::DerivativePoint(unsigned __int64 i) const {
    if (dpoints)
        return dpoints[i];
    C3Vector d = points[i + 1] - points[i];
    float div = degree / (knots[i + degree + 1] - knots[i + 1]);
    return d * div;
}

void CNurbsCurve::Initialize(unsigned __int64 deg, const float *k, unsigned __int64 numknots, const C3Vector *p,
                             unsigned __int64 numpoints, unsigned int form) {
    degree = deg;
    knots = k;
    nknots = numknots;
    points = p;
    closed = form == 2 || form == 3;
    samples = 0;
    nsamples = 0;
    dpoints = 0;
}

void CNurbsCurve::Initialize(const SSplineData &splinedata) {
    const unsigned __int64 numknots = splinedata.knots.Used();
    degree = splinedata.degree;
    knots = splinedata.knots.Get();
    points = splinedata.controlpoints.Get();
    nknots = numknots;
    closed = splinedata.form == 2 || splinedata.form == 3;
    if (splinedata.samples.Used() > 0)
        SetSamples(splinedata.samples);
    if (splinedata.derivatives.Used() > 0)
        SetDerivatives(splinedata.derivatives);
}

void CNurbsCurve::SetSamples(const C3Vector *s, unsigned __int64 n) {
    samples = s;
    nsamples = n;
}

inline void CNurbsCurve::SetSamples(const CTable<C3Vector> &s) { SetSamples(s.Get(), s.Used()); }

void CNurbsCurve::SetDerivatives(const C3Vector *d, unsigned __int64 n) { dpoints = d; }

inline void CNurbsCurve::SetDerivatives(const CTable<C3Vector> &d) { SetDerivatives(d.Get(), d.Used()); }

int CNurbsCurve::Validate() const {
    if (!KnotsIsValid(knots, nknots, degree))
        return CErrMsg::CreateAndAddError(RAD_SRC, RAD_BUILD_LINE(235, 234), RAD_SYM("RAD:CODE ERROR"),
                                          "An invalid knots array was used to initialize a CNurbsCurve");
    return 0;
}

void CNurbsCurve::CalcSamples(C3Vector *s, unsigned __int64 n) const {
    float low = GetDomainStart();
    const float high = GetDomainEnd();
    const float t = (high - low) / (n - 1);
    for (unsigned __int64 i = 0; i < n - 1; ++i) {
        Evaluate(low, s[i]);
        low += t;
    }
    Evaluate(high, s[n - 1]);
}

void CNurbsCurve::CalcSamples(CTable<C3Vector> &samples) const { CalcSamples(samples.Get(), samples.Used()); }

void CNurbsCurve::CalcDerivatives(C3Vector *d, unsigned __int64 n) const {
    for (unsigned __int64 i = 0; i < n; ++i)
        d[i] = DerivativePoint(i);
}

void CNurbsCurve::CalcDerivatives(CTable<C3Vector> &derivatives) const {
    CalcDerivatives(derivatives.Get(), derivatives.Used());
}

}

namespace NRadEngine {
void CNurbsCurve::Evaluate(float t, C3Vector &pos) const {
    float funcs[8] = { 0.0f };
    const unsigned __int64 span = EvaluateBasisFunctions(t, funcs, 0);
    pos = C3Vector(0.0f);
    const C3Vector *p = &points[span - degree];
    for (unsigned __int64 i = 0; i <= degree && span != (unsigned __int64)-1; ++i)
        if (funcs[i] != 0.0f)
            pos += p[i] * funcs[i];
}
}

namespace NRadEngine {
void CNurbsCurve::Derive(float t, C3Vector &tan) const {
    if (!(closed & 2))
        t = CMath::Clamp(t, GetDomainStart() + 3.8146973e-06f, GetDomainEnd() - 3.8146973e-06f);
    float funcs[8];
    const unsigned __int64 span = EvaluateBasisFunctions(t, funcs, 1);
    tan = C3Vector::zero;
    for (unsigned __int64 i = 0; i <= degree - 1 && span != (unsigned __int64)-1; ++i)
        if (funcs[i] != 0.0f)
            tan += DerivativePoint(span - degree + 1 + i) * funcs[i];
}
}

namespace NRadEngine {
void CNurbsCurve::Derive2(float t, C3Vector &derv) const {
    derv = C3Vector::zero;
    if (degree <= 2)
        return;
    if (!(closed & 2))
        t = CMath::Clamp(t, GetDomainStart() + 3.8146973e-06f, GetDomainEnd() - 3.8146973e-06f);
    float funcs[8];
    const unsigned __int64 span = EvaluateBasisFunctions(t, funcs, 2);
    for (unsigned __int64 i = span - degree + 2, j = 0; i <= span && span != (unsigned __int64)-1; ++i, ++j) {
        if (funcs[j] != 0.0f) {
            C3Vector d2point = DerivativePoint(i + 1) - DerivativePoint(i);
            d2point *= (degree - 1) / (knots[i + degree + 1] - knots[i + 1]);
            derv += d2point * funcs[j];
        }
    }
}
}

namespace NRadEngine {
float CNurbsCurve::ClosestFirstGuess(const C3Vector &pt) const {
    float low = GetDomainStart();
    float high = GetDomainEnd();
    unsigned __int64 numsamples;
    if (!samples)
        numsamples = RecommendedNumSamples();
    else
        numsamples = nsamples;
    const float step = (high - low) / (numsamples - 1);
    float t = low;
    float bestdist = 3.402823466e+38f;
    float best = low;
    for (unsigned __int64 i = 0; i < numsamples; ++i) {
        C3Vector curr(0.0f);
        if (!samples)
            Evaluate(t, curr);
        else
            curr = samples[i];
        float dist2 = (pt - curr).SquaredMag();
        if (dist2 < bestdist) {
            bestdist = dist2;
            best = t;
        }
        t = CMath::Min(t + step, high);
    }
    return best;
}
}
namespace NRadEngine {
float CNurbsCurve::ClosestPlanarFirstGuess(const C3Vector &pt, const C3Vector &dir) const {
    const float low = GetDomainStart();
    const float high = GetDomainEnd();
    unsigned __int64 numsamples;
    if (!samples)
        numsamples = RecommendedNumSamples();
    else
        numsamples = nsamples;
    float t = (high - low) / (numsamples - 1);
    float para = low;
    float bestdist = 3.402823466e+38f;
    float best = para;
    float bestdistpara = 3.402823466e+38f;
    unsigned int bestsign = 0;
    for (unsigned __int64 i = 0; i < numsamples; ++i) {
        C3Vector curr(0.0f);
        if (!samples)
            Evaluate(para, curr);
        else
            curr = samples[i];
        C3Vector disp = curr - pt;
        float distpara = C3Vector::Dot(dir, disp);
        unsigned int sign = distpara > 1.192092896e-07f;
        disp -= dir * distpara;
        float dist = disp.SquaredMag();
        if (sign) {
            const unsigned int tie = CMath::FuzzyCmpEQ(dist, bestdist, 0.001f);
            if (!bestsign || (tie && CMath::FuzzyCmpLT(distpara, bestdistpara, 4.76837158e-07f)) ||
                (!tie && CMath::FuzzyCmpLT(dist, bestdist, 4.76837158e-07f))) {
                bestdist = dist;
                best = para;
                bestsign = sign;
                bestdistpara = distpara;
            }
        } else if (!bestsign && CMath::FuzzyCmpLT(dist, bestdist, 4.76837158e-07f)) {
            bestdist = dist;
            best = para;
            bestsign = sign;
            bestdistpara = distpara;
        }
        para = CMath::Min(para + t, high);
    }
    return best;
}
}
