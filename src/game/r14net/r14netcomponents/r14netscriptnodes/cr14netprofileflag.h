#pragma once

#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine { namespace NRadGame {
class CR14NetProfileFlag {
public:
    struct SOutput {
    public:
        bool exists;
        bool output;
        template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::CFixedStringT<64> key;
    ::NRadEngine::CSymbol64 accountid;
    bool profilestat = false;
    ::NRadEngine::SPad<7> pad;
    void operator()(::NRadEngine::NRadGame::CR14NetProfileFlag::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetProfileFlag) == 80, "sizeof NRadEngine::NRadGame::CR14NetProfileFlag");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetProfileFlag, key) == 0, "offsetof NRadEngine::NRadGame::CR14NetProfileFlag::key");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetProfileFlag, accountid) == 64, "offsetof NRadEngine::NRadGame::CR14NetProfileFlag::accountid");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetProfileFlag, profilestat) == 72, "offsetof NRadEngine::NRadGame::CR14NetProfileFlag::profilestat");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetProfileFlag, pad) == 73, "offsetof NRadEngine::NRadGame::CR14NetProfileFlag::pad");
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetProfileFlag::SOutput) == 2, "sizeof NRadEngine::NRadGame::CR14NetProfileFlag::SOutput");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetProfileFlag::SOutput, exists) == 0, "offsetof NRadEngine::NRadGame::CR14NetProfileFlag::SOutput::exists");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetProfileFlag::SOutput, output) == 1, "offsetof NRadEngine::NRadGame::CR14NetProfileFlag::SOutput::output");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14NetProfileFlag::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(key);
    RAD_INSPECT(accountid);
    RAD_INSPECT(profilestat);
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14NetProfileFlag::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(exists);
    RAD_INSPECT(output);
    return 0;
}
}}
