#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine { namespace NRadGame {
class CR14NetIsItemHiddenExpression {
public:
    struct SOutput {
    public:
        bool hidden;
        ::NRadEngine::SPad<3> pad_;
        template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::CSymbol64 name;
    CR14NetIsItemHiddenExpression();
    void operator()(::NRadEngine::NRadGame::CR14NetIsItemHiddenExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetIsItemHiddenExpression) == 8, "sizeof NRadEngine::NRadGame::CR14NetIsItemHiddenExpression");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetIsItemHiddenExpression, name) == 0, "offsetof NRadEngine::NRadGame::CR14NetIsItemHiddenExpression::name");
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetIsItemHiddenExpression::SOutput) == 4, "sizeof NRadEngine::NRadGame::CR14NetIsItemHiddenExpression::SOutput");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetIsItemHiddenExpression::SOutput, hidden) == 0, "offsetof NRadEngine::NRadGame::CR14NetIsItemHiddenExpression::SOutput::hidden");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetIsItemHiddenExpression::SOutput, pad_) == 1, "offsetof NRadEngine::NRadGame::CR14NetIsItemHiddenExpression::SOutput::pad_");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline CR14NetIsItemHiddenExpression::CR14NetIsItemHiddenExpression() : name(::NRadEngine::kEmptySymbol) {}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14NetIsItemHiddenExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(name);
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14NetIsItemHiddenExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(hidden);
    return 0;
}
}}
