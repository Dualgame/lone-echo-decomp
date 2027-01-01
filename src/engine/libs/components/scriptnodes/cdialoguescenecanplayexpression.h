#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine {
class CDialogueSceneCanPlayExpression {
public:
    struct SOutput {
    public:
        bool output;
        template <class T0> int Inspect(T0 &);
    };
    unsigned int channel;
    ::NRadEngine::SPad<4> pad_;
    ::NRadEngine::CSymbol64 scenetype;
    CDialogueSceneCanPlayExpression();
    void operator()(::NRadEngine::CDialogueSceneCanPlayExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::CDialogueSceneCanPlayExpression) == 16, "sizeof NRadEngine::CDialogueSceneCanPlayExpression");
static_assert(offsetof(::NRadEngine::CDialogueSceneCanPlayExpression, channel) == 0, "offsetof NRadEngine::CDialogueSceneCanPlayExpression::channel");
static_assert(offsetof(::NRadEngine::CDialogueSceneCanPlayExpression, pad_) == 4, "offsetof NRadEngine::CDialogueSceneCanPlayExpression::pad_");
static_assert(offsetof(::NRadEngine::CDialogueSceneCanPlayExpression, scenetype) == 8, "offsetof NRadEngine::CDialogueSceneCanPlayExpression::scenetype");
static_assert(sizeof(::NRadEngine::CDialogueSceneCanPlayExpression::SOutput) == 1, "sizeof NRadEngine::CDialogueSceneCanPlayExpression::SOutput");
static_assert(offsetof(::NRadEngine::CDialogueSceneCanPlayExpression::SOutput, output) == 0, "offsetof NRadEngine::CDialogueSceneCanPlayExpression::SOutput::output");
namespace NRadEngine {
inline CDialogueSceneCanPlayExpression::CDialogueSceneCanPlayExpression() : channel(0) {}
}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int CDialogueSceneCanPlayExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(scenetype);
    return 0;
}
}
namespace NRadEngine {
template <class I> int CDialogueSceneCanPlayExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(output);
    return 0;
}
}
