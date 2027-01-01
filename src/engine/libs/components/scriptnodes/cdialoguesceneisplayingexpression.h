#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine {
class CDialogueSceneIsPlayingExpression {
public:
    struct SOutput {
    public:
        bool output;
        ::NRadEngine::SPad<12> pad_;
        template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::CSymbol64 scenename;
    void operator()(::NRadEngine::CDialogueSceneIsPlayingExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::CDialogueSceneIsPlayingExpression) == 8, "sizeof NRadEngine::CDialogueSceneIsPlayingExpression");
static_assert(offsetof(::NRadEngine::CDialogueSceneIsPlayingExpression, scenename) == 0, "offsetof NRadEngine::CDialogueSceneIsPlayingExpression::scenename");
static_assert(sizeof(::NRadEngine::CDialogueSceneIsPlayingExpression::SOutput) == 13, "sizeof NRadEngine::CDialogueSceneIsPlayingExpression::SOutput");
static_assert(offsetof(::NRadEngine::CDialogueSceneIsPlayingExpression::SOutput, output) == 0, "offsetof NRadEngine::CDialogueSceneIsPlayingExpression::SOutput::output");
static_assert(offsetof(::NRadEngine::CDialogueSceneIsPlayingExpression::SOutput, pad_) == 1, "offsetof NRadEngine::CDialogueSceneIsPlayingExpression::SOutput::pad_");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int CDialogueSceneIsPlayingExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(scenename);
    return 0;
}
}
namespace NRadEngine {
template <class I> int CDialogueSceneIsPlayingExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(output);
    return 0;
}
}
