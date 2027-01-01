#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SR14NetSetSymbolData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14NetSetSymbolData {
public:
    ::NRadEngine::CSymbol64 name;
    ::NRadEngine::CSymbol64 value;
    unsigned int instanced = 0;
    float lifetime = -1.0f;
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(name);
        RAD_INSPECT(value);
        RAD_INSPECT(instanced);
        RAD_INSPECT(lifetime);
        return 0;
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetSetSymbolData) == 24, "sizeof NRadEngine::NRadGame::SR14NetSetSymbolData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetSetSymbolData, name) == 0, "offsetof NRadEngine::NRadGame::SR14NetSetSymbolData::name");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetSetSymbolData, value) == 8, "offsetof NRadEngine::NRadGame::SR14NetSetSymbolData::value");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetSetSymbolData, instanced) == 16, "offsetof NRadEngine::NRadGame::SR14NetSetSymbolData::instanced");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetSetSymbolData, lifetime) == 20, "offsetof NRadEngine::NRadGame::SR14NetSetSymbolData::lifetime");
namespace NRadEngine { namespace NRadGame {
class CR14NetSetSymbol : public ::NRadEngine::CComponentScriptNode {
public:
    CR14NetSetSymbol();
    void Enter(const ::NRadEngine::NRadGame::SR14NetSetSymbolData &);
    void Exit(const ::NRadEngine::NRadGame::SR14NetSetSymbolData &);
    unsigned int Update(const ::NRadEngine::NRadGame::SR14NetSetSymbolData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetSetSymbol) == 8, "sizeof NRadEngine::NRadGame::CR14NetSetSymbol");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
}}
