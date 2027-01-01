#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine { namespace NRadGame {
class CR14NetIsItemNewlyUnlockedExpression {
public:
    struct SOutput {
    public:
        bool unlocked;
        ::NRadEngine::SPad<3> pad_;
        template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::CSymbol64 name;
    CR14NetIsItemNewlyUnlockedExpression();
    void operator()(::NRadEngine::NRadGame::CR14NetIsItemNewlyUnlockedExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetIsItemNewlyUnlockedExpression) == 8, "sizeof NRadEngine::NRadGame::CR14NetIsItemNewlyUnlockedExpression");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetIsItemNewlyUnlockedExpression, name) == 0, "offsetof NRadEngine::NRadGame::CR14NetIsItemNewlyUnlockedExpression::name");
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetIsItemNewlyUnlockedExpression::SOutput) == 4, "sizeof NRadEngine::NRadGame::CR14NetIsItemNewlyUnlockedExpression::SOutput");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetIsItemNewlyUnlockedExpression::SOutput, unlocked) == 0, "offsetof NRadEngine::NRadGame::CR14NetIsItemNewlyUnlockedExpression::SOutput::unlocked");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetIsItemNewlyUnlockedExpression::SOutput, pad_) == 1, "offsetof NRadEngine::NRadGame::CR14NetIsItemNewlyUnlockedExpression::SOutput::pad_");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline CR14NetIsItemNewlyUnlockedExpression::CR14NetIsItemNewlyUnlockedExpression() : name(::NRadEngine::kEmptySymbol) {}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14NetIsItemNewlyUnlockedExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(name);
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14NetIsItemNewlyUnlockedExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(unlocked);
    return 0;
}
}}
