#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine { namespace NRadGame {
class CR14NetIsItemUnlockedExpression {
public:
    struct SOutput {
    public:
        bool unlocked;
        ::NRadEngine::SPad<3> pad_;
        template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::CSymbol64 name;
    CR14NetIsItemUnlockedExpression();
    void operator()(::NRadEngine::NRadGame::CR14NetIsItemUnlockedExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetIsItemUnlockedExpression) == 8, "sizeof NRadEngine::NRadGame::CR14NetIsItemUnlockedExpression");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetIsItemUnlockedExpression, name) == 0, "offsetof NRadEngine::NRadGame::CR14NetIsItemUnlockedExpression::name");
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetIsItemUnlockedExpression::SOutput) == 4, "sizeof NRadEngine::NRadGame::CR14NetIsItemUnlockedExpression::SOutput");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetIsItemUnlockedExpression::SOutput, unlocked) == 0, "offsetof NRadEngine::NRadGame::CR14NetIsItemUnlockedExpression::SOutput::unlocked");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetIsItemUnlockedExpression::SOutput, pad_) == 1, "offsetof NRadEngine::NRadGame::CR14NetIsItemUnlockedExpression::SOutput::pad_");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline CR14NetIsItemUnlockedExpression::CR14NetIsItemUnlockedExpression() : name(::NRadEngine::kEmptySymbol) {}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14NetIsItemUnlockedExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(name);
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14NetIsItemUnlockedExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(unlocked);
    return 0;
}
}}
