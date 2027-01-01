#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/cquaternion.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine { namespace NRadGame {
class CR14MenuPlayerExpression {
public:
    struct SOutput {
    public:
        ::NRadEngine::C3Vector lhandpos;
        ::NRadEngine::CQuaternion lhandori;
        ::NRadEngine::C3Vector rhandpos;
        ::NRadEngine::CQuaternion rhandori;
        template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::CSymbol64 name = ::NRadEngine::kEmptySymbol;
    void operator()(::NRadEngine::NRadGame::CR14MenuPlayerExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14MenuPlayerExpression) == 8, "sizeof NRadEngine::NRadGame::CR14MenuPlayerExpression");
static_assert(offsetof(::NRadEngine::NRadGame::CR14MenuPlayerExpression, name) == 0, "offsetof NRadEngine::NRadGame::CR14MenuPlayerExpression::name");
static_assert(sizeof(::NRadEngine::NRadGame::CR14MenuPlayerExpression::SOutput) == 56, "sizeof NRadEngine::NRadGame::CR14MenuPlayerExpression::SOutput");
static_assert(offsetof(::NRadEngine::NRadGame::CR14MenuPlayerExpression::SOutput, lhandpos) == 0, "offsetof NRadEngine::NRadGame::CR14MenuPlayerExpression::SOutput::lhandpos");
static_assert(offsetof(::NRadEngine::NRadGame::CR14MenuPlayerExpression::SOutput, lhandori) == 12, "offsetof NRadEngine::NRadGame::CR14MenuPlayerExpression::SOutput::lhandori");
static_assert(offsetof(::NRadEngine::NRadGame::CR14MenuPlayerExpression::SOutput, rhandpos) == 28, "offsetof NRadEngine::NRadGame::CR14MenuPlayerExpression::SOutput::rhandpos");
static_assert(offsetof(::NRadEngine::NRadGame::CR14MenuPlayerExpression::SOutput, rhandori) == 40, "offsetof NRadEngine::NRadGame::CR14MenuPlayerExpression::SOutput::rhandori");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14MenuPlayerExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(name);
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14MenuPlayerExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(lhandpos);
    RAD_INSPECT(lhandori);
    RAD_INSPECT(rhandpos);
    RAD_INSPECT(rhandori);
    return 0;
}
}}
