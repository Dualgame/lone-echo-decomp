#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine { namespace NRadGame {
class CR14NetEquippedItemExpression {
public:
    struct SOutput {
    public:
        ::NRadEngine::CSymbol64 item;
        template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::CSymbol64 loadoutinstance;
    ::NRadEngine::CSymbol64 itemslot;
    CR14NetEquippedItemExpression();
    void operator()(::NRadEngine::NRadGame::CR14NetEquippedItemExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetEquippedItemExpression) == 16, "sizeof NRadEngine::NRadGame::CR14NetEquippedItemExpression");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetEquippedItemExpression, loadoutinstance) == 0, "offsetof NRadEngine::NRadGame::CR14NetEquippedItemExpression::loadoutinstance");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetEquippedItemExpression, itemslot) == 8, "offsetof NRadEngine::NRadGame::CR14NetEquippedItemExpression::itemslot");
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetEquippedItemExpression::SOutput) == 8, "sizeof NRadEngine::NRadGame::CR14NetEquippedItemExpression::SOutput");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetEquippedItemExpression::SOutput, item) == 0, "offsetof NRadEngine::NRadGame::CR14NetEquippedItemExpression::SOutput::item");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline CR14NetEquippedItemExpression::CR14NetEquippedItemExpression() : loadoutinstance(::NRadEngine::kEmptySymbol), itemslot(::NRadEngine::kEmptySymbol) {}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14NetEquippedItemExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(loadoutinstance);
    RAD_INSPECT(itemslot);
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14NetEquippedItemExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(item);
    return 0;
}
}}
