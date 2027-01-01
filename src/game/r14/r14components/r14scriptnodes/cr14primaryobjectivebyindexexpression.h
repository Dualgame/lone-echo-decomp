#pragma once

#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/c3vector.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine { namespace NRadGame {
class CR14PrimaryObjectiveByIndexExpression {
public:
    struct SOutput {
    public:
        ::NRadEngine::CSymbol64 name;
        ::NRadEngine::CFixedStringT<64> title;
        ::NRadEngine::CFixedStringT<64> description;
        unsigned __int64 numsecondaries;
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
    void operator()(::NRadEngine::NRadGame::CR14PrimaryObjectiveByIndexExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14PrimaryObjectiveByIndexExpression) == 8, "sizeof NRadEngine::NRadGame::CR14PrimaryObjectiveByIndexExpression");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PrimaryObjectiveByIndexExpression, primaryindex) == 0, "offsetof NRadEngine::NRadGame::CR14PrimaryObjectiveByIndexExpression::primaryindex");
static_assert(sizeof(::NRadEngine::NRadGame::CR14PrimaryObjectiveByIndexExpression::SOutput) == 168, "sizeof NRadEngine::NRadGame::CR14PrimaryObjectiveByIndexExpression::SOutput");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PrimaryObjectiveByIndexExpression::SOutput, name) == 0, "offsetof NRadEngine::NRadGame::CR14PrimaryObjectiveByIndexExpression::SOutput::name");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PrimaryObjectiveByIndexExpression::SOutput, title) == 8, "offsetof NRadEngine::NRadGame::CR14PrimaryObjectiveByIndexExpression::SOutput::title");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PrimaryObjectiveByIndexExpression::SOutput, description) == 72, "offsetof NRadEngine::NRadGame::CR14PrimaryObjectiveByIndexExpression::SOutput::description");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PrimaryObjectiveByIndexExpression::SOutput, numsecondaries) == 136, "offsetof NRadEngine::NRadGame::CR14PrimaryObjectiveByIndexExpression::SOutput::numsecondaries");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PrimaryObjectiveByIndexExpression::SOutput, complete) == 144, "offsetof NRadEngine::NRadGame::CR14PrimaryObjectiveByIndexExpression::SOutput::complete");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PrimaryObjectiveByIndexExpression::SOutput, shown) == 145, "offsetof NRadEngine::NRadGame::CR14PrimaryObjectiveByIndexExpression::SOutput::shown");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PrimaryObjectiveByIndexExpression::SOutput, markervisible) == 146, "offsetof NRadEngine::NRadGame::CR14PrimaryObjectiveByIndexExpression::SOutput::markervisible");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PrimaryObjectiveByIndexExpression::SOutput, completedependenciescomplete) == 147, "offsetof NRadEngine::NRadGame::CR14PrimaryObjectiveByIndexExpression::SOutput::completedependenciescomplete");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PrimaryObjectiveByIndexExpression::SOutput, uiviewed) == 148, "offsetof NRadEngine::NRadGame::CR14PrimaryObjectiveByIndexExpression::SOutput::uiviewed");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PrimaryObjectiveByIndexExpression::SOutput, uivisible) == 149, "offsetof NRadEngine::NRadGame::CR14PrimaryObjectiveByIndexExpression::SOutput::uivisible");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PrimaryObjectiveByIndexExpression::SOutput, pad_) == 150, "offsetof NRadEngine::NRadGame::CR14PrimaryObjectiveByIndexExpression::SOutput::pad_");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PrimaryObjectiveByIndexExpression::SOutput, markerposition) == 152, "offsetof NRadEngine::NRadGame::CR14PrimaryObjectiveByIndexExpression::SOutput::markerposition");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PrimaryObjectiveByIndexExpression::SOutput, pad2_) == 164, "offsetof NRadEngine::NRadGame::CR14PrimaryObjectiveByIndexExpression::SOutput::pad2_");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14PrimaryObjectiveByIndexExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(name);
    RAD_INSPECT(title);
    RAD_INSPECT(description);
    RAD_INSPECT(numsecondaries);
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
template <class I> int CR14PrimaryObjectiveByIndexExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(primaryindex);
    return 0;
}
}}
