#pragma once

#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine { namespace NRadGame {
class CR14NetPartyMemberFlag {
public:
    struct SOutput {
    public:
        bool exists = false;
        bool output = false;
        template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::CFixedStringT<64> key;
    unsigned int index = 0xffffffff;
    bool profilestat = false;
    ::NRadEngine::SPad<3> pad;
    void operator()(::NRadEngine::NRadGame::CR14NetPartyMemberFlag::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetPartyMemberFlag) == 72, "sizeof NRadEngine::NRadGame::CR14NetPartyMemberFlag");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetPartyMemberFlag, key) == 0, "offsetof NRadEngine::NRadGame::CR14NetPartyMemberFlag::key");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetPartyMemberFlag, index) == 64, "offsetof NRadEngine::NRadGame::CR14NetPartyMemberFlag::index");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetPartyMemberFlag, profilestat) == 68, "offsetof NRadEngine::NRadGame::CR14NetPartyMemberFlag::profilestat");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetPartyMemberFlag, pad) == 69, "offsetof NRadEngine::NRadGame::CR14NetPartyMemberFlag::pad");
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetPartyMemberFlag::SOutput) == 2, "sizeof NRadEngine::NRadGame::CR14NetPartyMemberFlag::SOutput");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetPartyMemberFlag::SOutput, exists) == 0, "offsetof NRadEngine::NRadGame::CR14NetPartyMemberFlag::SOutput::exists");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetPartyMemberFlag::SOutput, output) == 1, "offsetof NRadEngine::NRadGame::CR14NetPartyMemberFlag::SOutput::output");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14NetPartyMemberFlag::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(key);
    RAD_INSPECT(index);
    RAD_INSPECT(profilestat);
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14NetPartyMemberFlag::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(exists);
    RAD_INSPECT(output);
    return 0;
}
}}
