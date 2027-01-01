#pragma once

#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/c3vector.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine { namespace NRadGame {
class CR14SecondaryObjectiveByIndexExpression {
public:
    struct SOutput {
    public:
        ::NRadEngine::CSymbol64 name;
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
    unsigned __int64 primaryindex = 0;
    unsigned __int64 secondaryindex = 0;
    void operator()(::NRadEngine::NRadGame::CR14SecondaryObjectiveByIndexExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14SecondaryObjectiveByIndexExpression) == 16, "sizeof NRadEngine::NRadGame::CR14SecondaryObjectiveByIndexExpression");
static_assert(offsetof(::NRadEngine::NRadGame::CR14SecondaryObjectiveByIndexExpression, primaryindex) == 0, "offsetof NRadEngine::NRadGame::CR14SecondaryObjectiveByIndexExpression::primaryindex");
static_assert(offsetof(::NRadEngine::NRadGame::CR14SecondaryObjectiveByIndexExpression, secondaryindex) == 8, "offsetof NRadEngine::NRadGame::CR14SecondaryObjectiveByIndexExpression::secondaryindex");
static_assert(sizeof(::NRadEngine::NRadGame::CR14SecondaryObjectiveByIndexExpression::SOutput) == 160, "sizeof NRadEngine::NRadGame::CR14SecondaryObjectiveByIndexExpression::SOutput");
static_assert(offsetof(::NRadEngine::NRadGame::CR14SecondaryObjectiveByIndexExpression::SOutput, name) == 0, "offsetof NRadEngine::NRadGame::CR14SecondaryObjectiveByIndexExpression::SOutput::name");
static_assert(offsetof(::NRadEngine::NRadGame::CR14SecondaryObjectiveByIndexExpression::SOutput, title) == 8, "offsetof NRadEngine::NRadGame::CR14SecondaryObjectiveByIndexExpression::SOutput::title");
static_assert(offsetof(::NRadEngine::NRadGame::CR14SecondaryObjectiveByIndexExpression::SOutput, description) == 72, "offsetof NRadEngine::NRadGame::CR14SecondaryObjectiveByIndexExpression::SOutput::description");
static_assert(offsetof(::NRadEngine::NRadGame::CR14SecondaryObjectiveByIndexExpression::SOutput, complete) == 136, "offsetof NRadEngine::NRadGame::CR14SecondaryObjectiveByIndexExpression::SOutput::complete");
static_assert(offsetof(::NRadEngine::NRadGame::CR14SecondaryObjectiveByIndexExpression::SOutput, shown) == 137, "offsetof NRadEngine::NRadGame::CR14SecondaryObjectiveByIndexExpression::SOutput::shown");
static_assert(offsetof(::NRadEngine::NRadGame::CR14SecondaryObjectiveByIndexExpression::SOutput, markervisible) == 138, "offsetof NRadEngine::NRadGame::CR14SecondaryObjectiveByIndexExpression::SOutput::markervisible");
static_assert(offsetof(::NRadEngine::NRadGame::CR14SecondaryObjectiveByIndexExpression::SOutput, completedependenciescomplete) == 139, "offsetof NRadEngine::NRadGame::CR14SecondaryObjectiveByIndexExpression::SOutput::completedependenciescomplete");
static_assert(offsetof(::NRadEngine::NRadGame::CR14SecondaryObjectiveByIndexExpression::SOutput, uiviewed) == 140, "offsetof NRadEngine::NRadGame::CR14SecondaryObjectiveByIndexExpression::SOutput::uiviewed");
static_assert(offsetof(::NRadEngine::NRadGame::CR14SecondaryObjectiveByIndexExpression::SOutput, uivisible) == 141, "offsetof NRadEngine::NRadGame::CR14SecondaryObjectiveByIndexExpression::SOutput::uivisible");
static_assert(offsetof(::NRadEngine::NRadGame::CR14SecondaryObjectiveByIndexExpression::SOutput, pad_) == 142, "offsetof NRadEngine::NRadGame::CR14SecondaryObjectiveByIndexExpression::SOutput::pad_");
static_assert(offsetof(::NRadEngine::NRadGame::CR14SecondaryObjectiveByIndexExpression::SOutput, markerposition) == 144, "offsetof NRadEngine::NRadGame::CR14SecondaryObjectiveByIndexExpression::SOutput::markerposition");
static_assert(offsetof(::NRadEngine::NRadGame::CR14SecondaryObjectiveByIndexExpression::SOutput, pad2_) == 156, "offsetof NRadEngine::NRadGame::CR14SecondaryObjectiveByIndexExpression::SOutput::pad2_");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14SecondaryObjectiveByIndexExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(name);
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
template <class I> int CR14SecondaryObjectiveByIndexExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(primaryindex);
    RAD_INSPECT(secondaryindex);
    return 0;
}
}}
