#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { struct SSetExternalScriptSymbolData; }
namespace NRadEngine {
struct SSetExternalScriptSymbolData {
public:
    ::NRadEngine::CSymbol64 actor;
    ::NRadEngine::CSymbol64 component;
    ::NRadEngine::CSymbol64 name;
    ::NRadEngine::CSymbol64 value;
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::SSetExternalScriptSymbolData) == 32, "sizeof NRadEngine::SSetExternalScriptSymbolData");
static_assert(offsetof(::NRadEngine::SSetExternalScriptSymbolData, actor) == 0, "offsetof NRadEngine::SSetExternalScriptSymbolData::actor");
static_assert(offsetof(::NRadEngine::SSetExternalScriptSymbolData, component) == 8, "offsetof NRadEngine::SSetExternalScriptSymbolData::component");
static_assert(offsetof(::NRadEngine::SSetExternalScriptSymbolData, name) == 16, "offsetof NRadEngine::SSetExternalScriptSymbolData::name");
static_assert(offsetof(::NRadEngine::SSetExternalScriptSymbolData, value) == 24, "offsetof NRadEngine::SSetExternalScriptSymbolData::value");
namespace NRadEngine {
class CSetExternalScriptSymbol : public ::NRadEngine::CComponentScriptNode {
public:
    CSetExternalScriptSymbol();
    void Enter(const ::NRadEngine::SSetExternalScriptSymbolData &);
    void Exit(const ::NRadEngine::SSetExternalScriptSymbolData &);
    unsigned int Update(const ::NRadEngine::SSetExternalScriptSymbolData &);
};
}
static_assert(sizeof(::NRadEngine::CSetExternalScriptSymbol) == 8, "sizeof NRadEngine::CSetExternalScriptSymbol");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int SSetExternalScriptSymbolData::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(actor);
    RAD_INSPECT(component);
    RAD_INSPECT(name);
    RAD_INSPECT(value);
    return 0;
}
}
