#pragma once

#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine { namespace NRadGame {
class CR14NetProfileReal {
public:
    struct SOutput {
    public:
        ::NRadEngine::SPad<3> pad;
        bool exists;
        float output;
        template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::CFixedStringT<64> key;
    ::NRadEngine::CSymbol64 accountid;
    bool profilestat = false;
    ::NRadEngine::SPad<7> pad;
    void operator()(::NRadEngine::NRadGame::CR14NetProfileReal::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetProfileReal) == 80, "sizeof NRadEngine::NRadGame::CR14NetProfileReal");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetProfileReal, key) == 0, "offsetof NRadEngine::NRadGame::CR14NetProfileReal::key");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetProfileReal, accountid) == 64, "offsetof NRadEngine::NRadGame::CR14NetProfileReal::accountid");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetProfileReal, profilestat) == 72, "offsetof NRadEngine::NRadGame::CR14NetProfileReal::profilestat");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetProfileReal, pad) == 73, "offsetof NRadEngine::NRadGame::CR14NetProfileReal::pad");
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetProfileReal::SOutput) == 8, "sizeof NRadEngine::NRadGame::CR14NetProfileReal::SOutput");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetProfileReal::SOutput, pad) == 0, "offsetof NRadEngine::NRadGame::CR14NetProfileReal::SOutput::pad");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetProfileReal::SOutput, exists) == 3, "offsetof NRadEngine::NRadGame::CR14NetProfileReal::SOutput::exists");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetProfileReal::SOutput, output) == 4, "offsetof NRadEngine::NRadGame::CR14NetProfileReal::SOutput::output");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14NetProfileReal::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(key);
    RAD_INSPECT(accountid);
    RAD_INSPECT(profilestat);
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14NetProfileReal::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(exists);
    RAD_INSPECT(output);
    return 0;
}
}}
