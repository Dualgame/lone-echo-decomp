#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/numerics/c3vector.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine { namespace NRadGame {
class CR14MostRecentThrownContactExpression {
public:
    struct SOutput {
    public:
        ::NRadEngine::CSymbol64 firstactorname = ::NRadEngine::kEmptySymbol;
        ::NRadEngine::CSymbol64 firstactornodeid = ::NRadEngine::kEmptySymbol;
        ::NRadEngine::CSymbol64 firstactorgs = ::NRadEngine::kEmptySymbol;
        ::NRadEngine::CSymbol64 secondactorname = ::NRadEngine::kEmptySymbol;
        ::NRadEngine::CSymbol64 secondactornodeid = ::NRadEngine::kEmptySymbol;
        ::NRadEngine::CSymbol64 secondactorgs = ::NRadEngine::kEmptySymbol;
        ::NRadEngine::C3Vector contactpoint = ::NRadEngine::C3Vector::zero;
        ::NRadEngine::C3Vector contactnormal = ::NRadEngine::C3Vector::zero;
        ::NRadEngine::C3Vector impactvelocity = ::NRadEngine::C3Vector::zero;
        ::NRadEngine::C3Vector closingvelocity = ::NRadEngine::C3Vector::zero;
        float impactspeed = 0.0f;
        unsigned int involvedactor = 0;
        template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::CSymbol64 actor;
    void operator()(::NRadEngine::NRadGame::CR14MostRecentThrownContactExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14MostRecentThrownContactExpression) == 8, "sizeof NRadEngine::NRadGame::CR14MostRecentThrownContactExpression");
static_assert(offsetof(::NRadEngine::NRadGame::CR14MostRecentThrownContactExpression, actor) == 0, "offsetof NRadEngine::NRadGame::CR14MostRecentThrownContactExpression::actor");
static_assert(sizeof(::NRadEngine::NRadGame::CR14MostRecentThrownContactExpression::SOutput) == 104, "sizeof NRadEngine::NRadGame::CR14MostRecentThrownContactExpression::SOutput");
static_assert(offsetof(::NRadEngine::NRadGame::CR14MostRecentThrownContactExpression::SOutput, firstactorname) == 0, "offsetof NRadEngine::NRadGame::CR14MostRecentThrownContactExpression::SOutput::firstactorname");
static_assert(offsetof(::NRadEngine::NRadGame::CR14MostRecentThrownContactExpression::SOutput, firstactornodeid) == 8, "offsetof NRadEngine::NRadGame::CR14MostRecentThrownContactExpression::SOutput::firstactornodeid");
static_assert(offsetof(::NRadEngine::NRadGame::CR14MostRecentThrownContactExpression::SOutput, firstactorgs) == 16, "offsetof NRadEngine::NRadGame::CR14MostRecentThrownContactExpression::SOutput::firstactorgs");
static_assert(offsetof(::NRadEngine::NRadGame::CR14MostRecentThrownContactExpression::SOutput, secondactorname) == 24, "offsetof NRadEngine::NRadGame::CR14MostRecentThrownContactExpression::SOutput::secondactorname");
static_assert(offsetof(::NRadEngine::NRadGame::CR14MostRecentThrownContactExpression::SOutput, secondactornodeid) == 32, "offsetof NRadEngine::NRadGame::CR14MostRecentThrownContactExpression::SOutput::secondactornodeid");
static_assert(offsetof(::NRadEngine::NRadGame::CR14MostRecentThrownContactExpression::SOutput, secondactorgs) == 40, "offsetof NRadEngine::NRadGame::CR14MostRecentThrownContactExpression::SOutput::secondactorgs");
static_assert(offsetof(::NRadEngine::NRadGame::CR14MostRecentThrownContactExpression::SOutput, contactpoint) == 48, "offsetof NRadEngine::NRadGame::CR14MostRecentThrownContactExpression::SOutput::contactpoint");
static_assert(offsetof(::NRadEngine::NRadGame::CR14MostRecentThrownContactExpression::SOutput, contactnormal) == 60, "offsetof NRadEngine::NRadGame::CR14MostRecentThrownContactExpression::SOutput::contactnormal");
static_assert(offsetof(::NRadEngine::NRadGame::CR14MostRecentThrownContactExpression::SOutput, impactvelocity) == 72, "offsetof NRadEngine::NRadGame::CR14MostRecentThrownContactExpression::SOutput::impactvelocity");
static_assert(offsetof(::NRadEngine::NRadGame::CR14MostRecentThrownContactExpression::SOutput, closingvelocity) == 84, "offsetof NRadEngine::NRadGame::CR14MostRecentThrownContactExpression::SOutput::closingvelocity");
static_assert(offsetof(::NRadEngine::NRadGame::CR14MostRecentThrownContactExpression::SOutput, impactspeed) == 96, "offsetof NRadEngine::NRadGame::CR14MostRecentThrownContactExpression::SOutput::impactspeed");
static_assert(offsetof(::NRadEngine::NRadGame::CR14MostRecentThrownContactExpression::SOutput, involvedactor) == 100, "offsetof NRadEngine::NRadGame::CR14MostRecentThrownContactExpression::SOutput::involvedactor");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14MostRecentThrownContactExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(firstactorname);
    RAD_INSPECT(firstactornodeid);
    RAD_INSPECT(firstactorgs);
    RAD_INSPECT(secondactorname);
    RAD_INSPECT(secondactornodeid);
    RAD_INSPECT(secondactorgs);
    RAD_INSPECT(contactpoint);
    RAD_INSPECT(contactnormal);
    RAD_INSPECT(impactvelocity);
    RAD_INSPECT(closingvelocity);
    RAD_INSPECT(impactspeed);
    RAD_INSPECT(involvedactor);
    return 0;
}
}}
#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14MostRecentThrownContactExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(actor);
    return 0;
}
}}
