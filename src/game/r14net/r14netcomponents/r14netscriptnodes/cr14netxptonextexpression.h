#pragma once

#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine { namespace NRadGame {
class CR14NetXPToNextExpression {
public:
    struct SOutput {
    public:
        int xptonext;
        ::NRadEngine::SPad<4> pad_;
        template <class T0> int Inspect(T0 &);
    };
    int level;
    CR14NetXPToNextExpression();
    void operator()(::NRadEngine::NRadGame::CR14NetXPToNextExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetXPToNextExpression) == 4, "sizeof NRadEngine::NRadGame::CR14NetXPToNextExpression");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetXPToNextExpression, level) == 0, "offsetof NRadEngine::NRadGame::CR14NetXPToNextExpression::level");
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetXPToNextExpression::SOutput) == 8, "sizeof NRadEngine::NRadGame::CR14NetXPToNextExpression::SOutput");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetXPToNextExpression::SOutput, xptonext) == 0, "offsetof NRadEngine::NRadGame::CR14NetXPToNextExpression::SOutput::xptonext");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetXPToNextExpression::SOutput, pad_) == 4, "offsetof NRadEngine::NRadGame::CR14NetXPToNextExpression::SOutput::pad_");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline CR14NetXPToNextExpression::CR14NetXPToNextExpression() : level(1) {}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14NetXPToNextExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(level);
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14NetXPToNextExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(xptonext);
    return 0;
}
}}
