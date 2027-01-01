#pragma once

#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine { namespace NRadGame {
class CR14NetPartyMemberSymbol {
public:
    struct SOutput {
    public:
        ::NRadEngine::SPad<7> pad;
        bool exists = false;
        ::NRadEngine::CSymbol64 output;
        template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::CFixedStringT<64> key;
    unsigned int index = 0xffffffff;
    bool profilestat = false;
    ::NRadEngine::SPad<3> pad;
    void operator()(::NRadEngine::NRadGame::CR14NetPartyMemberSymbol::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetPartyMemberSymbol) == 72, "sizeof NRadEngine::NRadGame::CR14NetPartyMemberSymbol");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetPartyMemberSymbol, key) == 0, "offsetof NRadEngine::NRadGame::CR14NetPartyMemberSymbol::key");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetPartyMemberSymbol, index) == 64, "offsetof NRadEngine::NRadGame::CR14NetPartyMemberSymbol::index");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetPartyMemberSymbol, profilestat) == 68, "offsetof NRadEngine::NRadGame::CR14NetPartyMemberSymbol::profilestat");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetPartyMemberSymbol, pad) == 69, "offsetof NRadEngine::NRadGame::CR14NetPartyMemberSymbol::pad");
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetPartyMemberSymbol::SOutput) == 16, "sizeof NRadEngine::NRadGame::CR14NetPartyMemberSymbol::SOutput");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetPartyMemberSymbol::SOutput, pad) == 0, "offsetof NRadEngine::NRadGame::CR14NetPartyMemberSymbol::SOutput::pad");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetPartyMemberSymbol::SOutput, exists) == 7, "offsetof NRadEngine::NRadGame::CR14NetPartyMemberSymbol::SOutput::exists");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetPartyMemberSymbol::SOutput, output) == 8, "offsetof NRadEngine::NRadGame::CR14NetPartyMemberSymbol::SOutput::output");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14NetPartyMemberSymbol::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(key);
    RAD_INSPECT(index);
    RAD_INSPECT(profilestat);
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14NetPartyMemberSymbol::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(exists);
    RAD_INSPECT(output);
    return 0;
}
}}
