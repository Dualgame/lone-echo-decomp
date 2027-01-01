#include "numerics/cmath.h"
#include "gs/data/cgfullscreeneffectsettings.h"
#include "numerics/cunimotion.h"
#include "numerics/crange.h"

namespace NRadEngine {

void CUniMotion::SetUpTime() {
    float t;
    if (subaccel != 0.0f)
        t = CMath::Abs((CMath::Sqrt(CMath::Abs(subvelocity * subvelocity + 2.0f * subaccel * (subdestination - suborigin))) - subvelocity) / subaccel);
    else
        t = CMath::Abs((subdestination - suborigin) / maxvelocity);
    subcount = ceilf(t);
    substep = t / subcount;
}

}

namespace NRadEngine {
inline void CUniMotion::EV_None() {
    phase = 1;
    suborigin = position;
    subdestination = destination;
    subvelocity = maxvelocity;
    subaccel = 0.0f;
    SetUpTime();
}
}

namespace NRadEngine {
void CUniMotion::EV_Accelerate() {
    switch (phase) {
    case 0: {
        phase = 2;
        subvelocity = 0.0f;
        subaccel = acceleration;
        const float t = maxvelocity / subaccel;
        suborigin = position;
        subdestination = suborigin + subaccel * t * t * 0.5f;
        if ((origin < destination && subdestination > destination) || (origin > destination && subdestination < destination))
            subdestination = destination;
        SetUpTime();
        break;
    }
    case 1:
        suborigin = position;
        subdestination = destination;
        subvelocity = maxvelocity;
        subaccel = 0.0f;
        SetUpTime();
        break;
    }
}
}

namespace NRadEngine {
void CUniMotion::EV_Decelerate() {
    float v = maxvelocity;
    switch (phase) {
    case 0: {
        phase = 2;
        suborigin = position;
        subaccel = 0.0f;
        subvelocity = v;
        const float t = v / acceleration;
        subdestination = destination - acceleration * t * t * 0.5f;
        if ((origin < destination && subdestination > origin) || (origin > destination && subdestination < origin)) {
            SetUpTime();
            break;
        }
        phase = 1;
        v = CMath::Sqrt(CMath::Abs((destination - origin) * (2.0f * acceleration)));
        if (origin > destination)
            v = -v;
    }
    case 1:
        suborigin = position;
        subaccel = -acceleration;
        subvelocity = v;
        subdestination = destination;
        SetUpTime();
        break;
    }
}
}

namespace NRadEngine {
void CUniMotion::EV_Dual() {
    const float middle = (destination - origin) * 0.5f + origin;
    switch (phase) {
    case 0:
        phase = 3;
        subvelocity = 0.0f;
        suborigin = position;
        subaccel = acceleration;
        {
            const float t = maxvelocity / subaccel;
            subdestination = suborigin + subaccel * t * t * 0.5f;
        }
        if ((origin < destination && subdestination > middle) || (origin > destination && subdestination < middle)) {
            subdestination = middle;
            g0 = CMath::Sqrt(CMath::Abs(2.0f * subaccel * (middle - origin)));
            if (origin > destination)
                g0 = -g0;
        } else {
            g0 = maxvelocity;
        }
        SetUpTime();
        break;
    case 2:
        if (subdestination != middle) {
            suborigin = position;
            subdestination += 2.0f * (middle - subdestination);
            subvelocity = maxvelocity;
            subaccel = 0.0f;
            SetUpTime();
            break;
        }
        phase = 1;
    case 1:
        suborigin = position;
        subaccel = -acceleration;
        subdestination = destination;
        subvelocity = g0;
        SetUpTime();
        break;
    }
}
}

namespace NRadEngine {
inline void CUniMotion::EV_Positive() {
    if (origin < destination)
        EV_Accelerate();
    else
        EV_Decelerate();
}
}

namespace NRadEngine {
inline void CUniMotion::EV_Negative() {
    if (origin < destination)
        EV_Decelerate();
    else
        EV_Accelerate();
}
}

