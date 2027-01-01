#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { struct SSetExternalScriptFlagData; }
namespace NRadEngine {
struct SSetExternalScriptFlagData {
public:
    ::NRadEngine::CSymbol64 actor;
    ::NRadEngine::CSymbol64 component;
    ::NRadEngine::CSymbol64 name;
    unsigned int value;
    ::NRadEngine::SPad<4> pad;
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::SSetExternalScriptFlagData) == 32, "sizeof NRadEngine::SSetExternalScriptFlagData");
static_assert(offsetof(::NRadEngine::SSetExternalScriptFlagData, actor) == 0, "offsetof NRadEngine::SSetExternalScriptFlagData::actor");
static_assert(offsetof(::NRadEngine::SSetExternalScriptFlagData, component) == 8, "offsetof NRadEngine::SSetExternalScriptFlagData::component");
static_assert(offsetof(::NRadEngine::SSetExternalScriptFlagData, name) == 16, "offsetof NRadEngine::SSetExternalScriptFlagData::name");
static_assert(offsetof(::NRadEngine::SSetExternalScriptFlagData, value) == 24, "offsetof NRadEngine::SSetExternalScriptFlagData::value");
static_assert(offsetof(::NRadEngine::SSetExternalScriptFlagData, pad) == 28, "offsetof NRadEngine::SSetExternalScriptFlagData::pad");
namespace NRadEngine {
class CSetExternalScriptFlag : public ::NRadEngine::CComponentScriptNode {
public:
    CSetExternalScriptFlag();
    void Enter(const ::NRadEngine::SSetExternalScriptFlagData &);
    void Exit(const ::NRadEngine::SSetExternalScriptFlagData &);
    unsigned int Update(const ::NRadEngine::SSetExternalScriptFlagData &);
};
}
static_assert(sizeof(::NRadEngine::CSetExternalScriptFlag) == 8, "sizeof NRadEngine::CSetExternalScriptFlag");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int SSetExternalScriptFlagData::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(actor);
    RAD_INSPECT(component);
    RAD_INSPECT(name);
    RAD_INSPECT(value);
    return 0;
}
}
