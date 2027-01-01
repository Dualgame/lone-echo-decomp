#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/threading/cdeferredmethodqueue.h"
#include <stddef.h>
namespace NRadEngine { struct SSetExternalScriptStringData; }
namespace NRadEngine {
struct SSetExternalScriptStringData {
public:
    ::NRadEngine::CSymbol64 actor;
    ::NRadEngine::CSymbol64 component;
    ::NRadEngine::CSymbol64 name;
    ::NRadEngine::CFixedStringT<64> value;
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::SSetExternalScriptStringData) == 88, "sizeof NRadEngine::SSetExternalScriptStringData");
static_assert(offsetof(::NRadEngine::SSetExternalScriptStringData, actor) == 0, "offsetof NRadEngine::SSetExternalScriptStringData::actor");
static_assert(offsetof(::NRadEngine::SSetExternalScriptStringData, component) == 8, "offsetof NRadEngine::SSetExternalScriptStringData::component");
static_assert(offsetof(::NRadEngine::SSetExternalScriptStringData, name) == 16, "offsetof NRadEngine::SSetExternalScriptStringData::name");
static_assert(offsetof(::NRadEngine::SSetExternalScriptStringData, value) == 24, "offsetof NRadEngine::SSetExternalScriptStringData::value");
namespace NRadEngine {
class CSetExternalScriptString : public ::NRadEngine::CComponentScriptNode {
public:
    ::NRadEngine::CDeferredMethodMarker marker;
    CSetExternalScriptString();
    void Enter(const ::NRadEngine::SSetExternalScriptStringData &);
    void Exit(const ::NRadEngine::SSetExternalScriptStringData &);
    unsigned int Update(const ::NRadEngine::SSetExternalScriptStringData &);
};
}
static_assert(sizeof(::NRadEngine::CSetExternalScriptString) == 24, "sizeof NRadEngine::CSetExternalScriptString");
static_assert(offsetof(::NRadEngine::CSetExternalScriptString, marker) == 8, "offsetof NRadEngine::CSetExternalScriptString::marker");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int SSetExternalScriptStringData::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(actor);
    RAD_INSPECT(component);
    RAD_INSPECT(name);
    RAD_INSPECT(value);
    return 0;
}
}
