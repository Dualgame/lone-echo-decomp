#include "game/r14/r14components/r14scriptnodes/cr14carouselexpression.h"
namespace NRadEngine {
void CR14CarouselExpression::operator()(SOutput &output, SScriptThread &thread) const {
    output.output = 0.0f;
    const float start = startposition - offset;
    const float end = endposition - offset;
    for (int i = 0; i < increments + 1; ++i) {
        const float position = (float)i / (float)increments;
        if ((start < position && position < end) || (start > position && position > end)) {
            output.output = 1.0f;
            break;
        }
    }
}
}
#include "engine/libs/properties/cpropertylist.h"
#include "engine/libs/nodes/clevel.h"
