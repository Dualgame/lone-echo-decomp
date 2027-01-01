#pragma once

#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/c3vector.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine { namespace NRadGame {
class CR14ObjectiveExpression {
public:
    struct SOutput {
    public:
        ::NRadEngine::CFixedStringT<64> title;
        ::NRadEngine::CFixedStringT<64> description;
        bool complete;
        bool shown;
        bool markervisible;
        bool completedependenciescomplete;
        bool uiviewed;
        bool uivisible;
        ::NRadEngine::SPad<2> pad_;
        ::NRadEngine::C3Vector markerposition;
        ::NRadEngine::SPad<4> pad2_;
        template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::CSymbol64 objectivename;
    void operator()(::NRadEngine::NRadGame::CR14ObjectiveExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14ObjectiveExpression) == 8, "sizeof NRadEngine::NRadGame::CR14ObjectiveExpression");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ObjectiveExpression, objectivename) == 0, "offsetof NRadEngine::NRadGame::CR14ObjectiveExpression::objectivename");
static_assert(sizeof(::NRadEngine::NRadGame::CR14ObjectiveExpression::SOutput) == 152, "sizeof NRadEngine::NRadGame::CR14ObjectiveExpression::SOutput");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ObjectiveExpression::SOutput, title) == 0, "offsetof NRadEngine::NRadGame::CR14ObjectiveExpression::SOutput::title");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ObjectiveExpression::SOutput, description) == 64, "offsetof NRadEngine::NRadGame::CR14ObjectiveExpression::SOutput::description");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ObjectiveExpression::SOutput, complete) == 128, "offsetof NRadEngine::NRadGame::CR14ObjectiveExpression::SOutput::complete");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ObjectiveExpression::SOutput, shown) == 129, "offsetof NRadEngine::NRadGame::CR14ObjectiveExpression::SOutput::shown");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ObjectiveExpression::SOutput, markervisible) == 130, "offsetof NRadEngine::NRadGame::CR14ObjectiveExpression::SOutput::markervisible");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ObjectiveExpression::SOutput, completedependenciescomplete) == 131, "offsetof NRadEngine::NRadGame::CR14ObjectiveExpression::SOutput::completedependenciescomplete");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ObjectiveExpression::SOutput, uiviewed) == 132, "offsetof NRadEngine::NRadGame::CR14ObjectiveExpression::SOutput::uiviewed");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ObjectiveExpression::SOutput, uivisible) == 133, "offsetof NRadEngine::NRadGame::CR14ObjectiveExpression::SOutput::uivisible");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ObjectiveExpression::SOutput, pad_) == 134, "offsetof NRadEngine::NRadGame::CR14ObjectiveExpression::SOutput::pad_");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ObjectiveExpression::SOutput, markerposition) == 136, "offsetof NRadEngine::NRadGame::CR14ObjectiveExpression::SOutput::markerposition");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ObjectiveExpression::SOutput, pad2_) == 148, "offsetof NRadEngine::NRadGame::CR14ObjectiveExpression::SOutput::pad2_");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14ObjectiveExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(title);
    RAD_INSPECT(description);
    RAD_INSPECT(complete);
    RAD_INSPECT(shown);
    RAD_INSPECT(markervisible);
    RAD_INSPECT(completedependenciescomplete);
    RAD_INSPECT(uiviewed);
    RAD_INSPECT(uivisible);
    RAD_INSPECT(markerposition);
    return 0;
}
}}
#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14ObjectiveExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(objectivename);
    return 0;
}
}}
