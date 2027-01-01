#include "numerics/c3vector.h"
#include "numerics/ccurve.h"
#include "numerics/cmath.h"

namespace NRadEngine {

CCurve::CCurve() {}

CCurve::~CCurve() {}

float CCurve::Closest(C3Vector &out, const C3Vector &p, float guess, float eps) const {
    float start = GetDomainStart();
    float end = GetDomainEnd();
    float span = end - start;
    float t;
    if (guess == 0.0f)
        t = ClosestFirstGuess(p);
    else
        t = CMath::Clamp(guess, start, end);
    float step = 1.0f;
    float prev = 0.0f;
    C3Vector pos(true), deriv(true);
    for (unsigned __int64 i = 0; i < 32; ++i) {
        Evaluate(t, pos);
        Derive(t, deriv);
        C3Vector dir = pos;
        dir -= p;
        float len = CMath::Sqrt(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z);
        if (CMath::Abs(len) <= 4.76837158e-7f)
            break;
        dir.Normalize();
        float dot = deriv.Dot(dir);
        if (CMath::Abs(dot) < eps)
            break;
        if (dot > 0.0f) {
            if (CMath::Abs(t - start) <= 4.76837158e-7f)
                break;
            if (prev < 0.0f)
                step *= 0.5f;
        } else if (dot < 0.0f) {
            if (CMath::Abs(t - end) <= 4.76837158e-7f)
                break;
            if (prev > 0.0f)
                step *= 0.5f;
        }
        t -= dot * step;
        prev = dot;
        if (IsClosed()) {
            while (t < start)
                t += span;
            while (t > end)
                t -= span;
        } else
            t = CMath::Clamp(t, start, end);
    }
    out = pos;
    return t;
}

}
