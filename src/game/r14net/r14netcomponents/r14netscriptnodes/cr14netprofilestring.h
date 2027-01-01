#pragma once

#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine { namespace NRadGame {
class CR14NetProfileString {
public:
    struct SOutput {
    public:
        bool exists;
        ::NRadEngine::CFixedStringT<64> output;
        template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::CFixedStringT<64> key;
    ::NRadEngine::CSymbol64 accountid;
    bool profilestat = false;
    ::NRadEngine::SPad<7> pad;
    void operator()(::NRadEngine::NRadGame::CR14NetProfileString::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetProfileString) == 80, "sizeof NRadEngine::NRadGame::CR14NetProfileString");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetProfileString, key) == 0, "offsetof NRadEngine::NRadGame::CR14NetProfileString::key");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetProfileString, accountid) == 64, "offsetof NRadEngine::NRadGame::CR14NetProfileString::accountid");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetProfileString, profilestat) == 72, "offsetof NRadEngine::NRadGame::CR14NetProfileString::profilestat");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetProfileString, pad) == 73, "offsetof NRadEngine::NRadGame::CR14NetProfileString::pad");
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetProfileString::SOutput) == 65, "sizeof NRadEngine::NRadGame::CR14NetProfileString::SOutput");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetProfileString::SOutput, exists) == 0, "offsetof NRadEngine::NRadGame::CR14NetProfileString::SOutput::exists");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetProfileString::SOutput, output) == 1, "offsetof NRadEngine::NRadGame::CR14NetProfileString::SOutput::output");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14NetProfileString::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(key);
    RAD_INSPECT(accountid);
    RAD_INSPECT(profilestat);
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14NetProfileString::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(exists);
    RAD_INSPECT(output);
    return 0;
}
}}
