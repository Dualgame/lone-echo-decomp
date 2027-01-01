#pragma once
#include "engine/libs/gs/data/sgirradiancevolumedata.h"

#include "engine/libs/audio/symbols/csoundsymbol.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/cmath.h"
#include <AK/SoundEngine/Common/AkTypes.h>
namespace NRadEngine {
unsigned int SetWwiseParameter(CSoundSymbol, unsigned int, float, float, unsigned int);
unsigned int ResetWwiseParameter(CSoundSymbol, unsigned int, float, unsigned int);
int SoundSymbolError(CSoundSymbol, const char *, const char *);

inline AkTimeMs ToWwiseTimeMs(float seconds) { return CMath::RealToInt32_Trunc(seconds * 1000.0f); }

inline void ToWwiseVector(AkVector &out, const C3Vector &in) {
    out.X = -in.x;
    out.Y = in.y;
    out.Z = in.z;
}
}

namespace NRadEngine {
inline AkCurveInterpolation ToWwiseCurveInterpolation(unsigned int interpolation) {
    switch (interpolation) {
        case 0: return AkCurveInterpolation_Linear;
        case 1: return AkCurveInterpolation_Log3;
        case 2: return AkCurveInterpolation_Sine;
        case 3: return AkCurveInterpolation_Log1;
        case 4: return AkCurveInterpolation_InvSCurve;
        case 5: return AkCurveInterpolation_SCurve;
        case 6: return AkCurveInterpolation_Exp1;
        case 7: return AkCurveInterpolation_SineRecip;
        case 8: return AkCurveInterpolation_Exp3;
    }
    return AkCurveInterpolation_Linear;
}
}
