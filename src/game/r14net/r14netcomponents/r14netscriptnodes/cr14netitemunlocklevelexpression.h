#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine { namespace NRadGame {
class CR14NetItemUnlockLevelExpression {
public:
    struct SOutput {
    public:
        int level;
        ::NRadEngine::SPad<4> pad_;
        template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::CSymbol64 item;
    CR14NetItemUnlockLevelExpression();
    void operator()(::NRadEngine::NRadGame::CR14NetItemUnlockLevelExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetItemUnlockLevelExpression) == 8, "sizeof NRadEngine::NRadGame::CR14NetItemUnlockLevelExpression");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetItemUnlockLevelExpression, item) == 0, "offsetof NRadEngine::NRadGame::CR14NetItemUnlockLevelExpression::item");
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetItemUnlockLevelExpression::SOutput) == 8, "sizeof NRadEngine::NRadGame::CR14NetItemUnlockLevelExpression::SOutput");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetItemUnlockLevelExpression::SOutput, level) == 0, "offsetof NRadEngine::NRadGame::CR14NetItemUnlockLevelExpression::SOutput::level");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetItemUnlockLevelExpression::SOutput, pad_) == 4, "offsetof NRadEngine::NRadGame::CR14NetItemUnlockLevelExpression::SOutput::pad_");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline CR14NetItemUnlockLevelExpression::CR14NetItemUnlockLevelExpression() {}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14NetItemUnlockLevelExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(item);
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14NetItemUnlockLevelExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(level);
    return 0;
}
}}
