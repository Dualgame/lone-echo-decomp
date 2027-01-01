#pragma once

#include "engine/libs/containers/cfixedstring.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine { namespace NRadGame {
class CR14NetPartyMemberExpression {
public:
    struct SOutput {
    public:
        ::NRadEngine::CFixedStringT<64> name;
        ::NRadEngine::CFixedStringT<64> status;
        bool ishost = false;
        bool islocal = false;
        template <class T0> int Inspect(T0 &);
    };
    unsigned int index = 0xffffffff;
    void operator()(::NRadEngine::NRadGame::CR14NetPartyMemberExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetPartyMemberExpression) == 4, "sizeof NRadEngine::NRadGame::CR14NetPartyMemberExpression");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetPartyMemberExpression, index) == 0, "offsetof NRadEngine::NRadGame::CR14NetPartyMemberExpression::index");
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetPartyMemberExpression::SOutput) == 130, "sizeof NRadEngine::NRadGame::CR14NetPartyMemberExpression::SOutput");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetPartyMemberExpression::SOutput, name) == 0, "offsetof NRadEngine::NRadGame::CR14NetPartyMemberExpression::SOutput::name");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetPartyMemberExpression::SOutput, status) == 64, "offsetof NRadEngine::NRadGame::CR14NetPartyMemberExpression::SOutput::status");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetPartyMemberExpression::SOutput, ishost) == 128, "offsetof NRadEngine::NRadGame::CR14NetPartyMemberExpression::SOutput::ishost");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetPartyMemberExpression::SOutput, islocal) == 129, "offsetof NRadEngine::NRadGame::CR14NetPartyMemberExpression::SOutput::islocal");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14NetPartyMemberExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(index);
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14NetPartyMemberExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(name);
    RAD_INSPECT(status);
    RAD_INSPECT(ishost);
    RAD_INSPECT(islocal);
    return 0;
}
}}
