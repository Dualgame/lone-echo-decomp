#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine {
class CDialogueSceneCurrentTypeExpression {
public:
    struct SOutput {
    public:
        ::NRadEngine::CSymbol64 output;
        template <class T0> int Inspect(T0 &);
    };
    unsigned int channel;
    ::NRadEngine::SPad<4> pad_;
    CDialogueSceneCurrentTypeExpression();
    void operator()(::NRadEngine::CDialogueSceneCurrentTypeExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::CDialogueSceneCurrentTypeExpression) == 8, "sizeof NRadEngine::CDialogueSceneCurrentTypeExpression");
static_assert(offsetof(::NRadEngine::CDialogueSceneCurrentTypeExpression, channel) == 0, "offsetof NRadEngine::CDialogueSceneCurrentTypeExpression::channel");
static_assert(offsetof(::NRadEngine::CDialogueSceneCurrentTypeExpression, pad_) == 4, "offsetof NRadEngine::CDialogueSceneCurrentTypeExpression::pad_");
static_assert(sizeof(::NRadEngine::CDialogueSceneCurrentTypeExpression::SOutput) == 8, "sizeof NRadEngine::CDialogueSceneCurrentTypeExpression::SOutput");
static_assert(offsetof(::NRadEngine::CDialogueSceneCurrentTypeExpression::SOutput, output) == 0, "offsetof NRadEngine::CDialogueSceneCurrentTypeExpression::SOutput::output");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
inline CDialogueSceneCurrentTypeExpression::CDialogueSceneCurrentTypeExpression() : channel(0) {}
}
namespace NRadEngine {
template <class I> int CDialogueSceneCurrentTypeExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(channel);
    return 0;
}
}
namespace NRadEngine {
template <class I> int CDialogueSceneCurrentTypeExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(output);
    return 0;
}
}
