#pragma once

#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine {
class CAnyDialogueSceneActiveOnChannelExpression {
public:
    struct SOutput {
    public:
        bool output;
        template <class T0> int Inspect(T0 &);
    };
    unsigned int channel;
    CAnyDialogueSceneActiveOnChannelExpression();
    void operator()(::NRadEngine::CAnyDialogueSceneActiveOnChannelExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::CAnyDialogueSceneActiveOnChannelExpression) == 4, "sizeof NRadEngine::CAnyDialogueSceneActiveOnChannelExpression");
static_assert(offsetof(::NRadEngine::CAnyDialogueSceneActiveOnChannelExpression, channel) == 0, "offsetof NRadEngine::CAnyDialogueSceneActiveOnChannelExpression::channel");
static_assert(sizeof(::NRadEngine::CAnyDialogueSceneActiveOnChannelExpression::SOutput) == 1, "sizeof NRadEngine::CAnyDialogueSceneActiveOnChannelExpression::SOutput");
static_assert(offsetof(::NRadEngine::CAnyDialogueSceneActiveOnChannelExpression::SOutput, output) == 0, "offsetof NRadEngine::CAnyDialogueSceneActiveOnChannelExpression::SOutput::output");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
inline CAnyDialogueSceneActiveOnChannelExpression::CAnyDialogueSceneActiveOnChannelExpression() : channel(0xffffffff) {}
}
namespace NRadEngine {
template <class I> int CAnyDialogueSceneActiveOnChannelExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(channel);
    return 0;
}
}
namespace NRadEngine {
template <class I> int CAnyDialogueSceneActiveOnChannelExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(output);
    return 0;
}
}
