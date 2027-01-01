#include "numerics/cmath.h"
#include "gs/data/cgfullscreeneffectsettings.h"
#include "numerics/csignaltransform.h"
#include "numerics/crange.h"
#include "engine/libs/io/serialize.h"

namespace NRadEngine {

CSignalTransform::CSignalTransform()
    : mode(eNormal), timebased(0), range(0.0f, 1.0f), initial(0.0f, 0.0f), cps(1.0f), cyclelimit(0.0f), input(0.0f), result(0.0f) {}
}

namespace NRadEngine {
void CSignalTransform::Reset() { input = initial.Value(); }
}

namespace NRadEngine {
void CSignalTransform::Update(const float t) const {
    CSignalTransform &state = const_cast<CSignalTransform &>(*this);
    if (timebased)
        state.input += t * cps;
    else
        state.input = CMath::Max<float>(0.0f, cps * (t - range.Low()) / range.Magnitude());
    int cycle = 0;
    switch (mode) {
    default:
        state.result = input;
        break;
    case eRepeat:
        state.result = CMath::Frac(input);
        break;
    case ePing:
    case ePingRepeat:
        cycle = (int)input;
        if (cycle & 1)
            state.result = 1.0f - CMath::Frac(input);
        else
            state.result = CMath::Frac(input);
        if (mode == ePing && cycle >= 2)
            state.result = 0.0f;
        break;
    }
    state.result = CMath::Saturate(result);
}
}

namespace NRadEngine {
int CSignalTransform::Serialize(CSerializer &serializer) {
    unsigned int mode = this->mode;
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, mode, RAD_SYM("mode")));
    this->mode = (ERangeMode)mode;
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, timebased, RAD_SYM("timebased")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, range, RAD_SYM("range")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, initial, RAD_SYM("initial")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, cps, RAD_SYM("cps")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, cyclelimit, RAD_SYM("cyclelimit")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, input, RAD_SYM("input")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, result, RAD_SYM("result")));
    return 0;
}
}
