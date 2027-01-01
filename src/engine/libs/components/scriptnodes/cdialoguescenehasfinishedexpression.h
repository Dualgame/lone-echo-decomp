#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine {
class CDialogueSceneHasFinishedExpression {
public:
    struct SOutput {
    public:
        float output;
        template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::CSymbol64 scenename;
    void operator()(::NRadEngine::CDialogueSceneHasFinishedExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::CDialogueSceneHasFinishedExpression) == 8, "sizeof NRadEngine::CDialogueSceneHasFinishedExpression");
static_assert(offsetof(::NRadEngine::CDialogueSceneHasFinishedExpression, scenename) == 0, "offsetof NRadEngine::CDialogueSceneHasFinishedExpression::scenename");
static_assert(sizeof(::NRadEngine::CDialogueSceneHasFinishedExpression::SOutput) == 4, "sizeof NRadEngine::CDialogueSceneHasFinishedExpression::SOutput");
static_assert(offsetof(::NRadEngine::CDialogueSceneHasFinishedExpression::SOutput, output) == 0, "offsetof NRadEngine::CDialogueSceneHasFinishedExpression::SOutput::output");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int CDialogueSceneHasFinishedExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(scenename);
    return 0;
}
}
namespace NRadEngine {
template <class I> int CDialogueSceneHasFinishedExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(output);
    return 0;
}
}
