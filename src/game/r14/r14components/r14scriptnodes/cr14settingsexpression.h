#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine { namespace NRadGame {
class CR14SettingsExpression {
public:
    struct SOutput {
    public:
        unsigned int uintval;
        float realval;
        template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::CSymbol64 category;
    ::NRadEngine::CSymbol64 settingname;
    CR14SettingsExpression();
    void operator()(::NRadEngine::NRadGame::CR14SettingsExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14SettingsExpression) == 16, "sizeof NRadEngine::NRadGame::CR14SettingsExpression");
static_assert(offsetof(::NRadEngine::NRadGame::CR14SettingsExpression, category) == 0, "offsetof NRadEngine::NRadGame::CR14SettingsExpression::category");
static_assert(offsetof(::NRadEngine::NRadGame::CR14SettingsExpression, settingname) == 8, "offsetof NRadEngine::NRadGame::CR14SettingsExpression::settingname");
static_assert(sizeof(::NRadEngine::NRadGame::CR14SettingsExpression::SOutput) == 8, "sizeof NRadEngine::NRadGame::CR14SettingsExpression::SOutput");
static_assert(offsetof(::NRadEngine::NRadGame::CR14SettingsExpression::SOutput, uintval) == 0, "offsetof NRadEngine::NRadGame::CR14SettingsExpression::SOutput::uintval");
static_assert(offsetof(::NRadEngine::NRadGame::CR14SettingsExpression::SOutput, realval) == 4, "offsetof NRadEngine::NRadGame::CR14SettingsExpression::SOutput::realval");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline CR14SettingsExpression::CR14SettingsExpression() : category(::NRadEngine::kEmptySymbol), settingname(::NRadEngine::kEmptySymbol) {}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14SettingsExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(category);
    RAD_INSPECT(settingname);
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14SettingsExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(uintval);
    RAD_INSPECT(realval);
    return 0;
}
}}
