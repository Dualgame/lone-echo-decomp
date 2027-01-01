#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SR14NetSetIntData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14NetSetIntData {
public:
    ::NRadEngine::CSymbol64 name;
    int value = 0;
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
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetSetIntData) == 16, "sizeof NRadEngine::NRadGame::SR14NetSetIntData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetSetIntData, name) == 0, "offsetof NRadEngine::NRadGame::SR14NetSetIntData::name");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetSetIntData, value) == 8, "offsetof NRadEngine::NRadGame::SR14NetSetIntData::value");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetSetIntData, instanced) == 12, "offsetof NRadEngine::NRadGame::SR14NetSetIntData::instanced");
namespace NRadEngine { namespace NRadGame {
class CR14NetSetInt : public ::NRadEngine::CComponentScriptNode {
public:
    CR14NetSetInt();
    void Enter(const ::NRadEngine::NRadGame::SR14NetSetIntData &);
    void Exit(const ::NRadEngine::NRadGame::SR14NetSetIntData &);
    unsigned int Update(const ::NRadEngine::NRadGame::SR14NetSetIntData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetSetInt) == 8, "sizeof NRadEngine::NRadGame::CR14NetSetInt");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
}}
