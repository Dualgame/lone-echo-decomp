#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine { namespace NRadGame {
class CR14NetItemFromUISwatchExpression {
public:
    struct SOutput {
    public:
        ::NRadEngine::CSymbol64 item;
        template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::CSymbol64 category;
    int index;
    ::NRadEngine::SPad<4> pad_;
    void operator()(::NRadEngine::NRadGame::CR14NetItemFromUISwatchExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetItemFromUISwatchExpression) == 16, "sizeof NRadEngine::NRadGame::CR14NetItemFromUISwatchExpression");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetItemFromUISwatchExpression, category) == 0, "offsetof NRadEngine::NRadGame::CR14NetItemFromUISwatchExpression::category");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetItemFromUISwatchExpression, index) == 8, "offsetof NRadEngine::NRadGame::CR14NetItemFromUISwatchExpression::index");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetItemFromUISwatchExpression, pad_) == 12, "offsetof NRadEngine::NRadGame::CR14NetItemFromUISwatchExpression::pad_");
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetItemFromUISwatchExpression::SOutput) == 8, "sizeof NRadEngine::NRadGame::CR14NetItemFromUISwatchExpression::SOutput");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetItemFromUISwatchExpression::SOutput, item) == 0, "offsetof NRadEngine::NRadGame::CR14NetItemFromUISwatchExpression::SOutput::item");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14NetItemFromUISwatchExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(category);
    RAD_INSPECT(index);
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14NetItemFromUISwatchExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(item);
    return 0;
}
}}
