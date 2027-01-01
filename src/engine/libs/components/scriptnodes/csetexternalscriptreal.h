#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { struct SSetExternalScriptRealData; }
namespace NRadEngine {
struct SSetExternalScriptRealData {
public:
    ::NRadEngine::CSymbol64 actor;
    ::NRadEngine::CSymbol64 component;
    ::NRadEngine::CSymbol64 name;
    float value;
    ::NRadEngine::SPad<4> pad;
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::SSetExternalScriptRealData) == 32, "sizeof NRadEngine::SSetExternalScriptRealData");
static_assert(offsetof(::NRadEngine::SSetExternalScriptRealData, actor) == 0, "offsetof NRadEngine::SSetExternalScriptRealData::actor");
static_assert(offsetof(::NRadEngine::SSetExternalScriptRealData, component) == 8, "offsetof NRadEngine::SSetExternalScriptRealData::component");
static_assert(offsetof(::NRadEngine::SSetExternalScriptRealData, name) == 16, "offsetof NRadEngine::SSetExternalScriptRealData::name");
static_assert(offsetof(::NRadEngine::SSetExternalScriptRealData, value) == 24, "offsetof NRadEngine::SSetExternalScriptRealData::value");
static_assert(offsetof(::NRadEngine::SSetExternalScriptRealData, pad) == 28, "offsetof NRadEngine::SSetExternalScriptRealData::pad");
namespace NRadEngine {
class CSetExternalScriptReal : public ::NRadEngine::CComponentScriptNode {
public:
    CSetExternalScriptReal();
    void Enter(const ::NRadEngine::SSetExternalScriptRealData &);
    void Exit(const ::NRadEngine::SSetExternalScriptRealData &);
    unsigned int Update(const ::NRadEngine::SSetExternalScriptRealData &);
};
}
static_assert(sizeof(::NRadEngine::CSetExternalScriptReal) == 8, "sizeof NRadEngine::CSetExternalScriptReal");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int SSetExternalScriptRealData::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(actor);
    RAD_INSPECT(component);
    RAD_INSPECT(name);
    RAD_INSPECT(value);
    return 0;
}
}
