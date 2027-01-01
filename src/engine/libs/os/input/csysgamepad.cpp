#include <math.h>
#include "numerics/cmath.h"
#include "os/input/csysgamepad.h"
#include "engine/libs/essentials/inspect.h"
#include "numerics/cirange.h"
#include "numerics/uint24.h"

namespace NRadEngine {

typedef int int32;
typedef unsigned int uint32;

void CSysGamepad::NormalizeAnalogInput(const int32 irawx, const int32 irawy, const CiRange& irawrange, float& x, float& y, float& ang, float& mag)
{
    const float analogmag = (float)irawrange.Magnitude();

    x = (float)(irawx - irawrange.Low()) / analogmag;
    y = (float)(irawy - irawrange.Low()) / analogmag;

    x = x * 2.0f - 1.0f;
    y = y * 2.0f - 1.0f;

    ang = CMath::ArcTan2(y, x);
    if (ang < -1.1920929e-07f)
        ang += 6.28318548f;

    mag = CMath::Sqrt(x * x + y * y);
}

void CSysGamepad::ApplyCircularDeadzone(float& x, float& y, const float deadzone)
{
    float mag = CMath::Sqrt(x * x + y * y);

    if (CMath::FuzzyCmpGT(mag, deadzone, 4.76837158e-7f))
    {
        float adjustedmag = (mag - deadzone) / (1.0f - deadzone);
        adjustedmag = adjustedmag < 0.0f ? 0.0f : adjustedmag;
        adjustedmag = adjustedmag > 1.0f ? 1.0f : adjustedmag;

        if (CMath::FuzzyCmpGT(adjustedmag, 0.0f, 4.76837158e-7f))
        {
            adjustedmag /= mag;
            x *= adjustedmag;
            y *= adjustedmag;
            return;
        }
    }
    x = 0.0f;
    y = 0.0f;
}

}
