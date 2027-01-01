#pragma once

#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine { namespace NRadGame {
class CR14NetProfileSymbol {
public:
    struct SOutput {
    public:
        ::NRadEngine::SPad<7> pad;
        bool exists;
        ::NRadEngine::CSymbol64 output;
        template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::CFixedStringT<64> key;
    ::NRadEngine::CSymbol64 accountid;
    bool profilestat = false;
    ::NRadEngine::SPad<7> pad;
    void operator()(::NRadEngine::NRadGame::CR14NetProfileSymbol::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetProfileSymbol) == 80, "sizeof NRadEngine::NRadGame::CR14NetProfileSymbol");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetProfileSymbol, key) == 0, "offsetof NRadEngine::NRadGame::CR14NetProfileSymbol::key");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetProfileSymbol, accountid) == 64, "offsetof NRadEngine::NRadGame::CR14NetProfileSymbol::accountid");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetProfileSymbol, profilestat) == 72, "offsetof NRadEngine::NRadGame::CR14NetProfileSymbol::profilestat");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetProfileSymbol, pad) == 73, "offsetof NRadEngine::NRadGame::CR14NetProfileSymbol::pad");
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetProfileSymbol::SOutput) == 16, "sizeof NRadEngine::NRadGame::CR14NetProfileSymbol::SOutput");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetProfileSymbol::SOutput, pad) == 0, "offsetof NRadEngine::NRadGame::CR14NetProfileSymbol::SOutput::pad");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetProfileSymbol::SOutput, exists) == 7, "offsetof NRadEngine::NRadGame::CR14NetProfileSymbol::SOutput::exists");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetProfileSymbol::SOutput, output) == 8, "offsetof NRadEngine::NRadGame::CR14NetProfileSymbol::SOutput::output");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14NetProfileSymbol::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(key);
    RAD_INSPECT(accountid);
    RAD_INSPECT(profilestat);
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14NetProfileSymbol::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(exists);
    RAD_INSPECT(output);
    return 0;
}
}}
