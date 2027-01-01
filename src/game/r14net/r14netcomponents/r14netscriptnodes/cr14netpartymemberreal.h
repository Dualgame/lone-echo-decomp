#pragma once

#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine { namespace NRadGame {
class CR14NetPartyMemberReal {
public:
    struct SOutput {
    public:
        ::NRadEngine::SPad<3> pad;
        bool exists = false;
        float output = 0.0f;
        template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::CFixedStringT<64> key;
    unsigned int index = 0xffffffff;
    bool profilestat = false;
    ::NRadEngine::SPad<3> pad;
    void operator()(::NRadEngine::NRadGame::CR14NetPartyMemberReal::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetPartyMemberReal) == 72, "sizeof NRadEngine::NRadGame::CR14NetPartyMemberReal");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetPartyMemberReal, key) == 0, "offsetof NRadEngine::NRadGame::CR14NetPartyMemberReal::key");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetPartyMemberReal, index) == 64, "offsetof NRadEngine::NRadGame::CR14NetPartyMemberReal::index");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetPartyMemberReal, profilestat) == 68, "offsetof NRadEngine::NRadGame::CR14NetPartyMemberReal::profilestat");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetPartyMemberReal, pad) == 69, "offsetof NRadEngine::NRadGame::CR14NetPartyMemberReal::pad");
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetPartyMemberReal::SOutput) == 8, "sizeof NRadEngine::NRadGame::CR14NetPartyMemberReal::SOutput");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetPartyMemberReal::SOutput, pad) == 0, "offsetof NRadEngine::NRadGame::CR14NetPartyMemberReal::SOutput::pad");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetPartyMemberReal::SOutput, exists) == 3, "offsetof NRadEngine::NRadGame::CR14NetPartyMemberReal::SOutput::exists");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetPartyMemberReal::SOutput, output) == 4, "offsetof NRadEngine::NRadGame::CR14NetPartyMemberReal::SOutput::output");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14NetPartyMemberReal::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(key);
    RAD_INSPECT(index);
    RAD_INSPECT(profilestat);
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14NetPartyMemberReal::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(exists);
    RAD_INSPECT(output);
    return 0;
}
}}
