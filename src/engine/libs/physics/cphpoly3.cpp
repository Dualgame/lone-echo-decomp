#include "engine/libs/physics/cphpoly3.h"
#include "engine/libs/numerics/cmath.h"

namespace NRadEngine {
void CPhPoly3::ProcessRoot(double root)
{
    if (root >= l && root < h && n < 3)
        r[n++] = root;
}
}

namespace NRadEngine {
inline void CPhPoly3::Linear(double c0, double c1)
{
    ProcessRoot(-c0 / c1);
}

void CPhPoly3::Quadratic(double c0, double c1, double c2)
{
    if (CMath::Abs(c2) <= 1e-5f)
    {
        Linear(c0, c1);
        return;
    }
    double disc = c1 * c1 - 4.0 * c0 * c2;
    if (CMath::Abs(disc) <= 4.4408920985006262e-16)
        disc = 0.0;
    if (disc < 0.0)
        return;
    double inv = 0.5 / c2;
    if (disc > 0.0)
    {
        disc = CMath::Sqrt(disc);
        ProcessRoot(inv * (-c1 - disc));
        ProcessRoot(inv * (-c1 + disc));
    }
    else
        ProcessRoot(-inv * c1);
}
}

namespace NRadEngine {

void CPhPoly3::ComputeRoots(double c0, double c1, double c2, double c3)
{
    n = 0;
    if (CMath::Abs(c3) <= 0.0001f) {
        Quadratic(c0, c1, c2);
        return;
    }
    const double c3_ = 1.0 / c3;
    const double c0_ = c0 * c3_;
    const double c1_ = c1 * c3_;
    const double c2_ = c2 * c3_;
    const double kThird = 1.0 / 3.0;
    const double kTwentySeventh = 1.0 / 27.0;
    const double offset = kThird * c2_;
    const double a = c1_ - c2_ * offset;
    const double b = c0_ + c2_ * (2.0 * c2_ * c2_ - 9.0 * c1_) * kTwentySeventh;
    const double halfb = 0.5 * b;
    double discr = halfb * halfb + a * a * a * kTwentySeventh;
    if (CMath::Abs(discr) <= 4.440892098500626e-16)
        discr = 0.0;
    if (discr > 0.0) {
        discr = CMath::Sqrt(discr);
        double root;
        double t = -halfb + discr;
        if (t >= 0.0)
            root = CMath::Pow(t, kThird);
        else
            root = -CMath::Pow(-t, kThird);
        t = -halfb - discr;
        if (t >= 0.0)
            root += CMath::Pow(t, kThird);
        else
            root -= CMath::Pow(-t, kThird);
        root -= offset;
        ProcessRoot(root);
    } else if (discr < 0.0) {
        const double sqrt3 = CMath::Sqrt(3.0);
        const double rr = CMath::Sqrt(-kThird * a);
        const double angle = CMath::ArcTan2(CMath::Sqrt(-discr), -halfb) * kThird;
        const double cs = CMath::Cos(angle);
        const double sn = CMath::Sin(angle);
        ProcessRoot(2.0 * rr * cs - offset);
        ProcessRoot(-rr * (cs + sqrt3 * sn) - offset);
        ProcessRoot(-rr * (cs - sqrt3 * sn) - offset);
    } else {
        double t;
        if (halfb >= 0.0)
            t = -CMath::Pow(halfb, kThird);
        else
            t = CMath::Pow(-halfb, kThird);
        ProcessRoot(2.0 * t - offset);
        ProcessRoot(-t - offset);
    }
}
}
