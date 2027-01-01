#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine {
class CActorExpression {
public:
    struct SOutput {
    public:
        bool valid = false;
        ::NRadEngine::SPad<7> pad;
        ::NRadEngine::CSymbol64 nodeid;
        ::NRadEngine::CSymbol64 gamespace;
        template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::CSymbol64 actor;
    void operator()(::NRadEngine::CActorExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::CActorExpression) == 8, "sizeof NRadEngine::CActorExpression");
static_assert(offsetof(::NRadEngine::CActorExpression, actor) == 0, "offsetof NRadEngine::CActorExpression::actor");
static_assert(sizeof(::NRadEngine::CActorExpression::SOutput) == 24, "sizeof NRadEngine::CActorExpression::SOutput");
static_assert(offsetof(::NRadEngine::CActorExpression::SOutput, valid) == 0, "offsetof NRadEngine::CActorExpression::SOutput::valid");
static_assert(offsetof(::NRadEngine::CActorExpression::SOutput, pad) == 1, "offsetof NRadEngine::CActorExpression::SOutput::pad");
static_assert(offsetof(::NRadEngine::CActorExpression::SOutput, nodeid) == 8, "offsetof NRadEngine::CActorExpression::SOutput::nodeid");
static_assert(offsetof(::NRadEngine::CActorExpression::SOutput, gamespace) == 16, "offsetof NRadEngine::CActorExpression::SOutput::gamespace");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int CActorExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(actor);
    return 0;
}
}
namespace NRadEngine {
template <class I> int CActorExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(valid);
    RAD_INSPECT(nodeid);
    RAD_INSPECT(gamespace);
    return 0;
}
}