namespace NRadEngine {
void CUniMotion::Move() {
    if (!SubMoving())
        Event();
    if (subcount == 0.0f)
        return;
    pulse += substep;
    subpulse += substep;
    subcount -= 1.0f;
    position = subaccel * subpulse * subpulse * 0.5f + subvelocity * subpulse + suborigin;
    if (subcount <= 0.0f)
        position = subdestination;
    if (!Moving())
        phase = 0;
    else if (!SubMoving())
        phase--;
}
}

namespace NRadEngine {
void CUniMotion::Event() {
    if (phase) {
        SubEvent();
        return;
    }
    subpulse = 0.0f;
    pulse = 0.0f;
    origin = position;
    switch (lastr) {
    case 0:
        stability = umstmiddle.Value();
        destination = ummiddle.Value();
        lastr = 1;
        break;
    case 1:
        stability = umsthigh.Value();
        destination = umhigh.Value();
        lastr = usem ? 2 : 3;
        break;
    case 2:
        stability = umstmiddle.Value();
        destination = ummiddle.Value();
        lastr = 3;
        break;
    case 3:
        stability = umstlow.Value();
        destination = umlow.Value();
        lastr = usem ? 0 : 1;
        break;
    }
    maxvelocity = ummaxvelocity.Value();
    acceleration = umacceleration.Value();
    if (origin > destination) {
        maxvelocity = -maxvelocity;
        acceleration = -acceleration;
    }
    if (CMath::FuzzyCmpEQ(origin, destination, 4.76837158e-07f)) {
        position = destination;
        phase = 0;
        suborigin = position;
        subdestination = destination;
        subvelocity = subaccel = substep = subcount = 0.0f;
        return;
    }
    switch (umacceltype) {
    case eNone:
        EV_None();
        break;
    case eAccelerate:
        EV_Accelerate();
        break;
    case eDecelerate:
        EV_Decelerate();
        break;
    case eDual:
        EV_Dual();
        break;
    case ePositive:
        EV_Positive();
        break;
    case eNegative:
        EV_Negative();
        break;
    }
}
}
namespace NRadEngine {

void CUniMotion::SubEvent() {
    subpulse = 0.0f;
    switch (umacceltype) {
    case eNone:
        EV_None();
        break;
    case eAccelerate:
        EV_Accelerate();
        break;
    case eDecelerate:
        EV_Decelerate();
        break;
    case eDual:
        EV_Dual();
        break;
    case ePositive:
        EV_Positive();
        break;
    case eNegative:
        EV_Negative();
        break;
    }
}

CUniMotion::CUniMotion(float initial, const CRange &l, const CRange &m, const CRange &h, const CRange &v, const CRange &a, EAccType at,
                       unsigned int um)
    : umlow(0.0f), ummiddle(0.0f), umhigh(0.0f), umstlow(0.0f), umstmiddle(0.0f), umsthigh(0.0f), ummaxvelocity(0.0f),
      umacceleration(0.0f) {
    umlow = l;
    ummiddle = m;
    umhigh = h;
    ummaxvelocity = v;
    umacceleration = a;
    umacceltype = at;
    padding[0] = 0;
    padding[1] = 0;
    padding[2] = 0;
    umstlow.Set(0.0f, 0.0f);
    umstmiddle.Set(0.0f, 0.0f);
    umsthigh.Set(0.0f, 0.0f);
    usem = um;
    if (usem && m.InClosedRange(initial))
        lastr = 1;
    else if (h.InClosedRange(initial))
        lastr = usem ? 2 : 3;
    else
        lastr = usem ? 0 : 1;
    suborigin = subdestination = origin = destination = position = initial;
    pulse = 0.0f;
    stability = 0.0f;
    acceleration = 0.0f;
    maxvelocity = 0.0f;
    phase = 0;
    subpulse = 0.0f;
    subvelocity = 0.0f;
    subaccel = 0.0f;
    substep = 0.0f;
    subcount = 0.0f;
}

void CUniMotion::TimeUnit() {
    if (Stable())
        Stay();
    else
        Move();
}

}
