#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SR14NetSetFlagData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14NetSetFlagData {
public:
    ::NRadEngine::CSymbol64 name;
    unsigned int value = 0;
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
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetSetFlagData) == 16, "sizeof NRadEngine::NRadGame::SR14NetSetFlagData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetSetFlagData, name) == 0, "offsetof NRadEngine::NRadGame::SR14NetSetFlagData::name");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetSetFlagData, value) == 8, "offsetof NRadEngine::NRadGame::SR14NetSetFlagData::value");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetSetFlagData, instanced) == 12, "offsetof NRadEngine::NRadGame::SR14NetSetFlagData::instanced");
namespace NRadEngine { namespace NRadGame {
class CR14NetSetFlag : public ::NRadEngine::CComponentScriptNode {
public:
    CR14NetSetFlag();
    void Enter(const ::NRadEngine::NRadGame::SR14NetSetFlagData &);
    void Exit(const ::NRadEngine::NRadGame::SR14NetSetFlagData &);
    unsigned int Update(const ::NRadEngine::NRadGame::SR14NetSetFlagData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetSetFlag) == 8, "sizeof NRadEngine::NRadGame::CR14NetSetFlag");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
}}
