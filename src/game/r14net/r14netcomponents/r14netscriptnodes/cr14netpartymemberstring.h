#pragma once

#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine { namespace NRadGame {
class CR14NetPartyMemberString {
public:
    struct SOutput {
    public:
        bool exists = false;
        ::NRadEngine::CFixedStringT<64> output;
        template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::CFixedStringT<64> key;
    unsigned int index = 0xffffffff;
    bool profilestat = false;
    ::NRadEngine::SPad<3> pad;
    void operator()(::NRadEngine::NRadGame::CR14NetPartyMemberString::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetPartyMemberString) == 72, "sizeof NRadEngine::NRadGame::CR14NetPartyMemberString");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetPartyMemberString, key) == 0, "offsetof NRadEngine::NRadGame::CR14NetPartyMemberString::key");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetPartyMemberString, index) == 64, "offsetof NRadEngine::NRadGame::CR14NetPartyMemberString::index");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetPartyMemberString, profilestat) == 68, "offsetof NRadEngine::NRadGame::CR14NetPartyMemberString::profilestat");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetPartyMemberString, pad) == 69, "offsetof NRadEngine::NRadGame::CR14NetPartyMemberString::pad");
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetPartyMemberString::SOutput) == 65, "sizeof NRadEngine::NRadGame::CR14NetPartyMemberString::SOutput");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetPartyMemberString::SOutput, exists) == 0, "offsetof NRadEngine::NRadGame::CR14NetPartyMemberString::SOutput::exists");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetPartyMemberString::SOutput, output) == 1, "offsetof NRadEngine::NRadGame::CR14NetPartyMemberString::SOutput::output");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14NetPartyMemberString::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(key);
    RAD_INSPECT(index);
    RAD_INSPECT(profilestat);
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14NetPartyMemberString::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(exists);
    RAD_INSPECT(output);
    return 0;
}
}}
