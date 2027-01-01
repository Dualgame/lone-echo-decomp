#include "engine/libs/animation/data/cuncompressedanimchannels.h"
namespace NRadEngine {
void CUncompressedRealChannel::Evaluate(const char *memory, unsigned __int64 stride, const SAnimSampleContext &context, float &outvalue) const {
    if (flags.False(2)) {
        outvalue = *(const float *)(memory + stride * context.frame + offset);
        if (ShouldLerpToNextFrame(context)) outvalue = CMath::Lerp(context.frameblend, outvalue, *(const float *)(memory + stride * context.nextframe + offset));
    } else {
        outvalue = constantvalue;
    }
}
}
