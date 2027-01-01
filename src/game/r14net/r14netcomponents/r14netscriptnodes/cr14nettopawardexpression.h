#pragma once

#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine { namespace NRadGame {
class CR14NetTopAwardExpression {
public:
    struct SOutput {
    public:
        ::NRadEngine::CFixedStringT<64> name;
        ::NRadEngine::CFixedStringT<64> stat;
        int statval;
        ::NRadEngine::SPad<4> pad_;
        ::NRadEngine::CFixedStringT<64> playername;
        ::NRadEngine::CSymbol64 userid;
        template <class T0> int Inspect(T0 &);
    };
    int index;
    void operator()(::NRadEngine::NRadGame::CR14NetTopAwardExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetTopAwardExpression) == 4, "sizeof NRadEngine::NRadGame::CR14NetTopAwardExpression");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetTopAwardExpression, index) == 0, "offsetof NRadEngine::NRadGame::CR14NetTopAwardExpression::index");
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetTopAwardExpression::SOutput) == 208, "sizeof NRadEngine::NRadGame::CR14NetTopAwardExpression::SOutput");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetTopAwardExpression::SOutput, name) == 0, "offsetof NRadEngine::NRadGame::CR14NetTopAwardExpression::SOutput::name");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetTopAwardExpression::SOutput, stat) == 64, "offsetof NRadEngine::NRadGame::CR14NetTopAwardExpression::SOutput::stat");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetTopAwardExpression::SOutput, statval) == 128, "offsetof NRadEngine::NRadGame::CR14NetTopAwardExpression::SOutput::statval");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetTopAwardExpression::SOutput, pad_) == 132, "offsetof NRadEngine::NRadGame::CR14NetTopAwardExpression::SOutput::pad_");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetTopAwardExpression::SOutput, playername) == 136, "offsetof NRadEngine::NRadGame::CR14NetTopAwardExpression::SOutput::playername");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetTopAwardExpression::SOutput, userid) == 200, "offsetof NRadEngine::NRadGame::CR14NetTopAwardExpression::SOutput::userid");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14NetTopAwardExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(index);
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14NetTopAwardExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(name);
    RAD_INSPECT(stat);
    RAD_INSPECT(statval);
    RAD_INSPECT(playername);
    RAD_INSPECT(userid);
    return 0;
}
}}
