#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SR14NetSetRealData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14NetSetRealData {
public:
    ::NRadEngine::CSymbol64 name;
    float value = 0.0f;
    unsigned int instanced = 0;
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(name);
        RAD_INSPECT(value);
        RAD_INSPECT(instanced);
        return 0;
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetSetRealData) == 16, "sizeof NRadEngine::NRadGame::SR14NetSetRealData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetSetRealData, name) == 0, "offsetof NRadEngine::NRadGame::SR14NetSetRealData::name");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetSetRealData, value) == 8, "offsetof NRadEngine::NRadGame::SR14NetSetRealData::value");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetSetRealData, instanced) == 12, "offsetof NRadEngine::NRadGame::SR14NetSetRealData::instanced");
namespace NRadEngine { namespace NRadGame {
class CR14NetSetReal : public ::NRadEngine::CComponentScriptNode {
public:
    CR14NetSetReal();
    void Enter(const ::NRadEngine::NRadGame::SR14NetSetRealData &);
    void Exit(const ::NRadEngine::NRadGame::SR14NetSetRealData &);
    unsigned int Update(const ::NRadEngine::NRadGame::SR14NetSetRealData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetSetReal) == 8, "sizeof NRadEngine::NRadGame::CR14NetSetReal");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
}}
