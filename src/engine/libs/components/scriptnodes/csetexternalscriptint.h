#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { struct SSetExternalScriptIntData; }
namespace NRadEngine {
struct SSetExternalScriptIntData {
public:
    ::NRadEngine::CSymbol64 actor;
    ::NRadEngine::CSymbol64 component;
    ::NRadEngine::CSymbol64 name;
    int value;
    ::NRadEngine::SPad<4> pad;
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::SSetExternalScriptIntData) == 32, "sizeof NRadEngine::SSetExternalScriptIntData");
static_assert(offsetof(::NRadEngine::SSetExternalScriptIntData, actor) == 0, "offsetof NRadEngine::SSetExternalScriptIntData::actor");
static_assert(offsetof(::NRadEngine::SSetExternalScriptIntData, component) == 8, "offsetof NRadEngine::SSetExternalScriptIntData::component");
static_assert(offsetof(::NRadEngine::SSetExternalScriptIntData, name) == 16, "offsetof NRadEngine::SSetExternalScriptIntData::name");
static_assert(offsetof(::NRadEngine::SSetExternalScriptIntData, value) == 24, "offsetof NRadEngine::SSetExternalScriptIntData::value");
static_assert(offsetof(::NRadEngine::SSetExternalScriptIntData, pad) == 28, "offsetof NRadEngine::SSetExternalScriptIntData::pad");
namespace NRadEngine {
class CSetExternalScriptInt : public ::NRadEngine::CComponentScriptNode {
public:
    CSetExternalScriptInt();
    void Enter(const ::NRadEngine::SSetExternalScriptIntData &);
    void Exit(const ::NRadEngine::SSetExternalScriptIntData &);
    unsigned int Update(const ::NRadEngine::SSetExternalScriptIntData &);
};
}
static_assert(sizeof(::NRadEngine::CSetExternalScriptInt) == 8, "sizeof NRadEngine::CSetExternalScriptInt");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int SSetExternalScriptIntData::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(actor);
    RAD_INSPECT(component);
    RAD_INSPECT(name);
    RAD_INSPECT(value);
    return 0;
}
}
