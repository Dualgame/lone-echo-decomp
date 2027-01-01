#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/c3vector.h"
#include <stddef.h>
namespace NRadEngine { struct SSetExternalScriptReal3Data; }
namespace NRadEngine {
struct SSetExternalScriptReal3Data {
public:
    ::NRadEngine::CSymbol64 actor;
    ::NRadEngine::CSymbol64 component;
    ::NRadEngine::CSymbol64 name;
    ::NRadEngine::C3Vector value;
    ::NRadEngine::SPad<4> pad;
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::SSetExternalScriptReal3Data) == 40, "sizeof NRadEngine::SSetExternalScriptReal3Data");
static_assert(offsetof(::NRadEngine::SSetExternalScriptReal3Data, actor) == 0, "offsetof NRadEngine::SSetExternalScriptReal3Data::actor");
static_assert(offsetof(::NRadEngine::SSetExternalScriptReal3Data, component) == 8, "offsetof NRadEngine::SSetExternalScriptReal3Data::component");
static_assert(offsetof(::NRadEngine::SSetExternalScriptReal3Data, name) == 16, "offsetof NRadEngine::SSetExternalScriptReal3Data::name");
static_assert(offsetof(::NRadEngine::SSetExternalScriptReal3Data, value) == 24, "offsetof NRadEngine::SSetExternalScriptReal3Data::value");
static_assert(offsetof(::NRadEngine::SSetExternalScriptReal3Data, pad) == 36, "offsetof NRadEngine::SSetExternalScriptReal3Data::pad");
namespace NRadEngine {
class CSetExternalScriptReal3 : public ::NRadEngine::CComponentScriptNode {
public:
    CSetExternalScriptReal3();
    void Enter(const ::NRadEngine::SSetExternalScriptReal3Data &);
    void Exit(const ::NRadEngine::SSetExternalScriptReal3Data &);
    unsigned int Update(const ::NRadEngine::SSetExternalScriptReal3Data &);
};
}
static_assert(sizeof(::NRadEngine::CSetExternalScriptReal3) == 8, "sizeof NRadEngine::CSetExternalScriptReal3");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int SSetExternalScriptReal3Data::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(actor);
    RAD_INSPECT(component);
    RAD_INSPECT(name);
    RAD_INSPECT(value);
    return 0;
}
}
